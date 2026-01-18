// filepath: c:\eng\diankong-03\Core\Bsp\Inc\TaskBase.h
#ifndef DIANKONG_03_TASKBASE_H
#define DIANKONG_03_TASKBASE_H

#pragma once

#include "cmsis_os.h"

class TaskBase {
public:
    virtual ~TaskBase() = default;
    virtual void run() = 0;
    void start(char* name, uint32_t stackSize, osPriority priority);
protected:
    osThreadId handle_ = nullptr;
private:
    static void taskEntry(void const* argument);
};

#endif // DIANKONG_03_TASKBASE_H
