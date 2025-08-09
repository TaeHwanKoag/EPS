/**
 * @file p60_acu.c
 * @brief GomSpace NanoPower P60 system driver.
 * Astrodynamics & Control Lab. 2024. ryu@yonsei.ac.kr
 */
#include "p60.h"

#ifndef GS_PARAM_INTERNAL_USE
  #define GS_PARAM_INTERNAL_USE 1
  #include "gs/param/internal/types.h"
  #undef GS_PARAM_INTERNAL_USE
#endif
#include "gs/param/rparam.h"
#include "gs/param/table.h"

#include "csp/csp_types.h" /* defines CSP_PRIO_HIGH. */


static const gs_param_table_row_t p60_acu_tblspec_conf[] = {
	{.name = "mppt_mode",		.addr = P60_ACU_MPPT_MODE,			.type = PARAM_UINT8, 	.size = sizeof(uint8_t)},
	{.name = "mppt_d_mode",		.addr = P60_ACU_MPPT_DELTA_MODE,    .type = PARAM_UINT8, 	.size = sizeof(uint8_t)},
	{.name = "vboost", 			.addr = P60_ACU_MPPT_VBOOST(0),		.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 6},
	{.name = "vbat_max_hi",		.addr = P60_ACU_VBAT_MAX_HI,        .type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "vbat_max_lo",		.addr = P60_ACU_VBAT_MAX_LO,        .type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "mppt_period",		.addr = P60_ACU_MPPT_PERIOD,        .type = PARAM_UINT32, 	.size = sizeof(uint32_t)},
	{.name = "max_dv",			.addr = P60_ACU_MPPT_MAX_DVBOOST,	.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "ov_mode",			.addr = P60_ACU_MPPT_OV_MODE,		.type = PARAM_UINT8, 	.size = sizeof(uint8_t)},
};

static const gs_param_table_row_t p60_acu_tblspec_cal[] = {
	{.name = "vref",			.addr = P60_ACU_CAL_VREF,			.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "gain_vcc", 		.addr = P60_ACU_CAL_GAIN_VCC,		.type = PARAM_FLOAT,	.size = sizeof(float)},
	{.name = "gain_vbat", 		.addr = P60_ACU_CAL_GAIN_VBAT,		.type = PARAM_FLOAT,	.size = sizeof(float)},
	{.name = "gain_v_in",		.addr = P60_ACU_CAL_GAIN_V_IN(0),	.type = PARAM_FLOAT,	.size = sizeof(float), .array_size = 6},
	{.name = "gain_c_in", 		.addr = P60_ACU_CAL_GAIN_C_IN(0),	.type = PARAM_FLOAT,	.size = sizeof(float), .array_size = 6},
	{.name = "offs_c_in", 		.addr = P60_ACU_CAL_OFFSET_C_IN(0),	.type = PARAM_INT16,	.size = sizeof(float), .array_size = 6},
	{.name = "gain_dac", 		.addr = P60_ACU_CAL_GAIN_DAC(0),    .type = PARAM_FLOAT,	.size = sizeof(float), .array_size = 6},
};

static const gs_param_table_row_t p60_acu_tblspec_hk[] = {
	{.name = "c_in", 			.addr = P60_ACU_HK_C_IN(0),			.type = PARAM_INT16, 	.size = sizeof(uint16_t), .array_size = 6},
	{.name = "v_in", 			.addr = P60_ACU_HK_V_IN(0),			.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 6},
	{.name = "vbat", 			.addr = P60_ACU_HK_VBAT,            .type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "vcc", 			.addr = P60_ACU_HK_VCC,				.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "temp", 			.addr = P60_ACU_HK_TEMP(0),			.type = PARAM_INT16, 	.size = sizeof(int16_t), .array_size = 3},
	{.name = "mppt_mode", 		.addr = P60_ACU_HK_MPPT_MODE,		.type = PARAM_UINT8, 	.size = sizeof(uint8_t)},
	{.name = "vboost", 			.addr = P60_ACU_HK_MPPT_VBOOST(0),	.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 6},
	{.name = "power", 			.addr = P60_ACU_HK_PWR(0),			.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 6},
	{.name = "dac_en", 			.addr = P60_ACU_HK_DAC_EN(0),		.type = PARAM_UINT8, 	.size = sizeof(uint8_t), .array_size = 3},
	{.name = "dac_val", 		.addr = P60_ACU_HK_MPPT_DAC_VAL(0),	.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 6},
	{.name = "bootcause", 		.addr = P60_ACU_HK_BOOT_CAUSE,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_READONLY},
	{.name = "bootcnt", 		.addr = P60_ACU_HK_BOOT_COUNTER,    .type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_PERSIST},
	{.name = "uptime", 			.addr = P60_ACU_HK_UPTIME,			.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_READONLY},
	{.name = "resetcause", 		.addr = P60_ACU_HK_RESET_CAUSE,		.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .flags = PARAM_F_PERSIST},
	{.name = "mppt_time", 		.addr = P60_ACU_HK_MPPT_TIME,		.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "mppt_period", 	.addr = P60_ACU_HK_MPPT_PERIOD,		.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "device_type", 	.addr = P60_ACU_HK_DEVICE_TYPE(0),	.type = PARAM_UINT8, 	.size = sizeof(uint8_t),  .array_size = 8},
	{.name = "device_status", 	.addr = P60_ACU_HK_DEVICE_STATUS(0),.type = PARAM_UINT8, 	.size = sizeof(uint8_t),  .array_size = 8},
	{.name = "wdt_cnt_gnd", 	.addr = P60_ACU_HK_CNT_WDTGND,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_PERSIST},
	{.name = "wdt_gnd_left", 	.addr = P60_ACU_HK_WDTGND_LEFT,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t)},
};

const void* p60_acu_get_table_rows(uint8_t tableId, unsigned* count) {
	switch (tableId) {
		case P60_ACU_TBL_CONF:
			if (count)
				*count = sizeof(p60_acu_tblspec_conf) / sizeof(p60_acu_tblspec_conf[0]);
			return p60_acu_tblspec_conf;
		case P60_ACU_TBL_CAL:
			if (count)
				*count = sizeof(p60_acu_tblspec_cal) / sizeof(p60_acu_tblspec_cal[0]);
			return p60_acu_tblspec_cal;
		case P60_ACU_TBL_HK:
			if (count)
				*count = sizeof(p60_acu_tblspec_hk) / sizeof(p60_acu_tblspec_hk[0]);
			return p60_acu_tblspec_hk;
		default: break;
	}
	return NULL;
}

int p60_acu_get_table_hk(void* hk) {
    return p60_table_get(P60_ACU_NODE,
						 P60_ACU_TBL_HK,
						 p60_acu_tblspec_hk,
						 sizeof(p60_acu_tblspec_hk) / sizeof(p60_acu_tblspec_hk[0]),
						 hk,
						 P60_ACU_HK_SIZE,
						 1000);
}

int p60_acu_get_table_conf(void* hk) {
    return p60_table_get(P60_ACU_NODE,
						 P60_ACU_TBL_CONF,
						 p60_acu_tblspec_conf,
						 sizeof(p60_acu_tblspec_conf) / sizeof(p60_acu_tblspec_conf[0]),
						 hk,
						 P60_ACU_CONF_SIZE,
						 1000);
}

int p60_acu_get_table_cal(void* hk) {
    return p60_table_get(P60_ACU_NODE,
						 P60_ACU_TBL_CAL,
						 p60_acu_tblspec_cal,
						 sizeof(p60_acu_tblspec_cal) / sizeof(p60_acu_tblspec_cal[0]),
						 hk,
						 P60_ACU_CAL_SIZE,
						 1000);
}

int p60_acu_set_mppt_mode(uint8 mode) {
	return gs_rparam_set_uint8(CSP_NODE_ACU, P60_ACU_TBL_CONF, P60_ACU_MPPT_MODE, GS_RPARAM_MAGIC_CHECKSUM, ifc_csp_get_timeout(CSP_NODE_ACU), mode);
}

int p60_acu_get_mppt_mode(uint8* mode) {
	return gs_rparam_get_uint8(CSP_NODE_ACU, P60_ACU_TBL_CONF, P60_ACU_MPPT_MODE, GS_RPARAM_MAGIC_CHECKSUM, ifc_csp_get_timeout(CSP_NODE_ACU), mode);
}

int p60_acu_reset_gndwdt(void) {
	return ifc_csp_gndwdt_clear(CSP_NODE_ACU);
}
