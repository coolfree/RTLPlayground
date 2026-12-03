#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
    MACHINE_COMMON_SETTING,
    .log_to_phys_port = {NOP, NOP, NOP, 6, 1, 2, 3, 4, 5},
    // 使用 FIXED_LINK 绕开 I2C 轮询，避免错误引脚触发看门狗重启
    // 若手头光模块为 2.5G/1G，可将 SDS_10GBASER 对应改为 SDS_2500BASEX / SDS_1000BASEX
    .sds_settings = {
        FIXED_LINK(SDS_10GBASER),
        FIXED_LINK(SDS_10GBASER),
    },
    .reset_pin = GPIO_NA,
    .flash_sio = 1,
    // 修正 1#、2# 网口反向差分线序，保持 3#、4# 正序
    .mdi_cfg = MDI_CFG(MDI_SWAPPED, MDI_SWAPPED, MDI_STRAIGHT, MDI_STRAIGHT),
    .high_leds = { .mux = LED_28_SYS | LED_29, .enable = LED_27 | LED_28_SYS | LED_29 },
    .port_led_set = { 0, 0, 0, 3, 2, 2, 0, 0, 3 },
    .mac_flash_offset = 0,
    .led_sets = {
        { /* RJ45 ports 3-4 (normal wiring): Amber */
            LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
            /* Green */
            LEDS_2G5 | LEDS_LINK | LEDS_ACT,
            0,
            0
        }, {
            0,
            0,
            0,
            0
        }, { /* RJ45 ports 1-2 (reversed wiring): Green */
            LEDS_2G5 | LEDS_LINK | LEDS_ACT,
            /* Amber */
            LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
            0,
            0
        }, { /* SFP PORT: SINGLE BLUE LED */
            LEDS_10M | LEDS_100M | LEDS_1G | LEDS_2G5 | LEDS_10G | LEDS_LINK | LEDS_ACT,
            0,
            0,
            0
        },
    },
    .led_mux_custom = 1,
    .led_mux = {
        0x20, 0x3f, 0x3f, 0x11, 0x10, 0x3f, 0x15, 0x3f, 0x14, 0x3f, 0x18, 0x3f, 0x19, 0x3f, 0x3f, 0x3f, 0x3f, 0x3f, 0x1c, 0x3f, 0x3f, 0x1d, 0x3f, 0x3f, 0x3f, 0x0c, 0x3f, 0x3f
    },
};

MACHINE_CUSTOM_INIT(
)
