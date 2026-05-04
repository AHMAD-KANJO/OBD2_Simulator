/*
 * TxList.h
 *
 *  Created on: May 4, 2026
 *      Author: R
 */

#ifndef SRC_TXLIST_H_
#define SRC_TXLIST_H_

#include <stdint.h>

//OBD2 Payload
typedef struct TOBD2_Data{
	uint8_t service_id;
	uint8_t pid;
	uint8_t Data[255];
	uint8_t Len;
}TOBD2_Data;

// Circular buffer for OBD2 responses to be sent
typedef struct TTxPacketList{
	TOBD2_Data Packet[16];
	int Read;
	int Write;
}TTxPacketList;



extern TTxPacketList TxPacket_List;


void TOBD2_Data_Init(TOBD2_Data *pOBD2Data, uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len);

int TTxPacketList_Push(TOBD2_Data *pOBD2Data);

TOBD2_Data* TTxPacketList_Pop();

TOBD2_Data * TTxPacketList_GetEmpty();




#endif /* SRC_TXLIST_H_ */
