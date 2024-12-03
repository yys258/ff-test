/**
 * Copyright (c), 2012~2020 iot.10086.cn All Rights Reserved
 *
 * @file tm_user.c
 * @date 2020/05/14
 * @brief
 */

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tm_data.h"
#include "tm_api.h"
#include "tm_user.h"
#include "log.h"
#include "plat_osl.h"
#include "data_coll.h"
#include "data_coll_api.h"
#include "defines.h"

// #ifdef __cplusplus
// extern "C" {
// #endif


// #ifdef __cplusplus
// }
// #endif

/*****************************************************************************/
/* Local Definitions ( Constant and Macro )                                  */
/*****************************************************************************/


/*****************************************************************************/
/* Structures, Enum and Typedefs                                             */
/*****************************************************************************/
/*************************** Property Func List ******************************/
struct tm_prop_tbl_t tm_prop_list[] = {
    TM_PROPERTY_RO(OneBox_Info01),
    TM_PROPERTY_RO(OneBox_Info02),
    TM_PROPERTY_RO(OneBox_NetInfo01),
    TM_PROPERTY_RO(OneBox_NetInfo02),
    TM_PROPERTY_RO(OneBox_Services01),
    TM_PROPERTY_RO(OneBox_Services02),
    TM_PROPERTY_RO(OneBox_Services03),
    TM_PROPERTY_RO(OneBox_Services04),
    TM_PROPERTY_RO(OneBox_Status),
    TM_PROPERTY_RO(OneNET_LBS),
    TM_PROPERTY_RO(accessDevice),
    TM_PROPERTY_RO(downlinkRSRP),
    TM_PROPERTY_RO(downlinkRSSI),
    TM_PROPERTY_RO(flow5G),
    TM_PROPERTY_RO(geoLocation),
    TM_PROPERTY_RO(gw5GIp),
//    TM_PROPERTY_RO(warningFailure),
    TM_PROPERTY_RW(controlReboot),
    TM_PROPERTY_RW(controlRefactory),
    TM_PROPERTY_RW(enableLAN),
    TM_PROPERTY_RW(wifi24info),
    TM_PROPERTY_RW(wifi58info),
    TM_PROPERTY_RW(blackwhite),
    TM_PROPERTY_RW(blacklist),
    TM_PROPERTY_RW(whitelist),
};
uint16_t tm_prop_list_size = ARRAY_SIZE(tm_prop_list);
/****************************** Auto Generated *******************************/


/***************************** Service Func List *******************************/
struct tm_svc_tbl_t tm_svc_list[] = {
    TM_SERVICE(ping),
    TM_SERVICE(tracert)
};
uint16_t tm_svc_list_size = ARRAY_SIZE(tm_svc_list);
/****************************** Auto Generated *******************************/


/*****************************************************************************/
/* Local Function Prototype                                                  */
/*****************************************************************************/
// static int32_t custom_system_call(const int8_t *cmd, int8_t *result);

/*****************************************************************************/
/* Local Variables                                                           */
/*****************************************************************************/

/*****************************************************************************/
/* Global Variables                                                          */
/*****************************************************************************/

/*****************************************************************************/
/* Function Implementation                                                   */
/*****************************************************************************/
/**************************** Property Func Read *****************************/
int32_t tm_prop_OneBox_Info01_rd_cb(void *data)
{
    prop_OneBox_Info01_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_info01_impl(&val, 0))
    {
        loge("coll info01 failed!");
        return -1;
    }

    ret = tm_prop_OneBox_Info01_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_info01_impl(&val, 1);

    return ret;
}

int32_t tm_prop_OneBox_Info02_rd_cb(void *data)
{
    prop_OneBox_Info02_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_info02_impl(&val, 0))
    {
        loge("coll info02 failed!");
        return -1;
    }

    ret = tm_prop_OneBox_Info02_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_info02_impl(&val, 1);

    return ret;
}

int32_t tm_prop_OneBox_NetInfo01_rd_cb(void *data)
{
    prop_OneBox_NetInfo01_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_netinfo01_impl(&val, 0))
    {
        loge("coll netinfo01 failed!");
        return -1;
    }

    ret = tm_prop_OneBox_NetInfo01_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_netinfo01_impl(&val, 1);

    return ret;
}

int32_t tm_prop_OneBox_NetInfo02_rd_cb(void *data)
{
    prop_OneBox_NetInfo02_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_netinfo02_impl(&val, 0))
    {
        loge("coll netinfo02 failed!");
        return -1;
    }

    ret = tm_prop_OneBox_NetInfo02_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_netinfo02_impl(&val, 1);

    return ret;
}

int32_t tm_prop_OneBox_Services01_rd_cb(void *data)
{
    // prop_OneBox_Services01_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */


    return ret;
}

int32_t tm_prop_OneBox_Services02_rd_cb(void *data)
{
    // prop_OneBox_Services02_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */


    return ret;
}

int32_t tm_prop_OneBox_Services03_rd_cb(void *data)
{
    // prop_OneBox_Services03_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */


    return ret;
}

int32_t tm_prop_OneBox_Services04_rd_cb(void *data)
{
    // prop_OneBox_Services04_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */


    return ret;
}

int32_t tm_prop_OneBox_Status_rd_cb(void *data)
{
    prop_OneBox_Status_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_status_impl(&val, 0))
    {
        loge("coll status failed!");
        return -1;
    }

    ret = tm_prop_OneBox_Status_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_status_impl(&val, 1);

    return ret;
}

int32_t tm_prop_OneNET_LBS_rd_cb(void *data)
{
    prop_OneNET_LBS_t val[7] = { 0 };
    uint8_t cnt;
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_LBS_impl(val, &cnt, 0))
    {
        loge("coll LBSInfo failed!");
        return -1;
    }

    ret = tm_prop_OneNET_LBS_notify(data, val, cnt, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_LBS_impl(val, &cnt, 1);

    return ret;
}

int32_t tm_prop_accessDevice_rd_cb(void *data)
{
    prop_accessDevice_t val[32] = { 0 };
    uint8_t cnt;
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_accessDev_impl(val, &cnt, 0))
    {
        loge("coll accessDev failed!");
        return -1;
    }

    ret = tm_prop_accessDevice_notify(data, val, cnt, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_accessDev_impl(val, &cnt, 1);

    return ret;
}

int32_t tm_prop_controlReboot_rd_cb(void *data)
{
    // char *val = 0;

    /** 根据业务逻辑获取功能点值，设置到val */


    return 0;
}

int32_t tm_prop_controlRefactory_rd_cb(void *data)
{
    // char *val = 0;

    /** 根据业务逻辑获取功能点值，设置到val */


    return 0;
}

int32_t tm_prop_downlinkRSRP_rd_cb(void *data)
{
    prop_downlinkRSRP_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_RSRP_impl(&val, 0))
    {
        loge("coll RSRP failed!");
        return -1;
    }

    ret = tm_prop_downlinkRSRP_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_RSRP_impl(&val, 1);

    return ret;
}

int32_t tm_prop_downlinkRSSI_rd_cb(void *data)
{
    prop_downlinkRSSI_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_RSSI_impl(&val, 0))
    {
        loge("coll RSSI failed!");
        return -1;
    }

    ret = tm_prop_downlinkRSSI_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_RSSI_impl(&val, 1);

    return ret;
}

int32_t tm_prop_flow5G_rd_cb(void *data)
{
    prop_flow5G_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_flow_impl(&val, COLL_ONCE, 0))
    {
        loge("coll flow failed!");
        return -1;
    }

    ret = tm_prop_flow5G_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_flow_impl(&val, COLL_ONCE, 1);

    return ret;
}

int32_t tm_prop_geoLocation_rd_cb(void *data)
{
    // prop_geoLocation_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */


    return ret;
}

int32_t tm_prop_gw5GIp_rd_cb(void *data)
{
    int8_t val[128];
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_gwIP_impl(val, sizeof(val), 0))
    {
        loge("coll gwIP failed!");
        return -1;
    }
    
    ret = tm_prop_gw5GIp_notify(data, val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_gwIP_impl(val, sizeof(val), 1);

    return ret;
}

// int32_t tm_prop_warningFailure_rd_cb(void *data)
// {
//    void *structure = tm_data_struct_create();
//    prop_warningFailure_t val = {0};

//    /** 根据业务逻辑获取功能点值，设置到val */

//    tm_data_struct_set_string(structure, "time", val.time);
//    tm_data_struct_set_string(structure, "desc", val.desc);

//    tm_data_struct_set_data(data, "warningFailure", structure);

//    return 0;
// }

int32_t tm_prop_enableLAN_rd_cb(void *data)
{
    // int8_t *val = NULL;
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    //TODO

    return ret;
}

int32_t tm_prop_wifi24info_rd_cb(void *data)
{
    prop_wifiInfo_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    val.type = 1;
    if (data_coll_wifiInfo_get_impl(&val, 0))
    {
        loge("coll wifiInfo failed!");
        return -1;
    }

    ret = tm_prop_wifiInfo_notify(data, &val, "wifi24info", 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_wifiInfo_get_impl(&val, 1);

    return ret;
}

int32_t tm_prop_wifi58info_rd_cb(void *data)
{
    prop_wifiInfo_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    val.type = 2;
    if (data_coll_wifiInfo_get_impl(&val, 0))
    {
        loge("coll wifiInfo failed!");
        return -1;
    }

    ret = tm_prop_wifiInfo_notify(data, &val, "wifi58info", 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_wifiInfo_get_impl(&val, 1);

    return ret;
}

int32_t tm_prop_blackwhite_rd_cb(void *data)
{
    prop_blackWhite_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_blackWhite_get_impl(&val, 0))
    {
        loge("coll blackWhite failed!");
        return -1;
    }

    ret = tm_prop_blackWhite_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_blackWhite_get_impl(&val, 1);

    return ret;
}

int32_t tm_prop_blacklist_rd_cb(void *data)
{
    prop_blackWhite_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_blackWhite_get_impl(&val, 0))
    {
        loge("coll blackWhite failed!");
        return -1;
    }

    ret = tm_prop_blackList_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_blackWhite_get_impl(&val, 1);

    return ret;
}

int32_t tm_prop_whitelist_rd_cb(void *data)
{
    prop_blackWhite_t val = { 0 };
    int32_t ret = 0;

    /** 根据业务逻辑获取功能点值，设置到val */
    if (data_coll_blackWhite_get_impl(&val, 0))
    {
        loge("coll blackWhite failed!");
        return -1;
    }

    ret = tm_prop_whiteList_notify(data, &val, 0, CONFIG_REPLY_TIMEOUT_MAX);

    data_coll_blackWhite_get_impl(&val, 1);

    return ret;
}
/****************************** Auto Generated *******************************/


/**************************** Property Func Write ****************************/
int32_t tm_prop_controlReboot_wr_cb(void *data)
{
    int8_t *val = 0;

    tm_data_get_string(data, &val);

    /** 根据变量val的值，填入下发控制逻辑 */
    logd("Get controlReboot cmd:%s", val);

    return data_coll_reboot(val);
}

int32_t tm_prop_controlRefactory_wr_cb(void *data)
{
    int8_t *val = 0;

    tm_data_get_string(data, &val);

    /** 根据变量val的值，填入下发控制逻辑 */
    logd("Get controlRefactory cmd:%s", val);

    return data_coll_reset(val);
}

int32_t tm_prop_enableLAN_wr_cb(void *data)
{
    int8_t *val = 0;

    tm_data_get_string(data, &val);

    /** 根据变量val的值，填入下发控制逻辑 */
    logd("Get enableLAN cmd:%s", val);

    return data_coll_enable_lan(val);
}

int32_t tm_prop_wifi24info_wr_cb(void *data)
{
    prop_wifiInfo_t val = { 0 };
    int8_t *string_val = NULL;

    tm_data_struct_get_int32(data, "on", &(val.on));
    tm_data_struct_get_int32(data, "broadcast", &(val.broadcast));
    tm_data_struct_get_int32(data, "algorithm", &(val.algorithm));
    
    tm_data_struct_get_string(data, "ssid", &string_val);
    osl_strncpy(val.ssid, string_val, sizeof(val.ssid));
    
    tm_data_struct_get_string(data, "encrypt", &string_val);
    osl_strncpy(val.encrypt, string_val, sizeof(val.encrypt));

    tm_data_struct_get_string(data, "password", &(string_val));
    osl_strncpy(val.password, string_val, sizeof(val.password));

    val.type = 1;

    return data_coll_wifiInfo(&val);
}

int32_t tm_prop_wifi58info_wr_cb(void *data)
{
    prop_wifiInfo_t val = { 0 };
    int8_t *string_val = NULL;

    tm_data_struct_get_int32(data, "on", &(val.on));
    tm_data_struct_get_int32(data, "broadcast", &(val.broadcast));
    tm_data_struct_get_int32(data, "algorithm", &(val.algorithm));

    tm_data_struct_get_string(data, "ssid", &string_val);
    osl_strncpy(val.ssid, string_val, sizeof(val.ssid));
    
    tm_data_struct_get_string(data, "encrypt", &string_val);
    osl_strncpy(val.encrypt, string_val, sizeof(val.encrypt));

    tm_data_struct_get_string(data, "password", &(string_val));
    osl_strncpy(val.password, string_val, sizeof(val.password));

    val.type = 2;

    return data_coll_wifiInfo(&val);
}

int32_t tm_prop_blackwhite_wr_cb(void *data)
{
    prop_blackWhite_t blackWhite = { 0 };

    tm_data_get_int32(data, &(blackWhite.value));

    if (blackWhite.value == 1) //不启用黑白名单时直接进行设置，否则不处理
    {
        return data_coll_blackWhite(&blackWhite);
    }

    return 0;
}

int32_t tm_prop_blacklist_wr_cb(void *data)
{
    prop_blackWhite_t blackWhite = { 0 };
    int8_t *string_val = NULL;
    int8_t valid_rules = 0;

    blackWhite.cnt = tm_data_array_size(data);

    for (int32_t i = 0; i < blackWhite.cnt; i++)
    {
        void *structure = tm_data_array_get_element(data, i);

        tm_data_struct_get_string(structure, "mac", &string_val);
        osl_strncpy(blackWhite.rules[i].mac, string_val, sizeof(blackWhite.rules[i].mac));

        tm_data_struct_get_string(structure, "remark", &string_val);
        osl_strncpy(blackWhite.rules[i].remark, string_val, sizeof(blackWhite.rules[i].mac));

        tm_data_struct_get_bool(structure, "enableRule", &(blackWhite.rules[i].enableRule));
        if (blackWhite.rules[i].enableRule)
            valid_rules++;
    }

    if (blackWhite.cnt > 0 && valid_rules > 0) //黑名单不为空时处理下发的黑名单地址，否则为禁用
    {
        logd("set black with %d valid rules", valid_rules);
        blackWhite.value = 2;
    }
    else
    {
        logw("No valid rules, set black none");
        blackWhite.value = 1;
    }

    return data_coll_blackWhite(&blackWhite);
}

int32_t tm_prop_whitelist_wr_cb(void *data)
{
    prop_blackWhite_t blackWhite = { 0 };
    int8_t *string_val = NULL;
    int8_t valid_rules = 0;

    blackWhite.cnt = tm_data_array_size(data);

    for (int32_t i = 0; i < blackWhite.cnt; i++)
    {
        void *structure = tm_data_array_get_element(data, i);

        tm_data_struct_get_string(structure, "mac", &string_val);
        osl_strncpy(blackWhite.rules[i].mac, string_val, sizeof(blackWhite.rules[i].mac));

        tm_data_struct_get_string(structure, "remark", &string_val);
        osl_strncpy(blackWhite.rules[i].remark, string_val, sizeof(blackWhite.rules[i].mac));

        tm_data_struct_get_bool(structure, "enableRule", &(blackWhite.rules[i].enableRule));
        if (blackWhite.rules[i].enableRule)
            valid_rules++;
    }

    if (blackWhite.cnt > 0 && valid_rules > 0) //白名单不为空时处理下发的白名单地址，否则为禁用
    {
        logd("set white with %d valid rules", valid_rules);
        blackWhite.value = 3;
    }
    else
    {
        logw("No valid rules, set white none");
        blackWhite.value = 1;
    }

    return data_coll_blackWhite(&blackWhite);
}
/****************************** Auto Generated *******************************/


/**************************** Property Func Notify ***************************/
int32_t tm_prop_OneBox_Info01_notify(void *data, prop_OneBox_Info01_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    tm_data_struct_set_string(structure, "product_name", val->product_name);
    tm_data_struct_set_string(structure, "manufacturer", val->manufacturer);
    tm_data_struct_set_string(structure, "moduleManufacturer", val->moduleManufacturer);
    tm_data_struct_set_string(structure, "moduleType", val->moduleType);
    tm_data_struct_set_string(structure, "moduleVersion", val->moduleVersion);
    tm_data_struct_set_string(structure, "cpuModel", val->cpuModel);
    tm_data_struct_set_int64(structure, "ramSize", val->ramSize);
    tm_data_struct_set_int64(structure, "flashSize", val->flashSize);
    tm_data_struct_set_string(structure, "mac", val->mac);


    if(NULL == data)
    {
        tm_data_set_struct(resource, "OneBox_Info01", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "OneBox_Info01", structure);
    }

    return ret;
}

int32_t tm_prop_OneBox_Info02_notify(void *data, prop_OneBox_Info02_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

	tm_data_struct_set_string(structure, "hardwareVersion", val->hardwareVersion);
	tm_data_struct_set_string(structure, "softwareVersion", val->softwareVersion);
	tm_data_struct_set_string(structure, "imei", val->imei);
	tm_data_struct_set_string(structure, "imsi", val->imsi);
	tm_data_struct_set_string(structure, "iccid", val->iccid);
    tm_data_struct_set_string(structure, "sn", val->sn);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "OneBox_Info02", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "OneBox_Info02", structure);
    }

    return ret;
}

int32_t tm_prop_OneBox_NetInfo01_notify(void *data, prop_OneBox_NetInfo01_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

	tm_data_struct_set_int32(structure, "downlinkSINR", val->downlinkSINR);
	tm_data_struct_set_int32(structure, "downlinkCQI", val->downlinkCQI);
	tm_data_struct_set_int32(structure, "uplinkMCS", val->uplinkMCS);
	tm_data_struct_set_int32(structure, "downlinkMCS", val->downlinkMCS);
	tm_data_struct_set_int32(structure, "downlinkBLER", val->downlinkBLER);
	tm_data_struct_set_string(structure, "DevTransPower", val->DevTransPower);
	tm_data_struct_set_float(structure, "uplinkPeakRate", val->uplinkPeakRate);
	tm_data_struct_set_float(structure, "downlinkPeakRate", val->downlinkPeakRate);
	tm_data_struct_set_float(structure, "uplinkAverageRate", val->uplinkAverageRate);
	tm_data_struct_set_float(structure, "downlinkAverageRate", val->downlinkAverageRate);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "OneBox_NetInfo01", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "OneBox_NetInfo01", structure);
    }

    return ret;
}

int32_t tm_prop_OneBox_NetInfo02_notify(void *data, prop_OneBox_NetInfo02_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

	tm_data_struct_set_int64(structure, "cellID", val->cellID);
	tm_data_struct_set_int64(structure, "sliceID", val->sliceID);
	tm_data_struct_set_int64(structure, "PCI", val->PCI);
	tm_data_struct_set_string(structure, "sysmode", val->sysmode);
	tm_data_struct_set_int64(structure, "CellEARFCN", val->CellEARFCN);
	tm_data_struct_set_int64(structure, "cellBandwidth", val->cellBandwidth);
	tm_data_struct_set_string(structure, "APN_DNN", val->APN_DNN);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "OneBox_NetInfo02", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "OneBox_NetInfo02", structure);
    }

    return ret;
}

int32_t tm_prop_OneBox_Services01_notify(void *data, prop_OneBox_Services01_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    tm_data_struct_set_string(structure, "serviceID", val->serviceID);
    tm_data_struct_set_string(structure, "avgNwkDelay", val->avgNwkDelay);
    tm_data_struct_set_string(structure, "maxNwkDelay", val->maxNwkDelay);
    tm_data_struct_set_string(structure, "businessRate", val->businessRate);
    tm_data_struct_set_string(structure, "packetLostNumber", val->packetLostNumber);
    tm_data_struct_set_string(structure, "avgNwkPackLostRate", val->avgNwkPackLostRate);
    tm_data_struct_set_string(structure, "tcpConnectCnt", val->tcpConnectCnt);
    tm_data_struct_set_string(structure, "tcpConnectReachCnt", val->tcpConnectReachCnt);
    tm_data_struct_set_string(structure, "avgTcpConnectCost", val->avgTcpConnectCost);
    tm_data_struct_set_string(structure, "TCPPacketLostRate", val->TCPPacketLostRate);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "OneBox_Services01", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "OneBox_Services01", structure);
    }

    return ret;
}

int32_t tm_prop_OneBox_Services02_notify(void *data, prop_OneBox_Services02_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    tm_data_struct_set_string(structure, "avgTcpDownloadThroughput", val->avgTcpDownloadThroughput);
    tm_data_struct_set_string(structure, "maxTcpDownloadThroughput", val->maxTcpDownloadThroughput);
    tm_data_struct_set_string(structure, "minTcpDownloadThroughput", val->minTcpDownloadThroughput);
    tm_data_struct_set_string(structure, "avgTcpRetranRate", val->avgTcpRetranRate);
    tm_data_struct_set_string(structure, "maxTcpRetranRate", val->maxTcpRetranRate);
    tm_data_struct_set_string(structure, "avgTcpOutoforderRate", val->avgTcpOutoforderRate);
    tm_data_struct_set_string(structure, "maxTcpOutoforderRate", val->maxTcpOutoforderRate);
    tm_data_struct_set_string(structure, "avgUdpDownloadThroughput", val->avgUdpDownloadThroughput);
    tm_data_struct_set_string(structure, "maxUdpDownloadThroughput", val->maxUdpDownloadThroughput);
    tm_data_struct_set_string(structure, "minUdpDownloadThroughput", val->minUdpDownloadThroughput);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "OneBox_Services02", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "OneBox_Services02", structure);
    }

    return ret;
}

int32_t tm_prop_OneBox_Services03_notify(void *data, prop_OneBox_Services03_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    tm_data_struct_set_string(structure, "rtpCnt", val->rtpCnt);
    tm_data_struct_set_string(structure, "maxRtpJitter", val->maxRtpJitter);
    tm_data_struct_set_string(structure, "rtpDuplicationCnt", val->rtpDuplicationCnt);
    tm_data_struct_set_string(structure, "rtpDuplicationRatio", val->rtpDuplicationRatio);
    tm_data_struct_set_string(structure, "rtpDisorderCnt", val->rtpDisorderCnt);
    tm_data_struct_set_string(structure, "rtpDisorderRatio", val->rtpDisorderRatio);
    tm_data_struct_set_string(structure, "rtpContinuityLossCnt", val->rtpContinuityLossCnt);
    tm_data_struct_set_string(structure, "minRtpNoLossTime", val->minRtpNoLossTime);
    tm_data_struct_set_string(structure, "avgHttpSessionCost", val->avgHttpSessionCost);
    tm_data_struct_set_string(structure, "httpReqTimeoutCnt", val->httpReqTimeoutCnt);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "OneBox_Services03", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "OneBox_Services03", structure);
    }

    return ret;
}

int32_t tm_prop_OneBox_Services04_notify(void *data, prop_OneBox_Services04_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    tm_data_struct_set_string(structure, "httpReqErrCnt", val->httpReqErrCnt);
    tm_data_struct_set_string(structure, "httpReqNonResponseCnt", val->httpReqNonResponseCnt);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "OneBox_Services04", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "OneBox_Services04", structure);
    }

    return ret;
}

int32_t tm_prop_OneBox_Status_notify(void *data, prop_OneBox_Status_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource  = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if (NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    tm_data_struct_set_string(structure, "localTime", val->localTime);
    tm_data_struct_set_string(structure, "runTime", val->runTime);
    tm_data_struct_set_float(structure, "CPU", val->CPU);
    tm_data_struct_set_int64(structure, "RAM", val->RAM);
    tm_data_struct_set_int64(structure, "Flash", val->Flash);
    tm_data_struct_set_float(structure, "temperature", val->temperature);

    if (NULL == data)
    {
        tm_data_set_struct(resource, "OneBox_Status", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "OneBox_Status", structure);
    }

    return ret;
}

int32_t tm_prop_OneNET_LBS_notify(void *data, prop_OneNET_LBS_t val[], uint32_t cnt, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *array = NULL;
    int32_t ret = 0;
    int32_t i = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    array = tm_data_array_create(cnt);

    for(i = 0; i < cnt; i++)
    {
        void *structure = tm_data_struct_create();

		tm_data_struct_set_int32(structure, "mnc", val[i].mnc);
		tm_data_struct_set_int32(structure, "mcc", val[i].mcc);
		tm_data_struct_set_int32(structure, "lac", val[i].lac);
		tm_data_struct_set_int32(structure, "cid", val[i].cid);
		tm_data_struct_set_int32(structure, "networkType", val[i].networkType);
		tm_data_struct_set_int32(structure, "ss", val[i].ss);
		tm_data_struct_set_int32(structure, "signalLength", val[i].signalLength);
		tm_data_struct_set_int32(structure, "ta", val[i].ta);
		tm_data_struct_set_int32(structure, "flag", val[i].flag);

        tm_data_array_set_struct(array, structure);
    }

    if(NULL == data)
    {
        tm_data_set_data(resource, "OneNET_LBS", array, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "OneNET_LBS", array);
    }

    return ret;
}

int32_t tm_prop_accessDevice_notify(void *data, prop_accessDevice_t val[], uint32_t cnt, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *array = NULL;
    int32_t ret = 0;
    int32_t i = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    array = tm_data_array_create(cnt);

    for(i = 0; i < cnt; i++)
    {
        void *structure = tm_data_struct_create();

        tm_data_struct_set_bool(structure, "wirelessconnet", val[i].wirelessconnet);
        tm_data_struct_set_string(structure, "name", val[i].name);
        tm_data_struct_set_bool(structure, "online", val[i].online);
        tm_data_struct_set_string(structure, "ip", val[i].ip);
        tm_data_struct_set_string(structure, "mac", val[i].mac);
        tm_data_struct_set_int32(structure, "uplinkRate", val[i].uplinkRate);
        tm_data_struct_set_int32(structure, "downlinkRate", val[i].downlinkRate);
        tm_data_struct_set_int64(structure, "uplink5minsum", val[i].uplink5minsum);
        tm_data_struct_set_int64(structure, "downlink5minsum", val[i].downlink5minsum);
        tm_data_array_set_struct(array, structure);
    }

    if(NULL == data)
    {
        tm_data_set_data(resource, "accessDevice", array, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "accessDevice", array);
    }

    return ret;
}

int32_t tm_prop_controlReboot_notify(void *data, int8_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    if(NULL == data)
    {
        tm_data_set_string(resource, "controlReboot", val, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "controlReboot", val);
    }

    return ret;
}

int32_t tm_prop_controlRefactory_notify(void *data, int8_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    if(NULL == data)
    {
        tm_data_set_string(resource, "controlRefactory", val, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "controlRefactory", val);
    }

    return ret;
}

int32_t tm_prop_downlinkRSRP_notify(void *data, prop_downlinkRSRP_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

	tm_data_struct_set_int32(structure, "cmcc", val->cmcc);
	tm_data_struct_set_int32(structure, "cucc", val->cucc);
	tm_data_struct_set_int32(structure, "ctcc", val->ctcc);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "downlinkRSRP", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "downlinkRSRP", structure);
    }

    return ret;
}

int32_t tm_prop_downlinkRSSI_notify(void *data, prop_downlinkRSSI_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

	tm_data_struct_set_int32(structure, "cmcc", val->cmcc);
	tm_data_struct_set_int32(structure, "cucc", val->cucc);
	tm_data_struct_set_int32(structure, "ctcc", val->ctcc);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "downlinkRSSI", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "downlinkRSSI", structure);
    }

    return ret;
}

int32_t tm_prop_geoLocation_notify(void *data, prop_geoLocation_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    tm_data_struct_set_double(structure, "longitude", val->longitude);
    tm_data_struct_set_double(structure, "latitude", val->latitude);
    tm_data_struct_set_double(structure, "altitude", val->altitude);
    tm_data_struct_set_enum(structure, "coordinateSystem", val->coordinateSystem);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "geoLocation", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "geoLocation", structure);
    }

    return ret;
}

int32_t tm_prop_flow5G_notify(void *data, prop_flow5G_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

	tm_data_struct_set_int64(structure, "uplink5minsum", val->uplink5minsum);
	tm_data_struct_set_int64(structure, "downlink5minsum", val->downlink5minsum);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "flow5G", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "flow5G", structure);
    }

    return ret;
}

int32_t tm_prop_gw5GIp_notify(void *data, int8_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    if(NULL == data)
    {
        tm_data_set_string(resource, "gw5GIp", val, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_string(resource, "gw5GIp", val);
        // tm_data_set_string(resource, "gw5GIp", val, timestamp);
    }

    return ret;
}

int32_t tm_prop_warningFailure_notify(void *data, prop_warningFailure_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    tm_data_struct_set_string(structure, "time", val->time);
    tm_data_struct_set_string(structure, "desc", val->desc);

    if(NULL == data)
    {
        tm_data_set_struct(resource, "warningFailure", structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, "warningFailure", structure);
    }

    return ret;
}

int32_t tm_prop_wifiInfo_notify(void *data, prop_wifiInfo_t *val, const int8_t *name, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    void *structure = tm_data_struct_create();
    int32_t ret = 0;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    tm_data_struct_set_int32(structure, "on", val->on);
    tm_data_struct_set_int32(structure, "broadcast", val->broadcast);
    tm_data_struct_set_int32(structure, "algorithm", val->algorithm);
    tm_data_struct_set_string(structure, "ssid", val->ssid);
    tm_data_struct_set_string(structure, "encrypt", val->encrypt);
    tm_data_struct_set_string(structure, "password", val->password);

    if(NULL == data)
    {
        tm_data_set_struct(resource, name, structure, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, name, structure);
    }

    return ret;
}

int32_t tm_prop_blackWhite_notify(void *data, prop_blackWhite_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    void *resource = NULL;
    int32_t ret = 0;


    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    if(NULL == data)
    {
        tm_data_set_int32(resource, "blackwhite", val->value, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_int32(resource, "blackwhite", val->value);
    }

    return ret;
}

int32_t tm_prop_blackList_notify(void *data, prop_blackWhite_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    int32_t ret = 0;
    void *resource = NULL;
    void *array = NULL;
    void *structure = NULL;
    const int8_t *listName = "blacklist";

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    array = tm_data_array_create(val->cnt);

    if(val->cnt > 0)
    {
        for(uint32_t i = 0; i < val->cnt; i++)
        {
            structure = tm_data_struct_create();

            tm_data_struct_set_string(structure, "mac", val->rules[i].mac);
            tm_data_struct_set_bool(structure, "enableRule", val->rules[i].enableRule);

            tm_data_array_set_struct(array, structure);
        }
    }

    if(NULL == data)
    {
        tm_data_set_data(resource, listName, array, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, listName, array);
    }

    return ret;
}

int32_t tm_prop_whiteList_notify(void *data, prop_blackWhite_t *val, uint64_t timestamp, uint32_t timeout_ms)
{
    int32_t ret = 0;
    void *resource = NULL;
    void *array = NULL;
    void *structure = NULL;
    const int8_t *listName = "whitelist";

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    array = tm_data_array_create(val->cnt);

    if(val->cnt > 0)
    {
        for(uint32_t i = 0; i < val->cnt; i++)
        {
            structure = tm_data_struct_create();

            tm_data_struct_set_string(structure, "mac", val->rules[i].mac);
            tm_data_struct_set_bool(structure, "enableRule", val->rules[i].enableRule);

            tm_data_array_set_struct(array, structure);
        }
    }

    if(NULL == data)
    {
        tm_data_set_data(resource, listName, array, timestamp);
        ret = tm_post_property(resource, timeout_ms);
    }
    else
    {
        tm_data_struct_set_data(resource, listName, array);
    }

    return ret;
}

/****************************** Auto Generated *******************************/


/**************************** Service Func Invoke ****************************/
int32_t tm_svc_ping_cb(void *in_data, void *out_data, int8_t *msg)
{
    svc_ping_in_t  in_param  = { 0 };
    svc_ping_out_t out_param = { 0 };
    int32_t ret = -1;
    void *pingInfo, *pingResp;

    tm_data_struct_get_data(in_data, "pingInfo", &pingInfo);
    if (pingInfo != NULL) {
        tm_data_struct_get_int32(pingInfo, "type", &in_param.type);
        tm_data_struct_get_string(pingInfo, "addr", &in_param.addr);
        tm_data_struct_get_int32(pingInfo, "count", &in_param.cnt);
        tm_data_struct_get_int32(pingInfo, "timeout", &in_param.timeOut);

        ret = data_coll_ping(&in_param, &out_param, 0);
        if (ret == 0) {
            strcpy(msg, "ping cmd succeed");

            pingResp = tm_data_struct_create();

            tm_data_struct_set_float(pingResp, "min", out_param.min);
            tm_data_struct_set_float(pingResp, "max", out_param.max);
            tm_data_struct_set_float(pingResp, "avg", out_param.avg);
            tm_data_struct_set_int32(pingResp, "success", out_param.success);
            tm_data_struct_set_int32(pingResp, "failure", out_param.faiure);

            tm_data_struct_set_data(out_data, "pingResp", pingResp);
        } else {
            strcpy(msg, "ping cmd failed");
        }

        data_coll_ping(&in_param, &out_param, 1);
    }

    return ret;
}

int32_t tm_svc_tracert_cb(void *in_data, void *out_data, int8_t *msg)
{
    svc_tracert_in_t  in_param  = { 0 };
    svc_tracert_out_t out_param = { 0 };
    int32_t ret = -1;
    void *array, *structure;
    void *tracertInfo, *tracertResp;

    tm_data_struct_get_data(in_data, "tracertInfo", &tracertInfo);
    if (tracertInfo != NULL) {
        tm_data_struct_get_string(tracertInfo, "addr", &in_param.addr);
        tm_data_struct_get_int32(tracertInfo, "timeOut", &in_param.timeOut);
        tm_data_struct_get_int32(tracertInfo, "maxHop", &in_param.maxHop);

        ret = data_coll_tracert(&in_param, &out_param, 0);
        if (ret == 0) {
            strcpy(msg, "tracert cmd succeed");

            tracertResp = tm_data_struct_create();

            array = tm_data_array_create(out_param.cnt);

            for(int32_t i = 0; i < out_param.cnt; i++)
            {
                structure = tm_data_struct_create();

                tm_data_struct_set_string(structure, "addr", out_param.node[i].addr);
                tm_data_struct_set_float(structure, "delay", out_param.node[i].delay);

                tm_data_array_set_struct(array, structure);
            }

            tm_data_struct_set_int32(tracertResp, "node", out_param.cnt);
            tm_data_struct_set_data(tracertResp, "path", array);

            tm_data_struct_set_data(out_data, "tracertResp", tracertResp);
        } else {
            strcpy(msg, "tracert cmd failed");
        }

        data_coll_tracert(&in_param, &out_param, 1);
    }

    return ret;
}
/****************************** Auto Generated *******************************/


/*************************** Custom ******************************************/
// result需要足够大
// static int32_t custom_system_call(const int8_t *cmd, int8_t *result)
// {
//     int32_t ret = -1;
//     char line[256] = { 0 };

//     FILE *fp = popen(cmd, "r");
//     if (fp)
//     {
//         while (fgets(line, sizeof(line), fp))
//         {
//             char *find = strchr(line, '\n');
//             if (find)
//                 *find = '\0';

//             // strcat(result, line); //获取全部输出
//             strcpy(result, line); //获取最后一行输出
//         }

//         pclose(fp);

//         ret = 0;
//     }

//     return ret;
// }


int32_t tm_custom_ota_cb(void *data)
{
    ota_upgrade_t upgrade_param;

    tm_data_struct_get_int32(data, "type", &(upgrade_param.type));
    tm_data_struct_get_string(data, "version", &(upgrade_param.version));
    tm_data_struct_get_string(data, "url", &(upgrade_param.url));
    tm_data_struct_get_string(data, "signMethod", &(upgrade_param.signMethod));
    tm_data_struct_get_string(data, "md5", &(upgrade_param.md5));
    tm_data_struct_get_string(data, "module", &(upgrade_param.module));

    return data_coll_ota(&upgrade_param);
}

int32_t tm_custom_otaInfo_notify(void *data, void *val, uint64_t timestamp, uint32_t timeout_ms, ota_notify_type_t type)
{
    void *resource = NULL;
    ota_inform_t *inform_val = NULL;
    ota_progress_t *progress_val = NULL;

    if(NULL == data)
    {
        resource = tm_data_create();
    }
    else
    {
        resource = data;
    }

    switch(type)
    {
        case OTA_NOTIFY_INFORM:
            inform_val = (ota_inform_t *)val;
            tm_data_struct_set_string(resource, "version", inform_val->version);
            tm_data_struct_set_string(resource, "module", inform_val->module);
        break;
        case OTA_NOTIFY_PROGRESS:
            progress_val = (ota_progress_t *)val;
            tm_data_struct_set_string(resource, "step", progress_val->step);
            tm_data_struct_set_string(resource, "desc", progress_val->desc);
            tm_data_struct_set_string(resource, "module", progress_val->module);
        break;

        default:
            logi("Not supported type:%d\n", type);
        break;
    }

    return tm_post_ota(resource, timeout_ms, type);
}
