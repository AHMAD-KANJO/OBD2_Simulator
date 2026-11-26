#ifndef STM32_F427_H
#define STM32_F427_H

/*
Used to define the CAN message structure and related data structures for the STM32F427 microcontroller. 
This header file includes necessary libraries and defines the structures for CAN messages, 
both for transmission and reception. for test purposes, we can use these structures to hold CAN message data and headers when sending or receiving messages.
*/

#include <stdint.h>
#include <stm32f4xx_hal_can.h>




typedef struct TCAN_Mes {
    CAN_TxHeaderTypeDef Header;
    uint8_t aData[8];
}TCAN_Mes;

typedef struct TCAN_RxMes {
    CAN_RxHeaderTypeDef Header;
    uint8_t aData[8];
}TCAN_RxMes;

typedef struct {
    struct TCAN_Mes CanMes[3];
    uint32_t TxMailbox;
}TCAN_Data;

typedef struct {
    struct TCAN_RxMes CanMes[3];
    int Count;
}TCAN_RxData;


// Global variables for CAN message data, we will use it for testing purposes, we can use these variables to hold CAN message data and headers when sending or receiving messages.
extern TCAN_RxData Can1RxData;
extern TCAN_RxData Can2RxData;
extern TCAN_Data Can1Data;
extern TCAN_Data Can2Data;

struct TCAN_Mes* HAL_CAN_GetLastTxMessage(CAN_HandleTypeDef* hcan); //This function is used to get the last transmitted CAN message, it is useful for testing purposes,



#endif // STM32_F427_H

