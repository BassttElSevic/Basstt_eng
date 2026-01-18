#include "ps2.h"
#include "main.h"
#include "spi.h"

// 微秒延时函数
static void Delay_us(uint32_t us) {
    uint32_t delay = (HAL_RCC_GetHCLKFreq() / 8000000 * us);
    while (delay--);
}

// PS2初始化
void PS2_Init(void) {
    // 初始化CS引脚为输出
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = PS2_CS_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(PS2_CS_PORT, &GPIO_InitStruct);

    // 初始状态
    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_SET);
    HAL_Delay(100);
}

// SPI传输（发送并接收一个字节）
uint8_t PS2_SPI_TransmitReceive(uint8_t data) {
    uint8_t received = 0;
    HAL_SPI_TransmitReceive(&hspi1, &data, &received, 1, HAL_MAX_DELAY);
    return received;
}

// 短轮询
void PS2_ShortPoll(void) {
    uint8_t tx_cmd[] = {0x01, 0x42, 0x00, 0x00, 0x00};
    uint8_t rx_data[5] = {0};

    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_RESET);
    Delay_us(16);

    for (int i = 0; i < 5; i++) {
        rx_data[i] = PS2_SPI_TransmitReceive(tx_cmd[i]);
        Delay_us(10);
    }

    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_SET);
    Delay_us(16);
    // 为避免未使用变量警告，添加一个虚拟使用
    (void)rx_data;
}

// 进入配置模式
void PS2_EnterConfig(void) {
    uint8_t tx_cmd[] = {0x01, 0x43, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00};
    uint8_t rx_data[9] = {0};

    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_RESET);
    Delay_us(16);

    for (int i = 0; i < 9; i++) {
        rx_data[i] = PS2_SPI_TransmitReceive(tx_cmd[i]);
        Delay_us(10);
    }

    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_SET);
    Delay_us(16);
    // 为避免未使用变量警告，添加一个虚拟使用
    (void)rx_data;
}

// 设置为模拟模式
void PS2_TurnOnAnalogMode(void) {
    uint8_t tx_cmd[] = {0x01, 0x44, 0x00, 0x01, 0x03, 0x00, 0x00, 0x00, 0x00};
    uint8_t rx_data[9] = {0};

    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_RESET);
    Delay_us(16);

    for (int i = 0; i < 9; i++) {
        rx_data[i] = PS2_SPI_TransmitReceive(tx_cmd[i]);
        Delay_us(10);
    }

    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_SET);
    Delay_us(16);
    // 为避免未使用变量警告，添加一个虚拟使用
    (void)rx_data;
}

// 退出配置模式
void PS2_ExitConfig(void) {
    uint8_t tx_cmd[] = {0x01, 0x43, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    uint8_t rx_data[9] = {0};

    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_RESET);
    Delay_us(16);

    for (int i = 0; i < 9; i++) {
        rx_data[i] = PS2_SPI_TransmitReceive(tx_cmd[i]);
        Delay_us(10);
    }

    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_SET);
    Delay_us(16);
    // 为避免未使用变量警告，添加一个虚拟使用
    (void)rx_data;
}

// 配置手柄初始化
void PS2_SetInit(void) {
    for (int i = 0; i < 5; i++) {
        PS2_ShortPoll();
        Delay_us(100);
    }

    PS2_EnterConfig();
    Delay_us(100);
    PS2_TurnOnAnalogMode();
    Delay_us(100);
    PS2_ExitConfig();
    Delay_us(100);

    for (int i = 0; i < 3; i++) {
        PS2_ShortPoll();
        Delay_us(100);
    }
}

// 读取手柄数据
uint8_t PS2_ReadData(PS2_Controller_t *controller) {
    uint8_t tx_data[9] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    uint8_t rx_data[9] = {0};
    uint16_t buttons = 0;

    // 开始通信
    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_RESET);
    Delay_us(16);

    // 发送/接收数据
    for (int i = 0; i < 9; i++) {
        rx_data[i] = PS2_SPI_TransmitReceive(tx_data[i]);
        Delay_us(10);
    }

    HAL_GPIO_WritePin(PS2_CS_PORT, PS2_CS_PIN, GPIO_PIN_SET);
    Delay_us(16);

    // 检查连接状态
    controller->mode = rx_data[1];
    if (rx_data[1] != 0x41 && rx_data[1] != 0x73 && rx_data[1] != 0x79) {
        controller->connected = 0;
        return 0;
    }
    controller->connected = 1;

    // 解析数据
    buttons = ~((rx_data[4] << 8) | rx_data[3]);

    controller->select = (buttons >> 0) & 0x01;
    controller->l3 = (buttons >> 1) & 0x01;
    controller->r3 = (buttons >> 2) & 0x01;
    controller->start = (buttons >> 3) & 0x01;
    controller->up = (buttons >> 4) & 0x01;
    controller->right = (buttons >> 5) & 0x01;
    controller->down = (buttons >> 6) & 0x01;
    controller->left = (buttons >> 7) & 0x01;
    controller->l2 = (buttons >> 8) & 0x01;
    controller->r2 = (buttons >> 9) & 0x01;
    controller->l1 = (buttons >> 10) & 0x01;
    controller->r1 = (buttons >> 11) & 0x01;
    controller->triangle = (buttons >> 12) & 0x01;
    controller->circle = (buttons >> 13) & 0x01;
    controller->cross = (buttons >> 14) & 0x01;
    controller->square = (buttons >> 15) & 0x01;

    controller->rx = rx_data[5];
    controller->ry = rx_data[6];
    controller->lx = rx_data[7];
    controller->ly = rx_data[8];

    return 1;
}