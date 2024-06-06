
#include <wlutils.h>
#include <bcmparams.h>
#include <dirent.h>
#include <netdb.h>
#include <utils.h>
#include <wlutils.h>
#include <bcmnvram.h>
#include <moduletype.h>
#include "httpd.h"

#include "../../center_pro.h"

#ifdef HAVE_DATA_PAGING
#define MAXNUM (atoi(nvram_default_get("maxnum", "50")))
#else
#define MAXNUM (atoi(nvram_default_get("maxnum", "100")))
#endif

#define  TAB_SIZE(a)		(sizeof((a))/sizeof((a[0])))

#define MAXLEN 240000

#define CMD_ADD 0
#define CMD_DEL 1
#define CMD_SAVE 2

#define DATA_ID_LEN 128

#define MAXCHN 255
#define CENTERCNT MAXCENTERNUM

typedef struct gw_nvram_param {
	unsigned char name[128];
	unsigned char cnt;
}gw_nvram_param_t;

typedef struct numcmp_pa_s {
	char nmp_en[2];
	char dataid[DATA_ID_LEN];
	char operation_type[2];
	char upper_limit[32];
	char lower_limit[32];
	char scale_upper[32];
	char scale_lower[32];
	char gain[32];
	char offset[32];
	char custom[128];
}numcmp_pa_t;

typedef struct bacnet_tab_s{
	int bi;
	int bo;
	int bv;
	int ai;
	int ao;
	int av;
	int mi;
	int mo;
	int mv;
	char rgsttype[16];
}bacnet_tab_t;

typedef struct points_tb_t{
	int di;
	int dop;
	int ai_16bit;
	int ai_32bit;
	int ai_flt;
	int ao_16bit;
	int ao_32bit;
	int ao_flt;
	bacnet_tab_t bac;
#ifdef HAVE_FF5620211129SI74
	char devaddr[32];
#endif
#ifdef HAVE_ZM100_V2
	char devaddr[32];
	char chnnum[12];
#endif
#ifdef HAVE_FF77300000086E5A_RELAY
	char addr[32];
	char relay[12];
	unsigned char chn;
#endif
	
}
points_tb_addr_t;

typedef struct mdbs_param_s
{
#ifdef HAVE_FF2620220721BP5V
	char threshold_id[64];
	char threshold_value[64];
#endif
#ifdef HAVE_FF6251100081521B
	char devname[64];
	char sysid[64];
#elif HAVE_FF62536000162198_2
	char gwSn[64];
	char limit[32];
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF3620220217P3WK)
    char groupID[32];
#elif HAVE_FF625310004168A1_AKS
	char deviceID[64];
#endif
#if defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)
	char devicename[64];
#endif
	char devaddr[32];
	char func[10];
	char startaddr[20];
	char cnt[10];

#ifdef HAVE_FF6253300011388E
	char rdwr[10];
#endif

#ifdef HAVE_FF04202002146LS0
	char dataname[32];
	char dataunit[10];
#endif
	char datatype[10];
	char portid[DATA_ID_LEN];
#if defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	char unit[10];
#endif
#ifdef HAVE_FF5320220810A8M9
	char threshold[10];
	char threshold_condition[10];
#endif
#ifdef HAVE_FF9020230208426O
	char threshold[64];
	char threshold_condition[64];
	char eventyp[10];
#endif
#ifdef HAVE_FF3620220217P3WK
	char threshold[64];
	char threshold_condition[64];
	char reporttopic[128];
#endif
#ifdef HAVE_FF0120230811IDRX
	char type[20];
	char dev[20];
	char back_dev[20];
#endif
#ifdef HAVE_FF62544000359005
	char eqpId[128];
#endif
}
mdbs_param_t;


void do_iec104_pointstab_cfg_post(char *url, webs_t wp, int len, char *boundary);
void do_smtgw_batinc_post(char *url, webs_t wp, int len, char *boundary);
void do_smtgw_batinc_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query);
void do_ncp_batinc_post(char *url, webs_t wp, int len, char *boundary);
void do_ncp_batinc_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query);
void do_smtgw_advsetting_post(char *url, webs_t wp, int len, char *boundary);
void do_smtgw_advsetting_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query);
void smtgw_cmd_points_out(struct mime_handler *handler, char *path, webs_t wp, char *query);
void smtgw_iec104_points_out(struct mime_handler *handler, char *path, webs_t wp, char *query);
void smtgw_numerical_computation_out(struct mime_handler *handler, char *path, webs_t wp, char *query);
void smtgw_history_data_out(struct mime_handler *handler, char *path, webs_t wp, char *query);
void do_numcmpt_import_post(char *url, webs_t wp, int len, char *boundary);
void do_smtgw_write_post(char *url, webs_t wp, int len, char *boundary);
void do_smtgw_write_cgi(struct mime_handler * handler, char * path, webs_t wp, char * query);
void do_plc_write_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query);
void do_mqtt_ca_update_post(char *url, webs_t wp, int len, char *boundary);
void do_smtgw_ca_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query);
void do_opc_ca_update_post(char *url, webs_t wp, int len, char *boundary);
void do_opc_ca_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query);
void do_smtgw_points_cfg_post(char *url, webs_t wp, int len, char *boundary);
void do_smtgw_points_cfg_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query);
void do_data_points_import_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query);
void do_plc_write_post(char *url, webs_t wp, int len, char *boundary);
void smtgw_nvram_config_data_out(struct mime_handler *handler, char *path, webs_t wp, char *query);
void smtgw_config_file_in(char *url, webs_t wp, int len, char *boundary);
void smtgw_config_file_import_cgi(struct mime_handler *handler, char *path, webs_t wp, char *query);
#ifdef HAVE_ZM100
void do_controls_request_post(char *url, webs_t wp, int len, char *boundary);
void do_controls_request_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query);
#endif
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET)
void do_subdev_batinc_post(char *url, webs_t wp, int len, char *boundary);
void do_subdev_batinc_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query);
#endif

