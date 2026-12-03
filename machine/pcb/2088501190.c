#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
    MACHINE_COMMON_SETTING,
    .log_to_phys_port = {NOP, NOP, NOP, 6, 1, 2, 3, 4, 5},
    // 暂时关闭两个 SFP+ 的 I2C 探测，避免错误 GPIO 引脚触发看门狗重启
    .sds_settings[0].usage = SDS_OFF,
    .sds_settings[1].usage = SDS_OFF,
    .reset_pin = GPIO_NA,
    .flash_sio = 1,
// 仅修正 1#、2# 口的反向差分线序
    .mdi_cfg = MDI_CFG(MDI_REVERSE, MDI_REVERSE, MDI_STRAIGHT, MDI_STRAIGHT),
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

