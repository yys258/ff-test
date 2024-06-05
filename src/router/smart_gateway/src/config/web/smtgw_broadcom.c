#ifdef WEBS
#include <webs.h>
#include <uemf.h>
#include <ej.h>
#else				/* !WEBS */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <httpd.h>
#include <errno.h>
#endif				/* WEBS */

#include <proto/ethernet.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>
#include <sys/klog.h>
#include <sys/wait.h>
#include <cyutils.h>
#include <support.h>
#include <cy_conf.h>
// #ifdef EZC_SUPPORT
#include <ezc.h>
// #endif
#include <broadcom.h>
#include <wlutils.h>
#include <netdb.h>
#include <utils.h>
#include <dlfcn.h>

enum {
	NOTHING,
	REBOOT,
	RESTART,
	SERVICE_RESTART,
	SYS_RESTART,
	REFRESH,
};

static struct gozila_action smtgw_gozila_actions[] = {
    {"datasvr","centercfg_save","",0,REFRESH,"centercfg_save_v25"},
    {"datasvr","datasvr_intsel_change","",0,REFRESH,"datasvr_intsel_change"},
    {"datasvr","partial_save","",0,REFRESH,"partial_save"},
    {"datasvr","datasvr_change","",0,REFRESH,"datasvr_intsel_change"},
    {"datasvr", "factor_chn_change", "", 0, REFRESH, "factor_chn_change"},
    {"datasvr", "mqtt_topic_add", "", 0, REFRESH, "mqtt_topic_add"},
    {"datasvr", "mqtt_topic_del", "", 0, REFRESH, "mqtt_topic_del"},
    {"collsvr", "devices_save_v25", "", 0, REFRESH, "devices_save_v25"},
    {"collsvr","intsel_change","",0,REFRESH,"intsel_change"},
    {"collsvr","partial_save","",0,REFRESH,"partial_save"},
    {"collsvr","add_cmd","",0,REFRESH,"add_cmds"},
#ifdef HAVE_FF62511000835C60
	{"datasvr","task_change","",0,REFRESH,"task_intsel_change"},
#endif
    {"collsvr","del_cmd","",0,REFRESH,"del_cmds"},

    {"collsvr","add_mut","",0,REFRESH,"add_muts"},

    {"collsvr","save_cmd","",0,REFRESH,"save_cmds"},

    {"collsvr","add_dlt645","",0,REFRESH,"add_dlt645"},
    {"collsvr","save_dlt645","",0,REFRESH,"save_dlt645"},
    {"collsvr","del_dlt645","",0,REFRESH,"del_dlt645"},
    {"collsvr","add_dlt645_mut","",0,REFRESH,"add_dlt645_mut"},

    {"collsvr","add_plc_tcp_dev","",0,REFRESH,"add_plc_tcp_dev"},
    {"collsvr","del_plc_tcp_dev","",0,REFRESH,"del_plc_tcp_dev"},
    {"collsvr","save_plc_tcp_dev","",0,REFRESH,"save_plc_tcp_dev"},


    {"collsvr","save_plc_cmd","",0,REFRESH,"save_plc_cmd"},
    {"collsvr","del_plc_cmd","",0,REFRESH,"del_plc_cmd"},
    {"collsvr","add_plc_cmds","",0,REFRESH,"add_plc_cmds"},
    {"collsvr","add_int","",0,REFRESH,"add_int"},
    {"collsvr","del_int","",0,REFRESH,"del_int"},
    {"collsvr","save_mbus_cmd","",0,REFRESH,"save_mbus_cmd"},
    {"collsvr","add_mbus_mut","",0,REFRESH,"add_mbus_mut"},
    {"collsvr","del_mbus_cmd","",0,REFRESH,"del_mbus_cmd"},
    {"collsvr","add_mbus_cmd","",0,REFRESH,"add_mbus_cmd"},

    {"collsvr","add_invance_mdbs_tcp_dev","",0,REFRESH,"add_invance_mdbs_tcp_dev"},
    {"collsvr","del_invance_mdbs_tcp_dev","",0,REFRESH,"del_invance_mdbs_tcp_dev"},
    {"collsvr","save_invance_mdbs_tcp_dev","",0,REFRESH,"save_invance_mdbs_tcp_dev"},

    {"collsvr","add_invance_mut","",0,REFRESH,"add_invance_mut"},
    {"collsvr","del_invance_cmd","",0,REFRESH,"del_invance_cmd"},
    {"collsvr","add_invance_cmd","",0,REFRESH,"add_invance_cmd"},
    {"collsvr","save_invance_cmd","",0,REFRESH,"save_invance_cmd"},

    {"collsvr","opc_ua_data_create","",0,REFRESH,"opc_ua_data_create"},
    {"collsvr","bacnet_scan","",0,REFRESH,"bacnet_scan"},
    {"collsvr","front_page","",0,REFRESH,"front_page"},
    {"collsvr","next_page","",0,REFRESH,"next_page"},
    {"collsvr","jmp_page","",0,REFRESH,"jmp_page"},
    {"alarmsetting_v25","add_alarm_threshold","",0,REFRESH,"add_sms_alarm_threshold"},
    {"alarmsetting_v25","del_alarm_threshold","",0,REFRESH,"del_sms_alarm_threshold"},
    {"alarmsetting_v25","save_alarm_threshold","",0,REFRESH,"save_sms_alarm_threshold"},
    {"opc_ua_cli_v25","save_opc_ua_cli","",0,REFRESH,"save_opc_ua_cli"},
    {"opc_ua_cli_v25","save_opc_ua_cli_dev","",0,REFRESH,"save_opc_ua_cli_dev"},
    {"numcompt_v25","add_ncpcmd","",0,REFRESH,"add_ncpcmd"},
    {"numcompt_v25","del_ncpcmd","",0,REFRESH,"del_ncpcmd"},
    {"numcompt_v25","save_ncpcmd","",0,REFRESH,"save_ncpcmd"},
    {"numcompt_v25","front_page","",0,REFRESH,"front_page_ncp"},
    {"numcompt_v25","next_page","",0,REFRESH,"next_page_ncp"},
    {"numcompt_v25","jmp_page","",0,REFRESH,"jmp_page_ncp"},
    {"numcompt_v25","add_ncpcmd_write","",0,REFRESH,"add_ncpcmd_write"},
    {"numcompt_v25","del_ncpcmd_write","",0,REFRESH,"del_ncpcmd_write"},
    {"numcompt_v25","save_ncpcmd_write","",0,REFRESH,"save_ncpcmd_write"},
    {"numcompt_v25","front_page_write","",0,REFRESH,"front_page_ncp_write"},
    {"numcompt_v25","next_page_write","",0,REFRESH,"next_page_ncp_write"},
    {"numcompt_v25","jmp_page_write","",0,REFRESH,"jmp_page_ncp_write"},
    {"numcmp_v25","save_numcmp_dataid","",0,REFRESH,"save_numcmp_dataid"},
    {"numcmp_v25","save_numcmp","",0,REFRESH,"save_numcmp"},
    {"numcmp_v25_write","save_numcmp_dataid","",0,REFRESH,"save_numcmp_dataid_write"},
    {"numcmp_v25_write","save_numcmp","",0,REFRESH,"save_numcmp_write"},
    {"edgecalc","save_numcmp","",0,REFRESH,"save_data_numcmp_attr"},
 #ifdef HAVE_SW
    {"factor_chn","protocol_chn_change","",0,REFRESH,"protocol_chn_change"},
    {"factor_chn","factor_chn_change","",0,REFRESH,"factor_chn_change"},
    {"swedgecalc","save_numcmp","",0,REFRESH,"sw_save_data_numcmp_attr"},
    {"swedgecalc","save_numcmp_dataid","",0,REFRESH,"sw_save_numcmp_index"},
    {"factorval","front_page","",0,REFRESH,"front_page_factor_stat"},
    {"factorval","next_page","",0,REFRESH,"next_page_factor_stat"},
    {"factorval","jmp_page","",0,REFRESH,"jmp_page_factor_stat"},
 #endif
#ifdef HAVE_SWITCH_SET_FUNC
    {"switch_setting_v25","switch_setting_save","",0,REFRESH,"switch_setting_save"},
#endif
#ifdef HAVE_ZM100
    {"zm100","zm100_save","",0,REFRESH,"zm100_save"},
    {"zm100","zm100_intsel_change","",0,REFRESH,"zm100_intsel_change"},
    {"zm100","sofltware_reset","",0,REFRESH,"sofltware_reset"},
    {"zm100","applay_changes","",0,REFRESH,"applay_changes"},
    {"zm100","zm100_write","",0,REFRESH,"zm100_write"},
    {"zm100","zm100_restore_defaults","",0,REFRESH,"zm100_restore_defaults"},
    {"zm100","custom_defaults","",0,REFRESH,"custom_defaults"},
    {"zm100","clear_custom_defaults","",0,REFRESH,"clear_custom_defaults"},
    {"zm100","restore_factory_defaults","",0,REFRESH,"restore_factory_defaults"},
    {"zm100","bootloader_version","",0,REFRESH,"bootloader_version"},
    {"zm100","bootloader_invoke","",0,REFRESH,"bootloader_invoke"},
    {"zm100","force_sample","",0,REFRESH,"force_sample"},
    {"zm100","exit_cmd_mode","",0,REFRESH,"exit_cmd_mode"},
    {"zm100","sleep_immediately","",0,REFRESH,"sleep_immediately"},
    {"zm100","active_scan","",0,REFRESH,"active_scan"},
    {"zm100","read_all","",0,REFRESH,"read_all"},
    {"zm100","zm100_read_default","",0,REFRESH,"zm100_read_default"},
#endif
#if 0
    {"smtgw","centercfg_save","",0,REFRESH,"centercfg_save"},
    {"smtgw","intsel_change","",0,REFRESH,"intsel_change"},
    {"smtgw","partial_save","",0,REFRESH,"partial_save"},
    {"smtgw","add_cmd","",0,REFRESH,"add_cmds"},
    {"smtgw","add_s7_200_cmd","",0,REFRESH,"add_s7_200_cmd"},
    {"smtgw","add_s7_300_cmd","",0,REFRESH,"add_s7_300_cmd"},
    {"smtgw","add_s7_200_tcp","",0,REFRESH,"add_s7_200_tcp"},
    {"smtgw","del_cmd","",0,REFRESH,"del_cmds"},
    {"smtgw","del_s7_200_cmd","",0,REFRESH,"del_s7_200_cmd"},
    {"smtgw","del_s7_200_tcp","",0,REFRESH,"del_s7_200_tcp"},
    {"smtgw","del_s7_300_cmd","",0,REFRESH,"del_s7_300_cmd"},
    {"smtgw","add_mut","",0,REFRESH,"add_muts"},
    {"smtgw","add_s7_200_mut","",0,REFRESH,"add_s7_200_mut"},
    {"smtgw","add_s7_200_tcp_mut","",0,REFRESH,"add_s7_200_tcp_mut"},
    {"smtgw","add_s7_300_mut","",0,REFRESH,"add_s7_300_mut"},
    {"smtgw","save_cmd","",0,REFRESH,"save_cmds"},
    {"smtgw","add_mdbs_tcp_dev","",0,REFRESH,"add_mdbs_tcp_dev"},
    {"smtgw","del_mdbs_tcp_dev","",0,REFRESH,"del_mdbs_tcp_dev"},
    {"smtgw","save_mdbs_tcp_dev","",0,REFRESH,"save_mdbs_tcp_dev"},
    {"smtgw","save_s7_200_cmd","",0,REFRESH,"save_s7_200_cmd"},
    {"smtgw","save_s7_200_tcp","",0,REFRESH,"save_s7_200_tcp"},
    {"smtgw","save_s7_300_cmd","",0,REFRESH,"save_s7_300_cmd"},
    {"smtgw","add_s7_200_tcp_dev","",0,REFRESH,"add_s7_200_tcp_dev"},
    {"smtgw","del_s7_200_tcp_dev","",0,REFRESH,"del_s7_200_tcp_dev"},
    {"smtgw","save_s7_200_tcp_dev","",0,REFRESH,"save_s7_200_tcp_dev"},
    {"smtgw","add_s7_300_tcp_dev","",0,REFRESH,"add_s7_300_tcp_dev"},
    {"smtgw","del_s7_300_tcp_dev","",0,REFRESH,"del_s7_300_tcp_dev"},
    {"smtgw","save_s7_300_tcp_dev","",0,REFRESH,"save_s7_300_tcp_dev"},
    {"smtgw","save_fx1s_cmd","",0,REFRESH,"save_fx1s_cmd"},
    {"smtgw","add_fx1s_mut","",0,REFRESH,"add_fx1s_mut"},
    {"smtgw","del_fx1s_cmd","",0,REFRESH,"del_fx1s_cmd"},
    {"smtgw","add_fx1s_cmd","",0,REFRESH,"add_fx1s_cmd"},
    {"smtgw","save_ls_cmd","",0,REFRESH,"save_ls_cmd"},
    {"smtgw","add_ls_mut","",0,REFRESH,"add_ls_mut"},
    {"smtgw","del_ls_cmd","",0,REFRESH,"del_ls_cmd"},
    {"smtgw","add_ls_cmd","",0,REFRESH,"add_ls_cmd"},
    {"smtgw","save_iec_104","",0,REFRESH,"save_iec_104"},
    {"smtgw","add_iec_104","",0,REFRESH,"add_iec_104"},
    {"smtgw","del_iec_104","",0,REFRESH,"del_iec_104"},
    {"smtgw","add_iec_104_mut","",0,REFRESH,"add_iec_104_mut"},
    {"smtgw","add_iec104_dev","",0,REFRESH,"add_iec104_dev"},
    {"smtgw","del_iec104_dev","",0,REFRESH,"del_iec104_dev"},
    {"smtgw","save_iec104_dev","",0,REFRESH,"save_iec104_dev"},
    {"smtgw","add_dlt645","",0,REFRESH,"add_dlt645"},
    {"smtgw","save_dlt645","",0,REFRESH,"save_dlt645"},
    {"smtgw","del_dlt645","",0,REFRESH,"del_dlt645"},
    {"smtgw","add_dlt645_mut","",0,REFRESH,"add_dlt645_mut"},
    {"smtgw","add_addr_dnp3_ctrl", "", 0, REFRESH, "add_addr_dnp3_ctrl"},
    {"smtgw","del_addr_dnp3_ctrl", "", 0, REFRESH, "del_addr_dnp3_ctrl"},
    {"smtgw","save_addr_dnp3_ctrl", "", 0, REFRESH, "save_addr_dnp3_ctrl"},
    {"smtgw","add_plc_tcp_dev","",0,REFRESH,"add_plc_tcp_dev"},
    {"smtgw","del_plc_tcp_dev","",0,REFRESH,"del_plc_tcp_dev"},
    {"smtgw","save_plc_tcp_dev","",0,REFRESH,"save_plc_tcp_dev"},
    {"smtgw","save_tm200_cmd","",0,REFRESH,"save_tm200_cmd"},
    {"smtgw","add_tm200_mut","",0,REFRESH,"add_tm200_mut"},
    {"smtgw","del_tm200_cmd","",0,REFRESH,"del_tm200_cmd"},
    {"smtgw","add_tm200_cmd","",0,REFRESH,"add_tm200_cmd"},
    {"smtgw","add_int","",0,REFRESH,"add_int"},
    {"smtgw","del_int","",0,REFRESH,"del_int"},
    {"smtgw","save_mbus_cmd","",0,REFRESH,"save_mbus_cmd"},
    {"smtgw","add_mbus_mut","",0,REFRESH,"add_mbus_mut"},
    {"smtgw","del_mbus_cmd","",0,REFRESH,"del_mbus_cmd"},
    {"smtgw","add_mbus_cmd","",0,REFRESH,"add_mbus_cmd"},

    {"smtgw","oneclickclear","",0,REFRESH,"oneclickclear"},

#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET)
    {"smtgw","add_subdev","",0,REFRESH,"add_subdev_param"},
    {"smtgw","del_subdev","",0,REFRESH,"del_subdev_param"},
    {"smtgw","save_subdev","",0,REFRESH,"save_subdev_param"},
#endif
#ifdef HAVE_FF6251100140476E
    {"smtgw","add_custom_param","",0,REFRESH,"add_custom_param"},
    {"smtgw","save_custom_param","",0,REFRESH,"save_custom_param"},
    {"smtgw","del_custom_param","",0,REFRESH,"del_custom_param"},
#endif
#ifdef HAVE_MDBS_SMS
    {"smtgw","add_alarm_threshold","",0,REFRESH,"add_sms_alarm_threshold"},
    {"smtgw","del_alarm_threshold","",0,REFRESH,"del_sms_alarm_threshold"},
    {"smtgw","save_alarm_threshold","",0,REFRESH,"save_sms_alarm_threshold"},
#endif
#endif
    //#if defined(HAVE_FF_MQTT)||defined(HAVE_AK_MQTT)
    {"alarmsetting","add_alarm_threshold","",0,REFRESH,"add_sms_alarm_threshold"},
    {"alarmsetting","del_alarm_threshold","",0,REFRESH,"del_sms_alarm_threshold"},
    {"alarmsetting","save_alarm_threshold","",0,REFRESH,"save_sms_alarm_threshold"},
    //#endif
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET) || defined(HAVE_FF2620220721BP5V) || defined(HAVE_FF9120200214W6ER)
    {"advsetting_v25", "add_subdev", "", 0, REFRESH, "add_subdev_param"},
    {"advsetting_v25", "del_subdev", "", 0, REFRESH, "del_subdev_param"},
    {"advsetting_v25", "save_subdev", "", 0, REFRESH, "save_subdev_param"},
    {"advsetting_v25", "add_devparam", "", 0, REFRESH, "add_dev_param"},
    {"advsetting_v25", "del_devparam", "", 0, REFRESH, "del_dev_param"},
    {"advsetting_v25", "save_devparam", "", 0, REFRESH, "save_dev_param"},
#endif
    {"opc_ua_cli","save_opc_ua_cli","",0,REFRESH,"save_opc_ua_cli"},
    {"opc_ua_cli","save_opc_ua_cli_dev","",0,REFRESH,"save_opc_ua_cli_dev"},
    {"smtgw","opc_ua_data_create","",0,REFRESH,"opc_ua_data_create"},
    {"smtgw","save_invance_cmd","",0,REFRESH,"save_invance_cmd"},
    {"smtgw","add_invance_mut","",0,REFRESH,"add_invance_mut"},
    {"smtgw","del_invance_cmd","",0,REFRESH,"del_invance_cmd"},
    {"smtgw","add_invance_cmd","",0,REFRESH,"add_invance_cmd"},
    {"smtgw","add_invance_mdbs_tcp_dev","",0,REFRESH,"add_invance_mdbs_tcp_dev"},
    {"smtgw","del_invance_mdbs_tcp_dev","",0,REFRESH,"del_invance_mdbs_tcp_dev"},
    {"smtgw","save_invance_mdbs_tcp_dev","",0,REFRESH,"save_invance_mdbs_tcp_dev"},
    {"smtgw","front_page","",0,REFRESH,"front_page"},
    {"smtgw","next_page","",0,REFRESH,"next_page"},
    {"smtgw","jmp_page","",0,REFRESH,"jmp_page"},
    {"batinc","savedata_inc","",0,REFRESH,"savedata_inc"},
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET)
    {"batinc","savesubdev_inc","",0,REFRESH,"savedata_inc"},
    {"smtgw_subdev_status_v25","subdev_datasvr_intsel_change","",0,REFRESH,"subdev_datasvr_intsel_change"},
#endif
    {"iec104_points_v25","quickadd","",0,REFRESH,"quickadd"},
    {"iec104_points_v25","save_points","",0,REFRESH,"save_points"},
    {"iec104_points_v25","add_points","",0,REFRESH,"add_points"},
    {"iec104_points_v25","del_points","",0,REFRESH,"del_points"},
    {"iec104_points_v25","add_downpoints","",0,REFRESH,"add_downpoints"},
    {"iec104_points_v25","del_downpoints","",0,REFRESH,"del_downpoints"},
    {"iec104_points_v25","save_downpoints","",0,REFRESH,"save_downpoints"},
    {"iec104_points_v25","front_page","",0,REFRESH,"front_page_pointstab"},
    {"iec104_points_v25","next_page","",0,REFRESH,"next_page_pointstab"},
    {"iec104_points_v25","jmp_page","",0,REFRESH,"jmp_page_pointstab"},
    {"iec104_points_v25","add_calc","",0,REFRESH,"add_calc"},
    {"iec104_points_v25","del_calc","",0,REFRESH,"del_calc"},
    {"iec104_points_v25","save_calc","",0,REFRESH,"save_calc"},
#ifdef HAVE_DATA_PAGING
    {"smtgw_data_status","front_page","",0,REFRESH,"front_page_datastat"},
    {"smtgw_data_status","next_page","",0,REFRESH,"next_page_datastat"},
    {"smtgw_data_status","jmp_page","",0,REFRESH,"jmp_page_datastat"},
    {"smtgw_data_status_v25","front_page","",0,REFRESH,"front_page_datastat"},
    {"smtgw_data_status_v25","next_page","",0,REFRESH,"next_page_datastat"},
    {"smtgw_data_status_v25","jmp_page","",0,REFRESH,"jmp_page_datastat"},
#endif
#ifdef HAVE_FF31202212028ET4
	{"FF31202212028ET4_opcua_data_status","FF31202212028ET4_front_page","",0,REFRESH,"FF31202212028ET4_front_page_datastat"},
    {"FF31202212028ET4_opcua_data_status","FF31202212028ET4_next_page","",0,REFRESH,"FF31202212028ET4_next_page_datastat"},
    {"FF31202212028ET4_opcua_data_status","FF31202212028ET4_jmp_page","",0,REFRESH,"FF31202212028ET4_jmp_page_datastat"},
#endif
#if defined (HAVE_FF2820220530I7RW)||defined(HAVE_FF7980000009287F)
   {"alarm","save_alarm_config","",0,REFRESH,"save_alarm_config"},
   {"sms_act_cmd","sms_act_save","",0,REFRESH,"sms_act_save"},
#endif
#ifdef HAVE_FF91202208255M5D
   {"edit","save_edit_config","",0,REFRESH,"save_edit_config"},
#endif
#ifdef HAVE_FF7980000009287F
   {"smstest","sms_test_send","",0,REFRESH,"sms_test_send"},
#endif
#ifdef HAVE_FF77300000086E5A_RELAY
    {"numcmp_104", "save_numcmp", "", 0, REFRESH, "save_numcmp_104"},
#endif
};

struct gozila_action *handle_gozila_action_smtgw(char *name, char *type)
{
	struct gozila_action *v;

	if (!name || !type)
		return NULL;
	for (v = smtgw_gozila_actions;
	     v < &smtgw_gozila_actions[STRUCT_LEN(smtgw_gozila_actions)]; v++) {
		if (!strcmp(v->name, name) && !strcmp(v->type, type)) {
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
			return v;
		}
	}
	return NULL;
}
