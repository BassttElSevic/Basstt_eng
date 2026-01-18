//
// Created by 29113 on 2025/10/15.
//

#include "../Inc/ControlTask.h"
#include "../Inc/bsp.h"

// 控制任务的主逻辑实现
void ControlTask::run() {
    // 初始化板级支持包(BSP)，包括电机等外设
    BSP_Init();

    // 无限循环，持续执行控制逻辑
    for (;;) {
        // 设置直流电机速度为50%占空比
        DC_SetSpeed(0.5);
        // 延迟1000毫秒(1秒)
        HAL_Delay(1000);
    }
}

// C语言接口部分
extern "C"{
    // 创建静态控制任务对象实例
    static ControlTask control_tasklTask;

    // 控制任务初始化函数
    void ControlTask_Init()
    {
        // 启动控制任务，命名为"ControlTask"，栈大小256字节，优先级为正常
        control_tasklTask.start("ControlTask", 256, osPriorityNormal);
    }
}