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
extern CAN_HandleTypeDef hcan1;  //defined in main.c

struct TTxPacketList{
	TOBD2_Data Packet[16];
	int Read;
	int Write;
}TxPacket_List = {0};

int TTxPacketList_Push(TOBD2_Data *pOBD2Data) {
	if ((TxPacket_List.Write + 1) % 16 == TxPacket_List.Read)
		return -1; // Buffer full

	TxPacket_List.Packet[TxPacket_List.Write] = *pOBD2Data;
	TxPacket_List.Write = (TxPacket_List.Write + 1) % 16;
	return 0;
}

TOBD2_Data* TTxPacketList_Pop()
{
	if (TxPacket_List.Read == TxPacket_List.Write)
		return NULL; // Buffer empty

	TOBD2_Data *packet = &TxPacket_List.Packet[TxPacket_List.Read];
	TxPacket_List.Read = (TxPacket_List.Read + 1) % 16;
	return packet;
}

TOBD2_Data * TTxPacketList_GetEmpty()
{
	if ((TxPacket_List.Write + 1) % 16 == TxPacket_List.Read)
		return NULL; // Buffer full

	TOBD2_Data *packet = &TxPacket_List.Packet[TxPacket_List.Write];
	TxPacket_List.Write = (TxPacket_List.Write + 1) % 16;
	return packet;
}

/**
 * @brief Send all pending OBD-II responses in the TxPacket_List
 */
void TxPacketList_Send()
{
	while (TxPacket_List.Read != TxPacket_List.Write) {
		TOBD2_Data *packet = &TxPacket_List.Packet[TxPacket_List.Read];
		OBD_SendLongResponse(packet);
		TxPacket_List.Read = (TxPacket_List.Read + 1) % 16;
	}
}
//============================================================================
static VehicleData vehicle = {
    .engine_load = 45.0f,
    .coolant_temp = 85,
    .short_term_fuel_trim = 2,
    .long_term_fuel_trim = -1,
    .engine_rpm = 1500,
    .vehicle_speed = 0,
    .intake_air_temp = 35,
    .maf_air_flow = 12.5f,
    .throttle_position = 18,
    .o2_voltage = 0.45f,
    .fuel_pressure = 350,
    .fuel_level = 75,
    .barometric_pressure = 101,
    .control_module_voltage = 13.8f,
    .ambient_air_temp = 25,
    .engine_total_hours = 3600*365*3,    // Engine running time in seconds
    .odometer_km = 5000,           // Odometer in kilometers
    .dtc_codes = {1,2,3,4},          // Stored DTC codes
    .dtc_count = 1              // Number of active DTCs

};


struct {
	int PrintLevel;
}OBD2 = {1};

int Do_Send_Test = 1;                //first time will be sent
int dynamic_simulation = 0;

uint32_t NReq = 0;
CAN_TxHeaderTypeDef tx_header = {0};
uint8_t tx_data[8] = {0};
CAN_RxHeaderTypeDef rx_header = {0};
uint8_t rx_data[8] = {0};


//
void TOBD2_Data_Init(TOBD2_Data *pOBD2Data, uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len)
{
    pOBD2Data->service_id = service_id | 0x40;
    pOBD2Data->pid = pid;                 //
    memcpy(pOBD2Data->Data , data, data_len);
    pOBD2Data->Len = data_len + 2;   //
}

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
    // Configure CAN filter for OBD-II messages
	 uint32_t can_baudrate = Get_CAN_BaudRate(&hcan1);
	printf("CAN Baudrate: %lu kbps\r\n", can_baudrate / 1000);

    CAN_FilterTypeDef filter;
    filter.FilterBank = 0;
    filter.FilterMode = CAN_FILTERMODE_IDMASK;
    filter.FilterScale = CAN_FILTERSCALE_32BIT;
    filter.FilterIdHigh = OBD2_REQUEST_ID << 5; // STDID[10:0] shifted left by 5
    filter.FilterIdLow = 0;
    filter.FilterMaskIdHigh = 0x7FF << 5; // Match all 11 bits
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
    //TOBD2_Data OBD2Data = {0};
    //TOBD2_Data_Init(&OBD2Data, OBD2_SERVICE_DIAG_TROUBLE_CODES, 0x00, response_data, data_length);
    //OBD_SendLongResponse(&OBD2Data);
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
        case OBD2_PID_TIME: // Engine Total Hours (custom 0x7F)
        {
            uint64_t hours = vehicle.engine_total_hours / 3600; // Convert seconds to hours

//        	response_data[0] = OBD2_SERVICE_VEHICLE_INFO + 0x40;
//        	response_data[1] = pid;
//            for (int i = 0; i < 8; i++) {
//                response_data[i+2] = (hours >> (56 - i*8)) & 0xFF;
//            }
//            data_length = 8+2;
//            OBD_SendLongResponse(response_data, data_length);

            data_length = 8;
            for (int i = 0; i < data_length; i++) {
                            response_data[i] = (hours >> (56 - i*8)) & 0xFF;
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

        case OBD2_PID_DTC: // DTC Count and Details (custom 0x01)
            response_data[0] = vehicle.dtc_count;
            // Additional DTC info can be added here
            data_length = 1;
            break;

		//Vehicle Identification Number (VIN)
		case OBD2_PID_VIN: {

			uint8_t vin[17] = "1HGBH41JXMN109186"; // Example VIN
			data_length = 17;
			memcpy(response_data, vin, 17);
			PrintPaket("VIN", pid, response_data, data_length);
			break;
		}

        default:
            // Send negative response for unsupported custom PIDs
        	//payload c
            uint8_t neg_response[1] = {OBD2_ERR_SUBFUNCTION_NOT_SUPPORTED};  // Sub-function not supported
            OBD2_PushResponse(OBD2_ERR_NEGATIVE_RESPONSE, OBD2_SERVICE_VEHICLE_INFO, neg_response, 1);
            ///TOBD2_Data OBD2Data = {0};
            //TOBD2_Data_Init(&OBD2Data, OBD2_ERR_NEGATIVE_RESPONSE, OBD2_SERVICE_VEHICLE_INFO, neg_response, 1);
            //OBD_SendLongResponse(&OBD2Data);
            return -1;
    }

    //OBD2_SendResponse(OBD2_SERVICE_VEHICLE_INFO + 0x40, pid, response_data, data_length);
    OBD2_PushResponse(OBD2_SERVICE_VEHICLE_INFO, pid, response_data, data_length);
    //TOBD2_Data OBD2Data = {0};
    //TOBD2_Data_Init(&OBD2Data, OBD2_SERVICE_VEHICLE_INFO, pid, response_data, data_length);
    //OBD_SendLongResponse(&OBD2Data);
    return 0;

}


/*
* @brief Handle Mode 01 (Current Data) requests
 */
int OBD2_HandleCurrentData(uint8_t pid)
{
	uint8_t service_id = OBD2_SERVICE_CURRENT_DATA;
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
	case OBD2_PID_LONG_TERM_FUEL_TRIM:
		response_data[0] = (uint8_t) ((vehicle.long_term_fuel_trim + 100) * 255
				/ 200);
		data_length = 1;
		break;
		// Add cases for other PIDs as needed

	default:
		// Send negative response for unsupported PIDs
		//payload c
		uint8_t neg_response[1] = { OBD2_ERR_SUBFUNCTION_NOT_SUPPORTED }; // Sub-function not supported
		OBD2_PushResponse(OBD2_ERR_NEGATIVE_RESPONSE,	OBD2_SERVICE_CURRENT_DATA, neg_response, 1);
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
    if (rx_header->StdId != OBD2_REQUEST_ID) {
        return -1;
    }

    // Minimum OBD-II request is 3 bytes: #bytes, mode, PID
    if (rx_header->DLC < 3) {
        return 1;
    }

    uint8_t service_id = rx_data[1];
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
		uint8_t data[1] = { OBD2_ERR_SERVICE_NOT_SUPPORTED }; // Service not supported
		OBD2_PushResponse(OBD2_ERR_NEGATIVE_RESPONSE, service_id, data, 1);
		//OBD2_SendResponse(OBD2_ERR_NEGATIVE_RESPONSE, service_id, data, 1);
		Err = -1;
		break;
	}

	if(Err)
	{
		if (OBD2.PrintLevel > 0)
			printf("Error handling service 0x%02X, PID 0x%02X: %d\r\n",
					service_id, pid, Err);
	}

    NReq++;
    return Err;
}


/**  * @brief Push OBD-II response to transmission buffer
 * @return 0 on success, -1 if buffer is full
 */
int OBD2_PushResponse(uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len)
{
	TOBD2_Data *pOBD2Data = TTxPacketList_GetEmpty();
	if (pOBD2Data == NULL) {
		if (OBD2.PrintLevel > 0)
			printf("Response buffer full, cannot push response\r\n");
		return -1; // Buffer full
	}

	TOBD2_Data_Init(pOBD2Data, service_id, pid, data, data_len);
	return 0;
}

/**
  * @brief Send OBD-II response
  */
void _OBD2_SendResponse(uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len)
{
    uint32_t tx_mailbox;

    // Prepare response header
    tx_header.StdId = OBD2_RESPONSE_ID;
    tx_header.ExtId = 0;
    tx_header.IDE = CAN_ID_STD;
    tx_header.RTR = CAN_RTR_DATA;
    tx_header.DLC = 8; // Service + PID + data
    tx_header.TransmitGlobalTime = DISABLE;

    // Prepare response data
    tx_data[0] = data_len + 2; // Number of additional bytes (service + PID + 4 data bytes)
    tx_data[1] = service_id + 0x40; // Response service ID
    tx_data[2] = pid;
    memcpy(&tx_data[3], data, data_len);

    // Send response
    HAL_CAN1_AddTxMessage("OBD2 Response", &tx_header, tx_data, &tx_mailbox);

}


void OBD2_SendNegativeResponse(uint8_t service_id, uint8_t error_code) {
	uint8_t data[1] = { error_code }; // Error code
	OBD2_SendResponse(OBD2_ERR_NEGATIVE_RESPONSE, service_id, data, 1);
}
//============================================================================================
// Wrapper for HAL_CAN_AddTxMessage with logging
int HAL_CAN1_AddTxMessage(char* Title, const CAN_TxHeaderTypeDef *pHeader,
                                       const uint8_t aData[], uint32_t *pTxMailbox)
{
	int Err = HAL_CAN_AddTxMessage(&hcan1, pHeader, aData, pTxMailbox);
	if (Err)
	{
		if(OBD2.PrintLevel > 0)
		   printf("%s Error: %d\r\n", Title, Err);
		return Err;
	}

	if(OBD2.PrintLevel > 2)
	   PrintPaket("Tx", pHeader->StdId, aData, pHeader->DLC);

	return Err;

}
//============================================================================================
// === TX (send >8B ISO-TP frame) ===
int OBD_SendLongResponse(TOBD2_Data *pOBD2Data)
{
	int Err;
    CAN_TxHeaderTypeDef txh;
    uint8_t buf[8];
    uint32_t mbx;

    txh.StdId = OBD2_RESPONSE_ID;    // ECU response ID
    txh.IDE   = CAN_ID_STD;
    txh.RTR   = CAN_RTR_DATA;
    txh.DLC   = 8;

    uint8_t *data = (uint8_t*) pOBD2Data;
    uint16_t len = pOBD2Data->Len;

    if (len <= 7) {
        // Single frame
        buf[0] = len;
        memcpy(&buf[1], data, len);
        Err = HAL_CAN1_AddTxMessage("Single Frame",&txh, buf, &mbx);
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
    Err = HAL_CAN1_AddTxMessage("First Frame", &txh, buf, &mbx);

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
        Err = HAL_CAN1_AddTxMessage("CFrame", &txh, buf, &mbx);
        if(Err)
        	{
			return Err;
		    }
        offset += chunk;
        sn++;
        if(OBD2.PrintLevel > 2)
           PrintPaket("CFrame", txh.StdId, buf, chunk+1);
        HAL_Delay(2); // inter-frame delay (~ separation time)
    }

    return 0;
}

/**
  * @brief Simulate changing vehicle data
  */
void OBD2_SimulateData(void) {
    // Simple simulation - adjust values based on conditions
    static uint32_t last_update = 0;
    uint32_t now = HAL_GetTick();

    if (now - last_update < 500) { // Update every 500ms
        return;
    }
    last_update = now;

    float delta_time = (now - last_update) / 1000.0f; // Convert to seconds
    // Update engine runtime (convert milliseconds to seconds)
    vehicle.engine_total_hours += (uint64_t)(delta_time);



    // Update odometer based on speed (km/h to km/100ms)
    if (vehicle.vehicle_speed > 0) {
        float distance = (vehicle.vehicle_speed * delta_time) / 3600.0f;
        vehicle.odometer_km += (uint32_t)(distance * 1000); // Convert to meters
    }

    // Random small variations
    vehicle.throttle_position += (rand() % 3) - 1;
    if (vehicle.throttle_position > 100) vehicle.throttle_position = 100;
    if (vehicle.throttle_position < 0) vehicle.throttle_position = 0;

    // Simulate engine behavior based on throttle
    float throttle_factor = vehicle.throttle_position / 100.0f;

    // Random parameter variations
    vehicle.vehicle_speed += (uint8_t)(10 * throttle_factor);
    if(vehicle.vehicle_speed > 0)
    	vehicle.vehicle_speed -= 1;   //resistance

    // Engine RPM (idle at 800, max at 6000)
    vehicle.engine_rpm = 800 + (uint16_t)(5200 * throttle_factor);

    // Engine load roughly follows throttle
    vehicle.engine_load = 10.0f + 70.0f * throttle_factor;

    // Coolant temp stabilizes around 85-95 when running
    if (vehicle.engine_rpm > 1000) {
        if (vehicle.coolant_temp < 85) vehicle.coolant_temp++;
        else if (vehicle.coolant_temp > 95) vehicle.coolant_temp--;
    } else {
        // Cool down when idling
        if (vehicle.coolant_temp > 80) vehicle.coolant_temp--;
    }

    // Randomize fuel trims slightly
    vehicle.short_term_fuel_trim = -5 + (rand() % 10);
    vehicle.long_term_fuel_trim = -3 + (rand() % 6);

    // Simulate MAF based on RPM and throttle
    vehicle.maf_air_flow = 2.0f + (vehicle.engine_rpm / 500.0f) * throttle_factor;

    // Simulate O2 sensor voltage
    vehicle.o2_voltage = 0.1f + 0.8f * throttle_factor;



    // Random DTC generation (1% chance every minute)
    if ((now % 60000) < 100 && vehicle.dtc_count < 4) {
        if (rand() % 100 == 0) {
            // Generate random DTC (P0xxx format)
            vehicle.dtc_codes[vehicle.dtc_count++] = 0x1000 + (rand() % 0x0FFF);
            printf("New DTC generated: P%04X\r\n", (uint16_t) vehicle.dtc_codes[vehicle.dtc_count-1]);
        }
    }

}

//=====================================================================

// CAN Receive Callback
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
	if (hcan != &hcan1)
		return;  // Only handle messages for our CAN instance

	HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data);
	if (OBD2.PrintLevel > 1)
		PrintPaket("RX", rx_header.StdId, rx_data, rx_header.DLC);

	int Err = OBD2_ProcessRequest(&rx_header, rx_data);

	if (Err)
	{
		if (OBD2.PrintLevel > 0)
		    printf("Request Error: %d\r\n", Err);
	}

}

//===========================================================================================================
/**
  * @brief Send OBD-II request via CAN
  * @param pid The Parameter ID to request
  */
void Send_OBD2_Request(uint8_t pid) {
    CAN_TxHeaderTypeDef tx_header;
    uint8_t tx_data[8];
    uint32_t tx_mailbox;

    // Prepare CAN header
    tx_header.StdId = OBD2_REQUEST_ID;
    tx_header.ExtId = 0;
    tx_header.IDE = CAN_ID_STD;
    tx_header.RTR = CAN_RTR_DATA;
    tx_header.DLC = 8;  // Standard OBD-II request length
    tx_header.TransmitGlobalTime = DISABLE;

    // Prepare OBD-II request data
    tx_data[0] = 0x02;  // Number of additional bytes
    tx_data[1] = 0x01;  // Service 01 (Current data)
    tx_data[2] = pid;    // PID to request
    memset(&tx_data[3], 0x55, 5); // Padding

    // Send request
    HAL_CAN1_AddTxMessage("OBD2 Request", &tx_header, tx_data, &tx_mailbox);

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

    OBD2_HandleVehicleInfo(OBD2_PID_ENGINE_LOAD);  Delay(Ms);

    OBD2_HandleVehicleInfo(OBD2_PID_COOLANT_TEMP);  Delay(Ms);
    OBD2_HandleVehicleInfo(OBD2_PID_ENGINE_RPM);  Delay(Ms);
    OBD2_HandleVehicleInfo(OBD2_PID_VEHICLE_SPEED);  Delay(Ms);
    OBD2_HandleVehicleInfo(OBD2_PID_THROTTLE_POSITION);  Delay(Ms);
    OBD2_HandleVehicleInfo(OBD2_PID_FUEL_LEVEL);  Delay(Ms);

    OBD2_HandleVehicleInfo(OBD2_PID_TIME);  Delay(Ms);

}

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

void PrintPaket(char* Title, uint32_t pid, uint8_t* data, int Len)
{
	printf("%s %x[%d]: ", Title, (uint16_t) pid, Len);
    for (int i = 0; i < Len; ++i)
    	printf("%x ", data[i]);
    printf("\r\n");
}
//=========================================================================
void Print_Simulator_Status(void) {
    // Clear terminal (optional)
    printf("\033[2J\033[H");  // ANSI escape codes to clear screen

    // Print header
    printf("========================================\r\n");
    printf("      OBD-II Simulator for STM32F4      \r\n");
    printf("      Version: 1.0.0                    \r\n");
    printf("      Copyright 17/4/2026               \r\n");
    printf("========================================\r\n\n");

    // Print CAN bus configuration
    uint32_t can_clock = HAL_RCC_GetPCLK1Freq();
    uint32_t ts1 = ((hcan1.Init.TimeSeg1 >> CAN_BTR_TS1_Pos) & 0xF) + 1;
    uint32_t ts2 = ((hcan1.Init.TimeSeg2 >> CAN_BTR_TS2_Pos) & 0x7) + 1;
    uint32_t time_quanta = 1 + ts1 + ts2;
    uint32_t can_baudrate = can_clock / (hcan1.Init.Prescaler * time_quanta);

    printf("CAN Bus Configuration:\r\n");
    printf("  Clock: %lu Hz\r\n", can_clock);
    printf("  Prescaler: %lu\r\n", hcan1.Init.Prescaler);
    printf("  Time Quanta: %lu (Sync=1, BS1=%lu, BS2=%lu)\r\n", time_quanta, ts1, ts2);
    printf("  Baudrate: %lu kbps\r\n\n", can_baudrate / 1000);

    // Print simulator status
    printf("Simulator Status:\r\n");
    printf("  Mode: %s\r\n", (vehicle.engine_rpm > 1000) ? "RUNNING" : "IDLE");
    //printf("  Supported PIDs: 01-20, 21-40, 41-60\r\n\n");

    // Print current simulated values
    printf("Current Values:\r\n");
    printf("  Engine RPM: %d\r\n", vehicle.engine_rpm);
    printf("  Vehicle Speed: %d km/h\r\n", vehicle.vehicle_speed);
    printf("  Coolant Temp: %d °C\r\n", vehicle.coolant_temp);
    printf("  Throttle Position: %d%%\r\n", vehicle.throttle_position);
    printf("  Fuel Level: %d%%\r\n", vehicle.fuel_level);

    printf("  Odometer: %ld km\r\n", vehicle.odometer_km);
    printf("  Time: %ld-%ld sec\r\n\n", (uint32_t)(vehicle.engine_total_hours>>32), (uint32_t)vehicle.engine_total_hours);

    // Print last transaction
    printf("Transactions: %ld\r\n", NReq);
    if(NReq>0)
    {
    printf("Last Transaction:\r\n");
    PrintPaket("  Rx", rx_header.StdId, rx_data, rx_header.DLC);
    PrintPaket("  Tx", tx_header.StdId, tx_data, tx_header.DLC);
    }

    // Print help footer
    printf("Commands: s=status, r=reset, d=toggle dyn, h=help\r\n");
    printf("========================================\r\n");
}

void Handle_UART_Command(uint8_t cmd)
{
    switch (cmd) {
    case 's':  // Status
    case ' ':  // Status
            Print_Simulator_Status();
            break;

        case 'r':  // Reset
            memset(&vehicle, 0, sizeof(VehicleData));
            printf("All values reset to zero\r\n");
            break;

        case 'd':  // Toggle dynamic simulation
            dynamic_simulation = !dynamic_simulation;
            printf("Dynamic simulation %s\r\n", dynamic_simulation ? "ENABLED" : "DISABLED");
            break;

        case 't':  // Do a test
            Do_Send_Test = 1;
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

        case 'h':  // Help
            printf("\nAvailable Commands:\r\n");
            printf("  s - Show status\r\n");
            printf("  r - Reset all values\r\n");
            printf("  d - Toggle dynamic simulation\r\n");
            printf("  h - Show this help\r\n");
            printf("  t - sending OBD2 samples\r\n");
            printf("  p - print OBD2 req/res\r\n");
            printf("  0 - Reset CAN1 (simulate bus-off recovery)\r\n");
            break;

        default:
            printf("Unknown command '%c'. Type 'h' for help\r\n", cmd);
            break;
    }
}

void OBD2_Short_Print()
{
    printf("Thr: %d, RPM= %d, Temp= %d\r\n", vehicle.throttle_position, vehicle.engine_rpm, vehicle.coolant_temp);
}
//===============================================================================================
void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
	// Optional: handle errors; try to recover from BUS-OFF
	if (HAL_CAN_GetError(hcan) & HAL_CAN_ERROR_BOF)
	{
		printf("CAN1 Bus is OFF. Reseted.\r\n");

		HAL_CAN_Stop(hcan);
		HAL_Delay(10);
		HAL_CAN_Start(hcan);
	}
}

