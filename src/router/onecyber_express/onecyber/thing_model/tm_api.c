/**
 * Copyright (c), 2012~2020 iot.10086.cn All Rights Reserved
 *
 * @file tm_api.c
 * @brief
 */

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "dev_token.h"
#include "plat_osl.h"
#include "plat_time.h"
#include "tm_data.h"
#include "tm_onejson.h"
#include "tm_api.h"
#include "plat_osl.h"
#include "log.h"
#include "err_def.h"
#include "tm_mqtt.h"
#include "utils.h"
#include "defines.h"
#include "data_coll.h"
#include "cJSON.h"
#include "data_coll_api.h"

/*****************************************************************************/
/* Structures, Enum and Typedefs                                             */
/*****************************************************************************/
#define REPLY_STATUS_NONE       0
#define REPLY_STATUS_WAIT       1
#define REPLY_STATUS_RECEIVED   2

struct tm_reply_info_t
{
    int8_t reply_id[48];
    int32_t reply_code;
    void *reply_data;
    uint8_t resp_flag;
    uint16_t reply_status;
    uint8_t reply_as_raw;
};

struct tm_obj_t
{
    int8_t *topic_prefix;
    int8_t *ota_topic_prefix;
    int8_t *topic;
    int8_t *payload;
    struct tm_cb_tbl_t cb_tbl;
    struct tm_reply_info_t reply_info;
};

/*****************************************************************************/
/* Local Function Prototype                                                  */
/*****************************************************************************/

/*****************************************************************************/
/* Local Variables                                                           */
/*****************************************************************************/
static struct tm_obj_t g_tm_obj = { 0 };

/*****************************************************************************/
/* Global Variables                                                          */
/*****************************************************************************/

/*****************************************************************************/
/* Function Implementation                                                   */
/*****************************************************************************/
static int8_t *construct_topic(const int8_t *prefix, const int8_t *suffix)
{
    // uint32_t topic_len = osl_strlen(prefix) + osl_strlen(suffix) + 1;

    // int8_t *topic_buf = osl_malloc(topic_len);
    // if (topic_buf)
    // {
    //     osl_memset(topic_buf, 0, topic_len);
    //     osl_strcat(topic_buf, prefix);
    //     osl_strcat(topic_buf, suffix);
    // }

    // return topic_buf;

    osl_memset(g_tm_obj.topic, 0, CONFIG_SEND_BUF_LEN_MAX - CONFIG_PACKET_PAYLOAD_LEN_MAX);
    osl_sprintf(g_tm_obj.topic, "%s%s", prefix, suffix);

    return g_tm_obj.topic;
}

static int32_t tm_send_response(const int8_t *name, int8_t *msg_id, int32_t msg_code, uint8_t as_raw,
                                void *resp_data, uint32_t resp_data_len, uint32_t timeout_ms)
{
    int8_t *topic   = NULL;
    int8_t *payload = NULL;
    uint32_t payload_len = 0;

    // if (NULL == (payload = osl_malloc(CONFIG_PACKET_PAYLOAD_LEN_MAX)))
    // {
    //     return ERR_NO_MEM;
    // }
    // osl_memset(payload, 0, CONFIG_PACKET_PAYLOAD_LEN_MAX);
    payload = g_tm_obj.payload;
    topic   = construct_topic(g_tm_obj.topic_prefix, name);
    payload_len = tm_onejson_pack_reply(payload, msg_id, msg_code, resp_data, as_raw);

logd("response payload:%s", payload);
    tm_mqtt_send_packet(topic, payload, payload_len, CONFIG_REPLY_TIMEOUT_MAX);

    // osl_free(topic);
    // osl_free(payload);

    return ERR_OK;
}

static int32_t tm_send_response_msg(const int8_t *name, int8_t *msg_id, int32_t msg_code, uint8_t as_raw,
                                    void *resp_data, uint32_t resp_data_len, int8_t *msg, uint32_t timeout_ms)
{
    int8_t *topic   = NULL;
    int8_t *payload = NULL;
    uint32_t payload_len = 0;

    // if(NULL == (payload = osl_malloc(CONFIG_PACKET_PAYLOAD_LEN_MAX)))
    // {
    //     return ERR_NO_MEM;
    // }
    // osl_memset(payload, 0, CONFIG_PACKET_PAYLOAD_LEN_MAX);
    payload = g_tm_obj.payload;
    topic   = construct_topic(g_tm_obj.topic_prefix, name);
    payload_len = tm_onejson_pack_reply_msg(payload, msg_id, msg_code, resp_data, as_raw, msg);
logd("response payload:%s, msg:%s", payload, msg);

    tm_mqtt_send_packet(topic, payload, payload_len, CONFIG_REPLY_TIMEOUT_MAX);

    // osl_free(topic);
    // osl_free(payload);

    return ERR_OK;
}

static int32_t wait_post_reply(int8_t *post_id, handle_t cd_hdl)
{
    int32_t ret = ERR_TIMEOUT;

    do
    {
        ret = tm_mqtt_step(countdown_left(cd_hdl));

        if(0 > ret)
        {
            loge("wait reply error");
            break;
        }
        else
        {
            if(REPLY_STATUS_RECEIVED == g_tm_obj.reply_info.reply_status)
            {
                if(0 == osl_strcmp(post_id, (int8_t *)g_tm_obj.reply_info.reply_id))
                {
                    g_tm_obj.reply_info.reply_status = REPLY_STATUS_NONE;
                    ret = ERR_OK;
                    break;
                }
                else
                {
                    g_tm_obj.reply_info.reply_status = REPLY_STATUS_WAIT;
                }
            }
        }
    } while(0 == countdown_is_expired(cd_hdl));

    return ret;
}

static int32_t tm_send_request(const int8_t *name, uint8_t as_raw, void *data, uint32_t data_len,
                               void **reply_data, uint32_t *reply_data_len, uint32_t timeout_ms)
{
    int8_t *topic = NULL;
    int8_t *payload = NULL;
    uint32_t payload_len = 0;
    int8_t post_id[37]; //topic id用uuid，长度为36字节
    handle_t cd_hdl = 0;
    int32_t ret = ERR_OTHERS;

    cd_hdl = countdown_start(timeout_ms);

    build_uuid(post_id);

    // if(NULL == (payload = osl_malloc(CONFIG_PACKET_PAYLOAD_LEN_MAX)))
    // {
    //     return ERR_NO_MEM;
    // }
    // osl_memset(payload, 0, CONFIG_PACKET_PAYLOAD_LEN_MAX);
    payload = g_tm_obj.payload;
    topic   = construct_topic(g_tm_obj.topic_prefix, name);
    payload_len = tm_onejson_pack_request(payload, post_id, data, as_raw);
    g_tm_obj.reply_info.reply_as_raw = as_raw;
logd("request payload:%s", payload);

    ret = tm_mqtt_send_packet(topic, payload, payload_len, countdown_left(cd_hdl));
    if(ERR_OK == ret)
    {
        g_tm_obj.reply_info.reply_status = REPLY_STATUS_WAIT;
        if(0 == wait_post_reply(post_id, cd_hdl))
        {
            if(200 == g_tm_obj.reply_info.reply_code || 
               0 == g_tm_obj.reply_info.reply_code)
            {
                // logd("post data ok");
                if(NULL != reply_data)
                {
                    *reply_data = g_tm_obj.reply_info.reply_data;
                }
                ret = ERR_OK;
            }
            else
            {
            	loge("reply err code: %d", g_tm_obj.reply_info.reply_code);
            }
            g_tm_obj.reply_info.reply_data = NULL;
        }
        g_tm_obj.reply_info.reply_code = 0;
        g_tm_obj.reply_info.reply_as_raw = 0;
    }

    // osl_free(topic);
    // osl_free(payload);

    countdown_stop(cd_hdl);

    return ret;
}

static int32_t tm_prop_set_handle(const int8_t *name, void *res)
{
    uint16_t i = 0;
    int32_t ret = 0;

    for(i = 0; i < g_tm_obj.cb_tbl.prop_cb_tbl_size; i++)
    {
        if(0 == osl_strcmp(name, g_tm_obj.cb_tbl.prop_cb_tbl[i].name))
        {
            ret = g_tm_obj.cb_tbl.prop_cb_tbl[i].tm_prop_wr_cb(res);
            break;
        }
    }

    return ret;
}

static void tm_prop_set(int8_t *payload, uint32_t payload_len)
{
    void *props_data = NULL;
    int8_t  id[48] = {0};

    props_data = tm_onejson_parse_request(payload, payload_len, id, 0);

    if(NULL != props_data)
    {
        if(0 == tm_data_list_each(props_data, tm_prop_set_handle))
        {
            tm_send_response((const int8_t *)TM_TOPIC_PROP_SET_REPLY, id, 200, 0, NULL, 0, CONFIG_REPLY_TIMEOUT_MAX);


            system("nvram commit");

            if (cJSON_HasObjectItem(props_data, "wifi24info") || cJSON_HasObjectItem(props_data, "wifi58info"))
            {
                system("startservice configurewifi");
            }
            else if (cJSON_HasObjectItem(props_data, "blackwhite"))
            {
                system("startservice macfilter");
                system("startservice wan_done");
            }
            else if (cJSON_HasObjectItem(props_data, "enableLAN"))
            {
                //
            }
            else if (cJSON_HasObjectItem(props_data, "controlReboot"))
            {
                tm_logout(CONFIG_REPLY_TIMEOUT_MAX);
                system("reboot &");
                exit(0);
            }
            else if (cJSON_HasObjectItem(props_data, "controlRefactory"))
            {
                tm_logout(CONFIG_REPLY_TIMEOUT_MAX);
                system("startservice restore_defaults && sleep 5 && reboot &");
                exit(0);
            }
        }
        else
        {
            tm_send_response((const int8_t *)TM_TOPIC_PROP_SET_REPLY, id, 100, 0, NULL, 0, CONFIG_REPLY_TIMEOUT_MAX);
        }

        tm_data_delete(props_data);
    }
}

static void tm_prop_get(int8_t *payload, uint32_t payload_len)
{
    void *props_data = NULL;
    int8_t  id[48] = {0};

    props_data = tm_onejson_parse_request(payload, payload_len, id, 0);
logd("prop get payload:%s", payload);
    if(NULL != props_data)
    {
        uint32_t i, j = 0;
        uint32_t prop_cnt = tm_data_array_size(props_data);
        int8_t *prop_name = NULL;
        void *reply_data = tm_data_create();

        for(i = 0; i < prop_cnt; i++)
        {
            tm_data_get_string(tm_data_array_get_element(props_data, i), &prop_name);
            for(j = 0; j < g_tm_obj.cb_tbl.prop_cb_tbl_size; j++)
            {
                if(0 == osl_strcmp(prop_name, g_tm_obj.cb_tbl.prop_cb_tbl[j].name))
                {
                    g_tm_obj.cb_tbl.prop_cb_tbl[j].tm_prop_rd_cb(reply_data);
                    break;
                }
            }
        }

        tm_send_response((const int8_t *)TM_TOPIC_PROP_GET_REPLY, id, 200, 0, reply_data, 0, CONFIG_REPLY_TIMEOUT_MAX);

        tm_data_delete(props_data);
    }
}

static void tm_post_reply(int8_t *payload, uint32_t payload_len)
{
    if(REPLY_STATUS_WAIT == g_tm_obj.reply_info.reply_status)
    {
        g_tm_obj.reply_info.reply_data = tm_onejson_parse_reply(payload, payload_len, g_tm_obj.reply_info.reply_id, 
                                                                &g_tm_obj.reply_info.reply_code,
                                                                g_tm_obj.reply_info.reply_as_raw);
        g_tm_obj.reply_info.reply_status = REPLY_STATUS_RECEIVED;
    }
}

// static int32_t tm_prop_set_desired_handle(const int8_t *name, void *res)
// {
//     uint16_t i = 0;
//     int32_t ret = 0;

//     for(i = 0; i < g_tm_obj.cb_tbl.prop_cb_tbl_size; i++)
//     {
//         if(0 == osl_strcmp(name, g_tm_obj.cb_tbl.prop_cb_tbl[i].name))
//         {
//             ret = g_tm_obj.cb_tbl.prop_cb_tbl[i].tm_prop_wr_cb(res);
//             break;
//         }
//     }

//     return ret;
// }

static void tm_service_invoke(int8_t *svc_id, int8_t *payload, uint32_t payload_len)
{
    void *svc_data  = NULL;
    int8_t *topic   = NULL;
    uint32_t i      = 0;
    int32_t msgcode = -1;
    int8_t id[48]   = {0};
    int8_t msg[48]  = {0};

    svc_data = tm_onejson_parse_request(payload, payload_len, id, 0);
logd("service id:%s, invoke payload:%s", svc_id, payload);
    if(NULL != svc_data)
    {
        void *reply_data = tm_data_struct_create();

        for(i = 0; i < g_tm_obj.cb_tbl.svc_cb_tbl_size; i++) 
        {
            if(0 == osl_strcmp(svc_id, g_tm_obj.cb_tbl.svc_cb_tbl[i].name))
            {
                memset(msg, 0, sizeof(msg));
                msgcode = g_tm_obj.cb_tbl.svc_cb_tbl[i].tm_svc_cb(svc_data, reply_data, msg);

                topic = osl_malloc(osl_strlen((const int8_t *)TM_TOPIC_SERVICE_INVOKE_REPLY) + osl_strlen(svc_id));
                osl_sprintf(topic, TM_TOPIC_SERVICE_INVOKE_REPLY, svc_id);

                //tm_send_response(topic, id, 200, 0, reply_data, 0, FEATURE_TM_REPLY_TIMEOUT);
                tm_send_response_msg(topic, id, msgcode, 0, reply_data, 0, msg, CONFIG_REPLY_TIMEOUT_MAX);

                osl_free(topic);

                break;
            }
        }

        tm_data_delete(svc_data);
    }
}

static void tm_ota(int8_t *payload, uint32_t payload_len)
{
    void *ota_data = NULL;
    int8_t id[48] = { 0 };
    int8_t *topic;
    int8_t response_payload[128] = { 0 };
    uint32_t response_payload_len = 0;

    ota_data = tm_onejson_parse_request(payload, payload_len, id, 0);

    if(NULL != ota_data)
    {
        // response first
        response_payload_len = tm_onejson_pack_reply(response_payload, id, 200, NULL, 0);

        topic = construct_topic(g_tm_obj.topic_prefix, (int8_t *)TM_TOPIC_PROP_SET);
        tm_mqtt_send_packet(topic, response_payload, response_payload_len, CONFIG_REPLY_TIMEOUT_MAX);

        g_tm_obj.cb_tbl.ota_cb(ota_data);

        tm_data_delete(ota_data);
    }
}

static int32_t tm_data_parse(const int8_t *res_name, int8_t *payload, uint32_t payload_len)
{
    char *action     = (char *)res_name + osl_strlen(g_tm_obj.topic_prefix);
    char *ota_action = (char *)res_name + osl_strlen(g_tm_obj.ota_topic_prefix);

    if(0 == strncmp(action, TM_TOPIC_PROP_SET, strlen(TM_TOPIC_PROP_SET)))
    {
        tm_prop_set(payload, payload_len);
    }
    else if(0 == strncmp(action, TM_TOPIC_PROP_GET, strlen(TM_TOPIC_PROP_GET)))
    {
        tm_prop_get(payload, payload_len);
    }
    else if((0 == strncmp(action, TM_TOPIC_PROP_POST, strlen(TM_TOPIC_PROP_POST)))
            || (0 == strncmp(action, TM_TOPIC_EVENT_POST, strlen(TM_TOPIC_EVENT_POST)))
            || (0 == strncmp(action, TM_TOPIC_DESIRED_PROPS_GET, strlen(TM_TOPIC_DESIRED_PROPS_GET)))
            || (0 == strncmp(action, TM_TOPIC_DESIRED_PROPS_DELETE, strlen(TM_TOPIC_DESIRED_PROPS_DELETE)))
            || (0 == strncmp(action, TM_TOPIC_PACK_DATA_POST, strlen(TM_TOPIC_PACK_DATA_POST)))
            || (0 == strncmp(action, TM_TOPIC_HISTORY_DATA_POST, strlen(TM_TOPIC_HISTORY_DATA_POST))))
    {
        tm_post_reply(payload, payload_len);
    }
    else if(0 == strncmp(action, "/service", strlen("/service")))
    {
        int8_t svc_id[48] = {0};
        int8_t *tmp_ptr = NULL;
        const int8_t *svc_id_ptr = res_name + osl_strlen(g_tm_obj.topic_prefix) + 9;

        tmp_ptr = strstr(svc_id_ptr, "/");
        osl_memcpy(svc_id, svc_id_ptr, tmp_ptr - svc_id_ptr);

        tm_service_invoke(svc_id, payload, payload_len);
    }
    else if(0 == strncmp(ota_action, "/upgrade", strlen("/upgrade")))
    {
        tm_ota(payload, payload_len);
    }

    return 0;
}

int32_t tm_post_raw(const int8_t *name, uint8_t *raw_data, uint32_t raw_data_len, uint8_t **reply_data,
                    uint32_t *reply_data_len, uint32_t timeout_ms)
{
    return tm_send_request(name, 1, raw_data, raw_data_len, (void **)reply_data, reply_data_len, timeout_ms);
}

int32_t tm_post_property(void *prop_data, uint32_t timeout_ms)
{
    return tm_send_request((int8_t *)TM_TOPIC_PROP_POST, 0, prop_data, 0, NULL, NULL, timeout_ms);
}

int32_t tm_post_ota(void *ota_data, uint32_t timeout_ms, ota_notify_type_t type)
{
    int8_t *topic = NULL;
    int8_t *payload = NULL;
    uint32_t payload_len = 0;
    int8_t post_id[37]; //topic id用uuid，长度为36字节

    build_uuid(post_id);

    // if(NULL == (payload = osl_malloc(CONFIG_PACKET_PAYLOAD_LEN_MAX)))
    // {
    //     tm_data_delete(ota_data);
    //     return ERR_NO_MEM;
    // }
    // osl_memset(payload, 0, CONFIG_PACKET_PAYLOAD_LEN_MAX);
    payload = g_tm_obj.payload;
    if (type == OTA_NOTIFY_INFORM)
        topic = construct_topic(g_tm_obj.ota_topic_prefix,  (int8_t *)TM_TOPIC_OTA_INFORM);
    else if (type == OTA_NOTIFY_PROGRESS)
        topic = construct_topic(g_tm_obj.ota_topic_prefix, (int8_t *)TM_TOPIC_OTA_PROGRESS);
    payload_len = tm_onejson_pack_request(payload, post_id, ota_data, 0);

    tm_mqtt_send_packet(topic, payload, payload_len, CONFIG_REPLY_TIMEOUT_MAX);

    // osl_free(topic);
    // osl_free(payload);

    return ERR_OK;
}

// int32_t tm_post_event(void *event_data, uint32_t timeout_ms)
// {
//     return tm_send_request(TM_TOPIC_EVENT_POST, 0, event_data, 0, NULL, NULL, timeout_ms);
// }

// int32_t tm_post_ota_inform(void *inform_data, uint32_t timeout_ms)
// {
//     int32_t ret = -1;
//     int8_t *topic = NULL;

//     topic = construct_topic(g_tm_obj.ota_topic_prefix, TM_TOPIC_OTA_INFORM);

//     ret = tm_send_genl_request(topic, 0, inform_data, 0, NULL, NULL, timeout_ms);

//     osl_free(topic);

//     return ret;
// }

// int32_t tm_post_ota_progress(void *progress_data, uint32_t timeout_ms)
// {
//     int32_t ret = -1;
//     int8_t *topic = NULL;

//     topic = construct_topic(g_tm_obj.ota_topic_prefix, TM_TOPIC_OTA_PROGRESS);

//     ret = tm_send_genl_request(topic, 0, progress_data, 0, NULL, NULL, timeout_ms);

//     return ret;
// }

// int32_t tm_get_desired_props(uint32_t timeout_ms)
// {
//     void *prop_list = tm_data_array_create(g_tm_obj.cb_tbl.prop_cb_tbl_size);
//     uint32_t i = 0;
//     int32_t ret = ERR_OTHERS;
//     void *reply_data = NULL;

//     for(i = 0; i < g_tm_obj.cb_tbl.prop_cb_tbl_size; i++)
//     {
//         tm_data_array_set_string(prop_list, (g_tm_obj.cb_tbl.prop_cb_tbl[i].name));
//     }

//     ret = tm_send_request(TM_TOPIC_DESIRED_PROPS_GET, 0, prop_list, 0, &reply_data, NULL, timeout_ms);

//     if(ERR_OK == ret)
//     {
//         tm_data_list_each(reply_data, tm_prop_set_handle);
//         logd("get desired props ok\n");
//     }
//     if(NULL != reply_data)
//     {
//         tm_data_delete(reply_data);
//     }

//     return ret;
// }

// int32_t tm_delete_desired_props(uint32_t timeout_ms)
// {
//     void *prop_list = tm_data_create();
//     uint32_t i = 0;
//     int32_t ret = ERR_OTHERS;

//     for(i = 0; i < g_tm_obj.cb_tbl.prop_cb_tbl_size; i++)
//     {
//         tm_data_struct_set_data(prop_list, (int8_t *)(g_tm_obj.cb_tbl.prop_cb_tbl[i].name), NULL);
//     }

//     ret = tm_send_request(TM_TOPIC_DESIRED_PROPS_DELETE, 0, prop_list, 0, NULL, NULL, timeout_ms);

//     return ret;
// }

// void *tm_pack_device_data(void *data, const int8_t *product_id, const int8_t *dev_name, 
//                           void *prop, void *event, int8_t as_raw)
// {
//     return tm_onejson_pack_props_and_events(data, product_id, dev_name, prop, event, as_raw);
// }

// int32_t tm_post_pack_data(void *pack_data, uint32_t timeout_ms)
// {
//     return tm_send_request(TM_TOPIC_PACK_DATA_POST, 0, pack_data, 0, NULL, 0, timeout_ms);
// }

// int32_t tm_post_history_data(void *history_data, uint32_t timeout_ms)
// {
//     return tm_send_request(TM_TOPIC_HISTORY_DATA_POST, 0, history_data, 0, NULL, 0, timeout_ms);
// }


int32_t tm_init(struct tm_plat_config_t *plat_cfg, struct tm_cb_tbl_t *cb_tbl)
{
    uint32_t topic_prefix_len     = osl_strlen((const uint8_t *)TM_TOPIC_PREFIX) + osl_strlen(plat_cfg->product_id) 
                                    + osl_strlen(plat_cfg->device_id);
    uint32_t ota_topic_prefix_len = osl_strlen((const uint8_t *)TM_TOPIC_OTA_PREFIX) + osl_strlen(plat_cfg->product_id) 
                                    + osl_strlen(plat_cfg->device_id);
    uint32_t topic_len            = CONFIG_SEND_BUF_LEN_MAX - CONFIG_PACKET_PAYLOAD_LEN_MAX;

    osl_memset(&g_tm_obj, 0, sizeof(struct tm_obj_t));

    if (NULL == (g_tm_obj.topic_prefix = osl_malloc(topic_prefix_len)))
    {
        return ERR_NO_MEM;
    }
    osl_memset(g_tm_obj.topic_prefix, 0, topic_prefix_len);

    if (NULL == (g_tm_obj.ota_topic_prefix = osl_malloc(ota_topic_prefix_len)))
    {
        return ERR_NO_MEM;
    }
    osl_memset(g_tm_obj.ota_topic_prefix, 0, ota_topic_prefix_len);

    if (NULL == (g_tm_obj.payload = osl_malloc(CONFIG_PACKET_PAYLOAD_LEN_MAX)))
    {
        return ERR_NO_MEM;
    }
    osl_memset(g_tm_obj.payload, 0, CONFIG_PACKET_PAYLOAD_LEN_MAX);

    if (NULL == (g_tm_obj.topic = osl_malloc(topic_len)))
    {
        return ERR_NO_MEM;
    }
    osl_memset(g_tm_obj.topic, 0, topic_len);

    osl_sprintf(g_tm_obj.topic_prefix, TM_TOPIC_PREFIX, plat_cfg->product_id, plat_cfg->device_id);
    osl_sprintf(g_tm_obj.ota_topic_prefix, TM_TOPIC_OTA_PREFIX, plat_cfg->product_id, plat_cfg->device_id);

    g_tm_obj.cb_tbl.prop_cb_tbl      = cb_tbl->prop_cb_tbl;
    g_tm_obj.cb_tbl.prop_cb_tbl_size = cb_tbl->prop_cb_tbl_size;
    g_tm_obj.cb_tbl.svc_cb_tbl       = cb_tbl->svc_cb_tbl;
    g_tm_obj.cb_tbl.svc_cb_tbl_size  = cb_tbl->svc_cb_tbl_size;
    g_tm_obj.cb_tbl.ota_cb           = cb_tbl->ota_cb;

    return tm_mqtt_init(tm_data_parse);
}

void tm_deinit(void)
{
    tm_mqtt_deinit();

    if (g_tm_obj.topic)
    {
        osl_free(g_tm_obj.topic);
    }

    if (g_tm_obj.payload)
    {
        osl_free(g_tm_obj.payload);
    }

    if (g_tm_obj.ota_topic_prefix)
    {
        osl_free(g_tm_obj.ota_topic_prefix);
    }

    if (g_tm_obj.topic_prefix)
    {
        osl_free(g_tm_obj.topic_prefix);
    }
}

int32_t tm_login(struct tm_plat_config_t *plat_cfg, uint32_t timeout_ms)
{
    int32_t ret = ERR_OK;
    int8_t dev_token[256] = {0};

    // uint32_t topic_prefix_len = osl_strlen(plat_cfg->product_id) + osl_strlen(plat_cfg->device_id);
    // uint32_t ota_topic_prefix_len = topic_prefix_len + osl_strlen(TM_TOPIC_OTA_PREFIX);
    // topic_prefix_len += osl_strlen(TM_TOPIC_PREFIX);

    const int8_t *remote_addr  = plat_cfg->server_param.connect_addr;
    uint16_t remote_port = plat_cfg->server_param.connect_port;
    uint8_t *product_id  = (uint8_t *)plat_cfg->product_id;
    uint8_t *device_id   = (uint8_t *)plat_cfg->device_id;
    uint8_t *auth_code   = (uint8_t *)plat_cfg->auth_code;

    //时间戳2524579200 对应时间为2050-01-01 00:00:00
	dev_token_generate(dev_token, SIG_METHOD_SHA1, 2524579200, product_id, device_id, auth_code); 
    logd("Login to server(%s:%d) with user_name:%s, client_id:%s, password:%s", 
          remote_addr, remote_port, product_id, device_id, dev_token);

    ret = tm_mqtt_login(remote_addr, remote_port, product_id, device_id, dev_token, CONFIG_MQTT_HEARTBEAT_TIME, timeout_ms);

    // if(ERR_OK == ret)
    // {
    //     osl_memset(g_tm_obj.topic_prefix, 0, topic_prefix_len);
    //     osl_sprintf(g_tm_obj.topic_prefix, TM_TOPIC_PREFIX, product_id, device_id);

    //     osl_memset(g_tm_obj.ota_topic_prefix, 0, ota_topic_prefix_len);
    //     osl_sprintf(g_tm_obj.ota_topic_prefix, TM_TOPIC_OTA_PREFIX, product_id, device_id);
    // }

    return ret;
}

int32_t tm_logout(uint32_t timeout_ms)
{
// #ifdef FEATURE_TM_FMS
//     osl_free(g_tm_obj.product_id);
//     osl_free(g_tm_obj.dev_name);
//     osl_free(g_tm_obj.dev_token);
// #endif
//     if(g_tm_obj.topic_prefix)
//     {
//         osl_free(g_tm_obj.topic_prefix);
//     }

//     if(g_tm_obj.ota_topic_prefix)
//     {
//         osl_free(g_tm_obj.ota_topic_prefix);
//     }

    return tm_mqtt_logout(timeout_ms);
}

int32_t tm_step(uint32_t timeout_ms)
{
    return tm_mqtt_step(timeout_ms);
}
