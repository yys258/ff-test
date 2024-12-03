/**
 * Copyright (c), 2012~2020 iot.10086.cn All Rights Reserved
 *
 * @file tm_mqtt.c
 * @brief
 */

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include <stdlib.h>
#include <stdio.h>

#include "plat_osl.h"
#include "plat_time.h"
#include "dev_token.h"
#include "mqtt_api.h"
#include "tm_mqtt.h"
#include "tm_api.h"
#include "defines.h"
#include "log.h"

/*****************************************************************************/
/* Local Definitions ( Constant and Macro )                                  */
/*****************************************************************************/
// #define THING_MODEL_SUBED_TOPIC        "$sys/%s/%s/thing%s"
#define THING_MODEL_SUBED_TOPIC        "$sys/%s/%s/thing/#"
#define THING_MODEL_SUBED_OTA_TOPIC    "$sys/%s/%s/ota/device/upgrade"

/*****************************************************************************/
/* Structures, Enum and Typedefs                                             */
/*****************************************************************************/
struct tm_mqtt_obj_t
{
    void *client;
    struct mqtt_param_t mqtt_param;
    int8_t *subed_topic;       /* 订阅的topic，后续处理时需根据此内容进行匹配 */
    int8_t *ota_subed_topic;
    int32_t topic_len_max;
    int32_t (*recv_cb)(const int8_t */** data_name*/, int8_t */** data*/, uint32_t /** data_len*/);
};
/*****************************************************************************/
/* Local Function Prototype                                                  */
/*****************************************************************************/

/*****************************************************************************/
/* Local Variables                                                           */
/*****************************************************************************/
static struct tm_mqtt_obj_t g_tm_mqtt_obj = { 0 };


/*****************************************************************************/
/* Global Variables                                                          */
/*****************************************************************************/

/*****************************************************************************/
/* Function Implementation                                                   */
/*****************************************************************************/
static void tm_mqtt_message_arrived(void *arg, const int8_t *topic, struct mqtt_message_t *message)
{
    g_tm_mqtt_obj.recv_cb(topic, message->payload, message->payload_len);
}

static int8_t *tm_topic_construct(int8_t *topic, int32_t topic_len, const int8_t *format, 
                                  const int8_t *pid, const int8_t *dev_id, const int8_t *sub_item)
{
    // uint32_t topic_len = 0;
    // int8_t *topic = NULL;

    // topic_len = osl_strlen(format) + osl_strlen(pid) + osl_strlen(dev_id);

    // if (sub_item)
    //     topic += osl_strlen(sub_item);

    // if (NULL != (topic = osl_malloc(topic_len)))
    // {
    //     osl_memset(topic, 0, topic_len);

    //     if (sub_item)
    //         osl_sprintf(topic, format, pid, dev_id, sub_item);
    //     else
    //         osl_sprintf(topic, format, pid, dev_id);
    // }

    osl_memset(topic, 0, topic_len);

    if (sub_item)
        osl_sprintf(topic, format, pid, dev_id, sub_item);
    else
        osl_sprintf(topic, format, pid, dev_id);

    return topic;
}

int32_t tm_mqtt_init(int32_t (*recv_cb)(const int8_t * /** data_name*/, int8_t * /** data*/, uint32_t /** data_len*/))
{
    osl_memset(&g_tm_mqtt_obj, 0, sizeof(struct tm_mqtt_obj_t));

    g_tm_mqtt_obj.topic_len_max = CONFIG_SEND_BUF_LEN_MAX - CONFIG_PACKET_PAYLOAD_LEN_MAX;
    g_tm_mqtt_obj.recv_cb       = recv_cb;

    g_tm_mqtt_obj.mqtt_param.send_buf_len = CONFIG_SEND_BUF_LEN_MAX;
    if(NULL == (g_tm_mqtt_obj.mqtt_param.send_buf = osl_malloc(g_tm_mqtt_obj.mqtt_param.send_buf_len)))
    {
        goto exit1;
    }
    osl_memset(g_tm_mqtt_obj.mqtt_param.send_buf, 0, g_tm_mqtt_obj.mqtt_param.send_buf_len);

    g_tm_mqtt_obj.mqtt_param.recv_buf_len = CONFIG_RECV_BUF_LEN_MAX;
    if(NULL == (g_tm_mqtt_obj.mqtt_param.recv_buf = osl_malloc(g_tm_mqtt_obj.mqtt_param.recv_buf_len)))
    {
        goto exit2;
    }
    osl_memset(g_tm_mqtt_obj.mqtt_param.recv_buf, 0, g_tm_mqtt_obj.mqtt_param.recv_buf_len);

    if(NULL == (g_tm_mqtt_obj.subed_topic = osl_malloc(g_tm_mqtt_obj.topic_len_max)))
    {
        goto exit3;
    }
    osl_memset(g_tm_mqtt_obj.subed_topic, 0, g_tm_mqtt_obj.topic_len_max);

    if(NULL == (g_tm_mqtt_obj.ota_subed_topic = osl_malloc(g_tm_mqtt_obj.topic_len_max)))
    {
        goto exit4;
    }
    osl_memset(g_tm_mqtt_obj.ota_subed_topic, 0, g_tm_mqtt_obj.topic_len_max);

    return 0;

exit4:
    osl_free(g_tm_mqtt_obj.subed_topic);
exit3:
    osl_free(g_tm_mqtt_obj.mqtt_param.recv_buf);
exit2:
    osl_free(g_tm_mqtt_obj.mqtt_param.send_buf);
exit1:
    return -1;
}

void tm_mqtt_deinit(void)
{
    if (g_tm_mqtt_obj.ota_subed_topic)
    {
        osl_free(g_tm_mqtt_obj.ota_subed_topic);
    }

    if (g_tm_mqtt_obj.subed_topic)
    {
        osl_free(g_tm_mqtt_obj.subed_topic);
    }

    if (g_tm_mqtt_obj.mqtt_param.recv_buf)
    {
        osl_free(g_tm_mqtt_obj.mqtt_param.recv_buf);
    }

    if (g_tm_mqtt_obj.mqtt_param.send_buf)
    {
        osl_free(g_tm_mqtt_obj.mqtt_param.send_buf);
    }
}

int32_t tm_mqtt_login(const int8_t *remote_addr, uint16_t remote_port, 
                      const int8_t *product_id, const int8_t *dev_id, const int8_t *dev_token, 
                      uint32_t life_time, uint32_t timeout_ms)
{
    handle_t cd_hdl = 0;
    int32_t  ret = -1;

    if (0 == (cd_hdl = countdown_start(timeout_ms)))
    {
        goto exit;
    }

    g_tm_mqtt_obj.mqtt_param.client_id = dev_id;
    g_tm_mqtt_obj.mqtt_param.username  = product_id;
    g_tm_mqtt_obj.mqtt_param.password  = dev_token;
    g_tm_mqtt_obj.mqtt_param.life_time = life_time;
    g_tm_mqtt_obj.mqtt_param.connect_flag = MQTT_CONNECT_FLAG_CLEAN_SESSION | MQTT_CONNECT_FLAG_USERNAME | MQTT_CONNECT_FLAG_PASSWORD;

    if (NULL == (g_tm_mqtt_obj.client = mqtt_connect(remote_addr, remote_port, &(g_tm_mqtt_obj.mqtt_param), countdown_left(cd_hdl))))
    {
        goto exit;
    }

    tm_topic_construct(g_tm_mqtt_obj.subed_topic, g_tm_mqtt_obj.topic_len_max, 
                       THING_MODEL_SUBED_TOPIC, product_id, dev_id, NULL);

    if (0 != (mqtt_subscribe(g_tm_mqtt_obj.client, g_tm_mqtt_obj.subed_topic, MQTT_QOS0, 
                             tm_mqtt_message_arrived, NULL, countdown_left(cd_hdl))))
    {
        loge("mqtt_subscribe for topic:%s failed",  g_tm_mqtt_obj.subed_topic);
        goto exit;
    }

    tm_topic_construct(g_tm_mqtt_obj.ota_subed_topic, g_tm_mqtt_obj.topic_len_max, 
                       THING_MODEL_SUBED_OTA_TOPIC, product_id, dev_id, NULL);

    if (0 != (mqtt_subscribe(g_tm_mqtt_obj.client, g_tm_mqtt_obj.ota_subed_topic, MQTT_QOS0, 
                             tm_mqtt_message_arrived, NULL, countdown_left(cd_hdl))))
    {
        loge("mqtt_subscribe for ota topic:%s failed",  g_tm_mqtt_obj.ota_subed_topic);
        goto exit;
    }

    ret = 0;

exit:
    countdown_stop(cd_hdl);

    return ret;
}

int32_t tm_mqtt_logout(uint32_t timeout_ms)
{
    if (g_tm_mqtt_obj.client)
    {
        mqtt_disconnect(g_tm_mqtt_obj.client, timeout_ms);
    }

    // if (g_tm_mqtt_obj.subed_topic)
    // {
    //     osl_free(g_tm_mqtt_obj.subed_topic);
    // }

    // if (g_tm_mqtt_obj.ota_subed_topic)
    // {
    //     osl_free(g_tm_mqtt_obj.ota_subed_topic);
    // }

    return 0;
}

int32_t tm_mqtt_send_packet(const int8_t *topic, int8_t *payload, uint32_t payload_len,
                            uint32_t timeout_ms)
{
    struct mqtt_message_t msg;

    osl_memset(&msg, 0, sizeof(struct mqtt_message_t));
    msg.qos = MQTT_QOS0;
    msg.payload = (uint8_t *)payload;
    msg.payload_len = payload_len;

    return mqtt_publish(g_tm_mqtt_obj.client, topic, &msg, timeout_ms);
}

int32_t tm_mqtt_step(uint32_t timeout_ms)
{
    return mqtt_yield(g_tm_mqtt_obj.client, timeout_ms);
}
