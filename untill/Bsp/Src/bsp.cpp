//
// Created by 29113 on 2025/10/15.
//

#include "../Inc/bsp.h"
#include "tim.h"
#include "stm32f1xx_hal_tim.h"

/**
 * @brief Motor类构造函数实现
 * @param htim 定时器句柄指针，用于PWM控制
 * @param channel 定时器通道，指定使用的PWM通道
 * @param type 电机类型，枚举类型MotorType（DC或Servo）
 */
Motor::Motor(TIM_HandleTypeDef *htim, uint32_t channel, MotorType type)
    : m_tim(htim), m_channel(channel), m_type(type)
{
}

/**
 * @brief 初始化电机，启动PWM输出
 */
void Motor::init()
{
    // 启动PWM通道
    HAL_TIM_PWM_Start(m_tim, m_channel);
}

/**
 * @brief 设置直流电机转速
 * @param duty 占空比值，范围通常为0.0-1.0
 */
void Motor::setSpeed(float duty)
{
    // 检查定时器句柄是否为空指针
    if (m_tim == nullptr) {
        return;
    }

    // 确保只有直流电机才能设置速度
    if (m_type != MotorType::DC) {
        return ;
    }

    // 限制占空比在有效范围内
    if (duty < 0.0f) {
        duty = 0.0f;
    }
    if (duty > 1.0f) {
        duty = 1.0f;
    }

    // 计算比较值并设置PWM占空比
    auto compare = static_cast<uint32_t>(m_tim->Init.Period * duty);
    __HAL_TIM_SET_COMPARE(m_tim, m_channel, compare);

}

/**
 * @brief 设置舵机角度
 * @param angle 角度值，范围通常为-90到+90度
 */
void Motor::setAngle(float angle)
{
    // 确保只有舵机才能设置角度
    if (m_type != MotorType::Servo) {
        return;
    }

    // 限制角度在有效范围内
    if (angle < -90) {
        angle = -90;
    }
    if (angle > 90) {
        angle = 90;
    }

    // 将角度转换为脉冲宽度（500-2500微秒）
    auto pulse = 1500 + static_cast<uint16_t>(angle/180.0f * 2000.0f);
    __HAL_TIM_SET_COMPARE(m_tim, m_channel, pulse);
}

extern "C"{
    // 创建静态Motor对象实例：一个舵机和一个直流电机
    static Motor Servo(&htim2, TIM_CHANNEL_2, MotorType::Servo);
    static Motor DC(&htim2, TIM_CHANNEL_1, MotorType::DC);

    /**
     * @brief BSP初始化函数实现，初始化所有电机
     */
    void BSP_Init()
    {
        Servo.init();
        DC.init();
    }

    /**
     * @brief 设置舵机角度的C接口
     * @param angle 舵机角度值
     */
    void Servo_SetAngle(float angle) {
        Servo.setAngle(angle);
    }

    /**
     * @brief 设置直流电机速度的C接口
     * @param duty 占空比值
     */
    void DC_SetSpeed(float duty) {
        DC.setSpeed(duty);
    }

}

