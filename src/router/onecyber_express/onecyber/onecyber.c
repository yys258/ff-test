/**
 * Copyright (c), 2012~2024 iot.10086.cn All Rights Reserved
 *
 * @file onecyber.c
 * @date 2024/01/22
 * @brief
 */

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include "onecyber.h"
#include "plat_osl.h"
#include "plat_time.h"
#include "log.h"
#include "cJSON.h"
#include "utils.h"
#include "data_coll_api.h"
#include "data_coll.h"
#include "tm_api.h"
#include "defines.h"

/*****************************************************************************/
/* Local Definitions ( Constant and Macro )                                  */
/*****************************************************************************/

/*****************************************************************************/
/* Structures, Enum and Typedefs                                             */
/*****************************************************************************/

/*****************************************************************************/
/* Local Function Prototype                                                  */
/*****************************************************************************/
static int32_t plat_conn_info(struct tm_plat_config_t *plat_cfg);

/*****************************************************************************/
/* Local Variables                                                           */
/*****************************************************************************/

/*****************************************************************************/
/* Global Variables                                                          */
/*****************************************************************************/

/*****************************************************************************/
/* Function Implementation                                                   */
/*****************************************************************************/

void platform_conn_handle(struct tm_plat_config_t *plat_cfg, 
                          struct tm_cb_tbl_t *cb_tbl, 
                          PLAT_STAT *plat_conn_stat)
{
    static int8_t plat_conn_error = 0;


    switch (*plat_conn_stat)
    {
    case PLAT_ConnNone:
        /* code */
        *plat_conn_stat = PLAT_GetConf;
        break;

    case PLAT_GetConf:
        if (0 == data_coll_dev_conf_impl(plat_cfg))
        {
            data_coll_init(plat_cfg, cb_tbl);

            *plat_conn_stat = PLAT_GetConnInfo;
        }
        else
        {
            logi("data_coll_dev_conf failed");
            time_delay(5);
        }
        break;

    case PLAT_GetConnInfo:
        if (0 == plat_conn_info(plat_cfg))
        {
            *plat_conn_stat = PLAT_ConnInit;
        }
        else
        {
            logi("plat_conn_info failed");
            time_delay(30);

            data_coll_dev_conf_impl(plat_cfg); //重新获取注册参数，避免前期获取到的参数错误

            if (plat_conn_error++ > 3)
            {
                if (0 == data_update_dev_conf_impl(plat_cfg, 0))
                {
                    logi("Using registered info, product:%s, device:%s, access_ky:%s", plat_cfg->product_id, plat_cfg->device_id, plat_cfg->auth_code);
                    *plat_conn_stat = PLAT_ConnInit;
                }
                else
                {
                    logw("Can't get registered info, continue register");
                }
            }
        }
        break;

    case PLAT_ConnInit:
        if (0 == tm_init(plat_cfg, cb_tbl))
        {
            *plat_conn_stat = PLAT_ConnLogin;
        }
        else
        {
            logi("tm_init failed");
            time_delay(5);
        }
        break;

    case PLAT_ConnLogin:
        if (0 == tm_login(plat_cfg, CONFIG_REPLY_TIMEOUT_MAX))
        {
            *plat_conn_stat  = PLAT_ConnOK;
        }
        else
        {
            logi("tm_login failed");
            time_delay(30);
        }
        break;

    case PLAT_ConnOK:
        if (0 != tm_step(500))
        {
            if (plat_conn_error++ > 2)
            {
                plat_conn_error = 0;
                *plat_conn_stat = PLAT_ConnExit;
            }
        }
        break;

    case PLAT_ConnExit:
        tm_logout(CONFIG_REPLY_TIMEOUT_MAX);
        tm_deinit();
        data_coll_deinit();
        *plat_conn_stat = PLAT_GetConf;
        break;

    default:
        tm_deinit();
        break;
    }
}


static int32_t plat_conn_info(struct tm_plat_config_t *plat_cfg)
{
    int32_t ret = -1;
    int8_t cmd[1024] = { 0 };
    int8_t result[256] = { 0 };
    int8_t item_name[16];
    int8_t code_name[16];

    if (plat_cfg->auto_reg)
    {
        osl_strcpy(item_name, "result");
        osl_strcpy(code_name, "apikey");

        osl_memset(cmd, 0, sizeof(cmd));
        osl_sprintf(cmd, "%s.%s", plat_cfg->manufacturer, plat_cfg->product_name);

        osl_memset(result, 0, sizeof(result));
        if (md5_calc(cmd, osl_strlen(cmd), result) != 0)
        {
            loge("calculate MD5 of %s failed", cmd);
        }

        osl_memset(cmd, 0, sizeof(cmd));
        osl_sprintf(cmd, "%s.%s", &result[16], plat_cfg->imei);

        osl_memset(result, 0, sizeof(result));
        if (md5_calc(cmd, osl_strlen(cmd), result) != 0)
        {
            loge("calculate MD5 of %s failed", cmd);
        }

        osl_memset(cmd, 0, sizeof(cmd));
        osl_sprintf(cmd, "curl --connect-timeout 5 -X POST -k --location 'https://%s:%d/onecyber/cpe/v1/device/autoRegister' "
                    "-H 'accept: */*' -H 'Content-Type: application/json;charset=utf-8' "
                    "-H 'Ocb-Device-Register-Signature:%s' "
                    "-d '{\"deviceModel\":\"%s\", \"factory\":\"%s\", \"imei\":\"%s\", \"imsi\":\"%s\", \"iccid\":\"%s\"}'", 
                    plat_cfg->server_param.register_addr, plat_cfg->server_param.register_port,
                    result, plat_cfg->product_name, plat_cfg->manufacturer, 
                    plat_cfg->imei, plat_cfg->imsi, plat_cfg->iccid);
    }
    else
    {
        osl_strcpy(item_name, "data");
        osl_strcpy(code_name, "deviceSecret");

        osl_memset(cmd, 0, sizeof(cmd));
        osl_sprintf(cmd, "curl -s --location --request GET 'http://%s:%d/cpe?imei=%s' ",
                    plat_cfg->server_param.connect_addr, plat_cfg->server_param.connect_port, plat_cfg->imei);
        // osl_sprintf(cmd, "curl -k -s --location --request GET 'https://%s:%d/cpe?imei=%s' ",
        //         plat_cfg->server_param.connect_addr, plat_cfg->server_param.connect_port, plat_cfg->imei);
    }
    logd("register cmd:%s", cmd);

    if (0 == system_call(cmd, result, sizeof(result)))
    {
        logd("response:%s", result);

        cJSON *cjson = cJSON_Parse((const char *)result);
        if (cjson != NULL)
        {
            cJSON *item = cJSON_GetObjectItem(cjson, item_name);
            if (item != NULL && item->type != cJSON_NULL)
            {
                osl_sprintf(plat_cfg->product_id, "%d", cJSON_GetObjectItem(item, "productId")->valueint);
                osl_sprintf(plat_cfg->device_id, "%d", cJSON_GetObjectItem(item, "deviceId")->valueint);
                osl_sprintf(plat_cfg->auth_code, "%s", cJSON_GetObjectItem(item, code_name)->valuestring);

                ret = 0;
            }

            cJSON_Delete(cjson);

            data_update_dev_conf_impl(plat_cfg, 1);
        }
    }
    else
    {
        loge("Get register info failed with response:%s", result);
    }

    return ret;
}