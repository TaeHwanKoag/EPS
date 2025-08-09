/**
 * @file p60_pdu.c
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


static const gs_param_table_row_t p60_pdu_tblspec_conf[] = {
	{.name = "out_name",		.addr = P60_PDU_OUT_NAME(0),		.type = PARAM_STRING, 	.size = P60_PDU_OUT_NAME_SIZE, .array_size = 9},
	{.name = "out_en", 			.addr = P60_PDU_OUT_EN(0),			.type = PARAM_UINT8, 	.size = sizeof(uint8_t), .array_size = 9},
	{.name = "out_on_cnt", 		.addr = P60_PDU_OUT_ON_CNT(0),		.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 9},
	{.name = "out_off_cnt", 	.addr = P60_PDU_OUT_OFF_CNT(0),		.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 9},
	{.name = "init_out_norm", 	.addr = P60_PDU_INIT_OUT_NORM(0), 	.type = PARAM_UINT8, 	.size = sizeof(uint8_t), .array_size = 9},
	{.name = "init_out_safe", 	.addr = P60_PDU_INIT_OUT_SAFE(0), 	.type = PARAM_UINT8, 	.size = sizeof(uint8_t), .array_size = 9},
	{.name = "init_on_dly", 	.addr = P60_PDU_INIT_ON_DELAY(0), 	.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 9},
	{.name = "init_off_dly", 	.addr = P60_PDU_INIT_OFF_DELAY(0),	.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 9},
	{.name = "safe_off_dly", 	.addr = P60_PDU_SAFE_OFF_DELAY(0),	.type = PARAM_UINT8, 	.size = sizeof(uint8_t), .array_size = 9},
	{.name = "cur_lu_lim", 		.addr = P60_PDU_CUR_LU_LIM(0),		.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 9},
	{.name = "cur_lim", 		.addr = P60_PDU_CUR_LIM(0),			.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 9},
	{.name = "cur_ema", 		.addr = P60_PDU_CUR_EMA(0),			.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 9},
	{.name = "out_link", 		.addr = P60_PDU_OUT_LINK(0),		.type = PARAM_UINT8, 	.size = sizeof(uint8_t), .array_size = 9},
	{.name = "out_conv", 		.addr = P60_PDU_OUT_CONV(0), 		.type = PARAM_UINT8, 	.size = sizeof(uint8_t), .array_size = 9},
	{.name = "out_voltage", 	.addr = P60_PDU_OUT_VOLTAGE(0), 	.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 9},
	{.name = "conv_en", 		.addr = P60_PDU_CONV_EN(0),			.type = PARAM_UINT8, 	.size = sizeof(uint8_t), .array_size = 3},
	{.name = "cur_ema_gain", 	.addr = P60_PDU_CUR_EMA_GAIN,		.type = PARAM_FLOAT, 	.size = sizeof(float)},
	{.name = "batt_hwmax", 		.addr = P60_PDU_BATT_HWMAX, 		.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "batt_max", 		.addr = P60_PDU_BATT_MAX, 			.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "batt_norm", 		.addr = P60_PDU_BATT_NORM, 			.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "batt_safe", 		.addr = P60_PDU_BATT_SAFE, 			.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "batt_crit", 		.addr = P60_PDU_BATT_CRIT, 			.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "wdt_i2c_rst", 	.addr = P60_PDU_WDTI2C_RST,			.type = PARAM_UINT8,	.size = sizeof(uint8_t)},
	{.name = "wdt_can_rst", 	.addr = P60_PDU_WDTCAN_RST,			.type = PARAM_UINT8,	.size = sizeof(uint8_t)},
	{.name = "wdt_i2c", 		.addr = P60_PDU_WDTI2C,				.type = PARAM_UINT32,	.size = sizeof(uint32_t)},
	{.name = "wdt_can", 		.addr = P60_PDU_WDTCAN,				.type = PARAM_UINT32,	.size = sizeof(uint32_t)},
	{.name = "wdt_csp", 		.addr = P60_PDU_WDTCSP(0),			.type = PARAM_UINT32,	.size = sizeof(uint32_t), .array_size = 2},
	{.name = "wdt_csp_ping", 	.addr = P60_PDU_WDTCSP_PING_FAIL(0),.type = PARAM_UINT8,	.size = sizeof(uint8_t), .array_size = 2},
	{.name = "wdt_csp_chan", 	.addr = P60_PDU_WDTCSP_CHAN(0),		.type = PARAM_UINT8,	.size = sizeof(uint8_t), .array_size = 2},
	{.name = "wdt_csp_addr", 	.addr = P60_PDU_WDTCSP_ADDR(0),		.type = PARAM_UINT8,	.size = sizeof(uint8_t), .array_size = 2},
};

static const gs_param_table_row_t p60_pdu_tblspec_cal[] = {
	{.name = "vref",			.addr = P60_PDU_CAL_VREF,			.type = PARAM_UINT16, 	.size = sizeof(uint16_t)},
	{.name = "gain_vcc", 		.addr = P60_PDU_CAL_GAIN_VCC,		.type = PARAM_FLOAT,	.size = sizeof(float)},
	{.name = "gain_vbat", 		.addr = P60_PDU_CAL_GAIN_VBAT,		.type = PARAM_FLOAT,	.size = sizeof(float)},
	{.name = "gain_v_out", 		.addr = P60_PDU_CAL_GAIN_V_OUT(0),	.type = PARAM_FLOAT,	.size = sizeof(float), .array_size = 9},
	{.name = "gain_c_out", 		.addr = P60_PDU_CAL_GAIN_C_OUT(0),	.type = PARAM_FLOAT,	.size = sizeof(float), .array_size = 9},
	{.name = "offs_c_out", 		.addr = P60_PDU_CAL_OFFSET_C_OUT(0),.type = PARAM_INT16,	.size = sizeof(int16_t), .array_size = 9},
};

static const gs_param_table_row_t p60_pdu_tblspec_hk[] = {
	{.name = "c_out", 			.addr = P60_PDU_HK_C_OUT(0),		.type = PARAM_INT16, 	.size = sizeof(int16_t), .array_size = 9},
	{.name = "v_out", 			.addr = P60_PDU_HK_V_OUT(0),		.type = PARAM_UINT16, 	.size = sizeof(int16_t), .array_size = 9},
	{.name = "vcc", 			.addr = P60_PDU_HK_VCC,				.type = PARAM_UINT16, 	.size = sizeof(int16_t)},
	{.name = "vbat", 			.addr = P60_PDU_HK_VBAT,			.type = PARAM_UINT16, 	.size = sizeof(int16_t)},
	{.name = "temp", 			.addr = P60_PDU_HK_TEMP,			.type = PARAM_INT16, 	.size = sizeof(int16_t)},
	{.name = "conv_en", 		.addr = P60_PDU_HK_CONV(0),			.type = PARAM_UINT8, 	.size = sizeof(uint8_t), .array_size = 3},
	{.name = "out_en", 			.addr = P60_PDU_HK_OUT_EN(0),		.type = PARAM_UINT8, 	.size = sizeof(uint8_t), .array_size = 9},
	{.name = "bootcause", 		.addr = P60_PDU_HK_BOOT_CAUSE,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_READONLY},
	{.name = "bootcnt", 		.addr = P60_PDU_HK_BOOT_COUNTER,	.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_PERSIST},
	{.name = "uptime", 			.addr = P60_PDU_HK_UPTIME,			.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_READONLY},
	{.name = "resetcause", 		.addr = P60_PDU_HK_RESET_CAUSE,		.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .flags = PARAM_F_PERSIST},
	{.name = "batt_mode", 		.addr = P60_PDU_HK_BATT_MODE,		.type = PARAM_UINT8, 	.size = sizeof(uint8_t)},
	{.name = "latchup", 		.addr = P60_PDU_HK_LATCHUP(0),		.type = PARAM_UINT16, 	.size = sizeof(uint16_t), .array_size = 9, .flags = PARAM_F_PERSIST},
	{.name = "device_type", 	.addr = P60_PDU_HK_DEVICE_TYPE(0),	.type = PARAM_UINT8, 	.size = sizeof(uint8_t),  .array_size = 8},
	{.name = "device_status", 	.addr = P60_PDU_HK_DEVICE_STATUS(0),.type = PARAM_UINT8, 	.size = sizeof(uint8_t),  .array_size = 8},
	{.name = "wdt_cnt_gnd", 	.addr = P60_PDU_HK_CNT_WDTGND,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_PERSIST},
	{.name = "wdt_cnt_i2c", 	.addr = P60_PDU_HK_CNT_WDTI2C,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_PERSIST},
	{.name = "wdt_cnt_can", 	.addr = P60_PDU_HK_CNT_WDTCAN,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .flags = PARAM_F_PERSIST},
	{.name = "wdt_cnt_csp", 	.addr = P60_PDU_HK_CNT_WDTCSP(0),	.type = PARAM_UINT32, 	.size = sizeof(uint32_t), .array_size = 2, .flags = PARAM_F_PERSIST},
	{.name = "wdt_gnd_left", 	.addr = P60_PDU_HK_WDTGND_LEFT,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t)},
	{.name = "wdt_i2c_left", 	.addr = P60_PDU_HK_WDTI2C_LEFT,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t)},
	{.name = "wdt_can_left", 	.addr = P60_PDU_HK_WDTCAN_LEFT,		.type = PARAM_UINT32, 	.size = sizeof(uint32_t)},
	{.name = "wdt_csp_left", 	.addr = P60_PDU_HK_WDTCSP_LEFT(0),	.type = PARAM_UINT8,	.size = sizeof(uint8_t), .array_size = 2},
};

const void* p60_pdu_get_table_rows(uint8_t tableId, unsigned* count) {
	switch (tableId) {
		case P60_PDU_TBL_CONF:
			if (count)
				*count = sizeof(p60_pdu_tblspec_conf) / sizeof(p60_pdu_tblspec_conf[0]);
			return p60_pdu_tblspec_conf;
		case P60_PDU_TBL_CAL:
			if (count)
				*count = sizeof(p60_pdu_tblspec_cal) / sizeof(p60_pdu_tblspec_cal[0]);
			return p60_pdu_tblspec_cal;
		case P60_PDU_TBL_HK:
			if (count)
				*count = sizeof(p60_pdu_tblspec_hk) / sizeof(p60_pdu_tblspec_hk[0]);
			return p60_pdu_tblspec_hk;
		default: break;
	}
	return NULL;
}

int p60_pdu_get_table_hk(void* hk)
{
    return p60_table_get(P60_PDU_NODE,
						 P60_PDU_TBL_HK,
						 p60_pdu_tblspec_hk,
						 sizeof(p60_pdu_tblspec_hk) / sizeof(p60_pdu_tblspec_hk[0]),
						 hk,
						 P60_PDU_HK_SIZE,
						 1000);
}

int p60_pdu_get_table_conf(void* hk)
{
    return p60_table_get(P60_PDU_NODE,
						 P60_PDU_TBL_CONF,
						 p60_pdu_tblspec_conf,
						 sizeof(p60_pdu_tblspec_conf) / sizeof(p60_pdu_tblspec_conf[0]),
						 hk,
						 P60_PDU_CONF_SIZE,
						 1000);
}

int p60_pdu_get_table_cal(void* hk) {
    return p60_table_get(P60_PDU_NODE,
						 P60_PDU_TBL_CAL,
						 p60_pdu_tblspec_cal,
						 sizeof(p60_pdu_tblspec_cal) / sizeof(p60_pdu_tblspec_cal[0]),
						 hk,
						 P60_PDU_CAL_SIZE,
						 1000);
}

int p60_pdu_set_channel_single(uint8_t ch,
							   bool on,
							   uint32_t timeout)
{
	if (ch > 9) {
		return GS_ERROR_RANGE;
	}
	return p60_param_set(P60_PDU_NODE,
						 P60_PDU_TBL_CONF,
						 P60_PDU_OUT_EN(ch),
						 PARAM_UINT8,
						 &on,
						 sizeof(on),
						 timeout);
}

int p60_pdu_get_channel_single(uint8_t ch,
							   bool* on,
							   uint32_t timeout)
{
	if (ch > 9) {
		return GS_ERROR_RANGE;
	}
	return p60_param_get(P60_PDU_NODE,
						 P60_PDU_TBL_HK,
						 P60_PDU_HK_OUT_EN(ch),
						 PARAM_UINT8,
						 on,
						 sizeof(*on),
						 timeout);
}

int p60_pdu_set_channels(bool* status,
						 uint32_t timeout)
{
	return p60_param_set(P60_PDU_NODE,
						 P60_PDU_TBL_CONF,
						 P60_PDU_OUT_EN(0),
						 PARAM_UINT8,
						 status,
						 9,
						 timeout);
}

int p60_pdu_get_channel(bool* status,
						uint32_t timeout)
{
	return p60_param_get(P60_PDU_NODE,
						 P60_PDU_TBL_HK,
						 P60_PDU_HK_OUT_EN(0),
						 PARAM_UINT8,
						 status,
						 9,
						 timeout);
}

int p60_pdu_reset_gndwdt(uint32_t timeout)
{
	uint8_t magic = 0x78;
	return csp_transaction(CSP_PRIO_HIGH,
					       P60_PDU_NODE,
						   P60_PORT_GNDWDT_RESET,
						   timeout,
						   &magic, 1, NULL, 0);
}
