#ifndef INC_MOTOR_CONTROL_H
#define INC_MOTOR_CONTROL_H

#include "main.h"

// 电机编号定义
typedef enum {
    MOTOR_1 = 0,
    MOTOR_2,
    MOTOR_3,
    MOTOR_4,
    MOTOR_COUNT
} MotorID;

// 电机方向定义
typedef enum {
    MOTOR_STOP = 0,
    MOTOR_FORWARD,
    MOTOR_BACKWARD
} MotorDirection;

// 运动模式定义
typedef enum {
    MOVE_STOP = 0,          // 停止
    MOVE_FORWARD,           // 前进
    MOVE_BACKWARD,          // 后退
    MOVE_LEFT,              // 左平移
    MOVE_RIGHT,             // 右平移
    MOVE_ROTATE_LEFT,       // 左旋转
    MOVE_ROTATE_RIGHT,      // 右旋转
    MOVE_DIAGONAL_FL,       // 左前斜向
    MOVE_DIAGONAL_FR,       // 右前斜向
    MOVE_DIAGONAL_BL,       // 左后斜向
    MOVE_DIAGONAL_BR        // 右后斜向
} MoveDirection;

// 电机控制结构体
typedef struct {
    GPIO_TypeDef* dir_a_port;
    uint16_t dir_a_pin;
    GPIO_TypeDef* dir_b_port;
    uint16_t dir_b_pin;
} MotorConfig;

// 运动控制函数
void Motor_Init(void);
void Motor_SetDirection(MotorID motor_id, MotorDirection direction);
void Motor_SetDirectionWithSpeed(MotorID motor_id, MotorDirection direction, uint8_t speed);
void Motor_StopAll(void);
void Motor_Move(MoveDirection move_dir, uint8_t speed);
void Motor_MoveCustom(int8_t m1_speed, int8_t m2_speed, int8_t m3_speed, int8_t m4_speed);
void Motor_MoveByJoystick(int8_t x_axis, int8_t y_axis, int8_t rotate);

#endif /* INC_MOTOR_CONTROL_H */
