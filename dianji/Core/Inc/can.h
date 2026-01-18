/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.h
  * @brief   This file contains all the function prototypes for
  *          the can.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __CAN_H__
#define __CAN_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern CAN_HandleTypeDef hcan1;

extern CAN_HandleTypeDef hcan2;

/* USER CODE BEGIN Private defines */
#define CAN_FILTER(x) ((x) << 3)

#define CAN_FIFO_0 (0 << 2)
#define CAN_FIFO_1 (1 << 2)
 

#define CAN_STDID (0 << 1)
#define CAN_EXTID (1 << 1)
 

#define CAN_DATA_TYPE 0
#define CAN_REMOTE_TYPE 1





typedef struct 
{
    CAN_RxHeaderTypeDef Header;
    uint8_t Data[8];
} Struct_CAN_Rx_Buffer; //can recieved 
 
/**
 * @brief CAN tongxing huitiao de jirgouti
 *
 */
typedef void (*CAN_Call_Back)(Struct_CAN_Rx_Buffer *);
 
/**
 * @brief CAN tongxing chuli jiegouti
 *
 */
typedef struct
{
    CAN_HandleTypeDef *CAN_Handler;
    Struct_CAN_Rx_Buffer Rx_Buffer;
    CAN_Call_Back Callback_Function;
} Struct_CAN_Manage_Object;



//extern Struct_CAN_Manage_Object CAN1_Manage_Object = {0};
//extern Struct_CAN_Manage_Object CAN2_Manage_Object = {0};



void can_filter_mask_config(CAN_HandleTypeDef *hcan, uint8_t Object_Para, uint32_t ID, uint32_t Mask_ID);

void CAN_Init(CAN_HandleTypeDef *hcan, CAN_Call_Back Callback_Function);

uint8_t CAN_Send_Data(CAN_HandleTypeDef *hcan, uint16_t ID, uint8_t *Data, uint16_t Length);

void CAN_Motor_Call_Back(Struct_CAN_Rx_Buffer *Rx_Buffer);

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);

void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan);


extern uint8_t CAN1_0x0a0_Tx_Data[8];
extern uint8_t CAN1_0x1ff_Tx_Data[8];
extern uint8_t CAN1_0x200_Tx_Data[8];
extern uint8_t CAN1_0x2ff_Tx_Data[8];
extern uint8_t CAN1_0xxf1_Tx_Data[8];
extern uint8_t CAN1_0xxf2_Tx_Data[8];
extern uint8_t CAN1_0xxf3_Tx_Data[8];
extern uint8_t CAN1_0xxf4_Tx_Data[8];
extern uint8_t CAN1_0xxf5_Tx_Data[8];
extern uint8_t CAN1_0xxf6_Tx_Data[8];
extern uint8_t CAN1_0xxf7_Tx_Data[8];
extern uint8_t CAN1_0xxf8_Tx_Data[8];



/* USER CODE END Private defines */

void MX_CAN1_Init(void);
void MX_CAN2_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __CAN_H__ */

