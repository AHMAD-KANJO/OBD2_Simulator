/*
 * obd2.h
 *
 *  Created on: Aug 10, 2025
 *      Author: R
 */

#ifndef CAN_OBD2_H
#define CAN_OBD2_H

#include "main.h"
#include "TxList.h"
//#include "can.h"

// OBD-II CAN IDs (11-bit)
#define OBD2_REQUEST_ID    0x7DF  // Broadcast request ID
#define OBD2_RESPONSE_ID   0x7E8  // ECU response ID
#define OBD2_FLOWCONTROL_ID   0x7E0  // ECU FC ID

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
#define OBD2_PID_SUPPORTED              0x00    // Supported PIDs 0x01-0x20 bitmap
#define OBD2_PID_SUPPORTED2             0x20   // Supported PIDs 0x21-0x40 bitmap
#define OBD2_PID_SUPPORTED3             0x40   // Supported PIDs 0x41-0x60 bitmap
#define OBD2_PID_SUPPORTED4             0x60   // Supported PIDs 0x61-0x80 bitmap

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
#define OBD2_PID_OBDType               0x1C  //
#define OBD2_PID_FuelType              0x51  //


//define Negative Response Codes
#define OBD2_ERR_NEGATIVE_RESPONSE 0x7F
#define OBD2_ERR_GENERAL_REJECT 0x10
#define OBD2_ERR_SERVICE_NOT_SUPPORTED 0x11
#define OBD2_ERR_SUBFUNCTION_NOT_SUPPORTED 0x12
#define OBD2_ERR_INCORRECT_MESSAGE_LENGTH_OR_INVALID_FORMAT 0x13

#define OBD2_ERR_INCORRECT_OR_UNSUPPORTED_PARMETER 0x14
#define OBD2_ERR_BUSY_REPEAT_REQUEST 0x21
#define OBD2_ERR_CONDITIONS_NOT_CORRECT 0x22
#define OBD2_ERR_REQUEST_OUT_OF_RANGE 0x31
#define OBD2_ERR_SECURITY_ACCESS_DENIED 0x33


//Supported pid in 0x00 data
#define OBD2_SUPPORTED_0 ((1 << (OBD2_PID_ENGINE_LOAD-1)) | (1 << (OBD2_PID_COOLANT_TEMP-1)) | (1 << (OBD2_PID_SHORT_TERM_FUEL_TRIM-1)) | \
		(1 << (OBD2_PID_LONG_TERM_FUEL_TRIM-1)) )

#define OBD2_SUPPORTED_1 ((1 << (OBD2_PID_ENGINE_RPM-9)) | (1 << (OBD2_PID_VEHICLE_SPEED-9)) | (1 << (OBD2_PID_INTAKE_AIR_TEMP-9)) | \
		 (1 << (OBD2_PID_MAF_AIR_FLOW-9)) )

#define OBD2_SUPPORTED_2 ((1 << (OBD2_PID_THROTTLE_POSITION-17)) | (1 << (OBD2_PID_O2_VOLTAGE-17)) )
#define OBD2_SUPPORTED_3 (0)


typedef struct {
	int PrintLevel;            //0=none, 1=errors only, 2=basic info, 3=verbose debug
	int Do_Send_Test;          //If 1, the simulator will send a series of test requests to itself on startup to demonstrate functionality. Set to 0 to skip test requests.
	int dynamic_simulation;    //If 1, the simulator will update values over time to simulate a running vehicle. If 0, values will remain static.
	int IgnoreFC;                //If 0, the simulator will wait for Flow Control (FC) frames from the tester before sending consecutive frames in a long response. If 0, it will send all frames without waiting (not compliant with ISO-TP, but useful for testing).
	int IsToyotaCorolla;        //If 1, the simulator will send Toyota Corolla specific frames in addition to standard OBD-II frames.
	uint32_t NRx,NReq;             //Number of requests processed
	uint32_t NErr;             //Number of frame Errors (e.g. invalid format, unsupported PID)
	struct{
	CAN_RxHeaderTypeDef header;
	uint8_t data[8];
	} RxPacket;   //Used for debug and log, not for actual CAN transmission/reception
	struct{
	CAN_TxHeaderTypeDef header;
	uint8_t data[8];
	} TxPacket;   //Used for debug and log, not for actual CAN transmission/reception
}TOBD2;

extern TOBD2 OBD2;


/*
#define OBD2_SUPPORTED_4 ((1 << (OBD2_PID_ENGINE_LOAD-1)) | (1 << (OBD2_PID_COOLANT_TEMP-1)) | (1 << (OBD2_PID_SHORT_TERM_FUEL_TRIM-1)) | \
		(1 << (OBD2_PID_LONG_TERM_FUEL_TRIM-1)) | (1 << (OBD2_PID_ENGINE_RPM-1)) | (1 << (OBD2_PID_VEHICLE_SPEED-1)) | \
		(1 << (OBD2_PID_INTAKE_AIR_TEMP-1)) | (1 << (OBD2_PID_MAF_AIR_FLOW-1)) | (1 << (OBD2_PID_THROTTLE_POSITION-1)) | \
		(1 << (OBD2_PID_O2_VOLTAGE-1)) | (1 << (OBD2_PID_FUEL_PRESSURE-1)) | (1 << (OBD2_PID_FUEL_LEVEL-1)) | \
		(1 << (OBD2_PID_BAROMETRIC_PRESSURE-1)) | (1 << (OBD2_PID_CONTROL_MODULE_VOLTAGE-1)) | (1 << (OBD2_PID_AMBIENT_AIR_TEMP-1)) | \
		)
*/

// Function prototypes
void Print_SIM_Screen(void);
void OBD2_Init(void);
int OBD2_ProcessRequest(CAN_RxHeaderTypeDef *rx_header, uint8_t *rx_data);
int OBD2_PushResponse(uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len);
int OBD2_PushRequest(uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len);
void OBD2_SendNegativeResponse(uint8_t service_id, uint8_t error_code);
void OBD2_SimulateData(void);
void Send_OBD2_Request(uint8_t pid);
void Print_Simulator_Status();
void Handle_UART_Command(uint8_t cmd);

int OBD_SendLongResponse(TOBD2_Data *pOBD2Data);

int HAL_CAN1_AddTxMessage(char* Title, const CAN_TxHeaderTypeDef *pHeader, const uint8_t aData[], uint32_t *pTxMailbox);

//used for debug
void Send_Test_Requests();
extern int Do_Send_Test;

void TxPacketList_Send();

// CAN error callback
void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan);

void PrintPaket(char* Title, uint32_t pid, const uint8_t* data, int Len);

void OBD2_Transaction_Print(void);

#endif /* CAN_OBD2_H */

