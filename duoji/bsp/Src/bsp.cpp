//
// Created by 29113 on 2025/10/13.
//

#include "bsp.h"

#ifdef __cplusplus
// C++ 实现
Motor::Motor(TIM_HandleTypeDef* tim, uint32_t channel, MotorType type)
    : m_tim(tim), m_channel(channel), m_type(type) {
}

void Motor::init() {
    // 启动PWM信号输出
    HAL_TIM_PWM_Start(m_tim, m_channel);
}

void Motor::setSpeed(float duty) {
    // 设置直流电机速度的代码
    if (m_type == MotorType::DC) {
        // 确保占空比在有效范围内 0.0 - 1.0
        if (duty > 1.0f) duty = 1.0f;
        if (duty < 0.0f) duty = 0.0f;

        // 获取定时器周期
        uint32_t period = HAL_TIM_GetPeriod(m_tim);

        // 计算比较值
        uint32_t pulse = (uint32_t)(period * duty);

        // 设置PWM占空比
        __HAL_TIM_SET_COMPARE(m_tim, m_channel, pulse);
    }
}

void Motor::setAngle(float angle) {
    // 设置舵机角度的代码
    if (m_type == MotorType::Servo) {
        // 舵机角度范围通常为 0-180 度
        if (angle > 180.0f) angle = 180.0f;
        if (angle < 0.0f) angle = 0.0f;

        // 舵机控制通常使用 0.5ms-2.5ms 脉冲宽度对应 0-180 度
        // 假设定时器周期为 20ms (50Hz)
        uint32_t period = HAL_TIM_GetPeriod(m_tim);
        float pulse_ratio = (angle / 180.0f) * 0.1f + 0.025f; // 0.025 到 0.125
        uint32_t pulse = (uint32_t)(period * pulse_ratio);

        // 设置PWM脉冲宽度
        __HAL_TIM_SET_COMPARE(m_tim, m_channel, pulse);
    }
}

// C++静态实例
static Motor* motor_instance = nullptr;

extern "C" {
#endif

// C风格接口实现
void motor_init(TIM_HandleTypeDef* tim, uint32_t channel, int motor_type) {
#ifdef __cplusplus
    MotorType type = static_cast<MotorType>(motor_type);
    motor_instance = new Motor(tim, channel, type);
    motor_instance->init();
#endif
}

void motor_set_speed(float duty) {
#ifdef __cplusplus
    if (motor_instance) {
        motor_instance->setSpeed(duty);
    }
#endif
}

void motor_set_angle(float angle) {
#ifdef __cplusplus
    if (motor_instance) {
        motor_instance->setAngle(angle);
    }
#endif
}

#ifdef __cplusplus
}
#endif
