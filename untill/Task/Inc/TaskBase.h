//
// Created by 20852 on 2025/10/10.
//

#ifndef C8T6_TASKBASE_H
#define C8T6_TASKBASE_H

#pragma once
#include "cmsis_os.h"

#ifdef __cplusplus
// 任务基类，用于封装FreeRTOS任务
class TaskBase {
public:
    // 虚析构函数，确保派生类正确析构
    virtual ~TaskBase() = default;

    // 纯虚函数，每个任务必须实现的运行逻辑函数
    virtual void run() = 0;

    /**
     * @brief 启动任务
     * @param name 任务名称
     * @param stackSize 任务栈大小
     * @param priority 任务优先级
     *
     * 该函数封装了osThreadCreate，用于创建和启动FreeRTOS任务
     */
    void start(char* name, uint32_t stackSize, osPriority priority) {
        osThreadDef_t taskDef;

        taskDef.name      = name;       // 任务名称
        taskDef.pthread   = taskEntry;  // 静态入口函数
        taskDef.tpriority = priority;   // 任务优先级
        taskDef.instances = 1;          // 任务实例数
        taskDef.stacksize = stackSize;  // 任务栈大小

        handle_ = osThreadCreate(&taskDef, this);  // this 指针传递给静态入口
    }

protected:
    osThreadId handle_ = nullptr;  // 保存 FreeRTOS 任务句柄

private:
    /**
     * @brief 静态入口函数
     * @param argument 传入的参数，实际上是TaskBase派生类对象的this指针
     *
     * 该函数是FreeRTOS任务的实际入口点，它将参数转换回TaskBase对象指针，
     * 然后调用该对象的run()方法执行任务逻辑
     */
    static void taskEntry(void const* argument) {
        auto* task = static_cast<TaskBase*>(const_cast<void*>(argument));
        task->run();
    }
};
#endif

#endif //C8T6_TASKBASE_H