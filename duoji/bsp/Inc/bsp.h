//
// Created by 29113 on 2025/10/13.
//

#ifndef DUOJI_BSP_H
#define DUOJI_BSP_H

#include "tim.h"  // 包含定时器句柄定义

#ifdef __cplusplus
extern "C" {
#endif

// C风格接口函数声明
void motor_init(TIM_HandleTypeDef* tim, uint32_t channel, int motor_type);
void motor_set_speed(float duty);
void motor_set_angle(float angle);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
// C++类定义
enum class MotorType {
    DC,
    Servo
};

class Motor {
public:
    Motor(TIM_HandleTypeDef* tim, uint32_t channel, MotorType type);
    void init();
    void setSpeed(float duty);
    void setAngle(float angle);

private:
    TIM_HandleTypeDef* m_tim;
    uint32_t m_channel;
    MotorType m_type;
};
#endif

#endif //DUOJI_BSP_H




