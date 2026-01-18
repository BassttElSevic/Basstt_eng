#include "motor_control.h"
#include <math.h>

// 电机配置数组
static MotorConfig motor_configs[MOTOR_COUNT] = {
    {M1_DIR_A_GPIO_Port, M1_DIR_A_Pin, M1_DIR_B_GPIO_Port, M1_DIR_B_Pin},  // Motor 1
    {M2_DIR_A_GPIO_Port, M2_DIR_A_Pin, M2_DIR_B_GPIO_Port, M2_DIR_B_Pin},  // Motor 2
    {M3_DIR_A_GPIO_Port, M3_DIR_A_Pin, M3_DIR_B_GPIO_Port, M3_DIR_B_Pin},  // Motor 3
    {M4_DIR_A_GPIO_Port, M4_DIR_A_Pin, M4_DIR_B_GPIO_Port, M4_DIR_B_Pin}   // Motor 4
};

/**
 * @brief 初始化所有电机
 */
void Motor_Init(void) {
    // 电机引脚已经在gpio.c中初始化，此处可以添加其他初始化代码
    Motor_StopAll();
}

/**
 * @brief 设置单个电机方向
 * @param motor_id 电机编号
 * @param direction 电机方向
 */
void Motor_SetDirection(MotorID motor_id, MotorDirection direction) {
    if (motor_id >= MOTOR_COUNT) return;

    MotorConfig* motor = &motor_configs[motor_id];

    switch (direction) {
        case MOTOR_STOP:
            HAL_GPIO_WritePin(motor->dir_a_port, motor->dir_a_pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(motor->dir_b_port, motor->dir_b_pin, GPIO_PIN_RESET);
            break;
        case MOTOR_FORWARD:
            HAL_GPIO_WritePin(motor->dir_a_port, motor->dir_a_pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(motor->dir_b_port, motor->dir_b_pin, GPIO_PIN_RESET);
            break;
        case MOTOR_BACKWARD:
            HAL_GPIO_WritePin(motor->dir_a_port, motor->dir_a_pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(motor->dir_b_port, motor->dir_b_pin, GPIO_PIN_SET);
            break;
    }
}

/**
 * @brief 停止所有电机
 */
void Motor_StopAll(void) {
    for (int i = 0; i < MOTOR_COUNT; i++) {
        Motor_SetDirection((MotorID)i, MOTOR_STOP);
    }
}

/**
 * @brief 根据运动方向控制小车
 * @param move_dir 运动方向
 * @param speed 速度 (0-100)
 */
void Motor_Move(MoveDirection move_dir, uint8_t speed) {
    // 简单实现，实际应用中可能需要PWM控制速度
    switch (move_dir) {
        case MOVE_STOP:
            Motor_StopAll();
            break;

        case MOVE_FORWARD:
            Motor_SetDirection(MOTOR_1, MOTOR_FORWARD);
            Motor_SetDirection(MOTOR_2, MOTOR_FORWARD);
            Motor_SetDirection(MOTOR_3, MOTOR_FORWARD);
            Motor_SetDirection(MOTOR_4, MOTOR_FORWARD);
            break;

        case MOVE_BACKWARD:
            Motor_SetDirection(MOTOR_1, MOTOR_BACKWARD);
            Motor_SetDirection(MOTOR_2, MOTOR_BACKWARD);
            Motor_SetDirection(MOTOR_3, MOTOR_BACKWARD);
            Motor_SetDirection(MOTOR_4, MOTOR_BACKWARD);
            break;

        case MOVE_LEFT:
            Motor_SetDirection(MOTOR_1, MOTOR_BACKWARD);
            Motor_SetDirection(MOTOR_2, MOTOR_FORWARD);
            Motor_SetDirection(MOTOR_3, MOTOR_FORWARD);
            Motor_SetDirection(MOTOR_4, MOTOR_BACKWARD);
            break;

        case MOVE_RIGHT:
            Motor_SetDirection(MOTOR_1, MOTOR_FORWARD);
            Motor_SetDirection(MOTOR_2, MOTOR_BACKWARD);
            Motor_SetDirection(MOTOR_3, MOTOR_BACKWARD);
            Motor_SetDirection(MOTOR_4, MOTOR_FORWARD);
            break;

        case MOVE_ROTATE_LEFT:
            Motor_SetDirection(MOTOR_1, MOTOR_BACKWARD);
            Motor_SetDirection(MOTOR_2, MOTOR_FORWARD);
            Motor_SetDirection(MOTOR_3, MOTOR_BACKWARD);
            Motor_SetDirection(MOTOR_4, MOTOR_FORWARD);
            break;

        case MOVE_ROTATE_RIGHT:
            Motor_SetDirection(MOTOR_1, MOTOR_FORWARD);
            Motor_SetDirection(MOTOR_2, MOTOR_BACKWARD);
            Motor_SetDirection(MOTOR_3, MOTOR_FORWARD);
            Motor_SetDirection(MOTOR_4, MOTOR_BACKWARD);
            break;

        default:
            Motor_StopAll();
            break;
    }
}

/**
 * @brief 自定义电机速度控制（适用于PWM控制）
 * @param m1_speed 电机1速度 (-100到100)
 * @param m2_speed 电机2速度 (-100到100)
 * @param m3_speed 电机3速度 (-100到100)
 * @param m4_speed 电机4速度 (-100到100)
 */
void Motor_MoveCustom(int8_t m1_speed, int8_t m2_speed, int8_t m3_speed, int8_t m4_speed) {
    // 这里是占位符，实际实现需要PWM控制
    // 正数表示正转，负数表示反转，0表示停止

    if (m1_speed > 0) {
        Motor_SetDirection(MOTOR_1, MOTOR_FORWARD);
    } else if (m1_speed < 0) {
        Motor_SetDirection(MOTOR_1, MOTOR_BACKWARD);
    } else {
        Motor_SetDirection(MOTOR_1, MOTOR_STOP);
    }

    if (m2_speed > 0) {
        Motor_SetDirection(MOTOR_2, MOTOR_FORWARD);
    } else if (m2_speed < 0) {
        Motor_SetDirection(MOTOR_2, MOTOR_BACKWARD);
    } else {
        Motor_SetDirection(MOTOR_2, MOTOR_STOP);
    }

    if (m3_speed > 0) {
        Motor_SetDirection(MOTOR_3, MOTOR_FORWARD);
    } else if (m3_speed < 0) {
        Motor_SetDirection(MOTOR_3, MOTOR_BACKWARD);
    } else {
        Motor_SetDirection(MOTOR_3, MOTOR_STOP);
    }

    if (m4_speed > 0) {
        Motor_SetDirection(MOTOR_4, MOTOR_FORWARD);
    } else if (m4_speed < 0) {
        Motor_SetDirection(MOTOR_4, MOTOR_BACKWARD);
    } else {
        Motor_SetDirection(MOTOR_4, MOTOR_STOP);
    }
}

/**
 * @brief 根据摇杆控制小车运动
 * @param x_axis X轴值 (-128到127)
 * @param y_axis Y轴值 (-128到127)
 * @param rotate 旋转值 (-128到127)
 */
void Motor_MoveByJoystick(int8_t x_axis, int8_t y_axis, int8_t rotate) {
    // 麦克纳姆轮运动学公式
    // M1 = y - x + rotate
    // M2 = y + x - rotate
    // M3 = y - x - rotate
    // M4 = y + x + rotate

    int16_t m1_speed = y_axis - x_axis + rotate;
    int16_t m2_speed = y_axis + x_axis - rotate;
    int16_t m3_speed = y_axis - x_axis - rotate;
    int16_t m4_speed = y_axis + x_axis + rotate;

    // 限制速度范围在-128到127之间
    m1_speed = (m1_speed > 127) ? 127 : ((m1_speed < -128) ? -128 : m1_speed);
    m2_speed = (m2_speed > 127) ? 127 : ((m2_speed < -128) ? -128 : m2_speed);
    m3_speed = (m3_speed > 127) ? 127 : ((m3_speed < -128) ? -128 : m3_speed);
    m4_speed = (m4_speed > 127) ? 127 : ((m4_speed < -128) ? -128 : m4_speed);

    Motor_MoveCustom((int8_t)m1_speed, (int8_t)m2_speed, (int8_t)m3_speed, (int8_t)m4_speed);
}
