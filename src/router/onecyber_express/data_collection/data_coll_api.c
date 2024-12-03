/**
 * Copyright (c), 2012~2024 iot.10086.cn All Rights Reserved
 *
 * @file data_coll_api.c
 * @date 2024/01/22
 * @brief
 */

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include <stdlib.h>

#include "data_coll_api.h"
#include "plat_osl.h"
#include "utils.h"
#include "log.h"

/*****************************************************************************/
/* Local Definitions ( Constant and Macro )                                  */
/*****************************************************************************/
#define CMD_BUFF_LEN_MAX    1024
#define RESP_BUFF_LEN_MAX   1024

/*****************************************************************************/
/* Structures, Enum and Typedefs                                             */
/*****************************************************************************/

/*****************************************************************************/
/* Local Function Prototype                                                  */
/*****************************************************************************/

/*****************************************************************************/
/* Local Variables                                                           */
/*****************************************************************************/

/*****************************************************************************/
/* Global Variables                                                          */
/*****************************************************************************/
static int8_t g_cmd_buff[CMD_BUFF_LEN_MAX];
static int8_t g_resp_buff[RESP_BUFF_LEN_MAX];

/*****************************************************************************/
/* Function Implementation                                                   */
/*****************************************************************************/
int32_t data_coll_dev_conf_impl(struct tm_plat_config_t *plat_cfg)
{
    int32_t ret = 0;

    // Get product_name/manufacturer from GetInfo01
    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $1}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get Info01.product_name");
        ret = -1;
        goto __EXIT;
    }
    osl_strncpy(plat_cfg->product_name, g_resp_buff, sizeof(plat_cfg->product_name));

    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $2}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get Info01.manufacturer");
        ret = -1;
        goto __EXIT;
    }
    osl_strncpy(plat_cfg->manufacturer, g_resp_buff, sizeof(plat_cfg->manufacturer));

    // Get imei/imsi/iccid from GetInfo02
    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo02 | awk -F '|' '{print $3}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get Info02.imei");
        ret = -1;
        goto __EXIT;
    }
    osl_strncpy(plat_cfg->imei, g_resp_buff, sizeof(plat_cfg->imei));

    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo02 | awk -F '|' '{print $4}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get Info02.imsi");
        ret = -1;
        goto __EXIT;
    }
    osl_strncpy(plat_cfg->imsi, g_resp_buff, sizeof(plat_cfg->imsi));

    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo02 | awk -F '|' '{print $5}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get Info02.iccid");
        ret = -1;
        goto __EXIT;
    }
    osl_strncpy(plat_cfg->iccid, g_resp_buff, sizeof(plat_cfg->iccid));

    // Get register_addr/register_port/connect_addr...etc from GetConnPara
    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetConnPara | awk -F '|' '{print $1}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get GetConnPara.register_addr");
        ret = -1;
        goto __EXIT;
    }
    osl_strncpy(plat_cfg->server_param.register_addr, g_resp_buff, sizeof(plat_cfg->server_param.register_addr));

    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetConnPara | awk -F '|' '{print $2}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get GetConnPara.register_port");
        ret = -1;
        goto __EXIT;
    }
    plat_cfg->server_param.register_port = osl_atoi(g_resp_buff);

    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetConnPara | awk -F '|' '{print $3}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get GetConnPara.connect_addr");
        ret = -1;
        goto __EXIT;
    }
    osl_strncpy(plat_cfg->server_param.connect_addr, g_resp_buff, sizeof(plat_cfg->server_param.connect_addr));

    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetConnPara | awk -F '|' '{print $4}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get GetConnPara.connect_port");
        ret = -1;
        goto __EXIT;
    }
    plat_cfg->server_param.connect_port = osl_atoi(g_resp_buff);

    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetConnPara | awk -F '|' '{print $5}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get GetConnPara.connect_type");
        ret = -1;
        goto __EXIT;
    }
    osl_strncpy(plat_cfg->server_param.connect_type, g_resp_buff, sizeof(plat_cfg->server_param.connect_type));

    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetConnPara | awk -F '|' '{print $6}'", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get GetConnPara.period_time");
        ret = -1;
        goto __EXIT;
    }
    plat_cfg->period_time = osl_atoi(g_resp_buff);

    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetConnPara | awk -F '|' '{print $7}' 2>&1", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get GetConnPara.enable");
        ret = -1;
        goto __EXIT;
    }
    osl_strncpy(plat_cfg->enable, g_resp_buff, sizeof(plat_cfg->enable));

    osl_strncpy(g_cmd_buff, "onecyber_express_intf GetConnPara | awk -F '|' '{print $8}' 2>&1", CMD_BUFF_LEN_MAX);
    if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
        loge("Can't get GetConnPara.auto_reg");
        ret = -1;
        goto __EXIT;
    }
    plat_cfg->auto_reg = osl_atoi(g_resp_buff);


__EXIT:
    return ret;
}

int32_t data_update_dev_conf_impl(struct tm_plat_config_t *plat_cfg, int8_t isRegistered)
{
    int32_t ret = 0;

    if (isRegistered) //已注册，更新参数
    {
        osl_sprintf(g_cmd_buff, "onecyber_express_intf SetMqttPara %s %s %s", 
                    plat_cfg->product_id, plat_cfg->device_id, plat_cfg->auth_code);
        system(g_cmd_buff);
    }
    else
    {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetMqttPara | awk -F '|' '{print $1}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get GetConnPara.product_id");
            ret = -1;
            goto __EXIT;
        }
        osl_strncpy(plat_cfg->product_id, g_resp_buff, sizeof(plat_cfg->product_id));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetMqttPara | awk -F '|' '{print $2}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get GetConnPara.device_id");
            ret = -1;
            goto __EXIT;
        }
        osl_strncpy(plat_cfg->device_id, g_resp_buff, sizeof(plat_cfg->device_id));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetMqttPara | awk -F '|' '{print $3}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get GetConnPara.auth_code");
            ret = -1;
            goto __EXIT;
        }
        osl_strncpy(plat_cfg->auth_code, g_resp_buff, sizeof(plat_cfg->auth_code));
    }

__EXIT:
    return ret;
}

int32_t data_coll_info01_impl(prop_OneBox_Info01_t *info01, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $1}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info01.product_name");
        }
        // info01->product_name = osl_strdup(g_resp_buff);
        osl_strncpy(info01->product_name, g_resp_buff, sizeof(info01->product_name));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $2}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info01.manufacturer");
        }
        // info01->manufacturer = osl_strdup(g_resp_buff);
        osl_strncpy(info01->manufacturer, g_resp_buff, sizeof(info01->manufacturer));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $3}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info01.moduleManufacturer");
        }
        // info01->moduleManufacturer = osl_strdup(g_resp_buff);
        osl_strncpy(info01->moduleManufacturer, g_resp_buff, sizeof(info01->moduleManufacturer));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $4}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info01.moduleType");
        }
        // info01->moduleType = osl_strdup(g_resp_buff);
        osl_strncpy(info01->moduleType, g_resp_buff, sizeof(info01->moduleType));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $5}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info01.moduleVersion");
        }
        // info01->moduleVersion = osl_strdup(g_resp_buff);
        osl_strncpy(info01->moduleVersion, g_resp_buff, sizeof(info01->moduleVersion));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $6}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info01.cpuModel");
        }
        // info01->cpuModel = osl_strdup(g_resp_buff);
        osl_strncpy(info01->cpuModel, g_resp_buff, sizeof(info01->cpuModel));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $7}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info01.ramSize");
        }
        info01->ramSize = osl_atol(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $8}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info01.flashSize");
        }
        info01->flashSize = osl_atol(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $9}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info01.mac");
        }
        // info01->mac = osl_strdup(g_resp_buff);
        osl_strncpy(info01->mac, g_resp_buff, sizeof(info01->mac));
    } else {
        // if (info01->product_name)
        //     osl_free(info01->product_name);
        // if (info01->manufacturer)
        //     osl_free(info01->manufacturer);
        // if (info01->moduleManufacturer)
        //     osl_free(info01->moduleManufacturer);
        // if (info01->moduleType)
        //     osl_free(info01->moduleType);
        // if (info01->moduleVersion)
        //     osl_free(info01->moduleVersion);
        // if (info01->cpuModel)
        //     osl_free(info01->cpuModel);
        // if (info01->mac)
        //     osl_free(info01->mac);
    }


    return ret;
}

int32_t data_coll_info02_impl(prop_OneBox_Info02_t *info02, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo02 | awk -F '|' '{print $1}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get info02.hardwareVersion");
        }
        // info02->hardwareVersion = osl_strdup(g_resp_buff);
        osl_strncpy(info02->hardwareVersion, g_resp_buff, sizeof(info02->hardwareVersion));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo02 | awk -F '|' '{print $2}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get info02.softwareVersion");
        }
        // info02->softwareVersion = osl_strdup(g_resp_buff);
        osl_strncpy(info02->softwareVersion, g_resp_buff, sizeof(info02->softwareVersion));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo02 | awk -F '|' '{print $3}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get info02.imei");
        }
        // info02->imei = osl_strdup(g_resp_buff);
        osl_strncpy(info02->imei, g_resp_buff, sizeof(info02->imei));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo02 | awk -F '|' '{print $4}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get info02.imsi");
        }
        // info02->imsi = osl_strdup(g_resp_buff);
        osl_strncpy(info02->imsi, g_resp_buff, sizeof(info02->imsi));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo02 | awk -F '|' '{print $5}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info02.iccid");
        }
        // info02->iccid = osl_strdup(g_resp_buff);
        osl_strncpy(info02->iccid, g_resp_buff, sizeof(info02->iccid));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo02 | awk -F '|' '{print $6}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get Info02.sn");
        }
        // info02->sn = osl_strdup(g_resp_buff);
        osl_strncpy(info02->sn, g_resp_buff, sizeof(info02->sn));
    } else {
        // if (info02->hardwareVersion)
        //     osl_free(info02->hardwareVersion);
        // if (info02->softwareVersion)
        //     osl_free(info02->softwareVersion);
        // if (info02->imei)
        //     osl_free(info02->imei);
        // if (info02->imsi)
        //     osl_free(info02->imsi);
        // if (info02->iccid)
        //     osl_free(info02->iccid);
        // if (info02->sn)
        //     osl_free(info02->sn);
    }


    return ret;
}

int32_t data_coll_status_impl(prop_OneBox_Status_t *status, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetStatus | awk -F '|' '{print $1}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get status.localTime");
        }
        // status->localTime = osl_strdup(g_resp_buff);
        osl_strncpy(status->localTime, g_resp_buff, sizeof(status->localTime));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetStatus | awk -F '|' '{print $2}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get status.runTime");
        }
        // status->runTime = osl_strdup(g_resp_buff);
        osl_strncpy(status->runTime, g_resp_buff, sizeof(status->runTime));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetStatus | awk -F '|' '{print $3}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get status.CPU");
        }
        status->CPU = osl_atof(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetStatus | awk -F '|' '{print $4}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get status.RAM");
        }
        status->RAM = osl_atol(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetStatus | awk -F '|' '{print $5}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get status.Flash");
        }
        status->Flash = osl_atol(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetStatus | awk -F '|' '{print $6}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get status.temperature");
        }
        status->temperature = osl_atof(g_resp_buff);
    } else {
        // if (status->localTime)
        //     osl_free(status->localTime);
        // if (status->runTime)
        //     osl_free(status->runTime);
    }

    
    return ret;
}

int32_t data_coll_netinfo01_impl(prop_OneBox_NetInfo01_t *netInfo01, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo01 | awk -F '|' '{print $1}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get NetInfo01.downlinkSINR");
        }
        netInfo01->downlinkSINR = osl_atoi(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo01 | awk -F '|' '{print $2}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get NetInfo01.downlinkCQI");
        }
        netInfo01->downlinkCQI = osl_atoi(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo01 | awk -F '|' '{print $3}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get NetInfo01.uplinkMCS");
        }
        netInfo01->uplinkMCS = osl_atoi(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo01 | awk -F '|' '{print $4}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get NetInfo01.downlinkMCS");
        }
        netInfo01->downlinkMCS = osl_atoi(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo01 | awk -F '|' '{print $5}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get NetInfo01.downlinkBLER");
        }
        netInfo01->downlinkBLER = osl_atoi(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo01 | awk -F '|' '{print $6}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get NetInfo01.DevTransPower");
        }
        // netInfo01->DevTransPower = osl_strdup(g_resp_buff);
        osl_strncpy(netInfo01->DevTransPower, g_resp_buff, sizeof(netInfo01->DevTransPower));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo01 | awk -F '|' '{print $7}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get NetInfo01.uplinkPeakRate");
        }
        netInfo01->uplinkPeakRate = osl_atof(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo01 | awk -F '|' '{print $8}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get NetInfo01.downlinkPeakRate");
        }
        netInfo01->downlinkPeakRate = osl_atof(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo01 | awk -F '|' '{print $9}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get NetInfo01.uplinkAverageRate");
        }
        netInfo01->uplinkAverageRate = osl_atof(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo01 | awk -F '|' '{print $10}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get NetInfo01.downlinkAverageRate");
        }
        netInfo01->downlinkAverageRate = osl_atof(g_resp_buff);
    } else {
        // if (netInfo01->DevTransPower)
        //     osl_free(netInfo01->DevTransPower);
    }


    return ret;
}

int32_t data_coll_netinfo02_impl(prop_OneBox_NetInfo02_t *netInfo02, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo02 | awk -F '|' '{print $1}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get netInfo02->cellID");
        }
        netInfo02->cellID = osl_atol(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo02 | awk -F '|' '{print $2}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get netInfo02->sliceIDI");
        }
        netInfo02->sliceID = osl_atol(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo02 | awk -F '|' '{print $3}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get netInfo02->PCI");
        }
        netInfo02->PCI = osl_atol(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo02 | awk -F '|' '{print $4}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get netInfo02->sysmode");
        }
        // netInfo02->sysmode = osl_strdup(g_resp_buff);
        osl_strncpy(netInfo02->sysmode, g_resp_buff, sizeof(netInfo02->sysmode));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo02 | awk -F '|' '{print $5}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get netInfo02->CellEARFCN");
        }
        netInfo02->CellEARFCN = osl_atol(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo02 | awk -F '|' '{print $6}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get netInfo02->cellBandwidth");
        }
        netInfo02->cellBandwidth = osl_atol(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetNetInfo02 | awk -F '|' '{print $7}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get netInfo02->APN_DNN");
        }
        // netInfo02->APN_DNN = osl_strdup(g_resp_buff);
        osl_strncpy(netInfo02->APN_DNN, g_resp_buff, sizeof(netInfo02->APN_DNN));
    } else {
        // if (netInfo02->sysmode)
        //     osl_free(netInfo02->sysmode);
        // if (netInfo02->APN_DNN)
        //     osl_free(netInfo02->APN_DNN);
    }

    return ret;
}

int32_t data_coll_LBS_impl(prop_OneNET_LBS_t LBSInfo[], uint8_t *cnt, int8_t isCleanUp)
{
    int32_t ret = 0;
    int8_t tmp_resp_buff[512];

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetLBS | awk -F ';' '{print $1}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get LBS count");
        }
        *cnt = osl_atoi(g_resp_buff);

        for (uint8_t i = 0; i < *cnt; i++)
        {
            osl_sprintf(g_cmd_buff, "onecyber_express_intf GetLBS | awk -F ';' '{printf $%d}'", i+2);
            if (system_call(g_cmd_buff, tmp_resp_buff, sizeof(tmp_resp_buff)) != 0) {
                loge("Can't get LBS info");
            }

            if (osl_strlen(tmp_resp_buff) != 0)
            {
                osl_sprintf(g_cmd_buff, "echo -s '%s' | awk -F '|' '{print $1+0}'", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get LBS.mnc");
                }
                LBSInfo[i].mnc = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -s '%s' | awk -F '|' '{print $2+0}'", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get LBS.mcc");
                }
                LBSInfo[i].mcc = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -s '%s' | awk -F '|' '{print $3}'", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get LBS.lac");
                }
                LBSInfo[i].lac = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -s '%s' | awk -F '|' '{print $4}'", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get LBS.cid");
                }
                LBSInfo[i].cid = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -s '%s' | awk -F '|' '{print $5}'", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get LBS.networkType");
                }
                LBSInfo[i].networkType = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -s '%s' | awk -F '|' '{print $6}'", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get LBS.ss");
                }
                LBSInfo[i].ss = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -s '%s' | awk -F '|' '{print $7}'", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get LBS.signalLength");
                }
                LBSInfo[i].signalLength = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -s '%s' | awk -F '|' '{print $8}'", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get LBS.ta");
                }
                LBSInfo[i].ta = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -s '%s' | awk -F '|' '{print $9}'", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get LBS.flag");
                }
                LBSInfo[i].flag = osl_atoi(g_resp_buff);
            }
        }
    } else {
        //
    }

    

    return ret;
}

int32_t data_coll_RSRP_impl(prop_downlinkRSRP_t *RSRP, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetRSRP | awk -F '|' '{print $1}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get rsrp.cmcc");
        }
        RSRP->cmcc = osl_atoi(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetRSRP | awk -F '|' '{print $2}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get rsrp.cucc");
        }
        RSRP->cmcc = osl_atoi(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetRSRP | awk -F '|' '{print $3}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get rsrp.ctcc");
        }
        RSRP->cmcc = osl_atoi(g_resp_buff);
    } else {
        //
    }

    return ret;
}

int32_t data_coll_RSSI_impl(prop_downlinkRSSI_t *RSSI, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetRSSI | awk -F '|' '{print $1}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get rssi.cmcc");
        }
        RSSI->cmcc = osl_atoi(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetRSSI | awk -F '|' '{print $2}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get rssi.cucc");
        }
        RSSI->cmcc = osl_atoi(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetRSSI | awk -F '|' '{print $3}'", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get rssi.ctcc");
        }
        RSSI->cmcc = osl_atoi(g_resp_buff);
    } else {
        //
    }

    return ret;
}

int32_t data_coll_flow_impl(prop_flow5G_t *flow, int8_t collType, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_sprintf(g_cmd_buff, "onecyber_express_intf GetWanFlow rx %d 2>&1", collType);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get flow.rx");
        }
        flow->downlink5minsum = osl_atol(g_resp_buff);

        osl_sprintf(g_cmd_buff, "onecyber_express_intf GetWanFlow tx %d 2>&1", collType);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get flow.tx");
        }
        flow->uplink5minsum = osl_atol(g_resp_buff);
    } else {
        //
    }

    return ret;
}

int32_t data_coll_gwIP_impl(int8_t *IP, size_t length, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetInfo01 | awk -F '|' '{print $10}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get gw IP");
        }
        // *IP = osl_strdup(g_resp_buff);
        osl_strncpy(IP, g_resp_buff, length);
    } else {
        // if (*IP)
        //     osl_free(*IP);
    }

    return ret;
}

int32_t data_coll_accessDev_impl(prop_accessDevice_t accessDev[], uint8_t *cnt, int8_t isCleanUp)
{
    int32_t ret = 0;
    uint8_t i;
    int8_t tmp_resp_buff[512];

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetAccessDev | awk -F ';' '{print $1}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get accessDev count");
        }
        *cnt = osl_atoi(g_resp_buff);

        for (i = 0; i < *cnt; i++)
        {
            osl_sprintf(g_cmd_buff, "onecyber_express_intf GetAccessDev | awk -F ';' '{printf $%d}' 2>&1", i+2);
            if (system_call(g_cmd_buff, tmp_resp_buff, sizeof(tmp_resp_buff)) != 0) {
                loge("Can't get accessDev info");
            }

            if (osl_strlen(tmp_resp_buff) != 0)
            {
                osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $1}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get accessDev.wirelessconnet");
                }
                accessDev[i].wirelessconnet = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $2}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get accessDev.name");
                }
                // accessDev[i].name = osl_strdup(g_resp_buff);
                osl_strncpy(accessDev[i].name, g_resp_buff, sizeof(accessDev[i].name));

                osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $3}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get accessDev.online");
                }
                accessDev[i].online = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $4}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get accessDev.ip");
                }
                // accessDev[i].ip = osl_strdup(g_resp_buff);
                osl_strncpy(accessDev[i].ip, g_resp_buff, sizeof(accessDev[i].ip));

                osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $5}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    loge("Can't get accessDev.mac");
                }
                // accessDev[i].mac = osl_strdup(g_resp_buff);
                osl_strncpy(accessDev[i].mac, g_resp_buff, sizeof(accessDev[i].mac));

                osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $6}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    // loge("Can't get accessDev.uplinkRate");
                }
                accessDev[i].uplinkRate = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $7}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    // loge("Can't get accessDev.downlinkRate");
                }
                accessDev[i].downlinkRate = osl_atoi(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $8}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    // loge("Can't get accessDev.uplink5minsum");
                }
                accessDev[i].uplink5minsum = osl_atol(g_resp_buff);

                osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $9}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    // loge("Can't get accessDev.uplink5minsum");
                }
                accessDev[i].downlink5minsum = osl_atol(g_resp_buff);
            }
        }
    } else {
        // for (i = 0; i < *cnt; i++)
        // {
        //     if (accessDev[i].name)
        //         osl_free(accessDev[i].name);
            
        //     if (accessDev[i].ip)
        //         osl_free(accessDev[i].ip);
            
        //     if (accessDev[i].mac)
        //         osl_free(accessDev[i].mac);
        // }
    }


    return ret;
}

int32_t data_coll_wifiInfo_get_impl(prop_wifiInfo_t *wifiInfo, int8_t isCleanUp)
{
    int32_t ret = 0;
    const int8_t *name = (wifiInfo->type == 1) ? "2.4G" : "5.8G";

    if (0 == isCleanUp) {
        osl_sprintf(g_cmd_buff, "onecyber_express_intf GetWifiInfo %s | awk -F '|' '{print $1}' 2>&1", name);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get wifiInfo.on");
        }
        wifiInfo->on = osl_atoi(g_resp_buff);

        osl_sprintf(g_cmd_buff, "onecyber_express_intf GetWifiInfo %s | awk -F '|' '{print $2}' 2>&1", name);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get wifiInfo.broadcast");
        }
        wifiInfo->broadcast = osl_atoi(g_resp_buff);

        osl_sprintf(g_cmd_buff, "onecyber_express_intf GetWifiInfo %s | awk -F '|' '{print $3}' 2>&1", name);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get wifiInfo.ssid");
        }
        // wifiInfo->ssid = osl_strdup(g_resp_buff);
        osl_strncpy(wifiInfo->ssid, g_resp_buff, sizeof(wifiInfo->ssid));

        osl_sprintf(g_cmd_buff, "onecyber_express_intf GetWifiInfo %s | awk -F '|' '{print $4}' 2>&1", name);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get wifiInfo.algorithm");
        }
        wifiInfo->algorithm = osl_atoi(g_resp_buff);

        osl_sprintf(g_cmd_buff, "onecyber_express_intf GetWifiInfo %s | awk -F '|' '{print $5}' 2>&1", name);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get wifiInfo.encrypt");
        }
        // wifiInfo->encrypt = osl_strdup(g_resp_buff);
        osl_strncpy(wifiInfo->encrypt, g_resp_buff, sizeof(wifiInfo->encrypt));

        osl_sprintf(g_cmd_buff, "onecyber_express_intf GetWifiInfo %s | awk -F '|' '{print $6}' 2>&1", name);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            // loge("Can't get wifiInfo.password");
        }
        // wifiInfo->password = osl_strdup(g_resp_buff);
        osl_strncpy(wifiInfo->password, g_resp_buff, sizeof(wifiInfo->password));
    } else {
        // if (wifiInfo->ssid)
        //     osl_free(wifiInfo->ssid);
        // if (wifiInfo->encrypt)
        //     osl_free(wifiInfo->encrypt);
        // if (wifiInfo->password)
        //     osl_free(wifiInfo->password);
    }

    return ret;
}

int32_t data_coll_wifiInfo_set_impl(prop_wifiInfo_t *wifiInfo)
{
    const int8_t *name = (wifiInfo->type == 1) ? "2.4G" : "5.8G";

    osl_sprintf(g_cmd_buff, "onecyber_express_intf SetWifiInfo %s,%d,%d,%s,%d,%s,%s", name,
                wifiInfo->on, wifiInfo->broadcast, wifiInfo->ssid, 
                wifiInfo->algorithm, wifiInfo->encrypt, wifiInfo->password);
logd("set wifiInfo cmd: %s", g_cmd_buff);

    return system(g_cmd_buff); //调用system_call()将超时
}

int32_t data_coll_blackWhite_get_impl(prop_blackWhite_t *blackWhite, int8_t isCleanUp)
{
    int32_t ret = 0;
    uint8_t i;
    int8_t tmp_resp_buff[256];

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetBlackWhite | awk -F ';' '{print $1}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get blackWhite value");
        }
        blackWhite->value = osl_atoi(g_resp_buff);

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetBlackWhite | awk -F ';' '{print $2}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get blackWhite count");
        }
        blackWhite->cnt = osl_atoi(g_resp_buff);

        for (i = 0; i < blackWhite->cnt; i++)
        {
            osl_sprintf(g_cmd_buff, "onecyber_express_intf GetBlackWhite | awk -F ';' '{printf $%d}' 2>&1", i + 3);
            if (system_call(g_cmd_buff, tmp_resp_buff, sizeof(tmp_resp_buff)) != 0) {
                loge("Can't get blackWhite info");
            }

            if (osl_strlen(tmp_resp_buff) != 0)
            {
                osl_sprintf(g_cmd_buff, "echo '%s' | awk -F ',' '{print $1}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    // logd("Can't get blackWhite info.mac");
                }
                // blackWhite->rules[i].mac = osl_strdup(g_resp_buff);
                osl_strncpy(blackWhite->rules[i].mac, g_resp_buff, sizeof(blackWhite->rules[i].mac));

                osl_sprintf(g_cmd_buff, "echo '%s' | awk -F ',' '{print $2}' 2>&1", tmp_resp_buff);
                if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                    // logd("Can't get blackWhite info.enable");
                }
                blackWhite->rules[i].enableRule = osl_atoi(g_resp_buff);
            }
        }
    } else {
        // for (i = 0; i < blackWhite->cnt; i++)
        // {
        //     if (blackWhite->rules[i].mac)
        //         osl_free(blackWhite->rules[i].mac);

        //     if (blackWhite->rules[i].remark)
        //         osl_free(blackWhite->rules[i].remark);
        // }
    }

    return ret;
}

int32_t data_coll_blackWhite_set_impl(prop_blackWhite_t *blackWhite)
{
    osl_sprintf(g_cmd_buff, "onecyber_express_intf SetBlackWhite %d ", blackWhite->value); //以空格分割黑白名单类型和后续的黑白名单列表

    for (uint8_t i = 0; i < blackWhite->cnt; i++) {
        if (blackWhite->rules[i].enableRule) {
            osl_strcat(g_cmd_buff, blackWhite->rules[i].mac);
            osl_strcat(g_cmd_buff, ","); //以逗号分割每个黑白名单元素，最后会多余一个逗号
        }
    }
logd("set blackWhite cmd:%s", g_cmd_buff);

    return system(g_cmd_buff); //调用system_call()将超时
}


int32_t data_coll_enable_lan_get_impl(int8_t *enable, size_t length, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetEnableLAN 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get EnableLAN");
        }
        osl_strncpy(enable, g_resp_buff, length);
    } else {
        //
    }

    return ret;
}

int32_t data_coll_enable_lan_set_impl(int8_t *enable)
{
    osl_sprintf(g_cmd_buff, "onecyber_express_intf SetEnableLAN %s 2>&1", enable);
logd("set enableLAN cmd:%s", g_cmd_buff);

    return system(g_cmd_buff); //调用system_call()将超时
}

int32_t data_coll_ota_get_impl(ota_inform_t *ota_info, int8_t isCleanUp)
{
    int32_t ret = 0;

    if (0 == isCleanUp) {
        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetOtaUpgrade | awk -F '|' '{print $1}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get ota.version");
        }
        // ota_info->version = osl_strdup(g_resp_buff);
        osl_strncpy(ota_info->version, g_resp_buff, sizeof(ota_info->version));

        osl_strncpy(g_cmd_buff, "onecyber_express_intf GetOtaUpgrade | awk -F '|' '{print $2}' 2>&1", CMD_BUFF_LEN_MAX);
        if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
            loge("Can't get ota.module");
        }
        // ota_info->module = osl_strdup(g_resp_buff);
        osl_strncpy(ota_info->module, g_resp_buff, sizeof(ota_info->module));
    } else {
        // if (ota_info->version)
        //     osl_free(ota_info->version);
        // if (ota_info->module)
        //     osl_free(ota_info->module);
    }

    return ret;
}

int32_t data_coll_ota_set_impl(ota_upgrade_t *upgrade_param, ota_progress_t *progress_param)
{
    int32_t ret = 0;

    osl_sprintf(g_cmd_buff, "onecyber_express_intf SetOtaUpgrade %s %s 2>&1", upgrade_param->url, upgrade_param->md5);
logd("set ota upgrade cmd:%s", g_cmd_buff);
    // ret = system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX);
    ret = system(g_cmd_buff);
    if (ret == 0)
    {
        progress_param->step = "100";
        progress_param->desc = "Upgrade succssed, device will reboot!";
    }
    else if (ret == 1)
    {
        progress_param->step = "-1";
        progress_param->desc = "Upgrade failed!";
    }
    else if (ret == 2)
    {
        progress_param->step = "-2";
        progress_param->desc = "Firmware download failed!";
    }
    else if (ret == 3)
    {
        progress_param->step = "-3";
        progress_param->desc = "Firmware check failed!";
    }
    else if (ret == 4)
    {
        progress_param->step = "-4";
        progress_param->desc = "Firmware burn failed!";
    }

    progress_param->module = upgrade_param->module;

    return 0;
}

int32_t data_coll_ping_impl(svc_ping_in_t *in_param, svc_ping_out_t *out_param, int8_t isCleanUp)
{
    int32_t ret = 0;
    int8_t tmp_resp_buff[512];

    if (0 == isCleanUp) {
        osl_sprintf(g_cmd_buff, "onecyber_express_intf SetPing %d %d %d %s 2>&1", 
                    in_param->type, in_param->cnt, in_param->timeOut, in_param->addr);

        ret = system_call(g_cmd_buff, tmp_resp_buff, sizeof(tmp_resp_buff));
logd("ping cmd:%s, resp:%s, ret:%d", g_cmd_buff, tmp_resp_buff, ret);
        if (ret == 0)
        {
            osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $1}' 2>&1", tmp_resp_buff);
            if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                loge("Can't get ping.min");
            }
            out_param->min = osl_atof(g_resp_buff);

            osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $2}' 2>&1", tmp_resp_buff);
            if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                loge("Can't get ping.max");
            }
            out_param->max = osl_atof(g_resp_buff);

            osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $3}' 2>&1", tmp_resp_buff);
            if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                loge("Can't get ping.avg");
            }
            out_param->avg = osl_atof(g_resp_buff);

            osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $4}' 2>&1", tmp_resp_buff);
            if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                loge("Can't get ping.success");
            }
            out_param->success = osl_atoi(g_resp_buff);

            osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $5}' 2>&1", tmp_resp_buff);
            if (system_call(g_cmd_buff, g_resp_buff, RESP_BUFF_LEN_MAX) != 0) {
                loge("Can't get ping.faiure");
            }
            out_param->faiure = osl_atoi(g_resp_buff);
        }
    } else {
        //
    }

    return ret;
}

int32_t data_coll_tracert_impl(svc_tracert_in_t *in_param, svc_tracert_out_t *out_param, int8_t isCleanUp)
{
    int32_t ret = 0;
    int32_t i;
    int8_t tmp_resp_buff[1024];
    int8_t sub_resp_buff[128];

    if (0 == isCleanUp) {
        osl_sprintf(g_cmd_buff, "onecyber_express_intf SetTracert %d %d %s 2>&1", 
                    in_param->timeOut, in_param->maxHop, in_param->addr);

        ret = system_call(g_cmd_buff, tmp_resp_buff, RESP_BUFF_LEN_MAX);
logd("tracert cmd:%s, resp:%s, ret:%d", g_cmd_buff, tmp_resp_buff, ret);
        if (ret == 0)
        {
            osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F ';' '{print $1}' 2>&1", tmp_resp_buff);
            if (system_call(g_cmd_buff, g_resp_buff, sizeof(g_resp_buff)) != 0) {
                loge("Can't get tracert.node.cnt");
            }
            out_param->cnt = osl_atoi(g_resp_buff);

            for (i = 0; i < out_param->cnt; i++)
            {
                osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F ';' '{print $%d}' 2>&1", tmp_resp_buff, i+2);
                if (system_call(g_cmd_buff, g_resp_buff, sizeof(g_resp_buff)) != 0) {
                    loge("Can't get tracert.node.info");
                }

                if (osl_strlen(g_resp_buff) != 0)
                {
                    osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $1}' 2>&1", g_resp_buff);
                    if (system_call(g_cmd_buff, sub_resp_buff, sizeof(sub_resp_buff)) != 0) {
                        loge("Can't get tracert.node.info.addr");
                    }
                    out_param->node[i].addr = osl_strdup(sub_resp_buff);

                    osl_sprintf(g_cmd_buff, "echo -n '%s' | awk -F '|' '{print $2}' 2>&1", g_resp_buff);
                    if (system_call(g_cmd_buff, sub_resp_buff, sizeof(sub_resp_buff)) != 0) {
                        loge("Can't get tracert.node.info.delay");
                    }
                    out_param->node[i].delay = osl_atof(sub_resp_buff);
                }
            }

            ret = 0;
        }
    } else {
        for (i = 0; i < out_param->cnt; i++)
        {
            if (out_param->node[i].addr)
                osl_free(out_param->node[i].addr);
        }
    }

    return ret;
}
