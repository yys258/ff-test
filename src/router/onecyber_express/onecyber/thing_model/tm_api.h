/**
 * Copyright (c), 2012~2020 iot.10086.cn All Rights Reserved
 *
 * @file tm_api.h
 * @brief
 */

#ifndef __TM_API_H__
#define __TM_API_H__

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include "data_types.h"

#ifdef __cplusplus
extern "C" {
#endif


/*****************************************************************************/
/* Local Definitions ( Constant and Macro )                                  */
/*****************************************************************************/
#define TM_TOPIC_PREFIX                     "$sys/%s/%s/thing"

#define TM_TOPIC_PROP_POST                  "/property/post"
#define TM_TOPIC_PROP_SET                   "/property/set"
#define TM_TOPIC_PROP_GET                   "/property/get"
#define TM_TOPIC_EVENT_POST                 "/event/post"
#define TM_TOPIC_DESIRED_PROPS_GET          "/property/desired/get"
#define TM_TOPIC_DESIRED_PROPS_DELETE       "/property/desired/delete"
#define TM_TOPIC_SERVICE_INVOKE             "/service/%s/invoke"
#define TM_TOPIC_ALL_SERVICE_INVOKE         "/service/+/invoke"
#define TM_TOPIC_PACK_DATA_POST             "/pack/post"
#define TM_TOPIC_HISTORY_DATA_POST          "/history/post"

#define TM_TOPIC_PROP_POST_REPLY            "/property/post/reply"
#define TM_TOPIC_PROP_SET_REPLY             "/property/set_reply"
#define TM_TOPIC_PROP_GET_REPLY             "/property/get_reply"
#define TM_TOPIC_EVENT_POST_REPLY           "/event/post/reply"
#define TM_TOPIC_DESIRED_PROPS_GET_REPLY    "/property/desired/get/reply"
#define TM_TOPIC_DESIRED_PROPS_DELETE_REPLY "/property/desired/delete/reply"
#define TM_TOPIC_SERVICE_INVOKE_REPLY       "/service/%s/invoke_reply"
#define TM_TOPIC_PACK_DATA_POST_REPLY       "/pack/post/reply"
#define TM_TOPIC_HISTORY_DATA_POST_REPLY    "/history/post/reply"

#define TM_TOPIC_OTA_PREFIX                 "$sys/%s/%s/ota/device"
#define TM_TOPIC_OTA_REPLY                  "/inform_reply"
#define TM_TOPIC_OTA_INFORM                 "/inform"
#define TM_TOPIC_OTA_PROGRESS               "/progress"


typedef struct MSG_ERR_STRUCT
{
	int32_t code;
	char * errstr;
}MsgErrStr;


/*****************************************************************************/
/* External Definition ( Constant and Macro )                                */
/*****************************************************************************/
#define ARRAY_SIZE(x) (sizeof(x) / sizeof(x[0]))

#define TM_PROPERTY_RW(x)                                                                                              \
    {                                                                                                                  \
        #x, tm_prop_##x##_rd_cb, tm_prop_##x##_wr_cb                                                                   \
    }

#define TM_PROPERTY_RO(x)                                                                                              \
    {                                                                                                                  \
        #x, tm_prop_##x##_rd_cb, NULL                                                                                  \
    }

#define TM_SERVICE(x)                                                                                                  \
    {                                                                                                                  \
        #x, tm_svc_##x##_cb                                                                                            \
    }

/*****************************************************************************/
/* External Structures, Enum and Typedefs                                    */
/*****************************************************************************/
typedef int32_t (*tm_prop_read_cb)(void *);
typedef int32_t (*tm_prop_write_cb)(void *);
typedef int32_t (*tm_svc_invoke_cb)(void *, void *, int8_t *);
typedef int32_t (*tm_evt_alert_cb)(void *);
typedef int32_t (*tm_ota_cb)(void *);

/**
 * @brief 平台服务器连接参数
 *
 */
struct network_param_t
{
    int8_t     connect_addr[128];    //MQTT接入机地址
    uint16_t   connect_port;
    int8_t     connect_type[8];      //接入类型，MQTT/MQTTS
    int8_t     register_addr[128];   //自动注册地址
    uint16_t   register_port;
};

struct tm_plat_config_t
{
    /** 服务器网络连接参数*/
    struct network_param_t server_param;

    /* 自动注册还是手动注册，自动注册时为5G快线，手动注册时为设备管理 */
    int8_t auto_reg;

    /** 产品名product name*/
    int8_t product_name[32];
    /** 制造商manufacturer*/
    int8_t manufacturer[32];
    /** 模组IMEI*/
    int8_t imei[32];
    /** 卡IMSI*/
    int8_t imsi[32];
    /** 卡ICCID*/
    int8_t iccid[32];
    /** 数据采集周期时间，单位为min*/
    uint8_t period_time;
    /** 是否允许连接*/
    int8_t enable[8];

    /** 平台创建的产品ID*/
    int8_t product_id[32];
    /** 设备标识*/
    int8_t device_id[32];
    /** 鉴权信息*/
    int8_t auth_code[32];
    /** 设备保活时间, 单位为s*/
    uint32_t life_time;
};

struct tm_prop_tbl_t
{
    const int8_t *name;
    tm_prop_read_cb tm_prop_rd_cb;
    tm_prop_write_cb tm_prop_wr_cb;
};

struct tm_svc_tbl_t
{
    const int8_t *name;
    tm_svc_invoke_cb tm_svc_cb;
};

struct tm_evt_tbl_t
{
    const int8_t *name;
    tm_evt_alert_cb tm_evt_cb;
};

struct tm_cb_tbl_t
{
    struct tm_prop_tbl_t *prop_cb_tbl;
    struct tm_svc_tbl_t *svc_cb_tbl;
    struct tm_evt_tbl_t *evt_cb_tabl;
    uint16_t prop_cb_tbl_size;
    uint16_t svc_cb_tbl_size;
    uint16_t evt_cb_tbl_size;
    tm_ota_cb ota_cb;
};

/*****************************************************************************/
/* External Variables and Functions                                          */
/*****************************************************************************/
int32_t tm_init(struct tm_plat_config_t *plat_cfg, struct tm_cb_tbl_t *cb_tbl);
void tm_deinit(void);
int32_t tm_login(struct tm_plat_config_t *plat_cfg, uint32_t timeout_ms);
int32_t tm_logout(uint32_t timeout_ms);
int32_t tm_step(uint32_t timeout_ms);

int32_t tm_post_raw(const int8_t *name, uint8_t *raw_data, uint32_t raw_data_len, uint8_t **reply_data,
                    uint32_t *reply_data_len, uint32_t timeout_ms);
int32_t tm_post_property(void *prop_data, uint32_t timeout_ms);

#include "tm_user.h"
int32_t tm_post_ota(void *ota_data, uint32_t timeout_ms, ota_notify_type_t type);
// int32_t tm_post_event(void *event_data, uint32_t timeout_ms);
// int32_t tm_get_desired_props(uint32_t timeout_ms);
// int32_t tm_delete_desired_props(uint32_t timeout_ms);
// void *tm_pack_device_data(void *data, const int8_t *product_id, const int8_t *dev_name, 
//                           void *prop, void *event, int8_t as_raw);
// int32_t tm_post_pack_data(void *pack_data, uint32_t timeout_ms);
// int32_t tm_post_history_data(void *history_data, uint32_t timeout_ms);
// int32_t tm_send_request(const int8_t *name, uint8_t as_raw, void *data, uint32_t data_len, void **reply_data,
//                         uint32_t *reply_data_len, uint32_t timeout_ms);
// int32_t tm_send_response(const int8_t *name, int8_t *msg_id, int32_t msg_code, uint8_t as_raw, void *resp_data,
//                          uint32_t resp_data_len, uint32_t timeout_ms);
// int32_t tm_post_ota_inform(void *inform_data, uint32_t timeout_ms);
// int32_t tm_post_ota_progress(void *progress_data, uint32_t timeout_ms);




#ifdef __cplusplus
}
#endif

#endif
