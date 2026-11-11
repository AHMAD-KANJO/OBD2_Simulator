/*
 * iso-tp.c
 *
 *  Created on: May 5, 2026
 *      Author: R
 */

#include <string.h>
#include <stdio.h>

#include "obd2.h"
#include <stm32f4xx_hal.h>
//#include "TxList.h"
#include "uds.h"
#include "log.h"

extern CAN_HandleTypeDef hcan1;  //defined in main.c

//============================================================================================
// === TX (send >8B ISO-TP frame with Flow Control handling) ===
//============================================================================================

// Flow Control frame structure (received from tester)
typedef struct {
    uint8_t  FS;        // Flow Status: 0x30=CTS, 0x31=Wait, 0x32=Overflow
    uint8_t  BS;        // Block Size
    uint8_t  STmin;     // Separation Time (ms or special values)
} TFlowControl;

// Timeout and retry constants
#define FC_TIMEOUT_MS       20    // Max time to wait for FC frame
#define FC_RETRY_MAX        3       // Max retries on Wait or timeout
#define FC_POLL_INTERVAL_MS   1       // Poll interval for FC reception


//============================================================================================
// Helper: Wait for and parse Flow Control frame from tester
//============================================================================================
static int OBD_WaitForFlowControl(TFlowControl *pFC, uint32_t timeout_ms)
{
    uint32_t startTick = HAL_GetTick();
    CAN_RxHeaderTypeDef rxh;
    uint8_t rxbuf[8];

    while ((HAL_GetTick() - startTick) < timeout_ms) {

        // Check if FC frame received in RX FIFO
        if (HAL_CAN_GetRxFifoFillLevel(&hcan1, CAN_RX_FIFO0) > 0) {

            if (HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &rxh, rxbuf) == HAL_OK) {

                // Validate: must be from tester ID and be a single frame with FC
                if (rxh.StdId == OBD2_FLOWCONTROL_ID && rxh.DLC >= 3) {

                    // Check PCI nibble: 0x3 = Flow Control
                    if ((rxbuf[0] & 0xF0) == 0x30) {

                        pFC->FS    = rxbuf[0];           // 0x30, 0x31, or 0x32
                        pFC->BS    = rxbuf[1];           // Block Size
                        pFC->STmin = rxbuf[2];           // Separation Time

                        if (OBD2.PrintLevel > 2) {
                            PrintPaket("RX-FC", rxh.StdId, rxbuf, rxh.DLC);
                        }
                        return 0; // Success
                    }
                }
                PRINT_DEBUG("Ignore non-FC frame or invalid ID, %lx[%ld]\r\n", rxh.StdId, rxh.DLC);
            }
        }

        //HAL_Delay(FC_POLL_INTERVAL_MS);
    }

    return -1; // Timeout
}

//============================================================================================
// Helper: Calculate inter-frame delay from STmin value
//===================================================================================
static uint32_t OBD_CalcSTminDelay(uint8_t stmin)
{
    if (stmin <= 0x7F) {
        // 0x00-0x7F: 0-127 ms
        return stmin;
    } else if (stmin >= 0xF1 && stmin <= 0xF9) {
        // 0xF1-0xF9: 100-900 microseconds (treat as 1ms minimum)
        return 1;
    }
    // Reserved values: default to 10ms
    return 10;
}
//============================================================================================
int OBD_FlowControl(TFlowControl* pfc)
{
	uint8_t fcRetryCount = 0;

    // === WAIT FOR FLOW CONTROL (CTS) ======================================
FC_WAIT_LOOP:
    if (fcRetryCount >= FC_RETRY_MAX) {
    	PRINT_DEBUG("FC: Max retries exceeded (%d), aborting transmission\r\n", FC_RETRY_MAX);
        return -2; // FC timeout/abort
    }

    //HAL_CAN_DeactivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING); // Disable RX interrupt
    int Err = OBD_WaitForFlowControl(pfc, FC_TIMEOUT_MS);
    //HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING); // Enable RX interrupt
    if (Err != 0) {
    	PRINT_DEBUG("FC: Timeout waiting for Flow Control (retry %d/%d)\r\n", fcRetryCount + 1, FC_RETRY_MAX);
        return -1; // Timeout
    }

    // Parse Flow Status
    switch (pfc->FS & 0x0F) {

        case 0x00: // 0x30 = Continue To Send (CTS)
        	PRINT_DEBUG("FC: CTS received, BS=%d, STmin=0x%02X\r\n", pfc->BS, pfc->STmin);
            break;

        case 0x01: // 0x31 = Wait
        	PRINT_DEBUG("FC: Wait received, retry %d/%d\r\n", fcRetryCount + 1, FC_RETRY_MAX);
            fcRetryCount++;
            goto FC_WAIT_LOOP; // Wait for next FC frame

        case 0x02: // 0x32 = Overflow/Abort
        	PRINT_DEBUG("FC: Overflow/Abort received from tester\r\n");
            return -3; // Tester aborted

        default:
        	PRINT_DEBUG("FC: Invalid Flow Status 0x%02X\r\n", pfc->FS);
            return -4; // Invalid FS
    }

   return 0;
}

// ============================================================================================
// Modified: Send Long Response with Dynamic CAN ID Selection for OBD2 and UDS Protocols
// ============================================================================================
int OBD_SendLongResponse(TOBD2_Data *pOBD2Data)
{
    int Err;
    uint8_t* buf = OBD2.TxPacket.data;
    uint32_t mbx;
    TFlowControl fc;

    OBD2.TxPacket.header.IDE   = CAN_ID_STD;
    OBD2.TxPacket.header.RTR   = CAN_RTR_DATA;

    // Raw Packet: if IsUID is set, send as raw packet without ISO-TP framing
    if (pOBD2Data->IsUID)
    {
        OBD2.TxPacket.header.StdId = pOBD2Data->StdId;    // Use provided StdId for raw packet
        OBD2.TxPacket.header.DLC   = pOBD2Data->Len;      // Use provided length;
        Err = HAL_CAN1_AddTxMessage("Raw Frame", &OBD2.TxPacket.header, pOBD2Data->Data, &mbx);
        return Err;
    }

    /* --- التعديل الجوهري: تحديد الـ CAN ID ديناميكياً بناءً على خدمة الـ UDS أو الـ OBD2 --- */
    // الردود الإيجابية لـ UDS تبدأ بـ (SID + 0x40)، والرد السلبي لـ UDS هو 0x7F
    if (pOBD2Data->service_id == 0x50 ||  // 0x10 + 0x40 (Session Control Positive)
        pOBD2Data->service_id == 0x62 ||  // 0x22 + 0x40 (Read Data By ID Positive)
        pOBD2Data->service_id == 0x67 ||  // 0x27 + 0x40 (Security Access Positive)
        pOBD2Data->service_id == 0x7E ||  // 0x3E + 0x40 (Tester Present Positive)
        pOBD2Data->service_id == 0x7F)    // 0x7F (UDS Negative Response)
    {
        OBD2.TxPacket.header.StdId = UDS_RESPONSE_ID;    // إرسال الرد على معرف الـ UDS (0x7E8)
    }
    else
    {
        OBD2.TxPacket.header.StdId = OBD2_RESPONSE_ID;   // إرسال الرد على معرف الـ OBD2 القياسي (0x7E8 أو 0x7E9)
    }
    /* ---------------------------------------------------------------------------------- */

    OBD2.TxPacket.header.DLC   = 8;

    uint8_t *data = (uint8_t*) pOBD2Data;
    uint16_t len = pOBD2Data->Len;
    memset(buf, 0, 8); // Clear buffer

    // --- Single Frame (len <= 7) -----------------------------------------
    if (len <= 7) {
        buf[0] = len;
        memcpy(&buf[1], data, len);
        Err = HAL_CAN1_AddTxMessage("Single Frame", &OBD2.TxPacket.header, buf, &mbx);
        return Err;
    }

    if (OBD2.PrintLevel > 3) {
        PrintPaket("Long Response", pOBD2Data->service_id, data, len);
    }

    // --- First Frame (FF) ------------------------------------------------
    buf[0] = 0x10 | ((len >> 8) & 0x0F);  // PCI=0x1, high nibble of len
    buf[1] = len & 0xFF;                   // low byte of len
    memcpy(&buf[2], data, 6);              // 6 bytes payload in FF

    HAL_CAN_DeactivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING); // Disable RX interrupt

    Err = HAL_CAN1_AddTxMessage("First Frame", &OBD2.TxPacket.header, buf, &mbx);
    if (Err) {
        HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING); // Enable RX interrupt
        return Err;
    }

    // === WAIT FOR FLOW CONTROL (CTS) ======================================
    fc.BS = 0; // Default to no block size limit
    fc.STmin = 1; // Default to no separation time

    FC_WAIT_LOOP:
    Err = OBD_FlowControl(&fc);
    HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING); // Enable RX interrupt
    if ((Err == -3) || (Err && !OBD2.IgnoreFC))
    { // Ignore FC if configured
        return Err; // Timeout or abort
    }

    // === SEND CONSECUTIVE FRAMES =========================================
    uint8_t sn = 1;
    uint16_t offset = 6;
    uint8_t framesSent = 0;
    uint32_t stminDelay = OBD_CalcSTminDelay(fc.STmin);

    while (offset < len) {

        // Check Block Size (BS): if BS > 0, we must wait for FC after BS frames
        if (fc.BS > 0 && framesSent >= fc.BS) {
            if (OBD2.PrintLevel > 3) {
                printf("FC: Block Size reached (%d), waiting for next FC\n", fc.BS);
            }
            goto FC_WAIT_LOOP; // Go wait for next FC
        }

        // Build Consecutive Frame
        buf[0] = 0x20 | (sn & 0x0F);      // PCI=0x2, Sequence Number
        uint8_t chunk = (len - offset > 7) ? 7 : (len - offset);
        memcpy(&buf[1], &data[offset], chunk);

        // Pad remaining bytes if needed
        if (chunk < 7) {
            memset(&buf[1 + chunk], 0, 7 - chunk);
        }

        // Send CF
        Err = HAL_CAN1_AddTxMessage("CFrame", &OBD2.TxPacket.header, buf, &mbx);
        if (Err) {
            break; // Exit on error;
        }

        if (OBD2.PrintLevel > 3) {
            PrintPaket("CFrame", OBD2.TxPacket.header.StdId, buf, chunk + 1);
        }

        offset += chunk;
        sn = (sn + 1) & 0x0F;  // SN wraps 0-15
        framesSent++;

        // Apply separation time (STmin) from FC frame
        if (offset < len) {  // Don't delay after last frame
            if (stminDelay > 0) {
                HAL_Delay(stminDelay);
            }
        }
    }

    if (Err) {
        return Err;
    }

    if (OBD2.PrintLevel > 3)
        PRINT_DEBUG("Long response complete, %d bytes sent\r\n", len);

    return 0; // Success
}

//============================================================================================
// Modified: Send Long Response with proper FC handling
//============================================================================================
int OBD_SendLongResponse_NoUDS(TOBD2_Data *pOBD2Data)
{
    int Err;
    uint8_t* buf = OBD2.TxPacket.data;
    uint32_t mbx;
    TFlowControl fc;

    OBD2.TxPacket.header.IDE   = CAN_ID_STD;
    OBD2.TxPacket.header.RTR   = CAN_RTR_DATA;

    //Raw Packet: if IsUID is set, send as raw packet without ISO-TP framing
    if (pOBD2Data->IsUID)
    {
    	OBD2.TxPacket.header.StdId = pOBD2Data->StdId;    // Use provided StdId for raw packet
    	OBD2.TxPacket.header.DLC   = pOBD2Data->Len;    // Use provided length;
        Err = HAL_CAN1_AddTxMessage("Raw Frame", &OBD2.TxPacket.header, pOBD2Data->Data, &mbx);
        return Err;
    }

    //All other packets are sent as ISO-TP frames with Flow Control handling
    OBD2.TxPacket.header.StdId = OBD2_RESPONSE_ID;    // ECU response ID
    OBD2.TxPacket.header.DLC   = 8;

    uint8_t *data = (uint8_t*) pOBD2Data;
    uint16_t len = pOBD2Data->Len;
    memset(buf, 0, 8); // Clear buffer

    // --- Single Frame (len <= 7) -----------------------------------------
    if (len <= 7) {
        buf[0] = len;
        memcpy(&buf[1], data, len);
        Err = HAL_CAN1_AddTxMessage("Single Frame", &OBD2.TxPacket.header, buf, &mbx);
        return Err;
    }

    if (OBD2.PrintLevel > 3) {
        PrintPaket("Long Response", pOBD2Data->service_id, data, len);
    }

    // --- First Frame (FF) ------------------------------------------------
    buf[0] = 0x10 | ((len >> 8) & 0x0F);  // PCI=0x1, high nibble of len
    buf[1] = len & 0xFF;                   // low byte of len
    memcpy(&buf[2], data, 6);              // 6 bytes payload in FF

    HAL_CAN_DeactivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING); // Disable RX interrupt

    Err = HAL_CAN1_AddTxMessage("First Frame", &OBD2.TxPacket.header, buf, &mbx);
    if (Err) {
        HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING); // Enable RX interrupt
       return Err;
    }


    // === WAIT FOR FLOW CONTROL (CTS) ======================================
    fc.BS = 0; // Default to no block size limit
    fc.STmin = 1; // Default to no separation time
    //if(!OBD2.IgnoreFC) {
		FC_WAIT_LOOP:
		Err = OBD_FlowControl(&fc);
	     HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING); // Enable RX interrupt
	    if ((Err == -3) || (Err && !OBD2.IgnoreFC))
	    { // Ignore FC if configured
			return Err; // Timeout or abort
		}
    //}
    // === SEND CONSECUTIVE FRAMES =========================================
    uint8_t sn = 1;
    uint16_t offset = 6;
    uint8_t framesSent = 0;
    uint32_t stminDelay = OBD_CalcSTminDelay(fc.STmin);

    while (offset < len) {

        // Check Block Size (BS): if BS > 0, we must wait for FC after BS frames
        if (fc.BS > 0 && framesSent >= fc.BS) {
            if (OBD2.PrintLevel > 3) {
                printf("FC: Block Size reached (%d), waiting for next FC\n", fc.BS);
            }

            goto FC_WAIT_LOOP; // Go wait for next FC
        }

        // Build Consecutive Frame
        buf[0] = 0x20 | (sn & 0x0F);      // PCI=0x2, Sequence Number
        uint8_t chunk = (len - offset > 7) ? 7 : (len - offset);
        memcpy(&buf[1], &data[offset], chunk);

        // Pad remaining bytes if needed
        if (chunk < 7) {
            memset(&buf[1 + chunk], 0, 7 - chunk);
        }

        // Send CF
        Err = HAL_CAN1_AddTxMessage("CFrame", &OBD2.TxPacket.header, buf, &mbx);
        if (Err) {
            break; // Exit on error;
        }

        if (OBD2.PrintLevel > 3) {
            PrintPaket("CFrame", OBD2.TxPacket.header.StdId, buf, chunk + 1);
        }

        offset += chunk;
        sn = (sn + 1) & 0x0F;  // SN wraps 0-15
        framesSent++;

        // Apply separation time (STmin) from FC frame
        if (offset < len) {  // Don't delay after last frame
            if (stminDelay > 0) {
                HAL_Delay(stminDelay);
            }
        }
    }

    if (Err) {
                return Err;
            }


    if (OBD2.PrintLevel > 3)
        PRINT_DEBUG("Long response complete, %d bytes sent\r\n", len);

    return 0; // Success
}
//============================================================================================
// === TX (send >8B ISO-TP frame) ===
int OBD_SendLongResponse_NoFC(TOBD2_Data *pOBD2Data)
{
	int Err;
    //CAN_TxHeaderTypeDef txh;
    uint8_t* buf = OBD2.TxPacket.data;
    uint32_t mbx;

    OBD2.TxPacket.header.StdId = OBD2_RESPONSE_ID;    // ECU response ID
    OBD2.TxPacket.header.IDE   = CAN_ID_STD;
    OBD2.TxPacket.header.RTR   = CAN_RTR_DATA;
    OBD2.TxPacket.header.DLC   = 8;

    uint8_t *data = (uint8_t*) pOBD2Data;
    uint16_t len = pOBD2Data->Len;
    memset(buf, 0, 8); // Clear buffer

    if (len <= 7) {
        // Single frame
        buf[0] = len;
        memcpy(&buf[1], data, len);
        Err = HAL_CAN1_AddTxMessage("Single Frame",&OBD2.TxPacket.header, buf, &mbx);
        return Err;
    }

    if(OBD2.PrintLevel > 2)
    {
    	PrintPaket("Long Response", pOBD2Data->service_id, data, len);
    }


    // Long Frame - First Frame
    buf[0] = 0x10 | ((len >> 8) & 0x0F);  // high nibble=0x1 (FF), low=high 4 bits of len
    buf[1] = len & 0xFF;
    memcpy(&buf[2], data, 6);             // 6 bytes fit in FF
    Err = HAL_CAN1_AddTxMessage("First Frame", &OBD2.TxPacket.header, buf, &mbx);

    if (Err) {
		return Err;
    }

    // Wait for Flow Control (from tester) - normally should check FIFO
    HAL_Delay(2);

    // Consecutive Frames
    uint8_t sn = 1;
    uint16_t offset = 6;
    while (offset < len) {
        buf[0] = 0x20 | (sn & 0x0F);      // 0x2n
        uint8_t chunk = (len - offset > 7) ? 7 : (len - offset);
        memcpy(&buf[1], &data[offset], chunk);
        if (chunk < 7) memset(&buf[1+chunk], 0, 7-chunk); // pad
        Err = HAL_CAN1_AddTxMessage("CFrame", &OBD2.TxPacket.header, buf, &mbx);
        if(Err)
        	{
			return Err;
		    }
        offset += chunk;
        sn++;
        if(OBD2.PrintLevel > 2)
           PrintPaket("CFrame", OBD2.TxPacket.header.StdId, buf, chunk+1);
        HAL_Delay(2); // inter-frame delay (~ separation time)
    }

    return 0;
}


