//
// Created by 20852 on 2025/10/12.
//

#include "../Inc/PS2.h"

PS2::PS2(SPI_HandleTypeDef* hspi, GPIO_TypeDef* cs_port, uint16_t cs_pin)
    : m_hspi(hspi), m_csPort(cs_port), m_csPin(cs_pin) {}

void PS2::read(uint8_t* tx_buf, uint8_t* rx_buf) {
    HAL_GPIO_WritePin(m_csPort, m_csPin, GPIO_PIN_RESET);
    HAL_Delay(1);

    for (int i = 0; i < 9; i++) {
        rx_buf[i] = get(tx_buf[i]);
        HAL_Delay(1);
    }

    HAL_GPIO_WritePin(m_csPort, m_csPin, GPIO_PIN_SET);
}

uint8_t PS2::get(uint8_t data) {
    uint8_t rx = 0;
    HAL_StatusTypeDef status = HAL_SPI_TransmitReceive(m_hspi, &data, &rx, 1, 100);
    if (status != HAL_OK) {
        // 错误处理
        __HAL_SPI_CLEAR_OVRFLAG(m_hspi);
    }
    return rx;
}

// 添加PS2初始化函数
void PS2::init() {
    // 发送进入配置模式命令
    uint8_t tx_config[9] = {0x01, 0x43, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00};
    uint8_t rx_config[9];

    HAL_GPIO_WritePin(m_csPort, m_csPin, GPIO_PIN_RESET);
    HAL_Delay(1);

    for (int i = 0; i < 9; i++) {
        rx_config[i] = get(tx_config[i]);
        HAL_Delay(1);
    }

    HAL_GPIO_WritePin(m_csPort, m_csPin, GPIO_PIN_SET);
    HAL_Delay(10);

    // 发送设置模拟模式命令
    uint8_t tx_analog[9] = {0x01, 0x44, 0x00, 0x01, 0xFE, 0x00, 0x00, 0x00, 0x00};
    uint8_t rx_analog[9];

    HAL_GPIO_WritePin(m_csPort, m_csPin, GPIO_PIN_RESET);
    HAL_Delay(1);

    for (int i = 0; i < 9; i++) {
        rx_analog[i] = get(tx_analog[i]);
        HAL_Delay(1);
    }

    HAL_GPIO_WritePin(m_csPort, m_csPin, GPIO_PIN_SET);
    HAL_Delay(10);

    // 发送退出配置模式命令
    uint8_t tx_exit[9] = {0x01, 0x43, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    uint8_t rx_exit[9];

    HAL_GPIO_WritePin(m_csPort, m_csPin, GPIO_PIN_RESET);
    HAL_Delay(1);

    for (int i = 0; i < 9; i++) {
        rx_exit[i] = get(tx_exit[i]);
        HAL_Delay(1);
    }

    HAL_GPIO_WritePin(m_csPort, m_csPin, GPIO_PIN_SET);
    HAL_Delay(10);
}

// Keep the C++ object with C++ linkage
static PS2 ps2(&hspi1, GPIOA, GPIO_PIN_4);

extern "C"{
    void PS2_Read(uint8_t* tx_buf, uint8_t* rx_buf) {
        ps2.read(tx_buf, rx_buf);
    }

    uint8_t PS2_Get(uint8_t data) {
        return ps2.get(data);
    }

    // PS2初始化的C接口函数实现
    void PS2_Init(void) {
        ps2.init();
    }
}
