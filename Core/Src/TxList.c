/*
 * TxList.c
 *
 *  Created on: May 4, 2026
 *      Author: R
 */

#include <string.h>
#include "TxList.h"

TTxPacketList TxPacket_List = {0};

// Initialize a TOBD2_Data structure with the given parameters
void TOBD2_Data_Init(TOBD2_Data *pOBD2Data, uint8_t service_id, uint8_t pid, uint8_t *data, uint8_t data_len)
{
    pOBD2Data->service_id = service_id;
    pOBD2Data->pid = pid;                 //
    memcpy(pOBD2Data->Data , data, data_len);
    pOBD2Data->Len = data_len + 2;   //
}

TOBD2_Data* TTxPacketList_Add(uint16_t StdId, uint8_t *data, uint8_t data_len)
{
	TOBD2_Data *pOBD2Data = TTxPacketList_GetEmpty();
	if(pOBD2Data == NULL)
		return pOBD2Data;
	pOBD2Data->IsUID = 1;
	pOBD2Data->StdId = StdId;
    pOBD2Data->service_id = 0;
    pOBD2Data->pid = 0;                 //
    memcpy(pOBD2Data->Data , data, data_len);
    pOBD2Data->Len = data_len;   //
    return pOBD2Data;
}


// Push a packet to the TxPacket_List, return 0 on success, -1 if buffer is full
int TTxPacketList_Push(TOBD2_Data *pOBD2Data) {
	if ((TxPacket_List.Write + 1) % PACKET_LIST_SIZE == TxPacket_List.Read)
		return -1; // Buffer full

	TxPacket_List.Packet[TxPacket_List.Write] = *pOBD2Data;
	TxPacket_List.Write = (TxPacket_List.Write + 1) % PACKET_LIST_SIZE;
	return 0;
}

// Pop a packet from the TxPacket_List, return NULL if buffer is empty
TOBD2_Data* TTxPacketList_Pop()
{
	if (TxPacket_List.Read == TxPacket_List.Write)
		return NULL; // Buffer empty

	TOBD2_Data *packet = &TxPacket_List.Packet[TxPacket_List.Read];
	TxPacket_List.Read = (TxPacket_List.Read + 1) % PACKET_LIST_SIZE;
	return packet;
}

// Get an empty packet slot for writing, return NULL if buffer is full
TOBD2_Data * TTxPacketList_GetEmpty()
{
	if ((TxPacket_List.Write + 1) % PACKET_LIST_SIZE == TxPacket_List.Read)
		return NULL; // Buffer full

	TOBD2_Data *packet = &TxPacket_List.Packet[TxPacket_List.Write];
	TxPacket_List.Write = (TxPacket_List.Write + 1) % PACKET_LIST_SIZE;
	return packet;
}
