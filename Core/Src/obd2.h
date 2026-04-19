/*
 * obd2.h
 *
 *  Created on: Aug 10, 2025
 *      Author: R
 */

#ifndef CAN_OBD2_H
#define CAN_OBD2_H

#include "main.h"
//#include "can.h"

// OBD-II CAN IDs (11-bit)
#define OBD2_REQUEST_ID    0x7DF  // Broadcast request ID
#define OBD2_RESPONSE_ID   0x7E8  // ECU response ID

// OBD-II Service IDs
#define OBD2_SERVICE_CURRENT_DATA       0x01
#define OBD2_SERVICE_FREEZE_FRAME       0x02
#define OBD2_SERVICE_DIAG_TROUBLE_CODES 0x03
#define OBD2_SERVICE_CLEAR_DTCS         0x04
#define OBD2_SERVICE_O2_SENSOR_TEST     0x05
#define OBD2_SERVICE_ONBOARD_TEST       0x06
#define OBD2_SERVICE_PENDING_DTCS       0x07
#define OBD2_SERVICE_CONTROL_OPERATION  0x08
#define OBD2_SERVICE_VEHICLE_INFO       0x09
#define OBD2_SERVICE_PERM_DTCS          0x0A

// OBD-II Parameter IDs (PIDs)
#define OBD2_PID_SUPPORTED             0x00   // Supported PIDs 0x01-0x20 bitmap
#define OBD2_PID_VIN 		           0x02   //Vehicle Identification Number (VIN)
#define OBD2_PID_ENGINE_LOAD           0x04
#define OBD2_PID_COOLANT_TEMP          0x05
#define OBD2_PID_SHORT_TERM_FUEL_TRIM  0x06
#define OBD2_PID_LONG_TERM_FUEL_TRIM   0x07
#define OBD2_PID_ENGINE_RPM            0x0C
#define OBD2_PID_VEHICLE_SPEED         0x0D
#define OBD2_PID_INTAKE_AIR_TEMP       0x0F
#define OBD2_PID_MAF_AIR_FLOW          0x10
#define OBD2_PID_THROTTLE_POSITION     0x11
#define OBD2_PID_O2_VOLTAGE            0x14
#define OBD2_PID_FUEL_PRESSURE         0x23
#define OBD2_PID_FUEL_LEVEL            0x2F
#define OBD2_PID_BAROMETRIC_PRESSURE   0x33
#define OBD2_PID_CONTROL_MODULE_VOLTAGE 0x42
#define OBD2_PID_AMBIENT_AIR_TEMP      0x46
#define OBD2_PID_TIME         		   0x7F  // Engine total hours - 8 bytes (custom PID)
#define OBD2_PID_ODOMETER     		   0xA6  // Odometer - 4 bytes (custom PID)
#define OBD2_PID_DTC                   0x01  // Diagnostic Trouble Codes - variable length

//Supported pid in 0x00 data
#define OBD2_SUPPORTED_0 ((1 << (OBD2_PID_ENGINE_LOAD-1)) | (1 << (OBD2_PID_COOLANT_TEMP-1)) | (1 << (OBD2_PID_SHORT_TERM_FUEL_TRIM-1)) | \
		(1 << (OBD2_PID_LONG_TERM_FUEL_TRIM-1)) )

#define OBD2_SUPPORTED_1 ((1 << (OBD2_PID_ENGINE_RPM-9)) | (1 << (OBD2_PID_VEHICLE_SPEED-9)) | (1 << (OBD2_PID_INTAKE_AIR_TEMP-9)) | \
		 (1 << (OBD2_PID_MAF_AIR_FLOW-9)) )

#define OBD2_SUPPORTED_2 ((1 << (OBD2_PID_THROTTLE_POSITION-17)) | (1 << (OBD2_PID_O2_VOLTAGE-17)) )
#define OBD2_SUPPORTED_3 (0)


/*
#define OBD2_SUPPORTED_4 ((1 << (OBD2_PID_ENGINE_LOAD-1)) | (1 << (OBD2_PID_COOLANT_TEMP-1)) | (1 << (OBD2_PID_SHORT_TERM_FUEL_TRIM-1)) | \
		(1 << (OBD2_PID_LONG_TERM_FUEL_TRIM-1)) | (1 << (OBD2_PID_ENGINE_RPM-1)) | (1 << (OBD2_PID_VEHICLE_SPEED-1)) | \
		(1 << (OBD2_PID_INTAKE_AIR_TEMP-1)) | (1 << (OBD2_PID_MAF_AIR_FLOW-1)) | (1 << (OBD2_PID_THROTTLE_POSITION-1)) | \
		(1 << (OBD2_PID_O2_VOLTAGE-1)) | (1 << (OBD2_PID_FUEL_PRESSURE-1)) | (1 << (OBD2_PID_FUEL_LEVEL-1)) | \
		(1 << (OBD2_PID_BAROMETRIC_PRESSURE-1)) | (1 << (OBD2_PID_CONTROL_MODULE_VOLTAGE-1)) | (1 << (OBD2_PID_AMBIENT_AIR_TEMP-1)) | \
		)
*/

// Function prototypes
void OBD2_Init(void);
int OBD2_ProcessRequest(CAN_RxHeaderTypeDef *rx_header, uint8_t *rx_data);
void OBD2_SendResponse(uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len);
void OBD2_SimulateData(void);
void Send_OBD2_Request(uint8_t pid);
void Print_Simulator_Status();
void Handle_UART_Command(uint8_t cmd);
void OBD_SendLongResponse(uint8_t *data, uint16_t len);

//used for debug
void Send_Test_Requests();
extern int Do_Send_Test;

#endif /* CAN_OBD2_H */

