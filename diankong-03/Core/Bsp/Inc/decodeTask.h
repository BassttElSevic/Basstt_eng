#ifndef DIANKONG_03_DECODETASK_H
#define DIANKONG_03_DECODETASK_H

#pragma once

#ifdef __cplusplus
#include <cstdint>
#else
#include <stdint.h>
#include <stdbool.h>
#endif

#include "PS2.h"

// PS2 解码数据结构，供 C / C++ 共用
typedef struct {
    // 方向键
    bool up, down, left, right;
    // 肩键
    bool l1, l2, r1, r2;
    // 形状键（依你项目的标注）
    bool Y, B, A, X;
    // 摇杆
    int8_t lx, ly, rx, ry;
} PS2Data;

// 添加全局变量的外部声明，以便其他文件可以访问
extern volatile PS2Data ps2Data;
extern volatile uint32_t abc;  // 确保使用volatile关键字
extern uint32_t getAbcValue(void);

#ifdef __cplusplus
#include "TaskBase.h"

class DecodeTask : public TaskBase {
public:
    void run() override;   // 继承并实现 run()
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

    void DecodeTask_Init();

#ifdef __cplusplus
}
#endif

#endif // DIANKONG_03_DECODETASK_H
