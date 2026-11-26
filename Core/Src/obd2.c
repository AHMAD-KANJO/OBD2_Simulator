/*
 * obd2.c
 *
 *  Created on: Aug 10, 2025
 *      Author: R
 */


#include <string.h>
#include <stdio.h>
#include <stdlib.h>    //for RAND
#include "obd2.h"
#include <stm32f4xx_hal.h>
#include "TxList.h"
#include "uds.h"
#include "sim.h"
#include "log.h"

extern CAN_HandleTypeDef hcan1;  //defined in main.c

TOBD2 OBD2 = {
		.Do_Send_Test = 1,
		.PrintLevel = 1,
		.dynamic_simulation = 0,
//		.IgnoreFC = 1,
};


//============================================================================================
// Wrapper for HAL_CAN_AddTxMessage with logging
int HAL_CAN1_AddTxMessage(char* Title, const CAN_TxHeaderTypeDef *pHeader,
                                       const uint8_t aData[], uint32_t *pTxMailbox)
{
	int Err = HAL_CAN_AddTxMessage(&hcan1, pHeader, aData, pTxMailbox);
	if (Err)
	{
		PRINT_ERROR("%s Err: %d\r\n", Title, Err);
		return Err;
	}

	//PRINT_DEBUG("%s: StdId=0x%03X, DLC=%d, Data=", Title, pHeader->StdId, pHeader->DLC);
	if(OBD2.PrintLevel > 2)
	   PrintPaket("Tx", pHeader->StdId, aData, pHeader->DLC);

	return Err;

}

/**
 * @brief Send all pending OBD-II responses in the TxPacket_List
 */
void TxPacketList_Send()
{
	while (TxPacket_List.Read != TxPacket_List.Write) {
		TOBD2_Data* packet = TTxPacketList_Pop();
		if (packet == NULL)
			break;

		OBD_SendLongResponse(packet);
	}
}

//===================================================================================

//uint32_t NReq = 0;
//CAN_TxHeaderTypeDef tx_header = {0};
//uint8_t tx_data[8] = {0};
//CAN_RxHeaderTypeDef rx_header = {0};
//uint8_t rx_data[8] = {0};




/**
  * @brief Calculate and return CAN bus baud rate
  * @param hcan CAN handle pointer
  * @return Baud rate in bits/sec
  */
uint32_t Get_CAN_BaudRate(CAN_HandleTypeDef *hcan) {
    // CAN clock frequency (typically PCLK1, which is SystemCoreClock/2 for F4)
    uint32_t can_clock = HAL_RCC_GetPCLK1Freq();

    // Convert TimeSeg1 and TimeSeg2 from bitfield to actual time quanta counts
    uint32_t time_quanta = 1; // Sync segment (always 1 time quantum)

    // TimeSeg1 is (CAN_BS1_xTQ - 1), so we need to add 1
    time_quanta += ((hcan->Init.TimeSeg1 >> CAN_BTR_TS1_Pos) & 0xF) + 1;

    // TimeSeg2 is (CAN_BS2_xTQ - 1), so we need to add 1
    time_quanta += ((hcan->Init.TimeSeg2 >> CAN_BTR_TS2_Pos) & 0x7) + 1;

    // Baud rate = CAN clock / (prescaler * total_time_quanta)
    return can_clock / (hcan->Init.Prescaler * time_quanta);
}

/**
  * @brief Initialize OBD-II simulator
  */
void OBD2_Init(void) {


	OBD2.IgnoreFC = 1;  // Ignore Flow Control for testing purposes

    // Configure CAN filter for OBD-II messages
	 uint32_t can_baudrate = Get_CAN_BaudRate(&hcan1);
	printf("CAN Baudrate: %lu kbps\r\n", can_baudrate / 1000);

    CAN_FilterTypeDef filter;
    filter.FilterBank = 0;
    filter.FilterMode = CAN_FILTERMODE_IDMASK;
    filter.FilterScale = CAN_FILTERSCALE_32BIT;
    filter.FilterIdHigh = 0; // OBD2_REQUEST_ID << 5; // STDID[10:0] shifted left by 5
    filter.FilterIdLow = 0;
    filter.FilterMaskIdHigh = 0; //0x7C0 << 5; // Match 0x7DF (11 bits) for OBD-II requests
    filter.FilterMaskIdLow = 0;
    filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    filter.FilterActivation = ENABLE;
    filter.SlaveStartFilterBank = 14;

    int Err = HAL_CAN_ConfigFilter(&hcan1, &filter);
    if(Err)
    	printf("CAN %s Err: %d\r\n", "Filter", Err);

    // Start CAN and activate notifications
    Err = HAL_CAN_Start(&hcan1);
    if(Err)
    	printf("CAN %s Err: %d\r\n", "Start", Err);
    Err = HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);
    if(Err)
    	printf("CAN %s Err: %d\r\n", "Notify", Err);
}


/**
  * @brief Handle Mode 03 (Diagnostic Trouble Codes) requests
  */
int OBD2_HandleTroubleCodes(void)
{
    uint8_t response_data[255] = {0};

    // Format: Number of DTCs * 2 (each DTC is 2 bytes)
    response_data[0] = vehicle.dtc_count * 2;

    // Pack DTC codes (each DTC is 2 bytes: P0xxx format)
    for (uint8_t i = 0; i < vehicle.dtc_count && i < 3; i++) {
        response_data[1 + i*2] = (vehicle.dtc_codes[i] >> 8) & 0xFF;
        response_data[2 + i*2] = vehicle.dtc_codes[i] & 0xFF;
    }

    uint8_t data_length = 1 + response_data[0]; // 1 byte for count + 2 bytes per DTC
    OBD2_PushResponse(OBD2_SERVICE_DIAG_TROUBLE_CODES, 0x00, response_data, data_length);

    return 0;
}

/**
  * @brief Handle Mode 09 (Vehicle Information) - custom PIDs
  */
int OBD2_HandleVehicleInfo(uint8_t pid)
{
    uint8_t response_data[20] = {0};
    uint8_t data_length = 0;

    switch (pid) {


		//Vehicle Identification Number (VIN)
		case OBD2_PID_VIN: {

			uint8_t vin[17] = "1HGBH41JXMN109186"; // Example VIN
			data_length = 1+17;
			memcpy(response_data, "\x01", 1);   //NODI (Number of Data Items)
			memcpy(response_data+1, vin, 17);
			PrintPaket("VIN", pid, response_data, data_length);
			break;
		}

        default:
            // Send negative response for unsupported custom PIDs
        	//payload c
            uint8_t neg_response[1] = {OBD2_ERR_SUBFUNCTION_NOT_SUPPORTED};  // Sub-function not supported
            OBD2_PushResponse(OBD2_ERR_NEGATIVE_RESPONSE, OBD2_SERVICE_VEHICLE_INFO, neg_response, 1);
            return -1;
    }

    //OBD2_SendResponse(OBD2_SERVICE_VEHICLE_INFO + 0x40, pid, response_data, data_length);
    OBD2_PushResponse(OBD2_SERVICE_VEHICLE_INFO, pid, response_data, data_length);
    return 0;

}


/*
* @brief Handle Mode 01 (Current Data) requests
 */
int OBD2_HandleCurrentData(uint8_t pid)
{
	//uint8_t service_id = OBD2_SERVICE_CURRENT_DATA;
	uint8_t response_data[8] = { 0 };
	uint8_t data_length = 0;

	switch (pid) {
	case OBD2_PID_SUPPORTED: {

		response_data[0] = OBD2_SUPPORTED_0;
		response_data[1] = OBD2_SUPPORTED_1;
		response_data[2] = OBD2_SUPPORTED_2;
		response_data[3] = OBD2_SUPPORTED_3;
		data_length = 4;
		break;
	}
	case OBD2_PID_SUPPORTED2:
	case OBD2_PID_SUPPORTED3:
	case OBD2_PID_SUPPORTED4:
	{
		response_data[0] = 0x00;
		response_data[1] = 0x00;
		response_data[2] = 0x00;
		response_data[3] = 0x00;
		data_length = 4;
		break;
	}

    case OBD2_PID_ENGINE_RPM: {
        uint16_t rpm = (uint16_t)(vehicle.engine_rpm * 4); // RPM is sent as (RPM/4));
       	response_data[0] = (uint8_t)(rpm >> 8); // High byte
        response_data[1] = (uint8_t)rpm;      // Low byte
        data_length = 2;
        break;
    }
    case OBD2_PID_VEHICLE_SPEED: {
    	//OBD2_PushResponse(service_id, pid, &vehicle.vehicle_speed, 1);
    	response_data[0] = vehicle.vehicle_speed;
    	data_length = 1;
        break;
    }
    case OBD2_PID_THROTTLE_POSITION: {
    	//OBD2_PushResponse(service_id, pid, &vehicle.throttle_position, 1);
    	response_data[0] = (uint8_t) (vehicle.throttle_position * 255 / 100);
    	data_length = 1;
        break;
    }
    case OBD2_PID_FUEL_LEVEL: {
    	//OBD2_PushResponse(service_id, pid, &vehicle.fuel_level, 1);
    	response_data[0] = (uint8_t) (vehicle.fuel_level * 255 / 100);
    	data_length = 1;
        break;
    }
	case OBD2_PID_ENGINE_LOAD:
		response_data[0] = (uint8_t) (vehicle.engine_load * 255 / 100);
		data_length = 1;
		break;
	case OBD2_PID_COOLANT_TEMP:
		response_data[0] = (uint8_t) (vehicle.coolant_temp + 40);
		data_length = 1;
		break;
	case OBD2_PID_SHORT_TERM_FUEL_TRIM:
		response_data[0] = (uint8_t) ((vehicle.short_term_fuel_trim + 100) * 255
				/ 200);
		data_length = 1;
		break;
	case OBD2_PID_OBDType: {
		response_data[0] = (uint8_t) (0x01); // OBD-II
		data_length = 1;
		break;
	}
	case OBD2_PID_FuelType: {
		response_data[0] = (uint8_t) (0x01); // Gasoline
		data_length = 1;
		break;
	}
	case OBD2_PID_LONG_TERM_FUEL_TRIM:
		response_data[0] = (uint8_t) ((vehicle.long_term_fuel_trim + 100) * 255
				/ 200);
		data_length = 1;
		break;
		// Add cases for other PIDs as needed

    case OBD2_PID_TIME: // Engine Total Hours (custom 0x7F)
    {
        //uint64_t hours = vehicle.engine_total_sec / 3600; // Convert seconds to hours

        data_length = 8;
        for (int i = 0; i < data_length; i++) {
                        response_data[i] = (vehicle.engine_total_sec >> (56 - i*8)) & 0xFF;
                    }

        break;
    }

    case OBD2_PID_ODOMETER: // Odometer (custom 0xA6)
    {
        data_length = 4;
        for (int i = 0; i < data_length; i++) {
            response_data[i] = (vehicle.odometer_km >> (24 - i*8)) & 0xFF;
        }
        break;
    }



	default:
		// Send negative response for unsupported PIDs
		OBD2_SendNegativeResponse(OBD2_SERVICE_CURRENT_DATA, OBD2_ERR_SUBFUNCTION_NOT_SUPPORTED);

		return -1;
	}

	OBD2_PushResponse(OBD2_SERVICE_CURRENT_DATA, pid, response_data, data_length);
	return 0;
}

/**
  * @brief Process incoming OBD-II request
  */
int OBD2_ProcessRequest(CAN_RxHeaderTypeDef *rx_header, uint8_t *rx_data)
{
    // Check if this is an OBD-II request
    OBD2.NRx++;

	/* UDS supporting */
	if (rx_header->StdId == UDS_REQUEST_ID)
	{
		OBD2.NReq++;
		uint8_t len = rx_data[0] & 0x0F;
		uint8_t service_id = rx_data[1];
		int Err = 0;

		switch(service_id) {
			case UDS_SID_DIAG_CONTROL:
				Err = UDS_HandleSessionControl(rx_data[2]);
				break;
			case UDS_SID_SECURITY_ACCESS:
				Err = UDS_HandleSecurityAccess(rx_data[2], rx_data, len);
				break;
			case UDS_SID_READ_DATA_BY_ID: {
				uint16_t did = (rx_data[2] << 8) | rx_data[3];
				Err = UDS_HandleReadDataById(did);
				break;
			}
			case UDS_SID_TESTER_PRESENT: {
				uint8_t resp[2] = { (uint8_t)(UDS_SID_TESTER_PRESENT + 0x40), rx_data[2] };
				OBD2_PushRequest(resp[0], 0x00, &resp[1], 1);  //Need to check payload is it 1 or 2 bytes?
				break;
			}
			default:
				UDS_SendNegativeResponse(service_id, 0x11); // Service Not Supported
				Err = -1;
				break;
		}
		return Err;
	}

    if (rx_header->StdId != OBD2_REQUEST_ID) {
    	PRINT_DEBUG("Received non-OBD2 message with StdId=0x%03lX\r\n", rx_header->StdId);
        return -1;
    }

	OBD2.NReq++;


	if((rx_data[0] & 0xF0) >= 0x30)
	{
		//This is a flow control for multiple frames
		PRINT_DEBUG("Received Flow Control frame, ignoring\r\n");  //we may process it in the future if we implement flow control

		return 0;
	}


    // Minimum OBD-II request is 3 bytes: #bytes, mode, PID
    uint8_t Len = rx_data[0] & 0x0F; // Mask out the MSB (ISO-TP);
    uint8_t service_id = rx_data[1];
    if (Len == 0) {
    	OBD2_SendNegativeResponse(service_id, OBD2_ERR_INCORRECT_MESSAGE_LENGTH_OR_INVALID_FORMAT);
    	if(OBD2.PrintLevel > 0)
    		PrintPaket("Invalid OBD2 Request", rx_header->StdId, rx_data, Len + 1);
    	OBD2.NErr++;
        return 1;
    }

    uint8_t pid = rx_data[2];
    int Err = 0;

	switch (service_id) {
	case OBD2_SERVICE_CURRENT_DATA:
		Err = OBD2_HandleCurrentData(pid);
		break;

	case OBD2_SERVICE_DIAG_TROUBLE_CODES:
		Err = OBD2_HandleTroubleCodes();
		break;

	case OBD2_SERVICE_VEHICLE_INFO:
		Err = OBD2_HandleVehicleInfo(pid);
		break;

		// Add other services as needed
	default:
		// Send negative response
		OBD2_SendNegativeResponse(service_id, OBD2_ERR_SERVICE_NOT_SUPPORTED);
		Err = -1;
		break;
	}

	if(Err)
	{
		OBD2.NErr++;
		PRINT_ERROR("Error handling service 0x%02X, PID 0x%02X: %d\r\n", service_id, pid, Err);
	}

    return Err;
}


/**  * @brief Push OBD-II packet to transmission buffer
 * @return 0 on success, -1 if buffer is full
 */
int OBD2_PushRequest(uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len)
{
	TOBD2_Data *pOBD2Data = TTxPacketList_GetEmpty();
	if (pOBD2Data == NULL) {
		PRINT_ERROR("Response buffer full, cannot push response\r\n");
		return -1; // Buffer full
	}

	TOBD2_Data_Init(pOBD2Data, service_id, pid, data, data_len);
	return 0;
}

/**  * @brief Push OBD-II response to transmission buffer
 * @return 0 on success, -1 if buffer is full
 */
int OBD2_PushResponse(uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len)
{
	int Err = OBD2_PushRequest(service_id | 0x40, pid, data, data_len);
	return Err;
}

/**
  * @brief Send OBD-II response
  */
//void _OBD2_SendResponse(uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len)
//{
//    uint32_t tx_mailbox;
//
//    // Prepare response header
//    tx_header.StdId = OBD2_RESPONSE_ID;
//    tx_header.ExtId = 0;
//    tx_header.IDE = CAN_ID_STD;
//    tx_header.RTR = CAN_RTR_DATA;
//    tx_header.DLC = 8; // Service + PID + data
//    tx_header.TransmitGlobalTime = DISABLE;
//
//    // Prepare response data
//    tx_data[0] = data_len + 2; // Number of additional bytes (service + PID + 4 data bytes)
//    tx_data[1] = service_id + 0x40; // Response service ID
//    tx_data[2] = pid;
//    memcpy(&tx_data[3], data, data_len);
//
//    // Send response
//    HAL_CAN1_AddTxMessage("OBD2 Response", &tx_header, tx_data, &tx_mailbox);
//
//}


void OBD2_SendNegativeResponse(uint8_t service_id, uint8_t error_code) {
	uint8_t data[1] = { error_code }; // Error code
	OBD2_PushResponse(OBD2_ERR_NEGATIVE_RESPONSE, service_id, data, 1);
}

//=====================================================================

// CAN Receive Callback
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
	if (hcan != &hcan1)
		return;  // Only handle messages for our CAN instance

	HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &OBD2.RxPacket.header, OBD2.RxPacket.data);
	if (OBD2.PrintLevel > 1)
		PrintPaket("RX", OBD2.RxPacket.header.StdId, OBD2.RxPacket.data, OBD2.RxPacket.header.DLC);

	int Err = OBD2_ProcessRequest(&OBD2.RxPacket.header, OBD2.RxPacket.data);

	if (Err)
	{
		PRINT_ERROR("Error processing OBD2 request: %d\r\n", Err);
	}

}

//===========================================================================================================
/**
  * @brief Send OBD-II request via CAN
  * @param pid The Parameter ID to request
  */
void Send_OBD2_Request(uint8_t pid) {
    uint8_t response_data[5] = {0x55,0x55,0x55,0x55,0x55};
    uint8_t data_length = 5;
	OBD2_PushRequest(OBD2_SERVICE_CURRENT_DATA, pid, response_data, data_length);
}

void Delay(uint32_t Ms)
{
	uint32_t X = Ms*100000/50;  //100 = 5sec
	//while(X--);
	while(HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) < 3)
	{
		if(X-- == 0)   //prevent infinite loop if something goes wrong with CAN transmission
		{
			break;
		}
	}
}

void Send_Test_Requests()
{
	uint32_t Ms = 100;
	Send_OBD2_Request(0x11);   Delay(Ms);

    OBD2_HandleCurrentData(OBD2_PID_ENGINE_LOAD);  Delay(Ms);

    OBD2_HandleCurrentData(OBD2_PID_COOLANT_TEMP);  Delay(Ms);
    OBD2_HandleCurrentData(OBD2_PID_ENGINE_RPM);  Delay(Ms);
    OBD2_HandleCurrentData(OBD2_PID_VEHICLE_SPEED);  Delay(Ms);
    OBD2_HandleCurrentData(OBD2_PID_THROTTLE_POSITION);  Delay(Ms);
    OBD2_HandleCurrentData(OBD2_PID_FUEL_LEVEL);  Delay(Ms);

    OBD2_HandleVehicleInfo(OBD2_PID_TIME);  Delay(Ms);

}

//Generate a few frames for Toyotta corolla like Odometer frame on PID = 0x611



/**
  * @brief Process received OBD-II response
  */
//void Process_OBD2_Response(CAN_RxHeaderTypeDef *header, uint8_t *data) {
//    if (header->StdId == OBD2_RESPONSE_ID && header->DLC >= 4) {
//        //char msg[64];
//        uint8_t service = data[1] - 0x40; // Response service ID
//        uint8_t pid = data[2];
//
//        switch (pid) {
//            case OBD2_PID_ENGINE_RPM: {
//                uint16_t rpm = (data[3] << 8) | data[4];
//                rpm = (uint16_t)(rpm / 4.0); // Convert to actual RPM
//                printf(  "Engine RPM: %d\r\n", rpm);
//                break;
//            }
//            case OBD2_PID_VEHICLE_SPEED: {
//                uint8_t speed = data[3];
//                printf(  "Vehicle Speed: %d km/h\r\n", speed);
//                break;
//            }
//            case OBD2_PID_COOLANT_TEMP: {
//                int8_t temp = data[3] - 40;
//                sprintf( "Coolant Temp: %d C\r\n", temp);
//                break;
//            }
//            case OBD2_PID_THROTTLE_POSITION: {
//                uint8_t pos = data[3];
//                printf( "Throttle Position: %d%%\r\n", pos);
//                break;
//            }
//            default: {
//                printf( "Unknown PID: 0x%02X\r\n", pid);
//                break;
//            }
//        }
//
//    }
//}

void PrintPaket(char* Title, uint32_t pid, const uint8_t* data, int Len)
{
	printf("\e[%dm", Title[0]=='R' ? 33 : 32);  //Yellow for RX, Green for TX);
	printf("%s %x[%d]: ", Title, (uint16_t) pid, Len);
    for (int i = 0; i < Len; ++i)
    	printf("%x ", data[i]);
    printf("\r\n");
    printf("\e[%dm", 37);
}
//===============================================================================================
void Handle_UART_Command(uint8_t cmd)
{
    switch (cmd) {
    case 's':  // Status
    case ' ':  // Status
            Print_Simulator_Status();
            OBD2_Transaction_Print();
            printf("  [UDS State] Session: 0x%02X, Security: %s\r\n",
                   uds_current_session, uds_security_unlocked ? "UNLOCKED" : "LOCKED");
            break;



        case 'r':  // Reset
            memset(&vehicle, 0, sizeof(VehicleData));
            printf("All values reset to zero\r\n");
            break;

        case 'd':  // Toggle dynamic simulation
            OBD2.dynamic_simulation = !OBD2.dynamic_simulation;
            printf("Dynamic simulation %s\r\n", OBD2.dynamic_simulation ? "ENABLED" : "DISABLED");
            break;

        case 't':  // Do a test
        	OBD2.Do_Send_Test = 1;
            printf("Send Testing Requests\r\n");
            break;

        case '0':
        	printf("Resetting CAN1\r\n");
        	HAL_CAN_ErrorCallback(&hcan1);
        	break;

        case 'p':
        	OBD2.PrintLevel = (OBD2.PrintLevel + 1) % 8;  // Cycle through 0-3;
        	printf("Print Level: %02X\r\n", OBD2.PrintLevel);
        	break;

        case 'y':  // Enable Toyota corolla frames
            	OBD2.IsToyotaCorolla = !OBD2.IsToyotaCorolla;           //autogenerated Frames for Toyota corolla
            	printf("Toyota Corolla Canbus Frames %s\r\n", OBD2.IsToyotaCorolla ? "Enabled" : "Disabled");
        	break;

        case 'f':  // Toggle Ignoring Flow Control (FC) frames
            	OBD2.IgnoreFC = !OBD2.IgnoreFC;
            	printf("Flow Control %s\r\n", OBD2.IgnoreFC ? "IGNORED (non-compliant)" : "ENABLED (compliant)");
        	break;

        case 'h':  // Help
        	printf("\e[%dm", 32);  //Green);
            printf("\nAvailable Commands:\r\n");
            printf("  s - Show status\r\n");
            printf("  r - Reset all values\r\n");
            printf("  d - Toggle dynamic simulation\r\n");
            printf("  h - Show this help\r\n");
            printf("  t - sending OBD2 samples\r\n");
            printf("  p - print OBD2 req/res\r\n");
            printf("  f - Toggle ignoring Flow Control frames\r\n");
            printf("  0 - Reset CAN1 (simulate bus-off recovery)\r\n");
            printf("\e[%dm", 37);  //
            break;

        default:
            printf("Unknown command '%c'. Type 'h' for help\r\n", cmd);
            break;
    }
}


void OBD2_Transaction_Print(void)
{
    // Print last transaction
	int ErrPercent = (100*OBD2.NErr+1)/(OBD2.NReq+1);
	long NonOBD2 = OBD2.NRx - OBD2.NReq;
    printf("Transactions: %ld, Err: %ld(%d%%), Other: %ld\r\n", OBD2.NReq, OBD2.NErr, ErrPercent, NonOBD2);
    if(OBD2.NReq == 0)
    	return;

    printf("Last Transaction:\r\n");
    PrintPaket("\e[32m  Rx", OBD2.RxPacket.header.StdId, OBD2.RxPacket.data, OBD2.RxPacket.header.DLC);
    PrintPaket("\e[37m  Tx", OBD2.TxPacket.header.StdId, OBD2.TxPacket.data, OBD2.TxPacket.header.DLC);

}

void OBD2_CANBus_Print()
 {
	// Print CAN bus status
    printf("CAN Bus Configuration:\r\n");

	uint32_t can_baudrate = Get_CAN_BaudRate(&hcan1);
    uint32_t can_clock = HAL_RCC_GetPCLK1Freq();
    printf("  Clock: %lu Hz\r\n", can_clock);
	printf("CAN Baudrate: %lu kbps\r\n", can_baudrate / 1000);
	printf("CAN Tx Mailboxes Free: %ld\r\n",
			HAL_CAN_GetTxMailboxesFreeLevel(&hcan1));
	printf("CAN Rx FIFO0 Messages Pending: %ld\r\n",
			HAL_CAN_GetRxFifoFillLevel(&hcan1, CAN_RX_FIFO0));

    // Print CAN bus configuration
    //uint32_t ts1 = ((hcan1.Init.TimeSeg1 >> CAN_BTR_TS1_Pos) & 0xF) + 1;
    //uint32_t ts2 = ((hcan1.Init.TimeSeg2 >> CAN_BTR_TS2_Pos) & 0x7) + 1;
    //uint32_t time_quanta = 1 + ts1 + ts2;
    //uint32_t can_baudrate = can_clock / (hcan1.Init.Prescaler * time_quanta);

   // printf("  Prescaler: %lu\r\n", hcan1.Init.Prescaler);
   // printf("  Time Quanta: %lu (Sync=1, BS1=%lu, BS2=%lu)\r\n", time_quanta, ts1, ts2);
   // printf("  Baudrate: %lu kbps\r\n\n", can_baudrate / 1000);

}

//===============================================================================================
void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
	// Optional: handle errors; try to recover from BUS-OFF
	if (HAL_CAN_GetError(hcan) & HAL_CAN_ERROR_BOF)
	{
		printf("\e[31mCAN1 Bus is OFF. Reseted.\r\n\e[37m");

		HAL_CAN_Stop(hcan);
		HAL_Delay(10);
		HAL_CAN_Start(hcan);
	}
}

