
#include "machine.h"

/*
 * Mercury SE106 Pro (PCB: 2088501190)
 * SoC: Realtek RTL8372N (4x 2.5GbE + 2x 10G SFP+)
 * Flash: XMC XM25QH32DHIG (4MB / 32Mbit)
 */
const struct machine machine = {
    .machine_name = "Mercury SE106 Pro",
    .is_rtl8373 = 0,          // RTL8372N 属于 8372 系列
    .flash_sio = 1,           // 强制单线 SPI 模式，防止切换 bank 取指卡死

    /* 端口数量与逻辑映射 (RTL8372N 典型 4+2 映射，启动后可根据网口亮灯微调) */
    .min_port = 3,
    .max_port = 8,
    .n_sfp = 2,
    .log_to_phys_port = {0, 0, 0, 1, 2, 3, 4, 5, 6}, // 逻辑 3-6 对应 2.5G 口 1-4，逻辑 7-8 对应 SFP+ 1-2
    .phys_to_log_port = {0, 3, 4, 5, 6, 7, 8},
    .is_sfp = {0, 0, 0, 0, 0, 0, 0, 1, 1},

    /* SFP+ 模块 I2C 探测配置 (先关闭 LOS 引脚轮询，避免无连接引脚导致死锁) */
    .sfp_port = {
        {
            .pin_detect = GPIO_NA,
            .pin_los = GPIO_NA,
            .pin_tx_disable = GPIO_NA,
            .i2c = { .sda = 3, .scl = 4 }, // 初始调试 I2C，若读取不到光模块信息再实测调整
        },
        {
            .pin_detect = GPIO_NA,
            .pin_los = GPIO_NA,
            .pin_tx_disable = GPIO_NA,
            .i2c = { .sda = 5, .scl = 4 },
        },
    },

    /* 复位按键与系统指示灯 (保守设为 GPIO_NA，确保核心系统先跑通) */
    .reset_pin = GPIO_NA,
    .led_sys = GPIO_NA,
};
