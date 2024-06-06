#ifndef COMMON_H
#define COMMON_H
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdio.h>
#include <bcmnvram.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <utils.h>
#include <shutils.h>
#include <time.h>
#include "list.h"
#include "cJSON.h"

#include "plctype.h"
#include "datatype.h"
#include "center_pro.h"
#include "../log/log.h"
#if defined(HAVE_SQLITE_HISTORY_DATA) || (HAVE_FF62511000835C60)
#include "../../sqlite/sqlite3.h"
#endif
#ifdef HAVE_FF62511000835C60
#include "../../zlib/zlib.h"
#endif
#ifdef HAVE_FF62536000187BD4
#include "../customized/FF62536000187BD4/FF62536000187BD4.h"
#endif
#ifdef HAVE_SW
#include "sw/sl651.h"
#endif

#include "libiec.h"
#include "libs104.h"
#include "libs101.h"
#include "comlib.h"
#include "plc.h"

#ifdef HAVE_SMTGW_ITERATION
#include "rule_engine.h"
#endif

#define DEBUG_STR SMTGW_LOG_LEVEL_DEBUG

#define MAXCLI 50
#ifdef HAVE_FF62544000359005
#define MESSAGE_MAXLEN 1024*200
#else 
#define MESSAGE_MAXLEN 1024*99
#endif
#define MESSAGE_TRANS_DELAY 200000

extern pthread_rwlock_t rwlock;
extern cJSON *change_rootObj;
extern cJSON *change_dataObj;

typedef unsigned char INT8U;
typedef unsigned short INT16U;
typedef unsigned long INT32U;

#define BIT_TYPE_MDBS 0
#define BIT_TYPE_GET_8BIT 1
#define BIT_TYPE_GET_16BIT 2
#define BIT_TYPE_GET_CHAR 3

#define BYTE_ORDER_ABCD 0
#define BYTE_ORDER_DCBA 1
#define BYTE_ORDER_CDAB 2
#define BYTE_ORDER_BADC 3

#define DIRE_UPPER 0
#define DIRE_DOWN 1

#define CHNNUM 9
#define CMDMAXLEN 100000

#define DATA_ID_LEN 128
#define HISTORY_BUF_LEN 1024 * 256

#define CHANGBUFLEN 64 * 1024

#ifdef HAVE_FGD100_V1_2
#define CHN_ADC 7
#define FIXED_CHNUM 7
#else
#define FIXED_CHNUM 6
#endif
#define CHN_IO 6
#define CHN_GPS 7

#define MSG_YX 0
#define MSG_YC 1
#define MSG_FLOAT 2
#define MSG_INT32 3
#define MSG_DOUBLE_YX 4
#define MSG_DOUBLE_YX_CHANGE 5

#define TAB_SIZE(a) (sizeof((a)) / sizeof((a[0])))
#define DEBUG_LOG SMTGW_LOG_LEVEL_DEBUG

#define STORE_MEM 1
#define STORE_TF 2
#define STORE_EMMC 4

#ifdef HAVE_FF3920230828PADJ
#define STORE_JFFS 3
#define JFFS_DIR "/jffs/tmp/"
#endif

#define SHOW_BY_CMD 0
#define SHOW_BY_WEB 1

#ifdef HAVE_FF1220210311EDSU
#define STORE_MEM_TF 3
#endif
#ifdef HAVE_SQLITE_HISTORY_DATA
#define STORE_SQLITE 3
#endif
#define TF_DIR "/tmp/export_files/ff_data"
#define TF_DIR_BAK "/tmp/sda1/ffdata_bak"

#define IHDC_CMD_HRT 0x01
#define IHDC_CMD_HRT_RES 0x81
#define IHDC_CMD_QUIT 0x82
#define IHDC_CMD_QUIT_RES 0X02
#define IHDC_CMD_LOGIN 0X03
#define IHDC_CMD_LOGIN_RES 0X83
#define IHDC_CMD_SEND_DATA 0x09
#define IHDC_CMD_RECV_DATA 0x89
#define IHDC_CMD_SEND_DATA_RES 0x85

#ifdef HAVE_FF625330001260A5
typedef struct
{
	unsigned char deviceName[64];
	unsigned char deviceSecret[128];
	unsigned char mqhostname[128];
	unsigned char mqIp[128];
	unsigned char mqPort[8];
	unsigned char mqUsername[64];
	unsigned char mqPassword[128];
	unsigned char willTopic[128];
	unsigned char projectId[32];
} Mqtt_Info;
Mqtt_Info mqtt_info;
extern Mqtt_Info mqtt_info;
#endif

#ifdef HAVE_CURL
#include <curl/curl.h>
#endif
typedef struct
{
	char url[256];
	char port[32];
#ifdef HAVE_CURL
	CURL *curl;
#endif
	unsigned int http_report_cycle;
#if defined(HAVE_FF62500000003199_HTTP) || defined(HAVE_FF625110011401C5_HTTP) || defined(HAVE_FF3720200421ESEJ) || defined(HAVE_FF59202101221IBC)
	char sockfd;
	char path[128];
	char method[8];
	char http_token[256];
#endif
#ifdef	HAVE_FF3720200314Q0LX
    unsigned int http_heart_cycle;
#endif
#ifdef HAVE_FF6253300015819B_HTTP
	char http_appId[128] ;
	char http_appSecret[128];
	char http_sm4_key[128];
	char http_sm4_iv[128];
#endif
#ifdef	HAVE_FF1220210311EDSU
	char eqpId[128];
	int datastore;
	int store_mode;
#endif
#ifdef HAVE_RESTFUL
#ifdef HAVE_FF62511000824C6D
	char http_catalogue[128];
	char reporttime;
#endif
	char conscience[128];
	char deviceName[128];
	char curlopt_timeout;
	char restful_regisetr_cycle;
	char restful_heart_cycle;
	char restful_flow_cycle;
	char restful_info_cycle;
#endif
#if defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
	char http_username[64];
	char http_pswd[68];
#endif
#if defined(HAVE_FF8720221208N4WX) || defined(HAVE_FF772000000629B4)
	char http_report_username[65];
	char http_report_password[65];
	char http_report_devid[65];
	char http_report_srvname[65];
#endif
#ifdef HAVE_FF00202408085TVK
	char http_device_type[65];
	char http_device_name[65];
#endif
	unsigned char bShouldChkSvr;
} ct_curl_t;

#ifdef HAVE_IEC101_FF625110001890E0
extern unsigned char Coilsbuf[65535];
extern unsigned char Discbuf[65535];
extern unsigned char Holdbuf[65535*10];
extern unsigned char Inputbuf[100];
#endif

typedef int (*FUN_READ_DATA)(const char *pRegStr, INT32U address, INT32U subAddr, INT8U *pRet, int len);
typedef int (*FUN_WRITE_DATA)(const char *pRegStr, INT32U address, INT32U subAddr, INT8U *pSrc, int len);

#define GetTimeStamp common_get_timestamp
#define set_acq_delay common_set_acq_delay
#define set_bit common_set_bit
#define get_bit common_get_bit
#define get_json_value_by_name common_get_json_value
#define find_app_by_name common_find_app_by_name
#define system_call common_system_call

typedef struct plc_reg_s
{
	char pRegStr[32];
	INT32U address;
	INT32U subAddr;
} plc_reg_t;

typedef struct client_sk_s
{
	int fd;
	int type;
} client_sk_t;

#define MAX_CLIENT_CNT 10

typedef struct fds_s
{
	int idx;
	int enable;
	int rs485fd;
	int center;
	unsigned char AcqTimeout;
	unsigned char waitflag;
	pthread_mutex_t mutex;
#ifdef HAVE_FF5920210715SR9K_FG100
	unsigned char count_flag;
	int serial_timeflag;
	int serial_timeflag1;

#endif
} fds_t;

#define CLIMAX 10

typedef struct clientinfo_s
{
	int conflag;
	int skfd;
} clientinfo_t;

// clientinfo_t clientinfo[CLIMAX];
#ifdef HAVE_LK
#define NODE_BUF_LEN 256
#elif HAVE_FF62544000694C6D
#define NODE_BUF_LEN 8192
#else
#define NODE_BUF_LEN 128
#endif
extern struct list_head dev_list[CHNNUM];

typedef struct devlist_node_s
{
	struct list_head dev_node;
#ifdef HAVE_FF6251100081521B
	unsigned char devname[64];
	unsigned char sysid[64];
#elif HAVE_FF1220210311EDSU
	int change;
#elif HAVE_FF62536000162198_2
	unsigned char gwSn[64];
	unsigned char limit[32];
	int change;
	int count;
#endif
#ifdef HAVE_FF2620201009IRML
	unsigned char devicename[64];
#endif
#if defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
	unsigned char groupID[32];
#endif
	unsigned char devaddr;
	unsigned char devaddr_str[32];
	unsigned char func;
	unsigned char datatype;
	unsigned char rdwr;
#ifdef HAVE_FF9020230208426O
	unsigned char threshold[64];
	unsigned char threshold_condition;
	int eventyp;
#endif
#ifdef HAVE_FF9020230208426O
	unsigned char threshold[64];
	unsigned char threshold_condition;
	unsigned char reporttopic[128];
#endif
#ifdef HAVE_FF62544000359005
	unsigned char	eqpId[128];
#endif
#ifdef	HAVE_FF62543000101CEC_F3x26Q
	unsigned char write_cycle[64];
#endif
	unsigned short startaddr;
	unsigned char rgstoffset[24];
	unsigned short cnt;
	unsigned char name[DATA_ID_LEN];
	unsigned char portid[DATA_ID_LEN];
	unsigned char databuf[NODE_BUF_LEN];
	unsigned char datalen;
	unsigned char change_report;
	unsigned char datachange;
	unsigned char iv;
#ifdef HAVE_FF62533000233ACD
	unsigned char VID;
	unsigned char acqtime[DATA_ID_LEN];
	unsigned char unit[DATA_ID_LEN];
	unsigned char coef;
#endif
#ifdef HAVE_MQTT_ONENET
	unsigned char flag;
#endif
	// struct list_head datalist;
#ifdef HAVE_YTBL
	unsigned char asv[32];
	unsigned char recv;
#endif
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE)
	char coef[24];
	// char rgsttype[32];
#endif

	unsigned char arlam_flag[64];

	unsigned char lead_num;
	unsigned char datanam[64];
	unsigned char instrument_type;
	unsigned char vendor_code[6];
	unsigned char controlcode;
	unsigned char datalength;
	unsigned char day_databuf[8];
	unsigned char day_databuf_util;
	// unsigned char day_datalen;
	unsigned char totil_databuf[8];
	unsigned char totil_databuf_util;
	// unsigned char totil_datalen;
	unsigned char valve_status;
	unsigned char battery_voltage;
	unsigned char cumulative_cooling[8];
	unsigned char cumulative_cooling_util;
	unsigned char cumulative_heating[8];
	unsigned char cumulative_heating_util;
	unsigned char power[8];
	unsigned char power_util;
	unsigned char instantaneous_flow[8];
	unsigned char instantaneous_flow_util;
	unsigned char cumulative_flow[8];
	unsigned char cumulative_flow_util;
	unsigned char inlet_temp[8];
	unsigned char return_temp[8];
	unsigned char worktime[12];
	unsigned char nowtime[12];

} devlist_node_t;

extern int ail_set_flag;
extern void aliyun_log_send(unsigned char *buf);

#define FX1S_BUF_LEN 1450

/*
typedef enum
{ // ~{N;~};16~{N;o?=^7o?=o?=o?=~};32~{N;o?=^7o?=o?=o?=~};~{o?=o?=o?=o?=o?=H8o?=o?=o?=o?=o?=~};
	TYPE_BIT = 0,
	TYPE_INT16U,
	TYPE_INT32U,
	TYPE_FLOAT,
	TYPE_BYTE,
	TYPE_STRING,
} DATA_Read_TYPE;
*/

typedef enum
{
	ADDR_TYPE_BYTE = 1,
	ADDR_TYPE_WORD = 2,
	ADDR_TYPE_SP
} PLC_ADDR_TYPE;

typedef struct plc_tcp_dev
{
	struct list_head dev_node;
	unsigned char id[32];
	unsigned char chn;
	unsigned char isconneted;
	unsigned char step;
	unsigned int skfd;
	unsigned short port;
	unsigned char ip[32];
	// s7_300_t param;
} plc_tcp_dev_t;

typedef struct plc_write_pa_s
{
	unsigned char chn;
	unsigned char proto[24];
	unsigned char plcaddr[32];
	unsigned char datatype[6];
	unsigned char rgsttyp[12];
	unsigned char rgstaddr[24];
	unsigned char value[24];
} plc_write_pa_t;

typedef void (*PT_SEND_DATA)(INT32U param, void *pData, int len);
typedef int (*PT_RECV_DATA)(INT32U param, void *pRet, int getLen);

typedef struct datawrite_list_s
{
	char *dataname;
	char *value;
	unsigned char wf;
#ifdef HAVE_FF6251100081521B
	char *devname;
#endif

} datawrite_list_t;

typedef struct datawrite_ack_list_s
{
	char *dataname;
	unsigned char wf;
	unsigned char ret;
#ifdef HAVE_FF6251100081521B
	char *devname;
#endif
} datawrite_ack_list_t;

typedef struct pack_chg_msg_s
{
	unsigned char sendflag;
	unsigned int packlen;
	unsigned char packbuf[1024 * 10];
} pack_chg_msg_t;

typedef struct ct_tcp_trans_s
{
	unsigned char ucShouldReg;
	unsigned char bShouldChkSvr;
	unsigned char ucSrlDataShouldOut;
	unsigned char regsttimeout;
	unsigned char login;
	unsigned char hrttimeout;
	unsigned char online;
	unsigned char onlinetimeout;
	int hrtintv;
	int online_check_intv;
#ifdef HAVE_FF5920210715SR9K_FG100
	unsigned char shouldflag;
#endif
	unsigned char wkmode;
	unsigned short listen_port;
	unsigned char szMBAP[6];
	int listener;
	int clisks[CLIMAX];
#if defined(HAVE_FG310) || defined(HAVE_FF1120221107APSU)
	unsigned char ucShouldReport;
#endif
	struct sockaddr_in srv_addr;
} ct_tcp_trans_t;

typedef struct data_restore_s
{
	unsigned char send_flag;
	int datalen;
	char devid[32];
	pthread_mutex_t mutex;
#ifdef HAVE_FF3920230828PADJ
	int send_num;
#endif
	char *data;
} data_restore_s;
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_FF6253300011388E) || defined(HAVE_MQTT_ONENET) || defined(HAVE_FF2220220408RFBP)
typedef struct mqtt_subdev_s
{
#if defined(HAVE_FF1620210517M635)
	char groupID[32];
#else
	char devaddr[32];
#endif
	char deviceSecret[128];
	char productKey[128];
	char deviceName[128];
} mqtt_subdev_s;

typedef struct mqtt_topodev_s
{
	char enable;
	char online;
#if defined(HAVE_FF1620210517M635)
	char groupID[32];
#else
	char devaddr[32];
#endif
#ifdef HAVE_FF62535000239393_FG100
	char service_name[64];
#endif
	char deviceSecret[128];
	char productKey[128];
	char deviceName[128];
	char subtopic[128];
	char pubtopic[128];
} mqtt_topodev_s;

typedef struct ct_ali_iot_s
{
	unsigned char ali_custom_topic;
	char property_post[128];
	char property_post_reply[128];
	char property_pack_post[128];
	char property_pack_post_reply[128];
	char property_get[128];
	char property_get_reply[128];
	char property_set[128];
	char property_set_reply[128];
	char custom_pubtopic[128];
	char custom_subtopic[128];
	char sub_register[128];
	char sub_register_reply[128];
	char topo_change[128];
	char topo_change_reply[128];
	char topo_get[128];
	char topo_get_reply[128];
	char topo_add[128];
	char topo_add_reply[128];
	char topo_delete[128];
	char topo_delete_reply[128];
	char login[128];
	char login_reply[128];
	char logout[128];
	char logout_reply[128];
	char batch_login[128];
	char batch_login_reply[128];
#ifdef HAVE_FF2220220408RFBP
	time_t last_time_registcheck;
	char operation[128];
    char operation_reply[128];
#endif
	time_t last_time_subcheck;
	time_t last_time_acqcheck;
	time_t last_time_topocheck;
	unsigned char suvnode;
	unsigned char toponode;
	mqtt_subdev_s subdev[256];
	mqtt_topodev_s topodev[256];
} ct_ali_iot_t;
#endif

typedef struct mqtt_topic_node_s
{
	char topic[256];
	struct list_head node;
} mqtt_topic_node_t;

typedef struct ct_mqtt_s
{
	unsigned char datachange_report;
	unsigned char datastore;
	unsigned char store_mode;
	unsigned char clear_data;
	unsigned char mqtt_enc;
	unsigned char sslmode;
	unsigned char disconnect_cnt;
	unsigned char restoremsgflag;
	unsigned char data_report_en;
	unsigned char subdev_mode;
	char portstr[10];

	char m2msvrip[256];
	char m2msvrport[10];
#ifdef HAVE_FF1220210311EDSU
	char m2msvrpage[256];
#endif
#if defined(HAVE_ALI_IOT_MDBS_NEW)
	char clientid[160];
#else
	char clientid[80];
#endif
#ifdef HAVE_FF2220220408RFBP
	char devicekey[64];
#endif
#ifdef HAVE_FF8520230417O8CI
	int registed;
#endif
#ifdef HAVE_FF62535000239393_FG100
	char device_model_id[80];
#endif
	char psk[64];
	char pskid[64];
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_FF6251100081521B) || defined(HAVE_FF625310015053EB) || defined(HAVE_FF8520200404P0LL_2) || defined(HAVE_MQTT_ONENET)
	char *args_g[64];
#else
	char *args_g[32];
#endif
	char mqtt_username[80];
#ifdef HAVE_FF62564000194A7B
	char mqtt_pswd[68];
#elif HAVE_MQTT_ONENET
	char mqtt_pswd[256];
#else
	char mqtt_pswd[80];
#endif
	char subtopic[80];
	char pubtopic[80];
	struct mosquitto *mosq;
	int msg_count;
	int mqtt_keepalive;
	int maxnode;
#ifdef HAVE_FF91202111305171
	int maxnode_hl;
	int maxnode_nb;
#endif
	time_t last_time_report;
	time_t last_time_hrt;
#ifdef HAVE_FF62536000162198_2
	time_t last_time_acqcheck;
#endif
#ifdef HAVE_FF9020230208426O
	time_t last_time_token;
#endif
#ifdef HAVE_FF625310015053EB
	time_t last_time_transfer;
	time_t last_time_other;
	time_t last_time_info;
#endif
	time_t last_time_keepalive;
	time_t rgst_time;
	time_t io_check_time;
	time_t check_ack_timeout;
	unsigned char rgststat;
	unsigned char process_messages;

	unsigned char usesn;
	unsigned char mutchange;
	char tp_w[64];
	char tp_wr[64];
	char tp_r[64];
	char tp_devinfo[64];
	char tp_devRestart[64];
	data_restore_s history_data;
	char ff_data[24];
#if defined(HAVE_GENYUN) || defined(HAVE_GENYUN4)
	// char gwid[64];
	char slidcode[64];
#endif
#ifdef HAVE_FF8520230417O8CI
	int record_send_flag;
#endif
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_FF6253300011388E) || defined(HAVE_MQTT_ONENET)
	ct_ali_iot_t *ali;
#endif
#ifdef HAVE_YFGW
	char pub[128];
	char pub_reply[128];
	char batch[128];
	char batch_reply[128];
	char set[128];
	char set_reply[128];
#endif
#if defined(HAVE_FF682023101371UN_FG100) || defined(HAVE_FF682023101371UN)
	char trans_subtopic[128];
#endif
#ifdef HAVE_MQTT_ONENET
	char settopic[128];
	unsigned char onenet_reporttype;
	int onenet_id;
#endif
#ifdef HAVE_FF62533000172974
	int svrchkintv_time;
	int svrchkintv;
	int svrchken;
#endif
#ifdef HAVE_FF62536000162198
	char tp_feedBack[64];
	char tp_setValue[64];
	char tp_getConfig[64];
	char box_name[256];
	char hrt_data[256];
	unsigned int hrt_hex_able;
	unsigned int hrt_hex_len;
#endif
#ifdef HAVE_FF62536000162198_2
	char box_name[256];
	char tp_ping[64];
	char tp_event[64];
	char ts_ping[64];
	char ts_event[64];
	char ts_write[64];
#endif
#ifdef HAVE_FF8520200404P0LL_2
	char upload_timeout[64];
	char devinfo_rsqt_subtopic[256];
	char devinfo_resp_pubtopic[256];
	char ver_send_subtopic[256];
	char progress_send_pubtopic[256];
	char log_rqst_subtopic[256];
	char log_resp_pubtopic[256];
	char arlarm_rqst_subtopic[256];
	char arlarm_rpt_pubtopic[256];
	char config_rqst_subtopic[256];
	char config_rpt_pubtopic[256];
#endif
#ifdef HAVE_RESTFUL
#ifdef HAVE_FF62511000824C6D
	char http_catalogue[128];
	char reporttime;
#endif
	char conscience[128];
	char deviceName[128];
	char curlopt_timeout;
	char restful_regisetr_cycle;
	char restful_heart_cycle;
	char restful_flow_cycle;
	char restful_info_cycle;
	char register_code;
	char heart_code;
	char flow_code;
	char info_code;
#endif
#ifdef HAVE_FF6251100081521B
	char mqtt_pkey[48];
	char info[128];
	char status[128];
	char rtg[128];
	char history[128];
	char history_cack[128];
	char timing_cack[128];
	char cmd_set_cack[128];
	char ntp_request[128];
	char ntp_set_ack[128];
	char info_call[128];
	char status_call[128];
	char history_call[128];
	char timing_call[128];
	char cmd_set[128];
	char ntp_request_ack[128];
	char ntp_set[128];
#endif
#ifdef HAVE_FF7980000009287F
	char mqtt_owner[48];
	char mqtt_qos[4];
#endif
#ifdef HAVE_FF7220200404H394_F3X26Q_GW
	char mqtt_changetime[8];
	char mqtt_changetime_enable[8];
	time_t last_time_change;

	char box_name[256];
	char tp_ping[64];
	char tp_event[64];
	char ts_ping[64];
	char ts_event[64];
	char ts_write[64];
#endif
#if defined(HAVE_FF6253300015819B_MQTT)
	char sm4_key[128];
	char sm4_iv[128];
#endif
#if defined(HAVE_FF6253300015819B_AES)
	char enterpriseId[128];
	char aesKey[128];
	char aesIv[128];
#endif
#ifdef HAVE_FF62533000369DBD_3x26q
	int data_status_rpt;
#endif

#ifdef HAVE_FF3420220524CD19
	char reporttype[8];
#endif

	char mqtt_heatbeattime[8];

#ifdef HAVE_MQTT_DAZK
	char msgId[64];
	char ProductKey[64];
	char deviceName[64];
#endif
#ifdef HAVE_HUAWEI_IOTDA
#ifdef HAVE_FF62536000187BD4
	char services_ids[100][64];
	int servicesid_count;
#endif
	char services_id[64];
#endif
#ifdef HAVE_FF2020211109ZZJ5
	unsigned char use_gzip;
#endif
#ifdef HAVE_TURKISH
	time_t last_interval;
	int interval;
#endif
#ifdef HAVE_FF052023111658JO
	char mqtt_siteName[64];
	char mqtt_siteType[64];
	char mqtt_deviceName[64];
	char mqtt_deviceType[64];
	char mqtt_csu_type[64];
#endif
#ifdef HAVE_FF2620220721BP5V
	int svrchn;
	int restart_flag;
#endif
#ifdef HAVE_FF625350005989AD_G100
	char login_flag;
	time_t uptimes;
	time_t last_time_baseinfo;
	char login_subtopic[256];
	char reboot_subtopic[256];
	char info_subtopic[256];
	char limit_subtopic[256];
	char limit_write_subtopic[256];
	char binding_subtopic[256];
	char binding_write_subtopic[256];
	char apn_subtopic[256];
	char apn_write_subtopic[256];
	char wifi_subtopic[256];
	char wifi_write_subtopic[256];
#endif
#ifdef HAVE_FF9920221027C2KV
	char sdataNum;
#endif
#ifdef HAVE_FF8920211022V0OX
	time_t last_device_status_time;
#endif
#ifdef HAVE_FF625310015053EB
	int wifi_band;
#endif
#ifdef HAVE_FF8520230417O8CI
	char moinitor[128];
#endif
#ifdef HAVE_MQTT_CGY
	uint8_t report[128];
	uint8_t event[128];
	uint8_t set[128];
	uint8_t update[128];
	uint8_t reboot[128];
	uint8_t mqtt_heatbeattime[8];
#endif
#ifdef HAVE_FF62531000190319_MQTT
	uint8_t projectName[128];
	uint8_t deviceName[128];
	uint8_t devSN[128];
#endif
#ifdef HAVE_FF8520200404P0LL_2
	int progress_send_flag;
#endif
#ifdef HAVE_FF9020230208426O
	int aes_encry;
	int aes_encry_type;
	int time_checked;
	int time_token;
	unsigned char accessKeyID[128];
	unsigned char secretCode[128];
	unsigned char userName[128];
	unsigned char token[128];
	unsigned char auth_reply[192];
	unsigned char aesKey[256];
#endif
#ifdef HAVE_FF6252100019923C_THINGSBOARD
	int json_report_type;
#endif
#ifdef HAVE_FF6255000124101E
	char mqtt_aename[40];
	char mqtt_eventname[40];
#endif

#ifdef HAVE_FF3920230828PADJ
	char send_data_time[16];
	int mqtt_numtime;
	time_t last_time_send_mqtt;
	int data_change_send;
	int check_send_num;
	int data_had_change_flag;
#endif
#ifdef HAVE_FF625610001202D2_FNR200
	char cpe_state[32];
	time_t connect_timeout;
#endif
#ifdef HAVE_FF62532000562275_JETLINK
	uint8_t productId[64];
	uint8_t secureId[64];
	uint8_t read_topic[256];
	uint8_t write_topic[256];
	uint8_t invoke_topic[256];
	uint8_t firmware_topic[256];
#endif
#ifdef HAVE_FF6620231109EUWD
	time_t pqmtc_last_time_report[2000];
#endif
#ifdef HAVE_FF3620220217P3WK
	int multopic_cnt;
	char mult_topic[15][256];
#endif
#ifdef HAVE_FF0120230811IDRX
	char writedatatopic[128];
#endif
} ct_mqtt_t;

typedef struct ct_ali_yun_s
{
	int aliskfd;
	unsigned int ali_report_cycle;
	unsigned int ali_subdev_check_cycle;
	unsigned char connect_type;
	unsigned char ali_datachange;
	time_t ali_last_time;
	time_t ali_report_last_time;
	time_t ali_slave_online_last_time;

} ct_ali_yun_t;

typedef struct ct_mdbstcp_s
{
	unsigned char wkmode;
	unsigned char mdbsslid;
	unsigned char custom_pkg_en;
	unsigned char HrtBeatTimeout;
	unsigned short listen_port;
	#ifdef HAVE_FF33202403282IOD
	unsigned char flt32_order_modbus_tcp_up;
	#endif
} ct_mdbstcp_t;

typedef struct ct_mdbsrtu_s
{
	unsigned char comidx;
	unsigned char mdbsslid;
} ct_mdbsrtu_t;

typedef struct ct_104_s
{
	unsigned char wkmode;
	unsigned char linklen;
	unsigned char commlen;
	unsigned char resnlen;
	unsigned char infolen;
	unsigned short linkaddr;
	unsigned short listen_port;
	s104_loop_t s104;
	struct list_head node_list;

} ct_104_t;

typedef struct ct_101_s
{
	unsigned char trnsmode;
	unsigned char comidx;
	unsigned int linkaddr;
	unsigned int pubaddr;
	unsigned char banlance;
	unsigned short listen_101port;
	unsigned char linklen;
	unsigned char commlen;
	unsigned char resnlen;
	unsigned char infolen;
	s101_loop_t s101;
	struct list_head node_list;
} ct_101_t;

typedef struct ct_dnp3_s
{
	unsigned char trnsmode;
	unsigned char comidx;
	unsigned char yx_qualifier;
	unsigned short desaddr;
	unsigned short srcaddr;
	unsigned short listen_port;
	struct list_head node_list;

} ct_dnp3_t;

typedef struct ct_bacnet_s
{
	pthread_mutex_t bacnet_mutex;
	int sockfd;
} ct_bacnet_t;

#ifdef HAVE_FF8520200404P0LL_2
typedef struct ifstat_info_s
{
	unsigned char e_rx[12][64];
	unsigned char e_tx[12][64];
} ifstat_info_t;

ifstat_info_t ifstat_inf;
#endif

typedef struct hj212_node_s
{
	struct list_head node;
	char dataname[DATA_ID_LEN];
	time_t lasttime;
	float Minu_Cou;
	float Minu_Min;
	float Minu_Max;
	unsigned int Minu_times;

	float Hour_Cou;
	float Hour_Min;
	float Hour_Max;
	unsigned int Hour_times;

	float Day_Cou;
	float Day_Min;
	float Day_Max;
	unsigned int Day_times;
} hj212_node_t;

typedef struct hj212
{
	char ip[64];
	unsigned short port;
	unsigned char initok;
	unsigned char real_time_en;
	unsigned char min_time_en;
	unsigned char hour_time_en;
	unsigned char day_time_en;
	unsigned char day_report_flag;
	unsigned char hour_report_flag;
	unsigned char min_report_flag;
#ifdef HAVE_FF3920220314WHUI
	unsigned char five_min_report;
#endif
#ifdef HAVE_FF4020230313O48U
	unsigned char data_num;
	unsigned char datastore;
	unsigned char restoremsgflag;
#endif
	char MN[32];
	char PW[32];
	char ST[32];
	char DataTime_Min[48];
	char DataTime_Hour[48];
	char DataTime_Day[48];
	char devcode[7];
	int sockfd;
	int reporting_cycle;
	int MinInterval;
	int reporting_cycle_tmp;
	int reconnet_check_intv;
	char CstartTime[7];
	int Ctime;
	time_t start;
	time_t minstart;
	time_t hourstart;
	time_t daystart;
	int min_count;
	int OverTime;
	int ReCount;
	int nodecnt;
	int pkgsn;
	struct list_head node_list;

	int (*data_send)(int fd, unsigned char *buf, int len);
	int (*data_recv)(int fd, unsigned char *buf, int len);
} hj212_t;
typedef struct mdbs_slave_s
{
	unsigned char *Coilsbuf;
	unsigned char *Discbuf;
	unsigned char *Holdbuf;
	unsigned char *Inputbuf;

	unsigned short CoilsStartAddr;
	unsigned short DiscStartAddr;
	unsigned short HoldStartAddr;
	unsigned short InputStartAddr;

	char *mdbspointstab;
	pthread_mutex_t mutex;
} mdbs_slave_t;

typedef struct ct_s
{
#if defined(HAVE_SQLITE_HISTORY_DATA) || (HAVE_FF62511000835C60)
	sqlite3* db;
#endif
#ifdef HAVE_MQTT_ONENET
	int topo_get_flag;
	int topo_add_flag;
	int topo_delete_flag;
	int topo_login_flag;
	int topo_logout_flag;
	int pack_post_flag;
	int curr_flag;
	char curr_method[64];
	char curr_msg[MESSAGE_MAXLEN];
#endif
	unsigned char en;
	unsigned char idx;
	unsigned char proto;
	int sockfd;
	pthread_t TaskId;
	unsigned short port;
	char ip[64];
#ifdef HAVE_FF5920210715SR9K_FG100
	unsigned char reconncnt_flag;
	char tempbuf[1450];
	int tempbuf_len;
	struct sockaddr_in *srv_addr;
#endif
#ifdef HAVE_FF36202002147XF9
	int rpt_intv;
#endif
#ifdef HAVE_FF2020231017D4A6
	int regst_intv;
#endif
#if defined(HAVE_FG310) || defined(HAVE_FF1120221107APSU)
	int rpt_intv;
#ifdef HAVE_FF13202108201D1M
	int switch_sockfd;
	unsigned short switch_port;
#endif
#endif
#ifdef HAVE_FG100_FF2120210617X1RW
	struct list_head double_point_list;
#endif

#ifdef HAVE_FF2620220721BP5V
	int svrchn;
#endif
	unsigned char state;
	unsigned char iov1;
	unsigned char iov2;
#ifdef HAVE_FGD100_V1_1
	unsigned char iov3;
	unsigned char iov4;
	unsigned char iov5;
	unsigned char iov6;
	unsigned char iov7;
	unsigned char iov8;
	char adcv1[16];
	char adcv2[16];
	char adcv3[16];
	char adcv4[16];
	char adcv5[16];
	char adcv6[16];
	char adcv7[16];
	char adcv8[16];

#endif
	union
	{
		ct_tcp_trans_t tcp_trns;
		ct_mqtt_t mqtt_s;
		ct_ali_yun_t ali_s;
		ct_mdbstcp_t mdbstcp_s;
		ct_mdbsrtu_t mdbsrtu_s;
		ct_104_t p_104_s;
		ct_101_t p_101_s;
		ct_dnp3_t dnp3_s;
		ct_curl_t curl_s;
		hj212_t hj212;
		ct_bacnet_t bacnet;
		mdbs_slave_t mdbs_slave;

#ifdef HAVE_SW
		sl651_t sw;
#endif
	} pa;
} ct_t;

typedef struct mdbs_tcp_s
{
	unsigned char mdbsrtu_overtcp;
} mdbs_tcp_t;

typedef struct opcua_s
{
	struct list_head opc_data_list;
	unsigned char connectonetimes;
	unsigned char tmptype;
	unsigned char initok;
} opcua_t;

typedef struct numcmp_s
{
	unsigned char en;
	unsigned char plcrpt;
	unsigned char operation;
	char dataid[DATA_ID_LEN];
	char upper_limit[256];
	char lower_limit[DATA_ID_LEN];
	char upper_scale[DATA_ID_LEN];
	char lower_scale[DATA_ID_LEN];
#ifdef HAVE_FF3320220516WJ5Q
	char unit[DATA_ID_LEN];
	char true_mean[DATA_ID_LEN];
	char false_mean[DATA_ID_LEN];
#endif
} numcmp_t;

typedef struct alarm_s
{
	unsigned char en;

} alarm_t;

typedef struct edge_calc_s
{
	numcmp_t *numcmp;
	alarm_t *alarm;
} edge_calc_t;

typedef struct dnp3_data_node_s
{
	struct list_head data_node;
	char dataid[DATA_ID_LEN];
	char devaddr_str[32];
	unsigned int infoaddr;
	unsigned int nodeidx;
#ifdef HAVE_FF77300000086E5A_RELAY
	unsigned char databuf[64];
#else
	unsigned char databuf[8];
#endif
	unsigned char datalen;
	unsigned char iv;
	unsigned char datatype;
	unsigned char datacnt;
	unsigned char data_type;
	numcmp_t *numcmp;
#ifdef HAVE_FF77300000086E5A_RELAY
	char relay[24];
	char coef[24];
	unsigned char chn;
	char conditions[2];
	char conditions_val[12];
	char curval[24];
#endif
} dnp3_data_node_t;

#ifdef HAVE_FF6620231109EUWD
typedef struct pqmtc_second_datanode_s
{
	struct list_head node;

	int report_period;

	unsigned char devaddr_str[24];
	unsigned char startaddr[20];
	unsigned char portid[DATA_ID_LEN];
	unsigned char databuf[NODE_BUF_LEN];
	unsigned char datatype;
	unsigned char rdwr;
	unsigned char addrtype[16];
	unsigned int addridx;
	unsigned short cnt;
	unsigned char datalen;
	unsigned char change_report;
	unsigned char iv;

	numcmp_t *numcmp;
	numcmp_t *numcmp_w;
	edge_calc_t edgecalc;
	char ctime[24];
	void *pa;

} pqmtc_second_datanode_t;
#endif
typedef struct plc_data_node_s
{
	struct list_head node;
#ifdef HAVE_FF6251100081521B
	unsigned char devname[64];
	unsigned char sysid[64];
#elif HAVE_FF62536000162198_2
	unsigned char gwSn[64];
	unsigned char limit[64];
	int change;
	int count;
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK) 
    char groupID[32];
#elif HAVE_FF62535000239393_FG100
	char service_name[64];
#elif HAVE_FF625310004168A1_AKS
	char deviceID[64];
#endif
#ifdef HAVE_FF7220200404H394_F3X26Q_GW
	unsigned char gwSn[64];
	unsigned char limit[64];
	int change;
	int count;
	char change_flag;
	// char slave_off;
	// int acq_time;
	// char slave_off;
	// char deviceName[128];
#endif
#ifdef HAVE_FF6620231109EUWD
	int report_period;
#endif
#ifdef HAVE_MQTT_DAZK
	unsigned char acq_time[64];
#endif
#ifdef HAVE_IEC101_FF625110001890E0
	unsigned char func;
	int offline_flag;
#endif
	unsigned char devaddr_str[24];
	unsigned char startaddr[64];
	unsigned char portid[DATA_ID_LEN];
	unsigned char databuf[NODE_BUF_LEN];
	unsigned char datatype;
	unsigned char rdwr;
	unsigned char addrtype[16];
	unsigned int addridx;
	unsigned short cnt;
	unsigned char datalen;
	unsigned char change_report;
	unsigned char iv;

#ifdef HAVE_FF7120200623S31L
	unsigned char point[DATA_ID_LEN];
#endif
#ifdef HAVE_FF7920200214Z8DD
	int data_change_value;
#endif
#ifdef HAVE_FF91202111305171
	unsigned char devtyp;
	char devcode[64];
#endif
	unsigned char arlam_flag[32];
#ifdef HAVE_FF1220210311EDSU
	int change;
#elif HAVE_FF62536000162198_2
	char slave_off;
#endif
#ifdef HAVE_FF62536000187BD4
	int is_onecnt;
#endif
	numcmp_t *numcmp;
	numcmp_t *numcmp_w;
	edge_calc_t edgecalc;
	char ctime[24];
	void *pa;
#ifdef HAVE_FF2620220721BP5V
	char threshold_id[36];
	char threshold_value[36];
#endif
#ifdef HAVE_FF3620220217P3WK
	char bind_topic[20];
	char change_type[20];
	char change_value[20];
#endif
#if defined(HAVE_FF62544000694C6D)
	char IEDName[64];
	char CKType[64];
	char TRIG_TYPE[64];
#endif
#if defined(HAVE_FF2620201009IRML)
	unsigned char devicename[64];
#endif
#if defined(HAVE_FF722022052403YI) || defined(HAVE_FF3820230308VGNK)
	char module[64];
#endif
#if defined(HAVE_FF6253300011388E) || defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET) || defined(HAVE_FF62536000162198_2) || defined(HAVE_FF6251100081521B)
	int acq_time;
	char slave_off;
	char deviceName[128];
#endif
#ifdef HAVE_FF27202111292Y68
	char senser_pn[32];
	char senser_sn[32];
	char addr_type[32];
	char unit[32];
#endif
#if defined(HAVE_FF62564000194A7B) || defined(HAVE_FF9920230928Z1M9)
	char deviceid[64];
#endif
#if defined(HAVE_SW)
	swfactor_t sw;
#endif
#ifdef HAVE_FF2820220530I7RW
	int index;
	int alarm;
	int time_last;
	int intv;
#endif
#ifdef HAVE_FF7980000009287F
	int alarm;
	int byteoder;
#endif
#ifdef HAVE_FF62533000172974
	int byteoder;
#endif

#ifdef HAVE_FF91202208255M5D
	int index;
#endif
#ifdef HAVE_FF77300000086E5A_RELAY
	unsigned char relay_datatype;
	unsigned char rgstcnt;
	unsigned char offset;
	char curval[24];
#endif
#ifdef HAVE_SMTGW_ITERATION
	rule_engine_t *rule_engine;
	char *device_id;
#endif
#ifdef HAVE_FF62511000835C60
	char specialmode;
	char taskchn;
	char wellnum;
	unsigned char delimiter;
	unsigned char terminator;
#endif
#ifdef HAVE_FF9920221027C2KV
	char databuf_s[512];
#endif
#ifdef HAVE_FF5320220810A8M9
	char threshold[10];
	char threshold_condition[10];
	char cache_report[10];
#endif
#ifdef HAVE_FF9020230208426O
	char threshold[64];
	int threshold_condition;
	int	eventyp;
#endif
#ifdef HAVE_FF62544000359005
	char eqpId[128];
#endif
#ifdef	HAVE_FF62543000101CEC_F3x26Q
	time_t last_write_timenow;
	int last_write_bit;
	int write_cycle_value;
	unsigned char write_cycle[64];
#endif
// char *device_id;
#if defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN)
	char unit[24];
#endif
#ifdef HAVE_FF052023111658JO
	char snmp_oid[64];
	char ro_unity[64];
	char rw_unity[64];//cnt
	char rw_unity2[64];//snmp rw
	char snmp_port[32];
	char snmp_ip[64];
#endif

#ifdef HAVE_FF0120230811IDRX
	char type[20];
	char dev[20];
	// char back_dev[20];
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	unsigned char portid2[DATA_ID_LEN];
#endif
	time_t timestmp;

} plc_data_node_t;
#ifdef HAVE_ONENET_HY
typedef struct hy_onenet_data_node_s
{
	int sn;

	unsigned char imsi_funcid_str[DATA_ID_LEN];
	unsigned char imsi_funcid[DATA_ID_LEN];

	unsigned char imei_funcid_str[DATA_ID_LEN];
	unsigned char imei_funcid[DATA_ID_LEN];

	unsigned char lac_funcid_str[DATA_ID_LEN];
	unsigned char lac_funcid[DATA_ID_LEN];

	unsigned char cid_funcid_str[DATA_ID_LEN];
	unsigned char cid_funcid[DATA_ID_LEN];

	unsigned char solfver_funcid_str[DATA_ID_LEN];
	unsigned char solfver_funcid[DATA_ID_LEN];

	struct hy_onenet_data_node_s *next;
} hy_onenet_data_node_t;
#endif
#ifdef HAVE_MQTT_ONENET
time_t last_time_test;
#endif

typedef struct tcp_dev_node_s
{
	int fd;
	unsigned int last_connect_timer;
	char ip[64];
	unsigned short port;
	void *pa;
} tcp_dev_node_t;

typedef struct plc_dev_node_s
{
	struct list_head node;
	unsigned char devaddr[20];
	unsigned char devcode[20];
	unsigned char dev_tmp_stat;
	unsigned char dev_stat;
	unsigned char dev_stat_alarm[MAXCENTERNUM];
	char productId[48];
	char deviceId[48];
#ifdef HAVE_EXTERN_PLCLIB
	void *dev;
#endif
#ifdef HAVE_FF6620231109EUWD
	char devname[64];
	char sdev_id[48];
	char desdev_id[48];
#endif
	void *pa;
} plc_dev_node_t;

typedef struct data_change_s
{
	unsigned char send_flag;
	pthread_mutex_t mutex;
	unsigned char chn;
	int datalen;
	char *data;
	char *pubtopic;
	char devaddr[24];
#ifdef HAVE_FF3920230828PADJ
	int data_change_flag;
#endif
} data_change_t;

#ifdef HAVE_FF6620231109EUWD
typedef struct pqmtc_datanode_node_s
{
	int is_collect;
	char report_period[10];	 // s
	char collect_period[10]; // ms
	unsigned char command[15];
	unsigned long collect_time;
} pqmtc_datanode_node_t;
typedef struct plc_s plc_t;
typedef struct pqmtc_dev_node_s pqmtc_dev_node_t;
typedef struct pqmtc_dev_node_s
{
	int fd;
	unsigned short send_sn;
	unsigned short recv_sn;
	int devnum;
	char ip[32];
	char port[10];
	char devname[64];
	char sdev_id[32];
	char chn1dev_id[32];
	char chn2dev_id[32];

	pqmtc_datanode_node_t datanode[65];
	pqmtc_datanode_node_t second_datanode[65];
	time_t reconnet_timeout;
	time_t LinkStartTimeout;
	time_t LinkTesttimeout;
	time_t FullCallTimeout;
	time_t PowerCallTimeout;

	time_t TimesynTimeout;
	time_t LinkStartTimeoutT1;
	time_t LinkStartTimeoutT2;
	time_t LinkStartTimeoutT3;
	int timesyn_cycle;
	int fullcall_cycle;
	int retrns_cycle;
	int linktest_cycle;
	int electric_call_cycle;
	unsigned char power_call_confirm;
	unsigned char link_rqst_ok;
	unsigned char link_start_confirm;
	unsigned char full_call_confirm;
	unsigned char fullcallidx;
	unsigned char linkidx;
	unsigned char initok;
	unsigned char acqreason_length;
	unsigned char acqasduaddr_length;

	unsigned char acqinfoaddr_length;
	unsigned char link_test_timer;
	unsigned short acq_comm_app_addr;

	int (*connect_server)(char *svr, int port);
	void (*get_local_time)(st_time_t *timeTmp);
	int (*SendData)(int fd, unsigned char *buf, int len);
	int (*RecvData)(int fd, unsigned char *buf, int len);
	void (*ProcData)(pqmtc_dev_node_t *elm, unsigned char *buf, int len, int idx, plc_t *plc);
	void (*liblog)(const char *format, ...);
	void (*data_dump)(char *label, unsigned char *buf, int len);
} pqmtc_dev_node_t;
#endif

typedef struct plc_s
{
	struct list_head chn_node;
	unsigned char bindcenter;
	unsigned char optimization;
	unsigned char state;
	unsigned char uint16_width;
	unsigned char bittype;

	/*default byte order*/
	unsigned char int32_byte_order;
	unsigned char int16_byte_order;
	unsigned char int32_byte_order_write;
	unsigned char int16_byte_order_write;

	/*switch order*/
	unsigned char bit16_order_switch;
	unsigned char bit16_order_switch_d;
	unsigned char bit32_order_switch;
	unsigned char bit32_order_switch_d;
	unsigned char flt32_order_switch;
	unsigned char flt32_order_switch_d;
	unsigned char bit64_order_switch;
	unsigned char bit64_order_switch_d;
	unsigned char flt64_order_switch;
	unsigned char flt64_order_switch_d;
	unsigned char str_order_switch;
	unsigned char str_order_switch_d;
#ifdef HAVE_FF62544000694C6D
	unsigned char curve_order_switch;
#endif

	pthread_t TaskId;
	int chn;
	int manufacturer;
	int devtyp;
	int acq_intv;
	int readmax;
	int acqtimeout;
	unsigned short sn;
	unsigned int hispos[MAXCENTERNUM];

#ifdef HAVE_FF77300000086E5A_RELAY
	int svrmode;
	int listener;
#endif

#if defined(HAVE_FF1220210311EDSU) || defined(HAVE_FF62542000103358)
	int rep_mode;
#endif
	data_change_t data_change[MAXCENTERNUM];
	struct list_head plc_dev_list;
	struct list_head plc_data_list;
	struct list_head plc_cmd_list;
	struct list_head p101_dev_list;
	struct list_head history_node_list[MAXCENTERNUM];
#ifdef HAVE_FF2620220721BP5V
	struct list_head subdev_args_list;
#endif
#ifdef HAVE_FF62536000187BD4
	struct list_head serviceid_cfg_list;
#endif
#if defined(HAVE_FF722022052403YI) || defined(HAVE_FF3820230308VGNK)
	struct list_head module_list;
#endif
#ifdef HAVE_FF9920230928Z1M9
	struct list_head plc_devid_list;
#endif
	PARAM_INFO Adapter_param;
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET)
	char toponode;
    mqtt_subdev_s subdev[256];
#endif
#if	defined(HAVE_FF3620220217P3WK)
	char groupnode;
	mqtt_group_s group[256];
#endif
	void *pa;
	int (*plc_bit_type_match)(char *regtyp);

#ifdef HAVE_FF3920230828PADJ
	int data_change_flag;
	int finsh_change;
#endif
#ifdef HAVE_FF6620231109EUWD
	pqmtc_dev_node_t pqmtc_dev_node;
	struct list_head plc_second_data_list;
#endif
	struct list_head cmd_list;
	pthread_mutex_t cmd_list_mutex;

#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	struct list_head devname_list;
#endif

} plc_t;

#ifdef HAVE_FF62536000187BD4
typedef struct serviceid_cfg_s
{
	struct list_head node;
	int index;
	char service_id[128];
	char devaddr[128];
	char data_id[128];
} serviceid_cfg_t;
#endif

#ifdef HAVE_FF2620220721BP5V
typedef struct subdev_arg_s
{
	struct list_head node;
	int index;
	char addr[128];
	char product_id[128];
	char device_id[128];
} subdev_arg_t;
#endif

#define READMAX 204 // 128

typedef struct cmd_node_s
{
	struct list_head node;
	int blocksize;
	int address;
	int subaddr;
	int addressIndex;
	char addressType[16];
	char devaddr[16];
	char datatype;
	unsigned char *datablock;
	unsigned char iv;
	void *pa;
	char acqtime[8];
#ifdef HAVE_FF62511000835C60
	int taskchn;
#endif
}cmd_node_t;

typedef struct cmd_write_param_s
{
	unsigned char datatype;
	char devaddr[32];
	char addrtype[32];
	char indexid[12];
	char startaddr[24];
	char datanum[24];
	char portid[DATA_ID_LEN];
	char dataval[256];

} cmd_write_param_t;

typedef struct plc_fun_routine
{
	unsigned int plctype;
	// char plctype_str[32];
	char *plctype_str;
#ifdef HAVE_FF62511000835C60
	int (*plc_read)(plc_t *p, cmd_node_t *elm, int taskchn);
#else
	int (*plc_read)(plc_t *p, cmd_node_t *elm);
#endif
	int (*plc_write)(plc_t *p, cmd_write_param_t *wp);
	void (*plc_misc)(void *para);
} plc_fun_routine_t;

typedef struct node_s
{
	struct list_head data_node;
	char dataid[32];
	char devaddr_str[32];
	unsigned int infoaddr;
	unsigned short nodeidx;
#ifdef HAVE_FF77300000086E5A_RELAY
	unsigned char databuf[64];
#else
	unsigned char databuf[8];
#endif
	unsigned char datalen;
	unsigned char iv;
	unsigned char datatype;
	unsigned char datacnt;
	unsigned char data_type;
	numcmp_t *numcmp;
	void *next_node;
	void *pre_node ;
#ifdef HAVE_EDGE_CALC
	char id[32];
	char coef[24];
	char offset[24];
#elif HAVE_COEF_FF62535000873EBE
	char coef[24];
#elif HAVE_FF77300000086E5A_RELAY
	char relay[24];
	char coef[24];
	unsigned char chn;
	char conditions[2];
	char conditions_val[12];
	char curval[24];
#elif HAVE_FF7220210819X5ML
	unsigned char last_thr_points_val;
#endif
}node_t;

#ifdef HAVE_FF62511000835C60
time_t regisetr_time[50];
#endif
#ifdef HAVE_FF7820211207XN78
typedef struct mettler_s {
	int size;
	int chn[256];
	uint8_t deviceName[256][128];
	uint8_t suttle[256][16];
	uint8_t tare[256][16];
}mettler_t;
mettler_t mettler;
#endif

#ifdef HAVE_FF31202212028ET4
#define ETH_MAX 256
typedef struct mettler_s {
	int chn[ETH_MAX];
	struct mottemp_s
	{
	    int size;
		int rester;
		uint8_t name[ETH_MAX][128];
		uint8_t value[ETH_MAX][128];
	}mottemp_t;
	struct curr_s
	{
	    int size;
		int rester;
		uint8_t name[ETH_MAX][128];
		uint8_t value[ETH_MAX][128];
	}curr_t;
	struct tq_s
	{
	    int size;
		int rester;
		uint8_t name[ETH_MAX][128];
		uint8_t value[ETH_MAX][128];
	}tq_t;
	struct axis_s
	{
	    int size;
		int rester;
		uint8_t name[ETH_MAX][128];
		uint8_t value[ETH_MAX][128];
	}axis_t;
	struct pos_s
	{
	    int size;
		int rester;
		uint8_t name[ETH_MAX][128];
		uint8_t value[ETH_MAX][128];
	}pos_t;
	struct tool_s
	{
	    int size;
		int rester;
		uint8_t name[ETH_MAX][128];
		uint8_t value[ETH_MAX][128];
	}tool_t;
	struct base_s
	{
	    int size;
		int rester;
		uint8_t name[ETH_MAX][128];
		uint8_t value[ETH_MAX][128];
	}base_t;
}mettler_t;
mettler_t mettler[30];
#endif
#endif
