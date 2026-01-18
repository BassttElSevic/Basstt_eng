// filepath: c:\eng\diankong-03\Core\Bsp\Src\TaskBase.cpp
#include "TaskBase.h"
#include "cmsis_os.h"
#include "FreeRTOSConfig.h"

void TaskBase::taskEntry(void const* argument) {
    auto* task = static_cast<TaskBase*>(const_cast<void*>(argument));
    if (task) {
        task->run();
    }
    // If run() ever returns, terminate the thread cleanly.
    osThreadTerminate(osThreadGetId());
}

void TaskBase::start(char* name, uint32_t stackSize, osPriority priority) {
    osThreadDef_t def{};               // zero-initialize
    def.name = name;                   // CMSIS expects non-const char*
    def.pthread = &TaskBase::taskEntry;
    def.tpriority = priority;
    def.instances = 1;
    def.stacksize = stackSize;
#if (configSUPPORT_STATIC_ALLOCATION == 1)
    def.buffer = nullptr;
    def.controlblock = nullptr;
#endif
    handle_ = osThreadCreate(&def, this);
}
