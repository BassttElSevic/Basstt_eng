///
// Created by 20852 on 2025/10/12.
//

#ifndef C8T6_PS2_H
#define C8T6_PS2_H

#pragma once
#include "main.h"
#include "spi.h"

#ifdef __cplusplus
extern "C" {
#endif

// Initialize PS2 driver with SPI handle and chip-select pin
void PS2_Init(SPI_HandleTypeDef* hspi, GPIO_TypeDef* cs_port, uint16_t cs_pin);

// Read a 9-byte PS2 frame. If tx_buf is NULL, 0x00 will be sent. rx_buf can be NULL.
void PS2_Read(const uint8_t* tx_buf, uint8_t* rx_buf);

// Transfer one byte over SPI without toggling CS; returns the received byte.
uint8_t PS2_Get(uint8_t data);

#ifdef __cplusplus
}
#endif


#endif //C8T6_PS2_H