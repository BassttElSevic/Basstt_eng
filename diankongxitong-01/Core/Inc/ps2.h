#ifndef INC_PS2_H_
#define INC_PS2_H_

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

// PS2引脚定义
#define PS2_CS_PORT     GPIOA
#define PS2_CS_PIN      GPIO_PIN_15

// 手柄类型定义
typedef struct {
  uint8_t select : 1;
  uint8_t l3 : 1;
  uint8_t r3 : 1;
  uint8_t start : 1;
  uint8_t up : 1;
  uint8_t right : 1;
  uint8_t down : 1;
  uint8_t left : 1;

  uint8_t l2 : 1;
  uint8_t r2 : 1;
  uint8_t l1 : 1;
  uint8_t r1 : 1;
  uint8_t triangle : 1;
  uint8_t circle : 1;
  uint8_t cross : 1;
  uint8_t square : 1;

  uint8_t rx;
  uint8_t ry;
  uint8_t lx;
  uint8_t ly;

  uint8_t connected;
  uint8_t mode;
} PS2_Controller_t;

// 函数声明
void PS2_Init(void);
void PS2_SetInit(void);
uint8_t PS2_ReadData(PS2_Controller_t *controller);

// 内部使用函数声明
void PS2_ShortPoll(void);
void PS2_EnterConfig(void);
void PS2_TurnOnAnalogMode(void);
void PS2_ExitConfig(void);

#ifdef __cplusplus
}
#endif

#endif /* INC_PS2_H_ */