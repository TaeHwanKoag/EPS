/**
 * @file p60_dock.c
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


static const gs_param_table_row_t p60_dock_tblspec_conf[] = {
	{.name = "out_name",		.addr = P60_DOCK_OUT_NAME(0),       .type = PARAM_STRING, 	.size = P60_DOCK_NAME_SIZE, .array_size = 13},
	{.name = "out_en", 			.addr = P60_DOCK_OUT_EN(0),			.type = PARAM_UINT8, 	.size = sizeof(uint8_t),    .array_size = 13},
	{.name = "out_on_cnt", 		.addr = P60_DOCK_OUT_ON_CNT(0),		.type = PARAM_UINT16, 	.size = sizeof(uint16_t),   .array_size = 13},
	{.name = "out_off_cnt", 	.addr = P60_DOCK_OUT_OFF_CNT(0),    .type = PARAM_UINT16, 	.size = sizeof(uint16_t),   .array_size = 13},
	{.name = "init_out_norm", 	.addr = P60_DOCK_INIT_OUT_NORM(0), 	.type = PARAM_UINT8, 	.size = sizeof(uint8_t),    .array_size = 13},
	{.name = "init_out_safe", 	.addr = P60_DOCK_INIT_OUT_SAFE(0), 	.type = PARAM_UINT8, 	.size = sizeof(uint8_t),    .array_size = 13},
	{.name = "init_on_dly", 	.addr = P60_DOCK_INIT_ON_DELAY(0),	.type = PARAM_UINT16, 	.size = sizeof(uint16_t),   .array_size = 13},
	{.name = "init_off_dly",	.addr = P60_DOCK_INIT_OFF_DELAY(0),	.type = PARAM_UINT16, 	.size = sizeof(uint16_t),   .array_size = 13},
	{.name = "cur_lu_lim", 		.addr = P60_DOCK_CUR_LU_LIM(0),		.type = PARAM_UINT16, 	.size = sizeof(uint16_t),   .array_size = 13},
	{.name = "cur_lim", 		.addr = P60_DOCK_CUR_LIM(0),        .type = PARAM_UINT16, 	.size = sizeof(uint16_t),   .array_size = 13},
	{.name = "cur_ema", 		.addr = P60_DOCK_CUR_EMA(0),        .type = PARAM_UINT16, 	.size = sizeof(uint16_t),   .array_size = 13},
	{.name = "cur_ema_gain", 	.addr = P60_DOCK_CUR_EMA_GAIN,		.type = PARAM_FLOAT, 	.size = sizeof(float)                       },
	{.name = "vcc_vbat_link", 	.addr = P60_DOCK_VCC_VBAT_LINK(0),	.type = PARAM_UINT8, 	.size = sizeof(uint8_t),    .array_size = 4 },
	{.name = "vcc_link", 		.addr = P60_DOCK_VCC_LINK(0),		.type = PARAM_UINT8, 	.size = sizeof(uint8_t),    .array_size = 4 },
	{.name = "batt_pack",		.addr = P60_DOCK_BATTERY_PACK,		.type = PARAM_UINT8, 	.size = sizeof(uint8_t)                     },
	{.name = "batt_hwmax", 		.addr = P60_DOCK_BATT_HWMAX, 		.type = PARAM_UINT16, 	.size = sizeof(uint16_t)                    },
	{.name = "batt_max", 		.addr = P60_DOCK_BATT_MAX, 			.type = PARAM_UINT16, 	.size = sizeof(uint16_t)                    },
	{.name = "batt_norm", 		.addr = P60_DOCK_BATT_NORM,         .type = PARAM_UINT16, 	.size = sizeof(uint16_t)                    },
	{.name = "batt_safe", 		.addr = P60_DOCK_BATT_SAFE,         .type = PARAM_UINT16, 	.size = sizeof(uint16_t)                    },
	{.name = "batt_crit", 		.addr = P60_DOCK_BATT_CRIT,         .type = PARAM_UINT16, 	.size = sizeof(uint16_t)                    },
	{.name = "bp_heat_mode",	.addr = P60_DOCK_BP_HEATERMODE,		.type = PARAM_UINT8, 	.size = sizeof(uint8_t)                     },
	{.name = "bp_heat_low",		.addr = P60_DOCK_BP_HEATER_LOW,		.type = PARAM_INT16, 	.size = sizeof(int16_t)                     },
	{.name = "bp_heat_high",	.addr = P60_DOCK_BP_HEATER_HIGH,    .type = PARAM_INT16, 	.size = sizeof(int16_t)                     },
	{.name = "wdt_i2c_rst", 	.addr = P60_DOCK_WDTI2C_RST,        .type = PARAM_UINT8,	.size = sizeof(uint8_t)                     },
	{.name = "wdt_can_rst", 	.addr = P60_DOCK_WDTCAN_RST,        .type = PARAM_UINT8,	.size = sizeof(uint8_t)                     },
	{.name = "wdt_i2c", 		.addr = P60_DOCK_WDTI2C,            .type = PARAM_UINT32,	.size = sizeof(uint32_t)                    },
	{.name = "wdt_can", 		.addr = P60_DOCK_WDTCAN,            .type = PARAM_UINT32,	.size = sizeof(uint32_t)                    },
	{.name = "wdt_csp", 		.addr = P60_DOCK_WDTCSP(0),			.type = PARAM_UINT32,	.size = sizeof(uint32_t),   .array_size = 2 },
	{.name = "wdt_csp_ping", 	.addr = P60_DOCK_WDTCSP_PING_FAIL(0),.type = PARAM_UINT8,	.size = sizeof(uint8_t),    .array_size = 2 },
	{.name = "wdt_csp_chan", 	.addr = P60_DOCK_WDTCSP_CHAN(0),    .type = PARAM_UINT8,	.size = sizeof(uint8_t),    .array_size = 2 },
	{.name = "wdt_csp_addr", 	.addr = P60_DOCK_WDTCSP_ADDR(0),    .type = PARAM_UINT8,	.size = sizeof(uint8_t),    .array_size = 2 },
	{.name = "p60acu_chan",		.addr = P60_DOCK_P60ACU_CHAN(0),    .type = PARAM_UINT8,	.size = sizeof(uint8_t),    .array_size = 2 },
	{.name = "p60acu_addr",		.addr = P60_DOCK_P60ACU_ADDR(0),    .type = PARAM_UINT8,	.size = sizeof(uint8_t),    .array_size = 2 },
	{.name = "p60pdu_chan",		.addr = P60_DOCK_P60PDU_CHAN(0),    .type = PARAM_UINT8,	.size = sizeof(uint8_t),    .array_size = 4 },
	{.name = "p60pdu_addr",		.addr = P60_DOCK_P60PDU_ADDR(0),    .type = PARAM_UINT8,	.size = sizeof(uint8_t),    .array_size = 4 },
	{.name = "conv_5v_en", 		.addr = P60_DOCK_CONV_5V0_EN,		.type = PARAM_UINT8, 	.size = sizeof(uint8_t)                     },
	{.name = "ant6_addr", 		.addr = P60_DOCK_ANT6_ADDR(0),		.type = PARAM_UINT8, 	.size = sizeof(uint8_t),    .array_size = 2 },
	{.name = "ar6_addr", 		.addr = P60_DOCK_AR6_ADDR(0),		.type = PARAM_UINT8, 	.size = sizeof(uint8_t),    .array_size = 4 },
	{.name = "depl_delay", 		.addr = P60_DOCK_DEPL_DELAY,        .type = PARAM_UINT32,	.size = sizeof(uint32_t)                    }
};

static const gs_param_table_row_t p60_dock_tblspec_cal[] = {
	{.name = "gain_v_out", 		.addr = P60_DOCK_CAL_GAIN_V_OUT(0),	.type = PARAM_FLOAT,	.size = sizeof(float),      .array_size = 13},
	{.name = "gain_c_out",		.addr = P60_DOCK_CAL_GAIN_C_OUT(0),	.type = PARAM_FLOAT,	.size = sizeof(float),      .array_size = 13},
	{.name = "offs_c_out",		.addr = P60_DOCK_CAL_OFFSET_C_OUT(0),.type = PARAM_INT16,	.size = sizeof(int16_t),    .array_size = 13},
	{.name = "vref",			.addr = P60_DOCK_CAL_VREF,			.type = PARAM_UINT16, 	.size = sizeof(uint16_t)                    },
	{.name = "gain_vbat_v",		.addr = P60_DOCK_CAL_GAIN_VBAT_V,	.type = PARAM_FLOAT,	.size = sizeof(float)                       },
	{.name = "gain_vcc_c", 		.addr = P60_DOCK_CAL_GAIN_VCC_C,    .type = PARAM_FLOAT,	.size = sizeof(float)                       },
	{.name = "offs_vcc_c",		.addr = P60_DOCK_CAL_OFFSET_VCC_C,	.type = PARAM_INT16,	.size = sizeof(int16_t)                     },
	{.name = "gain_aux1",		.addr = P60_DOCK_CAL_GAIN_AUX1,		.type = PARAM_FLOAT,	.size = sizeof(float)                       },
	{.name = "gain_aux2",		.addr = P60_DOCK_CAL_GAIN_AUX2,		.type = PARAM_FLOAT,	.size = sizeof(float)                       },
	{.name = "offs_aux1",		.addr = P60_DOCK_CAL_OFFSET_AUX1,	.type = PARAM_INT16,	.size = sizeof(int16_t)                     },
	{.name = "offs_aux2",		.addr = P60_DOCK_CAL_OFFSET_AUX2,	.type = PARAM_INT16,	.size = sizeof(int16_t)                     },
	{.name = "gain_batt_v", 	.addr = P60_DOCK_CAL_GAIN_BATT_V,	.type = PARAM_FLOAT, 	.size = sizeof(float)                       },
	{.name = "gain_batt_chg", 	.addr = P60_DOCK_CAL_GAIN_BATT_CHRG, .type = PARAM_FLOAT, 	.size = sizeof(float)                       },
	{.name = "offs_batt_chg",	.addr = P60_DOCK_CAL_OFFS_BATT_CHRG, .type = PARAM_INT16,	.size = sizeof(int16_t)                     },
	{.name = "gain_batt_dis", 	.addr = P60_DOCK_CAL_GAIN_BATT_DIS,	.type = PARAM_FLOAT, 	.size = sizeof(float)                       },
	{.name = "offs_batt_dis",	.addr = P60_DOCK_CAL_OFFS_BATT_DIS,	.type = PARAM_INT16,	.size = sizeof(int16_t)                     }
};

static const gs_param_table_row_t p60_dock_tblspec_hk[] = {
	{.name = "c_out", 			.addr = P60_DOCK_HK_C_OUT(0),		.type = PARAM_INT16, 	.size = sizeof(int16_t),    .array_size = 13},
	{.name = "v_out", 			.addr = P60_DOCK_HK_V_OUT(0),		.type = PARAM_UINT16, 	.size = sizeof(uint16_t),   .array_size = 13},
	{.name = "out_en", 			.addr = P60_DOCK_HK_OUT_EN(0),		.type = PARAM_UINT8, 	.size = sizeof(uint8_t),    .array_size = 13},
	{.name = "temp", 			.addr = P60_DOCK_HK_TEMP(0),        .type = PARAM_INT16, 	.size = sizeof(int16_t),    .array_size = 2 },
	{.name = "bootcause", 		.addr = P60_DOCK_HK_BOOT_CAUSE,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_READONLY},
	{.name = "bootcnt", 		.addr = P60_DOCK_HK_BOOT_COUNTER,	.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_PERSIST },
	{.name = "uptime", 			.addr = P60_DOCK_HK_UPTIME,			.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_READONLY},
	{.name = "resetcause", 		.addr = P60_DOCK_HK_RESET_CAUSE,    .type = PARAM_UINT16, 	.size = sizeof(uint16_t), .flags = PARAM_F_PERSIST },
	{.name = "batt_mode", 		.addr = P60_DOCK_HK_BATT_MODE,		.type = PARAM_UINT8, 	.size = sizeof(uint8_t)                     },
	{.name = "heater_on", 		.addr = P60_DOCK_HK_HEATER_ON,		.type = PARAM_UINT8, 	.size = sizeof(uint8_t)                     },
	{.name = "conv_5v_en", 		.addr = P60_DOCK_HK_CONV_5V0_EN,    .type = PARAM_UINT8, 	.size = sizeof(uint8_t)                     },
	{.name = "latchup", 		.addr = P60_DOCK_HK_LATCHUP(0),		.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 13, .flags = PARAM_F_PERSIST},
	{.name = "vbat_v", 			.addr = P60_DOCK_HK_VBAT_V,			.type = PARAM_UINT16, 	.size = sizeof(uint16_t)                    },
	{.name = "vcc_c", 			.addr = P60_DOCK_HK_VCC_C,			.type = PARAM_INT16, 	.size = sizeof(int16_t)                     },
	{.name = "batt_c", 			.addr = P60_DOCK_HK_BATTERY_C,		.type = PARAM_INT16, 	.size = sizeof(int16_t)                     },
	{.name = "batt_v", 			.addr = P60_DOCK_HK_BATTERY_V,		.type = PARAM_UINT16, 	.size = sizeof(uint16_t)                    },
	{.name = "batt_temp", 		.addr = P60_DOCK_HK_BP_TEMP(0),		.type = PARAM_INT16, 	.size = sizeof(int16_t),    .array_size = 2 },
	{.name = "device_type", 	.addr = P60_DOCK_HK_DEVICE_TYPE(0),	.type = PARAM_UINT8, 	.size = sizeof(uint8_t),    .array_size = 8 },
	{.name = "device_status", 	.addr = P60_DOCK_HK_DEVICE_STATUS(0),.type = PARAM_UINT8, 	.size = sizeof(uint8_t),    .array_size = 8 },
	{.name = "dearm_status", 	.addr = P60_DOCK_HK_DEARM_STATUS,	.type = PARAM_UINT8, 	.size = sizeof(uint8_t)},
	{.name = "wdt_cnt_gnd", 	.addr = P60_DOCK_HK_CNT_WDTGND,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_PERSIST},
	{.name = "wdt_cnt_i2c", 	.addr = P60_DOCK_HK_CNT_WDTI2C,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_PERSIST},
	{.name = "wdt_cnt_can", 	.addr = P60_DOCK_HK_CNT_WDTCAN,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_PERSIST},
	{.name = "wdt_cnt_csp", 	.addr = P60_DOCK_HK_CNT_WDTCSP(0),	.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .array_size = 2, .flags = PARAM_F_PERSIST},
	{.name = "wdt_gnd_left", 	.addr = P60_DOCK_HK_WDTGND_LEFT,    .type = PARAM_UINT32, 	.size = sizeof(uint32_t)                    },
	{.name = "wdt_i2c_left", 	.addr = P60_DOCK_HK_WDTI2C_LEFT,    .type = PARAM_UINT32, 	.size = sizeof(uint32_t)                    },
	{.name = "wdt_can_left", 	.addr = P60_DOCK_HK_WDTCAN_LEFT,    .type = PARAM_UINT32, 	.size = sizeof(uint32_t)                    },
	{.name = "wdt_csp_left", 	.addr = P60_DOCK_HK_WDTCSP_LEFT(0),	.type = PARAM_UINT8,	.size = sizeof(uint8_t),    .array_size = 2 },
	{.name = "batt_chrg", 		.addr = P60_DOCK_HK_BATT_C_CHRG,    .type = PARAM_INT16, 	.size = sizeof(int16_t)                     },
	{.name = "batt_dischrg", 	.addr = P60_DOCK_HK_BATT_C_DISCHRG,	.type = PARAM_INT16, 	.size = sizeof(int16_t)                     },
	{.name = "ant6_depl", 		.addr = P60_DOCK_HK_ANT6_DEPL,		.type = PARAM_INT8, 	.size = sizeof(int8_t)                      },
	{.name = "ar6_depl", 		.addr = P60_DOCK_HK_AR6_DEPL,		.type = PARAM_INT8, 	.size = sizeof(int8_t)                      }
};

const void *p60_dock_get_table_rows(uint8_t tableId,
								    unsigned *count)
{
	switch (tableId) {
	case P60_DOCK_TBL_CONF:
		if (count)
			*count = sizeof(p60_dock_tblspec_conf) / sizeof(p60_dock_tblspec_conf[0]);
		return p60_dock_tblspec_conf;
	case P60_DOCK_TBL_CAL:
		if (count)
			*count = sizeof(p60_dock_tblspec_cal) / sizeof(p60_dock_tblspec_cal[0]);
		return p60_dock_tblspec_cal;
	case P60_DOCK_TBL_HK:
		if (count)
			*count = sizeof(p60_dock_tblspec_hk) / sizeof(p60_dock_tblspec_hk[0]);
		return p60_dock_tblspec_hk;
	default:
		break;
	}
	return NULL;
}

int p60_dock_get_table_hk(void *hk)
{
	return p60_table_get(P60_DOCK_NODE,
						 P60_DOCK_TBL_HK,
						 p60_dock_tblspec_hk,
						 sizeof(p60_dock_tblspec_hk) / sizeof(p60_dock_tblspec_hk[0]),
						 hk,
						 P60_DOCK_HK_SIZE,
						 1000);
}

int p60_dock_get_table_conf(void *hk)
{
	return p60_table_get(P60_DOCK_NODE,
						 P60_DOCK_TBL_CONF,
						 p60_dock_tblspec_conf,
						 sizeof(p60_dock_tblspec_conf) / sizeof(p60_dock_tblspec_conf[0]),
						 hk,
						 P60_DOCK_CONF_SIZE,
						 1000);
}

int p60_dock_get_table_cal(void *hk)
{
	return p60_table_get(P60_DOCK_NODE,
						 P60_DOCK_TBL_CAL,
						 p60_dock_tblspec_cal,
						 sizeof(p60_dock_tblspec_cal) / sizeof(p60_dock_tblspec_cal[0]),
						 hk,
						 P60_DOCK_CAL_SIZE,
						 1000);
}

int p60_dock_set_channel_on(uint8 ch)
{
	return gs_rparam_set_uint8(CSP_NODE_EPS, P60_DOCK_TBL_CONF, P60_DOCK_OUT_EN(ch), GS_RPARAM_MAGIC_CHECKSUM, ifc_csp_get_timeout(CSP_NODE_EPS), true);
}

int p60_dock_set_channel_off(uint8 ch)
{
	return gs_rparam_set_uint8(CSP_NODE_EPS, P60_DOCK_TBL_CONF, P60_DOCK_OUT_EN(ch), GS_RPARAM_MAGIC_CHECKSUM, ifc_csp_get_timeout(CSP_NODE_EPS), false);
}

int p60_dock_get_channels(EPS_PCDU_OutEN_t *Payload)
{
	return gs_rparam_get_array(CSP_NODE_EPS, P60_DOCK_TBL_CONF, P60_DOCK_OUT_EN(0), GS_PARAM_UINT8, GS_RPARAM_MAGIC_CHECKSUM, ifc_csp_get_timeout(CSP_NODE_EPS), &Payload->channel[0], sizeof(EPS_PCDU_OutEN_t), 1);
}

int p60_dock_reset_gndwdt(void)
{
	return ifc_csp_gndwdt_clear(CSP_NODE_EPS);
}

int p60_dock_power_status(uint8 channel, power_if_ch_status_t* ch_status_ptr)
{
	if (p60_power_if_cmd(CSP_NODE_EPS, POWER_IF_PORT, 5000, POWER_IF_GET, ch_status_ptr)) {
		return DEVICE_SUCCESS;
	}
	return DEVICE_ERR_WRITE;
}

int p60_dock_power_on(uint8 channel)
{
	power_if_ch_status_t ch_status;
	memset(&ch_status, 0, sizeof(power_if_ch_status_t));
	snprintf(ch_status.name, sizeof(ch_status.name), "%01hhd", channel);
	ch_status.mode = 1;
	if(p60_power_if_cmd(CSP_NODE_EPS, POWER_IF_PORT, 5000, POWER_IF_SET, &ch_status))
		return DEVICE_SUCCESS;
	return DEVICE_ERR_WRITE;
}

int p60_dock_power_off(uint8 channel)
{
	power_if_ch_status_t ch_status;
	memset(&ch_status, 0, sizeof(power_if_ch_status_t));
	snprintf(ch_status.name, sizeof(ch_status.name), "%01hhd", channel);
	ch_status.mode = 0;
	if(p60_power_if_cmd(CSP_NODE_EPS, POWER_IF_PORT, 5000, POWER_IF_SET, &ch_status))
		return DEVICE_SUCCESS;
	return DEVICE_ERR_WRITE;
}