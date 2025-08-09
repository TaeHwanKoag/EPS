/************************************************************************
 * NASA Docket No. GSC-18,719-1, and identified as “core Flight System: Bootes”
 *
 * Copyright (c) 2020 United States Government as represented by the
 * Administrator of the National Aeronautics and Space Administration.
 * All Rights Reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"); you may
 * not use this file except in compliance with the License. You may obtain
 * a copy of the License at http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 ************************************************************************/

/**
 * \file
 *   This file contains the source code for the EPS App Ground Command-handling functions
 */

/*
** Include Files:
*/
#include "eps_app.h"
#include "eps_cmds.h"
#include "eps_msg.h"
#include "eps_eventids.h"
#include "eps_version.h"
#include "eps_msg.h"

#include "p31u.h"

// Where do we process the return value?

extern EPS_AppData_t EPS_AppData;

void EPS_P31U_SetOutputSingleCmd(const EPS_P31U_SetOutputSingleCmd_t *Msg)
{
    int ret;
    ret = p31u_set_output_single(Msg->Payload.channel,
                                 Msg->Payload.value,
                                 Msg->Payload.delay);
    EPS_AppData.Report.RetCode = ret;
    
}

void EPS_P31U_SetOutputsCmd(const EPS_P31U_SetOutputsCmd_t *Msg)
{
    p31u_set_outputs(Msg->Payload.mask);
}

void EPS_P31U_ResetWdtCmd(const EPS_P31U_ResetWdtCmd_t *Msg)
{
    p31u_reset_wdt();
}

void EPS_P31U_ResetCountersCmd(const EPS_P31U_ResetCountersCmd_t* Msg)
{
    p31u_reset_counters();
}

void EPS_P31U_HardResetCmd(const EPS_P31U_HardResetCmd_t *Msg)
{
    p31u_hard_reset();
}

void EPS_P31U_GetHkAllCmd(const EPS_P31U_GetHkAllCmd_t *Msg)
{
    p31u_gethk_all((p31u_hk_t*) EPS_AppData.Report.Data);
}

void EPS_P31U_GetHkOutCmd(const EPS_P31U_GetHkOutCmd_t *Msg)
{
    p31u_gethk_out((p31u_hk_out_t*) EPS_AppData.Report.Data);
}

void EPS_P31U_GetHkViCmd(const EPS_P31U_GetHkViCmd_t *Msg)
{
    p31u_gethk_vi((p31u_hk_vi_t*) EPS_AppData.Report.Data);
}

void EPS_P31U_GetHkWdtCmd(const EPS_P31U_GetHkWdtCmd_t *Msg)
{
    p31u_gethk_wdt((p31u_hk_wdt_t*) EPS_AppData.Report.Data);
}

void EPS_P31U_GetHkBasicCmd(const EPS_P31U_GetHkBasicCmd_t *Msg)
{
    p31u_gethk_basic((p31u_hk_basic_t*) EPS_AppData.Report.Data);
}

void EPS_P31U_GetHkOldCmd(const EPS_P31U_GetHkOldCmd_t *Msg)
{
    p31u_gethk_old((p31u_hkparam_t*) EPS_AppData.Report.Data);
}

void EPS_P31U_GetHkCmd(const EPS_P31U_GetHkCmd_t *Msg)
{
    p31u_gethk( (void*) EPS_AppData.Report.Data, Msg->Payload.id, Msg->Payload.size);
}

void EPS_P31U_SetPvVoltCmd(const EPS_P31U_SetPvVoltCmd_t *Msg)
{
    p31u_set_pv_volt(Msg->Payload.voltage[0],
                     Msg->Payload.voltage[1],
                     Msg->Payload.voltage[2]);
}

void EPS_P31U_SetPvAutoCmd(const EPS_P31U_SetPvAutoCmd_t *Msg)
{
    p31u_set_pv_auto(Msg->Payload.mode);
}

void EPS_P31U_SetHeaterCmd(const EPS_P31U_SetHeaterCmd_t *Msg)
{
    p31u_set_heater(Msg->Payload.cmd,
                    Msg->Payload.heater,
                    Msg->Payload.mode,
                NULL);
}

void EPS_P31U_ConfigCmd(const EPS_P31U_ConfigCmd_t *Msg)
{
    p31u_config_cmd(Msg->Payload.cmd);
}

void EPS_P31U_GetConfigCmd(const EPS_P31U_GetConfigCmd_t *Msg)
{
    p31u_get_config((p31u_config_t*)EPS_AppData.Report.Data);
}

void EPS_P31U_SetConfigCmd(const EPS_P31U_SetConfigCmd_t *Msg)
{
    p31u_config_t conf;
    conf.ppt_mode = Msg->Payload.ppt_mode;
    conf.battheater_mode = Msg->Payload.battheater_mode;
    conf.battheater_low = Msg->Payload.battheater_low;
    conf.battheater_high = Msg->Payload.battheater_high;
    for (int i = 0; i < 8; ++i) {
        conf.output_normal_value[i] = Msg->Payload.output_normal_value[i];
        conf.output_safe_value[i] = Msg->Payload.output_safe_value[i];
        conf.output_initial_on_delay[i] = Msg->Payload.output_initial_on_delay[i];
        conf.output_initial_off_delay[i] = Msg->Payload.output_initial_off_delay[i];
    }
    conf.vboost[0] = Msg->Payload.vboost[0];
    conf.vboost[1] = Msg->Payload.vboost[1];
    conf.vboost[2] = Msg->Payload.vboost[2];

    p31u_set_config(&conf);
}

void EPS_P31U_Config2Cmd(const EPS_P31U_Config2Cmd_t *Msg)
{
    p31u_config2_cmd(Msg->Payload.cmd);
}

void EPS_P31U_GetConfig2Cmd(const EPS_P31U_GetConfig2Cmd_t *Msg)
{
    p31u_get_config2((p31u_config2_t*)EPS_AppData.Report.Data);
}

void EPS_P31U_SetConfig2Cmd(const EPS_P31U_SetConfig2Cmd_t *Msg)
{
    p31u_config2_t conf2;
    conf2.batt_maxvoltage = Msg->Payload.batt_maxvoltage;
    conf2.batt_safevoltage = Msg->Payload.batt_safevoltage;
    conf2.batt_criticalvoltage = Msg->Payload.batt_criticalvoltage;
    conf2.batt_normalvoltage = Msg->Payload.batt_normalvoltage;
    conf2.reserved1[0] = Msg->Payload.reserved1[0];
    conf2.reserved1[1] = Msg->Payload.reserved1[1];
    conf2.reserved2[0] = Msg->Payload.reserved2[0];
    conf2.reserved2[1] = Msg->Payload.reserved2[1];
    conf2.reserved2[2] = Msg->Payload.reserved2[2];
    conf2.reserved2[3] = Msg->Payload.reserved2[3];

    p31u_set_config2(&conf2);
}

void EPS_P31U_SetConfig3Cmd(const EPS_P31U_SetConfig3Cmd_t *Msg)
{
    p31u_config3_t conf3;
    conf3.version = Msg->Payload.version;
    conf3.cmd = Msg->Payload.cmd;
    conf3.length = Msg->Payload.length;
    conf3.flags = Msg->Payload.flags;
    for (int i = 0; i < 8; ++i) {
        conf3.cur_lim[i] = Msg->Payload.cur_lim[i];
    }
    conf3.cur_ema_gain = Msg->Payload.cur_ema_gain;
    conf3.cspwdt_channel[0] = Msg->Payload.cspwdt_channel[0];
    conf3.cspwdt_channel[1] = Msg->Payload.cspwdt_channel[1];
    conf3.cspwdt_address[0] = Msg->Payload.cspwdt_address[0];
    conf3.cspwdt_address[1] = Msg->Payload.cspwdt_address[1];

    p31u_set_config3(&conf3);
}
