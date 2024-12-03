/**
 * Copyright (c), 2012~2024 iot.10086.cn All Rights Reserved
 *
 * @file data_coll.c
 * @date 2024/01/22
 * @brief
 */

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include <stdio.h>
#include "data_coll.h"
#include "data_coll_api.h"
#include "log.h"
#include "err_def.h"
#include "tm_user.h"
#include "plat_time.h"
#include "slist.h"
#include "utils.h"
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

/*****************************************************************************/
/* Local Variables                                                           */
/*****************************************************************************/
static const int8_t *task_stat_name[] = {
    "Init", 
    "Succeed", 
    "Get data failed", 
    "Upload failed"
};

static DATA_COLL_TASK_STAT data_coll_info01_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_info02_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_status_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_netInfo01_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_netInfo02_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_LBS_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_RSRP_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_RSSI_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_flow5G_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_gwIP_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_accessDev_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_wifiInfo_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_blackWhite_task(DATA_COLL_TASK_TYPE type, void *data);
static DATA_COLL_TASK_STAT data_coll_ota_task(DATA_COLL_TASK_TYPE type, void *data);
/*****************************************************************************/
/* Global Variables                                                          */
/*****************************************************************************/
static struct slist_head tasks_head;
static struct slist_node tasks_node[32];

/*****************************************************************************/
/* Function Implementation                                                   */
/*****************************************************************************/
int32_t data_coll_init(struct tm_plat_config_t *plat_cfg, struct tm_cb_tbl_t *cb_tbl)
{
    int32_t ret   = 0;
    int32_t index = 0;

    cb_tbl->prop_cb_tbl      = tm_prop_list;
    cb_tbl->prop_cb_tbl_size = tm_prop_list_size;
    cb_tbl->svc_cb_tbl       = tm_svc_list;
    cb_tbl->svc_cb_tbl_size  = tm_svc_list_size;
    cb_tbl->ota_cb           = tm_custom_ota_cb;

    ret = slist_init(&tasks_head);
    // CHECK_EXPR_GOTO(ret, __EXIT, "slist_init failed!");

    /* 仅开机上报的任务，多执行几次，确保平台数据接收成功 */
    for (int32_t i=0; i<2; i++)
    {
        tasks_node[index].task.name   = "OneBox Info01";
        tasks_node[index].task.type   = COLL_STARTUP;
        tasks_node[index].task.stat   = DATA_COLL_Init;
        tasks_node[index].task.time   = time_count();
        tasks_node[index].task.period = plat_cfg->period_time;
        tasks_node[index].task.func   = data_coll_info01_task;
        tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_OneBox_Info01_t));
        ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
        index++;
        // CHECK_EXPR_GOTO(ret, __EXIT, "slist_insert for info01 task failed!");

        tasks_node[index].task.name   = "OneBox Ota";
        tasks_node[index].task.type   = COLL_STARTUP;
        tasks_node[index].task.stat   = DATA_COLL_Init;
        tasks_node[index].task.time   = time_count();
        tasks_node[index].task.period = plat_cfg->period_time;
        tasks_node[index].task.func   = data_coll_ota_task;
        tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(ota_inform_t));
        ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
        index++;
    }

    tasks_node[index].task.name   = "OneBox Info02";
    tasks_node[index].task.type   = COLL_STARTUP | COLL_PERIOD;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_info02_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_OneBox_Info02_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

    tasks_node[index].task.name   = "OneBox Status";
    tasks_node[index].task.type   = COLL_PERIOD;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_status_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_OneBox_Status_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

    tasks_node[index].task.name   = "OneBox NetInfo01";
    tasks_node[index].task.type   = COLL_PERIOD;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_netInfo01_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_OneBox_NetInfo01_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

    tasks_node[index].task.name   = "OneBox NetInfo02";
    tasks_node[index].task.type   = COLL_PERIOD;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_netInfo02_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_OneBox_NetInfo02_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;    

    tasks_node[index].task.name   = "OneNET LBS";
    tasks_node[index].task.type   = COLL_STARTUP | COLL_PERIOD;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_LBS_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_OneNET_LBS_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

    tasks_node[index].task.name   = "OneBox RSRP";
    tasks_node[index].task.type   = COLL_PERIOD;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_RSRP_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_downlinkRSRP_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

    tasks_node[index].task.name   = "OneBox RSSI";
    tasks_node[index].task.type   = COLL_PERIOD;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_RSSI_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_downlinkRSSI_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

    tasks_node[index].task.name   = "OneBox flow 5G";
    tasks_node[index].task.type   = COLL_STARTUP | COLL_ONCE | COLL_PERIOD;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = 5; //5分钟上报流量
    tasks_node[index].task.func   = data_coll_flow5G_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_flow5G_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

    tasks_node[index].task.name   = "OneBox GW 5G IP";
    tasks_node[index].task.type   = COLL_STARTUP | COLL_TRIGER;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_gwIP_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(256 * sizeof(int8_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

    tasks_node[index].task.name   = "OneBox access devices";
    tasks_node[index].task.type   = COLL_PERIOD;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_accessDev_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_accessDevice_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

    tasks_node[index].task.name   = "OneBox wifi info";
    tasks_node[index].task.type   = COLL_STARTUP | COLL_TRIGER;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_wifiInfo_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(2 * sizeof(prop_wifiInfo_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

    tasks_node[index].task.name   = "OneBox black white list";
    tasks_node[index].task.type   = COLL_STARTUP | COLL_TRIGER;
    tasks_node[index].task.stat   = DATA_COLL_Init;
    tasks_node[index].task.time   = time_count();
    tasks_node[index].task.period = plat_cfg->period_time;
    tasks_node[index].task.func   = data_coll_blackWhite_task;
    tasks_node[index].task.data   = osl_malloc_with_zero(sizeof(prop_blackWhite_t));
    ret = slist_insert_tail(&tasks_head, &tasks_node[index]);
    index++;

// __EXIT:
    return ret;
}

void data_coll_deinit()
{
    struct slist_node *task_node = slist_get_head(&tasks_head);
    
    while(task_node)
    {
        if (task_node->task.data)
        {
            osl_free(task_node->task.data);
        }

        task_node = slist_get_next(task_node);
    }
}


void data_coll_handle(PLAT_STAT *plat_conn_stat)
{
    struct slist_node *task_node = slist_get_head(&tasks_head);
    uint64_t time, last_time;
    int8_t plat_conn_error = 0;


    if (PLAT_ConnOK == *plat_conn_stat)
    {
        while(task_node)
        {
            /* 开机上传一次，确保上传成功(通过task.stat进行判定) */
            if ((task_node->task.type & COLL_STARTUP) && (task_node->task.stat != DATA_Coll_OK))
            {
                task_node->task.stat = task_node->task.func(COLL_STARTUP, task_node->task.data);
                logd("task %s stat:%s", task_node->task.name, task_stat_name[task_node->task.stat]);
            }

            /* 周期上传 */
            time = time_count();
            last_time = task_node->task.time;
            if ((task_node->task.type & COLL_PERIOD) && (time - last_time > task_node->task.period * 60))
            {
                task_node->task.stat = task_node->task.func(COLL_PERIOD, task_node->task.data);
                task_node->task.time = time;
                logd("task %s stat:%s", task_node->task.name, task_stat_name[task_node->task.stat]);
            }

            /* 触发上传 */
            if (task_node->task.type & COLL_TRIGER)
            {
                task_node->task.stat = task_node->task.func(COLL_TRIGER, task_node->task.data);
                // logd("task %s stat:%s", task_node->task.name, task_stat_name[task_node->task.stat]);
            }

            /* 仅采集一次 */
            if (task_node->task.type & COLL_ONCE)
            {
                task_node->task.stat = task_node->task.func(COLL_ONCE, task_node->task.data);
                // logd("task %s stat:%s", task_node->task.name, task_stat_name[task_node->task.stat]);
            }

            /* 多次上传失败后，判定网络故障，重连 */
            if (DATA_Coll_NoUpload == task_node->task.stat)
            {
                loge("Upload error for task(%s), trying next(%d)...", task_node->task.name, plat_conn_error);
                if (plat_conn_error++ > 3)
                {
                    loge("Network error, plat connect exit!");
                    *plat_conn_stat = PLAT_ConnExit;
                    break;
                }
            }

            task_node = slist_get_next(task_node);
        }
    }
}



/*  */
static DATA_COLL_TASK_STAT data_coll_info01_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_OneBox_Info01_t info01 = { 0 };

    logd("Info01 task");

    if (data_coll_info01_impl(&info01, 0))
    {
        loge("coll Info01 failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (tm_prop_OneBox_Info01_notify(NULL, &info01, 0, CONFIG_REPLY_TIMEOUT_MAX))
    {
        loge("upload Info01 failed!");
        ret = DATA_Coll_NoUpload;
        goto __EXIT;
    }

__EXIT:
    data_coll_info01_impl(&info01, 1);

    return ret;
}

static DATA_COLL_TASK_STAT data_coll_info02_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_OneBox_Info02_t info02 = { 0 };

    logd("Info02 task");

    if (data_coll_info02_impl(&info02, 0))
    {
        loge("coll Info02 failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (tm_prop_OneBox_Info02_notify(NULL, &info02, 0, CONFIG_REPLY_TIMEOUT_MAX))
    {
        loge("upload Info02 failed!");
        ret = DATA_Coll_NoUpload;
        goto __EXIT;
    }

__EXIT:
    data_coll_info02_impl(&info02, 1);

    return ret;
}

static DATA_COLL_TASK_STAT data_coll_status_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_OneBox_Status_t status = { 0 };

    logd("status task");

    if (data_coll_status_impl(&status, 0))
    {
        loge("coll status failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (tm_prop_OneBox_Status_notify(NULL, &status, 0, CONFIG_REPLY_TIMEOUT_MAX))
    {
        loge("upload status failed!");
        ret = DATA_Coll_NoUpload;
        goto __EXIT;
    }

__EXIT:
    data_coll_status_impl(&status, 1);

    return ret;
}

static DATA_COLL_TASK_STAT data_coll_netInfo01_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_OneBox_NetInfo01_t netInfo01 = { 0 };

    logd("NetInfo01 task");

    if (data_coll_netinfo01_impl(&netInfo01, 0))
    {
        loge("coll NetInfo01 failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (tm_prop_OneBox_NetInfo01_notify(NULL, &netInfo01, 0, CONFIG_REPLY_TIMEOUT_MAX))
    {
        loge("upload NetInfo01 failed!");
        ret = DATA_Coll_NoUpload;
        goto __EXIT;
    }


__EXIT:
    data_coll_netinfo01_impl(&netInfo01, 1);

    return ret;
}

static DATA_COLL_TASK_STAT data_coll_netInfo02_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_OneBox_NetInfo02_t netInfo02 = { 0 };

    logd("NetInfo02 task");

    if (data_coll_netinfo02_impl(&netInfo02, 0))
    {
        loge("coll NetInfo02 failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (tm_prop_OneBox_NetInfo02_notify(NULL, &netInfo02, 0, CONFIG_REPLY_TIMEOUT_MAX))
    {
        loge("upload NetInfo01 failed!");
        ret = DATA_Coll_NoUpload;
        goto __EXIT;
    }

__EXIT:
    data_coll_netinfo02_impl(&netInfo02, 1);

    return ret;
}

static DATA_COLL_TASK_STAT data_coll_LBS_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_OneNET_LBS_t LBSInfo[7] = { 0 };
    uint8_t LBSCnt;

    logd("LBSInfo task");

    if (data_coll_LBS_impl(LBSInfo, &LBSCnt, 0))
    {
        loge("coll LBSInfo failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (tm_prop_OneNET_LBS_notify(NULL, LBSInfo, LBSCnt, 0, CONFIG_REPLY_TIMEOUT_MAX))
    {
        loge("upload LBSInfo failed!");
        ret = DATA_Coll_NoUpload;
        goto __EXIT;
    }

__EXIT:
    data_coll_LBS_impl(LBSInfo, &LBSCnt, 1);
    return ret;
}

static DATA_COLL_TASK_STAT data_coll_RSRP_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_downlinkRSRP_t RSRP = { 0 };

    logd("RSRP task");

    if (data_coll_RSRP_impl(&RSRP, 0))
    {
        loge("coll RSRP failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (tm_prop_downlinkRSRP_notify(NULL, &RSRP, 0, CONFIG_REPLY_TIMEOUT_MAX))
    {
        loge("upload RSRP failed!");
        ret = DATA_Coll_NoUpload;
        goto __EXIT;
    }

__EXIT:
    data_coll_RSRP_impl(&RSRP, 1);
    return ret;
}

static DATA_COLL_TASK_STAT data_coll_RSSI_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_downlinkRSSI_t RSSI = { 0 };

    logd("RSSI task");

    if (data_coll_RSSI_impl(&RSSI, 0))
    {
        loge("coll RSSI failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (tm_prop_downlinkRSSI_notify(NULL, &RSSI, 0, CONFIG_REPLY_TIMEOUT_MAX))
    {
        loge("upload RSSI failed!");
        ret = DATA_Coll_NoUpload;
        goto __EXIT;
    }

__EXIT:
    data_coll_RSSI_impl(&RSSI, 1);
    return ret;
}

static DATA_COLL_TASK_STAT data_coll_flow5G_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_flow5G_t flow = { 0 };
    boolean do_notify = TRUE;
    int8_t coll_type = 0;

    if (type == COLL_STARTUP)
    {
        do_notify = FALSE;
        coll_type = 0;
    }
    else if (type == COLL_PERIOD)
    {
        do_notify = TRUE;
        coll_type = 1;
    }
    else if (type == COLL_ONCE)
    {
        do_notify = FALSE;
        coll_type = 2;
    }

    if (data_coll_flow_impl(&flow, coll_type, 0))
    {
        loge("coll flow5G failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (do_notify)
    {
        if (tm_prop_flow5G_notify(NULL, &flow, 0, CONFIG_REPLY_TIMEOUT_MAX))
        {
            loge("upload flow failed!");
            ret = DATA_Coll_NoUpload;
            goto __EXIT;
        }
    }

__EXIT:
    data_coll_flow_impl(&flow, coll_type, 1);
    return ret;
}

static DATA_COLL_TASK_STAT data_coll_gwIP_task(DATA_COLL_TASK_TYPE type, void *data)
{
    static int8_t pre_IP[256] = { 0 };

    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    int8_t IP[256];
    boolean do_notify = TRUE;

    if (data_coll_gwIP_impl(IP, sizeof(IP), 0))
    {
        loge("coll gwIP failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (type == COLL_TRIGER)
    {
        if (osl_strncmp(pre_IP, IP, sizeof(IP)) == 0)
        {
            do_notify = FALSE;
        }
        else
        {
            do_notify = TRUE;
            osl_strncpy(pre_IP, IP, sizeof(IP));
        }
    }
    else if (type == COLL_STARTUP  || type == COLL_ONCE)
    {
        memcpy(pre_IP, IP, sizeof(IP));
        do_notify = TRUE;
    }

    if (do_notify)
    {
        if (tm_prop_gw5GIp_notify(NULL, IP, 0, CONFIG_REPLY_TIMEOUT_MAX))
        {
            loge("upload gwIP failed!");
            ret = DATA_Coll_NoUpload;
            goto __EXIT;
        }
    }

__EXIT:
    data_coll_gwIP_impl(IP, sizeof(IP), 1);

    return ret;
}

static DATA_COLL_TASK_STAT data_coll_accessDev_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_accessDevice_t accessDev[32] = { 0 };
    uint8_t devCnt;

    if (data_coll_accessDev_impl(accessDev, &devCnt, 0))
    {
        loge("coll accessDev failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (tm_prop_accessDevice_notify(NULL, accessDev, devCnt, 0, CONFIG_REPLY_TIMEOUT_MAX))
    {
        loge("upload accessDev failed!");
        ret = DATA_Coll_NoUpload;
        goto __EXIT;
    }

__EXIT:
    data_coll_accessDev_impl(accessDev, &devCnt, 1);

    return ret;
}

static DATA_COLL_TASK_STAT data_coll_wifiInfo_task(DATA_COLL_TASK_TYPE type, void *data)
{
    static prop_wifiInfo_t pre_wifi24Info = { 0 };
    static prop_wifiInfo_t pre_wifi58Info = { 0 };

    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_wifiInfo_t wifi24Info = { 0 };
    prop_wifiInfo_t wifi58Info = { 0 };
    boolean do_notify = TRUE;

    /* 2.4G wifi */
    wifi24Info.type = 1;
    if (data_coll_wifiInfo_get_impl(&wifi24Info, 0))
    {
        loge("coll 2.4G wifiInfo failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (type == COLL_TRIGER)
    {
        if (memcmp(&pre_wifi24Info, &wifi24Info, sizeof(prop_wifiInfo_t)) == 0)
        {
            do_notify = FALSE;
        }
        else
        {
            memcpy(&pre_wifi24Info, &wifi24Info, sizeof(prop_wifiInfo_t));
            do_notify = TRUE;
        }
    }
    else if (type == COLL_STARTUP || type == COLL_ONCE)
    {
        memcpy(&pre_wifi24Info, &wifi24Info, sizeof(prop_wifiInfo_t));
        do_notify = TRUE;
    }

    if (do_notify)
    {
        if (tm_prop_wifiInfo_notify(NULL, &wifi24Info, "wifi24info", 0, CONFIG_REPLY_TIMEOUT_MAX))
        {
            loge("upload 2.4G wifiInfo failed!");
            ret = DATA_Coll_NoUpload;
            goto __EXIT;
        }
    }

    /* 5.8G wifi */
    wifi58Info.type = 2;
    if (data_coll_wifiInfo_get_impl(&wifi58Info, 0))
    {
        loge("coll 5.8G wifiInfo failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (type == COLL_TRIGER)
    {
        if (memcmp(&pre_wifi58Info, &wifi58Info, sizeof(prop_wifiInfo_t)) == 0)
        {
            do_notify = FALSE;
        }
        else
        {
            memcpy(&pre_wifi58Info, &wifi58Info, sizeof(prop_wifiInfo_t));
            do_notify = TRUE;
        }
    }
    else if (type == COLL_STARTUP || type == COLL_ONCE)
    {
        memcpy(&pre_wifi58Info, &wifi58Info, sizeof(prop_wifiInfo_t));
        do_notify = TRUE;
    }

    if (do_notify)
    {
        if (tm_prop_wifiInfo_notify(NULL, &wifi58Info, "wifi58info", 0, CONFIG_REPLY_TIMEOUT_MAX))
        {
            loge("upload 5.8G wifiInfo failed!");
            ret = DATA_Coll_NoUpload;
            goto __EXIT;
        }
    }

__EXIT:
    data_coll_wifiInfo_get_impl(&wifi24Info, 1);
    data_coll_wifiInfo_get_impl(&wifi58Info, 1);

    return ret;
}

static DATA_COLL_TASK_STAT data_coll_blackWhite_task(DATA_COLL_TASK_TYPE type, void *data)
{
    static prop_blackWhite_t pre_blackWhite = { 0 };

    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    prop_blackWhite_t blackWhite = { 0 };
    boolean do_notify = TRUE;

    if (data_coll_blackWhite_get_impl(&blackWhite, 0))
    {
        loge("coll blackWhite failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (type == COLL_TRIGER)
    {
        if (memcmp(&pre_blackWhite, &blackWhite, sizeof(prop_blackWhite_t)) == 0)
        {
            do_notify = FALSE;
        }
        else
        {
            do_notify = TRUE;
            memcpy(&pre_blackWhite, &blackWhite, sizeof(prop_blackWhite_t));
        }
    }
    else if (type == COLL_STARTUP || type == COLL_ONCE)
    {
        do_notify = TRUE;
        memcpy(&pre_blackWhite, &blackWhite, sizeof(prop_blackWhite_t));
    }

    if (do_notify)
    {
        if (tm_prop_blackWhite_notify(NULL, &blackWhite, 0, CONFIG_REPLY_TIMEOUT_MAX))
        {
            loge("upload blackWhite failed!");
            ret = DATA_Coll_NoUpload;
            goto __EXIT;
        }

        if (blackWhite.value == 2)
        {
            if (tm_prop_blackList_notify(NULL, &blackWhite, 0, CONFIG_REPLY_TIMEOUT_MAX))
            {
                loge("upload blackList failed!");
                ret = DATA_Coll_NoUpload;
                goto __EXIT;
            }
        }
        else if (blackWhite.value == 3)
        {
            if (tm_prop_whiteList_notify(NULL, &blackWhite, 0, CONFIG_REPLY_TIMEOUT_MAX))
            {
                loge("upload whiteList failed!");
                ret = DATA_Coll_NoUpload;
                goto __EXIT;
            }
        }
        else
        {
            if (tm_prop_blackList_notify(NULL, &blackWhite, 0, CONFIG_REPLY_TIMEOUT_MAX))
            {
                loge("upload blackList failed!");
                ret = DATA_Coll_NoUpload;
                goto __EXIT;
            }

            if (tm_prop_whiteList_notify(NULL, &blackWhite, 0, CONFIG_REPLY_TIMEOUT_MAX))
            {
                loge("upload whiteList failed!");
                ret = DATA_Coll_NoUpload;
                goto __EXIT;
            }
        }
    }

__EXIT:
    data_coll_blackWhite_get_impl(&blackWhite, 1);

    return ret;
}

static DATA_COLL_TASK_STAT data_coll_ota_task(DATA_COLL_TASK_TYPE type, void *data)
{
    DATA_COLL_TASK_STAT ret = DATA_Coll_OK;
    ota_inform_t otaInfo = { 0 };

    if (data_coll_ota_get_impl(&otaInfo, 0))
    {
        loge("coll otaInfo failed!");
        ret = DATA_Coll_NoData;
        goto __EXIT;
    }

    if (tm_custom_otaInfo_notify(NULL, &otaInfo, 0, CONFIG_REPLY_TIMEOUT_MAX, OTA_NOTIFY_INFORM))
    {
        loge("upload otaInfo failed!");
        ret = DATA_Coll_NoUpload;
        goto __EXIT;
    }

__EXIT:
    data_coll_ota_get_impl(&otaInfo, 1);

    return ret;
}


/* SET */
int32_t data_coll_wifiInfo(prop_wifiInfo_t *wifiInfo)
{
    int32_t ret = 0;

    ret = data_coll_wifiInfo_set_impl(wifiInfo);
    if (ret == 0)
    {
        logd("Set WifiInfo succeed, and upload at once!");
        data_coll_wifiInfo_task(COLL_ONCE, NULL);
    }
    else
    {
        loge("Set WifiInfo failed");
    }

    return ret;
}

int32_t data_coll_blackWhite(prop_blackWhite_t *blackWhite)
{
    int32_t ret = 0;

    ret = data_coll_blackWhite_set_impl(blackWhite);
    if (ret == 0)
    {
        logd("Set blackWhite succeed, and upload at once!");
        data_coll_blackWhite_task(COLL_ONCE, NULL);
    }
    else
    {
        loge("Set blackWhite failed");
    }

    return ret;
}

int32_t data_coll_warning(int8_t *desc)
{
    int32_t ret = 0;
    prop_warningFailure_t warning = { 0 };
    int8_t cmd_buff[32];
    int8_t resp_buff[64];

    osl_strncpy(cmd_buff, "date +%Y-%m-%d-%H-%M-%S", sizeof(cmd_buff));
    if (system_call(cmd_buff, resp_buff, sizeof(resp_buff)) != 0) {
        loge("Can't get warning time");
    }
    warning.time = resp_buff;

    warning.desc = desc;

    if (tm_prop_warningFailure_notify(NULL, &warning, 0, CONFIG_REPLY_TIMEOUT_MAX))
    {
        loge("upload warning failed");
        ret = -1;
        goto __EXIT;
    }

__EXIT:
    return ret;
}

int32_t data_coll_reboot(int8_t *val)
{
    int32_t ret = 0;

    // system_pthread("sleep 2 && reboot -f");

    return ret;
}

int32_t data_coll_reset(int8_t *val)
{
    int32_t ret = 0;

    // system_pthread("startservice restore_defaults && nvram commit && sleep 5 && reboot");

    return ret;
}

int32_t data_coll_enable_lan(int8_t *enable)
{
    int32_t ret = 0;
    int8_t pre_enable[8] = { 0 };

    if (data_coll_enable_lan_get_impl(pre_enable, sizeof(pre_enable), 0))
    {
        loge("enable_lan_get_impl failed!");
        ret = -1;
        goto __EXIT;
    }

    if (osl_strcmp(pre_enable, enable) != 0)
    {
        logd("enable lan:%s", enable);
        ret = data_coll_enable_lan_set_impl(enable);
    }

__EXIT:
    data_coll_enable_lan_get_impl(pre_enable, sizeof(pre_enable), 1);
    return ret;
}

int32_t data_coll_ota(ota_upgrade_t *upgrade_param)
{
    int32_t ret = 0;
    ota_progress_t progress_param = { 0 };

    if (data_coll_ota_set_impl(upgrade_param, &progress_param))
    {
        loge("ota_set_impl failed!");
        ret = -1;
        goto __EXIT;
    }

    if (tm_custom_otaInfo_notify(NULL, &progress_param, 0, CONFIG_REPLY_TIMEOUT_MAX, OTA_NOTIFY_PROGRESS))
    {
        loge("upload ota progress failed!");
        ret = -1;
        goto __EXIT;
    }

__EXIT:
    return ret;
}

int32_t data_coll_ping(svc_ping_in_t *in_param, svc_ping_out_t *out_param, int8_t isCleanUp)
{
    return data_coll_ping_impl(in_param, out_param, isCleanUp);
}

int32_t data_coll_tracert(svc_tracert_in_t *in_param, svc_tracert_out_t *out_param, int8_t isCleanUp)
{
    return data_coll_tracert_impl(in_param, out_param, isCleanUp);
}
