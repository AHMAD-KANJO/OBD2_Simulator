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

extern CAN_HandleTypeDef hcan1;

// Simulated vehicle data
typedef struct {
    float engine_load;          // Percentage (0-100)
    uint8_t coolant_temp;       // Degrees Celsius (-40 to 215)
    int8_t short_term_fuel_trim; // Percentage (-100 to 99.22)
    int8_t long_term_fuel_trim;  // Percentage (-100 to 99.22)
    uint16_t engine_rpm;        // RPM (0-16383.75)
    uint8_t vehicle_speed;      // km/h (0-255)
    uint8_t intake_air_temp;    // Degrees Celsius (-40 to 215)
    float maf_air_flow;         // g/s (0-655.35)
    uint8_t throttle_position;  // Percentage (0-100)
    float o2_voltage;           // Volts (0-1.275)
    uint16_t fuel_pressure;     // kPa (0-765)
    uint8_t fuel_level;         // Percentage (0-100)
    uint8_t barometric_pressure; // kPa (0-255)
    float control_module_voltage; // Volts (0-65.535)
    uint8_t ambient_air_temp;   // Degrees Celsius (-40 to 215)
} VehicleData;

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
    .ambient_air_temp = 25
};

int Do_Send_Test = 1;                //first time will be sent
int Stop_Tx_5Sec = 0;
int dynamic_simulation = 0;

uint32_t NReq = 0;
CAN_TxHeaderTypeDef tx_header = {0};
uint8_t tx_data[8] = {0};
CAN_RxHeaderTypeDef rx_header = {0};
uint8_t rx_data[8] = {0};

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
  * @brief Process incoming OBD-II request
  */
int OBD2_ProcessRequest(CAN_RxHeaderTypeDef *rx_header, uint8_t *rx_data) {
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

    switch (service_id) {
        case OBD2_SERVICE_CURRENT_DATA:
            switch (pid) {
                case OBD2_PID_ENGINE_LOAD: {
                    uint8_t data = (uint8_t)(vehicle.engine_load * 2.55f);
                    OBD2_SendResponse(service_id, pid, &data, 1);
                    break;
                }
                case OBD2_PID_COOLANT_TEMP: {
                    uint8_t data = vehicle.coolant_temp + 40;
                    OBD2_SendResponse(service_id, pid, &data, 1);
                    break;
                }
                case OBD2_PID_ENGINE_RPM: {
                    uint16_t rpm = (uint16_t)(vehicle.engine_rpm / 0.25f);
                    uint8_t data[2] = { (uint8_t)(rpm >> 8), (uint8_t)rpm };
                    OBD2_SendResponse(service_id, pid, data, 2);
                    break;
                }
                case OBD2_PID_VEHICLE_SPEED: {
                    OBD2_SendResponse(service_id, pid, &vehicle.vehicle_speed, 1);
                    break;
                }
                case OBD2_PID_THROTTLE_POSITION: {
                    OBD2_SendResponse(service_id, pid, &vehicle.throttle_position, 1);
                    break;
                }
                case OBD2_PID_FUEL_LEVEL: {
                    OBD2_SendResponse(service_id, pid, &vehicle.fuel_level, 1);
                    break;
                }
                // Add more PIDs as needed
                default:
                    // Send negative response
                    uint8_t data[3] = {0x7F, service_id, 0x11}; // Service not supported
                    OBD2_SendResponse(0x7F, service_id, data, 3);
                    break;
            }
            break;

        // Add other services as needed
        default:
            // Send negative response
            uint8_t data[3] = {0x7F, service_id, 0x11}; // Service not supported
            OBD2_SendResponse(0x7F, service_id, data, 3);
            break;
    }

    NReq++;
    return 0;
}

/**
  * @brief Send OBD-II response
  */
void OBD2_SendResponse(uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len) {
    uint32_t tx_mailbox;

    // Prepare response header
    tx_header.StdId = OBD2_RESPONSE_ID;
    tx_header.ExtId = 0;
    tx_header.IDE = CAN_ID_STD;
    tx_header.RTR = CAN_RTR_DATA;
    tx_header.DLC = data_len + 3; // Service + PID + data
    tx_header.TransmitGlobalTime = DISABLE;

    // Prepare response data
    tx_data[0] = 0x06; // Number of additional bytes (service + PID + 4 data bytes)
    tx_data[1] = service_id + 0x40; // Response service ID
    tx_data[2] = pid;
    memcpy(&tx_data[3], data, data_len);

    // Send response
    int Err = HAL_CAN_AddTxMessage(&hcan1, &tx_header, tx_data, &tx_mailbox);
    if(Err)
    	{
    	  printf("CAN %s Err: %d\r\n", "Send Response", Err);
    	return;
    	}

}

/**
  * @brief Simulate changing vehicle data
  */
void OBD2_SimulateData(void) {
    // Simple simulation - adjust values based on conditions
    static uint32_t last_update = 0;
    uint32_t now = HAL_GetTick();

    if (now - last_update < 500) { // Update every 100ms
        return;
    }
    last_update = now;

    // Simulate engine behavior based on throttle
    float throttle_factor = vehicle.throttle_position / 100.0f;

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

    // Random small variations
    vehicle.throttle_position += (rand() % 3) - 1;
    if (vehicle.throttle_position > 100) vehicle.throttle_position = 100;
    if (vehicle.throttle_position < 0) vehicle.throttle_position = 0;

}



// CAN Receive Callback
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
    if (hcan == &hcan1) {

    	HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin, GPIO_PIN_RESET);
        HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data);
        int Err = OBD2_ProcessRequest(&rx_header, rx_data);



        if(Err)
        	return;

//        	printf("Request Error: %d\r\n");
//        else
//        	printf("Request %x OK\r\n", rx_data[2]);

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

    int Level = HAL_CAN_GetTxMailboxesFreeLevel(&hcan1);
    if(Level < 3)
    {
    	printf( "Tx Fifo Level: %d\r\n", Level);
    	if(Level == 0)
    		return;

    }

    // Send request
    if (HAL_CAN_AddTxMessage(&hcan1, &tx_header, tx_data, &tx_mailbox) != HAL_OK) {
    	printf( "CAN TX Error\r\n");
    } else {
        printf( "Sent PID: 0x%02X\r\n", pid);
    }
}

void Delay(uint32_t Ms)
{
	uint32_t X = Ms*1000;
	//while(X--);
	while(HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) < 3);
}

void Send_Test_Requests()
{
	uint32_t Ms = 1000;
	Send_OBD2_Request(0x11);   Delay(Ms);

	uint8_t service_id = 0x01;
    uint8_t data = (uint8_t)(vehicle.engine_load * 2.55f);
    OBD2_SendResponse(service_id, OBD2_PID_ENGINE_LOAD, &data, 1);   Delay(Ms);

    data = vehicle.coolant_temp + 40;
    OBD2_SendResponse(service_id, OBD2_PID_COOLANT_TEMP, &data, 1);   Delay(Ms);

    uint16_t rpm = (uint16_t)(vehicle.engine_rpm / 0.25f);
    uint8_t data2[2] = { (uint8_t)(rpm >> 8), (uint8_t)rpm };
    OBD2_SendResponse(service_id, OBD2_PID_ENGINE_RPM, data2, 2);   Delay(Ms);

    OBD2_SendResponse(service_id, OBD2_PID_VEHICLE_SPEED, &vehicle.vehicle_speed, 1);  Delay(Ms);

    OBD2_SendResponse(service_id, OBD2_PID_THROTTLE_POSITION, &vehicle.throttle_position, 1);  Delay(Ms);

    OBD2_SendResponse(service_id, OBD2_PID_FUEL_LEVEL, &vehicle.fuel_level, 1);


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
    printf("  Supported PIDs: 01-20, 21-40, 41-60\r\n\n");

    // Print current simulated values
    printf("Current Values:\r\n");
    printf("  Engine RPM: %d\r\n", vehicle.engine_rpm);
    printf("  Vehicle Speed: %d km/h\r\n", vehicle.vehicle_speed);
    printf("  Coolant Temp: %d °C\r\n", vehicle.coolant_temp);
    printf("  Throttle Position: %d%%\r\n", vehicle.throttle_position);
    printf("  Fuel Level: %d%%\r\n\n", vehicle.fuel_level);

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

void Print_New_Rx_Packet()
{
	static uint32_t NRx = 0;
	if(NRx == NReq)
		return;

	NRx = NReq;
    PrintPaket("New Rx", rx_header.StdId, rx_data, rx_header.DLC);

}

//=============================================================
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

        case 'a':  // Toggle dynamic simulation
            Do_Send_Test = 1;
            printf("Send Testing Requests\r\n");
            break;

        case 'p':  // Toggle dynamic simulation
            Stop_Tx_5Sec = !Stop_Tx_5Sec;
            printf("Auto Tx Send 5Sec : %s\r\n", (Stop_Tx_5Sec)? "OFF":"ON");
            break;
        case 'h':  // Help
            printf("\nAvailable Commands:\r\n");
            printf("  s - Show status\r\n");
            printf("  r - Reset all values\r\n");
            printf("  d - Toggle dynamic simulation\r\n");
            printf("  h - Show this help\r\n");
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


