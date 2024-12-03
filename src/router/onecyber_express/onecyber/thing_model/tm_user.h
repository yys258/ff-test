/**
 * Copyright (c), 2012~2020 iot.10086.cn All Rights Reserved
 *
 * @file tm_user.h
 * @date 2020/05/14
 * @brief
 */

#ifndef __TM_USER_H__
#define __TM_USER_H__

/*****************************************************************************/
/* Includes                                                                  */
/*****************************************************************************/
#include "data_types.h"
#include "tm_api.h"

#ifdef __cplusplus
extern "C"
{
#endif

/*****************************************************************************/
/* External Definition ( Constant and Macro )                                */
/*****************************************************************************/

/*****************************************************************************/
/* External Structures, Enum and Typedefs                                    */
/*****************************************************************************/
/****************************** Structure type *******************************/
#pragma pack(1)

typedef struct prop_OneNET_LBS
{
    int32_t mnc;
    int32_t mcc;
    int32_t lac;
    int32_t cid;
    int32_t networkType;
    int32_t ss;
    int32_t signalLength;
    int32_t ta;
    int32_t flag;
} prop_OneNET_LBS_t;

typedef struct prop_OneBox_Info01
{
    int8_t product_name[32];
    int8_t manufacturer[32];
    int8_t moduleManufacturer[64];
    int8_t moduleType[64];
    int8_t moduleVersion[64];
    int8_t cpuModel[64];
    int8_t mac[64];
    // int8_t moduleIP[128]; //for gw5GIp, not Info01, only in the struct
    int64_t ramSize;
    int64_t flashSize;
} prop_OneBox_Info01_t;

typedef struct prop_OneBox_Info02
{
    int8_t hardwareVersion[32];
    int8_t softwareVersion[32];
    int8_t imei[32];
    int8_t imsi[32];
    int8_t iccid[32];
    int8_t sn[32];
} prop_OneBox_Info02_t;

typedef struct prop_OneBox_NetInfo01
{
    int32_t downlinkSINR;
    int32_t downlinkCQI;
    int32_t uplinkMCS;
    int32_t downlinkMCS;
    int32_t downlinkBLER;
    int8_t DevTransPower[32];
    float32_t uplinkPeakRate;
    float32_t downlinkPeakRate;
    float32_t uplinkAverageRate;
    float32_t downlinkAverageRate;
} prop_OneBox_NetInfo01_t;

typedef struct prop_OneBox_NetInfo02
{
    int64_t cellID;
    int64_t sliceID;
    int64_t PCI;
    int8_t sysmode[32];
    int64_t CellEARFCN;
    int64_t cellBandwidth;
    int8_t APN_DNN[128];
} prop_OneBox_NetInfo02_t;

typedef struct prop_OneBox_Services01
{
    int8_t *serviceID;
    int8_t *avgNwkDelay;
    int8_t *maxNwkDelay;
    int8_t *businessRate;
    int8_t *packetLostNumber;
    int8_t *avgNwkPackLostRate;
    int8_t *tcpConnectCnt;
    int8_t *tcpConnectReachCnt;
    int8_t *avgTcpConnectCost;
    int8_t *TCPPacketLostRate;
} prop_OneBox_Services01_t;

typedef struct prop_OneBox_Services02
{
    int8_t *avgTcpDownloadThroughput;
    int8_t *maxTcpDownloadThroughput;
    int8_t *minTcpDownloadThroughput;
    int8_t *avgTcpRetranRate;
    int8_t *maxTcpRetranRate;
    int8_t *avgTcpOutoforderRate;
    int8_t *maxTcpOutoforderRate;
    int8_t *avgUdpDownloadThroughput;
    int8_t *maxUdpDownloadThroughput;
    int8_t *minUdpDownloadThroughput;
} prop_OneBox_Services02_t;

typedef struct prop_OneBox_Services03
{
    int8_t *rtpCnt;
    int8_t *maxRtpJitter;
    int8_t *rtpDuplicationCnt;
    int8_t *rtpDuplicationRatio;
    int8_t *rtpDisorderCnt;
    int8_t *rtpDisorderRatio;
    int8_t *rtpContinuityLossCnt;
    int8_t *minRtpNoLossTime;
    int8_t *avgHttpSessionCost;
    int8_t *httpReqTimeoutCnt;
} prop_OneBox_Services03_t;

typedef struct prop_OneBox_Services04
{
    int8_t *httpReqErrCnt;
    int8_t *httpReqNonResponseCnt;
} prop_OneBox_Services04_t;

typedef struct prop_OneBox_Status
{
    int8_t localTime[64];
    int8_t runTime[64];
    float32_t CPU;
    int64_t RAM;
    int64_t Flash;
    float32_t temperature;
} prop_OneBox_Status_t;

typedef struct prop_accessDevice
{
    boolean wirelessconnet;
    int8_t name[32];
    boolean online;
    int8_t ip[64];
    int8_t mac[64];
    int32_t uplinkRate;
    int32_t downlinkRate;
    int64_t uplink5minsum;
    int64_t downlink5minsum;
} prop_accessDevice_t;

typedef struct prop_downlinkRSRP
{
    int32_t cmcc;
    int32_t cucc;
    int32_t ctcc;
} prop_downlinkRSRP_t;

typedef struct prop_downlinkRSSI
{
    int32_t cmcc;
    int32_t cucc;
    int32_t ctcc;
} prop_downlinkRSSI_t;

typedef struct prop_flow5G
{
    int64_t uplink5minsum;
    int64_t downlink5minsum;
} prop_flow5G_t;

typedef struct prop_geoLocation
{
    float64_t longitude;
    float64_t latitude;
    float64_t altitude;
    int32_t coordinateSystem;
} prop_geoLocation_t;

typedef struct prop_warningFailure
{
    int8_t *time;
    int8_t *desc;
} prop_warningFailure_t;


#define DEFAULT_FIRMWARE        "/tmp/upgrade.bin"
#define OTA_SUCCESSED           0
#define OTA_UPGRADE_FAILED      -1
#define OTA_DOWNLOAD_FAILED     -2
#define OTA_VERIFY_FAILED       -3
#define OTA_BURN_FAILED         -4

typedef enum ota_notify_type
{
    OTA_NOTIFY_INFORM = 0,
    OTA_NOTIFY_PROGRESS
} ota_notify_type_t;

typedef struct ota_inform
{
    int8_t id[32];
    int8_t version[32];
    int8_t module[32];
} ota_inform_t;

typedef struct ota_progress
{
    int8_t *id;
    int8_t *step;
    int8_t *desc;
    int8_t *module;
} ota_progress_t;

typedef struct ota_upgrade
{
    int32_t type;
    int8_t *version;
    int8_t *url;
    int8_t *signMethod;
    int8_t *md5;
    int8_t *module;
} ota_upgrade_t;


typedef struct prop_wifiInfo
{
    int32_t type; // 1-2.4G, 2-5G
    int32_t on;
    int32_t broadcast;
    int32_t algorithm;
    int8_t encrypt[32];
    int8_t ssid[128];
    int8_t password[128];
} prop_wifiInfo_t;

typedef struct prop_blackWhite_rule
{
    int8_t  mac[64];
    int8_t  remark[128];
    boolean enableRule;
} prop_blackWhite_rule_t;

typedef struct prop_blackWhite
{
    int32_t value;
    int32_t cnt;
    prop_blackWhite_rule_t rules[128]; //最大128条？
    // struct prop_wifiBlackWhite_rule_t *rules; //malloc分配
} prop_blackWhite_t;


typedef struct svc_enableLAN_in
{
    int8_t *enable_cmd;
} svc_enableLAN_in_t;

typedef struct svc_enableLAN_out
{
    //
} svc_enableLAN_out_t;

typedef struct svc_ping_in
{
    int32_t type;
    int8_t *addr;
    int32_t cnt;
    int32_t timeOut;
} svc_ping_in_t;

typedef struct svc_ping_out
{
    float32_t min;
    float32_t max;
    float32_t avg;
    int32_t   success;
    int32_t   faiure;
} svc_ping_out_t;

typedef struct svc_tracert_in
{
    int8_t  *addr;
    int32_t timeOut;
    int32_t maxHop;
} svc_tracert_in_t;


typedef struct svc_tracert_node
{
    int8_t    *addr;
    float32_t delay;
} svc_tracert_node_t;

typedef struct svc_tracert_out
{
    int32_t cnt;
    svc_tracert_node_t node[32]; //最大32跳
} svc_tracert_out_t;

#pragma pack()
/****************************** Auto Generated *******************************/

/*****************************************************************************/
/* External Variables and Functions                                          */
/*****************************************************************************/
/*************************** Property Func List ******************************/
extern struct tm_prop_tbl_t tm_prop_list[];
extern uint16_t tm_prop_list_size;
/****************************** Auto Generated *******************************/


/**************************** Service Func List ******************************/
extern struct tm_svc_tbl_t tm_svc_list[];
extern uint16_t tm_svc_list_size;
/****************************** Auto Generated *******************************/


/**************************** Property Func Read ****************************/
int32_t tm_prop_OneBox_Info01_rd_cb(void *data);
int32_t tm_prop_OneBox_Info02_rd_cb(void *data);
int32_t tm_prop_OneBox_NetInfo01_rd_cb(void *data);
int32_t tm_prop_OneBox_NetInfo02_rd_cb(void *data);
int32_t tm_prop_OneBox_Services01_rd_cb(void *data);
int32_t tm_prop_OneBox_Services02_rd_cb(void *data);
int32_t tm_prop_OneBox_Services03_rd_cb(void *data);
int32_t tm_prop_OneBox_Services04_rd_cb(void *data);
int32_t tm_prop_OneBox_Status_rd_cb(void *data);
int32_t tm_prop_OneNET_LBS_rd_cb(void *data);
int32_t tm_prop_accessDevice_rd_cb(void *data);
int32_t tm_prop_downlinkRSRP_rd_cb(void *data);
int32_t tm_prop_downlinkRSSI_rd_cb(void *data);
int32_t tm_prop_geoLocation_rd_cb(void *data);
int32_t tm_prop_flow5G_rd_cb(void *data);
int32_t tm_prop_gw5GIp_rd_cb(void *data);
int32_t tm_prop_controlReboot_rd_cb(void *data);
int32_t tm_prop_controlRefactory_rd_cb(void *data);
//int32_t tm_prop_warningFailure_rd_cb(void *data);
int32_t tm_prop_enableLAN_rd_cb(void *data);
int32_t tm_prop_wifi24info_rd_cb(void *data);
int32_t tm_prop_wifi58info_rd_cb(void *data);
int32_t tm_prop_blackwhite_rd_cb(void *data);
int32_t tm_prop_blacklist_rd_cb(void *data);
int32_t tm_prop_whitelist_rd_cb(void *data);
/****************************** Auto Generated *******************************/


/**************************** Property Func Write ****************************/
int32_t tm_prop_controlReboot_wr_cb(void *data);
int32_t tm_prop_controlRefactory_wr_cb(void *data);
int32_t tm_prop_enableLAN_wr_cb(void *data);
int32_t tm_prop_wifi24info_wr_cb(void *data);
int32_t tm_prop_wifi58info_wr_cb(void *data);
int32_t tm_prop_blackwhite_wr_cb(void *data);
int32_t tm_prop_blacklist_wr_cb(void *data);
int32_t tm_prop_whitelist_wr_cb(void *data);
/****************************** Auto Generated *******************************/


/**************************** Property Func Notify ***************************/
int32_t tm_prop_OneBox_Info01_notify(void *data, prop_OneBox_Info01_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_OneBox_Info02_notify(void *data, prop_OneBox_Info02_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_OneBox_NetInfo01_notify(void *data, prop_OneBox_NetInfo01_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_OneBox_NetInfo02_notify(void *data, prop_OneBox_NetInfo02_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_OneBox_Services01_notify(void *data, prop_OneBox_Services01_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_OneBox_Services02_notify(void *data, prop_OneBox_Services02_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_OneBox_Services03_notify(void *data, prop_OneBox_Services03_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_OneBox_Services04_notify(void *data, prop_OneBox_Services04_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_OneBox_Status_notify(void *data, prop_OneBox_Status_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_OneNET_LBS_notify(void *data, prop_OneNET_LBS_t val[], uint32_t cnt, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_accessDevice_notify(void *data, prop_accessDevice_t val[], uint32_t cnt, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_downlinkRSRP_notify(void *data, prop_downlinkRSRP_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_downlinkRSSI_notify(void *data, prop_downlinkRSSI_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_geoLocation_notify(void *data, prop_geoLocation_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_flow5G_notify(void *data, prop_flow5G_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_gw5GIp_notify(void *data, int8_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_controlReboot_notify(void *data, int8_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_controlRefactory_notify(void *data, int8_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_warningFailure_notify(void *data, prop_warningFailure_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_wifiInfo_notify(void *data, prop_wifiInfo_t *val, const int8_t *name, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_blackWhite_notify(void *data, prop_blackWhite_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_blackList_notify(void *data, prop_blackWhite_t *val, uint64_t timestamp, uint32_t timeout_ms);
int32_t tm_prop_whiteList_notify(void *data, prop_blackWhite_t *val, uint64_t timestamp, uint32_t timeout_ms);
/****************************** Auto Generated *******************************/

/**************************** Service Func Invoke ****************************/
int32_t tm_svc_ping_cb(void *in_data, void *out_data, int8_t *msg);
int32_t tm_svc_tracert_cb(void *in_data, void *out_data, int8_t *msg);
/****************************** Auto Generated *******************************/

/***************************** Event Func Notify *****************************/
/****************************** Auto Generated *******************************/

/*************************** Custom ******************************************/
int32_t tm_custom_ota_cb(void *data);
int32_t tm_custom_otaInfo_notify(void *data, void *val, uint64_t timestamp, uint32_t timeout_ms, ota_notify_type_t type);

#ifdef __cplusplus
}
#endif

#endif
