#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdio.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include <pthread.h>

#include "common.h"

#define PLC_START 0
#define PLC_RESTART 1

void smtgw_misc_env_hander(time_t timenow)
{
	common_gpio_status_check_v25();
	smtgw_update_log_level();
#ifdef HAVE_FF62533000172974
	FF62533000172974_Svr_Check(timenow);
#endif
#ifndef HAVE_SMTGW_V26
	get_gpio_stat_v25();
#endif

#ifdef HAVE_FGD100_V1_1_MODBUS
	get_fgd100_io_stat_v25();
	get_fgd100_adc_stat_v25();
#endif

#ifdef HAVE_ZM100
	if (nvram_match("zm100_upgrade", "1"))
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "zm100_upgrade exit!!!");
		smtgw_set_time();
		exit(0);
	}
#endif
}

void smtgw_help(int argc, char *argv[])
{
#ifdef HAVE_BACNET
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"argv[0]=%s\n", argv[0]);
	if(strstr(argv[0],"bacrpm")) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"start bacnet rpm'''\n");
		bacrpm_main(argc, argv);
		exit(0);
	}
	else if(strstr(argv[0],"bacwi")) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"start bacnet whois'''\n");
		bacwi_main(argc, argv);
		exit(0);
	}
	else if(strstr(argv[0],"bacwp")) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"start bacrp\n");
		bacwp_main(argc, argv);
		exit(0);
	}
#endif
#ifdef HAVE_FF7980000009287F
	FF7980000009287F_help(argc, argv);
#endif
#ifdef HAVE_FF1220210121KN7Q
	FF1220210121KN7Q_help(argc, argv);
#endif
#ifdef HAVE_GEN_YUN_V4
	genyun_v4_help(argc, argv);
#endif
#ifdef HAVE_MQTT_DEMO
	mqtt_client_help(argc, argv);
#endif
#ifdef HAVE_FF62511000187C5F
	FF62511000187C5F_help(argc, argv);
#endif

	if(argc>=2) {

		if(!strcmp(argv[1],"create")) {
			opc_ua_plc_web_proc();
		}
		else if(!strcmp(argv[1],"nvram_show")){
			int chn = 0;
			if(argv[2]!=NULL)
				chn =atoi(argv[2]);
			smtgw_nvram_param_operator(0, chn);
		}else if(!strcmp(argv[1],"nvram_default")){
			int chn = 0;
			if(argv[2]!=NULL)
			 chn =atoi(argv[2]);
			smtgw_nvram_param_operator(1, chn);
		}
		else if(!strcmp(argv[1],"nvram_value_get")){
			int chn = 0;
			if(argv[2]!=NULL)
			 chn =atoi(argv[2]);
			smtgw_nvram_param_operator(2, chn);
		}
		else if(!strcmp(argv[1],"datashow")||!strcmp(argv[1],"-ds")) {
			nvram_set("showcurdata","1");
			while(nvram_match("showcurdata","1")) {
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"wait ....\n");
				usleep(50000);
			}
			system("cat datalist.txt");
		}
		else if(!strcmp(argv[1],"-hs")) {
			nvram_set("showhisdata","1");
			while(nvram_match("showhisdata","1")) {
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"wait ....\n");
				usleep(50000);
			}
			system("cat /tmp/root/his.txt");
		}
		else if(!strcmp(argv[1],"loglevel_set")) {
			if(argv[2]) {
				nvram_set("smtgw_debug", argv[2]);
			}else {
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"loglevel_set fmt err!!!, see smtgw -h\n");
			}
		}
#ifdef HAVE_ZM100
		else if(!strcmp(argv[1],"zm100_upgrade")) {
			if(argv[2]) {
				zm100_firmware_upgrade(argv[2]);
			}else {
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"zm100_upgrade fmt err!!!, see smtgw -h\n");
			}
		}
#endif
		else if(!strcmp(argv[1],"help")||!strcmp(argv[1],"-h")) {
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nvram set disable_mqtt_hrt=1,disable mqtt heart beat\n\n");
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"create:create opc_ua configure\n\n");
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"datashow:show plc data status\n\n");
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nvram_show [channel]:display plc configure\n\n");
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nvram_default [channel]:reset plc default configure\n\n");
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"loglevel_set [0:close, 1:debug, 2:normal,3:warn, 4:error],ej:smtgw loglevel_set 1\n\n");
#ifdef HAVE_ZM100
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"smtgw zm100_upgrade xxx.gbl\n\n");
#endif
		}
		else if(!strcmp(argv[1],"serial_test"))  {
			serial_test_start(argv[2], argv[3]);
		}

		exit(0);
	}
}

void smtgw_init()
{
	char cmd[128]="";

	sprintf(cmd, "mkdir -p %s;mkdir -p %s", TF_DIR, TF_DIR_BAK);
	system(cmd);

	memset(cmd, 0, sizeof(cmd));
	sprintf(cmd, "echo %s > /proc/sys/kernel/printk", "1 1 1 1");
	system(cmd);

	nvram_unset("centerstat");
	nvram_unset("smtgw_check_status");
	nvram_unset("batch_setup");
	
	nvram_unset("connstat1");
	nvram_unset("connstat2");
	nvram_unset("connstat3");
	nvram_unset("connstat4");
	nvram_unset("connstat5");
	smtgw_set_mqtt_time();
	smtgw_set_time();

	smtgw_set_log_level(atoi(nvram_default_get("smtgw_debug","2")));//SET LOG LEVEL NORMAL
}

void smtgw_event_monitor()
{
	time_t timenow, datashow, writetimeout, datasore, miscevt;
	time(&timenow);
	datashow = timenow;
	datasore = timenow;
	miscevt = timenow;
#ifdef HAVE_FF31202212028ET4
	time_t FF31202212028ET4_datashow;
	FF31202212028ET4_datashow = timenow;
#endif
	#ifdef HAVE_FGD100_V1_2
	time_t adcdatashow;
	adcdatashow= timenow;
	#endif
	while(1) {
		time(&timenow);
		if(timenow-datashow>=10) {
			datashow = timenow;
#ifdef HAVE_ZHENGBANG
			zhengbang_data_show();
#elif HAVE_FF62533000233ACD
			Hairong_Data_Show();
#elif defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
			;
#else
			show_data_val_v25();
#endif
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "#****");
			smtgw_set_time();
		}
		if(nvram_match("showdata","1")) {
			datashow = timenow;
#ifdef HAVE_ZHENGBANG
			zhengbang_data_show();
#elif HAVE_FF62533000233ACD
			Hairong_Data_Show();
#else
			show_data_val_v25();
#endif
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "#****");
			nvram_unset("showdata");
		}
#ifdef HAVE_FF31202212028ET4
		//if(nvram_match("FF31202212028ET4_showdata","1")) 
		{
			if(timenow-FF31202212028ET4_datashow>=10) 
			{
				FF31202212028ET4_datashow = timenow;
				FF31202212028ET4_show_current_opcua_data_value();
				//nvram_unset("FF31202212028ET4_showdata");
			}
		}
#endif
		if(nvram_match("showcurdata","1")) {
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---");
			datashow = timenow;
			plc_mgmt_data_show();
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "#****");
			nvram_unset("showcurdata");
		}
		if(nvram_match("showhisdata","1")) {
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---");
			history_data_show();
			nvram_unset("showhisdata");
		}
		if(nvram_match("platform_get_point_table","1")) {
			show_data_point_tabel_value();
			nvram_unset("platform_get_point_table");
		}
#ifdef HAVE_SW
		if(nvram_match("showfactorval","1")) {
			show_factor_channel();
			nvram_unset("showfactorval");
		}
#endif
		usleep(10000);
		if(nvram_match("batch_setup","1")) {
			if((timenow-writetimeout>=30)||writelist_empty_check()) {
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "wait data set done!!![%d]", writetimeout);
				writetimeout = 0;
				nvram_unset("batch_setup");
                #ifdef HAVE_FF6251100081521B
                xasn_writelist_reset();
                #else
				writelist_reset();
                #endif
			}
		}else {
			writetimeout = timenow;
		}

		if(abs(timenow-miscevt)>=1) {
			miscevt = timenow;
			smtgw_misc_env_hander(timenow);
		}
		
		#ifdef HAVE_FGD100_V1_2
		if (abs(timenow - adcdatashow) >= 3)
		{
	//		APP_TRACE("[%s] [%s] [%d] ncp!!!!!!!!!!!!!!!!!!!!!",__FILE__,__func__,__LINE__);
			fgd100_adc_datashow();
			adcdatashow = timenow;
			
		}
		#endif
	}
}

void start_smtgw_v25(int argc, char *argv[])
{
	smtgw_init();
	smtgw_help(argc, argv);
#ifdef HAVE_FF79200000017A15
	mdbs_time_sync_services();
#endif
#ifdef HAVE_ZM100
	zm100_services_start();
#endif	
	if(!nvram_match("smtgw_en","1")) 
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"smtgw disable, exit\n");
		exit(0);
	}
#ifdef HAVE_ZM100
	while(nvram_match("zm100_upgrade","1")) 
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "zm100_upgrade wait!!!");
		sleep(3);
	}
#endif
	
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,  "start smtgw services");
	//smtgw_init();
	smtgw_init_serial();
#ifdef HAVE_SMTGW_ITERATION
	mqtt_topic_start_init();
#endif

	plc_mgmt_start(0,0);
#ifdef HAVE_SWITCH_SET_FUNC
DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"switch_setting_run_proc=====");
switch_setting_run_proc();
#endif
	multi_center_start();
	int ret = 0;
#ifdef HAVE_FF6251100081521B
	pthread_t taskId2;
	extern void xasn_misc_env_hander();
	ret = pthread_create(&taskId2, NULL, xasn_misc_env_hander, NULL);
	if (ret != 0)
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"create xasn_misc_env_hander fail.\n");
#endif
#ifdef HAVE_FF0820220318C0QL_FG100
	init_ifname_param();
#endif
#if defined(HAVE_FF3320220516WJ5Q) || defined(HAVE_FF0820220318C0QL_FG100)
	pthread_t taskId_fun;
	extern void fun_ifname_hander();
	ret = pthread_create(&taskId_fun, NULL, fun_ifname_hander, NULL);
		if (ret != 0)
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"create fun_ifname_hander fail.\n");
#endif
#ifdef HAVE_FF625310015053EB
	Ctwing_start();
#endif
#ifdef HAVE_MQTT_CGY
	cgy_start();
#endif
	smtgw_event_monitor();
}

int main(int argc, char *argv[])
{
	prctl(PR_SET_NAME, "main");
	//set_gpio(21, 0);
#ifdef HAVE_FF62511000835C60
	while(1)
	{
		int i = 0, pid_t[10]= {0};
		find_app_by_name("sd_log_mgmt", pid_t);
		for(i = 0; pid_t[i] != 0; i++);
		if (i > 0)
		{
			sleep(5);
			if(!nvram_match("loadOrSaveDb", "1"))
			{
				break;
			}
		}
		time_t time_now=0;
        time(&time_now);
        char szTimeNow[16]={0};
        sprintf(szTimeNow, "%lu", time_now);
        nvram_set("smtgw_time", szTimeNow);
		usleep(200000);
	}
#endif
#if defined(HAVE_FF625310015053EB)
	smtgw_pid_check();
	smtgw_once_revord();
#endif
#ifdef HAVE_SMTGW_LORA
	if(argc >1)
	{
		if (strstr(argv[1],"test"))
		{
			lora_module_test(argv[2],argv[3],argv[4],argv[5],argv[6]);
		}
		return 0;
	}
	if(nvram_match("lora_restore_defaults","1"))
	{
		set_lora_restore_defaults();
		nvram_unset("lora_restore_defaults");
		return 0;
	}
	FILE *fp_zig = fopen("/tmp/must_lora_upgrade", "r");
	if(fp_zig>0)
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"lora_app: setup into upgrade proc...");
		fclose(fp_zig);
		lora_mode_upgrade_proc();
		exit(0);
	}
#endif
#ifdef HAVE_FF52202204193TW0
	set_gpio(25, atoi(nvram_safe_get("DO_flag")));
	set_gpio(21, atoi(nvram_safe_get("relay_flag")));
	
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"########Device restart，set DO and relay success!\n");
#endif
	
	start_smtgw_v25(argc, argv);
}

