/**
 * @file p60_pdu.h
 * @brief GomSpace P60 PDU parameter definition.
 * Astrodynamics & Control Lab. 2024. ryu@yonsei.ac.kr
 */
#ifndef _GOMSPACE_P60_PDU_H_
#define _GOMSPACE_P60_PDU_H_

#include <stdint.h>
#include <stdbool.h>
#include <cfe.h>
#include <power_if.h>

#define P60_PDU_TBL_CONF               1
#define P60_PDU_TBL_CAL                2
#define P60_PDU_TBL_HK                 4


#define P60_PDU_OUT_NAME_SIZE            8
#define P60_PDU_OUT_NAME(i)             (0x00 + (P60_PDU_OUT_NAME_SIZE * i))
#define P60_PDU_OUT_EN(i)               (0x48 + (i))     /* 9 * uint8_t */
#define P60_PDU_OUT_ON_CNT(i)           (0x52 + (2 * i)) /* 9 * uint16_t */
#define P60_PDU_OUT_OFF_CNT(i)          (0x64 + (2 * i)) /* 9 * uint16_t */
#define P60_PDU_INIT_OUT_NORM(i)        (0x76 + (i))     /* 9 * uint8_t */
#define P60_PDU_INIT_OUT_SAFE(i)        (0x80 + (i))     /* 9 * uint8_t */
#define P60_PDU_INIT_ON_DELAY(i)        (0x8A + (2 * i)) /* 9 * uint16_t */
#define P60_PDU_INIT_OFF_DELAY(i)       (0x9C + (2 * i)) /* 9 * uint16_t */
#define P60_PDU_SAFE_OFF_DELAY(i)       (0xAE + (i))     /* 9 * uint8_t */
#define P60_PDU_CUR_LU_LIM(i)           (0xB8 + (2 * i)) /* 9 * uint16_t */
#define P60_PDU_CUR_LIM(i)              (0xCA + (2 * i)) /* 9 * uint16_t */
#define P60_PDU_CUR_EMA(i)              (0xDC + (2 * i)) /* 9 * uint16_t */
#define P60_PDU_OUT_LINK(i)             (0xEE + (i))     /* 9 * uint8_t */
#define P60_PDU_OUT_CONV(i)             (0xF8 + (i))     /* 9 * uint8_t */
#define P60_PDU_OUT_VOLTAGE(i)          (0x102 + (2 * i)) /* 9 * uint16_t */
#define P60_PDU_CONV_EN(i)              (0x114 + (i))    /* 3 * uint8_t */
#define P60_PDU_CUR_EMA_GAIN             0x118
#define P60_PDU_BATT_HWMAX               0x11C
#define P60_PDU_BATT_MAX                 0x11E
#define P60_PDU_BATT_NORM                0x120
#define P60_PDU_BATT_SAFE                0x122
#define P60_PDU_BATT_CRIT                0x124
#define P60_PDU_WDTI2C_RST               0x126
#define P60_PDU_WDTCAN_RST               0x127
#define P60_PDU_WDTI2C                   0x128
#define P60_PDU_WDTCAN                   0x12C
#define P60_PDU_WDTCSP(i)               (0x130 + (4 * i)) /* 2 * uint32_t */
#define P60_PDU_WDTCSP_PING_FAIL(i)     (0x138 + (i))     /* 2 * uint8_t */
#define P60_PDU_WDTCSP_CHAN(i)          (0x13A + (i))     /* 2 * uint8_t */
#define P60_PDU_WDTCSP_ADDR(i)          (0x13C + (i))     /* 2 * uint8_t */

#define P60_PDU_CAL_VREF                 0x00
#define P60_PDU_CAL_GAIN_VCC             0x04
#define P60_PDU_CAL_GAIN_VBAT            0x08
#define P60_PDU_CAL_GAIN_V_OUT(i)       (0x0C + (4 * i)) /* 9 * float */
#define P60_PDU_CAL_GAIN_C_OUT(i)       (0x30 + (4 * i)) /* 9 * float */
#define P60_PDU_CAL_OFFSET_C_OUT(i)     (0x54 + (2 * i)) /* 9 * uint16_t */

#define P60_PDU_HK_C_OUT(i)             (0x00 + (2 * i)) /* 9 * int16_t */
#define P60_PDU_HK_V_OUT(i)             (0x12 + (2 * i)) /* 9 * int16_t */
#define P60_PDU_HK_VCC                   0x24
#define P60_PDU_HK_VBAT                  0x26
#define P60_PDU_HK_TEMP                  0x28
#define P60_PDU_HK_CONV(i)              (0x2A + (i)) /* 3 * uint8_t */
#define P60_PDU_HK_OUT_EN(i)            (0x2E + (i)) /* 9 * uint8_t */
#define P60_PDU_HK_BOOT_CAUSE            0x38
#define P60_PDU_HK_BOOT_COUNTER          0x3C
#define P60_PDU_HK_UPTIME                0x40
#define P60_PDU_HK_RESET_CAUSE           0x44
#define P60_PDU_HK_BATT_MODE             0x46
#define P60_PDU_HK_LATCHUP(i)           (0x48 + (2 * i)) /* 9 * uint16_t */
#define P60_PDU_HK_DEVICE_TYPE(i)       (0x5A + (i))     /* 8 * uint8_t */
#define P60_PDU_HK_DEVICE_STATUS(i)     (0x62 + (i))     /* 8 * uint8_t */
#define P60_PDU_HK_CNT_WDTGND            0x6C
#define P60_PDU_HK_CNT_WDTI2C            0x70
#define P60_PDU_HK_CNT_WDTCAN            0x74
#define P60_PDU_HK_CNT_WDTCSP(i)        (0x78 + (4 * i)) /* 2 * uint32_t */
#define P60_PDU_HK_WDTGND_LEFT           0x80
#define P60_PDU_HK_WDTI2C_LEFT           0x84
#define P60_PDU_HK_WDTCAN_LEFT           0x88
#define P60_PDU_HK_WDTCSP_LEFT(i)       (0x8C + (i))     /* 2 * uint8_t */

/** Define the memory size */
#define P60_PDU_CONF_SIZE                0x13E /* 318 */
#define P60_PDU_CAL_SIZE                 0x66  /* 102 */
#define P60_PDU_HK_SIZE                  0x90  /* 144 */

typedef struct {
	uint8 channel[9];
} OS_PACK EPS_PDU_OutEN_t;

const void* p60_pdu_get_table_rows(uint8_t tableId, unsigned* count);

/**
 * @brief 		Downloads the full PDU HK table.
 *
 * @param[out] hk	Data buffer. Must have a size of P60_PDU_HK_SIZE at minimum.
 * @return 			gs_error_t. See gs_rparam_get_full_table().
 */
int p60_pdu_get_table_hk(void* hk);

/**
 * @brief 		Downloads the full PDU Configuration table.
 *
 * @param[out] hk	Data buffer. Must have a size of P60_PDU_CONF_SIZE at minimum.
 * @return 			gs_error_t. See gs_rparam_get_full_table().
 */
int p60_pdu_get_table_conf(void* hk);

/**
 * @brief 		Downloads the full PDU Calibration table.
 *
 * @param[out] hk	Data buffer. Must have a size of P60_PDU_CAL_SIZE at minimum.
 * @return 			gs_error_t. See gs_rparam_get_full_table().
 */
int p60_pdu_get_table_cal(void* hk);

/**
 * @brief 		Sets a single PDU output channel status.
 *
 * @param ch 		Channel index.
 * @param on 		true of on, false for off.
 * @param timeout 	Milliseconds timeout.
 *
 * @return 			gs_error_t. See gs_rparam_set().
 * 					GS_ERROR_RANGE if @a ch is out of range.
 */
int p60_pdu_set_channel_on(uint8_t ch);

int p60_pdu_set_channel_off(uint8_t ch);

int p60_pdu_get_channels(EPS_PDU_OutEN_t *Payload);

int p60_pdu_reset_gndwdt(void);

int p60_pdu_power_status(uint8 channel, power_if_ch_status_t* ch_status_ptr);
int p60_pdu_power_on(uint8 channel);
int p60_pdu_power_off(uint8 channel);
#endif