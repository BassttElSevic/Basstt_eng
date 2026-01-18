/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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

/* Includes ------------------------------------------------------------------*/
#include "gpio.h"
// 移除对ps2.h的包含，因为我们现在使用硬件SPI
// #include "ps2.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, M1_DIR_A_Pin|M1_DIR_B_Pin|M2_DIR_A_Pin|M2_DIR_B_Pin
                          |PS2_CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, M3_DIR_A_Pin|M3_DIR_B_Pin|M4_DIR_A_Pin|M4_DIR_B_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : M1_DIR_A_Pin M1_DIR_B_Pin M2_DIR_A_Pin M2_DIR_B_Pin
                           PS2_CS_Pin */
  GPIO_InitStruct.Pin = M1_DIR_A_Pin|M1_DIR_B_Pin|M2_DIR_A_Pin|M2_DIR_B_Pin
                          |PS2_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : M3_DIR_A_Pin M3_DIR_B_Pin M4_DIR_A_Pin M4_DIR_B_Pin */
  GPIO_InitStruct.Pin = M3_DIR_A_Pin|M3_DIR_B_Pin|M4_DIR_A_Pin|M4_DIR_B_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  // 移除对PS2_SoftwareSPI_Init的调用，因为我们要使用硬件SPI
  // PS2_SoftwareSPI_Init();

}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
