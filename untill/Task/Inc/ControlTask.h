//
// Created by 29113 on 2025/10/15.
//

#ifndef UNTILL_CONTROLTASK_H
#define UNTILL_CONTROLTASK_H

#pragma once
#include "TaskBase.h"

// 条件编译，确保C++代码只在C++环境中编译
#ifdef __cplusplus

// 控制任务类，继承自TaskBase任务基类
class ControlTask : public TaskBase {
public:
    // 重写父类的纯虚函数，实现具体的控制任务逻辑
    void run() override;
};

#endif

// C语言链接声明，使得C++函数可以在C语言环境中调用
#ifdef __cplusplus
extern "C" {

    // 控制任务的C接口函数声明
    void ControlTask_run();

}
#endif

#endif //UNTILL_CONTROLTASK_H