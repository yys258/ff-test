#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <signal.h>
#include <time.h>

#include <sys/ioctl.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include <sys/sysinfo.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <broadcom.h>
#include <cymac.h>
#include <wlutils.h>
#include <bcmparams.h>
#include <dirent.h>
#include <netdb.h>
#include <utils.h>
#include <wlutils.h>
#include <bcmnvram.h>
#include <moduletype.h>

#include "smtgw.h"
#include "../../plctype.h"
#include "point_tab.h"

gw_nvram_param_t gw_nvram_param[] = {
	{"smtgw_en", 1},
	{"centercnt", 1},
	{"svr_en", CENTERCNT},
	{"serial_num", 1},
	{"solfware_ver", 1},
	{"io", 1},
	{"ioslid", 1},
	{"gps", 1},
	{"ser_remoteip", CENTERCNT},
	{"ser_remoteport", CENTERCNT},
	{"trnspro", CENTERCNT},
	{"dtudeviceid", CENTERCNT},
	{"device_number", CENTERCNT},
	{"trnsprosel", CENTERCNT},
	{"trnsprosubsel", CENTERCNT},
	{"mqtt_username", CENTERCNT},
	{"mqtt_pswd", CENTERCNT},
	{"mqtt_keepalive", CENTERCNT},
	{"datachange", CENTERCNT},
	{"maxnode", CENTERCNT},
	{"datastore", CENTERCNT},
	{"store_mode", CENTERCNT},
	{"clear_data", CENTERCNT},
	{"sslmode", CENTERCNT},
	{"mqtt_enc", CENTERCNT},
	{"mqtt_psk", CENTERCNT},
	{"mqtt_psk_id", CENTERCNT},
	{"mqtt_pubtopic", CENTERCNT},
	{"mqtt_subtopic", CENTERCNT},
	{"usesn", CENTERCNT},
	{"mutchange", CENTERCNT},
	{"clientid", CENTERCNT},
	{"pkgformt", CENTERCNT},
	{"regstpkg", CENTERCNT},
	{"hrtpkg", CENTERCNT},
	{"connect_type", CENTERCNT},
	{"ali_subdev_check_cycle", CENTERCNT},
	{"ali_product_key", CENTERCNT},
	{"ali_product_secret", CENTERCNT},
	{"ali_device_name", CENTERCNT},
	{"ali_device_secret", CENTERCNT},
	{"ali_report_cycle", CENTERCNT},
	{"ali_datachange", CENTERCNT},
	{"ali_custom_topic", CENTERCNT},
	{"ali_custom_pubtopic", CENTERCNT},
	{"ali_custom_subtopic", CENTERCNT},
	{"deviceid", CENTERCNT},
	{"mqttuser", CENTERCNT},
	{"mqttreport", CENTERCNT},
	{"pswd", CENTERCNT},
	{"key", CENTERCNT},
	{"gizwitskey", CENTERCNT},
	{"azure_connect_string", CENTERCNT},
	{"wkmode", CENTERCNT},
	{"listen_port", CENTERCNT},
	{"trnsmode", CENTERCNT},
	{"comidx_101", CENTERCNT},
	{"baudrate", CENTERCNT},
	{"databit", CENTERCNT},
	{"stopbit", CENTERCNT},
	{"parity", CENTERCNT},
	{"flowcontrol", CENTERCNT},
	{"listen_101port", CENTERCNT},
	{"pubaddr", CENTERCNT},
	{"linkaddr", CENTERCNT},
	{"banlance", CENTERCNT},
	{"linklen", CENTERCNT},
	{"commlen", CENTERCNT},
	{"resnlen", CENTERCNT},
	{"infolen", CENTERCNT},
	{"bac_devid", CENTERCNT},
	{"listen_port", CENTERCNT},
	{"bac_devid", CENTERCNT},
	{"opcport", CENTERCNT},
	{"devcode", CENTERCNT},
	{"MN", CENTERCNT},
	{"hj212_reporting_cycle", CENTERCNT},

	{"ethcnt", 1},
	{"chn_en", MAXCHN},
	{"bindcenter", MAXCHN},
	{"acq_intv", MAXCHN},
	{"acqdelay", MAXCHN},
	{"com_baudrate", 5},
	{"com_databit", 5},
	{"com_stopbit", 5},
	{"com_parity", 5},
	{"com_flowcontrol", 5},
	{"aplpro", MAXCHN},
	{"manufacturer", MAXCHN},
	{"devtyp", MAXCHN},
	{"mdbscmd_list", MAXCHN},
//	{"mdbscmd_cnt", MAXCHN},
	{"rtuontcp", MAXCHN},
	{"s7_200_cmd", MAXCHN},
//	{"s7_200_cmd_cnt", MAXCHN},
	{"s7_300_cmd", MAXCHN},
//	{"s7_300_cmd_cnt", MAXCHN},
	{"fx1s_cmd", MAXCHN},
//	{"fx1s_cmd_cnt", MAXCHN},

	{"dlt645_cmd", 5},
//	{"dlt645_cnt", 5},
	{"ls_cmd", MAXCHN},
//	{"ls_cmd_cnt", MAXCHN},
	{"tcpdev_list", MAXCHN},
	{"tcpdev_cnt", MAXCHN},
	{"tm200_cmd", MAXCHN},
//	{"tm200_cnt", MAXCHN},
	
	{"opcua_cmd", MAXCHN},
//	{"opcua_cnt", MAXCHN},
	{"bit16_order", MAXCHN},
	{"bit32_order", MAXCHN},
	{"flt32_order", MAXCHN},
	{"bit16_order_d", MAXCHN},
	{"bit32_order_d", MAXCHN},
	{"flt32_order_d", MAXCHN},
	{"tcpdev_devip", MAXCHN},
	{"tcpdev_devport", MAXCHN},
	{"iobindcenter", 1},
	{"ioaplpro", 1},
	{"ioacq_intv", 1},
	{"io_in1", 1},
	{"io_in2", 1},
	{"io_in3", 1},
	{"io_in4", 1},
    {"io_out1", 1},
	{"io_out2", 1},
	{"io_out3", 1},
	{"io_out4", 1},
	{"io_in1_id", 1},
	{"io_in2_id", 1},
	{"io_in3_id", 1},
	{"io_in4_id", 1},
	{"io_out1_id", 1},
	{"io_out2_id", 1},
	{"io_out3_id", 1},
	{"io_out4_id", 1},
	{"relay_id", 1},
	{"delete_lanid", 1},
	{"add_lan", 1},
<<<<<<< HEAD
=======
#ifdef HAVE_FF33202403282IOD
	{"flt32_order_modbus_tcp_up", MAXCHN},
#endif
#ifdef HAVE_FGD100_V1_1
	{"adcbindcenter", 1},
	{"adcaplpro", 1},
	{"adcacq_intv", 1},
	//	{"adcchange", 1},
	//	{"adc_data_calc",0},
	{"adc_in1_id", 1},
	{"adc_in1", 1},
	{"adc_in2_id", 1},
	{"adc_in2", 1},
	{"adc_in3_id", 1},
	{"adc_in3", 1},
	{"adc_in4_id", 1},
	{"adc_in4", 1},
	{"adc_in5_id", 1},
	{"adc_in5", 1},
	{"adc_in6_id", 1},
	{"adc_in6", 1},
	{"adc_in7_id", 1},
	{"adc_in7", 1},
	{"adc_in8_id", 1},
	{"adc_in8", 1},
#endif
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
#ifdef HAVE_FF6255000124101E
	{"mqtt_aename", CENTERCNT},
	{"mqtt_eventname", CENTERCNT},
	#endif
	#ifdef HAVE_FF3920230828PADJ
	{"mqtt_numtime", CENTERCNT},
	{"send_data_time", CENTERCNT},
	#endif

	{"NULL"}};

gw_nvram_param_t chn_param[] = {
	{"chn_en", MAXCHN},
	{"bindcenter", MAXCHN},
	{"acq_intv", MAXCHN},
	{"acqdelay", MAXCHN},
	{"aplpro", MAXCHN},
	{"manufacturer", MAXCHN},
	{"devtyp", MAXCHN},
	{"mdbscmd_list", MAXCHN},
	{"mdbscmd_cnt", MAXCHN},
	{"rtuontcp", MAXCHN},
	{"s7_200_cmd", MAXCHN},
	{"s7_200_cmd_cnt", MAXCHN},
	{"s7_300_cmd", MAXCHN},
	{"s7_300_cmd_cnt", MAXCHN},
	{"fx1s_cmd", MAXCHN},
	{"fx1s_cmd_cnt", MAXCHN},
	{"ls_cmd", MAXCHN},
	{"ls_cmd_cnt", MAXCHN},
	{"tcpdev_list", MAXCHN},
	{"tcpdev_cnt", MAXCHN},
	{"tm200_cmd", MAXCHN},
	{"tm200_cnt", MAXCHN},
	{"opcua_cmd", MAXCHN},
	{"opcua_cnt", MAXCHN},
	{"bit16_order", MAXCHN},
	{"bit32_order", MAXCHN},
	{"flt32_order", MAXCHN},
	{"bit16_order_d", MAXCHN},
	{"bit32_order_d", MAXCHN},
	{"flt32_order_d", MAXCHN},
	#ifdef HAVE_FF6255000124101E
	{"mqtt_aename", CENTERCNT},
	{"mqtt_eventname", CENTERCNT},
	#endif
	#ifdef HAVE_FF3920230828PADJ
	{"mqtt_numtime", CENTERCNT},
	{"send_data_time", CENTERCNT},
	#endif
	{"NULL"},
};

#ifdef HAVE_SW
int sw_node_update(char *word, int index, int count, int skipcnt)
{
	char tmp[128]="";
	strcpy(tmp, word);
	char *port = tmp;
	//count++;
	int datatype_idx = 2;
	
	if(index==count) {
		int i = 0;
		char *p;
		while(i<skipcnt) {
			p=strsep(&port, ",");
			if(!p) {
				return 0;
			}
			else {
				if(i==datatype_idx-1) {
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "datatype:%s", p);
					nvram_set("datatype", p);
				}
			}
			i++;
		}
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "---");
		if(p=strsep(&port, ",")) {
			char change_report[10]="";
			strcpy(change_report,p);
			nvram_set("chg_en",atoi(change_report)?"1":"0");
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "change_report:%s", change_report);
		}
		else {
			nvram_set("chg_en","0");
		}

		if(p=strsep(&port, ",")) {
			char nmp_en[10]="";
			strcpy(nmp_en,p);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nmp_en:%s", nmp_en);
			nvram_set("nmp_en",atoi(nmp_en)?"1":"0");

			if(nmp_en[0]=='1') {
				if(p=strsep(&port, ",")) {
					char operation_type[10]="";
					strcpy(operation_type,p);
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "operation_type:%s", operation_type);
					nvram_set("operation_type",operation_type);

					if(operation_type[0]=='0') {
						char gain[64]="";
						char 	offset[64]="";
						if(p=strsep(&port, ",")) strcpy(gain, p);
						if(p=strsep(&port, ",")) strcpy(offset, p);
						nvram_set("gain", gain);
						nvram_set("offset", offset);
					}
					else if(operation_type[0]=='1') {
						char upper_limit[64]="";
						char 	lower_limit[64]="";
						char scale_upper[64]="";
						char 	scale_lower[64]="";
						if(p=strsep(&port, ",")) strcpy(upper_limit, p);
						if(p=strsep(&port, ",")) strcpy(lower_limit, p);
						if(p=strsep(&port, ",")) strcpy(scale_upper, p);
						if(p=strsep(&port, ",")) strcpy(scale_lower, p);
						nvram_set("upper_limit", upper_limit);
						nvram_set("lower_limit", lower_limit);
						nvram_set("scale_upper", scale_upper);
						nvram_set("scale_lower", scale_lower);
					}
					else {
						char custom[128]="";
						if(p=strsep(&port, ",")) strcpy(custom, p);
						nvram_set("custom", custom);
					}
					char collacc[10]="1";
					if(p=strsep(&port, ",")) strcpy(collacc, p);
					nvram_set("collacc", collacc);
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "collacc:%s", collacc);
				}
				
			}
			else {
				nvram_set("operation_type","0");
			}
		}
		else {
			nvram_set("nmp_en","0");
			nvram_set("operation_type","0");
		}
		return 1;
	}	
	return 0;
}
void sw_update_config()
{
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "index:%s", nvram_safe_get("index"));
	int index = atoi(nvram_safe_get("index"));
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));
	char name[64]="";
	char cmd[64]="";
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", chn);
	int dp = atoi(nvram_safe_get(devtype));
	
	int skipcnt = get_table(cmd, dp);
	int datatype_idx = 2;
	if(chn[0]=='6') {
		sprintf(name,"iolist");
		skipcnt = 1;
	}
	else  {
		sprintf(name,"%s%s", cmd, chn);
	}

	char cmdtmp[MAXLEN]="";

	strcpy(cmdtmp, nvram_safe_get(name));
	char word[256]="";
	char *next, *wordlist=cmdtmp;
	int count =0;

	if(dp==PLC_MDBS_RTU||dp==PLC_MDBS_TCP||dp==PLC_MDBS_ASCII) {
		datatype_idx = 5;
	}

	foreach(word, wordlist, next) {
		count++;
		if(sw_node_update(word, index, count, skipcnt)) break;
	}
}

#endif

#ifdef HAVE_FF77300000086E5A_RELAY
void FF77300000086E5A_nvram_update()
{
	char name[64] = "";
	char count[64] = "";

	sprintf(count, "iec104pointscnt%s", nvram_safe_get("datasvrchn"));
	sprintf(name, "iec104points%s", nvram_safe_get("datasvrchn"));

	char cmdtmp[MAXLEN] = "";

	data_get(name, cmdtmp, sizeof(cmdtmp));
	char word[256] = "";
	char *next, *wordlist = cmdtmp;
	foreach (word, wordlist, next)
	{
		char *port = word;
		char chnval[24] = "";
		char devaddr[24] = "";
		char relay[12] = "";
		char dataname[DATA_ID_LEN] = "";
		char operation[10] = "";

		char upper_limit[256] = "";
		char lower_limit[24] = "";
		char conditions[24] = "";
		char conditions_val[24] = "";
		char rpt_intv[24] = "";
		char *p;
		if (p = strsep(&port, ","))
			strcpy(chnval, p);
		if (p = strsep(&port, ","))
			strcpy(devaddr, p);
		if (p = strsep(&port, ","))
			strcpy(relay, p);
		if (p = strsep(&port, ","))
			strcpy(dataname, p);

		if (nvram_match("dataid", dataname) && nvram_match("chnval", chnval) && nvram_match("devaddr", devaddr) && nvram_match("relay", relay))
		{
			;
		}
		else
		{
			continue;
		}

		strsep(&port, ",");
		strsep(&port, ",");

		if (p = strsep(&port, ","))
			strcpy(operation, p);
		if (operation[0] == '1')
		{
			if (p = strsep(&port, ","))
				strcpy(upper_limit, p);
			if (p = strsep(&port, ","))
				strcpy(lower_limit, p);
		}
		else if (operation[0] == '2')
		{
			if (p = strsep(&port, ","))
				strcpy(upper_limit, p);
		}

		if (p = strsep(&port, ","))
			strcpy(conditions, p);
		if (conditions[0] != '0')
		{
			if (p = strsep(&port, ","))
				strcpy(conditions_val, p);
		}
		if (p = strsep(&port, ","))
			strcpy(rpt_intv, p);

		if (!strlen(operation))
			operation[0] = '0';
		if (!strlen(conditions))
			conditions[0] = '0';

		APP_TRACE("update:operation:%s, upper_limit:%s,lower_limit:%s,conditions:%s, conditions_val:%s", operation, upper_limit, lower_limit, conditions, conditions_val);

		nvram_set("operation_type", operation);
		nvram_set("upper_limit", upper_limit);
		nvram_set("lower_limit", lower_limit);

		nvram_set("conditions", conditions);
		nvram_set("conditions_val", conditions_val);
		nvram_set("report_intv", rpt_intv);
	}
}
#endif

#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
void iot_alram_engine_update(char **port)
{
	char alarm_config[][64]={"alarmType","alarmTypeName","warn_type","warn_name",};
	int i = 0;

	int cnt = sizeof(alarm_config)/sizeof(alarm_config[0]);
	for(i=0;i<cnt;i++) {
		char *p;
		char strval[64]="";
		if(p=strsep(&(*port), ",")) strcpy(strval, p);
		nvram_set(alarm_config[i], strval);
		APP_TRACE("[%s](%d)set %s=%s", __func__, __LINE__,alarm_config[i],strval);
	}
	APP_TRACE("[%s](%d)", __func__, __LINE__);
}
#endif

void rule_engine_update(char *index)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	if(strcmp(index, "none")) {
		int idx = atoi(index);
		char word[256]="";
		char *next;
		char rulelist[MAXLEN] = "";
		int count=0;
		strcpy(rulelist,nvram_safe_get("rulelist"));
		APP_TRACE("[%s](%d)", __func__, __LINE__);
		foreach(word, rulelist, next) {
			count++;
			if(count==idx) {
				char *p;
				char *port = word;
				APP_TRACE("[%s](%d)", __func__, __LINE__);
				char rulenum[32]="";
				char porttype[32]="";
				char devport[32]="";
				char variable[DATA_ID_LEN]="";
				char variableid[DATA_ID_LEN]="";
				char ruletype[DATA_ID_LEN]="";
				char variableval_down[DATA_ID_LEN]="";
				char variableval_up[DATA_ID_LEN]="";
				char variableval[DATA_ID_LEN]="";
				char variableuni[DATA_ID_LEN]="";
				
				if(p=strsep(&port, ",")) strcpy(rulenum, p);
				if(p=strsep(&port, ",")) strcpy(porttype, p);
				if(p=strsep(&port, ",")) strcpy(devport, p);
				if(p=strsep(&port, ",")) strcpy(variable, p);
				if(p=strsep(&port, ",")) strcpy(variableid, p);
				if(p=strsep(&port, ",")) strcpy(ruletype, p);
				if(ruletype[0]=='1') {
					if(p=strsep(&port, ",")) strcpy(variableval_down, p);
					if(p=strsep(&port, ",")) strcpy(variableval_up, p);
					if(p=strsep(&port, ",")) strcpy(variableuni, p);
				}
				else {
					if(p=strsep(&port, ",")) strcpy(variableval, p);
					if(p=strsep(&port, ",")) strcpy(variableuni, p);
				}

				nvram_set("porttype", porttype);
				nvram_set("ruletype", ruletype);
				nvram_set("portselect", devport);
				nvram_set("variable_select", variable);
				nvram_set("variableuni", variableuni);
				nvram_set("variableval", variableval);
				nvram_set("variableval_up", variableval_up);
				nvram_set("variableval_down", variableval_down);
				nvram_set("variablename", variableid);
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
				iot_alram_engine_update(&port);
#endif
				APP_TRACE("[%s](%d)", __func__, __LINE__);
				break;
			}
		}
		
	}
	
}
void smtgw_line_match(char *line)
{
	char *p ;
	if(p=strstr(line, "edgecalc.asp?index=")) {
		p+=strlen("edgecalc.asp?index=");
		char *p0 = p;
		while(*p!=' ') p++;
		char index[24]="";
		strncpy(index, p0, p-p0);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "index=%s\n" , index);
		nvram_set("index",index);
#ifdef HAVE_SW
		sw_update_config();
#endif
	}
#ifdef HAVE_FF77300000086E5A_RELAY
	if (p = strstr(line, "numcmp_104.asp?chnval="))
	{
		char chnval[24] = "";
		char devaddr[24] = "";
		char relay[24] = "";
		char dataid[24] = "";

		char *p0;
		char *p = strstr(line, "numcmp_104.asp?chnval=");
		p += strlen("numcmp_104.asp?chnval=");
		p0 = p;
		while (*p != ',')
			p++;
		strncpy(chnval, p0, p - p0);

		p = strstr(line, "devaddr=");
		p += strlen("devaddr=");
		p0 = p;
		while (*p != ',')
			p++;
		strncpy(devaddr, p0, p - p0);

		p = strstr(line, "relay=");
		p += strlen("relay=");
		p0 = p;
		while (*p != ',')
			p++;
		strncpy(relay, p0, p - p0);

		p = strstr(line, "dataid=");
		p += strlen("dataid=");
		p0 = p;
		while (*p != ' ')
			p++;
		strncpy(dataid, p0, p - p0);

		APP_TRACE("chnval=%s,devaddr=%s,relay=%s,dataid=%s\n", chnval, devaddr, relay, dataid);
		nvram_set("chnval", chnval);
		nvram_set("devaddr", devaddr);
		nvram_set("relay", relay);
		nvram_set("dataid", dataid);
		FF77300000086E5A_nvram_update();
	}
#endif

	if (p = strstr(line, "smtgw_points_v25.asp?import_index=1"))
	{
		nvram_set("import_index", "1");
	}
#ifdef HAVE_FF6620231109EUWD
	if (p = strstr(line, "numcmp_v25.asp?dataid=")) {
    p += strlen("numcmp_v25.asp?dataid=");
    char *p0 = p;
    char index[64] = "";
    char devname[64] = "";

    while (*p != '&' && *p != ' ' && *p != '\0') {
        p++;
    }
    strncpy(index, p0, p - p0);
    index[p - p0] = '\0'; 

    if (*p == '&') {
        p++; // ���� '&'
        if (strncmp(p, "devname=", strlen("devname=")) == 0) {
            p += strlen("devname=");
            p0 = p;
            while (*p != ' ' && *p != '\0') {
                p++;
            }
            strncpy(devname, p0, p - p0);
            devname[p - p0] = '\0';
        }
    }

    APP_TRACE("[%s](%d)dataid=%s, devname=%s\n", __func__, __LINE__, index, devname);
    nvram_set("dataid", index);
    if (strlen(devname) > 0) {
        nvram_set("devname", devname);
    }
}

#else
	if (p = strstr(line, "numcmp_v25.asp?dataid="))
	{
		p += strlen("numcmp_v25.asp?dataid=");
		char *p0 = p;
		while (*p != ' ')
			p++;
		char index[64] = "";
		strncpy(index, p0, p - p0);
		APP_TRACE("[%s][%s][%d]index=%s\n",__FILE__,__FUNCTION__,__LINE__, index);
		nvram_set("dataid", index);
	}
#endif
#if defined(HAVE_FF2820220530I7RW)||defined(HAVE_FF7980000009287F)
	if(p=strstr(line, "alarm.asp?index=")) {
		p+=strlen("alarm.asp?index=");
		char *p0 = p;
		while(*p!=' ') p++;
		char index[24]="";
		strncpy(index, p0, p-p0);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "index=%s\n" , index);
		nvram_set("index",index);
		char sms_enble[64]="";
		sprintf(sms_enble, "sms_enble%s_%s", nvram_safe_get("chn"),nvram_safe_get("index"));
	
		if(!strlen(nvram_safe_get(sms_enble))) {
			nvram_set(sms_enble,"0");
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "set %s=0\n" , sms_enble);
		}

		char changrpt[64]="";
		sprintf(changrpt, "changrpt%s_%s", nvram_safe_get("chn"),nvram_safe_get("index"));
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "%s=%s", changrpt, nvram_safe_get(changrpt));
		if(!strlen(nvram_safe_get(changrpt))) {
			nvram_set(changrpt,"0");
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "set %s=0\n" , changrpt);
		}
	}
#endif
#ifdef HAVE_FF91202208255M5D
	if(p=strstr(line, "edit.asp?index=")) {
		p+=strlen("edit.asp?index=");
		char *p0 = p;
		while(*p!=' ') p++;
		char index[24]="";
		strncpy(index, p0, p-p0);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "index=%s\n" , index);
		nvram_set("index",index);
	}
#endif

	if (p = strstr(line, "rule_edit.asp?index="))
	{
		p += strlen("rule_edit.asp?index=");
		char *p0 = p;
		while (*p != ' ')
			p++;
		char index[24] = "";
		strncpy(index, p0, p - p0);
		APP_TRACE("[%s](%d)index=%s\n", __func__, __LINE__, index);
		nvram_set("edit_type", index);
		rule_engine_update(index);
	}
	
}

#if 1
void smtgw_clean_data_by_chn(char *chn)
{
	int i = 0;

	while(strcmp(chn_param[i].name,"NULL")) {
		char nvname[64]="";
		sprintf(nvname, "%s%s", chn_param[i].name, chn);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nvram unset %s", nvname);
		//nvram_unset(nvname);
		i++;
	}
}

int smtgw_nv_match(char *devtyp, char *value)
{
	return strcmp(devtyp, value)?0:1;
}

int smtgw_nv_match_int(char *devtyp, int value)
{
	return atoi(devtyp)==value;
}

int nvram_match_int(char *nvstr, int val)
{
	return atoi(nvram_safe_get(nvstr))==val;
}

void smtgw_chncnt_add()
{
	int chncnt = atoi(nvram_safe_get("chnlistcnt"));
	chncnt++;
	char cntstr[32]="";
	sprintf(cntstr, "%d", chncnt);
	nvram_set("chnlistcnt", cntstr);
}

void smtgw_chncnt_sub()
{
	int chncnt = atoi(nvram_safe_get("chnlistcnt"));
	chncnt--;
	if(chncnt<7) chncnt = 7;
	char cntstr[32]="";
	sprintf(cntstr, "%d", chncnt);
	nvram_set("chnlistcnt", cntstr);
}

int get_chn_num_by_idx(int idx, char *chn)
{
	char word[256]="";
	char *next, *wordlist;
	
	char chnlist[32]="";
	sprintf(chnlist, "chnlist");
	char cmdlist[MAXLEN] = "";
	
	strcpy(cmdlist,nvram_safe_get(chnlist));

	wordlist = cmdlist;

	int cnt = 0;

	foreach(word, wordlist, next) {
		cnt++;
		if(cnt==idx) {
			strcpy(chn, word);
		}
	}

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "get idx:%d, chn:%s", idx, chn);
	
	return atoi(chn);
	
}
int get_idx_by_chn_num(unsigned char *chn)
{
	char word[256]="";
	char *next, *wordlist;

//char *chn = nvram_safe_get("chn");
	char chnlist[32]="";
	sprintf(chnlist, "chnlist");
	char cmdlist[MAXLEN] = "";
	
	strcpy(cmdlist,nvram_safe_get(chnlist));

	wordlist = cmdlist;

	int cnt = 0;

	foreach(word, wordlist, next) {
		cnt++;
		if(!strcmp(word, chn)) {
			break;
		}
	}

	return cnt;
}

int get_delimiter_cnt(char *str, char delimiter)
{
	int len = strlen(str);
	int cnt = 0;
	int i;

	for(i=0;i<len;i++) {
		if(str[i]==delimiter) cnt++;
	}

	return cnt;
}

int modbus_plc_type_match(char *tp)
{
	if (smtgw_nv_match_int(tp, PLC_MDBS_RTU) || smtgw_nv_match_int(tp, PLC_MDBS_TCP) || smtgw_nv_match_int(tp, PLC_KELIUJI) || smtgw_nv_match_int(tp, PLC_MDBS_ASCII))
	{
		return 1;
	}

	return 0;
	
}

int LS_XGB_CNET_plc_match(char *tp)
{

	if (smtgw_nv_match_int(tp, PLC_LS_XGB_CNET) || smtgw_nv_match_int(tp, PLC_LS_XGB_CNET_TCP))
	{
		return 1;
	}

	return 0;
}
int dlt645_plctype_match(char *tp)
{
	if (smtgw_nv_match_int(tp, PLC_DLT645_1997) || smtgw_nv_match_int(tp, PLC_DLT645_2007))
	{
		return 1;
	}

	return 0;
}

int rockwell_plctype_match(char *tp)
{
	if (smtgw_nv_match_int(tp, PLC_ROCKWELL_MIRCOLOGIX))
	{
		return 1;
	}

	return 0;
}

int SIEMENS_show_cpu_type_match(char *tp)
{
	if (smtgw_nv_match_int(tp, PLC_S7_300_MPI) || smtgw_nv_match_int(tp, PLC_S7_300_TCP) || smtgw_nv_match_int(tp, PLC_S7_1200)
#ifdef HAVE_MQTT_ONENET
		|| smtgw_nv_match_int(tp, PLC_S7_SMT200_TCP)
#endif
	)
	{
		return 1;
	}

	return 0;
}

int SIEMENS_PLC_Type_Match(char *tp)
{
	if (smtgw_nv_match_int(tp, PLC_S7_300_MPI) || smtgw_nv_match_int(tp, PLC_S7_300_TCP) || smtgw_nv_match_int(tp, PLC_S7_SMT200_TCP) || smtgw_nv_match_int(tp, PLC_S7_1200) || smtgw_nv_match_int(tp, PLC_S7_SMT200) || smtgw_nv_match_int(tp, PLC_PROFINET))
	{
		return 1;
	}

	return 0;
}

int SIEMENS_PLC_S7200_PPI_Match(char *tp)
{

	if (smtgw_nv_match_int(tp, PLC_S7_200_PPI))
	{
		return 1;
	}

	return 0;
}

int MITSUBSHI_PLC_Type_Match(char *tp)
{

	if (smtgw_nv_match_int(tp, PLC_FX1S) || smtgw_nv_match_int(tp, PLC_FX3U_3G) || smtgw_nv_match_int(tp, PLC_FX5U) || smtgw_nv_match_int(tp, PLC_FX3U_ETH) || smtgw_nv_match_int(tp, PLC_MITSUBSHI_MELSEC_ETHASCII) || smtgw_nv_match_int(tp, PLC_MITSUBSHI_MELSEC_ETHBIN) || smtgw_nv_match_int(tp, PLC_MITSUBISHI_Q02) || smtgw_nv_match_int(tp, PLC_MITSUBISHI_Q02U) || smtgw_nv_match_int(tp, PLC_MITSUBISHI_MELSEC4C_QL))
	{
		return 1;
	}

	return 0;
}

int INOVANCE_PLC_Match(char *tp)
{
	if (smtgw_nv_match_int(tp, PLC_INVANCE_H1UH2U_RTU) || smtgw_nv_match_int(tp, PLC_INVANCE_H1UH2U_TCP) || smtgw_nv_match_int(tp, PLC_INVANCE_H3U_RTU) || smtgw_nv_match_int(tp, PLC_INVANCE_H3U_TCP) || smtgw_nv_match_int(tp, PLC_INVANCE_H5U_RTU) || smtgw_nv_match_int(tp, PLC_INVANCE_H5U_TCP))
	{
		return 1;
	}

	return 0;
}

int misc_plc_match(char *tp)
{
	if (SIEMENS_PLC_S7200_PPI_Match(tp) || SIEMENS_PLC_Type_Match(tp))
	{
		return 0;
	}

	if (MITSUBSHI_PLC_Type_Match(tp))
	{
		return 0;
	}

	if (dlt645_plctype_match(tp))
	{
		return 0;
	}

	if (LS_XGB_CNET_plc_match(tp))
	{
		return 0;
	}
	if (modbus_plc_type_match(tp))
	{
		return 0;
	}

	return 1;
}


void get_plc_count(char *count)
{
	char devtyp[32] = "";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));
	unsigned char devtype_val[32] = "";
	strcpy(devtype_val, nvram_safe_get(devtyp));
	if (dlt645_plctype_match(devtype_val))
	{
		sprintf(count, "dlt645_cnt%s", nvram_safe_get("chn"));
	}
	else if (SIEMENS_PLC_Type_Match(devtype_val))
	{
		sprintf(count, "s7_300_cmd_cnt%s", nvram_safe_get("chn"));
	}
	else if (SIEMENS_PLC_S7200_PPI_Match(devtype_val))
	{
		sprintf(count, "s7_200_cmd_cnt%s", nvram_safe_get("chn"));
	}
	else if (LS_XGB_CNET_plc_match(devtype_val))
	{
		sprintf(count, "ls_cmd_cnt%s", nvram_safe_get("chn"));
	}
	else if (MITSUBSHI_PLC_Type_Match(devtype_val))
	{
		sprintf(count, "fx1s_cmd_cnt%s", nvram_safe_get("chn"));
	}
	else if (nvram_match_int(devtyp, PLC_S7_200_PPI))
	{
		sprintf(count, "s7_200_cmd_cnt%s", nvram_safe_get("chn"));
	}
	else if (modbus_plc_type_match(devtype_val))
	{
		sprintf(count, "mdbscmd_cnt%s", nvram_safe_get("chn"));
	}
	else if (nvram_match_int(devtyp, PLC_OPC_UA))
	{
		sprintf(count, "opcua_cnt%s", nvram_safe_get("chn"));
	}
	else if (nvram_match_int(devtyp, PLC_M_BUS))
	{
		sprintf(count, "mbus_cnt%s", nvram_safe_get("chn"));
	}
	else
	{
		sprintf(count, "tm200_cnt%s", nvram_safe_get("chn"));
	}
}

int get_table(char *cmd, unsigned int devtyp)
{
	int skipcnt = 0;

	if (devtyp == PLC_MITSUBSHI_MELSEC_ETHBIN || devtyp == PLC_MITSUBSHI_MELSEC_ETHASCII || devtyp == PLC_FX1S || devtyp == PLC_FX3U_3G || devtyp == PLC_MITSUBISHI_Q02 || devtyp == PLC_FX5U || devtyp == PLC_FX3U_ETH || devtyp == PLC_MITSUBISHI_Q02U || devtyp == PLC_MITSUBISHI_MELSEC4C_QL)
	{
		sprintf(cmd, "fx1s_cmd");
		skipcnt = 7;
	}
	else if (devtyp == PLC_MDBS_RTU || devtyp == PLC_MDBS_TCP || devtyp == PLC_MDBS_ASCII)
	{
		sprintf(cmd, "mdbscmd_list");
		skipcnt = 6;
	}
	else if (devtyp == PLC_DLT645_1997 || devtyp == PLC_DLT645_2007)
	{
		sprintf(cmd, "dlt645_cmd");
		skipcnt = 6;
	}
	else if (devtyp == PLC_LS_XGB_CNET || devtyp == PLC_LS_XGB_CNET_TCP)
	{
		sprintf(cmd, "ls_cmd");
		skipcnt = 7;
	}
	else if (devtyp == PLC_S7_200_PPI)
	{
		sprintf(cmd, "s7_200_cmd");
		skipcnt = 7;
	}
	else if (devtyp == PLC_OPC_UA)
	{
		sprintf(cmd, "opcua_cmd");
		skipcnt = 6;
	}
	else if (devtyp == PLC_S7_300_MPI || devtyp == PLC_S7_300_TCP || devtyp == PLC_S7_SMT200 || devtyp == PLC_S7_SMT200_TCP || devtyp == PLC_S7_1200)
	{
		sprintf(cmd, "s7_300_cmd");
		skipcnt = 8;
	}
	else
	{
		sprintf(cmd, "tm200_cmd");
		skipcnt = 7;
	}
	return skipcnt;
}

void get_plc_nvram_cfg(char *name, char *count)
{

	unsigned char devtype[32] = "";
	unsigned char devtype_val[32] = "";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	strcpy(devtype_val, nvram_safe_get(devtype));

	if (SIEMENS_PLC_Type_Match(devtype_val))
	{
		sprintf(count, "s7_300_cmd_cnt");
		sprintf(name, "s7_300_cmd");
	}
	else if (SIEMENS_PLC_S7200_PPI_Match(devtype_val))
	{
		sprintf(count, "s7_200_cmd_cnt");
		sprintf(name, "s7_200_cmd");
	}
	else if (MITSUBSHI_PLC_Type_Match(devtype_val))
	{
		sprintf(count, "fx1s_cmd_cnt");
		sprintf(name, "fx1s_cmd");
	}
	else if (LS_XGB_CNET_plc_match(devtype_val))
	{
		sprintf(count, "ls_cmd_cnt");
		sprintf(name, "ls_cmd");
	}
	else if (modbus_plc_type_match(devtype_val))
	{
		sprintf(count, "mdbscmd_cnt");
		sprintf(name, "mdbscmd_list");
	}
	else if (dlt645_plctype_match(devtype_val))
	{
		sprintf(count, "dlt645_cnt");
		sprintf(name, "dlt645_cmd");
	}
	else
	{
		sprintf(count, "tm200_cnt");
		sprintf(name, "tm200_cmd");
	}
}

extern unsigned char smtgw_cfg_import_ret;

#define MAXLEN 240000
typedef struct nvram_param
{
	unsigned char name[64];
	unsigned char mode;
} nvram_param_t;

nvram_param_t nvram_param[] = {
	{"chn_en", 0},
	{"com_baudrate", 0},
	{"com_databit", 0},
	{"com_stopbit", 0},
	{"com_parity", 0},
	{"com_flowcontrol", 0},
	{"bindcenter", 0},
	{"acq_intv", 0},
	{"acq_timeout", 0},
	{"aplpro", 0},
	{"acqdelay", 0},
	{"manufacturer", 0},
	{"devtyp", 0},
	{"mdbscmd_cnt", 0},
	{"mdbscmd_list", 1},
	{"s7_200_cmd", 1},
	{"s7_200_cmd_cnt", 0},
	{"s7_300_cmd", 1},
	{"s7_300_addr", 1},
	{"s7_300_addr_cnt", 0},
	{"mdbstcp_dev", 1},
	{"mdbstcp_dev_cnt", 0},
	{"fx1s_cmd_cnt", 0},
	{"fx1s_cmd", 1},
	{"iec_104_cnt", 0},
	{"iec_104_cmd", 1},
	{"dlt645_cnt", 0},
	{"dlt645_cmd", 1},
	{"ls_cmd_cnt", 0},
	{"ls_cmd", 1},
	{"tcpdev_list", 1},
	{"tcpdev_cnt", 0},
	{"tm200_cnt", 0},
	{"tm200_cmd", 1},
	{"mbus_cnt", 0},
	{"mbus_cmd", 1},
	{"opcua_cnt", 1},
	{"opcua_cmd", 1},
	{"aliyun_subdev_cnt", 0},
	{"aliyun_subdev_list", 1},
#ifdef HAVE_FF2620220721BP5V
	{"hainay_subdev_cnt", 0},
	{"hainay_subdev_list", 1},
#endif
#ifdef HAVE_FF052023111658JO
	{"snmp_cnt", 0},
	{"snmp_cmd", 1},
#endif
	{"NULL", 0},

};

#ifdef HAVE_FF2620220721BP5V
static char hainayun_tabhead[] = "plc addr,product code,device code";
void truncate_list(char **buf, int chn, int plc_type)
{
	char *tmp_buf = (char *)malloc(128);
	tmp_buf = *buf;
	char addr[48] = "";
	char portid[128] = "";
	char nvname[128] = "";
	char nvvalue[128] = "";

	char func[10] = "";
	char start_addr[10] = "";
	char count[10] = "";
	char type[10] = "";
	strcpy(addr, strsep(&tmp_buf, ","));
	strcpy(func, strsep(&tmp_buf, ","));
	strcpy(start_addr, strsep(&tmp_buf, ","));
	strcpy(count, strsep(&tmp_buf, ","));
	strcpy(type, strsep(&tmp_buf, ","));
	strcpy(portid, strsep(&tmp_buf, ","));
	strcpy(nvname, strsep(&tmp_buf, ","));
	strcpy(nvvalue, strsep(&tmp_buf, ","));
	sprintf(*buf, "%s,%s,%s,%s,%s,%s,", addr, func, start_addr, count, type, portid);
	if (strcmp(nvname, "-") == 0 || strcmp(nvvalue, "-") == 0)
	{
		if (tmp_buf != NULL)
			free(tmp_buf);
		return;
	}

	char th_key[128] = "";
	char th_value[128] = "";
	if (plc_type == 0)
	{
		sprintf(th_key, "threshold_mdbs_chn%d_%s_%s", chn, addr, portid);
	}
	else
	{
		sprintf(th_key, "threshold_dlt645_chn%d_%s_%s", chn, addr, portid);
	}

	sprintf(th_value, "%s,%s", nvname, nvvalue);
	nvram_set(th_key, th_value);
	if (tmp_buf != NULL)
		free(tmp_buf);
}
void match_point_table(char *line, char *nvram_key, char *devaddr, char *portid)
{
	char cmd[20] = "";
	char result[20] = "";
	char threshold_id[20] = "";
	char threshold_value[20] = "";

	sprintf(cmd, "%s_%s_%s", nvram_key, devaddr, portid);
	strcpy(result, nvram_safe_get(cmd));
	char *th_port = result;
	if (strlen(th_port) > 0)
	{
		strcpy(threshold_id, strsep(&th_port, ","));
		strcpy(threshold_value, th_port);
		strcat(line, threshold_id);
		strcat(line, ",");
		strcat(line, threshold_value);
	}
	else
	{
		strcpy(line, "-,-");
	}
}

void FF2620220721BP5V_store_point_table(FILE *fp, char *name, char *threshold)
{
	char buf[MAXLEN * 5] = "";

	data_get(name, buf, sizeof(buf));
	char word[256] = "";
	char *next, *wordlist = buf;
	foreach (word, wordlist, next)
	{
		int count = 1;
		char addr[10] = "";
		char portid[20] = "";
		char *p = word;
		char *pp = strsep(&p, ",");
		unsigned char line[256] = "";
		while (pp)
		{

			char tmpbuf[64] = "";
			strcpy(tmpbuf, pp);
			if (strlen(tmpbuf) > 0)
			{
				if (count == 1)
					strcpy(addr, pp);
				if (count == 6)
					strcpy(portid, pp);
				strcat(line, tmpbuf);
			}
			else
			{
				strcat(line, "-");
			}
			count++;
			// if (count == 7)
			// 	break;
			strcat(line, ",");
			pp = strsep(&p, ",");
		}

		int len = strlen(line);
		line[len - 2] = '\0';
		char tmp_line[38] = "";
		match_point_table(tmp_line, threshold, addr, portid);
		// strcat(line, ",");
		strcat(line, tmp_line);
		fprintf(fp, "%s\r\n", line);
	}
}
#endif
void store_point_table(FILE *fp, char *name)
{
	char buf[MAXLEN*5]="";

	data_get(name, buf, sizeof(buf));
	char word[256]="";
	char *next, *wordlist=buf;
	foreach(word, wordlist, next) {
		char *p = word;
		char *pp = strsep(&p,",");
		unsigned char line[256]="";
		while(pp) {
			char tmpbuf[64]="";
			strcpy(tmpbuf,pp);
			if(strlen(tmpbuf)>0) {
				strcat(line, tmpbuf);
			}else {
				strcat(line, "-");
			}
			strcat(line, ",");
			pp = strsep(&p,",");
		}
		int len = strlen(line);
		line[len-1]='\0';
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "line=%s",line);
		fprintf(fp, "%s\r\n", line);
	}
	
}
void get_cur_point_table(int chn, char *count, char *name, char *tabhead)
{
	char devtyp[24]="";
	sprintf(devtyp, "devtyp%d", chn);
	int dp = atoi(nvram_safe_get(devtyp));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "chn=%d\n", chn);

	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	char plctype[20]="";
	strcpy(plctype, nvram_safe_get(devtype));
	
	switch(dp)
	{
			case 0:
			case 12:
			case PLC_MDBS_ASCII:
			{
				sprintf(count,"mdbscmd_cnt%s",nvram_safe_get("chn"));
				sprintf(name,"mdbscmd_list%s",nvram_safe_get("chn"));
#ifdef HAVE_FF6251100081521B
		sprintf(tabhead, "plc name,sysid,plc addr,funcode,start addr,data count,data type,data id,change report");
#elif HAVE_FF62536000162198_2
		sprintf(tabhead, "proportion,limit,plc addr,funcode,start addr,data count,data type,data id,change report");
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
        sprintf(tabhead, "groupID,plc addr,funcode,start addr,data count,data type,data id,change report");
#elif HAVE_FF625310004168A1_AKS
		sprintf(tabhead, "deviceID,plc addr,funcode,start addr,data count,data type,data id,change report");
#elif HAVE_FF9020230208426O
		sprintf(tabhead, "plc addr,funcode,start addr,data count,data type,data id,threshold,threshold_condition,eventyp,change report");
#elif HAVE_FF62544000359005
		sprintf(tabhead, "plc addr,funcode,start addr,data count,data type,data id,eqpId,change report");
#elif HAVE_FF9020210511VNRB_ROUERT
		sprintf(tabhead, "plc addr,funcode,start addr,data count,rdwr,data type,data id,change report");
#elif HAVE_FF6253300011388E
		sprintf(tabhead, "plc addr,funcode,start addr,data count,rdwr,data type,data id,change report");
#elif HAVE_FF77300000086E5A_RELAY
		sprintf(tabhead, "relay,funcode,start addr,data count,data type,data id,change report");
#elif HAVE_FF2620220721BP5V
		sprintf(tabhead, "plc addr,funcode,start addr,data count,data type,data id,threshold id,threshold value");
#else
		sprintf(tabhead, "plc addr,funcode,start addr,data count,data type,data id,change report");
#endif
				break;
			}
			case 8:
			case 9:
			{
				sprintf(count,"dlt645_cnt%s",nvram_safe_get("chn"));
				sprintf(name,"dlt645_cmd%s",nvram_safe_get("chn"));
#ifdef HAVE_FF6251100081521B
		sprintf(tabhead, "plc name,sysid,plc addr,data type,data fmt,,rdwr,data id,change report");
#elif HAVE_FF9020230208426O
		sprintf(tabhead, "plc addr,data type,data fmt,,rdwr,data id,threshold,threshold_condition,eventyp,change report");
#elif HAVE_FF3620220217P3WK
		sprintf(tabhead, "groupID,plc addr,data type,data fmt,,rdwr,data id,change report");
#elif HAVE_FF62544000359005
		sprintf(tabhead, "plc addr,data type,data fmt,,rdwr,data id,eqpId,change report");
#elif HAVE_FF2620220721BP5V
		sprintf(tabhead, "plc addr,data type,data fmt,,rdwr,data id,threshold id,threshold value");
#else
		sprintf(tabhead, "plc addr,data type,data fmt,,rdwr,data id,change report");
#endif
				break;
			}
			case 41:
			{
				sprintf(count,"mbus_cnt%s",nvram_safe_get("chn"));
				sprintf(name,"mbus_cmd%s",nvram_safe_get("chn"));
				#ifdef HAVE_FF6251100081521B
					sprintf(tabhead, "plc name,sysid,lead_num,datanam,instrument_type,plc addr,vendor code,control code,data length,data type,data id,change report");
				#else
					sprintf(tabhead, "plc addr,datanam,instrument_type,rdwr,data id,change report");
				#endif

				break;
	}
	#ifdef HAVE_FF052023111658JO
	case PLC_SNMP:
	{
		sprintf(count, "snmp_cnt%s", nvram_safe_get("chn"));
		sprintf(name, "snmp_cmd%s", nvram_safe_get("chn"));
		sprintf(tabhead, "plc addr,snmp oid,snmp ro,data count,data id,snmp rw");
		break;
	}
	#endif
	default:
			{
				if(SIEMENS_PLC_S7200_PPI_Match(plctype))
				{
					sprintf(count,"s7_200_cmd_cnt%s",nvram_safe_get("chn"));
					sprintf(name,"s7_200_cmd%s",nvram_safe_get("chn"));
#ifdef HAVE_FF6251100081521B
					sprintf(tabhead, "plc name,sysid,plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#elif HAVE_FF9020230208426O
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,threshold,threshold_condition,eventyp,change report");
#elif HAVE_FF3620220217P3WK
					sprintf(tabhead, "groupID,plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#elif HAVE_FF62544000359005
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,eqpId,change report");
#else
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#endif
				}
				else if(MITSUBSHI_PLC_Type_Match(plctype))
				{
					sprintf(count,"fx1s_cmd_cnt%s",nvram_safe_get("chn"));
					sprintf(name,"fx1s_cmd%s",nvram_safe_get("chn"));
#ifdef HAVE_FF6251100081521B
					sprintf(tabhead, "plc name,sysid,plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#elif HAVE_FF9020230208426O
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,threshold,threshold_condition,eventyp,change report");
#elif HAVE_FF3620220217P3WK
					sprintf(tabhead, "groupID,plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#elif HAVE_FF62544000359005
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,eqpId,change report");
#else
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#endif
				}
				else if(LS_XGB_CNET_plc_match(plctype))
				{
					sprintf(count,"ls_cmd_cnt%s",nvram_safe_get("chn"));
					sprintf(name,"ls_cmd%s",nvram_safe_get("chn"));
#ifdef HAVE_FF6251100081521B
					sprintf(tabhead, "plc name,sysid,plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#elif HAVE_FF9020230208426O
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,threshold,threshold_condition,eventyp,change report");
#elif HAVE_FF3620220217P3WK
					sprintf(tabhead, "groupID,plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#elif HAVE_FF62544000359005
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,eqpId,change report");
#else
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#endif
				}
				else if(SIEMENS_PLC_Type_Match(plctype))
				{
					sprintf(count,"s7_300_cmd_cnt%s",nvram_safe_get("chn"));
					sprintf(name,"s7_300_cmd%s",nvram_safe_get("chn"));
#ifdef HAVE_FF6251100081521B
					sprintf(tabhead, "plc name,sysid,plc addr,data type,addr type,addr index,start addr,rdwr,data count,data id,change report");
#elif HAVE_FF9020230208426O
					sprintf(tabhead, "plc addr,data type,addr type,addr index,start addr,rdwr,data count,data id,threshold,threshold_condition,eventyp,change report");
#elif HAVE_FF3620220217P3WK
					sprintf(tabhead, "groupID,plc addr,data type,addr type,addr index,start addr,rdwr,data count,data id,change report");
#elif HAVE_FF62544000359005
					sprintf(tabhead, "plc addr,data type,addr type,addr index,start addr,rdwr,data count,data id,eqpId,change report");
#else
					sprintf(tabhead, "plc addr,data type,addr type,addr index,start addr,rdwr,data count,data id,change report");
#endif
				}
				else if(dp==40)
				{
					sprintf(count,"opcua_cnt%s",nvram_safe_get("chn"));
					sprintf(name,"opcua_cmd%s",nvram_safe_get("chn"));
#ifdef HAVE_FF6251100081521B
					sprintf(tabhead, "plc addr,sysid,data type,NsIndex,IdentfierType,Identfier,NodeClass,data id,change report");
#elif HAVE_FF9020230208426O
					sprintf(tabhead, "plc addr,data type,NsIndex,IdentfierType,Identfier,data id,threshold,threshold_condition,eventyp,change report");
#elif HAVE_FF3620220217P3WK
					sprintf(tabhead, "groupID,plc addr,data type,NsIndex,IdentfierType,Identfier,data id,change report");
#elif HAVE_FF62544000359005
					sprintf(tabhead, "plc addr,data type,NsIndex,IdentfierType,Identfier,data id,eqpId,change report");
#else
					sprintf(tabhead, "plc addr,data type,NsIndex,IdentfierType,Identfier,data id,change report");
#endif
				}
				else {
					sprintf(count,"tm200_cnt%s",nvram_safe_get("chn"));
					sprintf(name,"tm200_cmd%s",nvram_safe_get("chn"));
#ifdef HAVE_FF6251100081521B
					sprintf(tabhead, "plc name,sysid,plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#elif HAVE_FF9020230208426O
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,threshold,threshold_condition,eventyp,change report");
#elif HAVE_FF3620220217P3WK
					sprintf(tabhead, "groupID,plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#elif HAVE_FF62544000359005
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,eqpId,change report");
#else
					sprintf(tabhead, "plc addr,data type,addr type,start addr,rdwr,data count,data id,change report");
#endif
				}
				
				break;
			}
			
		}

		
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "name=%s, count=%s\n", name, count);
}
void get_nvram_data(int chn, char *filename)
{
	int i = 0;
	
	char count[64]="";
	char name[64]="";
	char tablehead[256]="";
	get_cur_point_table(chn, count, name, tablehead);
		
	FILE *fp = fopen(filename, "w");
	if(!fp) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "open %s fail!!\n", filename);
	}

	while(strcmp(nvram_param[i].name, "NULL")) {
		char nvname[64]="";
		sprintf(nvname, "%s%d",nvram_param[i].name, chn);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "name:%s,mode:%d, chn=%d\n", nvname, nvram_param[i].mode, chn);
		if(nvram_param[i].mode==0) {
			//fprintf(fp, "%s,%s,,,,,,\r\n", nvname, nvram_safe_get(nvname));
			fprintf(fp, "%s,%s,,,,,,\r\n", nvram_param[i].name, nvram_safe_get(nvname));
		}else if(nvram_param[i].mode==1) {
			//if(chn>6) {
				if(strstr(nvname, "tcpdev_list")) {
					char tcpdevtablehd[64]="";
#ifdef HAVE_FF77300000086E5A_RELAY
					sprintf(tcpdevtablehd, "Addr,relay,ip address,port,,,");
#else
					sprintf(tcpdevtablehd, "plc addr,ip address,port,,,");
#endif
					//fprintf(fp, "%s<table>,,,,,,,%s\r\n", nvname, "");
					fprintf(fp, "%s<table>,,,,,,,%s\r\n", nvram_param[i].name, "");
					fprintf(fp, "%s\r\n", tcpdevtablehd);
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nvname=%s",nvname);
					#ifdef HAVE_FF7220200404H394_ROUERT_COM
					store_point_table_sq_mqtt(fp, nvname,chn);
					#else
					store_point_table(fp, nvname);
					#endif
					//fprintf(fp, "%s</table>,,,,,,,%s\r\n", nvname, "");
					fprintf(fp, "%s</table>,,,,,,,%s\r\n", nvram_param[i].name, "");
				}
			//}
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "name:%s,nvname:%s\n", name, nvname);
			if(!strcmp(nvname, name)) {
				//fprintf(fp, "%s<table>,,,,,,,%s\r\n", nvname, "");
				fprintf(fp, "%s<table>,,,,,,,%s\r\n", nvram_param[i].name, "");
				fprintf(fp, "%s\r\n", tablehead);
				#ifdef HAVE_FF7220200404H394_ROUERT_COM
				store_point_table_sq_mqtt(fp, nvname,chn);
#elif HAVE_FF2620220721BP5V
				if (strstr(nvname, "mdbscmd_list"))
				{
					char threshold[30] = "";
					sprintf(threshold, "threshold_mdbs_chn%d", chn);
					FF2620220721BP5V_store_point_table(fp, nvname, threshold);
				}
				else if (strstr(nvname, "dlt645_cmd"))
				{
					char threshold[30] = "";
					sprintf(threshold, "threshold_dlt645_chn%d", chn);
					FF2620220721BP5V_store_point_table(fp, nvname, threshold);
				}
				else
				{
					store_point_table(fp, nvname);
				}

				#else
				store_point_table(fp, nvname);
				#endif
				//fprintf(fp, "%s</table>,,,,,,,%s\r\n", nvname, "");
				fprintf(fp, "%s</table>,,,,,,,%s\r\n", nvram_param[i].name, "");
			}
#ifdef HAVE_FF2620220721BP5V
			if (strstr(nvname, "hainay_subdev_list"))
			{
				fprintf(fp, "%s<table>,,,,,,,%s\r\n", nvram_param[i].name, "");
				fprintf(fp, "%s\r\n", hainayun_tabhead);
				store_point_table(fp, nvname);
				fprintf(fp, "%s</table>,,,,,,,%s\r\n", nvram_param[i].name, "");
			}
#endif
		}
		i++;
	}

	fclose(fp);
}

void operation_dataid_switch(char *in, char *out)
{
	char *p = in;
	char *p0 = p;
	
	while(p=strstr(p, "#38;")) {
		strncpy(out+strlen(out), p0, p-p0);
		p+=strlen("#38;");
		p0 = p;
		
	}
	strcat(out, p0);
	
}

int judge_data_fmt(int dp, char *buf)
{
	int reterr = 0;
	char datatype[10]="";
	char *p = buf;
	switch(dp){
		case 0:
		case 12:
		{
#ifdef HAVE_FF6251100081521B
		strsep(&p,",");
		strsep(&p,",");
#elif HAVE_FF62536000162198_2
		strsep(&p,",");
		strsep(&p,",");
#elif HAVE_FF1620210517M635
        strsep(&p,",");
#elif HAVE_FF62535000239393_ROUERT
		strsep(&p,",");
#elif HAVE_FF625310004168A1_AKS
		strsep(&p,",");
#endif
			strsep(&p,",");
			strsep(&p,",");
			strsep(&p,",");
			strsep(&p,",");
			strcpy(datatype,strsep(&p,","));
			break;
		}
	case 1:
	case 4:
	case 3:
	case 7:
	case 10:
	case 11:
	case 13:
	case 14:
	case 15:
	case 16:
	case 17:
	case 18:
	case 19:
	case 20:
	case 21:
	case 22:
	case 23:
	case 24:
	case 25:
	case 26:
	case 27:
	{
			strsep(&p,",");
			strcpy(datatype,strsep(&p,","));
			break;
		}
	};

	if(atoi(datatype)>15) {
		reterr = 1;
	}
	
	return reterr;
}

void cmdlistname_skip_num(unsigned char *in, char *out)
{

	int i = 0;	

	while(strcmp(nvram_param[i].name, "NULL")) {
		if(strstr(in, nvram_param[i].name))
			strcpy(out, nvram_param[i].name);
		i++;
	}
}

int get_csv_data()
{
	FILE *fp = fopen("/tmp/root/cfg.csv", "r");

	if(!fp) return -1;

	char buf[1024] = "";
#ifdef HAVE_FF2620220721BP5V
	int issubdev = 0;
#endif
	int istable = 0;
	int istable_end = 0;
	char cmdlist[MAXLEN]="";
	char cmdlistname[48]="";
	int chn = 0;
	char count[64]="";
	char name[64]="";
	int dp = 0;
	int newcnt = 0;
	while(fgets(buf,sizeof(buf), fp)) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "%s\n", buf);
		if(strstr(buf,"<table>")) {
			istable = 1;
			
			memset(cmdlist, 0, sizeof(cmdlist));
			char *p = buf;
			memset(cmdlistname, 0, sizeof(cmdlistname));
			strcpy(cmdlistname, strsep(&p, ","));
			int len = strlen(cmdlistname);
			
			int len1 = strlen("<table>");
			cmdlistname[len-len1]='\0';
			fgets(buf,sizeof(buf), fp);
			int len2 = strlen(cmdlistname);
			chn = atoi(nvram_safe_get("chn"));
			memset(count, 0, sizeof(count));
			memset(name, 0, sizeof(name));
			char tab[128]="";

			if(strstr(cmdlistname, "tcpdev_list")) {
				sprintf(count,"tcpdev_cnt%s",nvram_safe_get("chn"));
				sprintf(name,"tcpdev_list%s",nvram_safe_get("chn"));
			}else {
#ifdef HAVE_FF2620220721BP5V
				if (strstr(cmdlistname, "hainay_subdev_list"))
				{
					issubdev = 1;
					sprintf(count, "hainay_subdev_cnt%s", nvram_safe_get("chn"));
					sprintf(name, "hainay_subdev_list%s", nvram_safe_get("chn"));
				}
				else
				{
					get_cur_point_table(chn, count, name, tab);
				}
#else
				get_cur_point_table(chn, count, name, tab);
#endif
			}
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "cmdlistname[len2-1]=%c, chn=%d\n",cmdlistname[len2-1], chn);
			
		}
		else if(strstr(buf,"</table>")) {
			istable = 0;
			//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nvram set %s\n", cmdlistname);
			//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "=%s\n", cmdlist);
			char tmp[64] = "";
			cmdlistname_skip_num(cmdlistname, tmp);
			char nvname_chn[64]="";
			sprintf(nvname_chn, "%s%s", tmp, nvram_safe_get("chn"));
			data_set(nvname_chn, cmdlist);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nvram set %s\n", nvname_chn);
			char cnt_str[12]="";
			sprintf(cnt_str, "%d", newcnt);
			nvram_set(count, cnt_str);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nvram set %s=%s", count, cnt_str);
			newcnt = 0;
#ifdef HAVE_FF2620220721BP5V
			issubdev = 0;
#endif
		}else {
			if(istable) {
				int len = strlen(buf);
				buf[len-2]='\0';
				#ifdef HAVE_FF7220200404H394_ROUERT_COM
				if((chn==1&&nvram_match("devtyp1","0"))||(chn==2&&nvram_match("devtyp2","0"))||(chn==3&&nvram_match("devtyp3","0"))||(chn==4&&nvram_match("devtyp4","0"))||(chn==5&&nvram_match("devtyp5","0"))||(chn==7&&nvram_match("devtyp7","12"))){
				
					analysis_data_type(buf,chn);
					sprintf(buf,"%s",databuf_new);
				}
				#endif
#ifdef HAVE_FF2620220721BP5V
				if (issubdev == 0)
				{
					if (dp == 0 | dp == 8)
					{
						char *tmp_buf[] = {buf};
						truncate_list(tmp_buf, chn, dp);
					}
				}
				else
				{
					char *p = buf;
					char addr[10] = "";
					char product_code[128] = "";
					char device_code[128] = "";
					strcpy(addr, strsep(&p, ","));
					strcpy(product_code, strsep(&p, ","));
					strcpy(device_code, strsep(&p, ","));

					char tmp_line[256] = "";
					sprintf(tmp_line, "%s,%s,%s,", addr, product_code, device_code);
					strcpy(buf, tmp_line);
				}

#endif
				strcat(cmdlist, buf);
				strcat(cmdlist, " ");
				newcnt++;
				/*if(judge_data_fmt(dp,buf)) {
					fclose(fp);
					return -1;
				}*/
			}else {
				if(!strstr(buf,",")) return;
				char *p = buf;
				char nvname[48]="";
				char nvvalue[128]="";
				strcpy(nvname, strsep(&p, ","));
				strcpy(nvvalue, strsep(&p, ","));
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nvram set %s=%s\n", nvname, nvvalue);
				if(strstr(nvname,"devtyp")) {
					dp = atoi(nvvalue);
				}
				char tmp[64] = "";
				cmdlistname_skip_num(nvname, tmp);
				char nvname_chn[64]="";
				sprintf(nvname_chn, "%s%s", tmp, nvram_safe_get("chn"));
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nvram set %s=%s\n",nvname_chn, nvvalue);
				nvram_set(nvname_chn, nvvalue);
				
			}
		}
		memset(buf, 0, sizeof(buf));
		
	}

	fclose(fp);
	return 0;
}

int system_call(char *cmdline)
{
    char command[512];
    int rc = 0;
    FILE *fp;

    sprintf(command,"%s", cmdline);
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "CMD:%s",cmdline);
    fp = popen(command, "r");
    if (NULL == fp) {
        perror("popen err");
        //exit(1); 
    }

    rc = pclose(fp);
    if (-1 == rc) {
        perror("close file failure");
        //exit(1); 
    }

    return rc;
}

void smtgw_cmd_points_out(struct mime_handler *handler, char *path, webs_t wp,
		 char *query)
{

	char localfile[64]="";
	char remotefile[64]="";
	char chn[4] = "";
	strcpy(chn, nvram_safe_get("chn"));

	char devtyp[24]="";
	sprintf(devtyp, "devtyp%s", chn);
	char filename[64]="";
	time_t timep;
	struct tm *p;
	time(&timep);
	p=localtime(&timep);
	if(nvram_match("usecsv", "1")) {
		if((atoi(chn)>=1)&&(atoi(chn)<=5)) {
		sprintf(filename, "%04d%02d%02d%02d%02d_com%d_FFbox_list.csv",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, 
			p->tm_hour, p->tm_min,  atoi(chn));
		}else {
			sprintf(filename, "%04d%02d%02d%02d%02d_eth%d_FFbox_list.csv",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, 
				p->tm_hour, p->tm_min, get_idx_by_chn_num(nvram_safe_get("chn")));
		}
	}else {
		if((atoi(chn)>=1)&&(atoi(chn)<=5)) {
			sprintf(filename, "%04d%02d%02d%02d%02d_com%d_FFbox_list",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, 
				p->tm_hour, p->tm_min,  atoi(chn));
		}else {
			sprintf(filename, "%04d%02d%02d%02d%02d_eth%d_FFbox_list",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, 
				p->tm_hour, p->tm_min, get_idx_by_chn_num(nvram_safe_get("chn")));
		}
	}

	char str[2000]="";

	sprintf(str,"%s",getenv("LD_LIBRARY_PATH"));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "str:%s\n", str);

	sprintf(localfile, "/tmp/%s", filename);
	get_nvram_data(atoi(chn), localfile);

	sprintf(remotefile,"%s.xls", filename);

	char localxls[128]="";
	sprintf(localxls,"/tmp/%s.xls", filename);
	char cmd[128]="";
	sprintf(cmd,"xls_write %s",localfile);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "%s", cmd);
	system_call(cmd);

	if(nvram_match("usecsv", "1")) {
		do_file_attach(handler, localfile, wp, query, filename);
	}else {
		do_file_attach(handler, localxls, wp, query, remotefile);
	}

	return;
}

void export_data_pack(FILE *fp, char *file)
{
	FILE *f = fopen(file, "r");
	if(!f) {
		APP_TRACE("[%s](%d)open file %s fail", __func__, __LINE__, file);
		return;
	}
	char buf[128]="";
	while (fgets(buf, sizeof(buf), f)) {
		fprintf(fp, "%s", buf);
	}
	fclose(f);
}

void export_history_data(FILE *fp)
{
	int i=0;
	int cnt = atoi(nvram_safe_get("centercnt"));
	for(i=0;i<cnt;i++) {
		char export_data_store_lock[32]="";
		sprintf(export_data_store_lock, "data_store_lock%d", i+1);
		char store_mode[32]="";
		sprintf(store_mode, "store_mode%d", i+1);
		char export_dir[48]="";
		char filestr[48]="";
		sprintf(filestr, "FF_EXDATA_C%d_", i+1);
		if(nvram_match(store_mode,"1")) {
			strcpy(export_dir, "/tmp/root");
		}
		else {
			strcpy(export_dir, "/tmp/sda1/ffdata_bak");
		}
		DIR *dir;
		struct dirent *d;
		dir = opendir(export_dir);
	        if (!dir)
	        {
	                APP_TRACE("[%s](%d)cannot open dir %s", __func__, __LINE__, export_dir);
	                return -1;
	        }
		while ((d = readdir(dir)) != NULL)
		{
			if (strstr(d->d_name, filestr))
			{
				int cnt = 10;
				while(nvram_match(export_data_store_lock,"1")&&cnt--) sleep(1);
				nvram_set(export_data_store_lock, "1");
				char file[64]="";
				sprintf(file, "%s/%s", export_dir, d->d_name);
				export_data_pack(fp,  file);
				nvram_unset(export_data_store_lock);
				unlink(file);
			}
		}
		closedir(dir);
	
		
	}
}

void smtgw_history_data_out(struct mime_handler *handler, char *path, webs_t wp,
							 char *query)
{

	char localfile[64] = "";
	char remotefile[64] = "";

	char filename[64] = "";
	time_t timep;
	struct tm *p;
	time(&timep);
	p = localtime(&timep);
	sprintf(filename, "%04d%02d%02d%02d%02d_FFbox_History.CSV", p->tm_year + 1900, p->tm_mon + 1, p->tm_mday,
			p->tm_hour, p->tm_min);
	sprintf(localfile, "/tmp/sda1/%s", filename);
	// get_nvram_data(atoi(chn), localfile);
	FILE *fp = fopen(localfile, "w");
	if (!fp)
	{
		APP_TRACE("open %s fail!!\n", filename);
		return;
	}

	fprintf(fp, "KEY,VALUE,TIME\r\n");
	export_history_data(fp);
	fclose(fp);

	do_file_attach(handler, localfile, wp, query, filename);

	unlink(localfile);

	return;
}

int smtgw_data_point_table_get_timestamp(char *timedate)
{
	time_t timep;

	struct tm *p, pp;
	time(&timep);
	//timep -= 8 * 3600;

	localtime_r(&timep, &pp);
	p = &pp;

	return sprintf(timedate, "%04d%02d%02d%02d%02d%02d", p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec);
}

int smtgw_get_file_contex(char *filename, char **contex)
{
	struct stat buf;
	int fd = open(filename, O_RDONLY);
	APP_TRACE("[%s](%d)open %s", __func__, __LINE__, filename);
	if(fd<0) return 0;
	fstat(fd, &buf);
	APP_TRACE("file %s size:%lu\n ", filename, buf.st_size);
	if(buf.st_size>0) {
		*contex = (char *)malloc(buf.st_size+1);
		memset(*contex,0,buf.st_size+1);
		read(fd, *contex, buf.st_size);
		//APP_TRACE("contex =%s\n", *contex);
	}
	close(fd);
	return buf.st_size;
}

void smtgw_data_point_table_int_to_buf(int datalen, unsigned char *buf)
{
	buf[3] =datalen;
	buf[2] =datalen>>8;
	buf[1] =datalen>>16;
	buf[0] =datalen>>24;
}

void smtgw_nvram_config_data_out(struct mime_handler *handler, char *path, webs_t wp, char *query)
{

#define GW_CONFIG_FILE "/tmp/gw_config"
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	
	char localfile[64] = "";
	char remote_file[64] = "";
	system("smtgw nvram_value_get");

	char timestamp[32]="";
	char *contex = NULL;
	smtgw_data_point_table_get_timestamp(timestamp);
	sprintf(localfile, "/tmp/config_%s_%s", nvram_safe_get("SN"), timestamp);
	sprintf(remote_file, "config_%s_%s", nvram_safe_get("SN"), timestamp);
	unsigned int filesize = smtgw_get_file_contex(GW_CONFIG_FILE, &contex);
		
	if(contex) {
		FILE *newfp = fopen(localfile,"wb");
		APP_TRACE("get  file size:%lu", filesize);
		if(newfp) {
			unsigned char  len_buf[4]="";
			smtgw_data_point_table_int_to_buf(filesize, len_buf);
			fwrite(len_buf, 1, 4, newfp);
			fwrite(contex, 1, filesize, newfp);
			fclose(newfp);
		}
		free(contex);
	}
	unlink(GW_CONFIG_FILE);
	
	do_file_attach(handler, localfile, wp, query, remote_file);

	unlink(localfile);

	return;
}

void smtgw_data_point_table_contex_parser(unsigned char *buf, unsigned int len)
{
	int idx = 0;
	int nvcnt = 0;
	while(idx<len) {
		int nvname_length = buf[idx++];
		char nvname[128]="";
		memcpy(nvname, buf+idx, nvname_length);idx+=nvname_length;
		int nvval_length = buf[idx++];
		nvval_length = nvval_length*256+buf[idx++];
		nvval_length = nvval_length*256+buf[idx++];
		nvval_length = nvval_length*256+buf[idx++];
		char nvvalue[1024*1024]="";
		memcpy(nvvalue, buf+idx, nvval_length);idx+=nvval_length;
		//APP_TRACE("nvname_length:%d, nvval_length:%d\n", nvname_length, nvval_length);
		if(nvval_length<1024) {
			APP_TRACE("%s=%s\n", nvname, nvvalue);
		}
		nvram_set(nvname, nvvalue);
		nvcnt++;
	}
	nvram_commit();
	APP_TRACE("total:%d\n", nvcnt);
}

int smtgw_config_restore(char *config_file)
{
	char *contex = NULL;
	int ret = 0;

	int filesize = smtgw_get_file_contex(config_file, &contex);
	if(contex&&filesize) {
		unsigned char len_buf[4]="";
		memcpy(len_buf, contex, 4);
		int filelen = len_buf[0];
		filelen = filelen*256+len_buf[1];
		filelen = filelen*256+len_buf[2];
		filelen = filelen*256+len_buf[3];
		APP_TRACE("length:%d\n", filelen);
		if(filesize!=filelen+4) {
			APP_TRACE("length no match!!!\n");
		}
		else {
			smtgw_data_point_table_contex_parser((unsigned char *)contex+4, filelen);
			ret =1;
		}
		free(contex);
	}

	return ret;
}

void smtgw_config_file_in(char *url, webs_t wp, int len, char *boundary)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	char buf[1024];
	smtgw_cfg_import_ret =0;

	//restore_ret = EINVAL;
#ifdef HAVE_REGISTER
	if (!isregistered_real()) {
		return;
	}
#endif

	/*
	 * Look for our part 
	 */
	while (len > 0) {
		if (!wfgets(buf, MIN(len + 1, sizeof(buf)), wp))
			return;
		len -= strlen(buf);
		if (!strncasecmp(buf, "Content-Disposition:", 20)) {
			if (strstr(buf, "name=\"file\"")) {
				break;
			}
		}
	}
	/*
	 * Skip boundary and headers 
	 */
	while (len > 0) {
		if (!wfgets(buf, sizeof(buf), wp))
			return;
		len -= strlen(buf);
		if (!strcmp(buf, "\n") || !strcmp(buf, "\r\n"))
			break;
	}

	APP_TRACE("upgrade: ...... bin file len=%d, boundary:%s", len,boundary);
	int skiplen = strlen(boundary)+8;
	
	// fprintf (stderr, "file write");
	unsigned short count;
	
	FILE *fp = fopen("/tmp/gwrestore.bin", "wb");
	
	char *mem = malloc(len);
	int size = BUFSIZ;
	#ifdef HAVE_HTTPS
	int total = len;
	char szBuf[BUFSIZ];
	extern int do_ssl;
	if(do_ssl){
		while(total > 0){
			if (size > total)
				size = total;
			count = wfread(szBuf, 1, size, wp);

			total -= count;
			safe_fwrite(szBuf, 1, count, fp);
			
		}
	} else
	#endif
	{
	wfread(mem, len, 1, wp);
	fwrite(mem, len-skiplen, 1, fp);

	}
	fclose(fp);

	smtgw_cfg_import_ret =smtgw_config_restore("/tmp/gwrestore.bin");
	
	//eval("rm", "-f", "/tmp/gwrestore.bin");
	chdir("/www");
}

void smtgw_config_file_import_cgi(struct mime_handler *handler, char *path, webs_t wp,
		   char *query)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	if (0 == smtgw_cfg_import_ret)
	{
		do_ej(handler, "smtgw_ca_fail.asp", wp, NULL);
	}
	else
	{
		do_ej(handler, "smtgw_ca_succ_v25.asp", wp, NULL);

	}
}

void smtgw_iec104_points_out(struct mime_handler *handler, char *path, webs_t wp,
		 char *query)
{

	char localfile[64]="";
	char remotefile[64]="";

	char iec104points[32]="";
	sprintf(iec104points,"iec104points%s", nvram_safe_get("datasvrchn"));
	
	
	char filename[64]="";
	time_t timep;
	struct tm *p;
	time(&timep);
	p=localtime(&timep);
	sprintf(filename, "%04d%02d%02d%02d%02d_FFbox",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, 
			p->tm_hour, p->tm_min);
	sprintf(localfile, "/tmp/%s", filename);
	//get_nvram_data(atoi(chn), localfile);
	FILE *fp = fopen(localfile, "w");
	if(!fp) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "open %s fail!!\n", filename);
		return;
	}
	fprintf(fp,"<Upstream>\r\n");
#ifdef HAVE_EDGE_CALC
	fprintf(fp,"Data Name,Data ID, Data Address,Data type, Coefficient, Offset\r\n");
#elif HAVE_FF77300000086E5A_RELAY
        fprintf(fp,"Channel,Addr,Relay,Data Name,Data Address,Data type\r\n");
#else
	fprintf(fp,"Data ID,Data address,Data type\r\n");
#endif
	store_point_table(fp, iec104points);
	fprintf(fp,"</Upstream>\r\n");
	fprintf(fp, "<DownLoadsetting>\r\n");
	fprintf(fp, "Data ID,Data address\r\n");
	store_point_table(fp, "iec104_set_points");
	fprintf(fp, "</DownLoadsetting>\r\n");
#ifdef HAVE_EDGE_CALC
	fprintf(fp,"<Edge calc>\r\n");
	fprintf(fp,"Calculation formula,Data address\r\n");
	store_point_table(fp, "calcpts");
	fprintf(fp,"</Edge calc>\r\n");
#endif
	fclose(fp);

	sprintf(remotefile,"%s.xls", filename);

	char localxls[128]="";
	sprintf(localxls,"/tmp/%s.xls", filename);
	char cmd[128]="";
	sprintf(cmd,"xls_write %s",localfile);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "%s", cmd);
	system_call(cmd);
		
	do_file_attach(handler, localxls, wp, query, remotefile);
	
	return;
}

void smtgw_numerical_computation_out(struct mime_handler *handler, char *path, webs_t wp,
		 char *query)
{

	char localfile[64]="";
	char remotefile[64]="";

	char numcompt[32]="";
	sprintf(numcompt,"numcompt");
	
	char filename[64]="";
	time_t timep;
	struct tm *p;
	time(&timep);
	p=localtime(&timep);
	sprintf(filename, "%04d%02d%02d%02d%02d_numcompt",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, 
			p->tm_hour, p->tm_min);
	sprintf(localfile, "/tmp/%s", filename);
	//get_nvram_data(atoi(chn), localfile);
	FILE *fp = fopen(localfile, "w");
	if(!fp) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "open %s fail!!\n", filename);
		return;
	}
	
	if(nvram_match("language","chinese_simplified")) {
		unsigned char name[64]={0xE6,0x95,0xB0,0xE6,0x8D,0xAE,0x49,0x44};
		unsigned char name_type[64]={0xE6,0x95,0xB0,0xE6,0x8D,0xAE,0x49,0x44,0x28,0xE4,0xB8,0x8A ,0xE6,0x8A,0xA5,0x29};
		unsigned char rptplcval[64]={0xE4,0xB8,0x8A,0xE6,0x8A,0xA5,0x50,0x4C,0x43,0xE5,0x80,0xBC};
		unsigned char numcompt_type[64]={0xE8,0xBF,0x90,0xE7,0xAE,0x97,0xE7,0xB1,0xBB,0xE5,0x9E,0x8B};
		unsigned char upper_limit[64]={0xE6,0x95,0xB0 ,0xE5,0x80,0xBC ,0xE4,0xB8,0x8A ,0xE9,0x99,0x90 ,0x28 ,0xE5,0xA2,0x9E ,0xE7,0x9B,0x8A ,0x29};
		unsigned char lower_limit[64]={0xE6,0x95,0xB0, 0xE5,0x80,0xBC, 0xE4,0xB8,0x8B ,0xE9,0x99,0x90 ,0x28 ,0xE5,0x81,0x8F ,0xE7,0xA7,0xBB,0x29};
		unsigned char scale_upper[64]={0xE6,0xAF,0x94 ,0xE4,0xBE,0x8B ,0xE4,0xB8,0x8A ,0xE9,0x99,0x90};
		unsigned char scale_lower[64]={0xE6,0xAF,0x94 ,0xE4,0xBE,0x8B ,0xE4,0xB8,0x8B ,0xE9,0x99,0x90};
#ifdef HAVE_QCA9531
		fprintf(fp, "Data Name,Data ID, Data Address,Data type, Coefficient, Offset\r\n");
#else
		fprintf(fp, "%s,%s,%s,%s,%s,%s,%s,%s\r\n", name, name_type, rptplcval, numcompt_type, upper_limit, lower_limit, scale_upper, scale_lower);
#endif
	}
	else {
		fprintf(fp,"Data Name,Data ID, Data Address,Data type, Coefficient, Offset\r\n");
	}
	store_point_table(fp, numcompt);
	
	fclose(fp);

	sprintf(remotefile,"%s.xls", filename);

	char localxls[128]="";
	sprintf(localxls,"/tmp/%s.xls", filename);
	char cmd[128]="";
	sprintf(cmd,"xls_write %s",localfile);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "%s", cmd);
	system_call(cmd);

	if (nvram_match("usecsv", "1"))
	{
		sprintf(remotefile, "%s.csv", filename);
		do_file_attach(handler, localfile, wp, query, remotefile);
	}
	else
	{
		do_file_attach(handler, localxls, wp, query, remotefile);
	}
	
	return;
}

#ifdef HAVE_FF77202203077N74

int ks_get_file_contex(char *filename, char **contex)
{
	struct stat buf;
	int fd = open(filename, O_RDONLY);
	
	if(fd<0) return 0;
	fstat(fd, &buf);
	APP_TRACE("file %s size:%lu\n ", filename, buf.st_size);
	if(buf.st_size>0) {
		*contex = (char *)malloc(buf.st_size+1);
		memset(*contex,0,buf.st_size+1);
		read(fd, *contex, buf.st_size);
		//APP_TRACE("contex =%s\n", *contex);
	}
	close(fd);
	return buf.st_size;
}

int ks_file_write(char *filename, unsigned char *buf, int len)
{
	FILE *fp = fopen(filename, "wb");
	if (fp == NULL)
	{
		APP_TRACE("open file %s err!!!", filename);
		return 0;
	}

	fwrite(buf, len, 1, fp);

	fclose(fp);

	return 1;
}

void ks_file_swich(unsigned char *buf, int len, char *out)
{
	ks_file_write("/tmp/root/tmp.ks", buf,  len);

}
#endif

void do_mqtt_ca_update_post(char *url, webs_t wp, int len, char *boundary)
{
	int i=0;
	char buf[1024]={0};
	int datelen = 0;
	int skiplen;
	int cnt = 0, f = 0;
	char filename[64]="";
	int type;
	char nvca[64]="";

	/*
	 * Look for our part 
	 */
	while (len > 0) {
		if (!wfgets(buf, MIN(len + 1, sizeof(buf)), wp)) {
			
			return;
		}
		if (f) {
			cnt++;
			if (cnt == 3) {
				char fwld[2] = "";
				strncpy(fwld, buf, 1);
				nvram_set("ca_type", fwld);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "ca_type:%s", fwld);
				type = atoi(fwld);
			}
				
		}
		len -= strlen(buf);
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "read head buf:%s",  buf);
		if (!strncasecmp(buf, "Content-Disposition:", 20)) {
			char *p0, *p;
			
			p = strstr(buf, "name=\"ca_type\"");
			if (p) {
				cnt++;
				f = 1;
				
			}
			p = strstr(buf, "filename=");
			if (p) {
				char filename[128] = "";
				p+=strlen("filename=");
				p+=1;
				p0 = p;
				while (*p!='"')p++;
				strncpy(filename, p0, p-p0);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "filename:%s", filename);
				nvram_set("filename", filename);
				
			}
			if (strstr(buf, "name=\"file\"")) {
				break;
			}

		}
	}
	
	/*
	 * Skip boundary and headers 
	 */
	while (len > 0) {
		if (!wfgets(buf, sizeof(buf), wp)) {
			
			return;
		}
		len -= strlen(buf);
		if (!strcmp(buf, "\n") || !strcmp(buf, "\r\n"))
		{
			//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "httpd read:%s", buf);
			break;
		}
	}

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "upgrade: ...... bin file len=%d, boundary:%s", len,boundary);
	skiplen = strlen(boundary)+8;
	 int datasvrchn = atoi(nvram_default_get("datasvrchn", "1"));

	if (type == 1)
	{
		#ifdef HAVE_FF2820220530I7RW
		sprintf(filename, "/tmp/upload-ca%d.pem", datasvrchn);
		sprintf(nvca, "ca_pem%d", datasvrchn);
		#else
		sprintf(filename, "/tmp/ca.pem");
		sprintf(nvca, "ca_pem");
		#endif
	}
	else if (type == 2)
	{
		#ifdef HAVE_FF2820220530I7RW
		sprintf(filename, "/tmp/upload-client%d.pem", datasvrchn);
		sprintf(nvca, "client_pem%d", datasvrchn);
		#else
		sprintf(filename, "/tmp/client.pem");
		sprintf(nvca, "client_pem");
		#endif
	}
	else if (type == 3)
	{
		#ifdef HAVE_FF2820220530I7RW
		sprintf(filename, "/tmp/upload-clientKey%d.pem", datasvrchn);
		sprintf(nvca, "client_key_pem%d", datasvrchn);
		#else
		sprintf(filename, "/tmp/clientKey.pem");
		sprintf(nvca, "client_key_pem");
		#endif
	}

	FILE *fp = fopen(filename, "wb");
	if (fp == NULL)
	{
		return;
	}

	char *mem = malloc(len);
	if(NULL!=mem)
	{
		wfread(mem, len, 1, wp);
		char tmpbuf[10000] = "";
		if (len - skiplen < sizeof(tmpbuf))
		{
#ifdef HAVE_FF77202203077N74
			ks_file_swich(mem, len - skiplen, tmpbuf);
#else
			memcpy(tmpbuf, mem, len - skiplen);
#endif
			nvram_set(nvca, tmpbuf);
		}
		fwrite(mem, len - skiplen, 1, fp);
		fclose(fp);
		free(mem);
		mem=NULL;
	}

	chdir("/www");
}

void do_opc_ca_update_post(char *url, webs_t wp, int len, char *boundary)
{
	int i=0;
	char buf[1024]={0};
	int datelen = 0;
	int skiplen;
	int ca_type = 0;
	char filename[64]="";

	/*
	 * Look for our part 
	 */
	while (len > 0) {
		if (!wfgets(buf, MIN(len + 1, sizeof(buf)), wp)) {
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "wfgets:fial");
			return;
		}
		len -= strlen(buf);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "read head buf:%s",  buf);
		char *p0, *p;
		p = strstr(buf, "opc_up_ser_ca");
		if (p) {
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "find file opc_up_ser_ca");
			ca_type = 1;
		}

		p = strstr(buf, "opc_up_ca");
		if (p) {
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "find file opc_up_ca");
			ca_type = 2;
		}

		p = strstr(buf, "opc_up_key");
		if (p) {
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "find file opc_up_key");
			ca_type = 3;
		}
		if (!strncasecmp(buf, "Content-Disposition:", 20)) {

			p = strstr(buf, "filename=");
			if (p) {
				char filename[128] = "";
				p+=strlen("filename=");
				p+=1;
				p0 = p;
				while (*p!='"')p++;
				strncpy(filename, p0, p-p0);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "filename:%s", filename);
				nvram_set("filename", filename);
				
			}
			if (strstr(buf, "name=\"cafile\"")) {
				break;
			}

		}
	}
	
	/*
	 * Skip boundary and headers 
	 */
	while (len > 0) {
		if (!wfgets(buf, sizeof(buf), wp)) {
			
			return;
		}
		len -= strlen(buf);
		if (!strcmp(buf, "\n") || !strcmp(buf, "\r\n"))
		{
			//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "httpd read:%s", buf);
			break;
		}
	}

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "upgrade: ...... bin file len=%d, boundary:%s", len,boundary);
	skiplen = strlen(boundary)+8;

	char ca_query[32]="";

	if(ca_type == 1){
		char *chn = nvram_safe_get("chn");
		char *opc_dev = nvram_safe_get("opc_dev");
		sprintf(ca_query,"opc_ua_ser_cert_%s_%s",chn, opc_dev);
	}else if(ca_type == 2){
		sprintf(ca_query,"opc_ua_cert");
	}else if(ca_type == 3){
		sprintf(ca_query,"opc_ua_key");
	}
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "set nvram name:%s", ca_query);

	unsigned char *mem = malloc(len);
	if(NULL!=mem){
		wfread(mem, len, 1, wp);
		if(ca_type){
			int ulDataLen = len - skiplen;
			char* hex_str = malloc(ulDataLen*2+1);
			int i;
			for( i = 0;i<ulDataLen;i++){
				sprintf(hex_str+2*i,"%02X",mem[i]);
			}
			hex_str[ulDataLen*2]='\0';
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s\n",hex_str);
			nvram_set(ca_query, hex_str);
			free(hex_str);
		}
	}
	free(mem);
	mem=NULL;
	chdir("/www");
}


void do_smtgw_ca_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{
#ifdef HAVE_SMTGW_V25
	do_ej(handler, "smtgw_ca_succ_v25.asp", wp, NULL);
#else
	do_ej(handler, "smtgw_ca_succ.asp", wp, NULL);	
#endif
}

void do_opc_ca_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{
#ifdef HAVE_SMTGW_V25
	do_ej(handler, "opc_ca_succ_v25.asp", wp, NULL);
#else
	do_ej(handler, "smtgw_ca_succ.asp", wp, NULL);	
#endif
}


void do_smtgw_write_post(char *url, webs_t wp, int len, char *boundary)
{

	
	char buf[1024] = {0};

	char *p = NULL, *pp = NULL;
	wfread(buf, 1, len, wp);
	
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "url=%s, buf:%s", url, buf);
				
	char *p0;

	char idx_str[64]="";
	
	p = strstr(buf,"=");
	p0 = p+strlen("=");
	while(*p!='\0') p++;
	strncpy(idx_str, p0, p-p0);
	nvram_unset("plc_write_ret");
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "param str:%s", idx_str);

	nvram_set("s7_200_write", idx_str);
	
	
	chdir("/www");
}

void do_smtgw_write_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{

	unsigned char buf[4096]="";

	int cnt = 10*100;
	while(cnt--) {
		if(nvram_match("s7_200_write_ret","1")) {
			websWrite(wp, "OK");
			
			return;
		}else {
			;
		}
		usleep(10000);
	}
	
	websWrite(wp, "Timeout");
}

int check_dataid_exsit(char *dataid)
{
	int chncnt = atoi(nvram_safe_get("chnlistcnt"));
	int i ;

	int same_id = 0;

	for(i=1;i<=chncnt;i++) {
		char chn_en[32]="";
		sprintf(chn_en,"chn_en%d",i);
		char devtyp[32]="";
		sprintf(devtyp,"devtyp%d",i);
		char word[256]="";
		char *next;
		if(nvram_match(chn_en,"1")&&modbus_plc_type_match(nvram_safe_get(devtyp))) {
			char mdbs_cmd[64]="";
			sprintf(mdbs_cmd,"mdbscmd_list%d", i);	
			char devlist[100000]="";
			strcpy(devlist, nvram_safe_get(mdbs_cmd));
			foreach(word, devlist, next) {
				char *port = word;
				char dataname[DATA_ID_LEN]="";
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "word:%s", word);
				if(get_delimiter_cnt(word, ',')<10) {
					continue;
				}
				strsep(&port, ",");
				strsep(&port, ",");
				strsep(&port, ",");
				strsep(&port, ",");
				strsep(&port, ",");
				strsep(&port, ",");
				strsep(&port, ",");
				strcpy(dataname,strsep(&port, ","));
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "check_dataid:%s", dataname);
				if(!strcmp(dataname,dataid)) {
					same_id++;
				}
			}
		}
	}
	if(same_id>0) {
		return 1;
	}
	else {
		return 0;
	}
}

void do_plc_write_post(char *url, webs_t wp, int len, char *boundary)
{

	
	char buf[1024] = {0};

	char *p = NULL, *pp = NULL;
	wfread(buf, 1, len, wp);
	
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "url=%s, buf:%s", url, buf);

	if(p=strstr(buf, "writecmd=")) {
		p+=strlen("writecmd=");
		char dataid[DATA_ID_LEN]="";
		strcpy(dataid, p);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "dataid:%s", dataid);
		if(check_dataid_exsit(dataid)) {
			nvram_set("plc_write_ret","1");
		}
		else {
			nvram_set("plc_write_ret","0");
		}
	}
	else {
				
		char *p0;
		char idx_str[64]="";
		
		p = strstr(buf,"=");
		p0 = p+strlen("=");
		while(*p!='\0') p++;
		strncpy(idx_str, p0, p-p0);
		nvram_unset("plc_write_ret");
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "param str:%s", idx_str);

		nvram_set("plc_write", idx_str);
	}
	
	
	chdir("/www");
}



void do_plc_write_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{

	unsigned char buf[4096]="";

	int cnt = 10*100;
	while(cnt--) {
		if(strlen(nvram_safe_get("plc_write_ret"))>0) {
			if(nvram_match("plc_write_ret","0")) {
				websWrite(wp, "OK");
			}else {
				websWrite(wp, "exsit");
			}
			nvram_unset("plc_write_ret");
			return;
		}
		usleep(10000);
	}
	
	websWrite(wp, "Timeout");
}

void do_iec_write_post(char *url, webs_t wp, int len, char *boundary)
{

	
	char buf[1024] = {0};

	char *p = NULL, *pp = NULL;
	wfread(buf, 1, len, wp);
	
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "url=%s, buf:%s", url, buf);
				
	char *p0;

	char idx_str[64]="";
	
	p = strstr(buf,"=");
	p0 = p+strlen("=");
	while(*p!='\0') p++;
	strncpy(idx_str, p0, p-p0);
	nvram_unset("iec_write_ret");
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "param str:%s", idx_str);

	nvram_set("iec_write", idx_str);
	
	
	chdir("/www");
}
void do_iec_write_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{

	unsigned char buf[4096]="";

	int cnt = 10*100;
	while(cnt--) {
		if(nvram_match("iec_write_ret","1")) {
			websWrite(wp, "OK");
			
			return;
		}else {
			;
		}
		usleep(10000);
	}
	
	websWrite(wp, "Timeout");
}

int import_iec104_points_tab(char *file, char *flag_start, char *flag_end)
{
	int cnt = 0;
	char cntstr[12]="";
	char buf[128]="";
	int ispoint = 0;
	char tmpbuf[280000]="";
	
	FILE *fp = fopen(file, "r");
	if(!fp) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "open %s err\n", file);
		return-1;
	}

	while(fgets(buf,sizeof(buf), fp)) {
		if(strstr(buf,flag_start)) {
			fgets(buf,sizeof(buf), fp);
			ispoint = 1;
			
		}else if(strstr(buf,flag_end)) {
			break;
		}else {
			if(ispoint) {
				int len = strlen(buf);
				buf[len-2]='\0';
				
				strcat(tmpbuf, buf);
				strcat(tmpbuf, " ");
				cnt++;
			}
		}
	}

	if(cnt==0) {
		fclose(fp);
		return 0;
	}
	
	sprintf(cntstr,"%d", cnt);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "iec104 points cnt=%s\n", cntstr);
	if(!strcmp(flag_start,"<Upstream>")) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nvram set iec104points, iec104pointscnt\n");
		char iec104points[32]="";
		sprintf(iec104points,"iec104points%s", nvram_safe_get("datasvrchn"));
		char iec104pointscnt[32]="";
		sprintf(iec104pointscnt,"iec104pointscnt%s", nvram_safe_get("datasvrchn"));
		nvram_set(iec104points,tmpbuf);
		nvram_set(iec104pointscnt,cntstr);
	}
	else if (!strcmp(flag_start, "<DownLoadsetting>"))
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nvram set iec104_set_points iec104_set_pointscnt\n");
		nvram_set("iec104_set_points",tmpbuf);
		nvram_set("iec104_set_pointscnt",cntstr);
	}
#ifdef HAVE_EDGE_CALC
	else if (!strcmp(flag_start,"<Edge calc>")) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "nvram set calcpts calccnt\n");
		nvram_set("calcpts",tmpbuf);
		nvram_set("calccnt",cntstr);
	}
#endif
	fclose(fp);
	return 0;
}


int numcmpt_import_tab(char *file)
{
	int cnt = 0;
	char cntstr[12]="";
	char buf[128]="";
	int ispoint = 0;
	char tmpbuf[280000]="";
	
	FILE *fp = fopen(file, "r");
	if(!fp) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "open %s err\n", file);
		return-1;
	}

	fgets(buf,sizeof(buf), fp);
	while(fgets(buf,sizeof(buf), fp)) {
		int len = strlen(buf);
		buf[len-2]='\0';
		strcat(tmpbuf, buf);
		strcat(tmpbuf, " ");
		cnt++;
	}

	if(cnt==0) {
		fclose(fp);
		return 0;
	}
	
	sprintf(cntstr,"%d", cnt);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "numcompt_cnt=%s\n", cntstr);
	
	nvram_set("numcompt",tmpbuf);
	nvram_set("numcompt_cnt",cntstr);
	
	fclose(fp);
	return 0;
}


void do_smtgw_points_cfg_post(char *url, webs_t wp, int len, char *boundary)
{

	char buf[1024];
	char buf1[2048] = {0};
	smtgw_cfg_import_ret = 0;
	int f = 0;

	/*
	 * Look for our part 
	 */
	while (len > 0) {
		if (!wfgets(buf, MIN(len + 1, sizeof(buf)), wp))
			return;
		len -= strlen(buf);
		if (!strncasecmp(buf, "Content-Disposition:", 20)) {
			if (strstr(buf, "name=\"file\"")) {
				break;
			}
		}
	}
	/*
	 * Skip boundary and headers 
	 */
	while (len > 0) {
		if (!wfgets(buf, sizeof(buf), wp))
			return;
		len -= strlen(buf);
		if (!strcmp(buf, "\n") || !strcmp(buf, "\r\n"))
			break;
	}

	// fprintf (stderr, "file write");
	unsigned short count;
	FILE *fp = NULL;
	if(nvram_match("usecsv","1")) {
		fp = fopen("/tmp/root/cfg.csv", "wb");
	}else {
		fp = fopen("/tmp/root/cfg.xls", "wb");
	}
	
	char *mem = malloc(len);
	wfread(mem, len, 1, wp);
	
	fwrite(mem, len-strlen(boundary)-8, 1, fp);
	fclose(fp);
	if (mem) {
		free(mem);
	}

	if(!nvram_match("usecsv","1")) {
		char cmd[128]="";
		sprintf(cmd,"xls_read /tmp/root/cfg.xls");
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "%s", cmd);
		system(cmd);
	}
	if(get_csv_data()<0) {
		smtgw_cfg_import_ret =0;
	}else {
		smtgw_cfg_import_ret =1;
	}
	

	chdir("/www");
}

void do_iec104_pointstab_cfg_post(char *url, webs_t wp, int len, char *boundary)
{

	char buf[1024];
	char buf1[2048] = {0};
	smtgw_cfg_import_ret = 0;
	int f = 0;

	/*
	 * Look for our part 
	 */
	while (len > 0) {
		if (!wfgets(buf, MIN(len + 1, sizeof(buf)), wp))
			return;
		len -= strlen(buf);
		if (!strncasecmp(buf, "Content-Disposition:", 20)) {
			if (strstr(buf, "name=\"file\"")) {
				break;
			}
		}
	}
	/*
	 * Skip boundary and headers 
	 */
	while (len > 0) {
		if (!wfgets(buf, sizeof(buf), wp))
			return;
		len -= strlen(buf);
		if (!strcmp(buf, "\n") || !strcmp(buf, "\r\n"))
			break;
	}

	// fprintf (stderr, "file write");
	unsigned short count;
	FILE *fp = fopen("/tmp/root/cfg.xls", "wb");
	char *mem = malloc(len);
	wfread(mem, len, 1, wp);
	
	fwrite(mem, len-strlen(boundary)-8, 1, fp);
	fclose(fp);
	if (mem) {
		free(mem);
	}

	char cmd[128]="";
	sprintf(cmd,"xls_read /tmp/root/cfg.xls");
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "%s", cmd);
	system(cmd);

	int ret = import_iec104_points_tab("/tmp/root/cfg.csv", "<Upstream>", "</Upstream>");
	ret += import_iec104_points_tab("/tmp/root/cfg.csv", "<DownLoadsetting>", "</DownLoadsetting>");
#ifdef HAVE_EDGE_CALC
	ret+=import_iec104_points_tab("/tmp/root/cfg.csv", "<Edge calc>", "</Edge calc>");
#endif
	if(ret<0) {
		smtgw_cfg_import_ret =0;
	}else {
		smtgw_cfg_import_ret =1;
		nvram_commit();
	}
	
	chdir("/www");
}

void do_numcmpt_import_post(char *url, webs_t wp, int len, char *boundary)
{

	char buf[1024];
	char buf1[2048] = {0};
	smtgw_cfg_import_ret = 0;
	int f = 0;

	/*
	 * Look for our part 
	 */
	while (len > 0) {
		if (!wfgets(buf, MIN(len + 1, sizeof(buf)), wp))
			return;
		len -= strlen(buf);
		if (!strncasecmp(buf, "Content-Disposition:", 20)) {
			if (strstr(buf, "name=\"file\"")) {
				break;
			}
		}
	}
	/*
	 * Skip boundary and headers 
	 */
	while (len > 0) {
		if (!wfgets(buf, sizeof(buf), wp))
			return;
		len -= strlen(buf);
		if (!strcmp(buf, "\n") || !strcmp(buf, "\r\n"))
			break;
	}

	// fprintf (stderr, "file write");
	unsigned short count;
	FILE *fp = NULL;
	if(nvram_match("usecsv","1")) {
		fp = fopen("/tmp/root/cfg.csv", "wb");
	}else {
		fp = fopen("/tmp/root/cfg.xls", "wb");
	}
	
	char *mem = malloc(len);
	wfread(mem, len, 1, wp);
	
	fwrite(mem, len-strlen(boundary)-8, 1, fp);
	fclose(fp);
	if (mem) {
		free(mem);
	}

	if(!nvram_match("usecsv","1")) {
		char cmd[128]="";
		sprintf(cmd,"xls_read /tmp/root/cfg.xls");
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "%s", cmd);
		system(cmd);
	}
	if(numcmpt_import_tab("/tmp/root/cfg.csv")<0) {
		smtgw_cfg_import_ret =0;
	}else {
		smtgw_cfg_import_ret =1;
	}
	

	chdir("/www");
}


void do_smtgw_points_cfg_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{
	if(0==smtgw_cfg_import_ret)
	{
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "zigbee_upgrade: file max than 300K, fial");
		do_ej(handler, "smtgw_ca_fail.asp", wp, NULL);
	}
	else
	{
#ifdef HAVE_SMTGW_V25
		do_ej(handler, "smtgw_ca_succ_v25.asp", wp, NULL);
#else
		do_ej(handler, "smtgw_ca_succ.asp", wp, NULL);
#endif
		
	}
	//websDone(wp, 200);
}

void do_data_points_import_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{
	if(0==smtgw_cfg_import_ret)
	{
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "zigbee_upgrade: file max than 300K, fial");
		do_ej(handler, "smtgw_ca_fail.asp", wp, NULL);
	}
	else
	{
		do_ej(handler, "datapoint_import_succ.asp", wp, NULL);
		
	}
	//websDone(wp, 200);
}

typedef struct data_node_s{
	char incnum[10];
#ifdef HAVE_FF6251100081521B
	char devname[64];
	char devname_inc[64];
	char sysid[64];
	char sysid_inc[64];
#elif HAVE_FF62536000162198_2
	char gwSn[64];
	char gwSn_inc[64];
	char limit[32];
	char limit_inc[32];
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
	char groupID[32];
	char groupID_inc[32];
#elif HAVE_FF62535000239393_ROUERT
	char service_name[64];
	char service_name_inc[64];
#elif HAVE_FF625310004168A1_AKS
	char deviceID[64];
	char deviceID_inc[64];
#endif
	char plcaddr[32];
	char plcaddr_inc[32];
	char datatype[10];
	char startaddr[32];
	char startaddr_inc[32];
	char rdwr[10];
	char datanum[10];
	char dataid[64];
	char dataid_inc[10];
	char rgsttype[32];
	char rgstval[32];
#ifdef HAVE_NXZL_MBUS
	char lead_num[10];
	char datanam[32];
	char instrument_type[10];
	char vendor_code[10];
	char control_code[10];
	char datalength[10];
#endif
	unsigned char dataid_mode[2];
#ifdef HAVE_FF9020230208426O
	unsigned char threshold[64];
	unsigned char threshold_condition[64];
	unsigned char eventyp[2];
#endif
#ifdef HAVE_FF7120200623S31L
	char point[64];
#endif
#ifdef HAVE_FF3620220217P3WK
	unsigned char threshold[64];
	unsigned char threshold_condition[64];
	unsigned char reporttopic[128];
#endif
#ifdef HAVE_FF62544000359005
	unsigned char eqpId[128];
#endif
}data_node_t;

typedef struct data_numcmp_node_s{
	char incnum[10];
	char dataid[64];
	char dataid_inc[10];
	char datatype[32];
	char datatp_inc[10];
	
}data_numcmp_node_t;
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET) || defined(HAVE_FF2220220408RFBP)
typedef struct subdev_numcmp_node_s{
	char incnum[10];
#if defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
    char subdev_groupID[32];
	char subdev_groupID_inc[10];
#endif
	char sub_prokey[128];
	char sub_prokey_inc[10];
	char devaddr[32];
	char devaddr_inc[10];
	char sub_name[128];
	char sub_name_inc[10];
    char sub_key[128];
	char sub_key_inc[10];
	
}subdev_numcmp_node_t;
#endif
void nvram_add_count(char *count, int inc)
{
	int orgcnt = atoi(nvram_safe_get(count));
	orgcnt+=inc;
	char cntstr[10]="";
	sprintf(cntstr, "%d", orgcnt);
	nvram_set(count, cntstr);
}
#ifdef  HAVE_FF67202004049FRB_GET_DATA
void set_data_name(char *in,  int idx, char *out)
{
	if(idx==0) {
		strcpy(out, in);
		return;
	}
	char tmpbuf[64]="";
	int len = strlen(in);
	int i = len;
	char *p = in;
	
	while(in[i--]!='_');
	char *p0 = in+i+1;
	char index[12]="";
	char name[48]="";
	strcpy(index, p0+1);
	strncpy(name, p, p0-p+1);
	
	sprintf(tmpbuf,"%s%d", name, atoi(index)+idx);
	memcpy(out,tmpbuf, strlen(tmpbuf));
	
}
#endif

typedef enum{
	BASE_DECIMAL=0,//?????
	BASE_OCTAL,//?????
	BASE_HEX,//???????
}ADDRESS_BASE;//???????

typedef struct{
	char *pAddressType;//???????
	char *randStr;//?????��
	int isNeedAddressIndex;//?????????????
	ADDRESS_BASE baseAddress;
}REG_INFO;

typedef enum {
	DATA_BIT=0,
	DATA_WORD,
	DATA_DWORD,
	DATA_STRING,
}DATA_TYPE;

DATA_TYPE data_type(unsigned char typ)
{
	if(typ==0||typ==1) {
		return DATA_BIT;
	}
	else if(typ==2||typ==3||typ==8||typ==10||typ==12) {
		return DATA_WORD;
	}
	else if(typ==7){
		return DATA_STRING;
	}
	else {
		return DATA_DWORD;
	}
	return DATA_WORD;
}

int hex2dec(char *in)
{
	int i = 0;
	int len = strlen(in);

	unsigned int sum = 0;
	while(i<len) {
		if((in[i]<='9')&&(in[i]>='0')) {
			unsigned int ch = in[i]-'0';
			sum = sum*16+ch;
			
		}else if((in[i]<='f')&&(in[i]>='a')) {
			unsigned int ch = in[i]-'a';
			sum = sum*16+ch+10;
		}else if((in[i]<='F')&&(in[i]>='A')) {
			unsigned int ch = in[i]-'A';
			sum = sum*16+ch+10;
		}
		
		i++;
	}

	return sum;
}

int hex2oct(char *in)
{
	int i = 0;
	int len = strlen(in);

	unsigned int sum = 0;
	while(i<len) {
		if((in[i]<='7')&&(in[i]>='0')) {
			unsigned int ch = in[i]-'0';
			sum = sum*8+ch;
		}
		
		i++;
	}

	return sum;
}

int comm_plc_get_address(char *rgsttype, REG_INFO *p, int cnt, char *addrstr, unsigned char *basetype)
{
	int i = 0;
	while(i<cnt) {
		if(!strcmp(rgsttype, p->pAddressType)) {
			if(p->baseAddress==BASE_HEX) {
				*basetype = p->baseAddress;
				return hex2dec(addrstr);
			}else if(p->baseAddress==BASE_OCTAL){
				*basetype = p->baseAddress;
				return hex2oct(addrstr);
			}else {
				*basetype = p->baseAddress;
				return atoi(addrstr);
			}
		}
		p++;
		i++;
	}
	return atoi(addrstr);
}

int MITSUBISHI_Q02_Get_Address(char *rgsttype, char *addrstr, unsigned char type, unsigned char *basetype)
{
	REG_INFO *p;
	int cnt = 0;

	const REG_INFO c_Mitsubishi_Q02_bit[] = {
		{"DY", "7FF", 0, BASE_HEX},
		{"DX", "7FF", 0, BASE_HEX},
		{"SB", "3FF", 0, BASE_HEX},
		{"CC", "512"},
		{"CS", "512"},
		{"S", "8192"},
		{"TC", "512"},
		{"TS", "512"},
		{"B", "7FF", 0, BASE_HEX},
		{"V", "1023"},
		{"F", "1023"},
		{"L", "2047"},
		{"M", "61439"},
		{"Y", "7FF", 0, BASE_HEX},
		{"X", "7FF", 0, BASE_HEX},
		{"SM", "1023"},
	};

	const REG_INFO c_Mitsubishi_Q02_16bit[] = {
		{"R", "2097151"},
		{"SN", "23087"},
		{"ZR", "1042431"},
		{"Z", "9"},
		{"SW", "3FF", 0, BASE_HEX},
		{"CN", "511"},
		{"TN", "511"},
		{"W", "7FF", 0, BASE_HEX},
		{"D", "11136"},
		{"SD", "1023"},
	};

	if(type==0) {
		p=c_Mitsubishi_Q02_bit;
		cnt = sizeof(c_Mitsubishi_Q02_bit)/sizeof(c_Mitsubishi_Q02_bit[0]);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "bit cnt:%d", cnt);
	}else {
		p = c_Mitsubishi_Q02_16bit;
		cnt = sizeof(c_Mitsubishi_Q02_16bit)/sizeof(c_Mitsubishi_Q02_16bit[0]);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "16bit cnt:%d", cnt);
	}

	return comm_plc_get_address(rgsttype, p, cnt, addrstr, basetype);
	
	
}


int MITSUBISHI_FX3U_ENET_Get_Address(char *rgsttype, char *addrstr, unsigned char type, unsigned char *basetype)
{
	REG_INFO *p;
	int cnt=0;

	const REG_INFO c_FX3UENET_bit[] = {
		{"S", "4095"},
		{"D_b", "0.0~~17999.15"},
		{"SM", "8000~~8511"},
		{"C", "255"},
		{"T", "511"},
		{"M", "7999"},
		{"Y", "377",0,BASE_OCTAL},
		{"X", "377",0,BASE_OCTAL},
	};

	
	if(type==0) {
		p=c_FX3UENET_bit;
		cnt = sizeof(c_FX3UENET_bit)/sizeof(c_FX3UENET_bit[0]);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "bit cnt:%d", cnt);
	}

	return comm_plc_get_address(rgsttype, p, cnt, addrstr, basetype);
	
}

int MITSUBISHI_FX5U_Get_Address(char *rgsttype, char *addrstr, unsigned char type, unsigned char *basetype)
{
	REG_INFO *p;
	int cnt=0;

	const REG_INFO c_Mitsubishi_FX5U_eth_bit[] = {
		{"X", "177777", 0, BASE_OCTAL},
		{"Y", "177777", 0, BASE_OCTAL},
		{"M", "65535"},
		{"SM", "65535"},
		{"L", "65535"},
		{"F", "65535"},
		{"B", "FFFF", 0, BASE_HEX},
		{"TS", "65535"},
		{"TC", "65535"},
		{"SS", "65535"},
		{"SC", "65535"},
		{"CS", "65535"},
		{"CC", "65535"},
		{"SB", "FFFF", 0, BASE_HEX},
		{"S", "65535"},
		{"LCS", "65535"},
		{"LCC", "65535"},
	};

	const REG_INFO c_Mitsubishi_FX5U_eth_16bit[] = {
		{"R", "65535"},
		{"Z", "65535"},
		{"CN", "65535"},
		{"SN", "65535"},
		{"TN", "65535"},
		{"SW", "FFFF", 0, BASE_HEX},
		{"W", "FFFF", 0, BASE_HEX},
		{"SD", "65535"},
		{"D", "65535"},
	};

	const REG_INFO c_Mitsubishi_FX5U_eth_32bit[] = {
		{"LZ", "1"},
		{"LCN", "393216"},
		{"R", "65535"},
		{"Z", "65535"},
		{"CN", "65535"},
		{"SN", "65535"},
		{"TN", "65535"},
		{"SW", "FFFF", 0, BASE_HEX},
		{"W", "FFFF", 0, BASE_HEX},
		{"SD", "65535"},
		{"D", "65535"},
	};

	DATA_TYPE typ = data_type(type);
	if(typ==DATA_BIT) {
		p=c_Mitsubishi_FX5U_eth_bit;
		cnt = sizeof(c_Mitsubishi_FX5U_eth_bit)/sizeof(c_Mitsubishi_FX5U_eth_bit[0]);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "bit cnt:%d", cnt);
	}
	else if(typ==DATA_WORD) {
		p=c_Mitsubishi_FX5U_eth_16bit;
		cnt = sizeof(c_Mitsubishi_FX5U_eth_16bit)/sizeof(c_Mitsubishi_FX5U_eth_16bit[0]);
	}
	else {
		p=c_Mitsubishi_FX5U_eth_32bit;
		cnt = sizeof(c_Mitsubishi_FX5U_eth_32bit)/sizeof(c_Mitsubishi_FX5U_eth_32bit[0]);
	}
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "basetype:%d", basetype);
	return comm_plc_get_address(rgsttype, p, cnt, addrstr, basetype);
	
}

int MITSUBISHI_MELSEC_Get_Address(char *rgsttype, char *addrstr, unsigned char type, unsigned char *basetype)
{
	REG_INFO *p;
	int cnt=0;

	const REG_INFO c_SLQnCPU_bit[] = {
		{"DY", "FFFF",0,BASE_HEX},
		{"DX", "FFFF",0,BASE_HEX},
		{"S", "65535"},
		{"SB", "FFFF",0,BASE_HEX},
		{"CC", "65535"},
		{"CS", "65535"},
		{"SC", "65535"},
		{"SS", "65535"},
		{"TC", "65535"},
		{"TS", "65535"},
		{"B", "FFFF",0,BASE_HEX},
		{"V", "65535"},
		{"F", "65535"},
		{"L", "65535"},
		{"SM", "65535"},
		{"M", "65535"},
		{"Y", "FFFF",0,BASE_HEX},
		{"X", "FFFF",0,BASE_HEX},
	};

	const REG_INFO c_SLQnCPU_16bit[] = {
		{"ZR", "FFFF",0,BASE_HEX},
		{"R", "65535"},
		{"Z", "65535"},
		{"CN", "65535"},
		{"SN", "65535"},
		{"TN", "65535"},
		{"SW", "FFFF",0,BASE_HEX},
		{"W", "FFFF",0,BASE_HEX},
		{"SD", "65535"},
		{"D", "65535"},
	};

	DATA_TYPE typ = data_type(type);
	if(typ==DATA_BIT) {
		p=c_SLQnCPU_bit;
		cnt = sizeof(c_SLQnCPU_bit)/sizeof(c_SLQnCPU_bit[0]);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "bit cnt:%d", cnt);
	}
	else if(typ==DATA_WORD) {
		p=c_SLQnCPU_16bit;
		cnt = sizeof(c_SLQnCPU_16bit)/sizeof(c_SLQnCPU_16bit[0]);
	}
	else {
		p=c_SLQnCPU_16bit;
		cnt = sizeof(c_SLQnCPU_16bit)/sizeof(c_SLQnCPU_16bit[0]);
	}

	return comm_plc_get_address(rgsttype, p, cnt, addrstr, basetype);
	
}


int MITSUBISHI_Q02U_Get_Address(char *rgsttype, char *addrstr, unsigned char type, unsigned char *basetype)
{
	REG_INFO *p;
	int cnt=0;

	const REG_INFO c_Melsec4C5_bit[] = {
		{"DY", "FFFF", 0, BASE_HEX},
		{"DX", "FFFF", 0, BASE_HEX},
		{"S", "65535"},
		{"SB", "FFFF", 0, BASE_HEX},
		{"CC", "65535"},
		{"CS", "65535"},
		/* {"SC", "65535"},
		 {"SS", "65535"},*/
		{"TC", "65535"},
		{"TS", "65535"},
		{"B", "FFFF", 0, BASE_HEX},
		{"V", "65535"},
		{"F", "65535"},
		{"L", "65535"},
		{"SM", "65535"},
		{"M", "65535"},
		{"Y", "FFFF", 0, BASE_HEX},
		{"X", "FFFF", 0, BASE_HEX},
	};

	const REG_INFO c_Melsec4C5_16bit[] = {
		/*  {"ZR", "FFFF", 0, BASE_HEX},
		  {"R", "65535"},*/
		{"Z", "65535"},
		{"CN", "65535"},
		/*  {"SN", "65535"},*/
		{"TN", "65535"},
		{"SW", "FFFF", 0, BASE_HEX},
		{"W", "FFFF", 0, BASE_HEX},
		{"SD", "65535"},
		{"D", "65535"},
	};

	DATA_TYPE typ = data_type(type);
	if(typ==DATA_BIT) {
		p=c_Melsec4C5_bit;
		cnt = sizeof(c_Melsec4C5_bit)/sizeof(c_Melsec4C5_bit[0]);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "bit cnt:%d", cnt);
	}
	else {
		p=c_Melsec4C5_16bit;
		cnt = sizeof(c_Melsec4C5_16bit)/sizeof(c_Melsec4C5_16bit[0]);
	}
	

	return comm_plc_get_address(rgsttype, p, cnt, addrstr, basetype);
	
}

int MITSUBISHI_FX1N_Get_Address(char *rgsttype, char *addrstr, unsigned char type, unsigned char *basetype)
{
	REG_INFO *p;
	int cnt=0;

	const REG_INFO c_Mitsubishi_FX1N_bit[] = {
		{"S",  "4095"},
		{"C_b", "255"},
		{"T_b", "511"},
		{"SM", "8000~~9999"},
		{"M", "7999"},
		{"Y", "764",0,BASE_OCTAL},
		{"X", "764",0,BASE_OCTAL},
	};

	DATA_TYPE typ = data_type(type);
	if(typ==DATA_BIT) {
		p=c_Mitsubishi_FX1N_bit;
		cnt = sizeof(c_Mitsubishi_FX1N_bit)/sizeof(c_Mitsubishi_FX1N_bit[0]);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "bit cnt:%d", cnt);
	}

	return comm_plc_get_address(rgsttype, p, cnt, addrstr, basetype);
}

int MITSUBISHI_FX3U_3G_Get_Address(char *rgsttype, char *addrstr, unsigned char type, unsigned char *basetype)
{
	REG_INFO *p;
	int cnt=0;

	const REG_INFO c_Mitsubishi_FX3U_FX3G_bit[]={
		{"S", "4095"},
		{"D_bit", "0.0~~127999.F"},
		{"SM", "8000~~9999"},
		{"C_bit", "255"},
		{"T_bit", "511"},
		{"M", "7999"},
		{"Y", "764"},
		{"X", "764"},
	};
	DATA_TYPE typ = data_type(type);
	if(typ==DATA_BIT) {
		p=c_Mitsubishi_FX3U_FX3G_bit;
		cnt = sizeof(c_Mitsubishi_FX3U_FX3G_bit)/sizeof(c_Mitsubishi_FX3U_FX3G_bit[0]);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "bit cnt:%d", cnt);
	}

	return comm_plc_get_address(rgsttype, p, cnt, addrstr, basetype);
}

int PLC_Get_Address(char * rgsttype, char *plctype, data_node_t *dpn, unsigned char *basetype)
{
	typedef struct get_reg_addr {
		unsigned int devtyp;
		int (*get_reg_addr)(char *rgsttype, char *addrstr, unsigned char type, unsigned char *basetype);
	}get_reg_addr_t;


	get_reg_addr_t array[] = {
		{PLC_MITSUBISHI_Q02, MITSUBISHI_Q02_Get_Address},
		{PLC_FX3U_ETH, MITSUBISHI_FX3U_ENET_Get_Address},
		{PLC_FX5U, MITSUBISHI_FX5U_Get_Address},
		{PLC_MITSUBSHI_MELSEC_ETHASCII, MITSUBISHI_MELSEC_Get_Address},
		{PLC_MITSUBSHI_MELSEC_ETHBIN, MITSUBISHI_MELSEC_Get_Address},
		{PLC_MITSUBISHI_Q02U, MITSUBISHI_Q02U_Get_Address},
		{PLC_MITSUBISHI_MELSEC4C_QL, MITSUBISHI_Q02U_Get_Address},
		{PLC_FX1S, MITSUBISHI_FX1N_Get_Address},
		{PLC_FX3U_3G, MITSUBISHI_FX3U_3G_Get_Address},
	};

	int i = 0;
	int cnt = sizeof(array)/sizeof(array[0]);
	for(i=0;i<cnt;i++) {
		if(smtgw_nv_match_int(plctype, array[i].devtyp)) {
			int addr =  array[i].get_reg_addr(rgsttype, dpn->startaddr, atoi(dpn->datatype), basetype);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "basetype:%d", *basetype);
			return addr;
		}
	}
	
	return atoi(dpn->startaddr);
}

void Get_addrtype(char *orgstr, char *tmpaddrtyp)
{

	char *p0=orgstr,*p;
	p= strstr(orgstr, "(");
	if(p) {
		p+=strlen("(");
		strncpy(tmpaddrtyp, p0, p-p0-1);
	}
	else {
		strcpy(tmpaddrtyp, orgstr);
	}
}

unsigned char prvucMBCHAR2BIN( unsigned char ucCharacter )
{
    if( ( ucCharacter >= '0' ) && ( ucCharacter <= '9' ) )
    {
        return ( unsigned char )( ucCharacter - '0' );
    }
    else if( ( ucCharacter >= 'a' ) && ( ucCharacter <= 'f' ) )
    {
        return ( unsigned char )( ucCharacter - 'a' + 0x0A );
    }
    else if( ( ucCharacter >= 'A' ) && ( ucCharacter <= 'F' ) )
    {
        return ( unsigned char )( ucCharacter - 'A' + 0x0A );
    }
    else
    {
        return 0xFF;
    }
}

int str2hex(unsigned char *org, int len, unsigned char *out)
{
	int idx = 0, i = 0;

	while(i<len) {
		out[idx] = prvucMBCHAR2BIN(org[i])*16;i++;
		out[idx] +=prvucMBCHAR2BIN(org[i]);
		i++;
		idx++;
	}
	return idx;
	
}

int get_16bit_hex_address(char *addrstr)
{
	int len = strlen(addrstr);
	if(len>6) return 0;
	if(strstr(addrstr, "0x")||strstr(addrstr, "0X")) {
		unsigned short s;
		unsigned char out[2]="";
		str2hex(addrstr+2, len-2, out);
		s = out[0]*256;
		s+=out[1];
		return s;
	}
	else {
		return atoi(addrstr);
	}
}

int get_oct_address(char *addrstr)
{
	int len = strlen(addrstr);
	
	if(strstr(addrstr, "o")||strstr(addrstr, "O")) {
		unsigned int s=0;
		char *p = addrstr+1;
		int len = strlen(p);
		int i = 0;
		while(i<len) {
			s=s*8+(p[i]-'0');
			i++;
		}
		return s;
	}
	else {
		return atoi(addrstr);
	}
}
#if 1
void modbus_config_batch_add(data_node_t *dpn)
{
	char name[32]="";
	char count[32]="";
	char orgbuf[MAXLEN]="";

	int cnt = atoi(dpn->incnum);
	int i = 0;

#ifdef HAVE_FF6251100081521B
	int devname_inc = atoi(dpn->devname_inc);
	int sysid_inc = atoi(dpn->sysid_inc);
#elif HAVE_FF62536000162198_2
	int gwSn_inc = atoi(dpn->gwSn_inc);
	int limit_inc = atoi(dpn->limit_inc);
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
        int groupID_inc = atoi(dpn->groupID_inc);
#elif HAVE_FF62535000239393_ROUERT
		int service_name_inc = atoi(dpn->service_name_inc);
#elif HAVE_FF625310004168A1_AKS
		int deviceID_inc = atoi(dpn->deviceID_inc);
#endif
	int plcaddr_inc = atoi(dpn->plcaddr_inc);
	int startaddr_inc = atoi(dpn->startaddr_inc);
	int dataid_inc = atoi(dpn->dataid_inc);

	sprintf(count,"mdbscmd_cnt%s",nvram_safe_get("chn"));
	sprintf(name,"mdbscmd_list%s",nvram_safe_get("chn"));
	
	data_get(name, orgbuf, sizeof(orgbuf));
	for(i=0;i<cnt;i++){
#ifdef HAVE_FF6251100081521B
			unsigned char devname_str[64];
			if(devname_inc>0)
			{
				sprintf(devname_str, "%s%d", dpn->devname, i*devname_inc);
			}
			else
			{
				sprintf(devname_str, "%s", dpn->devname);
			}
			unsigned char sysid_str[64];
			if(sysid_inc>0)
			{
				sprintf(sysid_str, "%s%d", dpn->sysid, i*sysid_inc);
			}
			else
			{
				sprintf(sysid_str, "%s", dpn->sysid);
			}
#elif HAVE_FF62536000162198_2
			float gwSn = atof(dpn->gwSn);
			char gwSn_str[12]="";
			if(strlen(orgbuf)+128>=sizeof(orgbuf)) break;
			if(gwSn_inc>0)
			{
				sprintf(gwSn_str, "%.2f", gwSn+gwSn_inc*i);
			}
			else
			{
				sprintf(gwSn_str, "%s", dpn->gwSn);
			}
			float limit = atof(dpn->limit);
			unsigned char limit_str[32];
			if(limit_inc>0)
			{
				sprintf(limit_str, "%.2f", limit+limit_inc*i);
			}
			else
			{
				sprintf(limit_str, "%s", dpn->limit);
			}
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
            int groupID = atoi(dpn->groupID);
            char groupID_str[12]="";
            if(strlen(orgbuf)+128>=sizeof(orgbuf)) break;
            if(groupID_inc>0)
            {
                sprintf(groupID_str, "%d", groupID+groupID_inc*i);
            }
            else
            {
                sprintf(groupID_str, "%s", dpn->groupID);
            }
#elif HAVE_FF62535000239393_ROUERT
			unsigned char service_name_str[64];
			if(service_name_inc>0)
			{
				sprintf(service_name_str, "%s%d", dpn->service_name, i*service_name_inc);
			}
			else
			{
				sprintf(service_name_str, "%s", dpn->service_name);
			}
#elif HAVE_FF625310004168A1_AKS
			unsigned char deviceID_str[64];
			if(deviceID_inc>0)
			{
				sprintf(deviceID_str, "%s%d", dpn->deviceID, i*deviceID_inc);
			}
			else
			{
				sprintf(deviceID_str, "%s", dpn->deviceID);
			}
#endif

				int plcaddr = atoi(dpn->plcaddr);
				char plcaddr_str[12]="";
				if(strlen(orgbuf)+128>=sizeof(orgbuf)) break;
				if(plcaddr_inc>0) {

					sprintf(plcaddr_str, "%d", plcaddr+plcaddr_inc*i);

				}else {
					sprintf(plcaddr_str, "%s", dpn->plcaddr);
				}

				char startaddr_str[12]="";
				char startaddr_id[12]="";
				if(strstr(dpn->startaddr, "0x")||strstr(dpn->startaddr, "0X")) {
					unsigned short startaddr = get_16bit_hex_address(dpn->startaddr);
					
					if(startaddr_inc>0) {
						sprintf(startaddr_str, "0x%04x", startaddr+startaddr_inc*i);
						sprintf(startaddr_id, "%04x", startaddr+startaddr_inc*i);
					}else {
						sprintf(startaddr_str, "%s", dpn->startaddr);
						sprintf(startaddr_id, "%s", dpn->startaddr);
					}
				}
				else if(strstr(dpn->startaddr, "O")||strstr(dpn->startaddr, "o")) {
					unsigned short startaddr = get_oct_address(dpn->startaddr);
					
					if(startaddr_inc>0) {
						sprintf(startaddr_str, "o%o", startaddr+startaddr_inc*i);
						sprintf(startaddr_id, "%o", startaddr+startaddr_inc*i);
					}else {
						sprintf(startaddr_str, "%s", dpn->startaddr);
						sprintf(startaddr_id, "%s", dpn->startaddr);
					}
				}
				else {
					unsigned short startaddr = atoi(dpn->startaddr);
					
					if(startaddr_inc>0) {
						sprintf(startaddr_str, "%d", startaddr+startaddr_inc*i);
						sprintf(startaddr_id, "%d", startaddr+startaddr_inc*i);
					}else {
						sprintf(startaddr_str, "%s", dpn->startaddr);
						sprintf(startaddr_id, "%s", dpn->startaddr);
					}
				}

				unsigned char dataname[64]="";
				if(dataid_inc>0) {
#ifdef  HAVE_FF67202004049FRB_GET_DATA
					set_data_name(dpn->dataid, i, dataname);
#else
					if(dpn->dataid_mode[0]=='0') {
						sprintf(dataname, "%s%d", dpn->dataid, i*dataid_inc);
					}
					else {
						sprintf(dataname, "%s%s", dpn->dataid, startaddr_id);
					}
#endif
				}else {
					sprintf(dataname, "%s", dpn->dataid);
				}
#ifdef HAVE_FF6251100081521B
			strcat(orgbuf, devname_str);
			strcat(orgbuf, ",");
			strcat(orgbuf, sysid_str);
			strcat(orgbuf, ",");
#elif HAVE_FF62536000162198_2
			strcat(orgbuf, gwSn_str);
			strcat(orgbuf, ",");
			strcat(orgbuf, limit_str);
			strcat(orgbuf, ",");
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
            strcat(orgbuf, groupID_str);
			strcat(orgbuf, ",");
#elif HAVE_FF62535000239393_ROUERT
			strcat(orgbuf, service_name_str);
			strcat(orgbuf, ",");
#elif HAVE_FF625310004168A1_AKS
			strcat(orgbuf, deviceID_str);
			strcat(orgbuf, ",");
#endif

				strcat(orgbuf, plcaddr_str);
				strcat(orgbuf, ",");
				strcat(orgbuf, dpn->rgstval);
				strcat(orgbuf, ",");
				strcat(orgbuf, startaddr_str);
				strcat(orgbuf, ",");
				strcat(orgbuf, dpn->datanum);
				strcat(orgbuf, ",");
#if defined(HAVE_FF6253300011388E)||defined(HAVE_FF9020210511VNRB_ROUERT)
			strcat(orgbuf, dpn->rdwr);
			strcat(orgbuf, ",");
#endif
				strcat(orgbuf, dpn->datatype);
				strcat(orgbuf, ",");
				strcat(orgbuf, dataname);
#if defined(HAVE_FF9020230208426O)
			strcat(orgbuf, ",");
			strcat(orgbuf, dpn->threshold);
			strcat(orgbuf, ",");
			strcat(orgbuf, dpn->threshold_condition);
			strcat(orgbuf, ",");
			strcat(orgbuf, dpn->eventyp);
#endif
#ifdef HAVE_FF62544000359005
			strcat(orgbuf, ",");
			strcat(orgbuf, dpn->eqpId);
#endif
#ifdef HAVE_COEF_FF62533000163F5A
				strcat(orgbuf, ",");
				if(atoi(dpn->datatype)==0)
					strcat(orgbuf, "-");
				else 
				strcat(orgbuf, "1.0");
#elif HAVE_COEF_FF62535000873EBE
				strcat(orgbuf, ",");
				strcat(orgbuf, "1.0");
#elif HAVE_ROUERT_FF78500000043BF6
				strcat(orgbuf, ",");
#endif
#ifdef HAVE_FF7120200623S31L
				unsigned char point[64]="";
				if(dataid_inc>0) {
					if(dpn->dataid_mode[0]=='0') {
						sprintf(point, "%s%d", dpn->point, i*dataid_inc);
					}
					else {
						sprintf(point, "%s%s", dpn->point, startaddr_id);
					}
				}else {
					sprintf(point, "%s", dpn->dataid);
				}
				strcat(orgbuf, ",");
				strcat(orgbuf, point);
#endif
#ifdef HAVE_LK
				strcat(orgbuf, ",");
				if(nvram_match("datachange","1"))
					strcat(orgbuf, "1");
#endif
				strcat(orgbuf, " ");

	}
	nvram_add_count(count, cnt);
	data_set(name, orgbuf);
}

void dlt645_config_batch_add(data_node_t *dpn)
{
	char name[32]="";
	char count[32]="";
	char orgbuf[MAXLEN]="";

	int cnt = atoi(dpn->incnum);
	int i = 0;
#ifdef HAVE_FF6251100081521B
	int devname_inc = atoi(dpn->devname_inc);
	int sysid_inc = atoi(dpn->sysid_inc);
#elif HAVE_FF62536000162198_2
	int gwSn_inc = atoi(dpn->gwSn_inc);
	int limit_inc = atoi(dpn->limit_inc);
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
    int groupID_inc = atoi(dpn->groupID_inc);
#elif HAVE_FF62535000239393_ROUERT
    int service_name_inc = atoi(dpn->service_name_inc);
#elif HAVE_FF625310004168A1_AKS
	int deviceID_inc = atoi(dpn->deviceID_inc);
#endif
	int plcaddr_inc = atoi(dpn->plcaddr_inc);
	int startaddr_inc = atoi(dpn->startaddr_inc);
	int dataid_inc = atoi(dpn->dataid_inc);
	
	sprintf(count,"dlt645_cnt%s",nvram_safe_get("chn"));
	sprintf(name,"dlt645_cmd%s",nvram_safe_get("chn"));

	data_get(name, orgbuf, sizeof(orgbuf));		
	for(i=0;i<cnt;i++){
		if(strlen(orgbuf)+128>=sizeof(orgbuf)) break;
				//int plcaddr = atol(dpn->plcaddr);
#ifdef HAVE_FF6251100081521B
		char devname_str[64]="";
		devname_inc = 0;
		if(devname_inc>0)
		{
			//sprintf(devname_str, "%s%d", dpn->devname, i*devname_inc);
		}
		else
		{
			sprintf(devname_str, "%s", dpn->devname);
		}
		char sysid_str[64]="";
		sysid_inc = 0;
		if(sysid_inc>0)
		{
			//sprintf(sysid_str, "%s%d", dpn->sysid, i*sysid_inc);
		}
		else
		{
			sprintf(sysid_str, "%s", dpn->sysid);
		}
#elif HAVE_FF62536000162198_2
		char gwSn_str[64]="";
		gwSn_inc = 0;
		if(gwSn_inc>0)
		{
			//sprintf(devname_str, "%s%d", dpn->devname, i*devname_inc);
		}
		else
		{
			sprintf(gwSn_str, "%s", dpn->gwSn);
		}
		char limit_str[32]="";
		limit_inc = 0;
		if(limit_inc>0)
		{
			//sprintf(devname_str, "%s%d", dpn->devname, i*devname_inc);
		}
		else
		{
			sprintf(limit_str, "%s", dpn->limit);
		}
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
            char groupID_str[32]="";
            groupID_inc = 0;
            if(groupID_inc>0)
            {
                //sprintf(groupID_str, "%s%d", dpn->groupID, i*groupID_inc);
            }
            else
            {
                sprintf(groupID_str, "%s", dpn->groupID);
            }
#elif HAVE_FF62535000239393_ROUERT
            char service_name_str[64]="";
            service_name_inc = 0;
            if(service_name_inc>0)
            {
                //sprintf(service_name_str, "%s%d", dpn->service_name, i*service_name_inc);
            }
            else
            {
                sprintf(service_name_str, "%s", dpn->service_name);
            }
#elif HAVE_FF625310004168A1_AKS
			char deviceID_str[64]="";
			deviceID_inc = 0;
			if(deviceID_inc>0)
			{
				//sprintf(deviceID_str, "%s%d", dpn->deviceID, i*deviceID_inc);
			}
			else
			{
				sprintf(deviceID_str, "%s", dpn->deviceID);
			}
#endif

		char plcaddr_str[16]="";
		plcaddr_inc = 0;
		if(plcaddr_inc>0) {
			//sprintf(plcaddr_str, "%d", plcaddr+plcaddr_inc*i);
		}else {
			sprintf(plcaddr_str, "%s", dpn->plcaddr);
		}
		
		unsigned char dataname[64]="";
		if(dataid_inc>0) {
			if(dpn->dataid_mode[0]=='0') {
				sprintf(dataname, "%s%d", dpn->dataid, i*dataid_inc);
			}
			
		}else {
			sprintf(dataname, "%s", dpn->dataid);
		}
#ifdef HAVE_FF6251100081521B
		strcat(orgbuf, devname_str);
		strcat(orgbuf, ",");
		strcat(orgbuf, sysid_str);
		strcat(orgbuf, ",");
#elif HAVE_FF62536000162198_2
		strcat(orgbuf, gwSn_str);
		strcat(orgbuf, ",");
		strcat(orgbuf, limit_str);
			strcat(orgbuf, ",");
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
            strcat(orgbuf, groupID_str);
			strcat(orgbuf, ",");
#elif HAVE_FF62535000239393_ROUERT
            strcat(orgbuf, service_name_str);
			strcat(orgbuf, ",");
#elif HAVE_FF625310004168A1_AKS
			strcat(orgbuf, deviceID_str);
			strcat(orgbuf, ",");
#endif

		strcat(orgbuf, plcaddr_str);
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->rgstval);
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->datatype);
		strcat(orgbuf, ",");
		strcat(orgbuf, "");
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->rdwr);
		strcat(orgbuf, ",");
		strcat(orgbuf, dataname);
#if defined(HAVE_FF9020230208426O)
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->threshold);
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->threshold_condition);
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->eventyp);
#endif
#ifdef HAVE_FF62544000359005
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->eqpId);
#endif
#ifdef HAVE_COEF_FF62533000163F5A
		strcat(orgbuf, ",");
		if(atoi(dpn->datatype)==0)
			strcat(orgbuf, "-");
		else 
			strcat(orgbuf, "1.0");
#elif HAVE_COEF_FF62535000873EBE
		strcat(orgbuf, ",");
		strcat(orgbuf, "1.0");
#endif
#ifdef HAVE_LK
		strcat(orgbuf, ",");
		if(nvram_match("datachange","1"))
			strcat(orgbuf, "1");
#endif
		strcat(orgbuf, " ");

	}
	nvram_add_count(count, cnt);
	nvram_set(name, orgbuf);			
			
}
int ishexstr(char *in)
{
	int len = strlen(in);
	int i = 0;

	while(i<len) {
		if((in[i]>='A')&&(in[i]<='F')) {
			return 1;
		}else if((in[i]>='a')&&(in[i]<='f')) {
			return 1;
		}
		i++;
	}

	return 0;
}
//flag=1:byte,flag = 0:bit
int get_regst_address(unsigned char *straddr, int flag)
{
        if(strlen(straddr)==0) return 0;

        char *p = straddr;
        char *p0 = p;
        char str1[32]="";
        unsigned char str2[10]="";
        unsigned int rest;

        if(p = strstr(straddr, ".")) {
                //p+=1;
                strncpy(str1, p0, p-p0);
                p+=1;
                p0 = p;

                while(*p != '\0') p++;

                strncpy(str2, p0, p-p0);

                //DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "str1:%s, str2:%s\n", str1, str2);

                if(flag==1) {
                        return atoi(str1);
                }else if(flag==0){
                        if(ishexstr(str2)) {
                                if((str2[0]>='A')&&(str2[0]<='F')) {
                                        return 10+(str2[0]-'A');
                                }else if((str2[0]>='a')&&(str2[0]<='f')) {
                                        return 10+(str2[0]-'a');
                                }
                        }else  {
                                return atoi(str2);
                        }
                }

        }


}


void comm_plc_config_batch_add(data_node_t *dpn)
{
	char name[32]="";
	char count[32]="";
	char orgbuf[MAXLEN]="";
	
	int cnt = atoi(dpn->incnum);
	int i = 0;
#ifdef HAVE_FF6251100081521B
	int devname_inc = atoi(dpn->devname_inc);
	int sysid_inc = atoi(dpn->sysid_inc);
#elif HAVE_FF62536000162198_2
	int gwSn_inc = atoi(dpn->gwSn_inc);
	int limit_inc = atoi(dpn->limit_inc);
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)
    int groupID_inc = atoi(dpn->groupID_inc);
#elif HAVE_FF62535000239393_ROUERT
    int service_name_inc = atoi(dpn->service_name_inc);
#elif HAVE_FF625310004168A1_AKS
	int deviceID_inc = atoi(dpn->deviceID_inc);
#endif
	int plcaddr_inc = atoi(dpn->plcaddr_inc);
	int startaddr_inc = atoi(dpn->startaddr_inc);
	int dataid_inc = atoi(dpn->dataid_inc);

	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	char plctype[20]="";
	strcpy(plctype, nvram_safe_get(devtype));

	if(SIEMENS_PLC_S7200_PPI_Match(plctype)) {
		sprintf(count,"s7_200_cmd_cnt%s",nvram_safe_get("chn"));
		sprintf(name,"s7_200_cmd%s",nvram_safe_get("chn"));
	}
	else if(MITSUBSHI_PLC_Type_Match(plctype))
	{
		sprintf(count,"fx1s_cmd_cnt%s",nvram_safe_get("chn"));
		sprintf(name,"fx1s_cmd%s",nvram_safe_get("chn"));
	}
	else if(LS_XGB_CNET_plc_match(plctype)) {
		sprintf(count,"ls_cmd_cnt%s",nvram_safe_get("chn"));
		sprintf(name,"ls_cmd%s",nvram_safe_get("chn"));
	}
	else if(SIEMENS_PLC_Type_Match(plctype)) {
		sprintf(count,"s7_300_cmd_cnt%s",nvram_safe_get("chn"));
		sprintf(name,"s7_300_cmd%s",nvram_safe_get("chn"));
	}
	else {
		sprintf(count,"tm200_cnt%s",nvram_safe_get("chn"));
		sprintf(name,"tm200_cmd%s",nvram_safe_get("chn"));
	}
	strcpy(orgbuf, nvram_safe_get(name));
	char tmpaddrtyp[32]="";
	Get_addrtype(dpn->rgstval, tmpaddrtyp);
	unsigned char basetype = 0;

	int address =PLC_Get_Address(tmpaddrtyp,plctype, dpn, &basetype);
	int address_bit = 0;
	if(strstr(dpn->startaddr,".")) {
		address = get_regst_address(dpn->startaddr, 0);
		address_bit = 1;
	}
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "basetype:%d", basetype);
	for(i=0;i<cnt;i++){
		if(strlen(orgbuf)+128>=sizeof(orgbuf)) break;
#ifdef HAVE_FF6251100081521B
		int devname = atoi(dpn->devname);
		char devname_str[64]="";

		if(devname_inc>0)
		{
			sprintf(devname_str, "%s%d", dpn->devname, i*devname_inc);
		}
		else
		{
			sprintf(devname_str, "%s", dpn->devname);
		}
		int sysid = atoi(dpn->sysid);
		char sysid_str[64]="";

		if(sysid_inc>0)
		{
			sprintf(sysid_str, "%s%d", dpn->sysid, i*sysid_inc);
		}
		else
		{
			sprintf(sysid_str, "%s", dpn->sysid);
		}
#elif HAVE_FF62536000162198_2
		int gwSn= atoi(dpn->gwSn);
		char gwSn_str[64]="";

		if(gwSn_inc>0)
		{
			sprintf(gwSn_str, "%s%d", dpn->gwSn, i*gwSn_inc);
		}
		else
		{
			sprintf(gwSn_str, "%s", dpn->gwSn);
		}
		int limit= atoi(dpn->limit);
		char limit_str[32]="";

		if(limit_inc>0)
		{
			sprintf(limit_str, "%s%d", dpn->limit, i*limit_inc);
		}
		else
		{
			sprintf(limit_str, "%s", dpn->limit);
			}
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)
            int groupID= atoi(dpn->groupID);
			char groupID_str[32]="";

			if(groupID_inc>0)
			{
				sprintf(groupID_str, "%d", groupID+i*groupID_inc);
			}
			else
			{
				sprintf(groupID_str, "%s", dpn->groupID);
			}
#elif HAVE_FF62535000239393_ROUERT
			int service_name= atoi(dpn->service_name);
			char service_name_str[32]="";

			if(service_name_inc>0)
			{
				sprintf(service_name_str, "%d", service_name+i*service_name_inc);
			}
			else
			{
				sprintf(service_name_str, "%s", dpn->service_name);
			}
#elif HAVE_FF625310004168A1_AKS
			int deviceID= atoi(dpn->deviceID);
			char deviceID_str[32]="";

			if(deviceID_inc>0)
			{
				sprintf(deviceID_str, "%d", deviceID+i*deviceID_inc);
			}
			else
			{
				sprintf(deviceID_str, "%s", dpn->deviceID);
			}
#endif

		int plcaddr = atoi(dpn->plcaddr);
		char plcaddr_str[12]="";
		
		if(plcaddr_inc>0) {
			sprintf(plcaddr_str, "%d", plcaddr+plcaddr_inc*i);
		}else {
			sprintf(plcaddr_str, "%s", dpn->plcaddr);
		}
		char startaddr_str[36]="";
		char startaddr_id[12]="";

		if(startaddr_inc>0) {
			if(basetype==BASE_HEX) {
				sprintf(startaddr_str, "%X", address+startaddr_inc*i);
				sprintf(startaddr_id, "%x", address+startaddr_inc*i);
			}else if(basetype==BASE_OCTAL) {
				sprintf(startaddr_str, "%o", address+startaddr_inc*i);
				sprintf(startaddr_id, "%o", address+startaddr_inc*i);
			}
			else {
				if(address_bit) {
					unsigned int addr = atoi(dpn->startaddr);
					unsigned int bitaddr = address+startaddr_inc*i;
					if(SIEMENS_PLC_Type_Match(plctype)) {
						sprintf(startaddr_str, "%d.%d", addr+bitaddr/8, bitaddr%8);
						sprintf(startaddr_id, "%d.%d", addr+bitaddr/8, bitaddr%8);
					}
					else {
						sprintf(startaddr_str, "%d.%d", addr+bitaddr/16, bitaddr%16);
						sprintf(startaddr_id, "%d.%d", addr+bitaddr/16, bitaddr%16);
					}
				}
				else {
					sprintf(startaddr_str, "%d", address+startaddr_inc*i);
					sprintf(startaddr_id, "%d", address+startaddr_inc*i);
				}
			}
		}else {
			sprintf(startaddr_str, "%s", dpn->startaddr);
		}
		
		unsigned char dataname[64]="";
		if(dataid_inc>0) {
#ifdef  HAVE_FF67202004049FRB_GET_DATA
			set_data_name(dpn->dataid, i, dataname);
#else
			if(0/*dp==39*/)
			{
				sprintf(dataname, "%s%s", dpn->dataid, startaddr_str);
			}else {
				if(dpn->dataid_mode[0]=='0') {
					sprintf(dataname, "%s%d", dpn->dataid, i*dataid_inc);
				}
				else {
					sprintf(dataname, "%s%s", dpn->dataid, startaddr_id);
				}
			}
#endif
			
		}else {
			sprintf(dataname, "%s", dpn->dataid);
		}
#ifdef HAVE_FF6251100081521B
		strcat(orgbuf, devname_str);
		strcat(orgbuf, ",");
		strcat(orgbuf, sysid_str);
		strcat(orgbuf, ",");
#elif HAVE_FF62536000162198_2
		strcat(orgbuf, gwSn_str);
		strcat(orgbuf, ",");
		strcat(orgbuf, limit_str);
		strcat(orgbuf, ",");
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)
        strcat(orgbuf, groupID_str);
		strcat(orgbuf, ",");
#elif HAVE_FF62535000239393_ROUERT
		strcat(orgbuf, service_name_str);
		strcat(orgbuf, ",");
#elif HAVE_FF625310004168A1_AKS
		strcat(orgbuf, deviceID_str);
		strcat(orgbuf, ",");
#endif

		strcat(orgbuf, plcaddr_str);
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->datatype);
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->rgstval);
		strcat(orgbuf, ",");
			
		if(SIEMENS_PLC_Type_Match(plctype)) {
			strcat(orgbuf, "");
			strcat(orgbuf, ",");
		}
			
		strcat(orgbuf, startaddr_str);
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->rdwr);
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->datanum);
		strcat(orgbuf, ",");
			
		strcat(orgbuf, dataname);
#if defined(HAVE_FF9020230208426O)
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->threshold);
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->threshold_condition);
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->eventyp);
#endif
#ifdef HAVE_FF62544000359005
		strcat(orgbuf, ",");
		strcat(orgbuf, dpn->eqpId);
#endif
#ifdef HAVE_COEF_FF62533000163F5A
		strcat(orgbuf, ",");
		if(atoi(dpn->datatype)==0)
			strcat(orgbuf, "-");
		else 
			strcat(orgbuf, "1.0");
#elif HAVE_COEF_FF62535000873EBE
		strcat(orgbuf, ",");
		strcat(orgbuf, "1.0");
#elif HAVE_ROUERT_FF78500000043BF6
		strcat(orgbuf, ",");
#elif HAVE_FF62544000694C6D
		strcat(orgbuf, ",,,");
#endif

		strcat(orgbuf, ",");
		if(nvram_match("datachange","1"))
				strcat(orgbuf, "1");

		strcat(orgbuf, " ");

	}

	nvram_add_count(count, cnt);
	data_set(name, orgbuf);
}

void batch_add(int dp, data_node_t *dpn)
{
	char name[32]="";
	char count[32]="";
	char orgbuf[MAXLEN]="";
	
	int cnt = atoi(dpn->incnum);
	int i = 0;
#ifdef HAVE_FF6251100081521B
	int devname_inc = atoi(dpn->devname_inc);
	int sysid_inc = atoi(dpn->sysid_inc);
#elif HAVE_FF62536000162198_2
		int gwSn_inc = atoi(dpn->gwSn_inc);
		int limit_inc = atoi(dpn->limit_inc);
#endif
	int plcaddr_inc = atoi(dpn->plcaddr_inc);
	int startaddr_inc = atoi(dpn->startaddr_inc);
	int dataid_inc = atoi(dpn->dataid_inc);

	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	char plctype[20]="";
	strcpy(plctype, nvram_safe_get(devtype));

	if(modbus_plc_type_match(plctype)) {
		modbus_config_batch_add(dpn);
	}
	else if(dlt645_plctype_match(plctype)) {
		dlt645_config_batch_add(dpn);
	}
	else {
		comm_plc_config_batch_add(dpn);
	}

	
}

#endif


void batch_ncp_add(data_numcmp_node_t *dpn)
{
	char name[32]="";
	char count[32]="";
	char orgbuf[MAXLEN]="";
	
	int cnt = atoi(dpn->incnum);
	int i = 0;

	int dataid_inc = atoi(dpn->dataid_inc);
	int datatp_inc = atoi(dpn->datatp_inc);


	sprintf(count,"numcompt_cnt");
	sprintf(name,"numcompt");
			
	strcpy(orgbuf, nvram_safe_get(name));
			
	for(i=0;i<cnt;i++){
		if(strlen(orgbuf)+128>=sizeof(orgbuf)) break;

		unsigned char dataname[64]="";
		if(dataid_inc>0) {
			sprintf(dataname, "%s%d", dpn->dataid, i*dataid_inc);
		}else {
			sprintf(dataname, "%s", dpn->dataid);
		}

		unsigned char datatype[64]="";
		if(datatp_inc>0) {
			sprintf(datatype, "%s%d", dpn->datatype, i*datatp_inc);
		}else {
			sprintf(datatype, "%s", dpn->datatype);
		}

		strcat(orgbuf, dataname);
		strcat(orgbuf, ",");
		strcat(orgbuf, datatype);
		strcat(orgbuf, ",");
		strcat(orgbuf, "0");
		strcat(orgbuf, ",");
		strcat(orgbuf, "0");

		strcat(orgbuf, ",");
		strcat(orgbuf, "");
		strcat(orgbuf, ",");
		strcat(orgbuf, "");
		strcat(orgbuf, ",");
		strcat(orgbuf, "");
		strcat(orgbuf, ",");
		strcat(orgbuf, "");

		strcat(orgbuf, " ");

	}

	nvram_add_count(count, cnt);
	nvram_set(name, orgbuf);
	
}


void get_val_by_name(const char *buf, char *name, char *val)
{
	char *p = strstr(buf,name);
	if(!p) return ;

	p+=strlen(name)+5;

	char *p0 = p;

	while(*p!='\r') p++;

	strncpy(val, p0, p-p0);

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "%s=%s\n", name, val);
}

void do_smtgw_batinc_post(char *url, webs_t wp, int len, char *boundary)
{
	char *buf = (char *)malloc(len);

	wfread(buf, 1, len, wp);
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "url:");
	//PRINT_DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   url, strlen(url));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "buf:");
	PRINT_APP_TRACE(buf, strlen(buf));

	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	int dp = atoi(nvram_safe_get(devtype));
	char plctype[20]="";
	strcpy(plctype, nvram_safe_get(devtype));
	
	data_node_t data_node;
	data_node_t *p = &data_node;
	memset(p, 0, sizeof(data_node_t));
	get_val_by_name(buf, "incnum", p->incnum);
#ifdef HAVE_FF6251100081521B
	get_val_by_name(buf, "staname", p->devname);
	get_val_by_name(buf, "staname_inc", p->devname_inc);
	get_val_by_name(buf, "sysid", p->sysid);
	get_val_by_name(buf, "sysid_inc", p->sysid_inc);
#elif HAVE_FF62536000162198_2
	get_val_by_name(buf, "gwSn", p->gwSn);
	get_val_by_name(buf, "gwSn_inc", p->gwSn_inc);
	get_val_by_name(buf, "limit", p->limit);
	get_val_by_name(buf, "limit_inc", p->limit_inc);
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
    get_val_by_name(buf, "groupID", p->groupID);
	get_val_by_name(buf, "groupID_inc", p->groupID_inc);
#elif HAVE_FF62535000239393_ROUERT
	get_val_by_name(buf, "service_name", p->service_name);
	get_val_by_name(buf, "service_name_inc", p->service_name_inc);
#elif HAVE_FF625310004168A1_AKS
	get_val_by_name(buf, "deviceID", p->deviceID);
	get_val_by_name(buf, "deviceID_inc", p->deviceID_inc);
#endif
#ifdef HAVE_NXZL_MBUS
	if(dp == 41) 
	{
		get_val_by_name(buf, "lead_num", p->lead_num);
		get_val_by_name(buf, "datanam", p->datanam);
		get_val_by_name(buf, "instrument_type", p->instrument_type);
	}
#endif
	get_val_by_name(buf, "staaddr", p->plcaddr);
	get_val_by_name(buf, "staaddr_inc", p->plcaddr_inc);
#ifdef HAVE_NXZL_MBUS
	if(dp == 41) 
	{
		get_val_by_name(buf, "vendor_code", p->vendor_code);
		get_val_by_name(buf, "controlcode", p->control_code);
		get_val_by_name(buf, "datalength", p->datalength);
	}
#endif
	if(dp==8||dp==9) {
		get_val_by_name(buf, "datafmt0", p->datatype);
	}else {
		get_val_by_name(buf, "datatype00", p->datatype);
	}
	if(dp != 41) 
	{
		get_val_by_name(buf, "startaddr", p->startaddr);
		get_val_by_name(buf, "startaddr_inc", p->startaddr_inc);
		get_val_by_name(buf, "rdwr", p->rdwr);
		get_val_by_name(buf, "datanum", p->datanum);
	}
	
	get_val_by_name(buf, "dataid", p->dataid);
	get_val_by_name(buf, "dataid_inc", p->dataid_inc);
	get_val_by_name(buf, "dataid_mode", p->dataid_mode);
#ifdef HAVE_FF9020230208426O
	get_val_by_name(buf, "threshold", p->threshold);
	get_val_by_name(buf, "threshold_condition", p->threshold_condition);
	get_val_by_name(buf, "eventyp", p->eventyp);
#endif
#ifdef HAVE_FF62544000359005
	get_val_by_name(buf, "eqpId", p->eqpId);
#endif

	if(modbus_plc_type_match(plctype)) {
		strcpy(p->rgsttype, "mdbs_func");
	}else if(SIEMENS_PLC_S7200_PPI_Match(plctype)) {
		strcpy(p->rgsttype, "addrtype0");
	}else if(SIEMENS_PLC_Type_Match(plctype)) {
		strcpy(p->rgsttype, "s7_300_addrtype0");
	}else if(MITSUBSHI_PLC_Type_Match(plctype)) {
		strcpy(p->rgsttype, "fx1s_addrtype0");
	}else if(dlt645_plctype_match(plctype)) {
		strcpy(p->rgsttype, "dlt645_datyp");
	}else if(LS_XGB_CNET_plc_match(plctype)) {
		strcpy(p->rgsttype, "ls_addrtype0");
	
	}
	else {
		strcpy(p->rgsttype, "tm200_addrtype0");
	}
	#ifdef HAVE_FF7120200623S31L
	get_val_by_name(buf, "point", p->point);
	#endif

	if(dp != 41) 
	{
		//char addtyp_sw[48]="";
		get_val_by_name(buf, p->rgsttype,  p->rgstval);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "addtyp_sw:%s",  p->rgstval);
		//plc_reg_switch(plctype, addtyp_sw, p->rgstval,p->datatype);
	}
	batch_add(dp, p);
	free(buf);			
	smtgw_cfg_import_ret = 1;
	chdir("/www");
}

void do_smtgw_batinc_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{
#ifdef HAVE_SMTGW_V25
	do_ej(handler, "collsvr.asp", wp, NULL);
#else
	if(0==smtgw_cfg_import_ret)
	{
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "zigbee_upgrade: file max than 300K, fial");
		do_ej(handler, "smtgw.asp", wp, NULL);
	}
	else
	{
		do_ej(handler, "smtgw.asp", wp, NULL);
		
	}
#endif
	//websDone(wp, 200);
}


void do_ncp_batinc_post(char *url, webs_t wp, int len, char *boundary)
{
	char *buf = (char *)malloc(len);

	wfread(buf, 1, len, wp);
	
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "buf:");
	PRINT_APP_TRACE(buf, strlen(buf));

	data_numcmp_node_t data_node;
	data_numcmp_node_t *p = &data_node;
	memset(p, 0, sizeof(data_numcmp_node_t));
	get_val_by_name(buf, "incnum", p->incnum);

	get_val_by_name(buf, "dataid", p->dataid);
	get_val_by_name(buf, "dataid_inc", p->dataid_inc);

	get_val_by_name(buf, "data_type", p->datatype);
	get_val_by_name(buf, "data_type_inc", p->datatp_inc);
	
	batch_ncp_add(p);
	free(buf);			
	smtgw_cfg_import_ret = 1;
	chdir("/www");
}

void do_ncp_batinc_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{

	do_ej(handler, "numcompt_v25.asp", wp, NULL);

}
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET) ||defined(HAVE_FF2220220408RFBP)
void batch_subdev_add(subdev_numcmp_node_t *dpn)
{
	char name[32]="";
	char count[32]="";
	char orgbuf[MAXLEN]="";
	
	int cnt = atoi(dpn->incnum);
	int i = 0;
#if defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)
    int subdev_groupID_inc = atoi(dpn->subdev_groupID_inc);
#else
	int devaddr_inc = atoi(dpn->devaddr_inc);
#endif

	int sub_name_inc = atoi(dpn->sub_name_inc);
    int sub_key_inc = atoi(dpn->sub_key_inc);

	sprintf(count,"aliyun_subdev_cnt%s",nvram_safe_get("chn"));
	sprintf(name,"aliyun_subdev_list%s",nvram_safe_get("chn"));
			
	strcpy(orgbuf, nvram_safe_get(name));
			
	for(i=0;i<cnt;i++)
    {
		if(strlen(orgbuf)+128>=sizeof(orgbuf)) break;
#if defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)
        uint8_t subdev_groupID[32]="";
		if(subdev_groupID_inc>0) 
        {
			sprintf(subdev_groupID, "%d", (atoi(dpn->subdev_groupID)+i*subdev_groupID_inc));
		}
        else 
        {
			sprintf(subdev_groupID, "%s", dpn->subdev_groupID);
		}
#else
		uint8_t devaddr[64]="";
		if(devaddr_inc>0) 
        {
			sprintf(devaddr, "%d", (atoi(dpn->devaddr)+i*devaddr_inc));
		}
        else 
        {
			sprintf(devaddr, "%s", dpn->devaddr);
		}
#endif
		int sub_prokey_inc = atoi(dpn->sub_prokey_inc);
		uint8_t sub_prokey[128]="";
		if(sub_prokey_inc>0) 
		{
			sprintf(sub_prokey, "%s%d", dpn->sub_prokey, (atoi(dpn->devaddr)+i*sub_prokey_inc));
		}
		else 
		{
			sprintf(sub_prokey, "%s", dpn->sub_prokey);
		}
		uint8_t sub_name[128]="";
		if(sub_name_inc>0) 
        {
			sprintf(sub_name, "%s%d", dpn->sub_name, (atoi(dpn->devaddr)+i*sub_name_inc));
		}
        else 
        {
			sprintf(sub_name, "%s", dpn->sub_name);
		}

        uint8_t sub_key[128]="";
		if(sub_key_inc>0) 
        {
			sprintf(sub_key, "%s%d", dpn->sub_key, (atoi(dpn->devaddr)+i*sub_key_inc));
		}
        else 
        {
			sprintf(sub_key, "%s", dpn->sub_key);
		}
#if defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)
        strcat(orgbuf, subdev_groupID);
		strcat(orgbuf, ",");
#else
		strcat(orgbuf, devaddr);
		strcat(orgbuf, ",");
#endif
		strcat(orgbuf, sub_prokey);
		strcat(orgbuf, ",");
		strcat(orgbuf, sub_name);
		strcat(orgbuf, ",");
		strcat(orgbuf, sub_key);
		strcat(orgbuf, " ");

	}

	nvram_add_count(count, cnt);
	nvram_set(name, orgbuf);
	
}

void do_subdev_batinc_post(char *url, webs_t wp, int len, char *boundary)
{
	char *buf = (char *)malloc(len);

	wfread(buf, 1, len, wp);
	
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "buf:");
	PRINT_APP_TRACE(buf, strlen(buf));

	subdev_numcmp_node_t data_node;
	subdev_numcmp_node_t *p = &data_node;
	memset(p, 0, sizeof(subdev_numcmp_node_t));
	get_val_by_name(buf, "incnum", p->incnum);
#if defined(HAVE_FF1620210517M635)||defined(HAVE_FF9920221027C2KV)
    get_val_by_name(buf, "subdev_groupID", p->subdev_groupID);
	get_val_by_name(buf, "subdev_groupID_inc", p->subdev_groupID_inc);
#else
    get_val_by_name(buf, "devaddr", p->devaddr);
    get_val_by_name(buf, "devaddr_inc", p->devaddr_inc);
#endif
	get_val_by_name(buf, "sub_prokey", p->sub_prokey);
	get_val_by_name(buf, "sub_prokey_inc", p->sub_prokey_inc);
	get_val_by_name(buf, "sub_name", p->sub_name);
	get_val_by_name(buf, "sub_name_inc", p->sub_name_inc);

    get_val_by_name(buf, "sub_key", p->sub_key);
	get_val_by_name(buf, "sub_key_inc", p->sub_key_inc);
	
	batch_subdev_add(p);
	free(buf);			
	smtgw_cfg_import_ret = 1;
	chdir("/www");
}

void do_subdev_batinc_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{
	do_ej(handler, "subdev_incre_v25.asp", wp, NULL);
}
#endif
void do_smtgw_advsetting_post(char *url, webs_t wp, int len, char *boundary)
{
	char *buf = (char *)malloc(len);

	wfread(buf, 1, len, wp);
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "url:");
	//PRINT_APP_TRACE(url, strlen(url));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "buf:");
	PRINT_APP_TRACE(buf, strlen(buf));

	char bit16order[10]="";
	char bit32order[10]="";
	char flt32order[10]="";
	char bit64order[10]="";
	char flt64order[10]="";
	char bit16order_d[10]="";
	char bit32order_d[10]="";
	char flt32order_d[10]="";
	char bit64order_d[10]="";
	char flt64order_d[10]="";

	char acq_intv[10]="";
	char acqdelay[10]="";
	char cmd_acqdelay[10]="";
	char optimization[10]="";
    #ifdef HAVE_FF712020031679DU
    char header_tail[10]="";
    char up_cycle[10]="";
	#endif
	get_val_by_name(buf, "bit16_order", bit16order);
	get_val_by_name(buf, "bit32_order", bit32order);
	get_val_by_name(buf, "flt32_order", flt32order);
	get_val_by_name(buf, "bit64_order", bit64order);
	get_val_by_name(buf, "flt64_order", flt64order);
	get_val_by_name(buf, "bit16_order_d", bit16order_d);
	get_val_by_name(buf, "bit32_order_d", bit32order_d);
	get_val_by_name(buf, "flt32_order_d", flt32order_d);
	get_val_by_name(buf, "bit64_order_d", bit64order_d);
	get_val_by_name(buf, "flt64_order_d", flt64order_d);
	get_val_by_name(buf, "acq_intv", acq_intv);
	get_val_by_name(buf, "acqdelay", acqdelay);
	get_val_by_name(buf, "cmd_acqdelay", cmd_acqdelay);
    #ifdef HAVE_FF712020031679DU
    get_val_by_name(buf, "header_tail", header_tail);
	get_val_by_name(buf, "up_cycle", up_cycle);
    #endif
	get_val_by_name(buf, "optimization", optimization);

	char nvbit16[32]="";
	char nvbit32[32]="";
	char nvflt32[32]="";
	char nvbit16_d[32]="";
	char nvbit32_d[32]="";
	char nvflt32_d[32]="";
	char nvbit64[32]="";
	char nvflt64[32]="";
	char nvbit64_d[32]="";
	char nvflt64_d[32]="";
	
	char nv_acq_intv[32]="";
	char nv_acqdelay[32]="";
	char nv_cmd_acqdelay[32]="";
    #ifdef HAVE_FF712020031679DU
    char nv_header_tail[32]="";
    char nv_up_cycle[32]="";
    #endif
    char nv_optimization[32]="";
	sprintf(nvbit16,"bit16_order%s", nvram_safe_get("chn"));
	sprintf(nvbit32,"bit32_order%s", nvram_safe_get("chn"));
	sprintf(nvflt32,"flt32_order%s", nvram_safe_get("chn"));
	sprintf(nvbit16_d,"bit16_order_d%s", nvram_safe_get("chn"));
	sprintf(nvbit32_d,"bit32_order_d%s", nvram_safe_get("chn"));
	sprintf(nvflt32_d,"flt32_order_d%s", nvram_safe_get("chn"));

	sprintf(nvbit64,"bit64_order%s", nvram_safe_get("chn"));
	sprintf(nvflt64,"flt64_order%s", nvram_safe_get("chn"));
	sprintf(nvbit64_d,"bit64_order_d%s", nvram_safe_get("chn"));
	sprintf(nvflt64_d,"flt64_order_d%s", nvram_safe_get("chn"));

	sprintf(nv_acq_intv,"acq_intv%s", nvram_safe_get("chn"));
	sprintf(nv_acqdelay,"acqdelay%s", nvram_safe_get("chn"));
	sprintf(nv_cmd_acqdelay,"cmd_acqdelay%s", nvram_safe_get("chn"));
    #ifdef HAVE_FF712020031679DU
    sprintf(nv_up_cycle,"up_cycle%s", nvram_safe_get("chn"));
	sprintf(nv_header_tail,"header_tail%s", nvram_safe_get("chn"));
    #endif
	sprintf(nv_optimization,"optimization%s", nvram_safe_get("chn"));
	nvram_set(nvbit16, bit16order);
	nvram_set(nvbit32, bit32order);
	nvram_set(nvflt32, flt32order);
	nvram_set(nvbit16_d, bit16order_d);
	nvram_set(nvbit32_d, bit32order_d);
	nvram_set(nvflt32_d, flt32order_d);
	nvram_set(nvflt64, flt64order);
	nvram_set(nvflt64_d, flt64order_d);
	nvram_set(nvbit64, bit64order);
	nvram_set(nvbit64_d, bit64order_d);

	nvram_set(nv_acq_intv, acq_intv);
	nvram_set(nv_acqdelay, acqdelay);
	nvram_set(nv_cmd_acqdelay, cmd_acqdelay);
#ifdef HAVE_SMTGW_LORA
    char loraid[24]="";
    char zigbee_trans_addr[24]="";
    char netwkid[24]="";
    char lora_lfr[24]="";
    char lora_pwr[24]="";
    char lora_airspeed[24]="";
    char pre_cycle_time[24]="";
    char zigbee_recv_interval[24]="";
    char modver[24]="";
    get_val_by_name(buf, "loraid", loraid);
    get_val_by_name(buf, "zigbee_trans_addr", zigbee_trans_addr);
    get_val_by_name(buf, "netwkid", netwkid);
    get_val_by_name(buf, "lora_lfr", lora_lfr);
    get_val_by_name(buf, "lora_lfr", lora_pwr);
    get_val_by_name(buf, "lora_airspeed", lora_airspeed);
    get_val_by_name(buf, "pre_cycle_time", pre_cycle_time);
    get_val_by_name(buf, "zigbee_recv_interval", zigbee_recv_interval);
    get_val_by_name(buf, "modver", modver);
    nvram_set("loraid", loraid);
    nvram_set("zigbee_trans_addr", zigbee_trans_addr);
    nvram_set("netwkid", netwkid);
    nvram_set("lora_lfr", lora_lfr);
    nvram_set("lora_pwr", lora_pwr);
    nvram_set("lora_airspeed", lora_airspeed);
    nvram_set("pre_cycle_time", pre_cycle_time);
    nvram_set("zigbee_recv_interval", zigbee_recv_interval);
    nvram_set("modver", modver);
#endif
    #ifdef HAVE_FF712020031679DU
    if(strlen(header_tail)==0) {
        nvram_set(nv_header_tail, "0");
    } else {
        nvram_set(nv_header_tail, header_tail);
    }
	nvram_set(nv_up_cycle, up_cycle);
    #endif
	nvram_set(nv_optimization, optimization);

#ifdef HAVE_FF62544000694C6D
	char curve_order[10]="",nvcurve_order[32]="";
	get_val_by_name(buf, "curve_order", curve_order);
	sprintf(nvcurve_order,"curve_order%s", nvram_safe_get("chn"));
	nvram_set(nvcurve_order, curve_order);
#endif

#if defined( HAVE_FF1820200115Z1CN)||defined(HAVE_FF62533000172974)
	char string_order[10]="";
	char string_order_d[10]="";
	get_val_by_name(buf, "str_order", string_order);
	get_val_by_name(buf, "str_order_d", string_order_d);
	char str_order[32]="";
	char str_order_d[32]="";
	sprintf(str_order, "str_order%s", nvram_safe_get("chn"));
	sprintf(str_order_d, "str_order_d%s", nvram_safe_get("chn"));
	nvram_set(str_order, string_order);
	nvram_set(str_order_d, string_order_d);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "%s=%s", str_order_d, string_order_d);
#endif

	free(buf);			
	smtgw_cfg_import_ret = 1;
	chdir("/www");
}

void do_smtgw_advsetting_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{
#ifdef HAVE_SMTGW_V25
	do_ej(handler, "advsetting_v25.asp", wp, NULL);
#else
	if(0==smtgw_cfg_import_ret)
	{
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "zigbee_upgrade: file max than 300K, fial");
		do_ej(handler, "advsetting.asp", wp, NULL);
	}
	else
	{
		do_ej(handler, "advsetting.asp", wp, NULL);
		
	}
#endif
	//websDone(wp, 200);
}

#endif

#ifdef HAVE_ZM100


int cmd_exe_wait()
{
	int cnt=10;
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "wait at ack");
	nvram_unset("atok");
	while((!nvram_match("atok","ok"))&&(cnt--)) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "wait at ack");
		sleep(1);
		
	}
	nvram_unset("atok");
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "wait at ack");
	if(cnt<=0) 
		return 0;
	else
		return 1;
}

void do_controls_request_post(char *url, webs_t wp, int len, char *boundary)
{
	char buf[512] = "";
	wfread(buf, 1, len, wp);

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "buf==>:");
	PRINT_APP_TRACE(buf, strlen(buf));
	nvram_set("at",buf);
	
	chdir("/www");
}

void do_controls_request_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{

	if(cmd_exe_wait()) {
		websWrite(wp, "OK");
	}else {
		websWrite(wp, "Timeout");
	}

}
void read_default()
{
	
    typedef struct cmdlist_s {
            char cmd[32];
            char match_label[32];
            int timeout;
            
            
        }cmdlist_t;

        cmdlist_t  cmdlist[]={
            {"ATRE","OK",1000},
            {"ATCE1","OK",2000},
            {"ATAP1","OK",2000},
            {"ATAO1","OK",2000},
            {"ATWR","OK",2000},
            {"ATCN","OK",1000},
        };
    
        int cnt  = sizeof(cmdlist)/sizeof(cmdlist[0]);
        int i = 0;
        for(i=0;i<cnt;i++) {
            char cmd[512]="";
    		sprintf(cmd,"%s", cmdlist[i].cmd);
            nvram_set("at",cmd);
            sleep(2);
        }	
	    chdir("/www");
}

int get_mdbstcp_cnt()
{
	char mdbstcp[64]="";
	char mdbstcpcmd[1024*100]="";
	sprintf(mdbstcp, "mdbstcp%s", nvram_safe_get("datasvrchn"));
	strcpy(mdbstcpcmd, nvram_safe_get(mdbstcp));
	int cnt = 0;
	int len = strlen(mdbstcpcmd);
	int i = 0;

	for(i=0;i<len;i++) {
		if(mdbstcpcmd[i]==' ')
			cnt++;
	}

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "mdbstcp count %d", cnt);
	
	return cnt;
}

#endif
#if defined(HAVE_FF3320220516WJ5Q) || defined(HAVE_FF0820220318C0QL_ROUERT)
void do_smtgw_ifnamesetting_cgi(struct mime_handler *handler, char *path, webs_t wp,char *query)
{
	do_ej(handler, "ifnamesetting.asp", wp, NULL);
}
void do_smtgw_ifnamesetting_post(char *url, webs_t wp, int len, char *boundary)
{
	int i = 0, is_update = 0;
	uint8_t *buf = (char *)malloc(len);
	wfread(buf, 1, len, wp);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "buf:");
	PRINT_APP_TRACE(buf, strlen(buf));

	uint8_t io_out3_id[64]="";
	uint8_t relay_id[64]="";
	uint8_t smtgw_intsel[64]="";
	uint8_t write_name[64]="";
#ifdef HAVE_FF0820220318C0QL_ROUERT
	uint8_t write_ip[64]="";
	uint8_t write_port[64]="";
	uint8_t write_distribution_mode[64]="";
	uint8_t write_itv[64]="";
#endif
	uint8_t write_msg[256]="";

	get_val_by_name(buf, "id_do_name", io_out3_id);
	get_val_by_name(buf, "id_relay_name", relay_id);
	get_val_by_name(buf, "smtgw_intsel", smtgw_intsel);
	get_val_by_name(buf, "write_name", write_name);
<<<<<<< HEAD
#ifdef HAVE_FF0820220318C0QL_ROUERT
=======
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,   "write_name:%s", write_name);
#ifdef HAVE_FF0820220318C0QL_FG100
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
	get_val_by_name(buf, "write_ip", write_ip);
	get_val_by_name(buf, "write_port", write_port);
	get_val_by_name(buf, "write_distribution_mode", write_distribution_mode);
	get_val_by_name(buf, "write_itv", write_itv);
#endif
	get_val_by_name(buf, "write_msg", write_msg);

	nvram_set("io_out3_id", io_out3_id);
	nvram_set("relay_id", relay_id);

	uint8_t devlist[99*1024]="";
	uint8_t write_name_s[64] = "";
	uint8_t smtgw_intsel_s[64] = "";
#ifdef HAVE_FF0820220318C0QL_ROUERT
	uint8_t write_ip_s[64] = "";
	uint8_t write_port_s[64] = "";
	uint8_t write_distribution_mode_s[64] = "";
	uint8_t write_itv_s[64] = "";
#endif
	uint8_t write_msg_s[256] = "";
	uint8_t word[99*1024]="";
	strcpy(devlist, nvram_safe_get("write_msg_list"));
	uint8_t *t = NULL;
	uint8_t *pTmpbuf = NULL;
	pTmpbuf = devlist;
	int write_msg_cnt = atoi(nvram_safe_get("write_msg_cnt"));
#ifdef HAVE_FF0820220318C0QL_ROUERT
	for(i = 0; i < write_msg_cnt*7; i++)
	{
		if( i%7 == 0 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_name_s, 0, sizeof(write_name_s));
				sprintf(write_name_s, "%s", t);
				if(!strcmp(write_name_s, write_name))
				{
					is_update = 1;
				}
				strcat(word, write_name_s);
				strcat(word, ",");
			}
		}
		if( i%7 == 1 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(smtgw_intsel_s, 0, sizeof(smtgw_intsel_s));
				sprintf(smtgw_intsel_s, "%s", t);
				if(is_update == 1)
				{
					strcat(word, smtgw_intsel);
				}
				else
				{
					strcat(word, smtgw_intsel_s);
				}
				strcat(word, ",");
			}
		}
		if( i%7 == 2 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_ip_s, 0, sizeof(write_ip_s));
				sprintf(write_ip_s, "%s", t);
				if(is_update == 1)
				{
					strcat(word, write_ip);
				}
				else
				{
					strcat(word, write_ip_s);
				}
				strcat(word, ",");
			}
		}
		if( i%7 == 3 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_port_s, 0, sizeof(write_port_s));
				sprintf(write_port_s, "%s", t);
				if(is_update == 1)
				{
					strcat(word, write_port);
				}
				else
				{
					strcat(word, write_port_s);
				}
				strcat(word, ",");
			}
		}
		if( i%7 == 4 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_distribution_mode_s, 0, sizeof(write_distribution_mode_s));
				sprintf(write_distribution_mode_s, "%s", t);
				if(is_update == 1)
				{
					strcat(word, write_distribution_mode);
				}
				else
				{
					strcat(word, write_distribution_mode_s);
				}
				strcat(word, ",");
			}
		}
		if( i%7 == 5 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_itv_s, 0, sizeof(write_itv_s));
				sprintf(write_itv_s, "%s", t);
				if(is_update == 1)
				{
					strcat(word, write_itv);
				}
				else
				{
					strcat(word, write_itv_s);
				}
				strcat(word, ",");
			}
		}
		if( i%7 == 6 )
		{
			t = strsep(&pTmpbuf, " ");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_msg_s, 0, sizeof(write_msg_s));
				sprintf(write_msg_s, "%s", t);
				if(is_update == 1)
				{
					strcat(word, write_msg);
					is_update = 2;
				}
				else
				{
					strcat(word, write_msg_s);
				}
				strcat(word, " ");
			}
		}
	}
	if(is_update == 0)
	{
		strcat(word, write_name);
		strcat(word, ",");
		strcat(word, smtgw_intsel);
		strcat(word, ",");
		strcat(word, write_ip);
		strcat(word, ",");
		strcat(word, write_port);
		strcat(word, ",");
		strcat(word, write_distribution_mode);
		strcat(word, ",");
		strcat(word, write_itv);
		strcat(word, ",");
		strcat(word, write_msg);
		strcat(word, " ");
		write_msg_cnt++;
		uint8_t cnt_s[32] = "";
		sprintf(cnt_s, "%d", write_msg_cnt);
		nvram_set("write_msg_cnt", cnt_s);
	}
#else
	for(i = 0; i < write_msg_cnt*3; i++)
	{
		if( i%3 == 0 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_name_s, 0, sizeof(write_name_s));
				sprintf(write_name_s, "%s", t);
				if(!strcmp(write_name_s, write_name))
				{
					is_update = 1;
				}
				strcat(word, write_name_s);
				strcat(word, ",");
			}
		}
		if( i%3 == 1 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(smtgw_intsel_s, 0, sizeof(smtgw_intsel_s));
				sprintf(smtgw_intsel_s, "%s", t);
				if(is_update == 1)
				{
					strcat(word, smtgw_intsel);
				}
				else
				{
					strcat(word, smtgw_intsel_s);
				}
				strcat(word, ",");
			}
		}
		if( i%3 == 2 )
		{
			t = strsep(&pTmpbuf, " ");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_msg_s, 0, sizeof(write_msg_s));
				sprintf(write_msg_s, "%s", t);
				if(is_update == 1)
				{
					strcat(word, write_msg);
					is_update = 2;
				}
				else
				{
					strcat(word, write_msg_s);
				}
				strcat(word, " ");
			}
		}
	}
	if(is_update == 0)
	{
		strcat(word, write_name);
		strcat(word, ",");
		strcat(word, smtgw_intsel);
		strcat(word, ",");
		strcat(word, write_msg);
		strcat(word, " ");
		write_msg_cnt++;
		uint8_t cnt_s[32] = "";
		sprintf(cnt_s, "%d", write_msg_cnt);
		nvram_set("write_msg_cnt", cnt_s);
	}
#endif
	nvram_set("write_msg_list", word);
}
#endif

