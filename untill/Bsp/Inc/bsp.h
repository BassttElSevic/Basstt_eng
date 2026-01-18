//
// Created by 29113 on 2025/10/15.
//

#ifndef UNTILL_BSP_H
#define UNTILL_BSP_H
#include "main.h"
#pragma once




enum class MotorType {
    DC,
    Servo,
};

class Motor {
public:
    /**
     * @brief Motor类的构造函数
     * @param htim 定时器句柄指针，用于PWM控制
     * @param channel 定时器通道，指定使用的PWM通道
     * @param type 电机类型，枚举类型MotorType（DC或Servo）
     */
    Motor(TIM_HandleTypeDef *htim, uint32_t channel, MotorType type);

    /**
     * @brief 初始化电机
     */
    void init();

    /**
     * @brief 设置电机转速
     * @param duty 占空比值，范围通常为0.0-100.0%
     */
    void setSpeed(float duty);

    /**
     * @brief 设置舵机角度
     * @param angle 角度值
     */
    void setAngle(float angle);

private:
    TIM_HandleTypeDef *m_tim;
    uint32_t m_channel;
    MotorType m_type;
};

#ifdef __cplusplus
extern "C" {
#endif
    /**
     * @brief BSP初始化函数
     */
    void BSP_Init();

    /**
     * @brief 设置舵机角度
     * @param angle 角度值
     */
    void Servo_SetAngle(float angle);

    /**
     * @brief 设置直流电机速度
     * @param duty 占空比值，范围通常为0.0-100.0%
     */
    void DC_SetSpeed(float duty);
#ifdef __cplusplus
}
#endif


#endif //UNTILL_BSP_H