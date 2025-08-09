/**
 * @file p60_acu.h
 * @brief GomSpace P60 ACU parameter definition.
 * Astrodynamics & Control Lab. 2024. ryu@yonsei.ac.kr
 */
#ifndef _GOMSPACE_P60_ACU_H_
#define _GOMSPACE_P60_ACU_H_

#include <stdint.h>

#define P60_ACU_TBL_CONF              1
#define P60_ACU_TBL_CAL               2
#define P60_ACU_TBL_SCRATCH           3
#define P60_ACU_TBL_HK                4

/**
 * Define memory space
 */
#define P60_ACU_MPPT_MODE                 0x00
#define P60_ACU_MPPT_DELTA_MODE           0x01
#define P60_ACU_MPPT_VBOOST(i)           (0x02 + (2 * i)) /* 6 * int16_t */
#define P60_ACU_VBAT_MAX_HI               0x10
#define P60_ACU_VBAT_MAX_LO               0x12
#define P60_ACU_MPPT_PERIOD               0x14
#define P60_ACU_MPPT_MAX_DVBOOST          0x18
#define P60_ACU_MPPT_OV_MODE              0x1A

#define P60_ACU_CAL_VREF                  0x00
#define P60_ACU_CAL_GAIN_VCC              0x04
#define P60_ACU_CAL_GAIN_VBAT             0x08
#define P60_ACU_CAL_GAIN_V_IN(i)         (0x0C + (4 * i)) /* 6 * float */
#define P60_ACU_CAL_GAIN_C_IN(i)         (0x24 + (4 * i)) /* 6 * float */
#define P60_ACU_CAL_OFFSET_C_IN(i)       (0x3C + (4 * i)) /* 6 * int16 */
#define P60_ACU_CAL_GAIN_DAC(i)          (0x54 + (4 * i)) /* 6 * float */

#define P60_ACU_HK_C_IN(i)               (0x00 + (2 * i)) /* 6 * int16_t */
#define P60_ACU_HK_V_IN(i)               (0x0C + (2 * i)) /* 6 * int16_t */
#define P60_ACU_HK_VBAT                   0x18            /* uint16_t */
#define P60_ACU_HK_VCC                    0x1A            /* uint16_t */
#define P60_ACU_HK_TEMP(i)               (0x1C + (2 * i)) /* 3 * int16_t */
#define P60_ACU_HK_MPPT_MODE              0x22            /* uint8_t */
#define P60_ACU_HK_MPPT_VBOOST(i)        (0x24 + (2 * i)) /* 6 * uint16_t */
#define P60_ACU_HK_PWR(i)                (0x30 + (2 * i)) /* 6 * uint16_t */
#define P60_ACU_HK_DAC_EN(i)             (0x3C + (i))     /* 3 * uint8_t */
#define P60_ACU_HK_MPPT_DAC_VAL(i)       (0x40 + (2 * i)) /* 6 * uint16_t */
#define P60_ACU_HK_BOOT_CAUSE             0x50            /* uint32_t */
#define P60_ACU_HK_BOOT_COUNTER           0x54            /* uint32_t */
#define P60_ACU_HK_UPTIME                 0x58            /* uint32_t */
#define P60_ACU_HK_RESET_CAUSE            0x5C            /* uint16_t */
#define P60_ACU_HK_MPPT_TIME              0x5E            /* uint16_t */
#define P60_ACU_HK_MPPT_PERIOD            0x60            /* uint16_t */
#define P60_ACU_HK_DEVICE_TYPE(i)        (0x64 + (i))     /* 8 * uint8_t */
#define P60_ACU_HK_DEVICE_STATUS(i)      (0x6C + (i))     /* 8 * uint8_t */
#define P60_ACU_HK_CNT_WDTGND             0x74            /* uint32_t */
#define P60_ACU_HK_WDTGND_LEFT            0x78            /* uint32_t */

/** Define the memory size */
#define P60_ACU_CONF_SIZE                 0x1B /* 27  */
#define P60_ACU_CAL_SIZE                  0x6C /* 108 */
#define P60_ACU_HK_SIZE                   0x7C /* 124 */

const void* p60_acu_get_table_rows(uint8_t tableId, unsigned* count);

/**
 * @brief 		Downloads the full ACU HK table.
 *
 * @param[out] hk	Data buffer. Must have a size of P60_ACU_HK_SIZE at minimum.
 * @return 			gs_error_t. See gs_rparam_get_full_table().
 */
int p60_acu_get_table_hk(void* hk);

/**
 * @brief 		Downloads the full ACU Configuration table.
 *
 * @param[out] hk	Data buffer. Must have a size of P60_ACU_CONF_SIZE at minimum.
 * @return 			gs_error_t. See gs_rparam_get_full_table().
 */
int p60_acu_get_table_conf(void* hk);

/**
 * @brief 		Downloads the full ACU Calibration table.
 *
 * @param[out] hk	Data buffer. Must have a size of P60_ACU_CAL_SIZE at minimum.
 * @return 			gs_error_t. See gs_rparam_get_full_table().
 */
int p60_acu_get_table_cal(void* hk);

int p60_acu_set_mppt_mode(uint8_t mode) ;

int p60_acu_get_mppt_mode(uint8_t* mode) ;

int p60_acu_reset_gndwdt(void);

#endif
