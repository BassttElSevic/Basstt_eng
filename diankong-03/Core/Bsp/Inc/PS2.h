#ifndef DIANKONG_03_PS2_H
#define DIANKONG_03_PS2_H

#pragma once
#include "main.h"
#include "spi.h"

#ifdef __cplusplus
class PS2 {
public:
    PS2(SPI_HandleTypeDef* hspi, GPIO_TypeDef* cs_port, uint16_t cs_pin);

    // 初始化PS2手柄
    void init();

    // 读取
    void read(uint8_t* tx_buf, uint8_t* rx_buf);

    // 接收
    uint8_t get(uint8_t data);

private:
    SPI_HandleTypeDef* m_hspi;
    GPIO_TypeDef* m_csPort;
    uint16_t m_csPin;
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

    void PS2_Read(uint8_t* tx_buf, uint8_t* rx_buf);
    uint8_t PS2_Get(uint8_t data);
    void PS2_Init(void);  // 添加PS2初始化的C接口函数

#ifdef __cplusplus
}
#endif


#endif // DIANKONG_03_PS2_H
