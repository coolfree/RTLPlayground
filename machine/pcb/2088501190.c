#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

__code const struct machine machine = {
    MACHINE_COMMON_SETTING,
    .log_to_phys_port = {NOP, NOP, NOP, 6, 1, 2, 3, 4, 5},
/* 6# 光口 (Logical Port 03 / MAC_SDS0) -> I2C0 (SDA0=GPIO47, SCL0=GPIO46) */
    .sds_settings[0].usage = SDS_SFP,
    .sds_settings[0].sds_settings_t.sfp.pin_detect = GPIO_NA,
    .sds_settings[0].sds_settings_t.sfp.pin_los = GPIO_NA,
    .sds_settings[0].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
    .sds_settings[0].sds_settings_t.sfp.i2c = I2CBUS( GPIO47_I2C_SDA0, GPIO46_I2C_SCL0 ),

    /* 5# 光口 (Logical Port 08 / MAC_SDS1) -> I2C3 (SDA3=GPIO41, SCL3=GPIO40) */
    .sds_settings[1].usage = SDS_SFP,
    .sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO_NA,
    .sds_settings[1].sds_settings_t.sfp.pin_los = GPIO_NA,
    .sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
    .sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS( GPIO41_I2C_SDA3_MDIO1, GPIO40_I2C_SCL3_MDC1 ),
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
		0x3f, 0x0c, 0x0d, 0x3f, 0x10, 0x11, 0x14, 0x3f,
		0x15, 0x3f, 0x3f, 0x3f, 0x18, 0x3f, 0x3f, 0x19,
		0x3f, 0x3f, 0x1c, 0x3f, 0x3f, 0x1d, 0x3f, 0x3f,
		0x3f, 0x3f, 0x20, 0x21
	},
};
MACHINE_CUSTOM_INIT(
REG_SET(RTL837X_REG_LED_GLB_IO_EN, 0xffffffff);
)
