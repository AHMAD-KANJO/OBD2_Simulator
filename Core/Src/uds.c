/*
 * uds.c
 *
 *  Created on: Nov 11, 2026
 *      Author: R
 */

#include <string.h>
#include "uds.h"
#include "obd2.h"
#include "sim.h"  //for Vehicle


 uint8_t uds_current_session = 0x01; // Default Session
 uint8_t uds_security_unlocked = 0x00; // 0=Locked, 1=Unlocked (Level 1)


/**
  * @brief Sending negative response to UDS (Negative Response)
  */
void UDS_SendNegativeResponse(uint8_t service_id, uint8_t nrc) {
    uint8_t data[2];
    data[0] = service_id;
    data[1] = nrc;
    // Protocol UDS replies SID = 0x7F in case of error
    OBD2_PushRequest(0x7F, 0x00, data, 2);
    //We will modify ID later in OBD_SendLongResponse basing on SID type
}

/**
  * @brief Handle session control (Diagnostic Session Control 0x10)
  */
int UDS_HandleSessionControl(uint8_t sub_function) {
    uint8_t response_data[2];

    if (sub_function == 0x01 || sub_function == 0x02 || sub_function == 0x03) {
        uds_current_session = sub_function;
        response_data[0] = sub_function;
        response_data[1] = 0x00; // Dummy timers P2

        // الرد الإيجابي في UDS يكون (Service ID + 0x40)
        OBD2_PushRequest(UDS_SID_DIAG_CONTROL + 0x40, 0x00, response_data, 2);
        return 0;
    } else {
        UDS_SendNegativeResponse(UDS_SID_DIAG_CONTROL, UDS_NRC_SUBFUNCTION_NOT_SUPP);
        return -1;
    }
}

/**
  * @brief Processing security access (Security Access 0x27)
  */
int UDS_HandleSecurityAccess(uint8_t sub_function, uint8_t *rx_data, uint8_t len) {
    uint8_t response_data[4];

    // To request Key
    if (sub_function == 0x01) {
        response_data[0] = 0x01;
        response_data[1] = 0x5A; // Seed Dummy Byte 1
        response_data[2] = 0xA5; // Seed Dummy Byte 2
        OBD2_PushRequest(UDS_SID_SECURITY_ACCESS + 0x40, 0x00, response_data, 3);
        return 0;
    }
    // To verify Key (2 pair))
    else if (sub_function == 0x02) {
        // Dummy key based on equ (Seed + 1) -> 0x5AA5 + 1 = 0x5AA6
        uint16_t key = (rx_data[4] << 8) | rx_data[5];
        if (key == 0x5AA6) {
            uds_security_unlocked = 1; // Key is OK
            response_data[0] = 0x02;
            OBD2_PushRequest(UDS_SID_SECURITY_ACCESS + 0x40, 0x00, response_data, 1);
            return 0;
        } else {
            UDS_SendNegativeResponse(UDS_SID_SECURITY_ACCESS, UDS_NRC_INVALID_KEY);
            return -1;
        }
    }

    UDS_SendNegativeResponse(UDS_SID_SECURITY_ACCESS, UDS_NRC_SUBFUNCTION_NOT_SUPP);
    return -1;
}
//===============================================================================================
/**
  * @brief (Read Data By Identifier 0x22)
  */
int UDS_HandleReadDataById(uint16_t did) {
    uint8_t response_data[20];

    // Simulate reading VIN through DID known  0xF190
    if (did == 0xF190) {
        if (uds_current_session == 0x01) { //Prevent reading in a virtual session as a real simulation
            UDS_SendNegativeResponse(UDS_SID_READ_DATA_BY_ID, UDS_NRC_CONDITIONS_NOT_CORR);
            return -1;
        }
        uint8_t vin[17] = "1HGBH41JXMN109186"; // Code of Corrolla VIN
        response_data[0] = 0xF1;
        response_data[1] = 0x90;
        memcpy(&response_data[2], vin, 17);
        OBD2_PushRequest(UDS_SID_READ_DATA_BY_ID + 0x40, 0x00, response_data, 19);
        return 0;
    }
    //Simulate RPM through DID customized  0x2201
    else if (did == 0x2201) {
        if (!uds_security_unlocked) { //Prevent reading if session is locked
            UDS_SendNegativeResponse(UDS_SID_READ_DATA_BY_ID, UDS_NRC_SECURITY_DENIED);
            return -1;
        }
        uint16_t rpm = (uint16_t)(vehicle.engine_rpm * 4); // ٌPM value
        response_data[0] = 0x22;
        response_data[1] = 0x01;
        response_data[2] = (uint8_t)(rpm >> 8);
        response_data[3] = (uint8_t)rpm;
        OBD2_PushRequest(UDS_SID_READ_DATA_BY_ID + 0x40, 0x00, response_data, 4);
        return 0;
    }

    UDS_SendNegativeResponse(UDS_SID_READ_DATA_BY_ID, 0x31); // Request Out Of Range
    return -1;
}
//===========================================================================================================
// Parses inbound transport layer segments passing downstream to services
int OBD2_UDS_ProcessRequest(/*CAN_RxHeaderTypeDef *rx_header,*/ uint8_t *rx_data)
{
//	/* UDS supporting */
//	if (rx_header->StdId != UDS_REQUEST_ID)
//		return -1; //Not UDS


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




