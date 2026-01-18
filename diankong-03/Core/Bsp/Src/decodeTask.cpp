#include "decodeTask.h"
#include "cmsis_os.h"

volatile PS2Data ps2Data = {};
volatile uint32_t abc = 0;

// 添加一个函数用于获取abc的值
uint32_t getAbcValue() {
    return abc;
}

void DecodeTask::run() {
    // 先初始化PS2手柄
    // 由于ps2是静态对象，我们通过C接口函数来初始化
    // 这里暂时不调用初始化，或者您可以在PS2.cpp中添加一个C接口函数

    uint8_t tx_buf[9] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    uint8_t rx_buf[9] = {};

    for (;;) {
        // 添加调试信息，确认任务在运行
        abc++;  // 增加计数器以确认任务在执行

        PS2_Read(tx_buf, rx_buf);

        uint16_t key = (uint16_t)rx_buf[3] | ((uint16_t)rx_buf[4] << 8);
        key = ~key;

        ps2Data.up       = (key & (1 << 4)) != 0;
        ps2Data.right    = (key & (1 << 5)) != 0;
        ps2Data.down     = (key & (1 << 6)) != 0;
        ps2Data.left     = (key & (1 << 7)) != 0;

        ps2Data.l2       = (key & (1 << 8)) != 0;
        ps2Data.r2       = (key & (1 << 9)) != 0;
        ps2Data.l1       = (key & (1 << 10)) != 0;
        ps2Data.r1       = (key & (1 << 11)) != 0;

        ps2Data.Y        = (key & (1 << 12)) != 0;
        ps2Data.B        = (key & (1 << 13)) != 0;
        ps2Data.A        = (key & (1 << 14)) != 0;
        ps2Data.X        = (key & (1 << 15)) != 0;

        // 摇杆值（显式转换，避免窄化警告）
        ps2Data.rx       = (int8_t)((int)rx_buf[5] - 128);
        ps2Data.ry       = (int8_t)((int)rx_buf[6] - 128);
        ps2Data.lx       = (int8_t)((int)rx_buf[7] - 128);
        ps2Data.ly       = (int8_t)((int)rx_buf[8] - 128);

        // 监视变量：例如监控第 6 字节原始值
        abc = rx_buf[5];

        osDelay(125);                 //支持自定义改变读取信息周期，不过要注意硬件限制，不能太快否则会断连
    }
}

// Keep C++ object with C++ linkage
static DecodeTask decode_task;

extern "C" {
    void DecodeTask_Init() {
        decode_task.start((char*)"DecodeTask", 512, osPriorityAboveNormal);//栈大小足够大，优先级足够高
    }
}