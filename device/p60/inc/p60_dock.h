/**
 * @file p60_dock.h
 * @brief GomSpace P60 Dock parameter definition.
 * Astrodynamics & Control Lab. 2024. ryu@yonsei.ac.kr
 */
#ifndef _GOMSPACE_P60_DOCK_H_
#define _GOMSPACE_P60_DOCK_H_

#include <stdint.h>
#include <stdbool.h>
#include <cfe.h>
#include <power_if.h>

#define P60_DOCK_TBL_CONF               1
#define P60_DOCK_TBL_CAL                2
#define P60_DOCK_TBL_HK                 4

#define P60_DOCK_NAME_SIZE              8

#define P60_DOCK_OUT_NAME(i)             (0x00 + (P60_DOCK_NAME_SIZE * i)) /* 13 * 8 */
#define P60_DOCK_OUT_EN(i)               (0x68 + (i))     /* 13 * uint8_t */
#define P60_DOCK_OUT_ON_CNT(i)           (0x76 + (2 * i)) /* 13 * uint16_t */
#define P60_DOCK_OUT_OFF_CNT(i)          (0x90 + (2 * i)) /* 13 * uint16_t */
#define P60_DOCK_INIT_OUT_NORM(i)        (0xAA + (i))     /* 13 * uint8_t */
#define P60_DOCK_INIT_OUT_SAFE(i)        (0xB7 + (i))     /* 13 * uint8_t */
#define P60_DOCK_INIT_ON_DELAY(i)        (0xC4 + (2 * i)) /* 13 * uint16_t */
#define P60_DOCK_INIT_OFF_DELAY(i)       (0xDE + (2 * i)) /* 13 * uint16_t */
#define P60_DOCK_CUR_LU_LIM(i)           (0xF8 + (2 * i)) /* 13 * uint16_t */
#define P60_DOCK_CUR_LIM(i)              (0x112 + (2 * i)) /* 13 * uint16_t */
#define P60_DOCK_CUR_EMA(i)              (0x12C + (2 * i)) /* 13 * uint16_t */
#define P60_DOCK_CUR_EMA_GAIN             0x148
#define P60_DOCK_VCC_LINK(i)             (0x14C + (i)) /* 4 * uint8_t */
#define P60_DOCK_VCC_VBAT_LINK(i)        (0x150 + (i)) /* 4 * uint8_t */
#define P60_DOCK_BATTERY_PACK             0x154
#define P60_DOCK_BATT_HWMAX               0x156
#define P60_DOCK_BATT_MAX                 0x158
#define P60_DOCK_BATT_NORM                0x15A
#define P60_DOCK_BATT_SAFE                0x15C
#define P60_DOCK_BATT_CRIT                0x15E
#define P60_DOCK_BP_HEATERMODE            0x160
#define P60_DOCK_BP_HEATER_LOW            0x162
#define P60_DOCK_BP_HEATER_HIGH           0x164
#define P60_DOCK_WDTI2C_RST               0x166
#define P60_DOCK_WDTCAN_RST               0x167
#define P60_DOCK_WDTI2C                   0x168
#define P60_DOCK_WDTCAN                   0x16C
#define P60_DOCK_WDTCSP(i)               (0x170 + (4 * i)) /* 2 * uint32_t */
#define P60_DOCK_WDTCSP_PING_FAIL(i)     (0x178 + (i))     /* 2 * uint8_t */
#define P60_DOCK_WDTCSP_CHAN(i)          (0x17A + (i))     /* 2 * uint8_t */
#define P60_DOCK_WDTCSP_ADDR(i)          (0x17C + (i))     /* 2 * uint8_t */
#define P60_DOCK_P60ACU_CHAN(i)          (0x17E + (i))     /* 2 * uint8_t */
#define P60_DOCK_P60ACU_ADDR(i)          (0x180 + (i))     /* 2 * uint8_t */
#define P60_DOCK_P60PDU_CHAN(i)          (0x182 + (i))     /* 4 * uint8_t */
#define P60_DOCK_P60PDU_ADDR(i)          (0x186 + (i))     /* 4 * uint8_t */
#define P60_DOCK_CONV_5V0_EN              0x18A
#define P60_DOCK_ANT6_ADDR(i)            (0x190 + (i))     /* 2 * uint8_t */
#define P60_DOCK_AR6_ADDR(i)             (0x194 + (i))     /* 4 * uint8_t */
#define P60_DOCK_DEPL_DELAY               0x198            /* uint32_t*/

#define P60_DOCK_CAL_GAIN_V_OUT(i)        (0x00 + (4 * i)) /* 13 * float */
#define P60_DOCK_CAL_GAIN_C_OUT(i)        (0x34 + (4 * i)) /* 13 * float */
#define P60_DOCK_CAL_OFFSET_C_OUT(i)      (0x68 + (2 * i)) /* 13 * uint16_t */
#define P60_DOCK_CAL_VREF                  0x82
#define P60_DOCK_CAL_GAIN_VBAT_V           0x84
#define P60_DOCK_CAL_GAIN_VCC_C            0x88
#define P60_DOCK_CAL_OFFSET_VCC_C          0x8C
#define P60_DOCK_CAL_GAIN_AUX1             0x90
#define P60_DOCK_CAL_GAIN_AUX2             0x94
#define P60_DOCK_CAL_OFFSET_AUX1           0x98
#define P60_DOCK_CAL_OFFSET_AUX2           0x9A
#define P60_DOCK_CAL_GAIN_BATT_V           0x9C
#define P60_DOCK_CAL_GAIN_BATT_CHRG        0xA0
#define P60_DOCK_CAL_OFFS_BATT_CHRG        0xA4
#define P60_DOCK_CAL_GAIN_BATT_DIS         0xA8
#define P60_DOCK_CAL_OFFS_BATT_DIS         0xAC

#define P60_DOCK_HK_C_OUT(i)             (0x00 + (2 * i)) /* 13 * int16_t */
#define P60_DOCK_HK_V_OUT(i)             (0x1A + (2 * i)) /* 13 * uint16_t */
#define P60_DOCK_HK_OUT_EN(i)            (0x34 + (i))     /* 13 * uint8_t */
#define P60_DOCK_HK_TEMP(i)              (0x44 + (2 * i)) /*  2 * int16_t */
#define P60_DOCK_HK_BOOT_CAUSE            0x48
#define P60_DOCK_HK_BOOT_COUNTER          0x4C
#define P60_DOCK_HK_UPTIME                0x50
#define P60_DOCK_HK_RESET_CAUSE           0x54
#define P60_DOCK_HK_BATT_MODE             0x56
#define P60_DOCK_HK_HEATER_ON             0x57
#define P60_DOCK_HK_CONV_5V0_EN           0x58
#define P60_DOCK_HK_LATCHUP(i)           (0x5A + (2 * i)) /* 13 * uint16_t */
#define P60_DOCK_HK_VBAT_V                0x74
#define P60_DOCK_HK_VCC_C                 0x76
#define P60_DOCK_HK_BATTERY_C             0x78
#define P60_DOCK_HK_BATTERY_V             0x7A
#define P60_DOCK_HK_BP_TEMP(i)           (0x7C + (2 * i)) /* 2 * int16_t */
#define P60_DOCK_HK_DEVICE_TYPE(i)       (0x80 + (i))     /* 8 * uint8_t */
#define P60_DOCK_HK_DEVICE_STATUS(i)     (0x88 + (i))     /* 8 * uint8_t */
#define P60_DOCK_HK_DEARM_STATUS          0x90
#define P60_DOCK_HK_CNT_WDTGND            0x94
#define P60_DOCK_HK_CNT_WDTI2C            0x98
#define P60_DOCK_HK_CNT_WDTCAN            0x9C
#define P60_DOCK_HK_CNT_WDTCSP(i)        (0xA0 + (4 * i)) /* 2 * uint32_t */
#define P60_DOCK_HK_WDTGND_LEFT           0xA8
#define P60_DOCK_HK_WDTI2C_LEFT           0xAC
#define P60_DOCK_HK_WDTCAN_LEFT           0xB0
#define P60_DOCK_HK_WDTCSP_LEFT(i)       (0xB4 + (i))     /* 2 * uint8_t */
#define P60_DOCK_HK_BATT_C_CHRG           0xB6            /* int16_t */
#define P60_DOCK_HK_BATT_C_DISCHRG        0xB8            /* int16_t */
#define P60_DOCK_HK_ANT6_DEPL             0xBA            /* int8_t */
#define P60_DOCK_HK_AR6_DEPL              0xBB            /* int8_t */

#define P60_DOCK_CONF_SIZE                0x19C /* 412 */
#define P60_DOCK_CAL_SIZE                 0xAE  /* 174 */
#define P60_DOCK_HK_SIZE                  0xBC  /* 188 */

typedef struct {
	uint8 channel[13];
} OS_PACK EPS_PCDU_OutEN_t;

const void* p60_dock_get_table_rows(uint8_t tableId, unsigned* count);

/**
 * @brief 		Downloads the full Dock HK table.
 *
 * @param[out] hk	Data buffer. Must have a size of P60_DOCK_HK_SIZE at minimum.
 * @return 			gs_error_t. See gs_rparam_get_full_table().
 */
int p60_dock_get_table_hk(void* hk);

/**
 * @brief 		Downloads the full Dock Configuration table.
 *
 * @param[out] hk	Data buffer. Must have a size of P60_DOCK_CONF_SIZE at minimum.
 * @return 			gs_error_t. See gs_rparam_get_full_table().
 */
int p60_dock_get_table_conf(void* hk);

/**
 * @brief 		Downloads the full Dock Calibration table.
 *
 * @param[out] hk	Data buffer. Must have a size of P60_DOCK_CAL_SIZE at minimum.
 * @return 			gs_error_t. See gs_rparam_get_full_table().
 */
int p60_dock_get_table_cal(void* hk);

int p60_dock_set_channel_on(uint8_t ch);
int p60_dock_set_channel_off(uint8_t ch);
int p60_dock_get_channels(EPS_PCDU_OutEN_t *Payload);
int p60_dock_reset_gndwdt(void);

int p60_dock_power_status(uint8 channel, power_if_ch_status_t* ch_status_ptr);
int p60_dock_power_on(uint8 channel);
int p60_dock_power_off(uint8 channel);

#endif
