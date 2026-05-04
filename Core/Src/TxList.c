/*
 * TxList.c
 *
 *  Created on: May 4, 2026
 *      Author: R
 */

#include <string.h>
#include "TxList.h"

TTxPacketList TxPacket_List = {0};


// Push a packet to the TxPacket_List, return 0 on success, -1 if buffer is full
int TTxPacketList_Push(TOBD2_Data *pOBD2Data) {
	if ((TxPacket_List.Write + 1) % 16 == TxPacket_List.Read)
		return -1; // Buffer full

	TxPacket_List.Packet[TxPacket_List.Write] = *pOBD2Data;
	TxPacket_List.Write = (TxPacket_List.Write + 1) % 16;
	return 0;
}

// Pop a packet from the TxPacket_List, return NULL if buffer is empty
TOBD2_Data* TTxPacketList_Pop()
{
	if (TxPacket_List.Read == TxPacket_List.Write)
		return NULL; // Buffer empty

	TOBD2_Data *packet = &TxPacket_List.Packet[TxPacket_List.Read];
	TxPacket_List.Read = (TxPacket_List.Read + 1) % 16;
	return packet;
}

// Get an empty packet slot for writing, return NULL if buffer is full
TOBD2_Data * TTxPacketList_GetEmpty()
{
	if ((TxPacket_List.Write + 1) % 16 == TxPacket_List.Read)
		return NULL; // Buffer full

	TOBD2_Data *packet = &TxPacket_List.Packet[TxPacket_List.Write];
	TxPacket_List.Write = (TxPacket_List.Write + 1) % 16;
	return packet;
}
