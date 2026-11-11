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
	uint8_t IsUID;  //1 if this packet is a UID packet, 0 otherwise
	uint16_t StdId;  //Standard ID for CAN
	}TOBD2_Data;

#define PACKET_LIST_SIZE 64
#define PACKET_INDEX_INC(index) ((index + 1) & (PACKET_LIST_SIZE-1))

// Circular buffer for OBD2 responses to be sent
typedef struct TTxPacketList{
	TOBD2_Data Packet[PACKET_LIST_SIZE];
	int Read;
	int Write;
}TTxPacketList;



extern TTxPacketList TxPacket_List;


void TOBD2_Data_Init(TOBD2_Data *pOBD2Data, uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len);
TOBD2_Data* TTxPacketList_Add(uint16_t StdId, uint8_t *data, uint8_t data_len);

int TTxPacketList_Push(TOBD2_Data *pOBD2Data);

TOBD2_Data* TTxPacketList_Pop();

TOBD2_Data * TTxPacketList_GetEmpty();




#endif /* SRC_TXLIST_H_ */
