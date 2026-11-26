
#ifndef MAIN_H
#define MAIN_H

#if 0
#define __IO

typedef enum
{
    DISABLE = 0U,
    ENABLE = !DISABLE
} FunctionalState;

/**
  * @brief  CAN Tx message header structure definition
  */
typedef struct
{
    uint32_t StdId;    /*!< Specifies the standard identifier.
                            This parameter must be a number between Min_Data = 0 and Max_Data = 0x7FF. */

    uint32_t ExtId;    /*!< Specifies the extended identifier.
                            This parameter must be a number between Min_Data = 0 and Max_Data = 0x1FFFFFFF. */

    uint32_t IDE;      /*!< Specifies the type of identifier for the message that will be transmitted.
                            This parameter can be a value of @ref CAN_identifier_type */

    uint32_t RTR;      /*!< Specifies the type of frame for the message that will be transmitted.
                            This parameter can be a value of @ref CAN_remote_transmission_request */

    uint32_t DLC;      /*!< Specifies the length of the frame that will be transmitted.
                            This parameter must be a number between Min_Data = 0 and Max_Data = 8. */

    FunctionalState TransmitGlobalTime; /*!< Specifies whether the timestamp counter value captured on start
                            of frame transmission, is sent in DATA6 and DATA7 replacing pData[6] and pData[7].
                            @note: Time Triggered Communication Mode must be enabled.
                            @note: DLC must be programmed as 8 bytes, in order these 2 bytes are sent.
                            This parameter can be set to ENABLE or DISABLE. */

} CAN_TxHeaderTypeDef;

/**
  * @brief  CAN Rx message header structure definition
  */
typedef struct
{
    uint32_t StdId;    /*!< Specifies the standard identifier.
                            This parameter must be a number between Min_Data = 0 and Max_Data = 0x7FF. */

    uint32_t ExtId;    /*!< Specifies the extended identifier.
                            This parameter must be a number between Min_Data = 0 and Max_Data = 0x1FFFFFFF. */

    uint32_t IDE;      /*!< Specifies the type of identifier for the message that will be transmitted.
                            This parameter can be a value of @ref CAN_identifier_type */

    uint32_t RTR;      /*!< Specifies the type of frame for the message that will be transmitted.
                            This parameter can be a value of @ref CAN_remote_transmission_request */

    uint32_t DLC;      /*!< Specifies the length of the frame that will be transmitted.
                            This parameter must be a number between Min_Data = 0 and Max_Data = 8. */

    uint32_t Timestamp; /*!< Specifies the timestamp counter value captured on start of frame reception.
                            @note: Time Triggered Communication Mode must be enabled.
                            This parameter must be a number between Min_Data = 0 and Max_Data = 0xFFFF. */

    uint32_t FilterMatchIndex; /*!< Specifies the index of matching acceptance filter element.
                            This parameter must be a number between Min_Data = 0 and Max_Data = 0xFF. */

} CAN_RxHeaderTypeDef;


//

typedef void CAN_TypeDef ;
typedef int CAN_InitTypeDef ;
typedef int HAL_CAN_StateTypeDef ;

typedef struct

{
    CAN_TypeDef* Instance;                 /*!< Register base address */

    CAN_InitTypeDef             Init;                      /*!< CAN required parameters */

    __IO HAL_CAN_StateTypeDef   State;                     /*!< CAN communication state */

    __IO uint32_t               ErrorCode;                 /*!< CAN Error code.
                                                                This parameter can be a value of @ref CAN_Error_Code */


} CAN_HandleTypeDef;

#else
#include "stm32f4xx_hal.h"
#endif //0

















#endif  //MAIN_H