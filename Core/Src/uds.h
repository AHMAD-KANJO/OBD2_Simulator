/*
 * uds.h
 *
 *  Created on: Nov 11, 2026
 *      Author: R
 */

#ifndef SRC_UDS_H_
#define SRC_UDS_H_

#include <stdint.h>
#include <stm32f4xx_hal.h>

/* Simulating ECU Specific Nodes IDs (Standard 11-bit OBD/UDS Layout) */
#define UDS_REQUEST_ID               0x7E0  // ID Tester sends requests to
#define UDS_RESPONSE_ID              0x7E8  // ID ECU transmits responses on


/* Core UDS Service Identifiers (ISO 14229) */
#define UDS_SID_DIAG_CONTROL         0x10   // Diagnostic Session Control
#define UDS_SID_READ_DATA_BY_ID      0x22   // Read Data By Identifier
#define UDS_SID_SECURITY_ACCESS      0x27   // Security Access
#define UDS_SID_WRITE_DATA_BY_ID     0x2E
#define UDS_SID_TESTER_PRESENT       0x3E   // Tester Present


/* Negative Response Codes (NRC) */
#define UDS_NRC_SUBFUNCTION_NOT_SUPP 0x12
#define UDS_NRC_INCORRECT_LENGTH     0x13
#define UDS_NRC_CONDITIONS_NOT_CORR  0x22
#define UDS_NRC_REQUEST_OUT_OF_RANGE 0x31
#define UDS_NRC_SECURITY_DENIED      0x33
#define UDS_NRC_INVALID_KEY          0x35


//external variables
 extern uint8_t uds_current_session; // Default Session
 extern uint8_t uds_security_unlocked; // 0=Locked, 1=Unlocked (Level 1)


void UDS_Sim_Init(CAN_HandleTypeDef* hcan);

int UDS_HandleRequest(CAN_RxHeaderTypeDef *rx_header, uint8_t *rx_data);

void UDS_SendNegativeResponse(uint8_t service_id, uint8_t nrc);

int UDS_HandleSessionControl(uint8_t sub_function);

int UDS_HandleSecurityAccess(uint8_t sub_function, uint8_t *rx_data, uint8_t len);

int UDS_HandleReadDataById(uint16_t did);


#endif /* SRC_UDS_H_ */
