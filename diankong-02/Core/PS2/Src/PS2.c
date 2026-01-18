// Created by 20852 on 2025/10/12.
// Pure C implementation for PS2 interface

#include "../Inc/PS2.h"
#include "spi.h"

// Default bindings (lazy): SPI1 and PA4 as CS
static SPI_HandleTypeDef* s_hspi = NULL;
static GPIO_TypeDef* s_csPort = GPIOA;
static uint16_t s_csPin = GPIO_PIN_4;

static inline void ensure_defaults(void)
{
    if (s_hspi == NULL) {
        // Bind to SPI1 handle by default
        s_hspi = &hspi1;
    }
    // Ensure CS is deasserted (high) before any transfer
    HAL_GPIO_WritePin(s_csPort, s_csPin, GPIO_PIN_SET);
}

void PS2_Init(SPI_HandleTypeDef* hspi, GPIO_TypeDef* cs_port, uint16_t cs_pin)
{
    if (hspi) {
        s_hspi = hspi;
    }
    if (cs_port) {
        s_csPort = cs_port;
    }
    if (cs_pin) {
        s_csPin = cs_pin;
    }
    // Bring CS high after configuration
    HAL_GPIO_WritePin(s_csPort, s_csPin, GPIO_PIN_SET);
}

static inline uint8_t ps2_xfer(uint8_t data)
{
    uint8_t rx = 0;
    HAL_SPI_TransmitReceive(s_hspi, &data, &rx, 1, 10);
    return rx;
}

void PS2_Read(const uint8_t* tx_buf, uint8_t* rx_buf)
{
    ensure_defaults();

    // Pull CS low to start frame
    HAL_GPIO_WritePin(s_csPort, s_csPin, GPIO_PIN_RESET);
    HAL_Delay(1);

    for (int i = 0; i < 9; i++) {
        uint8_t tx = tx_buf ? tx_buf[i] : 0x00;
        uint8_t rx = ps2_xfer(tx);
        if (rx_buf) {
            rx_buf[i] = rx;
        }
        HAL_Delay(1);
    }

    // Release CS high to end frame
    HAL_GPIO_WritePin(s_csPort, s_csPin, GPIO_PIN_SET);
    HAL_Delay(10);
}

uint8_t PS2_Get(uint8_t data)
{
    ensure_defaults();
    // Single byte transfer without changing CS (for use within an active frame)
    return ps2_xfer(data);
}