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
#include <stdarg.h>
#include <sha1.h>

#include <dirent.h>

#include "smtgw.h"
#include "../../plctype.h"
#include "../../center_pro.h"
#include "../../datatype.h"
#include "point_tab.h"


int nvram_set_by_idx(char *nvstr, unsigned int val, char *chn)
{
	
	char buf[256]="";
	sprintf(buf, "%s%s", nvstr, chn);
	
	char valstr[64]="";
	sprintf(valstr, "%d", val);
	nvram_set(buf, valstr);
	
}

void nvram_set_param(webs_t wp, char *nvname)
{
	char *p = websGetVar(wp, nvname, NULL);
	nvram_set(nvname, p);
}

void nvram_set_int(char *nvname, unsigned int val)
{
	char strval[512]="";
	sprintf(strval, "%d", val);
	nvram_set(nvname, strval);
}

void nvram_set_param_chn(webs_t wp, char *nvname, char * chn)
{
	char nvname1[512]="";
	sprintf(nvname1, "%s%s", nvname,  chn);
	
	char *p = websGetVar(wp, nvname, NULL);
	//if(!p) return;
	
	if(strstr(nvname, "acq_intv")) {
		if(!p) return;
		char devtyp[32]="";
		sprintf(devtyp, "devtyp%s",chn);
		if(nvram_match(devtyp, "1")) {
			if(atoi(p)>=250)
				nvram_set(nvname1,"250");
			else
				nvram_set(nvname1, p);
		}else {
			nvram_set(nvname1, p);
		}
	}
	else if(strstr(nvname, "real_time_en")||strstr(nvname, "min_time_en")
		||strstr(nvname, "hour_time_en")||strstr(nvname, "day_time_en")) {
		if(p) {
			nvram_set(nvname1, "1");
		}
		else {
			nvram_set(nvname1, "0");
		}
	}
	else {
		if(!p) return;
		nvram_set(nvname1, p);
	}
}

void nvram_set_com_param(webs_t wp, char *nvname)
{
	
	char *p = websGetVar(wp, nvname, NULL);

	char nvnm[64]="";
	sprintf(nvnm, "com_%s%s", nvname, nvram_safe_get("comidx_101"));
	nvram_set(nvnm, p);
}


void nvram_set_param_chn_val(webs_t wp, char *nvname, char * chn, char *val)
{
	char nvname1[128]="";
	sprintf(nvname1, "%s%s", nvname,  chn);
	
	nvram_set(nvname1, val);

}

int have_spaces(char *portid)
{
	int len = strlen(portid);

	int i=0;
	char *p = portid;
	
	while(i<len) {
		if(p[i]==' ') {
			return 1;
		}
		i++;
	}
	return 0;
}

void add_elm(webs_t wp, char *wleases, int i, char *elm)
{
	char elmid[32]="";
					
	sprintf(elmid, "%s%d", elm, i);
	
	char *pt_elm = websGetVar(wp, elmid, "");
	
	strcat(wleases, ",");
	if(have_spaces(pt_elm)) {
		opc_ua_have_special_char(pt_elm);
	}
	strcat(wleases, pt_elm);	
}

void reset_page(char *count)
{
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if(maxcnt==0) totalpage = 1;
	int cur_page = atoi(nvram_safe_get("page_idx"))+1;
	if(cur_page>totalpage) {
		char page[32]="";
		if(totalpage-1<0) {
			sprintf(page,"0");
		}else {
			sprintf(page,"%d",totalpage-1);
		}
		
		nvram_set("page_idx", page);
	}

}

void reset_ptstab_page(char *count)
{
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if(maxcnt==0) totalpage = 1;
	int cur_page = atoi(nvram_safe_get("page_idx_ptstab"))+1;
	if(cur_page>totalpage) {
		char page[32]="";
		if(totalpage-1<0) {
			sprintf(page,"0");
		}else {
			sprintf(page,"%d",totalpage-1);
		}
		
		nvram_set("page_idx_ptstab", page);
	}

}

void reset_ncp_page(char *count)
{
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if(maxcnt==0) totalpage = 1;
	int cur_page = atoi(nvram_safe_get("page_idx_ncp"))+1;
	if(cur_page>totalpage) {
		char page[32]="";
		if(totalpage-1<0) {
			sprintf(page,"0");
		}else {
			sprintf(page,"%d",totalpage-1);
		}
		
		nvram_set("page_idx_ncp", page);
	}

}

void set_page_tail(char *count)
{
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if(maxcnt==0) totalpage = 1;
	
	
	char page[32]="";
	if(totalpage-1<0) {
		sprintf(page,"0");
	}else {
		sprintf(page,"%d",totalpage-1);
	}
	
	nvram_set("page_idx", page);
	

}

void plc_common_save(webs_t wp)
{
	char chn[10]="";
	strcpy(chn, nvram_safe_get("chn"));

	nvram_set_param_chn(wp, "chn_en",chn);
	nvram_set_param_chn(wp, "aplpro",chn);
	
	nvram_set_param_chn(wp, "bindcenter",chn);
	nvram_set_param_chn(wp, "manufacturer",chn);
	nvram_set_param_chn(wp, "devtyp",chn);
    
    nvram_set_param_chn(wp, "rtuontcp",chn);
}

void partial_save(webs_t wp)
{
	char chn[16] ="";
	strcpy(chn,websGetVar(wp, "chn", NULL));
	
	nvram_set("chn", chn);

	char *partial_pa = websGetVar(wp, "partial_pa", NULL);

	char chn_en[64]="";
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	//nvram_set(chn_en, "1");
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"-----------(%s)(%s)-------",partial_pa,chn_en);
	
	if(!strcmp(partial_pa, "aplpro")) {
		
		if(nvram_match(chn,"10")||nvram_match(chn,"11"))
			nvram_set_param(wp, "ioaplpro");
		else
			nvram_set_param_chn(wp, "aplpro",chn);
		nvram_set_param_chn(wp, "chn_en",chn);
		nvram_set_by_idx("manufacturer", 4, chn);
		int c = atoi(chn);
		if(c<10) {
			if(c>=6) {
				nvram_set_by_idx("devtyp", PLC_MDBS_TCP, chn);
			}else {
				nvram_set_by_idx("devtyp", PLC_MDBS_RTU, chn);
			}
		}

		nvram_set(chn_en, "1");
	}
	else if(!strcmp(partial_pa, "manufacturer")) {
		nvram_set_param_chn(wp, "manufacturer",chn);
		char manufacturer[64]="";
		sprintf(manufacturer, "manufacturer%s", chn);
		int c = atoi(chn);
		int isnetchn = 0;
		if(c>=6) {
			isnetchn =1;
		}
		
		if(nvram_match(manufacturer,"1"))
		{
			if(isnetchn)
			{
				nvram_set_by_idx("devtyp", PLC_S7_300_TCP, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_S7_200_PPI, chn);
			}
		}
		else if(nvram_match(manufacturer,"2"))
		{
			if(isnetchn)
			{
				nvram_set_by_idx("devtyp", PLC_FX5U, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_FX1S, chn);
			}
		}
		else if(nvram_match(manufacturer,"3"))
		{
			if(isnetchn)
			{
				nvram_set_by_idx("devtyp", PLC_LS_XGB_CNET_TCP, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_LS_XGB_CNET, chn);
			}
		}
		else if(nvram_match(manufacturer,"4"))
		{
			if(isnetchn)
			{
				nvram_set_by_idx("devtyp", PLC_MDBS_TCP, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_MDBS_RTU, chn);
			}
		}
		else if(nvram_match(manufacturer,"5"))
		{
			if(isnetchn)
			{
				nvram_set_by_idx("devtyp", PLC_TM200_TCP, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_TM200, chn);
			}
		}
		else if(nvram_match(manufacturer,"6"))
		{
			if(isnetchn)
			{
				nvram_set_by_idx("devtyp", PLC_IEC_104_MASTER, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_DLT645_2007, chn);
			}
			
		}
		else if(nvram_match(manufacturer,"7"))
		{
			if(isnetchn)
			{
				nvram_set_by_idx("devtyp", PLC_HOLLYSYS_LK220_TCP, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_HOLLYSYS_LK220, chn);
			}
			
		}
		else if(nvram_match(manufacturer,"8"))
		{
			if(isnetchn)
			{
				//nvram_set_by_idx("devtyp", PLC_HOLLYSYS_LK220_TCP, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_HAIWELL_MDBS_RTU, chn);
			}
		}
		else if(nvram_match(manufacturer,"9"))
		{
			if(isnetchn)
			{
				nvram_set_by_idx("devtyp", PLC_THINGET_XD_XL_TCP, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_THINGET_XD_XL, chn);
			}
		}
		else if(nvram_match(manufacturer,"10"))
		{
			if(isnetchn)
			{
				nvram_set_by_idx("devtyp", PLC_DELTA_DVP_MDBSTCP, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_DELTA_DVP, chn);
			}
		}
		else if(nvram_match(manufacturer,"11"))
		{
			if(isnetchn)
			{
				//opc ua
				nvram_set_by_idx("devtyp", PLC_OPC_UA, chn);
			}
			else
			{
				;
			}
		}
		else if(nvram_match(manufacturer,"12"))
		{
			//inovance
			if(isnetchn)
			{
				
				nvram_set_by_idx("devtyp", PLC_INVANCE_H1UH2U_TCP, chn);
			}
			else
			{
				nvram_set_by_idx("devtyp", PLC_INVANCE_H1UH2U_RTU, chn);
			}
		}
		else if(nvram_match(manufacturer,"13"))
		{
			if(isnetchn)
			{
				;
			}
			else
			{
				//m_bus
				nvram_set_by_idx("devtyp", PLC_M_BUS, chn);
			}
		}
		else if(nvram_match(manufacturer,"14"))
		{
			if(isnetchn)
			{
				//PLC_TYPE_OMRON_CJ_CS_TCP
				nvram_set_by_idx("devtyp", PLC_OMRON_CS_CJ_TCP, chn);;
			}
			else
			{
				//OMRON_CS-CJ
				nvram_set_by_idx("devtyp", PLC_OMRON_CS_CJ, chn);
			}
		}
		else if(nvram_match(manufacturer,"15"))
		{
			if(isnetchn)
			{
				nvram_set_by_idx("devtyp", PLC_PANASONIC_FPX_ETH, chn);;
			}
			else
			{
				//PLC_TYPE_PANASONIC_FPX
				nvram_set_by_idx("devtyp", PLC_PANASONIC_FPX, chn);
			}
		}
		else if(nvram_match(manufacturer,"16"))
		{
			if(isnetchn)
			{
				//PLC_TYPE_FAETK
				nvram_set_by_idx("devtyp", PLC_FATEK, chn);
			}
			else
			{
				//PLC_TYPE_FAETK
				nvram_set_by_idx("devtyp", PLC_FATEK, chn);
			}
		}
		else if(nvram_match(manufacturer,"17"))
		{
			if(isnetchn)
			{
				;
			}
			else
			{
				//PLC_TYPE_KEWEI_LP_MDBSRTU
				nvram_set_by_idx("devtyp", PLC_KEWEI_LP_MDBSRTU, chn);
			}
		}
#ifdef HAVE_BACNET		
		else if(nvram_match(manufacturer,"18"))
		{
			if(isnetchn)
			{
				;
			}
			else
			{
				//PLC_BACNET
				nvram_set_by_idx("devtyp", PLC_BACNET, chn);
			}
		}
#endif
		else if(nvram_match(manufacturer,"20"))
		{
			if(isnetchn)
			{
				//PLC_BACNET
				nvram_set_by_idx("devtyp", PLC_ROCKWELL_MIRCOLOGIX, chn);
			}
			else
			{
				;
			}
		}
		#ifdef HAVE_FF052023111658JO
		else if (nvram_match(manufacturer, "22"))
		{
			if (isnetchn)
			{
				// PLC_SNMP
				nvram_set_by_idx("devtyp", PLC_SNMP, chn);
			}
		}
		#endif
#ifdef HAVE_FF6620231109EUWD
		else if (nvram_match(manufacturer, "21"))
		{
			if (isnetchn)
			{
				// PLC_BACNET
				nvram_set_by_idx("devtyp", PLC_PQMTC, chn);
			}
		}
#endif
		nvram_set(chn_en, "1");
		

	}
	else if(!strcmp(partial_pa, "devtyp")) 
    {
		nvram_set_param_chn(wp, "devtyp",chn);
		nvram_set(chn_en, "1");
		
	}
#ifdef HAVE_FF1220210311EDSU
	else if(!strcmp(partial_pa, "rep_mode"))
	{
		nvram_set_param_chn(wp, "rep_mode",chn);
	}
#endif
    else if(!strcmp(partial_pa, "trnsprosel")) 
    {
		char *datasvrchn = websGetVar(wp, "datasvrchn", NULL);
		nvram_set("datasvrchn", datasvrchn);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"datasvrchn:%s", datasvrchn);
		nvram_set_param_chn(wp, "trnsprosel", datasvrchn);
		char trnsprosel[32]="";
		sprintf(trnsprosel,"trnsprosel%s", datasvrchn);
		char trnsprosubsel[32]="";
		sprintf(trnsprosubsel,"trnsprosubsel%s", datasvrchn);
		if(nvram_match(trnsprosel, "2")) {
			nvram_set(trnsprosubsel,"2");//Mqtt
			char trnspro[32]="";
			sprintf(trnspro,"trnspro%s", datasvrchn);
			nvram_set_int(trnspro,TRNS_PROTO_MQTT_FF);
		}else {
			char trnspro[32]="";
			sprintf(trnspro,"trnspro%s", datasvrchn);
			nvram_set_int(trnspro,TRNS_PROTO_PORT);//tcp dtu
		}

	}
    else if(!strcmp(partial_pa, "trnsprosubsel")) 
    {
		char *datasvrchn = websGetVar(wp, "datasvrchn", NULL);
		nvram_set("datasvrchn", datasvrchn);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"datasvrchn:%s", datasvrchn);
		nvram_set_param_chn(wp, "trnsprosubsel", datasvrchn);
		char trnsprosubsel[48]="";
		sprintf(trnsprosubsel, "trnsprosubsel%s", datasvrchn);
		char trnspro[32]="";
		sprintf(trnspro,"trnspro%s", datasvrchn);
		if(nvram_match(trnsprosubsel,"1")) {
			//HTTP, set HTTP
			nvram_set_int(trnspro,TRNS_PROTO_HTTP);
		}else
		if(nvram_match(trnsprosubsel,"2")) {
			//MQtt, set FF_MQTT
			nvram_set_int(trnspro,TRNS_PROTO_MQTT_FF);
		}else if(nvram_match(trnsprosubsel,"3")) {
			//clould, set ali_clould
			nvram_set_int(trnspro,TRNS_PROTO_ALI_YUN);
		}else if(nvram_match(trnsprosubsel,"4")) {
			//clould, set mdbs rtu/tcp
			nvram_set_int(trnspro,TRNS_PROTO_MRTU_MTCP);
		}
#ifdef HAVE_RESTFUL
		else if(nvram_match(trnsprosubsel,"6"))
		{
			//RESTFUL, set RESTFUL
			nvram_set_int(trnspro,TRNS_PROTO_RESTFUL);
		}
#endif
#if defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
		else if(nvram_match(trnsprosubsel,"7"))
		{
			//HTTP SERVER, set HTTP SERVER
			nvram_set_int(trnspro,TRNS_PROTO_HTTP_SERVER);
		}
#endif
	}
#ifdef HAVE_FF3620220217P3WK
	else if(!strcmp(partial_pa, "datasvr_topiccnt_change"))
	{
		char *datasvrchn = websGetVar(wp, "datasvrchn", NULL);
		nvram_set_param_chn(wp, "topiccnt", datasvrchn);
		APP_TRACE("[st][%s](%d)datasvrchn:%s", __func__, __LINE__, nvram_safe_get("datasvrchn"));
	}
#endif
	else if(!strcmp(partial_pa, "datasvr_centercnt_change")) {
		nvram_set_param(wp, "centercnt");
		//char *datasvrchn = websGetVar(wp, "datasvrchn", NULL);
		//nvram_set("datasvrchn", datasvrchn);
		if(atoi(nvram_safe_get("datasvrchn"))>atoi(nvram_safe_get("centercnt"))) {
			nvram_set("datasvrchn", "1");
		}
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"datasvrchn:%s", nvram_safe_get("datasvrchn"));
	}
	else if(!strcmp(partial_pa, "trnspro")) {
		char *datasvrchn = websGetVar(wp, "datasvrchn", NULL);
		nvram_set("datasvrchn", datasvrchn);

		nvram_set_param_chn(wp, "trnspro", datasvrchn);
		char trnspro[32]="";
		sprintf(trnspro,"trnspro%s", datasvrchn);

		nvram_set("smtgw_en", "1");
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"datasvrchn:%s, trnspro:%s", datasvrchn, nvram_safe_get(trnspro));
	}
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"--(%s)-------",chn_en);
}

void ali_topic_save()
{
	if(strlen(nvram_safe_get("ali_product_key")) > 0 && strlen(nvram_safe_get("ali_device_name")) > 0)
	{
		char custom[128] = "";
		char custom_pubtopic[128] = "";
		char custom_subtopic[128] = "";
		sprintf(custom, "/%s/%s/user", nvram_safe_get("ali_product_key"), nvram_safe_get("ali_device_name"));
		if(strlen(nvram_safe_get("ali_custom_pubtopic")) > 0)
		{
			if(strstr(nvram_safe_get("ali_custom_pubtopic"), custom) == NULL)
			{
				sprintf(custom_pubtopic, "%s/%s", custom, nvram_safe_get("ali_custom_pubtopic"));
				nvram_set("ali_custom_pubtopic", custom_pubtopic);
			}				
		}
		if(strlen(nvram_safe_get("ali_custom_subtopic")) > 0)
		{
			if(strstr(nvram_safe_get("ali_custom_subtopic"), custom) == NULL)
			{
				sprintf(custom_subtopic, "%s/%s", custom, nvram_safe_get("ali_custom_subtopic"));
				nvram_set("ali_custom_subtopic", custom_subtopic);
			}				
		}
	}
}

#ifdef HAVE_FF2120210707MPFH
void FF2120210707MPFH_save_v25(webs_t wp, char *svrchn)
{
	nvram_set_param_chn(wp, "do_string_h",svrchn);
	nvram_set_param_chn(wp, "do_string_l",svrchn);
 	nvram_set_param_chn(wp, "do_ishex",svrchn);
	nvram_set_param_chn(wp, "relay_string_h",svrchn);
	nvram_set_param_chn(wp, "relay_string_l",svrchn);
	nvram_set_param_chn(wp, "relay_ishex",svrchn);
 	
}
#endif

int mqtt_proto_match(char *trnspro)
{
	if(smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_FF)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_FF_MQTT_NEW)
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_BAIDU_IOT)
	    ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ZHENGBANG_YUN)
	    ||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_TRNS)
	    ||smtgw_nv_match_int(trnspro, TRNS_PROTO_GENYUN)
#ifdef HAVE_GEN_YUN_V4
	     ||smtgw_nv_match_int(trnspro, TRNS_PROTO_GENYUN_V4)	
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ALI_YUN)
#endif
#ifdef HAVE_MQTT_ONENET
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET_IOT)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET_HY)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET_STUDIO)
#endif
#ifdef HAVE_FF6251100081521B
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_XASN)
#endif
#ifdef HAVE_FF62536000162198
		||(atoi(trnspro)==TRNS_PROTO_ZHENG_BANG)
#endif
#ifdef HAVE_FF625420001837F4_YK
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_YK_MQTT)
#endif
#ifdef HAVE_FF62533000243162
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_KANEDA)
#endif
#ifdef HAVE_FF8520200404P0LL_2
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_SANYUN)
#endif
#ifdef HAVE_FF62551000197E1D
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_YYXT)
#endif
#ifdef HAVE_FF625410001196A0
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_MIXIOT)
#endif
#ifdef HAVE_HUAWEI_IOTDA
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_HUAWEI_IOTDA)
#endif
#ifdef HAVE_FF62533000233ACD
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_YUNKE_HAIRONG)
#endif
#ifdef HAVE_MQTT_DAZK
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_DAZK)
#endif
#ifdef HAVE_ROMA_FF62537000140D17
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_ROMA)
#endif
#ifdef HAVE_FF62542000125940
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_QLS_MQTT)
#endif
#ifdef HAVE_FF62564000194A7B
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_KC)
#endif
#ifdef HAVE_FF625310015053EB
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_CTWING)
#endif
#ifdef HAVE_FF7980000009287F
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_ITALY_MQTT)
#endif
#ifdef HAVE_FF3420220524CD19
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_RUBAN_IOT)
#endif
#ifdef HAVE_FF625310012896D7_LIKONG
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_LIKONG)
#endif
#ifdef HAVE_FF4020220713DNWO
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_CUSTOM_MQTT)
#endif
#ifdef HAVE_FF625350005989AD_G100
		 || smtgw_nv_match_int( trnspro, TRNS_PROTO_QZDX )
#endif
#ifdef HAVE_FF9920221027C2KV
	     || smtgw_nv_match_int( trnspro, TRNS_PROTO_FZSW )
#endif
#ifdef HAVE_FF6254400014381E
		 ||smtgw_nv_match_int(trnspro, TRNS_PROTO_DQY)
#endif
#ifdef HAVE_FF62536000139F7C
		 ||smtgw_nv_match_int(trnspro, TRNS_PROTO_LKPT)
#endif
#ifdef HAVE_FF1220210121KN7Q
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_HM)
#endif
#ifdef HAVE_FF3820230308VGNK
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_WZSW)
#endif
#ifdef HAVE_FF6253100011046B
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_WPG_MQTT)
#endif
#ifdef HAVE_CTWING_NEW
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_CTWING_NEW)
#endif
#ifdef HAVE_AK_MQTT
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_YK)
#endif
#ifdef HAVE_FF9920230928Z1M9
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_ZF)
#endif
#ifdef HAVE_FF3620220217P3WK
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_CY)
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
		|| smtgw_nv_match_int(trnspro, TRNS_IOT_PLATFORM_ACCESS_PROTOCOL)
#endif
#ifdef HAVE_FF2220220408RFBP
		 ||smtgw_nv_match_int(trnspro, TRNS_PROTO_TXY)
#endif
#ifdef HAVE_MQTT_CGY2
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_CGY)
#endif
#ifdef HAVE_FF62531000190319_MQTT
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_PANDA_MQTT)
#endif
#ifdef HAVE_FF8520230417O8CI
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_YSD_MQTT)
#endif
#ifdef HAVE_FF625310004168A1_AKS
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_AKS_MQTT)
#endif	
#ifdef HAVE_FF62532000562275_JETLINK
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_JETLINKS)
#endif
#ifdef HAVE_FF6253300015819B_MQTT
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_IOT_MQTT)
#endif
#ifdef HAVE_FF6253300015819B_AES
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_AES_MQTT)
#endif
	)
	{
		return 1;
	}
	return 0;
}

int mqtt_topic_match(char *trnspro)
{
	if(smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_FF)
	    ||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_TRNS)
	    ||smtgw_nv_match_int(trnspro, TRNS_PROTO_BAIDU_IOT)
#ifdef HAVE_MQTT_ONENET
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET_IOT)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET_STUDIO)
#endif
#ifdef HAVE_FF62533000243162
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_KANEDA)
#endif
#ifdef HAVE_FF62551000197E1D
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_YYXT)
#endif
#ifdef HAVE_FF62533000233ACD
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_YUNKE_HAIRONG)
#endif
#ifdef HAVE_MQTT_DAZK
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_DAZK)
#endif
#ifdef HAVE_FF62542000125940
	    ||smtgw_nv_match_int(trnspro, TRNS_PROTO_QLS_MQTT)
#endif
#ifdef HAVE_FF625310015053EB
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_CTWING)
#endif
#ifdef HAVE_FF4020220713DNWO
			||smtgw_nv_match_int(trnspro, TRNS_PROTO_CUSTOM_MQTT)
#endif
#ifdef HAVE_FF625350005989AD_G100
		 ||smtgw_nv_match_int(trnspro, TRNS_PROTO_QZDX)
#endif
#ifdef HAVE_FF9920221027C2KV
	     || smtgw_nv_match_int( trnspro, TRNS_PROTO_FZSW )
#endif
#ifdef HAVE_FF62536000139F7C
		 ||smtgw_nv_match_int(trnspro, TRNS_PROTO_LKPT)
#endif
#ifdef HAVE_FF1220210121KN7Q
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_HM)
#endif
#ifdef HAVE_FF6253100011046B
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_WPG_MQTT)
#endif
#ifdef HAVE_AK_MQTT
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_YK)
#endif
#ifdef HAVE_FF9920230928Z1M9
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_ZF)
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
		|| smtgw_nv_match_int(trnspro, TRNS_IOT_PLATFORM_ACCESS_PROTOCOL)
#endif
#ifdef HAVE_FF3620220217P3WK
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_CY)
#endif
#ifdef HAVE_FF625310004168A1_AKS
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_AKS_MQTT)
#endif	
#ifdef HAVE_FF6253300015819B_MQTT
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_IOT_MQTT)
#endif
#ifdef HAVE_FF6253300015819B_AES
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_AES_MQTT)
#endif
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_HUAWEI_IOTDA)
	    )
	{
		return 1;
	}
	return 0;
}

int mqtt_clientid_match(char *trnspro)
{
	if(smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_FF)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_FF_MQTT_NEW)
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_TRNS)
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_GENYUN)
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_ZHENGBANG_YUN)
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_BAIDU_IOT)
#ifdef HAVE_MQTT_ONENET
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET_IOT)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET_STUDIO)
#endif
#ifdef HAVE_FF6251100081521B
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_XASN)
#endif
#ifdef HAVE_FF62536000162198
		||(atoi(trnspro)==TRNS_PROTO_ZHENG_BANG)
#endif
#ifdef HAVE_FF625420001837F4_YK
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_YK_MQTT)
#endif
#ifdef HAVE_FF62533000243162
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_KANEDA)
#endif
#ifdef HAVE_FF8520200404P0LL_2
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_SANYUN)
#endif
#ifdef HAVE_FF62551000197E1D
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_YYXT)
#endif
#ifdef HAVE_FF625410001196A0
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_MIXIOT)
#endif
#ifdef HAVE_HUAWEI_IOTDA
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_HUAWEI_IOTDA)
#endif
#ifdef HAVE_FF62533000233ACD
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_YUNKE_HAIRONG)
#endif
#ifdef HAVE_MQTT_DAZK
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_DAZK)
#endif
#ifdef HAVE_ROMA_FF62537000140D17
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_ROMA)
#endif
#ifdef HAVE_FF62542000125940
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_QLS_MQTT)
#endif
#ifdef HAVE_FF62564000194A7B
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_KC)
#endif
#ifdef HAVE_FF625310015053EB
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_CTWING)
#endif
#ifdef HAVE_FF7980000009287F
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ITALY_MQTT)
#endif
#ifdef HAVE_FF3420220524CD19
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_RUBAN_IOT)
#endif
#ifdef HAVE_FF625310012896D7_LIKONG
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_LIKONG)
#endif
#ifdef HAVE_FF4020220713DNWO
			||smtgw_nv_match_int(trnspro, TRNS_PROTO_CUSTOM_MQTT)
#endif
#ifdef HAVE_FF625350005989AD_G100
		 || smtgw_nv_match_int( trnspro, TRNS_PROTO_QZDX )
#endif
#ifdef HAVE_FF9920221027C2KV
	     || smtgw_nv_match_int( trnspro, TRNS_PROTO_FZSW )
#endif
#ifdef HAVE_FF6254400014381E
	     ||smtgw_nv_match_int(trnspro, TRNS_PROTO_DQY)
#endif
#ifdef HAVE_FF62536000139F7C
		 ||smtgw_nv_match_int(trnspro, TRNS_PROTO_LKPT)
#endif
#ifdef HAVE_FF1220210121KN7Q
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_HM)
#endif
#ifdef HAVE_FF722022052403YI
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_EDGE)
#endif
#ifdef HAVE_FF3820230308VGNK
			||smtgw_nv_match_int(trnspro, TRNS_PROTO_WZSW)
#endif
#ifdef HAVE_FF6253100011046B
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_WPG_MQTT)
#endif
#ifdef HAVE_CTWING_NEW
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_CTWING_NEW)
#endif
#ifdef HAVE_AK_MQTT
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_YK)
#endif
#ifdef HAVE_FF9920230928Z1M9
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_ZF)
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
		|| smtgw_nv_match_int(trnspro, TRNS_IOT_PLATFORM_ACCESS_PROTOCOL)
#endif
#ifdef HAVE_FF3620220217P3WK
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_CY)
#endif
#ifdef HAVE_MQTT_CGY2
		 ||smtgw_nv_match_int(trnspro, TRNS_PROTO_CGY)
#endif
#ifdef HAVE_FF62531000190319_MQTT
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_PANDA_MQTT)
#endif
#ifdef HAVE_FF8520230417O8CI
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_YSD_MQTT)
#endif
#ifdef HAVE_FF625310004168A1_AKS
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_AKS_MQTT)
#endif	
#ifdef HAVE_FF6253300015819B_MQTT
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_IOT_MQTT)
#endif
#ifdef HAVE_FF6253300015819B_AES
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_AES_MQTT)
#endif
		)
	{
		return 1;
	}
	return 0;
}

void mqtt_config_save(webs_t wp, char *svrchn, char *trnspro)
{
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"trnspro:%s",trnspro);
	nvram_set_param_chn(wp, "ser_remoteip",svrchn);
	nvram_set_param_chn(wp, "ser_remoteport",svrchn);
	nvram_set_param_chn(wp, "mqtt_username",svrchn);
	nvram_set_param_chn(wp, "mqtt_pswd",svrchn);
	nvram_set_param_chn(wp, "mqtt_heatbeattime",svrchn);
	if(!smtgw_nv_match_int(trnspro,TRNS_PROTO_MQTT_TRNS)) 
    {
    		nvram_set_param_chn(wp, "rpt_en",svrchn);
		nvram_set_param_chn(wp, "mqtt_keepalive",svrchn);
		nvram_set_param_chn(wp, "datachange",svrchn);
#ifdef HAVE_FF91202111305171
		nvram_set_param_chn(wp, "maxnode_hl",svrchn);
		nvram_set_param_chn(wp, "maxnode_nb",svrchn);
#else
		nvram_set_param_chn(wp, "maxnode",svrchn);
#endif
		nvram_set_param_chn(wp, "public_mqtt_keepalive",svrchn);
		nvram_set_param_chn(wp, "public_datachange",svrchn);
		nvram_set_param_chn(wp, "public_mqtt_enc",svrchn);
		nvram_set_param_chn(wp, "public_store_mode",svrchn);
		nvram_set_param_chn(wp, "public_clear_data",svrchn);
		nvram_set_param_chn(wp, "public_sslmode",svrchn);
		nvram_set_param_chn(wp, "public_datastore",svrchn);
		nvram_set_param_chn(wp, "datastore",svrchn);
		nvram_set_param_chn(wp, "store_mode",svrchn);
		nvram_set_param_chn(wp, "clear_data",svrchn);
#ifdef HAVE_SQLITE_HISTORY_DATA
		nvram_set_param_chn(wp, "store_size",svrchn);
#endif
	}
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_GENYUN)) 
    {
		nvram_set_param_chn(wp, "EquipCode",svrchn);
	}
#ifdef HAVE_FF2220221008RFAZ
    if(smtgw_nv_match_int(trnspro,TRNS_PROTO_MQTT_TRNS)) 
    {
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"save key and iv trnspro:%s",trnspro);
        nvram_set_param_chn(wp, "sm4_key",svrchn);
        nvram_set_param_chn(wp, "sm4_iv",svrchn);
    }
#endif
#ifdef HAVE_FF77202203077N74
	if (smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_FF))
	{
		// APP_TRACE("save key and iv[%s](%d)trnspro:%s", __func__, __LINE__, trnspro);
		nvram_set_param_chn(wp, "sm4_key", svrchn);
		nvram_set_param_chn(wp, "cameraid", svrchn);
	}
#endif
	nvram_set_param_chn(wp, "public_mqtt_psk",svrchn);
	nvram_set_param_chn(wp, "public_mqtt_psk_id",svrchn);

	nvram_set_param_chn(wp, "sslmode",svrchn);
	nvram_set_param_chn(wp, "mqtt_enc",svrchn);
	nvram_set_param_chn(wp, "sslmode",svrchn);
	nvram_set_param_chn(wp, "mqtt_psk",svrchn);
	nvram_set_param_chn(wp, "mqtt_psk_id",svrchn);
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_FF2220220408RFBP) || defined(HAVE_FF62532000562275_JETLINK)
	if ( smtgw_nv_match_int( trnspro, TRNS_PROTO_ALI_YUN ) 
		#ifdef HAVE_FF2220220408RFBP
		|| smtgw_nv_match_int( trnspro, TRNS_PROTO_TXY ) 
		#endif
		#ifdef HAVE_FF62532000562275_JETLINK
		|| smtgw_nv_match_int(trnspro, TRNS_PROTO_JETLINKS)
		#endif
		)
	{
		nvram_set_param_chn(wp, "ali_product_key",svrchn);
		nvram_set_param_chn(wp, "ali_device_name",svrchn);
		nvram_set_param_chn(wp, "connect_type",svrchn);
		nvram_set_param_chn(wp, "ali_subdev_check_cycle",svrchn);
		nvram_set_param_chn(wp, "ali_report_cycle",svrchn);
		nvram_set_param_chn(wp, "ali_custom_topic",svrchn);
		nvram_set_param_chn(wp, "ali_custom_pubtopic",svrchn);
		nvram_set_param_chn(wp, "ali_custom_subtopic",svrchn);
        nvram_set_param_chn(wp, "clientid",svrchn);
#ifdef HAVE_THREE_ELEMENTS
		nvram_set_param_chn(wp, "mqtt_region_custom",svrchn);
		nvram_set_param_chn(wp, "mqtt_region",svrchn);
		nvram_set_param_chn(wp, "ali_device_secret",svrchn);
		nvram_set_param_chn(wp, "ali_RandomNum",svrchn);
		nvram_set_param_chn(wp, "ali_connect_type",svrchn);
#endif
#if defined(HAVE_FF2220220408RFBP)
		nvram_set_param_chn( wp, "ali_product_secret", svrchn );
		nvram_set_param_chn( wp, "ali_device_secret", svrchn );
		nvram_set_param_chn( wp, "ali_encytype", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_year", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_mon", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_day", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_hour", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_min", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_sec", svrchn );
		nvram_set_param_chn( wp, "dynreg", svrchn );
		nvram_set_param_chn( wp, "txy_devicekey", svrchn );
#endif
#if defined(HAVE_FF62532000562275_JETLINK)
		nvram_set_param_chn( wp, "ali_product_secret", svrchn );
		nvram_set_param_chn( wp, "ali_device_secret", svrchn );
		nvram_set_param_chn( wp, "ali_encytype", svrchn );
		nvram_set_param_chn( wp, "productId", svrchn );
		nvram_set_param_chn( wp, "secureId", svrchn );
		nvram_set_param_chn( wp, "secureKey", svrchn );
		/*nvram_set_param_chn( wp, "tengxunyun_year", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_mon", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_day", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_hour", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_min", svrchn );
		nvram_set_param_chn( wp, "tengxunyun_sec", svrchn );
		nvram_set_param_chn( wp, "dynreg", svrchn );
		nvram_set_param_chn( wp, "txy_devicekey", svrchn );*/
#endif
    }
#endif
#ifdef HAVE_FF6251100081521B		
    if(smtgw_nv_match_int(trnspro, TRNS_PROTO_XASN))
    {
        nvram_set_param_chn(wp, "mqtt_pkey",svrchn);
    }
#endif
#ifdef HAVE_FF7980000009287F
    if(smtgw_nv_match_int(trnspro, TRNS_PROTO_ITALY_MQTT))
    {
        nvram_set_param_chn(wp, "mqtt_owner",svrchn);
        nvram_set_param_chn(wp, "mqtt_qos",svrchn);
        nvram_set_param_chn(wp, "mqtt_heatbeattime",svrchn);
	nvram_set_param_chn(wp, "ftpaddr",svrchn);
	nvram_set_param_chn(wp, "ftppath",svrchn);
        nvram_set_param_chn(wp, "ftpuser",svrchn);
        nvram_set_param_chn(wp, "ftppswd",svrchn);
	nvram_set_param_chn(wp, "ftpsvr_en",svrchn);
    }
#endif
#ifdef HAVE_FF3420220524CD19
    if(smtgw_nv_match_int(trnspro, TRNS_PROTO_RUBAN_IOT))
    {
        nvram_set_param_chn(wp, "mqtt_pubtopic",svrchn);
        nvram_set_param_chn(wp, "mqtt_subtopic",svrchn);
        nvram_set_param_chn(wp, "reporttype",svrchn);
        nvram_set_param_chn(wp, "mqtt_heatbeattime",svrchn);
    }
#endif
#ifdef HAVE_FF8520200404P0LL_2
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_SANYUN))
	{
		nvram_set_param_chn(wp, "sanyun_mqtt_num_pre",svrchn);
		nvram_set_param_chn(wp, "sanyun_upload_timeout",svrchn);
	}
#endif
	if(mqtt_topic_match(trnspro)) {
		//mqtt
#ifdef HAVE_SMTGW_ITERATION
		if (smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_FF)) {
			mqtt_mult_topic_save(wp);
		}
		else {
			nvram_set_param_chn(wp, "mqtt_pubtopic", svrchn);
			nvram_set_param_chn(wp, "mqtt_subtopic", svrchn);
		}
#else
		nvram_set_param_chn(wp, "mqtt_pubtopic", svrchn);
		nvram_set_param_chn(wp, "mqtt_subtopic", svrchn);
#endif
#ifdef HAVE_FF62544002080BBC_2
		nvram_set_param_chn(wp, "mqtt_subtopic_read",svrchn);
#endif
#ifdef HAVE_FF3020210805FDTM
		nvram_set_param_chn(wp, "mqtt_pubtopic_2", svrchn);
		nvram_set_param_chn(wp, "mqtt_pubtopic_3", svrchn);
		nvram_set_param_chn(wp, "mqtt_pubtopic_4", svrchn);
		nvram_set_param_chn(wp, "mqtt_pubtopic_5", svrchn);
#endif

	}
#ifdef HAVE_ONENET_HY
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_ONENET_HY))
	{
		nvram_set_param_chn(wp, "PRO_ID",svrchn);
		nvram_set_param_chn(wp, "PRO_KEY",svrchn);
		nvram_set_param_chn(wp, "imsi_funcid",svrchn);
		nvram_set_param_chn(wp, "imei_funcid",svrchn);
		nvram_set_param_chn(wp, "lac_funcid",svrchn);
		nvram_set_param_chn(wp, "cid_funcid",svrchn);
		nvram_set_param_chn(wp, "solfver_funcid",svrchn);
	}
#endif
#ifdef HAVE_FF625310015053EB
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_CTWING))
	{
		nvram_set_param_chn(wp, "flow_limit_onoff",svrchn);
        nvram_set_param_chn(wp, "flow_type",svrchn);
		nvram_set_param_chn(wp, "flow_limit_threshold",svrchn);
		nvram_set_param_chn(wp, "weak_signal_threshold",svrchn);
		nvram_set_param_chn(wp, "cpu_utilization_threshold",svrchn);
		nvram_set_param_chn(wp, "cpu_temperature_threshold",svrchn);
		nvram_set_param_chn(wp, "mem_utilization_threshold",svrchn);
		nvram_set_param_chn(wp, "mqtt_transfer_itv",svrchn);
		nvram_set_param_chn(wp, "mqtt_data_itv",svrchn);
		nvram_set_param_chn(wp, "mqtt_info_itv",svrchn);
	}
#endif
#ifdef HAVE_MQTT_ONENET
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_ONENET)
        ||smtgw_nv_match_int(trnspro,TRNS_PROTO_ONENET_IOT)
        ||smtgw_nv_match_int(trnspro,TRNS_PROTO_ONENET_STUDIO))
	{
		nvram_set_param_chn(wp, "onenet_productid",svrchn);
		nvram_set_param_chn(wp, "onenet_deviceid",svrchn);
		nvram_set_param_chn(wp, "onenet_authinfo",svrchn);
		nvram_set_param_chn(wp, "onenet_year",svrchn);
		nvram_set_param_chn(wp, "onenet_mon",svrchn);
		nvram_set_param_chn(wp, "onenet_day",svrchn);
		nvram_set_param_chn(wp, "onenet_hour",svrchn);
		nvram_set_param_chn(wp, "onenet_min",svrchn);
		nvram_set_param_chn(wp, "onenet_sec",svrchn);
		nvram_set_param_chn(wp, "onenet_encytype",svrchn);
		nvram_set_param_chn(wp, "reporttype",svrchn);
		nvram_set_param_chn(wp, "registtype",svrchn);
		nvram_set_param_chn(wp, "productname",svrchn);
        nvram_set_param_chn(wp, "connect_type",svrchn);
        nvram_set_param_chn(wp, "ali_subdev_check_cycle",svrchn);
	}
#endif
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_FF_MQTT_NEW)||smtgw_nv_match_int(trnspro,TRNS_PROTO_MQTT_FF)
#ifdef HAVE_FF1220210121KN7Q
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_HM)
#endif
	)
	{
		//ff_mqtt
		nvram_set_param_chn(wp, "usesn",svrchn);
		nvram_set_param_chn(wp, "mutchange",svrchn);
#ifdef HAVE_FF62533000172974
		
		nvram_set_param_chn(wp, "svrchk",svrchn);
		nvram_set_param_chn(wp, "svrchkintv",svrchn);
		
#endif
#ifdef HAVE_TURKISH
		nvram_set_param_chn(wp, "mqtt_interval", svrchn);
#endif
#ifdef HAVE_FF052023111658JO
		nvram_set_param_chn(wp, "mqtt_siteName", svrchn);
		nvram_set_param_chn(wp, "mqtt_siteType", svrchn);
		nvram_set_param_chn(wp, "mqtt_deviceName", svrchn);
		nvram_set_param_chn(wp, "mqtt_deviceType", svrchn);
		nvram_set_param_chn(wp, "mqtt_csu_type", svrchn);	
#endif
#ifdef HAVE_FF1220210121KN7Q
		nvram_set_param_chn(wp, "hashMethod",svrchn);
		nvram_set_param_chn(wp, "subdev_report",svrchn);
#endif
	}	
#ifdef HAVE_FF6255000124101E
	if (smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_FF))
	{
		// ff_mqtt

		nvram_set_param_chn(wp, "mqtt_aename", svrchn);
		nvram_set_param_chn(wp, "mqtt_eventname", svrchn);
#ifdef HAVE_FF3920230828PADJ
		nvram_set_param_chn(wp, "mqtt_numtime", svrchn);
		nvram_set_param_chn(wp, "send_data_time", svrchn);
#endif
	}
#endif
		
	if(mqtt_clientid_match(trnspro))
	{
		nvram_set_param_chn(wp, "clientid",svrchn);
#if defined(HAVE_FF8820220827WNJJ) || defined(HAVE_FF8920211022V0OX)
		nvram_set_param_chn(wp, "device_status_en",svrchn);
#endif
#ifdef HAVE_FF8920211022V0OX
		nvram_set_param_chn(wp, "device_status_itv",svrchn);
#endif
	}
#ifdef HAVE_FF0420211209DXGL
		nvram_set_param_chn(wp, "Company",svrchn);
		nvram_set_param_chn(wp, "Gateway",svrchn);
#endif
#ifdef HAVE_FF9020230208426O
	nvram_set_param_chn( wp, "accessKeyId", svrchn );
	nvram_set_param_chn( wp, "username", svrchn );
	nvram_set_param_chn( wp, "secretCode", svrchn );
	nvram_set_param_chn( wp, "aes_encry", svrchn );
#endif
#ifdef HAVE_FF6252100019923C_THINGSBOARD
	nvram_set_param_chn( wp, "json_report_type", svrchn );
#endif
		#ifdef HAVE_HUAWEI_IOTDA
		#ifndef HAVE_FF80202210317W0A
		//if(nvram_match(trnspro, TRNS_PROTO_HUAWEI_IOTDA))
		{
			nvram_set_param_chn(wp, "serviceid",svrchn);
		}
		#endif
		#endif
#ifdef HAVE_FF62536000162198
	if(atoi(trnspro)==TRNS_PROTO_ZHENG_BANG)
	{
		nvram_set_param_chn(wp, "boxname",svrchn);
		nvram_set_param_chn(wp, "hrt",svrchn);
		nvram_set_param_chn(wp, "hrt_hex",svrchn);
	}	
#endif
#ifdef HAVE_FF62536000162198_2
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_ZHENGBANG_YUN))
	{
		nvram_set_param_chn(wp, "boxname",svrchn);
	}
#endif
#ifdef HAVE_FF62533000233ACD
    if(smtgw_nv_match_int(trnspro,TRNS_PROTO_YUNKE_HAIRONG))
    {
        nvram_set_param_chn(wp, "mdbsnum",svrchn);
        nvram_set_param_chn(wp, "Slave_1",svrchn);
        nvram_set_param_chn(wp, "Slave_2",svrchn);
        nvram_set_param_chn(wp, "Slave_3",svrchn);
        nvram_set_param_chn(wp, "Slave_4",svrchn);
    }
#endif
#ifdef HAVE_MQTT_DAZK
    if(smtgw_nv_match_int(trnspro,TRNS_PROTO_DAZK))
    {
        //dazk
        nvram_set_param_chn(wp, "msgId",svrchn);
        nvram_set_param_chn(wp, "ProductKey",svrchn);
        nvram_set_param_chn(wp, "deviceName",svrchn);
    }
#endif
#ifdef HAVE_FF62535000239393
    if(smtgw_nv_match_int(trnspro,TRNS_PROTO_MQTT_FF))
    {
        nvram_set_param(wp, "industryid");
    } 
#endif
#ifdef HAVE_FF625310012896D7_LIKONG
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_LIKONG)) {
		save_FF625310012896D7(wp, svrchn);
	}
#endif
#ifdef HAVE_GEN_YUN_V4
	save_genyun_v4(wp);
#endif
#ifdef HAVE_FF9920221027C2KV
    if ( smtgw_nv_match_int( trnspro, TRNS_PROTO_FZSW ) )
	{
		nvram_set_param_chn( wp, "dataNum", svrchn );
	}
#endif
#ifdef HAVE_MQTT_CGY2
	if ( smtgw_nv_match_int( trnspro, TRNS_PROTO_CGY ) )
	{
		nvram_set_param_chn( wp, "mqtt_heatbeattime", svrchn );
		nvram_set_param_chn( wp, "mqtt_eventtime", svrchn );
	}
#endif
#ifdef HAVE_FF4120230328CHHR
	if (smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_FF))
	{
		nvram_set_param_chn(wp, "projectId", svrchn);
	}
#endif

#ifdef HAVE_FF04202002146LS0
	if (smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_FF))
	{
		nvram_set_param_chn(wp, "AmapKey", svrchn);
	}
#endif
#ifdef HAVE_FF62531000190319_MQTT
	if ( smtgw_nv_match_int( trnspro, TRNS_PROTO_PANDA_MQTT ) )
	{
		nvram_set_param_chn( wp, "projectName", svrchn );
		nvram_set_param_chn( wp, "deviceName", svrchn );
		nvram_set_param_chn( wp, "devSN", svrchn );
	}
#endif
#ifdef HAVE_FF4120230328CHHR
    if(smtgw_nv_match_int(trnspro,TRNS_PROTO_MQTT_FF)) {
		 nvram_set_param_chn(wp, "projectId",svrchn);
	}
#endif
#ifdef HAVE_FF8520230417O8CI
	if(smtgw_nv_match_int(trnspro, TRNS_PROTO_YSD_MQTT))
	{
		nvram_set_param_chn(wp, "deviceID",svrchn);
	}
#endif

#ifdef HAVE_FF3820230308VGNK
	save_wzsw(wp);
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	iot_platform_param_save(wp);
#endif
}
#if defined(HAVE_FF3320220516WJ5Q)
void save_io_control(webs_t wp)
{
	nvram_set_param( wp, "io_control_en" );
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "io_out3_id = %s",  nvram_safe_get("io_out3_id"));
	nvram_set_param( wp, "io_out3" );
	nvram_set_param( wp, "io_out4" );
	/*nvram_set_param( wp, "io_out3_id" );
	nvram_set_param( wp, "relay_id" );*/
	nvram_set_param( wp, "smtgw_intsel" );
	nvram_set_param( wp, "write_name" );
	nvram_set_param( wp, "write_msg" );

	//nvram_commit();
}
void fun_custom_button(webs_t wp)
{
	uint8_t write_name[64] = "";
	strcpy( write_name, websGetVar( wp, "BID", NULL ) );
	nvram_set("ifnameBID", write_name);
	uint8_t smtgw_intsel[64] = "";
	strcpy( smtgw_intsel, websGetVar( wp, "IFNAME", NULL ) );
	nvram_set("ifnamecom", smtgw_intsel);
	uint8_t write_msg[256] = "";
	strcpy( write_msg, websGetVar( wp, "MSG", NULL ) );
	nvram_set("ifnamemsg", write_msg);
}
#ifdef HAVE_FF0820220318C0QL
void del_custom_button(webs_t wp)
{
	uint8_t write_name[16] = "";
	strcpy( write_name, websGetVar( wp, "BID", NULL ) );
	int i = 0, is_delte = 0; 
	uint8_t devlist[99*1024]="";
	uint8_t write_name_s[64] = "";
	uint8_t smtgw_intsel_s[64] = "";
	uint8_t write_ip_s[64] = "";
	uint8_t write_port_s[64] = "";
	uint8_t write_distribution_mode_s[64] = "";
	uint8_t write_itv_s[64] = "";
	uint8_t write_msg_s[256] = "";
	uint8_t word[99*1024]="";
	strcpy(devlist, nvram_safe_get("write_msg_list"));
	uint8_t *t = NULL;
	uint8_t *pTmpbuf = NULL;
	pTmpbuf = devlist;
	int write_msg_cnt = atoi(nvram_safe_get("write_msg_cnt"));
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
					is_delte = 1;
				}
				else
				{
					strcat(word, write_name_s);
					strcat(word, ",");
				}
			}
		}
		if( i%7 == 1 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(smtgw_intsel_s, 0, sizeof(smtgw_intsel_s));
				sprintf(smtgw_intsel_s, "%s", t);
				if(is_delte != 1)
				{
					strcat(word, smtgw_intsel_s);
					strcat(word, ",");
				}
			}
		}
		if( i%7 == 2 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_ip_s, 0, sizeof(write_ip_s));
				sprintf(write_ip_s, "%s", t);
				if(is_delte != 1)
				{
					strcat(word, write_ip_s);
					strcat(word, ",");
				}
			}
		}
		if( i%7 == 3 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_port_s, 0, sizeof(write_port_s));
				sprintf(write_port_s, "%s", t);
				if(is_delte != 1)
				{
					strcat(word, write_port_s);
					strcat(word, ",");
				}
			}
		}
		if( i%7 == 4 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_distribution_mode_s, 0, sizeof(write_distribution_mode_s));
				sprintf(write_distribution_mode_s, "%s", t);
				if(is_delte != 1)
				{
					strcat(word, write_distribution_mode_s);
					strcat(word, ",");
				}
			}
		}
		if( i%7 == 5 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_itv_s, 0, sizeof(write_itv_s));
				sprintf(write_itv_s, "%s", t);
				if(is_delte != 1)
				{
					strcat(word, write_itv_s);
					strcat(word, ",");
				}
			}
		}
		if( i%7 == 6 )
		{
			t = strsep(&pTmpbuf, " ");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_msg_s, 0, sizeof(write_msg_s));
				sprintf(write_msg_s, "%s", t);
				if(is_delte == 1)
				{
					is_delte = 0;
				}
				else
				{
					strcat(word, write_msg_s);
					strcat(word, " ");
				}
			}
		}
	}
	nvram_set("write_msg_list", word);
	write_msg_cnt--;
	uint8_t cnt_s[32] = "";
	sprintf(cnt_s, "%d", write_msg_cnt);
	nvram_set("write_msg_cnt", cnt_s);
}

#else
void del_custom_button(webs_t wp)
{
	uint8_t write_name[16] = "";
	strcpy( write_name, websGetVar( wp, "BID", NULL ) );
	int i = 0, is_delte = 0; 
	uint8_t devlist[99*1024]="";
	uint8_t write_name_s[64] = "";
	uint8_t smtgw_intsel_s[64] = "";
	uint8_t write_msg_s[256] = "";
	uint8_t word[99*1024]="";
	strcpy(devlist, nvram_safe_get("write_msg_list"));
	uint8_t *t = NULL;
	uint8_t *pTmpbuf = NULL;
	pTmpbuf = devlist;
	int write_msg_cnt = atoi(nvram_safe_get("write_msg_cnt"));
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
					is_delte = 1;
				}
				else
				{
					strcat(word, write_name_s);
					strcat(word, ",");
				}
			}
		}
		if( i%3 == 1 )
		{
			t = strsep(&pTmpbuf, ",");
			if(t != NULL && strcmp(t, " "))
			{
				memset(smtgw_intsel_s, 0, sizeof(smtgw_intsel_s));
				sprintf(smtgw_intsel_s, "%s", t);
				if(is_delte != 1)
				{
					strcat(word, smtgw_intsel_s);
					strcat(word, ",");
				}
			}
		}
		if( i%3 == 2 )
		{
			t = strsep(&pTmpbuf, " ");
			if(t != NULL && strcmp(t, " "))
			{
				memset(write_msg_s, 0, sizeof(write_msg_s));
				sprintf(write_msg_s, "%s", t);
				if(is_delte == 1)
				{
					is_delte = 0;
				}
				else
				{
					strcat(word, write_msg_s);
					strcat(word, " ");
				}
			}
		}
	}
	nvram_set("write_msg_list", word);
	write_msg_cnt--;
	uint8_t cnt_s[32] = "";
	sprintf(cnt_s, "%d", write_msg_cnt);
	nvram_set("write_msg_cnt", cnt_s);
}
#endif
#endif
#ifdef HAVE_FF3620220217P3WK
void save_multtopic(webs_t wp)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	char *datasvrchn = websGetVar(wp, "datasvrchn", NULL);
	char topiccnt_buf[10] = "";
	char topiccnt[10] = "";
	sprintf(topiccnt_buf,"topiccnt%s",datasvrchn);
	sprintf(topiccnt,"%s",nvram_safe_get(topiccnt_buf));

	int topiccnt_atoi = atoi(topiccnt);
	char *pub_topic_value = NULL;
	for(int i = 0; i < topiccnt_atoi; i++)
	{
		char pub_topic[24] = "";
		sprintf(pub_topic,"pub_topic%s%d",datasvrchn,i);
		pub_topic_value = websGetVar(wp, pub_topic, NULL);
		if(pub_topic_value != NULL && strlen(pub_topic_value) > 0)
		{
			nvram_safe_set(pub_topic,pub_topic_value);
		}
	}

	nvram_commit();

}
#endif
#ifdef HAVE_FF59202101221IBC
int ends_with(const char *str, const char *target) {
    size_t str_len = strlen(str);
    size_t target_len = strlen(target);

    if (target_len > str_len) {
        return 0;
    }
    const char *str_end = str + str_len - target_len;
    return strncmp(str_end, target, target_len) == 0;
}
#endif
void centercfg_save_v25(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	nvram_set_param(wp, "centercnt");
	int cnt = atoi(nvram_safe_get("centercnt"));

	char *dpu100_en = websGetVar(wp, "smtgw_en", NULL);
	nvram_set("smtgw_en", dpu100_en);
#ifdef HAVE_SW
	nvram_set("smtgw_debug", websGetVar(wp, "smtgw_debug", NULL));
#endif
	char svrchn[10] = "";
	strcpy(svrchn, websGetVar(wp, "datasvrchn", NULL));
	//char *svrchn = websGetVar(wp, "datasvrchn", NULL);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"datasvrchn:%s", svrchn);
	nvram_set_param_chn(wp, "trnsprosel",svrchn);
	nvram_set_param_chn(wp, "trnsprosubsel",svrchn);
	nvram_set_param_chn(wp, "trnspro",svrchn);
	//nvram_set_param_chn(wp, "svr_en",svrchn);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	char trnspro[64]="";
	char trns[64]="";
	sprintf(trns, "trnspro%s", svrchn);
	strcpy(trnspro, nvram_safe_get(trns));
	if(mqtt_proto_match(trnspro)) 
    {
		mqtt_config_save(wp, svrchn, trnspro);
	}

	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_TCPSVR)){
		nvram_set_param_chn(wp, "listen_port",svrchn);
	}
	else if (smtgw_nv_match_int(trnspro, TRNS_PROTO_PORT) || smtgw_nv_match_int(trnspro, TRNS_PROTO_DCTCP) || smtgw_nv_match_int(trnspro, TRNS_PROTO_DCUDP))
	{
		nvram_set_param_chn(wp, "ser_remoteip", svrchn);
		nvram_set_param_chn(wp, "ser_remoteport", svrchn);
		nvram_set_param_chn(wp, "dtudeviceid", svrchn);
		nvram_set_param_chn(wp, "device_number", svrchn);

#ifdef HAVE_FF36202002147XF9
		nvram_set_param_chn(wp, "rpt_intv",svrchn);
#endif
#ifdef HAVE_FF2120210707MPFH
		FF2120210707MPFH_save_v25(wp, svrchn);
#endif
#ifdef HAVE_FF2020231017D4A6
		nvram_set_param_chn(wp, "regst_intv", svrchn);
#endif
	 }
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_CUSTOM))
	 {
	 	nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
	 	nvram_set_param_chn(wp, "pkgformt",svrchn);
		nvram_set_param_chn(wp, "regstpkg",svrchn);
		nvram_set_param_chn(wp, "hrtpkg",svrchn);
#ifdef HAVE_FF36202002147XF9
		nvram_set_param_chn(wp, "rpt_intv",svrchn);
#endif
#ifdef HAVE_FF2120210707MPFH
		FF2120210707MPFH_save_v25(wp, svrchn);
#endif
	 }
#ifndef HAVE_ALI_IOT_MDBS_NEW
	 else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_ALI_YUN))
	 {
	 	//ali
	 	nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
	 	nvram_set_param_chn(wp, "connect_type",svrchn);
		nvram_set_param_chn(wp, "ali_subdev_check_cycle",svrchn);
		nvram_set_param_chn(wp, "ali_product_key",svrchn);
		nvram_set_param_chn(wp, "ali_product_secret",svrchn);
		nvram_set_param_chn(wp, "ali_device_name",svrchn);
		nvram_set_param_chn(wp, "ali_device_secret",svrchn);
		nvram_set_param_chn(wp, "ali_report_cycle",svrchn);
		nvram_set_param_chn(wp, "ali_datachange",svrchn);
		nvram_set_param_chn(wp, "ali_custom_topic",svrchn);
		nvram_set_param_chn(wp, "ali_custom_pubtopic",svrchn);
		nvram_set_param_chn(wp, "ali_custom_subtopic",svrchn);
#ifdef HAVE_THREE_ELEMENTS
		nvram_set_param_chn(wp, "mqtt_region_custom",svrchn);
		nvram_set_param_chn(wp, "mqtt_region",svrchn);
		nvram_set_param_chn(wp, "ali_connect_type",svrchn);
		nvram_set_param_chn(wp, "ali_RandomNum",svrchn);
#endif
#ifdef HAVE_FF62544000333442
		nvram_set_param_chn(wp, "accessKey_id",svrchn);
		nvram_set_param_chn(wp, "accessKey_secret",svrchn);
#endif
	 }
#endif

#ifdef HAVE_FF6253300011388E
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_UNILINK))
	{
		//unilink
		nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
		nvram_set_param_chn(wp, "connect_type",svrchn);
		nvram_set_param_chn(wp, "unilink_hashMethod",svrchn);
		nvram_set_param_chn(wp, "unilink_subdev_check_cycle",svrchn);
		nvram_set_param_chn(wp, "unilink_pk",svrchn);
		nvram_set_param_chn(wp, "unilink_devId",svrchn);
		nvram_set_param_chn(wp, "unilink_devSecret",svrchn);
		nvram_set_param_chn(wp, "unilink_random",svrchn);
		nvram_set_param_chn(wp, "unilink_cmdnam",svrchn);
		nvram_set_param_chn(wp, "mqtt_keepalive",svrchn);
		nvram_set_param_chn(wp, "maxnode",svrchn);
		nvram_set_param_chn(wp, "datachange",svrchn);
		nvram_set_param_chn(wp, "datastore",svrchn);
		nvram_set_param_chn(wp, "store_mode",svrchn);
		nvram_set_param_chn(wp, "clear_data",svrchn);
		nvram_set_param_chn(wp, "sslmode",svrchn);
		nvram_set_param_chn(wp, "mqtt_enc",svrchn);
		nvram_set_param_chn(wp, "mqtt_psk",svrchn);
		nvram_set_param_chn(wp, "mqtt_psk_id",svrchn);
	}
#endif
<<<<<<< HEAD
=======
#ifdef HAVE_FF62535000239393_FG100
    if(smtgw_nv_match_int(trnspro,TRNS_PROTO_YD_MQTT))
    {
		nvram_set_param_chn(wp, "device_model_id",svrchn);
    } 
#endif
#ifdef HAVE_FF80202210317W0A
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_HUAWEI_IOTDA))
	{
		nvram_set_param_chn(wp, "device_id",svrchn);
	} 
#endif
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
#ifdef HAVE_FF6253300015819B_MQTT
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_IOT_MQTT))
	{
        nvram_set_param_chn(wp, "http_sm4_key",svrchn);
        nvram_set_param_chn(wp, "http_sm4_iv",svrchn);
	}
#endif
#ifdef HAVE_FF6253300015819B_AES
	if(smtgw_nv_match_int(trnspro,TRNS_PROTO_AES_MQTT))
	{
		nvram_set_param_chn(wp, "enterpriseId",svrchn);
		nvram_set_param_chn(wp, "aesKey",svrchn);
		nvram_set_param_chn(wp, "aesIv",svrchn);
	}
#endif
#ifdef HAVE_FF4020220713DNWO
    if(smtgw_nv_match_int(trnspro,TRNS_PROTO_CUSTOM_MQTT))
    {
		
		nvram_set_param_chn(wp, "time_id_en",svrchn);
        nvram_set_param_chn(wp, "time_id",svrchn);
		
		nvram_set_param_chn(wp, "sn_id_en",svrchn);
		nvram_set_param_chn(wp, "sn_id",svrchn);
		
		nvram_set_param_chn(wp, "clint_id_en",svrchn);
		nvram_set_param_chn(wp, "clint_id",svrchn);
		
		nvram_set_param_chn(wp, "content_id_en",svrchn);
		nvram_set_param_chn(wp, "content_id",svrchn);

		nvram_set_param_chn(wp, "timedown_id_en",svrchn);
		nvram_set_param_chn(wp, "timedown_id",svrchn);

		nvram_set_param_chn(wp, "sndown_id_en",svrchn);
		nvram_set_param_chn(wp, "sndown_id",svrchn);

		nvram_set_param_chn(wp, "clintdown_id_en",svrchn);
		nvram_set_param_chn(wp, "clintdown_id",svrchn);
		
		nvram_set_param_chn(wp, "slave_id_en",svrchn);
		nvram_set_param_chn(wp, "slavedown_id",svrchn);

		nvram_set_param_chn(wp, "datadown_id_en",svrchn);
		nvram_set_param_chn(wp, "datadown_id",svrchn);

		nvram_set_param_chn(wp, "valuedown_id_en",svrchn);
		nvram_set_param_chn(wp, "valuedown_id",svrchn);

    } 
#endif

#ifdef HAVE_FF6251100081521B
    else if(smtgw_nv_match_int(trnspro, TRNS_PROTO_XASN))
    {
        nvram_set_param_chn(wp, "mqtt_pkey",svrchn);
    }
#endif
#ifdef HAVE_FF7980000009287F
    else if(smtgw_nv_match_int(trnspro, TRNS_PROTO_ITALY_MQTT))
    {
        nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
        nvram_set_param_chn(wp, "mqtt_username",svrchn);
        nvram_set_param_chn(wp, "clientid",svrchn);
		nvram_set_param_chn(wp, "mqtt_pswd",svrchn);
        nvram_set_param_chn(wp, "mqtt_keepalive",svrchn);
        nvram_set_param_chn(wp, "mqtt_heatbeattime",svrchn);
		nvram_set_param_chn(wp, "maxnode",svrchn);
		nvram_set_param_chn(wp, "datachange",svrchn);
		nvram_set_param_chn(wp, "datastore",svrchn);
		nvram_set_param_chn(wp, "store_mode",svrchn);
		nvram_set_param_chn(wp, "clear_data",svrchn);
		nvram_set_param_chn(wp, "sslmode",svrchn);
		nvram_set_param_chn(wp, "mqtt_enc",svrchn);
		nvram_set_param_chn(wp, "mqtt_psk",svrchn);
		nvram_set_param_chn(wp, "mqtt_psk_id",svrchn);
        nvram_set_param_chn(wp, "mqtt_owner",svrchn);
        nvram_set_param_chn(wp, "mqtt_qos",svrchn);
    }
#endif
#ifdef HAVE_FF3420220524CD19
    else if(smtgw_nv_match_int(trnspro, TRNS_PROTO_RUBAN_IOT))
    {
        nvram_set_param_chn(wp, "ser_remoteip",svrchn);
        nvram_set_param_chn(wp, "ser_remoteport",svrchn);
        nvram_set_param_chn(wp, "mqtt_username",svrchn);
        nvram_set_param_chn(wp, "clientid",svrchn);
        nvram_set_param_chn(wp, "mqtt_pswd",svrchn);
        nvram_set_param_chn(wp, "mqtt_pubtopic",svrchn);
	    nvram_set_param_chn(wp, "mqtt_subtopic",svrchn);
        nvram_set_param_chn(wp, "reporttype",svrchn);
        nvram_set_param_chn(wp, "mqtt_keepalive",svrchn);
        nvram_set_param_chn(wp, "mqtt_heatbeattime",svrchn);
        nvram_set_param_chn(wp, "maxnode",svrchn);
        nvram_set_param_chn(wp, "datachange",svrchn);
        nvram_set_param_chn(wp, "datastore",svrchn);
        nvram_set_param_chn(wp, "store_mode",svrchn);
        nvram_set_param_chn(wp, "clear_data",svrchn);
        nvram_set_param_chn(wp, "sslmode",svrchn);
        nvram_set_param_chn(wp, "mqtt_enc",svrchn);
        nvram_set_param_chn(wp, "mqtt_psk",svrchn);
        nvram_set_param_chn(wp, "mqtt_psk_id",svrchn);
    }
#endif
#ifdef HAVE_FF8520230417O8CI
	else if(smtgw_nv_match_int(trnspro, TRNS_PROTO_YSD_MQTT))
	{
		nvram_set_param_chn(wp, "deviceID",svrchn);
	}
#endif
#ifdef HAVE_YFGW
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_YFGW))
	{
		//yfgw
		nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
		nvram_set_param_chn(wp, "yfgw_pk",svrchn);
		nvram_set_param_chn(wp, "yfgw_devKey",svrchn);
		nvram_set_param_chn(wp, "yfgw_hashMethod",svrchn);
		nvram_set_param_chn(wp, "yfgw_devSecret",svrchn);
		nvram_set_param_chn(wp, "mqtt_keepalive",svrchn);
		nvram_set_param_chn(wp, "maxnode",svrchn);
		nvram_set_param_chn(wp, "datachange",svrchn);
		nvram_set_param_chn(wp, "datastore",svrchn);
		nvram_set_param_chn(wp, "store_mode",svrchn);
		nvram_set_param_chn(wp, "clear_data",svrchn);
		nvram_set_param_chn(wp, "sslmode",svrchn);
		nvram_set_param_chn(wp, "mqtt_enc",svrchn);
		nvram_set_param_chn(wp, "mqtt_psk",svrchn);
		nvram_set_param_chn(wp, "mqtt_psk_id",svrchn);
#ifdef HAVE_FF62533000369DBD_F3x26
		nvram_set_param_chn(wp, "data_status", svrchn);
		//system("nvram set SN='$(nvram get imei)';nvram commit");
#endif

	}
#endif
#ifdef HAVE_FF70202304116500
	else if (smtgw_nv_match_int(trnspro, TRNS_PROTO_VITO))
	{
		// vito
		nvram_set_param_chn(wp, "ser_remoteip", svrchn);
		nvram_set_param_chn(wp, "ser_remoteport", svrchn);
		// nvram_set_param_chn(wp, "http_method",svrchn);
		nvram_set_param_chn(wp, "vito_deviceid", svrchn);
		nvram_set_param_chn(wp, "vito_devicename", svrchn);
		nvram_set_param_chn(wp, "vito_brand", svrchn);
		nvram_set_param_chn(wp, "vito_model", svrchn);
		nvram_set_param_chn(wp, "vito_devicetype", svrchn);
		nvram_set_param_chn(wp, "http_report_cycle", svrchn);
	}
#endif
#ifdef HAVE_FF9920221027C2KV
	else if ( smtgw_nv_match_int( trnspro, TRNS_PROTO_FZSW ) )
	{
		nvram_set_param_chn( wp, "dataNum", svrchn );
	}
#endif
	else if ( smtgw_nv_match_int( trnspro, TRNS_PROTO_MQTT_PUAOYUN ) )
	 {
		//puaoyun
		nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
	 	nvram_set_param_chn(wp, "deviceid",svrchn);
		nvram_set_param_chn(wp, "mqttuser",svrchn);
		nvram_set_param_chn(wp, "mqttreport",svrchn);
		nvram_set_param_chn(wp, "pswd",svrchn);
		nvram_set_param_chn(wp, "key",svrchn);
		
	 }
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_MQTT_GIZWITS))
	 {
		//gizwits
		//nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		//nvram_set_param_chn(wp, "ser_remoteport",svrchn);
		nvram_set_param_chn(wp, "gizwitskey",svrchn);
		
	 }
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_AZURE))
	 {
		//azure
		//nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		//nvram_set_param_chn(wp, "ser_remoteport",svrchn);
		nvram_set_param_chn(wp, "azure_connect_string",svrchn);
		
	 }

	else if(smtgw_nv_match_int(trnspro, TRNS_PROTO_TCPCLI) || smtgw_nv_match_int(trnspro,TRNS_PROTO_MRTU_MTCP)
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_DLT645_MDBS_TCP)
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_MDBS_TCP)
        #ifdef HAVE_FF1120221107APSU
        || smtgw_nv_match_int(trnspro,TRNS_PROTO_TCP_RZHCIOT)
        #endif
    )
    {
		//modbus rtu/tcp
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		nvram_set_param_chn(wp, "wkmode",svrchn);
		nvram_set_param_chn(wp, "listen_port",svrchn);
		nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
        nvram_set_param_chn(wp, "mdbsslid",svrchn);
		#ifdef HAVE_FF33202403282IOD
		nvram_set_param_chn(wp, "flt32_order_modbus_tcp_up", svrchn);
		#endif
        #ifdef HAVE_FF1120221107APSU
        nvram_set_param_chn(wp, "dtudeviceid",svrchn);
        nvram_set_param_chn(wp, "mqtt_keepalive",svrchn);
        #endif
        #ifdef HAVE_ZM100
        nvram_set_param_chn(wp, "well_type",svrchn);
        nvram_set_param_chn(wp, "pre_meter_type1",svrchn);
        nvram_set_param_chn(wp, "pre_meter_type2",svrchn);
        nvram_set_param_chn(wp, "pre_meter_type3",svrchn);
        nvram_set_param(wp, "p_group_num1");
        nvram_set_param(wp, "p_meter_num1");
        nvram_set_param(wp, "p_group_num2");
        nvram_set_param(wp, "p_meter_num2");
        nvram_set_param(wp, "p_group_num3");
        nvram_set_param(wp, "p_meter_num3");
        nvram_set_param(wp, "t_group_num");
        nvram_set_param(wp, "t_meter_num");
        nvram_set_param(wp, "well_name1");
        nvram_set_param(wp, "gongtu_col_point");
        nvram_set_param(wp, "gongtu_mode");
        nvram_set_param(wp, "gongtu_up_time");
        #endif
#ifdef HAVE_FF62561000176FAB
		nvram_set_param(wp, "report_intv");
#endif
       if(smtgw_nv_match_int(trnspro, TRNS_PROTO_TCPCLI)) {
           #ifdef HAVE_FF13202108201D1M
           nvram_set_param_chn(wp, "mqtt_keepalive",svrchn);
           nvram_set_param_chn(wp, "ser_switch_port",svrchn);
		   nvram_set_param_chn(wp, "switch_upcycle",svrchn);
           nvram_set_param_chn(wp, "env_deviceid",svrchn);
           nvram_set_param_chn(wp, "switch_deviceid",svrchn);
           #else
           nvram_set_param_chn(wp, "adj_time_hour1",svrchn);
           nvram_set_param_chn(wp, "adj_time_hour2",svrchn);
           nvram_set_param_chn(wp, "adj_time_sec1",svrchn);
           nvram_set_param_chn(wp, "adj_time_sec2",svrchn);
           nvram_set_param_chn(wp, "adj_time_min1",svrchn);
           nvram_set_param_chn(wp, "adj_time_min2",svrchn);
           nvram_set_param_chn(wp, "mqtt_keepalive",svrchn);
           nvram_set_param_chn(wp, "datastore",svrchn);
           #endif
       }
#ifdef HAVE_FF_CLOUD
		nvram_set_param_chn(wp, "pkgformt",svrchn);
		nvram_set_param_chn(wp, "regstpkg",svrchn);
		nvram_set_param_chn(wp, "hrtpkg",svrchn);
#endif
		nvram_set_param_chn(wp, "custom_pkg_en",svrchn);
		nvram_set_param_chn(wp, "pkgformt",svrchn);
		nvram_set_param_chn(wp, "regstpkg",svrchn);
		nvram_set_param_chn(wp, "hrtpkg",svrchn);
		
	 }
#ifdef HAVE_FF62543000115AD4
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_COM4))
	{
		
		nvram_set_param_chn(wp, "comidx_101",svrchn);
		nvram_set_param_chn(wp, "baudrate",svrchn);
		nvram_set_param_chn(wp, "databit",svrchn);
		nvram_set_param_chn(wp, "stopbit",svrchn);
		nvram_set_param_chn(wp, "parity",svrchn);
		nvram_set_param_chn(wp, "flowcontrol",svrchn);

	 }
#endif
#ifdef HAVE_ZHENGBANG
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_ZHENGBANG))
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
		nvram_set_param_chn(wp, "devcode",svrchn);
		nvram_set_param_chn(wp, "datachange",svrchn);
		nvram_set_param_chn(wp, "heatbeattime",svrchn);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	 }
#endif
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_IEC101))
	{
		//101 Slave
		nvram_set_param_chn(wp, "trnsmode",svrchn);
		nvram_set_param_chn(wp, "comidx_101",svrchn);
		nvram_set_param_chn(wp, "baudrate",svrchn);
		nvram_set_param_chn(wp, "databit",svrchn);
		nvram_set_param_chn(wp, "stopbit",svrchn);
		nvram_set_param_chn(wp, "parity",svrchn);
		nvram_set_param_chn(wp, "flowcontrol",svrchn);
		nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
		nvram_set_param_chn(wp, "listen_101port",svrchn);

		nvram_set_param_chn(wp, "pubaddr",svrchn);
		nvram_set_param_chn(wp, "linkaddr",svrchn);
		nvram_set_param_chn(wp, "banlance",svrchn);
		nvram_set_param_chn(wp, "linklen",svrchn);
		nvram_set_param_chn(wp, "commlen",svrchn);
		nvram_set_param_chn(wp, "resnlen",svrchn);
		nvram_set_param_chn(wp, "infolen",svrchn);
	 }
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_DNP3))
	{
		//DNP3 Slave
		nvram_set_param_chn(wp, "trnsmode",svrchn);
		nvram_set_param_chn(wp, "comidx_101",svrchn);
		nvram_set_param_chn(wp, "baudrate",svrchn);
		nvram_set_param_chn(wp, "databit",svrchn);
		nvram_set_param_chn(wp, "stopbit",svrchn);
		nvram_set_param_chn(wp, "parity",svrchn);
		nvram_set_param_chn(wp, "flowcontrol",svrchn);
		nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
		nvram_set_param_chn(wp, "listen_101port",svrchn);

		nvram_set_param_chn(wp, "dnp3desaddr",svrchn);
		nvram_set_param_chn(wp, "dnp3locladdr",svrchn);
		
	 }
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_BACNET_BIP))
	 {
		//bacnet BIP
		nvram_set_param_chn(wp, "bac_devid",svrchn);
		nvram_set_param_chn(wp, "listen_port",svrchn);
		nvram_set_param_chn(wp, "bac_int",svrchn);
	 }
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_BACNET_MSTP))
	 {
		//bacnet mstp
		nvram_set_param_chn(wp, "bac_devid",svrchn);
		nvram_set_param_chn(wp, "comidx_101",svrchn);
		nvram_set_param_chn(wp, "baudrate",svrchn);
		nvram_set_param_chn(wp, "databit",svrchn);
		nvram_set_param_chn(wp, "stopbit",svrchn);
		nvram_set_param_chn(wp, "parity",svrchn);
		nvram_set_param_chn(wp, "flowcontrol",svrchn);
	 }
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_IEC104))
	 {
		//104 Slave
		nvram_set_param_chn(wp, "wkmode",svrchn);
		nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
		nvram_set_param_chn(wp, "listen_port",svrchn);

		nvram_set_param_chn(wp, "linkaddr",svrchn);
		nvram_set_param_chn(wp, "linklen",svrchn);
		nvram_set_param_chn(wp, "commlen",svrchn);
		nvram_set_param_chn(wp, "resnlen",svrchn);
		nvram_set_param_chn(wp, "infolen",svrchn);
	nvram_set_param_chn(wp, "per_cyc",svrchn);
		nvram_set_param_chn(wp, "p104s_T0", svrchn);
		nvram_set_param_chn(wp, "p104s_T1", svrchn);
		nvram_set_param_chn(wp, "p104s_T2", svrchn);
		nvram_set_param_chn(wp, "p104s_T3", svrchn);
		nvram_set_param_chn(wp, "p104s_T4", svrchn);
	}
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_MDBS_RTU))
	 {
		//Modbus RTU Slave
		nvram_set_param_chn(wp, "comidx_101",svrchn);
		nvram_set_param_chn(wp, "baudrate",svrchn);
		nvram_set_param_chn(wp, "databit",svrchn);
		nvram_set_param_chn(wp, "stopbit",svrchn);
		nvram_set_param_chn(wp, "parity",svrchn);
		nvram_set_param_chn(wp, "flowcontrol",svrchn);
        nvram_set_param_chn(wp, "mdbsslid",svrchn);
        #ifdef HAVE_ZM100
        nvram_set_param_chn(wp, "well_type",svrchn);
        nvram_set_param(wp, "p_group_num");
        nvram_set_param(wp, "p_meter_num");
        nvram_set_param(wp, "t_group_num");
        nvram_set_param(wp, "t_meter_num");
        #endif
		
	 }
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_OPC_UA))
	 {
		//opc ua
		nvram_set_param_chn(wp, "opcport",svrchn);
#ifdef	HAVE_FF31202212028ET4
		nvram_set_param(wp, "GWName");
#endif
	 }
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_HJ212))
	 {
		//hj212
		nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
		nvram_set_param_chn(wp, "devcode",svrchn);
		nvram_set_param_chn(wp, "MN",svrchn);
		nvram_set_param_chn(wp, "PW",svrchn);
		nvram_set_param_chn(wp, "ST",svrchn);
		nvram_set_param_chn(wp, "hj212_reporting_cycle", svrchn);
		

		nvram_set_param_chn(wp, "real_time_en", svrchn);
		nvram_set_param_chn(wp, "min_time_en",svrchn);
		nvram_set_param_chn(wp, "hour_time_en",svrchn);
		nvram_set_param_chn(wp, "day_time_en",svrchn);
		nvram_set_param_chn(wp, "MinInterval",svrchn);

#ifdef HAVE_FF4020230313O48U
		nvram_set_param_chn(wp, "datastore",svrchn);
#endif
		
	}
	else if (smtgw_nv_match_int(trnspro, TRNS_PROTO_HTTP) || smtgw_nv_match_int(trnspro, TRNS_PROTO_HTTPS))
	{
		// HTTP
#ifdef HAVE_FF59202101221IBC
		char nvname[512] = "";
		sprintf(nvname, "%s%s", "ser_remoteip", svrchn);
		char url_s[512] = "";
		char *url = websGetVar(wp, "ser_remoteip", NULL);
		nvram_set_param_chn(wp, "datastore", svrchn);
		nvram_set_param_chn(wp, "store_mode", svrchn);
		nvram_set_param_chn(wp, "clear_data", svrchn);
		if(url!=NULL)
		{
			char sn[38] = "";
			strcpy(sn,nvram_safe_get("SN"));
			strcpy(url_s,url);
			if (ends_with(url_s, "/cloud")) {
				strcat(url_s,"/realdata/");
				strcat(url_s,sn);
			} else if(ends_with(url_s, "/cloud/")){
				strcat(url_s,"realdata/");
				strcat(url_s,sn);
			}
			nvram_set(nvname,url_s);	
		}else{
			nvram_set_param_chn(wp, "ser_remoteip", svrchn);
		}
			
#else
		nvram_set_param_chn(wp, "ser_remoteip", svrchn);
#endif
		nvram_set_param_chn(wp, "ser_remoteport", svrchn);
		nvram_set_param_chn(wp, "http_report_cycle", svrchn);
#if defined(HAVE_FF3720200314Q0LX)||defined(HAVE_FF2820220530I7RW)
		nvram_set_param_chn(wp, "http_heart_cycle", svrchn);
		nvram_set_param_chn(wp, "http_token", svrchn);
#endif
#ifdef HAVE_FF1220210311EDSU
		nvram_set_param_chn(wp, "eqpId",svrchn);
		nvram_set_param_chn(wp, "datastore",svrchn);
		nvram_set_param_chn(wp, "store_mode",svrchn);
		nvram_set_param_chn(wp, "store_size",svrchn);
#endif
#ifdef HAVE_FF6253300015819B_HTTP
		nvram_set_param_chn(wp, "http_appId",svrchn);
        nvram_set_param_chn(wp, "http_appSecret",svrchn);
        nvram_set_param_chn(wp, "http_sm4_key",svrchn);
        nvram_set_param_chn(wp, "http_sm4_iv",svrchn);
#endif
#ifdef HAVE_FF625110011401C5_HTTP
        nvram_set_param_chn(wp, "http_api",svrchn);
        nvram_set_param_chn(wp, "http_method",svrchn);
#endif
#ifdef HAVE_FF70202304116500
		nvram_set_param_chn(wp, "orgId",svrchn);
		nvram_set_param_chn(wp, "boxID",svrchn);
#endif
#ifdef HAVE_FF2820220530I7RW
		nvram_set_param_chn(wp, "sslmode", svrchn);
		nvram_set_param_chn(wp, "mqtt_enc", svrchn);
		nvram_set_param_chn(wp, "mqtt_psk", svrchn);
		nvram_set_param_chn(wp, "mqtt_psk_id", svrchn);
#endif
#if defined(HAVE_FF8720221208N4WX) || defined(HAVE_FF772000000629B4)
		nvram_set_param_chn(wp, "http_report_username",svrchn);
		nvram_set_param_chn(wp, "http_report_password",svrchn);
		nvram_set_param_chn(wp, "http_report_devid",svrchn);
		nvram_set_param_chn(wp, "http_report_srvname", svrchn);
#endif
#ifdef HAVE_FF00202408085TVK
		nvram_set_param_chn(wp, "http_device_type", svrchn);
		nvram_set_param_chn(wp, "http_device_name", svrchn);
		nvram_set_param_chn(wp, "http_bearer_token", svrchn);
#endif
#ifdef HAVE_FF3720200421ESEJ
	 nvram_set_param_chn(wp, "datastore",svrchn);
	 nvram_set_param_chn(wp, "store_mode",svrchn);
#endif
	 }
#ifdef HAVE_RESTFUL
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_RESTFUL))
	{
		//RESTFUL
		nvram_set_param_chn(wp, "ser_remoteip",svrchn);
		nvram_set_param_chn(wp, "ser_remoteport",svrchn);
		nvram_set_param_chn(wp, "conscience",svrchn);
		nvram_set_param_chn(wp, "device_name",svrchn);
		nvram_set_param_chn(wp, "curlopt_timeout",svrchn);
		nvram_set_param_chn(wp, "restful_register_cycle",svrchn);
		nvram_set_param_chn(wp, "restful_heart_cycle",svrchn);
		nvram_set_param_chn(wp, "restful_flow_cycle",svrchn);
		nvram_set_param_chn(wp, "restful_info_cycle",svrchn);
#ifdef HAVE_FF62511000824C6D
		nvram_set_param_chn(wp, "http_catalogue",svrchn);
		nvram_set_param_chn(wp, "reporttime",svrchn);
#endif
	}
#endif
#if defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_HTTP_SERVER))
	{
		//HTTP SERVER
		nvram_set_param_chn(wp, "listen_port",svrchn);
		nvram_set_param_chn(wp, "http_user",svrchn);
		nvram_set_param_chn(wp, "http_pswd",svrchn);
		nvram_set_param_chn(wp, "login_timeout",svrchn);
	}
#endif
#ifdef HAVE_SW
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_SL651)) {
		sw_save(wp);
	}
#endif
#ifdef HAVE_FF62511000835C60
	nvram_set_param_chn( wp, "comidx_101", svrchn );
	nvram_set_param( wp, "gwipaddr" );
	nvram_set_param( wp, "battery_addr" );
	nvram_set_param( wp, "battery_aplproto" );
	nvram_set_param( wp, "storage_mode" );
	nvram_set_param( wp, "jffs_per" );
	nvram_set_param( wp, "record_max" );
	nvram_set_param( wp, "delete_num" );
	nvram_set_param_chn( wp, "taskchn", svrchn );
	char taskchn_str[32] = "";
	sprintf(taskchn_str, "taskchn%s", svrchn);
	nvram_set_param_chn( wp, "taskchn_en", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "proto_check", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "rtu_aplproto", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "task_rtu_addr", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "task_rtu_wellnum", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "oilpressure_aplproto", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "oilpressure_addr", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "caspressure_aplproto", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "caspressure_addr", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "flow_aplproto", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "flow_addr", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "block_valve_aplproto", nvram_safe_get(taskchn_str) );
	nvram_set_param_chn( wp, "block_valve_addr", nvram_safe_get(taskchn_str) );

	char comidx[32] = "";
	sprintf(comidx, "comidx_101%s", svrchn);
	nvram_set_param_chn( wp, "com_baudrate", nvram_safe_get(comidx) );
	nvram_set_param_chn( wp, "com_databit", nvram_safe_get(comidx) );
	nvram_set_param_chn( wp, "com_stopbit", nvram_safe_get(comidx) );
	nvram_set_param_chn( wp, "com_parity", nvram_safe_get(comidx) );
	nvram_set_param_chn( wp, "com_flowcontrol", nvram_safe_get(comidx) );
#endif
#ifdef HAVE_FF722022052403YI
	else if(smtgw_nv_match_int(trnspro,TRNS_PROTO_MQTT_EDGE)) {
		save_FF722022052403YI_mqtt(wp);
	}
#endif
#ifdef HAVE_FF62544000149B8B
	EVENT_RECORD("%s|%s|配置网关应用数据服务器操作.\n", nvram_default_get("http_client_ip", "NONE"), nvram_default_get("http_client_mac", "NONE"));
#endif
#ifdef HAVE_FF625610001202D2_FNR200
       else if(smtgw_nv_match_int(trnspro, TRNS_PROTO_ZTE_IP_SOLIDIFIED) || smtgw_nv_match_int(trnspro, TRNS_PROTO_ZTE_VXLAN))
       {
               nvram_set_param_chn(wp, "ser_remoteip",svrchn);
               nvram_set_param_chn(wp, "ser_remoteport",svrchn);
               nvram_set_param_chn(wp, "mqtt_username",svrchn);
               nvram_set_param_chn(wp, "mqtt_pswd",svrchn);
               nvram_set_param_chn(wp, "mqtt_keepalive",svrchn);
               nvram_set_param_chn(wp, "mqtt_groupid",svrchn);
               //nvram_set_param_chn(wp, "mqtt_key",svrchn);
               //nvram_set_param_chn(wp, "mqtt_iv",svrchn);
               nvram_set_param_chn(wp, "mqtt_enc",svrchn);
               nvram_set_param_chn(wp, "sslmode",svrchn);
               nvram_set_param_chn(wp, "mqtt_psk",svrchn);
               nvram_set_param_chn(wp, "mqtt_psk_id",svrchn);
       }
#endif
	 return;

}

#ifdef HAVE_SWITCH_SET_FUNC
void switch_setting_save(webs_t wp)
{
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
    char *switch_setting_en = websGetVar(wp, "switch_setting_enable", NULL);
    nvram_set("switch_setting_enable", switch_setting_en);
    
    char *temp_switch_setting_en = websGetVar(wp, "temp_switch_setting_enable", NULL);
    nvram_set("temp_switch_setting_enable", temp_switch_setting_en);
    
    char *switch_setstyle = websGetVar(wp, "switch_setting_style", NULL);
    nvram_set("switch_setting_style", switch_setstyle);

    int i,j;
    char ac_sw_buf[64];
    char dc_sw_buf[64];
    char temphourbuf[64];
    char tempminbuf[64];
    char tempsecbuf[64];
    char tempbuttonbuf[64];
    char tempyearbuf[64];
    char tempmonstartbuf[64];
    char tempdaystartbuf[64];
    char tempmonendbuf[64];
    char tempdayendbuf[64];
    if(nvram_match("switch_setting_style","1")) {
        char weekbuf[64];
        char hourbuf[64];
        char minbuf[64];
        char secbuf[64];
        char swich_button[64];
        for(i = 1;i<4;i++){
            for(j = 1;j<=10;j++){
                memset(ac_sw_buf,0x00,sizeof(ac_sw_buf));
                sprintf(ac_sw_buf, "ac_sw%d_runtime%d",i,j);
                char *ac_sw = websGetVar(wp, ac_sw_buf, NULL);
                nvram_set(ac_sw_buf, ac_sw);
            }
        }
        for(i = 1;i<3;i++){
            for(j = 1;j<=10;j++){
                memset(dc_sw_buf,0x00,sizeof(dc_sw_buf));
                sprintf(dc_sw_buf, "dc_sw%d_runtime%d",i,j);
                char *dc_sw = websGetVar(wp, dc_sw_buf, NULL);
                nvram_set(dc_sw_buf, dc_sw);
            }
        }
        for(i = 0;i<7;i++){
            for(j = 1;j<=10;j++){
                memset(weekbuf,0x00,sizeof(weekbuf));
                sprintf(weekbuf, "switch_week%d_runtime%d",i,j);
                char *temp_week = websGetVar(wp, weekbuf, NULL);
                nvram_set(weekbuf, temp_week);
            }
        }
        for(i = 1;i<=10;i++){
            memset(hourbuf,0x00,sizeof(hourbuf));
            memset(minbuf,0x00,sizeof(minbuf));
            memset(secbuf,0x00,sizeof(secbuf));
            memset(swich_button,0x00,sizeof(swich_button));
            sprintf(hourbuf, "run_time_hour%d",i);
            sprintf(minbuf, "run_time_min%d",i);
            sprintf(secbuf, "run_time_sec%d",i);
            sprintf(swich_button, "switch_open_close%d",i);
            char *temphour = websGetVar(wp, hourbuf, NULL);
            char *tempmin = websGetVar(wp, minbuf, NULL);
            char *tempsec = websGetVar(wp, secbuf, NULL);
            char *temp_swich_button = websGetVar(wp, swich_button, NULL);
            nvram_set(hourbuf, temphour);
            nvram_set(minbuf, tempmin);
            nvram_set(secbuf, tempsec);
            nvram_set(swich_button, temp_swich_button);
        }
    } else {
        char *lon = websGetVar(wp, "gpscycle_lon", NULL);
        nvram_set("gpscycle_lon", lon);
        char *lat = websGetVar(wp, "gpscycle_lat", NULL);
        nvram_set("gpscycle_lat", lat);

        char switch_sun_up_buf[64];
        char switch_sun_down_buf[64];
        char switch_open_close_upbuf[64];
        char switch_open_close_downbuf[64];
        for(i = 1;i<4;i++){
            for(j = 1;j<=5;j++){
                memset(ac_sw_buf,0x00,sizeof(ac_sw_buf));
                sprintf(ac_sw_buf, "ac_sw%d_gpsset%d",i,j);
                char *ac_sw = websGetVar(wp, ac_sw_buf, NULL);
                nvram_set(ac_sw_buf, ac_sw);
            }
        }
        for(i = 1;i<3;i++){
            for(j = 1;j<=5;j++){
                memset(dc_sw_buf,0x00,sizeof(dc_sw_buf));
                sprintf(dc_sw_buf, "dc_sw%d_gpsset%d",i,j);
                char *dc_sw = websGetVar(wp, dc_sw_buf, NULL);
                nvram_set(dc_sw_buf, dc_sw);
            }
        }
        for(i = 1;i<=5;i++){
            memset(switch_sun_up_buf,0x00,sizeof(switch_sun_up_buf));
            memset(switch_sun_down_buf,0x00,sizeof(switch_sun_down_buf));
            memset(switch_open_close_upbuf,0x00,sizeof(switch_open_close_upbuf));
            memset(switch_open_close_downbuf,0x00,sizeof(switch_open_close_downbuf));
            sprintf(switch_sun_up_buf, "switch_sun_up%d",i);
            sprintf(switch_sun_down_buf, "switch_sun_down%d",i);
            sprintf(switch_open_close_upbuf, "switch_open_close_sun_up%d",i);
            sprintf(switch_open_close_downbuf, "switch_open_close_sun_down%d",i);
            char *sun_up = websGetVar(wp, switch_sun_up_buf, NULL);
            char *sun_down = websGetVar(wp, switch_sun_down_buf, NULL);
            char *sun_up_button = websGetVar(wp, switch_open_close_upbuf, NULL);
            char *sun_down_button = websGetVar(wp, switch_open_close_downbuf, NULL);
            nvram_set(switch_sun_up_buf, sun_up);
            nvram_set(switch_sun_down_buf, sun_down);
            nvram_set(switch_open_close_upbuf, sun_up_button);
            nvram_set(switch_open_close_downbuf, sun_down_button);
        }
    }
    if(nvram_match("temp_switch_setting_enable","1")) {
        for(i = 1;i<4;i++){
            for(j = 1;j<=10;j++){
                memset(ac_sw_buf,0x00,sizeof(ac_sw_buf));
                sprintf(ac_sw_buf, "ac_sw%d_tempset%d",i,j);
                char *temp_ac_sw = websGetVar(wp, ac_sw_buf, NULL);
                nvram_set(ac_sw_buf, temp_ac_sw);
            }
        }
        for(i = 1;i<3;i++){
            for(j = 1;j<=10;j++){
                memset(dc_sw_buf,0x00,sizeof(dc_sw_buf));
                sprintf(dc_sw_buf, "dc_sw%d_tempset%d",i,j);
                char *temp_dc_sw = websGetVar(wp, dc_sw_buf, NULL);
                nvram_set(dc_sw_buf, temp_dc_sw);
            }
        }
        for(i = 1;i<=10;i++){
            memset(temphourbuf,0x00,sizeof(temphourbuf));
            memset(tempminbuf,0x00,sizeof(tempminbuf));
            memset(tempsecbuf,0x00,sizeof(tempsecbuf));
            memset(tempbuttonbuf,0x00,sizeof(tempbuttonbuf));
            memset(tempyearbuf,0x00,sizeof(tempyearbuf));
            memset(tempmonstartbuf,0x00,sizeof(tempmonstartbuf));
            memset(tempdaystartbuf,0x00,sizeof(tempdaystartbuf));
            memset(tempmonendbuf,0x00,sizeof(tempmonendbuf));
            memset(tempdayendbuf,0x00,sizeof(tempdayendbuf));
            sprintf(temphourbuf, "temp_time_hour%d",i);
            sprintf(tempminbuf, "temp_time_min%d",i);
            sprintf(tempsecbuf, "temp_time_sec%d",i);
            sprintf(tempbuttonbuf, "temp_switch_open_close%d",i);
            sprintf(tempyearbuf, "temp_time_year%d",i);
            sprintf(tempmonstartbuf, "temp_time_mon_start%d",i);
            sprintf(tempdaystartbuf, "temp_time_day_start%d",i);
            sprintf(tempmonendbuf, "temp_time_mon_end%d",i);
            sprintf(tempdayendbuf, "temp_time_day_end%d",i);
            char *ftemphour = websGetVar(wp, temphourbuf, NULL);
            char *ftempmin = websGetVar(wp, tempminbuf, NULL);
            char *ftempsec = websGetVar(wp, tempsecbuf, NULL);
            char *ftempbtbuf = websGetVar(wp, tempbuttonbuf, NULL);
            char *temp_year = websGetVar(wp, tempyearbuf, NULL);
            char *temp_mon_start = websGetVar(wp, tempmonstartbuf, NULL);
            char *temp_day_start = websGetVar(wp, tempdaystartbuf, NULL);
            char *temp_mon_end = websGetVar(wp, tempmonendbuf, NULL);
            char *temp_day_end = websGetVar(wp, tempdayendbuf, NULL);
            nvram_set(temphourbuf, ftemphour);
            nvram_set(tempminbuf, ftempmin);
            nvram_set(tempsecbuf, ftempsec);
            nvram_set(tempbuttonbuf, ftempbtbuf);
            nvram_set(tempyearbuf, temp_year);
            nvram_set(tempmonstartbuf, temp_mon_start);
            nvram_set(tempdaystartbuf, temp_day_start);
            nvram_set(tempmonendbuf, temp_mon_end);
            nvram_set(tempdayendbuf, temp_day_end);
        }
    }
    nvram_commit();
#ifdef HAVE_FF62544000149B8B
	EVENT_RECORD("%s|%s|配置网关应用定时开关操作.\n", nvram_default_get("http_client_ip", "NONE"), nvram_default_get("http_client_mac", "NONE"));
#endif
}
#endif

#ifdef HAVE_FF7980000009287F
void sms_test_send(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	nvram_set_param(wp, "sms_phnum");
	nvram_set_param(wp, "sms_msg");
	//nvram_set_param(wp, "sms_rst");
	nvram_set("sms_test", "1");
	int cnt = 30;
	unsigned char sms_result[64]="SMS Test Fail";
	while(cnt--) {
		if(!nvram_match("sms_test","1")) {
			if(nvram_match("sms_test_return", "1")) {
				sprintf(sms_result, "%s", "SMS Test OK");
				nvram_unset("sms_test_return");
			}
			break;
		}
		sleep(1);
	}
	
	nvram_set("sms_rst", sms_result);
	nvram_set("sendsms","1");
}
#endif
#ifdef HAVE_FF3620220217P3WK
void group_save_v25(webs_t wp)
{

	char *groupchn = websGetVar(wp, "groupchn", NULL);

	nvram_set("groupchn", groupchn);
	char associated_key[38] = "";
	sprintf(associated_key,"associated_point%s",groupchn);
	char *associated_value = websGetVar(wp, associated_key, NULL);
	nvram_set(associated_key,associated_value);
	nvram_commit();
}
#endif
void devices_save_v25(webs_t wp)
{

	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
#ifdef HAVE_FF62544000149B8B
	EVENT_RECORD("%s|%s|配置网关应用设备信息表操作.\n", nvram_default_get("http_client_ip", "NONE"), nvram_default_get("http_client_mac", "NONE"));
#endif
	char *dpu100_en = websGetVar(wp, "smtgw_en", NULL);
	nvram_set("smtgw_en", dpu100_en);
	
	
	char *chn = websGetVar(wp, "chn", NULL);

	nvram_set("chn", chn);

	char chn_en[64]="";
	sprintf(chn_en, "chn_en%s", chn);

	nvram_set_param_chn(wp, "aplpro",chn);
	nvram_set_param_chn(wp, "chn_en",chn);
	if(!nvram_match(chn_en,"1")) {
		

		return;
	}

	if (nvram_match("chn", "6"))
	{
		nvram_set_param(wp, "iobindcenter");
		nvram_set_param(wp, "ioaplpro");
		nvram_set_param(wp, "ioacq_intv");

		if (nvram_match("ioaplpro", "1"))
		{
			char *p_io_in1 = websGetVar(wp, "io_in1", "");
			int io_in1 = atoi(p_io_in1);
			if(io_in1 == 1) 
				nvram_set("io_in1","1");
			else 
				nvram_set("io_in1","0");

			char *p_io_in2 = websGetVar(wp, "io_in2", "");
			int io_in2 = atoi(p_io_in2);
			if(io_in2 == 1) 
				nvram_set("io_in2","1");
			else 
				nvram_set("io_in2","0");

			char *p_io_out3 = websGetVar(wp, "io_out3", "");
			int io_out3 = atoi(p_io_out3);
			if(io_out3 == 1) 
				nvram_set("io_out3","1");
			else 
				nvram_set("io_out3","0");
			
			char *p_io_out4= websGetVar(wp, "io_out4", "");
			int io_out4 = atoi(p_io_out4);
			if(io_out4 == 1) 
				nvram_set("io_out4","1");
			else 
				nvram_set("io_out4","0");

			nvram_set_param(wp, "ioslid");
		}
		else {
			char *p_io_in1 = websGetVar(wp, "io_in1_acq", "");
			int io_in1 = atoi(p_io_in1);
			if(io_in1 == 1) 
				nvram_set("io_in1","1");
			else 
				nvram_set("io_in1","0");

			char *p_io_in2 = websGetVar(wp, "io_in2_acq", "");
			int io_in2 = atoi(p_io_in2);
			if(io_in2 == 1) 
				nvram_set("io_in2","1");
			else 
				nvram_set("io_in2","0");

			char *p_io_out3 = websGetVar(wp, "io_out3_acq", "");
			int io_out3 = atoi(p_io_out3);
			if(io_out3 == 1) 
				nvram_set("io_out3","1");
			else 
				nvram_set("io_out3","0");
			
			char *p_io_out4= websGetVar(wp, "io_out4_acq", "");
			int io_out4 = atoi(p_io_out4);
			if(io_out4 == 1) 
				nvram_set("io_out4","1");
			else 
				nvram_set("io_out4","0");
		}
		
#if defined(HAVE_ZM100)
		nvram_set_param(wp, "io_in1_id");
		nvram_set_param(wp, "io_in2_id");
        nvram_set_param(wp, "io_in3_id");
		nvram_set_param(wp, "io_in4_id");
        nvram_set_param(wp, "io_out1_id");
        nvram_set_param(wp, "io_out2_id");
        nvram_set_param(wp, "io_out3_id");
		nvram_set_param(wp, "io_out4_id");
		nvram_set_param(wp, "iochange");
        #else
		nvram_set_param(wp, "io_in1_id");
		nvram_set_param(wp, "io_in2_id");
		nvram_set_param(wp, "io_out3_id");
		nvram_set_param(wp, "relay_id");
		nvram_set_param(wp, "iochange");
        #endif
	#ifdef HAVE_FF62511000508AE8
		nvram_set_param(wp, "io_time3_id");
		nvram_set_param(wp, "io_time4_id");
		nvram_set_param(wp, "io_init3");
		nvram_set_param(wp, "io_relay");
	#endif
<<<<<<< HEAD

=======
#endif
		nvram_set_param(wp, "gpio_pubtopic1");
		nvram_set_param(wp, "gpio_pubtopic2");
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
#ifdef HAVE_SW
		sw_save_ioctrl_config(wp);
#endif
	}


	nvram_set_param_chn(wp, "bindcenter",chn);
	nvram_set_param_chn(wp, "manufacturer",chn);
	nvram_set_param_chn(wp, "devtyp",chn);
	if(nvram_match_int("trnspro",TRNS_PROTO_IEC101)&&(!strcmp(chn,nvram_safe_get("comidx_101")))&&(0==atoi(nvram_safe_get("trnsmode"))))
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"skip serial param set...");
	}
	else if(nvram_match_int("trnspro",TRNS_PROTO_MDBS_RTU)&&(!strcmp(chn,nvram_safe_get("comidx_101"))))
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"skip serial param set...");
	}
	else {
		nvram_set_param_chn(wp, "com_baudrate",chn);
		nvram_set_param_chn(wp, "com_databit",chn);
		nvram_set_param_chn(wp, "com_stopbit",chn);
		nvram_set_param_chn(wp, "com_parity",chn);
		nvram_set_param_chn(wp, "com_flowcontrol",chn);
	}
	nvram_set_param_chn(wp, "lan_remoteip",chn);
	nvram_set_param_chn(wp, "lan_remoteport",chn);
	nvram_set_param_chn(wp, "acq_intv",chn);
	nvram_set_param_chn(wp, "acqdelay",chn);
#if defined(HAVE_FF6253300011388E)
	nvram_set_param_chn(wp, "aliyun_sub_pre",chn);
	nvram_set_param_chn(wp, "aliyun_sub_key",chn);
#endif
#ifdef HAVE_FF1220210311EDSU
	nvram_set_param_chn(wp, "rep_mode",chn);
#endif
#ifdef HAVE_IEC1012104
	nvram_set_param(wp, "xlinkaddr");
	nvram_set_param(wp, "xcomm_addr");
	nvram_set_param(wp, "xlinklen");
	nvram_set_param(wp, "xcommlen");
	nvram_set_param(wp, "xresnlen");
	nvram_set_param(wp, "xinfolen");
	nvram_set_param(wp, "xfullcall_cycle");
	nvram_set_param(wp, "xtimesyn");
	nvram_set_param(wp, "xbalance");
	
#endif
	nvram_set_param_chn(wp, "srcaddr",chn);
	nvram_set_param_chn(wp, "linkaddr_len",chn);
	nvram_set_param_chn(wp, "comm_addr",chn);
	nvram_set_param_chn(wp, "resn_len",chn);
	nvram_set_param_chn(wp, "asdu_addr_len",chn);
	nvram_set_param_chn(wp, "info_addr_len",chn);
	nvram_set_param_chn(wp, "timesyn",chn);
	nvram_set_param_chn(wp, "fullcall_cycle",chn);
	nvram_set_param_chn(wp, "usr2call_cycle",chn);
	nvram_set_param_chn(wp, "eleccall_cycle",chn);
	nvram_set_param_chn(wp, "acqsvr_t1",chn);
	nvram_set_param_chn(wp, "acqsvr_t2",chn);
	nvram_set_param_chn(wp, "acqsvr_t3",chn);
	nvram_set_param_chn(wp, "retrns1",chn);
	nvram_set_param_chn(wp, "retrnscnt1",chn);
	nvram_set_param_chn(wp, "preambles", chn);
	nvram_set_param_chn(wp, "balance", chn);
	nvram_set_param_chn(wp, "rxtm",chn);
#ifdef HAVE_FF7820211207XN78
	nvram_set_param_chn( wp, "tcp_conntype", chn );
	nvram_set_param_chn( wp, "mettler_ip", chn );
	nvram_set_param_chn( wp, "mettler_port", chn );
	nvram_set_param_chn( wp, "mettler_listen_port", chn );
	nvram_set_param_chn( wp, "deviceName", chn );
	nvram_set_param_chn( wp, "checksum", chn );
#endif
#ifdef HAVE_FF6253300015819B_20231024
	nvram_set_param_chn(wp, "lora_io_control", chn);
#endif
#ifdef HAVE_FF31202212028ET4
	nvram_set_param_chn( wp, "tcp_conntype", chn );
	nvram_set_param_chn( wp, "mettler_ip", chn );
	nvram_set_param_chn( wp, "mettler_port", chn );
	nvram_set_param_chn( wp, "mettler_listen_port", chn );
	nvram_set_param_chn( wp, "channelName", chn );
#endif
#ifdef HAVE_FF5920210715SR9K_ROUERT
	nvram_set_param_chn(wp, "detection_time",chn);
#endif
#ifdef HAVE_FF7920200214Z8DD
		nvram_set_param_chn(wp, "data_store_value",chn);
#endif
	nvram_set_param_chn(wp, "ap_rsd_con", chn);
	nvram_set_param_chn(wp, "ap_need_com", chn);
	nvram_set_param_chn(wp, "ap_ack_wait", chn);
	nvram_set_param_chn(wp, "lk_dir", chn);
	nvram_set_param_chn(wp, "lk_lcl_addr", chn);
	nvram_set_param_chn(wp, "lk_rmt_addr", chn);
	nvram_set_param_chn(wp, "lk_rsd_con", chn);
	nvram_set_param_chn(wp, "lk_need_ack", chn);
	nvram_set_param_chn(wp, "lk_ack_wait", chn);
	nvram_set_param_chn(wp, "acq_scan", chn);
	nvram_set_param_chn(wp, "rtuontcp", chn);
	nvram_set_param_chn(wp, "poll_intv_class0",chn);
	nvram_set_param_chn(wp, "poll_intv_class1",chn);
	nvram_set_param_chn(wp, "poll_intv_class2",chn);
	nvram_set_param_chn(wp, "poll_intv_class3",chn);
#ifdef HAVE_ZHENGBANG
	nvram_set_param_chn(wp, "zhengbang_devlist", chn);
#endif
#ifdef HAVE_FF62533000172974
	nvram_set_param_chn(wp, "intid", chn);
#endif
#ifdef HAVE_FF6254400010899B
	nvram_set_param_chn(wp, "pkgproc", chn);
#endif
#ifdef HAVE_FF712020031679DU
    nvram_set_param_chn(wp, "header_tail", chn);
    nvram_set_param_chn(wp, "up_cycle", chn);
#endif
#ifdef HAVE_FF91202111305171
	 nvram_set_param(wp, "station_code");
#endif
	//save_plc_points_table(wp);
#ifdef HAVE_FF62542000103358
	save_mdbs_master(wp);
#endif

#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_mdbstcp_save(wp, chn);
	save_cmds(wp);
#endif
#ifdef HAVE_SW
	sw_bind_center_save(wp);
#endif
}


void intsel_change(webs_t wp)
{
	char *chn = websGetVar(wp, "chn", NULL);
	char chnnum[10]="";
	get_chn_num_by_idx(atoi(chn), chnnum);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"chnnum:%s", chnnum);
	nvram_set("chn", chnnum);
}
#ifdef HAVE_FF3620220217P3WK
void intsel_group_change(webs_t wp)
{
	char *chn = websGetVar(wp, "groupchn", NULL);
	if(chn==NULL)
	{
		nvram_set("groupchn", "1");
	}else{
		nvram_set("groupchn", chn);
	}
}
#endif
void datasvr_intsel_change(webs_t wp)
{
	char *chn = websGetVar(wp, "datasvrchn", NULL);
	nvram_set("datasvrchn", chn);
	//if(!strcmp(chn,"10")) 
	//	nvram_set("chn_en10","0");

}

void aplsmtgw_save(webs_t wp)
{
	char *dpu100_en = websGetVar(wp, "smtgw_en", NULL);
	nvram_set("smtgw_en", dpu100_en);
	nvram_commit();
}

void add_edge_calc_attribute(char *wleases, char *word, int skipcnt)
{
#if defined(HAVE_SMTGW_V26)||defined(HAVE_SW)||defined(HAVE_FF7980000009287F)
	if(word) {
		int i = 0;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		char *p = word;
		
		while(i++<skipcnt) {
			char *p1 =strsep(&p,",");
			if(!p1) break;
		}
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		if(p) {
			strcat(wleases, p);
		}
	}
	else {
		strcat(wleases, ",");
	}
#endif
}
#ifdef HAVE_FF3620220217P3WK
int save_goup_param(webs_t wp, char *wleases, char *cmdtmp1, int idx, int cmd_cnt, int wleasenum, int *lastcnt, unsigned char type, char *word)
{
	int i = cmd_cnt - 1;
	int skipcnt = 6;
	char chnid[64] = "";
	char devid[32] = "";
	char portid[32] = "";

	sprintf(chnid, "chnid%d%d", idx, i);
	sprintf(devid, "devid%d%d", idx, i);
	sprintf(portid, "portid%d%d", idx, i);
	
	if (type == CMD_DEL)
	{
		char index[32] = "";

		sprintf(index, "idx_%d", i);

		char *pt_idx = websGetVar(wp, index, "");
		int id = atoi(pt_idx);
		if (id == 1)
		{
			return 1;
		}
	}

	char *pt_chnid = websGetVar(wp, chnid, "");
	char *pt_devid = websGetVar(wp, devid, "");
	char *pt_portid = websGetVar(wp, portid, "");
	if (have_spaces(pt_portid))
	{
		// continue;
		opc_ua_have_special_char(pt_portid);
	}
	strcat(wleases, pt_chnid);
	strcat(wleases, ",");
	strcat(wleases, pt_devid);
	strcat(wleases, ",");
	strcat(wleases, pt_portid);
	strcat(wleases, " ");
	(*lastcnt)++;
	strcat(cmdtmp1, wleases);
	memset(wleases, 0, (140 * wleasenum) + 1 + DATA_ID_LEN);

	return 0;
}

void reset_group_page(char *count)
{
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt / MAXNUM + (maxcnt % MAXNUM == 0 ? 0 : 1);
	if (maxcnt == 0)
		totalpage = 1;
	int cur_page = atoi(nvram_safe_get("page_idx_group")) + 1;
	if (cur_page > totalpage)
	{
		char page[32] = "";
		if (totalpage - 1 < 0)
		{
			sprintf(page, "0");
		}
		else
		{
			sprintf(page, "%d", totalpage - 1);
		}

		nvram_set("page_idx_group", page);
	}
}

void addr_group_cmd(webs_t wp, int idx)
{
	char word[256] = "";
	char *next;
	char wordlist[MAXLEN] = "";
	int count = 0;

	char name[64] = "";
	char num[64] = "";
	sprintf(num, "grouppoint_cnt%d", idx);
	sprintf(name, "grouppoint_list%d", idx);
	reset_group_page(num);
	int realcount = atoi(nvram_safe_get(num));
	if (realcount == 0)
	{
		data_get(name, wordlist, sizeof(wordlist));
		foreach (word, wordlist, next)
		{
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32] = "";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	set_page_tail(num);
	nvram_commit();
	return;
}

void edit_group_cmd(webs_t wp, int idx, unsigned char type)
{
	char name[64] = "";
	char count[64] = "";

	sprintf(count, "grouppoint_cnt%d", idx);
	sprintf(name, "grouppoint_list%d", idx);

	reset_group_page(count);
	char *wln = nvram_safe_get(count);

	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1 + DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1 + DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx_group"));

	int down = page_idx * MAXNUM;
	int up = (page_idx + 1) * MAXNUM;
	if (up > wleasenum)
		up = wleasenum;
	int cmd_cnt = 0;
	if (wleasenum > 0)
	{
		char cmdtmp[MAXLEN] = "";
		char cmdtmp1[MAXLEN] = "";

		data_get(name, cmdtmp, sizeof(cmdtmp));
		char word[256] = "";
		char *next, *wordlist = cmdtmp;
		foreach (word, wordlist, next)
		{
			cmd_cnt++;
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				save_goup_param(wp, wleases, cmdtmp1, idx, cmd_cnt, wleasenum, &lastcnt, type, word);
			}
			else
			{
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				lastcnt++;
			}
		}

		while (cmd_cnt < wleasenum)
		{
			cmd_cnt++;
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				save_goup_param(wp, wleases, cmdtmp1, idx, cmd_cnt, wleasenum, &lastcnt, type, NULL);
			}
			else
			{
				strcat(cmdtmp1, "1,, ");
				lastcnt++;
			}
		}

		data_set(name, cmdtmp1);
		char lastcount[20] = "";
		sprintf(lastcount, "%d", lastcnt);
		nvram_set(count, lastcount);
		int totalpage = lastcnt / MAXNUM + (lastcnt % MAXNUM == 0 ? 0 : 1);
		if (lastcnt == 0)
			totalpage = 1;
		if (page_idx + 1 > totalpage)
		{
			unsigned char page[32] = "";
			sprintf(page, "%d", page_idx - 1);
			nvram_set("page_idx_group", page);
		}
	}
	nvram_commit();
	free(wleases);
}

void save_group_cmd(webs_t wp, int idx)
{
	edit_group_cmd(wp, idx, CMD_SAVE);
}

void add_group_cmds(webs_t wp)
{
<<<<<<< HEAD
=======
	addr_group_cmd(wp, atoi(nvram_safe_get("groupchn")));
}

void del_group_cmd(webs_t wp,int idx)
{
	edit_group_cmd(wp, idx, CMD_DEL);
}
void del_group_cmds(webs_t wp)
{
	del_group_cmd(wp, atoi(nvram_safe_get("groupchn")));
}
void save_group_cmds(webs_t wp)
{
	save_group_cmd(wp, atoi(nvram_safe_get("groupchn")));
}

void partial_group_save(webs_t wp)
{
	APP_TRACE("---------%s %d---------", __func__, __LINE__);
	char *partial_pa = websGetVar(wp, "partial_pa", NULL);
	if(!strcmp(partial_pa, "group_chnid_change"))
	{
		char *chnid_name = websGetVar(wp, "chnid_name", NULL);
		char *chnid_value = websGetVar(wp, "chnid_value", NULL);
		nvram_set(chnid_name,chnid_value);
		APP_TRACE("[st][%s](%d)group_chnid_change", __func__, __LINE__);
	}
	if(!strcmp(partial_pa, "group_devid_change"))
	{
		char *devid_name = websGetVar(wp, "devid_name", NULL);
		char *devid_value = websGetVar(wp, "devid_value", NULL);
		nvram_set(devid_name,devid_value);
		APP_TRACE("[st][%s](%d)group_devid_change", __func__, __LINE__);
	}
	save_group_cmds(wp);
	// nvram_set(chn_en, "1");
	APP_TRACE("---------%s %d---------", __func__, __LINE__);
}

#endif

void addr_cmd(webs_t wp, int idx)
{
	char word[256]="";
	char *next;
	char	wordlist[MAXLEN]="";
	int count = 0;

	char name[64]="";
	char num[64]="";
	sprintf(num,"mdbscmd_cnt%d",idx);
	sprintf(name,"mdbscmd_list%d",idx);
	plc_common_save(wp);
	reset_page(num);
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) { 
		data_get(name, wordlist, sizeof(wordlist));
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	set_page_tail(num);
	nvram_commit();
	return;	
}

void add_cmds(webs_t wp)
{
	addr_cmd(wp, atoi(nvram_safe_get("chn")));
#ifdef HAVE_FF77300000086E5A_RELAY
	save_cmd(wp, atoi(nvram_safe_get("chn")));
#endif
}

void savedata_inc(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"savedata_inc");
}
void save_custom_elm(webs_t wp, char *wleases, int index)
{
	add_elm(wp, wleases, index, "pubtopic");
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	add_elm(wp, wleases, index, "data_id");
	APP_TRACE("[%s](%d)", __func__, __LINE__);
#endif
}

int save_mdbs_param(webs_t wp, char *wleases, char *cmdtmp1, int idx, int cmd_cnt, int wleasenum, int *lastcnt, unsigned char type, char *word)
{
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
	int i = cmd_cnt-1;
	int skipcnt = 6;
#ifdef HAVE_FF6251100081521B
	char devname[64]="";
	char sysid[64]="";
#elif HAVE_FF62536000162198_2
	char gwSn[64]="";
	char limit[32]="";
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF3620220217P3WK)
    char groupID[32]="";
<<<<<<< HEAD
=======
#elif HAVE_FF62535000239393_FG100
	char service_name[64]="";
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
#elif HAVE_FF625310004168A1_AKS
	char deviceID[64]="";
#endif
	char devaddr[64]="";
	char func[32]="";
	char startaddr[32]="";
	char cnt[20]="";
	char datatype[32]="";
	char portid[32]="";
#ifdef HAVE_FF5320220810A8M9
	char	threshold[32]	= "";
	char	threshold_condition[32]	= "";
#endif
#ifdef HAVE_FF9020230208426O
	char	threshold[64] = "";
	char	threshold_condition[64] = "";
	char	eventyp[32] = "";
#endif
#ifdef HAVE_FF62544000359005
	char	eqpId[128] = "";
#endif
#if defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	char unit[10] = "";
#endif	
#ifdef HAVE_FF6251100081521B
	sprintf(devname, "devname%d%d", idx, i);
	sprintf(sysid, "sysid%d%d", idx, i);
#elif HAVE_FF62536000162198_2
	sprintf( gwSn, "gwSn%d%d", idx, i );
	sprintf( limit, "limit%d%d", idx, i );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	sprintf( groupID, "groupID%d%d", idx, i );
#elif HAVE_FF625310004168A1_AKS
	sprintf(deviceID, "deviceID%d%d", idx, i);
#endif
	sprintf(devaddr, "devaddr%d%d", idx, i);
	sprintf(func, "func%d%d", idx, i);
	sprintf(startaddr, "startaddr%d%d", idx,i);
	sprintf(cnt, "cnt%d%d", idx,i);
	sprintf(datatype, "datatype%d%d", idx, i);
	sprintf(portid, "portid%d%d", idx, i);
#ifdef HAVE_FF5320220810A8M9
	sprintf( threshold, "threshold%d%d", idx, i );
	sprintf( threshold_condition, "threshold_condition%d%d", idx, i );
#endif
#ifdef HAVE_FF9020230208426O
	sprintf( threshold, "threshold%d%d", idx, i );
	sprintf( threshold_condition, "threshold_condition%d%d", idx, i );
	sprintf( eventyp, "eventyp%d", i );	
#endif

#ifdef HAVE_FF62544000359005
	sprintf( eqpId, "eqpId%d%d", idx, i );
#endif
#if defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	sprintf(unit, "unit%d%d", idx, i);
#endif	
#ifdef HAVE_FF3620220217P3WK
	char bind_topic[32];
	char change_type[32];
	char change_value[32];
	sprintf(bind_topic, "bind_topic%d%d", idx, i);
	sprintf(change_type, "change_type%d%d", idx, i);
	sprintf(change_value, "change_value%d%d", idx, i);
#endif
#ifdef HAVE_FF0120230811IDRX
	char drx_type[32];
	char dev[32];
	char back_dev[32];
	sprintf(drx_type, "type%d%d", idx, i);
	sprintf(dev, "dev%d%d", idx, i);
	sprintf(back_dev, "back_dev%d%d", idx, i);
#endif
	if(type==CMD_DEL)
	{
		char index[32]="";

		sprintf(index,"idx_%d", i);

		char *pt_idx = websGetVar(wp, index, "");
		int id = atoi(pt_idx);
		if(id == 1)
		{
#ifdef HAVE_FF2820220530I7RW
			sms_del(cmd_cnt);
#endif
#ifdef HAVE_FF91202208255M5D
			edit_del(cmd_cnt);
#endif
#ifdef HAVE_FF7980000009287F
			char *pt_pid = websGetVar(wp, portid, "");
			alarm_del(pt_pid);
#endif
#ifdef HAVE_FF2620220721BP5V
			char *tmp_devaddr = websGetVar(wp, devaddr, "");
			char *tmp_pid = websGetVar(wp, portid, "");
			if (strcmp(tmp_devaddr, "") != 0 && strcmp(tmp_pid, "") != 0)
			{
				char threshold_nvram_key[32] = "";
				char threshold_nvram_value[64] = "";
				sprintf(threshold_nvram_key, "threshold_mdbs_chn%d_%s_%s", idx, tmp_devaddr, tmp_pid);
				nvram_unset(threshold_nvram_key);
			}
#endif
			return 1;
		}
	}
#ifdef HAVE_FF6251100081521B
	char *pt_devname = websGetVar(wp, devname, "");
	char *pt_sysid = websGetVar(wp, sysid, "");
#elif HAVE_FF62536000162198_2
	char	*pt_gwSn	= websGetVar( wp, gwSn, "" );
	char	*pt_limit	= websGetVar( wp, limit, "" );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	char 	*pt_groupID = websGetVar( wp, groupID, "" );
#elif HAVE_FF625310004168A1_AKS
	char *pt_deviceID = websGetVar(wp, deviceID, "");
#endif
	char *pt_devaddr = websGetVar(wp, devaddr, "");
	char *pt_func = websGetVar(wp, func, "");
	char *pt_startaddr = websGetVar(wp, startaddr, "");
	char *pt_cnt = websGetVar(wp, cnt, "");
	char *pt_datty = websGetVar(wp, datatype, "");
	char *pt_pid = websGetVar(wp, portid, "");
#ifdef HAVE_FF5320220810A8M9
	char	*pt_threshold		= websGetVar( wp, threshold, "" );
	char	*pt_threshold_condition		= websGetVar( wp, threshold_condition, "" );
#endif
#ifdef HAVE_FF9020230208426O
	char	*pt_threshold		= websGetVar( wp, threshold, "" );
	char	*pt_threshold_condition 	= websGetVar( wp, threshold_condition, "" );
	char	*pt_eventyp		= websGetVar( wp, eventyp, "" );
#endif
#ifdef HAVE_FF62544000359005
	char	*pt_eqpId		= websGetVar( wp, eqpId, "" );
#endif
#if defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	char *pt_unit = websGetVar(wp, unit, "");
#endif
#ifdef HAVE_FF3620220217P3WK
	char *pt_bind_topic = websGetVar(wp, bind_topic, "");
	char *pt_change_type = websGetVar(wp, change_type, "");
	char *pt_change_value = websGetVar(wp, change_value, "");
#endif
#ifdef HAVE_FF0120230811IDRX
	char *pt_type = websGetVar(wp, drx_type, "");
	char *pt_dev = websGetVar(wp, dev, "");
	char *pt_back_dev = websGetVar(wp, back_dev, "");
#endif
	if ( have_spaces( pt_pid ) )
	{
		//continue;
		opc_ua_have_special_char(pt_pid);
	}
#ifdef HAVE_FF6251100081521B
	strcat(wleases, pt_devname);
	strcat(wleases, ",");
	strcat(wleases, pt_sysid);
	strcat(wleases, ",");
#elif HAVE_FF62536000162198_2
	strcat( wleases, pt_gwSn );
	strcat( wleases, "," );
	strcat( wleases, pt_limit );
	strcat( wleases, "," );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	strcat( wleases, pt_groupID );
	strcat(wleases, ",");
#elif HAVE_FF62535000239393_ROUERT
	strcat(wleases, pt_service);
	strcat(wleases, ",");
#elif HAVE_FF625310004168A1_AKS
	strcat(wleases, pt_deviceID);
	strcat(wleases, ",");
#endif
	strcat(wleases, pt_devaddr);
	strcat(wleases, ",");
	strcat(wleases, pt_func);
	strcat(wleases, ",");
	strcat(wleases, pt_startaddr);
	strcat(wleases, ",");
	strcat(wleases, pt_cnt);
	strcat(wleases, ",");
	strcat(wleases, pt_datty);
	strcat(wleases, ",");
	strcat(wleases, pt_pid);
#ifdef HAVE_FF3620220217P3WK
	strcat(wleases, ",");
	strcat(wleases, pt_bind_topic);
	strcat(wleases, ",");
	strcat(wleases, pt_change_type);
	strcat(wleases, ",");
	strcat(wleases, pt_change_value);
#endif
#ifdef HAVE_FF0120230811IDRX
	strcat(wleases, ",");
	strcat(wleases, pt_type);
	strcat(wleases, ",");
	strcat(wleases, pt_dev);
	strcat(wleases, ",");
	strcat(wleases, pt_back_dev);
#endif
#if defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	strcat(wleases, ",");
	strcat(wleases, pt_unit);
#endif
#ifdef HAVE_FF2620220721BP5V
	char threshold_id[32] = "";
	char threshold_value[32] = "";
	sprintf(threshold_id, "thresholdid%d%d", idx, i);
	sprintf(threshold_value, "thresholdvalue%d%d", idx, i);
	char *pt_threshold_id = websGetVar(wp, threshold_id, "");
	char *pt_threshold_value = websGetVar(wp, threshold_value, "");
	if (strcmp(pt_threshold_id, "") != 0 && strcmp(pt_threshold_id, "") != 0)
	{
		char threshold_nvram_key[32] = "";
		char threshold_nvram_value[64] = "";
		sprintf(threshold_nvram_key, "threshold_mdbs_chn%d_%s_%s", idx, pt_devaddr, pt_pid);
		sprintf(threshold_nvram_value, "%s,%s", pt_threshold_id, pt_threshold_value);
		nvram_set(threshold_nvram_key, threshold_nvram_value);
	}
#endif
#ifdef HAVE_FF04202002146LS0
	char dataname[32] = {0};
	char dataunit[10] = {0};
	sprintf(dataname, "dataname%d%d", idx, i);
	sprintf(dataunit, "dataunit%d%d", idx, i);
	char *pt_dataname = websGetVar(wp, dataname, "");
	char *pt_dataunit = websGetVar(wp, dataunit, "");
	strcat(wleases, ",");
	strcat(wleases, pt_dataname);
	strcat(wleases, ",");
	strcat(wleases, pt_dataunit);
#endif

#ifdef HAVE_FF7120200623S31L
	char point[32]={0};
	sprintf(point, "point%d%d", idx, i);
	char *pt_point = websGetVar(wp, point, "");
	strcat(wleases, ",");
	strcat(wleases, pt_point);
#endif

#ifdef HAVE_FF62544000694C6D
	char IEDName[32]="";
	sprintf(IEDName, "IEDName%d%d", idx, i);
	char *pt_IEDName = websGetVar(wp, IEDName, "");
	strcat(wleases, ",");
	strcat(wleases, pt_IEDName);
	
	char CKType[32]="";
	sprintf(CKType, "CKType%d%d", idx, i);
	char *pt_CKType = websGetVar(wp, CKType, "");
	strcat(wleases, ",");
	strcat(wleases, pt_CKType);
#endif
#ifdef HAVE_FF5320220810A8M9
	strcat( wleases, "," );
	strcat( wleases, pt_threshold );
	strcat( wleases, "," );
	strcat( wleases, pt_threshold_condition );
#endif
#ifdef HAVE_FF9020230208426O
	strcat( wleases, "," );
	strcat( wleases, pt_threshold );
	strcat( wleases, "," );
	strcat( wleases, pt_threshold_condition );
	strcat( wleases, "," );
	strcat( wleases, pt_eventyp );
#endif
#ifdef HAVE_FF62544000359005
	strcat( wleases, "," );
	strcat( wleases, pt_eqpId );
#endif
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE) || defined(HAVE_ROUERT_FF78500000043BF6)
	add_elm( wp, wleases, i, "mdbs_coef" );
#endif
#if defined(HAVE_FF5320220810A8M9)
	add_elm( wp, wleases, i, "mdbs_save" );
#endif
#if 0//def HAVE_TURKISH
	char acqtime[32]="";
	sprintf(acqtime, "acqtime%d%d", idx, i);
	char *pt_acqtime = websGetVar(wp, acqtime, "");
	strcat(wleases, ",");
	if(pt_acqtime != NULL)	strcat(wleases, pt_acqtime);
#elif HAVE_LK
	add_elm(wp, wleases, i, "mdbs_enb");
#endif
#if defined(HAVE_FF2620201009IRML) || defined(HAVE_FF9920230928Z1M9)
	add_elm(wp, wleases, i, "mdbs_devicename");
#endif
#ifdef HAVE_FF722022052403YI
	add_elm(wp, wleases, i, "mdbs_mt");
	add_elm(wp, wleases, i, "mdbs_mi");
#endif
#ifdef HAVE_FF62533000172974
	add_elm(wp, wleases, i, "mdbs_od");
#endif
#if defined(HAVE_FF3820230308VGNK)
	add_elm(wp, wleases, i, "mdbs_group");
#endif
#ifdef HAVE_SMTGW_ITERATION
	//add_elm(wp, wleases, i, "pubtopic");
	save_custom_elm(wp, wleases, i);
#endif
	add_edge_calc_attribute(wleases, word, skipcnt);
	strcat(wleases, " ");
	(*lastcnt)++;
	strcat(cmdtmp1, wleases);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);

	return 0;
}

void edit_mdbs_cmd(webs_t wp, int idx, unsigned char type)
{
#ifdef HAVE_FF91202111305171
	edit_mdbs_cmd_2(wp,  idx, type);
	return;
#elif HAVE_FF27202111292Y68
	FF27202111292Y68_edit_mdbs_cmd(wp,  idx, type);
	return;
#elif HAVE_FF62564000194A7B
	FF62564000194A7B_edit_mdbs_cmd(wp, idx, type);
	return;
#endif
	char name[64]="";
	char count[64]="";

	sprintf(count,"mdbscmd_cnt%d",idx);
	sprintf(name,"mdbscmd_list%d",idx);
	
	reset_page(count);
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx"));
	
	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if(up>wleasenum) up = wleasenum;
	int cmd_cnt = 0;
	if(wleasenum > 0)
	{
		char cmdtmp[MAXLEN]="";
		char cmdtmp1[MAXLEN]="";
 
		data_get(name, cmdtmp, sizeof(cmdtmp));
		char word[256]="";
		char *next, *wordlist=cmdtmp;
		foreach(word, wordlist, next) {
			cmd_cnt++;
			if ((cmd_cnt>down)&&(cmd_cnt<=up)) {
				save_mdbs_param(wp, wleases, cmdtmp1,idx,  cmd_cnt,  wleasenum, &lastcnt, type, word);
			}
			else {
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				lastcnt++;
			}
		}
		
		while(cmd_cnt<wleasenum){
				cmd_cnt++;
				if ((cmd_cnt>down)&&(cmd_cnt<=up)) {
					save_mdbs_param(wp, wleases, cmdtmp1,idx,  cmd_cnt,  wleasenum, &lastcnt, type, NULL);
				}
				else {
#ifdef HAVE_LK
                   			 strcat(cmdtmp1, ",,,,0,,,, ");
                    
#elif HAVE_FF62544000694C6D
				strcat(cmdtmp1, ",,,,0,,, ");
#elif defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
				strcat(cmdtmp1, ",,,,0,, ");
// #elif HAVE_FF3620220217P3WK
// 				strcat(cmdtmp1, ",,,,0,,,,, ");
#elif HAVE_FF3620220217P3WK
				strcat(cmdtmp1, ",,,,0,,,, ");
#else
				strcat(cmdtmp1, ",,,,0, ");
#endif
					lastcnt++;

				}
		}
 
		data_set(name, cmdtmp1); 
		char lastcount[20]="";
		sprintf(lastcount, "%d", lastcnt);
		nvram_set(count,lastcount);
		int totalpage = lastcnt/MAXNUM+(lastcnt%MAXNUM==0?0:1);
		if(lastcnt==0) totalpage = 1;
		if(page_idx+1>totalpage) {
			unsigned char page[32]="";
			sprintf(page, "%d", page_idx-1);
			nvram_set("page_idx", page);
		}
	}
	nvram_commit();
	free(wleases);
}

void save_cmd(webs_t wp, int idx)
{
#ifdef HAVE_FF77300000086E5A_RELAY
	save_plc_tcp_dev(wp);
#endif

#ifdef HAVE_FF91202111305171
	edit_mdbs_cmd_2(wp,  idx, CMD_SAVE);
#else
	edit_mdbs_cmd(wp,  idx, CMD_SAVE);
#endif
}

void del_cmd(webs_t wp, int idx)
{
#ifdef HAVE_FF91202111305171
	edit_mdbs_cmd_2(wp,  idx, CMD_DEL);
#else
	edit_mdbs_cmd(wp,  idx, CMD_DEL);
#endif
}


void save_cmds(webs_t wp)
{
	save_cmd(wp, atoi(nvram_safe_get("chn")));
}

#if 0
void add_mut(webs_t wp, int idx)
{
	static char word[256];
	char *next, *wordlist;
	int count = 0;
	char addmutcmd[48]="";
	sprintf(addmutcmd, "addmutcmd");

	char *addcnt = websGetVar(wp, addmutcmd, NULL);

	char name[64]="";
	char num[64]="";
	sprintf(num,"mdbscmd_cnt%d",idx);
	sprintf(name,"mdbscmd_list%d",idx);
	
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) {
		wordlist = nvram_safe_get(name);
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount+=atoi(addcnt);
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
#ifdef HAVE_FF77300000086E5A_RELAY
	save_cmd(wp,  idx);
#endif
	nvram_commit();
	return;
}

void add_muts(webs_t wp)
{
	add_mut(wp, atoi(nvram_safe_get("chn")));
}
#endif

void del_cmds(webs_t wp)
{
	del_cmd(wp, atoi(nvram_safe_get("chn")));
}

void add_dlt645(webs_t wp)
{
	char word[256]="";
	char *next;
	char wordlist[MAXLEN]="";
	int count = 0;
	plc_common_save(wp);
	char *chn = websGetVar(wp, "chn", "");

	char name[64]="";
	char num[64]="";
	sprintf(num,"dlt645_cnt%s",chn);
	sprintf(name,"dlt645_cmd%s",chn);
	reset_page(num);
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) {
		data_get(name, wordlist, sizeof(wordlist));
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	
	int totalpage = realcount/MAXNUM+(realcount%MAXNUM==0?0:1);
	if(realcount==0) totalpage = 1;
	unsigned char page[32]="";
	sprintf(page, "%d", totalpage-1);
	nvram_set("page_idx", page);
	nvram_commit();
	return;		
}

int save_dlt645_param(webs_t wp, char *wleases, char *cmdtmp1, int cmd_cnt, int wleasenum, int *lastcnt, unsigned char type)
{
#ifdef HAVE_FF6251100081521B
	char linkname[64]="";
	char linksysid[64]="";
#elif HAVE_FF62536000162198_2
	char	linkgwSn[64]	= "";
	char	linklimit[32]	= "";
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	char 	groupID[32] = "";
#elif HAVE_FF62535000239393_ROUERT
	char service_name[64]="";
#elif HAVE_FF625310004168A1_AKS
	char deviceID[64]="";
#endif
	char linkaddr[32]="";
	char datatype[32]="";
	char datafmt[32]="";
	char dataoffset[32]="";
	char portid[32]="";
	char rdwr[32]="";
	int i = cmd_cnt - 1;
	#ifdef HAVE_FF59202101221IBC
	char unit[32] = "";
	sprintf(unit, "unit%d", i);
#endif
#ifdef HAVE_FF9020230208426O
	char	threshold[64]	= "";
	char	threshold_condition[64]	= "";
	char	eventyp[32]	= "";
#endif

#ifdef HAVE_FF62544000359005
	char	eqpId[128] = "";
#endif
	
#ifdef HAVE_FF6251100081521B
	sprintf(linkname, "linkname%d", i);
	sprintf(linksysid, "linksysid%d", i);
#elif HAVE_FF62536000162198_2
	sprintf( linkgwSn, "linkgwSn%d", i );
	sprintf( linklimit, "linklimit%d", i );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	sprintf( groupID, "groupID%d", i );
#elif HAVE_FF62535000239393_ROUERT
	sprintf(service_name, "service_name%d", i);
#elif HAVE_FF625310004168A1_AKS
	sprintf(deviceID, "deviceID%d", i);
#endif
	sprintf(linkaddr, "linkaddr%d", i);
	sprintf(datatype, "dlt645_datyp%d", i);
	sprintf(datafmt, "datafmt%d",i);
	sprintf(dataoffset, "dataoffset%d",i);
	sprintf(portid, "dlt645_portid%d", i);
	sprintf(rdwr, "dlt645_rdwrtype%d",i);
#ifdef HAVE_FF9020230208426O
	sprintf( threshold, "threshold%d", i );
	sprintf( threshold_condition, "threshold_condition%d", i );
	sprintf( eventyp, "eventyp%d", i );
#endif
#ifdef HAVE_FF62544000359005
	sprintf( eqpId, "eqpId%d", i );
#endif
	if(type==CMD_DEL) {
#ifdef HAVE_FF2620220721BP5V
		char *tmp_linkaddr = websGetVar(wp, linkaddr, "");
		char *tmp_pid = websGetVar(wp, portid, "");
		if (strcmp(tmp_linkaddr, "") != 0 && strcmp(tmp_pid, "") != 0)
		{
			char threshold_nvram_key[32] = "";
			sprintf(threshold_nvram_key, "threshold_dlt645_chn%d_%s_%s", atoi(nvram_get("chn")), tmp_linkaddr, tmp_pid);
			nvram_unset(threshold_nvram_key);
		}
#endif
		char index[32]="";

		sprintf(index,"idx_dlt645_%d", i);
		
		char *pt_idx = websGetVar(wp, index, "");
		int id = atoi(pt_idx);
		if(id == 1) {
			return 1;
		}
	}
#ifdef HAVE_FF6251100081521B
	char *pt_linkname = websGetVar(wp, linkname, "");
	char *pt_linksysid = websGetVar(wp, linksysid, "");
#elif HAVE_FF62536000162198_2
	char	*pt_linkgwSn	= websGetVar( wp, linkgwSn, "" );
	char	*pt_linklimit	= websGetVar( wp, linklimit, "" );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	char *pt_linkgroupID = websGetVar( wp, groupID, "" );
#elif HAVE_FF62535000239393_ROUERT
		char *pt_linkservice_name = websGetVar(wp, service_name, "");
#elif HAVE_FF625310004168A1_AKS
		char *pt_deviceID = websGetVar(wp, deviceID, "");
#endif
	char *pt_linkaddr = websGetVar(wp, linkaddr, "");
	char *pt_datatype = websGetVar(wp, datatype, "");
	char *pt_datafmt = websGetVar(wp, datafmt, "");
	char *pt_dataoffset= websGetVar(wp, dataoffset, "");
	char *pt_rdwr = websGetVar(wp, rdwr, "");
	char *pt_pid = websGetVar(wp, portid, "");
	#ifdef HAVE_FF59202101221IBC
	char *pt_unit = websGetVar(wp, unit, "");
#endif
#ifdef HAVE_FF9020230208426O
	char	*pt_threshold 	= websGetVar( wp, threshold, "" );
	char	*pt_threshold_condition	= websGetVar( wp, threshold_condition, "" );
	char	*pt_eventyp 	= websGetVar( wp, eventyp, "" );
#endif
#ifdef HAVE_FF62544000359005
	char	*pt_eqpId		= websGetVar( wp, eqpId, "" );
#endif
	if(have_spaces(pt_pid))  {
		return 1;
	}
#ifdef HAVE_FF6251100081521B
	strcat(wleases, pt_linkname);
	strcat(wleases, ",");
	strcat(wleases, pt_linksysid);
	strcat(wleases, ",");
#elif HAVE_FF62536000162198_2
	strcat( wleases, pt_linkgwSn );
	strcat( wleases, "," );
	strcat( wleases, pt_linklimit );
	strcat( wleases, "," );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	strcat( wleases, pt_linkgroupID );
	strcat( wleases, "," );
#elif HAVE_FF62535000239393_ROUERT
	strcat(wleases, pt_linkservice_name);
	strcat(wleases, ",");
#elif HAVE_FF625310004168A1_AKS
	strcat(wleases, pt_deviceID);
	strcat(wleases, ",");
#endif
	strcat(wleases, pt_linkaddr);
	strcat(wleases, ",");
	strcat(wleases, pt_datatype);
	strcat(wleases, ",");
	strcat(wleases, pt_datafmt);
	strcat(wleases, ",");
	strcat(wleases, pt_dataoffset);
	strcat(wleases, ",");
	strcat(wleases, pt_rdwr);
	strcat(wleases, ",");
	strcat(wleases, pt_pid);
#ifdef HAVE_FF59202101221IBC
	strcat(wleases, ",");
	strcat(wleases, pt_unit);
#endif
#ifdef HAVE_FF62544000694C6D
	char IEDName[32]="";
	sprintf(IEDName, "dltIEDName%d%d", atoi(nvram_safe_get("chn")), i);
	char *pt_IEDName = websGetVar(wp, IEDName, "");
	strcat(wleases, ",");
	strcat(wleases, pt_IEDName);
	
	char CKType[32]="";
	sprintf(CKType, "dltCKType%d%d", atoi(nvram_safe_get("chn")), i);
	char *pt_CKType = websGetVar(wp, CKType, "");
	strcat(wleases, ",");
	strcat(wleases, pt_CKType);

#endif
#ifdef HAVE_FF9020230208426O
	strcat(wleases, ",");
	strcat(wleases, pt_threshold);
	strcat(wleases, ",");
	strcat(wleases, pt_threshold_condition);
	strcat(wleases, ",");
	strcat(wleases, pt_eventyp);
#endif
#ifdef HAVE_FF62544000359005
	strcat( wleases, "," );
	strcat( wleases, pt_eqpId );
#endif
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE)
	add_elm(wp, wleases,  i, "dlt645_coef");
#endif
#ifdef HAVE_LK
	add_elm(wp, wleases, i, "dlt645_enb");
#endif
#if defined(HAVE_FF2620201009IRML) || defined(HAVE_FF9920230928Z1M9)
	add_elm(wp, wleases, i, "dlt645_devicename");
#endif
#ifdef HAVE_SMTGW_ITERATION
	//add_elm(wp, wleases, i, "pubtopic");
	save_custom_elm(wp, wleases, i);
#endif

#ifdef HAVE_FF2620220721BP5V
	char thresholdid[32] = "";
	char thresholdvalue[32] = "";
	sprintf(thresholdid, "thresholdid%d", i);
	sprintf(thresholdvalue, "thresholdvalue%d", i);

	char *pt_thresholdid = websGetVar(wp, thresholdid, "");
	char *pt_thresholdvalue = websGetVar(wp, thresholdvalue, "");

	if (strcmp(pt_linkaddr, "") != 0 && strcmp(pt_pid, "") != 0 && strcmp(pt_thresholdid, "") != 0 && strcmp(pt_thresholdvalue, "") != 0)
	{
		char threshold_nvram_key[32] = "";
		char threshold_nvram_value[32] = "";
		sprintf(threshold_nvram_key, "threshold_dlt645_chn%d_%s_%s", atoi(nvram_get("chn")), pt_linkaddr, pt_pid);
		sprintf(threshold_nvram_value, "%s,%s", pt_thresholdid, pt_thresholdvalue);
		nvram_set(threshold_nvram_key, threshold_nvram_value);
	}

#endif

	strcat(wleases, " ");
	(*lastcnt)++;
	strcat(cmdtmp1, wleases);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
	return 0;
}

void edit_dlt645(webs_t wp, unsigned char type)
{
#ifdef HAVE_FF62564000194A7B
	FF62564000194A7B_edit_dlt645(wp, type);
	return;
#endif
	char name[64]="";
	char count[64]="";

	char *chn = websGetVar(wp, "chn", "");
	
	sprintf(count,"dlt645_cnt%s",chn);
	sprintf(name,"dlt645_cmd%s",chn);
	reset_page(count);
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx"));
	
	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if(up>wleasenum) up = wleasenum;
	int cmd_cnt = 0;
	if(wleasenum > 0)
	{
		char cmdtmp[MAXLEN]="";
		char cmdtmp1[MAXLEN]="";
		
		data_get(name, cmdtmp,sizeof(cmdtmp));
		char word[256]="";
		char *next, *wordlist=cmdtmp;
		foreach(word, wordlist, next) {
			
			cmd_cnt++;
			if ((cmd_cnt>down)&&(cmd_cnt<=up)) {
				save_dlt645_param(wp, wleases, cmdtmp1, cmd_cnt, wleasenum,&lastcnt, type);
			}
			else {
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				lastcnt++;
			}
		}

		while (cmd_cnt < wleasenum)
		{
			cmd_cnt++;
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				save_dlt645_param(wp, wleases, cmdtmp1, cmd_cnt, wleasenum, &lastcnt, type);
			}
			else
			{
#ifdef HAVE_FF59202101221IBC
				strcat(cmdtmp1, ",,1,,1,,,,, ");
#else
				strcat(cmdtmp1, ",,1,,1,,,, ");
#endif
				lastcnt++;
			}
				
		}
		data_set(name, cmdtmp1);
		//set_plc_data(name, page_idx, wleases, lastcnt);
		char lastcount[20]="";
		sprintf(lastcount, "%d", lastcnt);
		nvram_set(count,lastcount);
		int totalpage = lastcnt/MAXNUM+(lastcnt%MAXNUM==0?0:1);
		if(lastcnt==0) totalpage = 1;
		if(page_idx+1>totalpage) {
			unsigned char page[32]="";
			sprintf(page, "%d", page_idx-1);
			nvram_set("page_idx", page);
		}
	}
	nvram_commit();
	free(wleases);
}

void save_dlt645(webs_t wp)
{
	edit_dlt645(wp, CMD_SAVE);
}

void del_dlt645(webs_t wp)
{
	edit_dlt645(wp, CMD_DEL);
}


#if 0
void add_dlt645_mut(webs_t wp)
{
	char word[256]="";
	char *next, *wordlist;
	int count = 0;
	char addmutcmd[48]="";
	sprintf(addmutcmd, "cmd_dlt645");

	char *addcnt = websGetVar(wp, addmutcmd, NULL);

	char name[64]="";
	char num[64]="";

	char *chn = websGetVar(wp, "chn", "");
	
	sprintf(num,"dlt645_cnt%s",chn);
	sprintf(name,"dlt645_cmd%s",chn);
	reset_page(num);
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) {
		wordlist = nvram_safe_get(name);
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount+=atoi(addcnt);
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	int totalpage = realcount/MAXNUM+(realcount%MAXNUM==0?0:1);
	if(realcount==0) totalpage = 1;
	unsigned char page[32]="";
	sprintf(page, "%d", totalpage-1);
	nvram_set("page_idx", page);
	nvram_commit();
	return;
}
#endif


void add_plc_tcp_dev(webs_t wp)
{
	char word[256]="";
	char *next, *wordlist;
	int count = 0;
	plc_common_save(wp);
	char *chn = websGetVar(wp, "chn", "");

	char name[64]="";
	char num[64]="";
	sprintf(num,"tcpdev_cnt%s",chn);
	sprintf(name,"tcpdev_list%s",chn);
	
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) {
		wordlist = nvram_safe_get(name);
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	save_plc_tcp_dev(wp);
	nvram_commit();
	return;		
}


void del_plc_tcp_dev(webs_t wp)
{
	char word[256]="";
	int realcount = 0;
	char *next, *wordlist, *newwordlist;
	char *val = websGetVar(wp, "del_value", NULL);
	char *chn = websGetVar(wp, "chn", "");

	char data_ctrl[64]="";
	char data_ctrl_count[64]="";
	sprintf(data_ctrl_count,"tcpdev_cnt%s",chn);
	sprintf(data_ctrl,"tcpdev_list%s",chn);
	
	if (val == NULL)
		return;
	int todel = atoi(val);

	wordlist = nvram_safe_get(data_ctrl);
	newwordlist = (char *)safe_malloc(strlen(wordlist)+1);
	memset(newwordlist, 0, strlen(wordlist)+1);
	memset(word, 0, 256);
	int count = 0;

	foreach(word, wordlist, next) {
		if (count != todel) {
			strcat(newwordlist, word);
			strcat(newwordlist, " ");
		}else {
			
		}
		count++;
	}

	char var[32];

	realcount = atoi(nvram_safe_get(data_ctrl_count)) - 1;
	sprintf(var, "%d", realcount);
	nvram_set(data_ctrl_count, var);
	nvram_set(data_ctrl, newwordlist);
	nvram_commit();
	free(newwordlist);

	return;
}

#ifdef HAVE_FF6620231109EUWD
char *datatyp_key[] = {
    "Ua_content_measure", "Ia_content_measure", "Ub_content_measure", "Ib_content_measure", "Uc_content_measure", "Ic_content_measure",
    "Pa_power_measure", "Qa_power_measure", "Pb_power_measure", "Qb_power_measure", "Pc_power_measure", "Qc_power_measure",
    "four_phase_base", "four_phase_statistics_max", "four_phase_statistics_min", "four_phase_statistics_avg", "four_phase_statistics_cp95",
    "Ua_content_statistics_max", "Ua_content_statistics_min", "Ua_content_statistics_avg", "Ua_content_statistics_cp95",
    "Ia_content_statistics_max", "Ia_content_statistics_min", "Ia_content_statistics_avg", "Ia_content_statistics_cp95",
    "Ub_content_statistics_max", "Ub_content_statistics_min", "Ub_content_statistics_avg", "Ub_content_statistics_cp95",
    "Ib_content_statistics_max", "Ib_content_statistics_min", "Ib_content_statistics_avg", "Ib_content_statistics_cp95",
    "Uc_content_statistics_max", "Uc_content_statistics_min", "Uc_content_statistics_avg", "Uc_content_statistics_cp95",
    "Ic_content_statistics_max", "Ic_content_statistics_min", "Ic_content_statistics_avg", "Ic_content_statistics_cp95",
    "Ua_power_statistics_max", "Ua_power_statistics_min", "Ua_power_statistics_avg", "Ua_power_statistics_cp95",
    "Ia_power_statistics_max", "Ia_power_statistics_min", "Ia_power_statistics_avg", "Ia_power_statistics_cp95",
    "Ub_power_statistics_max", "Ub_power_statistics_min", "Ub_power_statistics_avg", "Ub_power_statistics_cp95",
    "Ib_power_statistics_max", "Ib_power_statistics_min", "Ib_power_statistics_avg", "Ib_power_statistics_cp95",
    "Uc_power_statistics_max", "Uc_power_statistics_min", "Uc_power_statistics_avg", "Uc_power_statistics_cp95",
    "Ic_power_statistics_max", "Ic_power_statistics_min", "Ic_power_statistics_avg", "Ic_power_statistics_cp95"};

void save_plc_pqmtc(webs_t wp)
{
	
	char *chn = websGetVar(wp, "chn", "");
	char is_collect_key[38] = "";
	char report_period_key[38] = "";
	char collect_period_key[38] = "";
	for(int i = 0;i < 65;i++)
	{
		sprintf(is_collect_key,"pqmtc_enb%d",i);
		sprintf(report_period_key,"pqmtc_report%d",i);
		sprintf(collect_period_key,"pqmtc_collect%d",i);
		char *is_collect = websGetVar(wp, is_collect_key, "");
		char *report_period = websGetVar(wp, report_period_key, "3");
		char *collect_period = websGetVar(wp, collect_period_key, "1000");

		char nv_val[48] = "";
		char nv_key[64] = "";
		sprintf(nv_val,"%s,%s,%s",is_collect,report_period,collect_period);
		sprintf(nv_key,"%s%s",datatyp_key[i],chn);
		nvram_set(nv_key,nv_val);
	}
	nvram_commit();
}
#endif

void save_plc_tcp_dev(webs_t wp)
{
#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_save_relay_dev(wp);
	return;
#endif
	char name[64]="";
	char count[64]="";

	char *chn = websGetVar(wp, "chn", "");
	
	sprintf(count,"tcpdev_cnt%s",chn);
	sprintf(name,"tcpdev_list%s",chn);

	char devtyp[32]="";
	sprintf(devtyp, "devtyp%s", chn);
	
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0) {
		nvram_set(count,"1");
		wln = nvram_safe_get(count);
		//return;
	}
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1);
	memset(wleases, 0, (140 * wleasenum) + 1);

	if(wleasenum > 0)
	{

		for (i = 0; i < wleasenum; i++)
		{
			char devid[64] = "";
			char devip[64] = "";
			char devport[64] = "";
			char *pt_devip,*pt_devport,*pt_devid;
#ifdef HAVE_FF6620231109EUWD
			if(nvram_match_int(devtyp, PLC_PQMTC))
			{
				sprintf(devip, "tcpdev_devip%s", nvram_safe_get("chn"));
				sprintf(devport, "tcpdev_devport%s", nvram_safe_get("chn"));
				pt_devip = websGetVar(wp, devip, "");
				pt_devport = websGetVar(wp, devport, "");
			}else{
#endif
				sprintf(devid, "tcpdev_devid%d", i);
				sprintf(devip, "tcpdev_devip%d", i);
				sprintf(devport, "tcpdev_devport%d", i);
				pt_devid = websGetVar(wp, devid, "");
				pt_devip = websGetVar(wp, devip, "");
				pt_devport = websGetVar(wp, devport, "");
#ifdef HAVE_FF6620231109EUWD
			}
#endif
			
			char *pt_cuptype, *pt_framecout, *pt_slotcout, *pt_loctsap;
#ifdef HAVE_FF6620231109EUWD
			char devname[64] = "";
			char sdev_id[64] = "";
			char chn1dev_id[32] = "";
			char chn2dev_id[32] = "";
			char *pt_devname,*pt_sdev_id,*pt_chn1dev_id,*pt_chn2dev_id;
			if(nvram_match_int(devtyp, PLC_PQMTC))
			{
				sprintf(devname, "tcpdev_devname%s", nvram_safe_get("chn"));
				sprintf(sdev_id, "tcpdev_sdevid%s", nvram_safe_get("chn"));
				sprintf(chn1dev_id, "tcpdev_chn1dev_id%s", nvram_safe_get("chn"));
				sprintf(chn2dev_id, "tcpdev_chn2dev_id%s", nvram_safe_get("chn"));
				pt_devname = websGetVar(wp, devname, "");
				pt_sdev_id = websGetVar(wp, sdev_id, "");
				pt_chn1dev_id = websGetVar(wp, chn1dev_id, "");
				pt_chn2dev_id = websGetVar(wp, chn2dev_id, "");
			}
#endif
			if (SIEMENS_show_cpu_type_match(nvram_safe_get(devtyp)))
			{
				char cputype[64]="";
				char framecout[64]="";
				char slotcout[64]="";
				char loctsap[64]="";
				sprintf(cputype, "cputype%d", i);
				sprintf(framecout, "framecout%d", i);
				sprintf(slotcout, "slotcout%d",i);
				sprintf(loctsap, "localtsap%d",i);

				pt_cuptype = websGetVar(wp, cputype, "");
				pt_framecout = websGetVar(wp, framecout, "");
				pt_slotcout = websGetVar(wp, slotcout, "");
				pt_loctsap = websGetVar(wp, loctsap, "");
			}

#ifdef HAVE_FF6620231109EUWD
			if(nvram_match_int(devtyp, PLC_PQMTC))
			{	
				strcat(wleases, pt_devname);
				strcat(wleases, ",");
				strcat(wleases, pt_devip);
				strcat(wleases, ",");
				strcat(wleases, pt_devport);
				strcat(wleases, ",");
				strcat(wleases, pt_sdev_id);
				strcat(wleases, ",");
				strcat(wleases, pt_chn1dev_id);
				strcat(wleases, ",");
				strcat(wleases, pt_chn2dev_id);
			}else{
#endif
				strcat(wleases, pt_devid);
				strcat(wleases, ",");
				strcat(wleases, pt_devip);
				strcat(wleases, ",");
				strcat(wleases, pt_devport);
#ifdef HAVE_FF6620231109EUWD
			}
#endif
			
			if (SIEMENS_show_cpu_type_match(nvram_safe_get(devtyp)))
			{
				strcat(wleases, ",");
				strcat(wleases, pt_cuptype);
				strcat(wleases, ",");
				strcat(wleases, pt_framecout);
				strcat(wleases, ",");
				strcat(wleases, pt_slotcout);

				strcat(wleases, ",");
				strcat(wleases, pt_loctsap);
			}

			strcat(wleases, " ");
		}
		nvram_set(name, wleases);
	}
	nvram_commit();
	free(wleases);
}

void add_plc_cmd(webs_t wp, char *cnt, char *cmd)
{
	char word[256]="";
	char *next, *wordlist;
	int count = 0;
	plc_common_save(wp);
	char *chn = websGetVar(wp, "chn", "");

	char name[64]="";
	char num[64]="";
	sprintf(num,"%s%s",cnt, chn);
	sprintf(name,"%s%s",cmd, chn);
	reset_page(num);
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) {
		wordlist = nvram_safe_get(name);
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	set_page_tail(num);
	nvram_commit();
	return;		
}

void add_plc_mut(webs_t wp, char *str, char *cnt, char *cmd)
{
	char word[256]="";
	char *next, *wordlist;
	int count = 0;
	char addmutcmd[48]="";
	sprintf(addmutcmd, "cmd_%s", str);

	char *addcnt = websGetVar(wp, addmutcmd, NULL);

	char name[64]="";
	char num[64]="";

	char *chn = websGetVar(wp, "chn", "");
	
	sprintf(num,"%s%s",cnt, chn);
	sprintf(name,"%s%s",cmd, chn);
	reset_page(num);
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) {
		wordlist = nvram_safe_get(name);
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount+=atoi(addcnt);
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	
	nvram_commit();
	return;
}

void add_mbus_cmd(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	add_plc_cmd(wp, "mbus_cnt", "mbus_cmd");
}

void add_mbus_mut(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	add_plc_mut(wp, "mbus", "mbus_cnt", "mbus_cmd");
}

int save_mbus_param(webs_t wp, int idx, char *wleases, char *cmdtmp1, int cmd_cnt, int wleasenum, int *lastcnt, unsigned char type)
{
	int i = cmd_cnt-1;
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
#ifdef HAVE_FF6251100081521B
	char devname[64]="";
	char sysid[64]="";
#elif HAVE_FF62536000162198_2
	char	gwSn[64]	= "";
	char	limit[32]	= "";
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	char 	groupID[32] = "";
#elif HAVE_FF62535000239393_ROUERT
	char service_name[64]="";
#elif HAVE_FF625310004168A1_AKS
	char deviceID[64]="";
#endif
	char lead_num[32]="";
	char datanam[32]="";
	char instrument_type[32]="";
	char devaddr[32]="";
	char vendor_code[32]="";
	char controlcode[32]="";
	char datalength[32]="";
	char rdwr[32]="";
	char portid[32]="";
	#ifdef HAVE_FF59202101221IBC
	char unit[32] = "";
	sprintf(unit, "unit%d%d", idx, i);
#endif
#ifdef HAVE_FF9020230208426O
	char	threshold[64]	= "";
	char	threshold_condition[64]	= "";
	char	eventyp[32]	= "";
#endif
#ifdef HAVE_FF62544000359005
	char	eqpId[128] = "";
#endif
#ifdef HAVE_FF6251100081521B
	sprintf(devname, "devname%d%d", idx, i);
	sprintf(sysid, "sysid%d%d", idx, i);
#elif HAVE_FF62536000162198_2
	sprintf( gwSn, "gwSn%d%d", idx, i );
	sprintf( limit, "limit%d%d", idx, i );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	sprintf( groupID, "groupID%d%d", idx, i );
#elif HAVE_FF62535000239393_ROUERT
	sprintf(service_name, "service_name%d%d", idx, i);
#elif HAVE_FF625310004168A1_AKS
	sprintf(deviceID, "deviceID%d%d", idx, i);
#endif
	sprintf(lead_num, "lead_num%d%d", idx, i);
	sprintf(datanam, "datanam%d%d", idx, i);
	sprintf(instrument_type, "instrument_type%d%d", idx, i);
	sprintf(devaddr, "devaddr%d%d", idx, i);
	sprintf(vendor_code, "vendor_code%d%d", idx, i);
	sprintf(controlcode, "controlcode%d%d", idx, i);
	sprintf(datalength, "datalength%d%d", idx,i);
	sprintf(rdwr, "188_rdwrtype%d", i);
	sprintf(portid, "portid%d%d", idx, i);
#ifdef HAVE_FF9020230208426O
	sprintf( threshold, "threshold%d%d", idx, i );
	sprintf( threshold_condition, "threshold_condition%d%d", idx, i );
	sprintf( eventyp, "eventyp%d", i );
#endif
#ifdef HAVE_FF62544000359005
	sprintf( eqpId, "eqpId%d%d", idx, i );
#endif
	if(type==CMD_DEL)
	{
	char index[32]="";

	sprintf(index,"idx_mbus_%d", i);

	char *pt_idx = websGetVar(wp, index, "");
	int id = atoi(pt_idx);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s=%d", index, id);
	if(id == 1)
	{
		return 1;
	}
	}
#ifdef HAVE_FF6251100081521B
	char *pt_devname = websGetVar(wp, devname, "");
	char *pt_sysid = websGetVar(wp, sysid, "");
#elif HAVE_FF62536000162198_2
	char	*pt_gwSn	= websGetVar( wp, gwSn, "" );
	char	*pt_limit	= websGetVar( wp, limit, "" );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	char 	*pt_groupID = websGetVar( wp, groupID, "" );
#elif HAVE_FF62535000239393_ROUERT
	char *pt_service_name = websGetVar(wp, service_name, "");
#elif HAVE_FF625310004168A1_AKS
	char *pt_deviceID = websGetVar(wp, deviceID, "");
#endif
	char *pt_lead_num = websGetVar(wp, lead_num, "");
	char *pt_datanam = websGetVar(wp, datanam, "");
	char *pt_instrument_type = websGetVar(wp, instrument_type, "");
	char *pt_devaddr = websGetVar(wp, devaddr, "");
	char *pt_vendor_code = websGetVar(wp, vendor_code, "");
	char *pt_controlcode = websGetVar(wp, controlcode, "");
	char *pt_datalength = websGetVar(wp, datalength, "");
	char *pt_rdwr = websGetVar(wp, rdwr, "");
	char *pt_pid = websGetVar(wp, portid, "");
	#ifdef HAVE_FF59202101221IBC
	char *pt_unit = websGetVar(wp, unit, "");
#endif
#ifdef HAVE_FF9020230208426O
	char	*pt_threshold	= websGetVar( wp, threshold, "" );
	char	*pt_threshold_condition	= websGetVar( wp, threshold_condition, "" );
	char	*pt_eventyp		= websGetVar( wp, eventyp, "" );
#endif
#ifdef HAVE_FF62544000359005
	char	*pt_eqpId		= websGetVar( wp, eqpId, "" );
#endif
	if(have_spaces(pt_pid)) {
		return 1;
	}
#ifdef HAVE_FF6251100081521B
	strcat(wleases, pt_devname);
	strcat(wleases, ",");
	strcat(wleases, pt_sysid);
	strcat(wleases, ",");
#elif HAVE_FF62536000162198_2
	strcat( wleases, pt_gwSn );
	strcat( wleases, "," );
	strcat( wleases, pt_limit );
	strcat( wleases, "," );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	strcat( wleases, pt_groupID );
	strcat(wleases, ",");
#elif HAVE_FF62535000239393_ROUERT
	strcat(wleases, pt_service_name);
	strcat(wleases, ",");
#elif HAVE_FF625310004168A1_AKS
	strcat(wleases, pt_deviceID);
	strcat(wleases, ",");
#endif
	strcat(wleases, pt_devaddr);
	strcat(wleases, ",");
	strcat(wleases, pt_datanam);
	strcat(wleases, ",");
	strcat(wleases, pt_instrument_type);
	strcat(wleases, ",");
	strcat(wleases, pt_rdwr);
	strcat(wleases, ",");
	strcat(wleases, pt_pid);
	#ifdef HAVE_FF59202101221IBC
	strcat(wleases, ",");
	strcat(wleases, pt_unit);
#endif
#ifdef HAVE_FF9020230208426O
	strcat( wleases, "," );
	strcat( wleases, pt_threshold );
	strcat( wleases, "," );
	strcat( wleases, pt_threshold_condition );
	strcat( wleases, "," );
	strcat( wleases, pt_eventyp );
#endif
#ifdef HAVE_FF62544000359005
	strcat( wleases, "," );
	strcat( wleases, pt_eqpId );
#endif
#ifdef HAVE_COEF_FF62533000163F5A
	add_elm(wp, wleases,  i, "mbus_coef");
#endif
#ifdef HAVE_LK
	add_elm(wp, wleases,  i, "mbus_enb");
#endif
#ifdef HAVE_FF62544000694C6D
	add_elm(wp, wleases,  i, "IEDName");
	add_elm(wp, wleases,  i, "CKType");
#endif
#if defined(HAVE_FF2620201009IRML) || defined(HAVE_FF9920230928Z1M9)
	add_elm(wp, wleases, i, "mbus_devicename");
#endif
#ifdef HAVE_SMTGW_ITERATION
	//add_elm(wp, wleases, i, "pubtopic");
	save_custom_elm(wp, wleases, i);
#endif

	strcat(wleases, " ");
	(*lastcnt)++;
	strcat(cmdtmp1, wleases);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"wleases:%s", wleases);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
	return 0;
}


void edit_mbus_cmd(webs_t wp, int idx, unsigned char type)
{
	char name[64]="";
	char count[64]="";

	sprintf(count,"mbus_cnt%d",idx);
	sprintf(name,"mbus_cmd%d",idx);
	reset_page(count);
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
	{
		return;
	}
	int wleasenum = atoi(wln);
	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;
	wleases = (char *)safe_malloc((140 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx"));
	
	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if(up>wleasenum) up = wleasenum;
	int cmd_cnt = 0;
	if(wleasenum > 0)
	{
		char cmdtmp[MAXLEN]="";
		char cmdtmp1[MAXLEN]="";
		strcpy(cmdtmp, nvram_safe_get(name));
		char word[256]="";
		char *next, *wordlist=cmdtmp;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		foreach(word, wordlist, next)
		{		
			cmd_cnt++;
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cmd_cnt:%d", cmd_cnt);
			if ((cmd_cnt>down)&&(cmd_cnt<=up)) 
			{
				save_mbus_param(wp, idx,wleases,cmdtmp1, cmd_cnt, wleasenum, &lastcnt, type);
			}
			else 
			{
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"word:%s", word);
				lastcnt++;
			}
		}

		while (cmd_cnt < wleasenum)
		{
			cmd_cnt++;
			APP_TRACE("[%s](%d)cmd_cnt:%d", __func__, __LINE__, cmd_cnt);
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				save_mbus_param(wp, idx, wleases, cmdtmp1, cmd_cnt, wleasenum, &lastcnt, type);
			}
			else
			{
#ifdef HAVE_FF59202101221IBC
				strcat(cmdtmp1, ",,,,,,,0,,, ");
#else
				strcat(cmdtmp1, ",,,,,,,0,, ");
#endif
				lastcnt++;
			}
				
		}
		
		nvram_set(name, cmdtmp1);
		//set_plc_data(name, page_idx, wleases, lastcnt);
		char lastcount[20]="";
		sprintf(lastcount, "%d", lastcnt);
		nvram_set(count,lastcount);
		int totalpage = lastcnt/MAXNUM+(lastcnt%MAXNUM==0?0:1);
		if(lastcnt==0) totalpage = 1;
		if(page_idx+1>totalpage) 
		{
			unsigned char page[32]="";
			sprintf(page, "%d", page_idx-1);
			nvram_set("page_idx", page);
		}
	}
	nvram_commit();
	free(wleases);
}

void save_mbus_cmd(webs_t wp)
{
	edit_mbus_cmd(wp, atoi(nvram_safe_get("chn")), CMD_SAVE);
}

void del_mbus_cmd(webs_t wp)
{
	edit_mbus_cmd(wp, atoi(nvram_safe_get("chn")), CMD_DEL);
}
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET) || defined(HAVE_FF2620220721BP5V)
void edit_subdev_param(webs_t wp, int idx, unsigned char type)
{
	char name[64] = "";
	char count[64] = "";

#ifdef HAVE_FF2620220721BP5V
	sprintf(count, "hainay_subdev_cnt%d", idx);
	sprintf(name, "hainay_subdev_list%d", idx);
#else
	sprintf(count, "aliyun_subdev_cnt%d", idx);
	sprintf(name, "aliyun_subdev_list%d", idx);
#endif
	reset_page(count);
	char *wln = nvram_safe_get(count);

	if (wln == NULL || strlen(wln) == 0)
	{
		return;
	}
	int wleasenum = atoi(wln);
	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;
	wleases = (char *)safe_malloc((256 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (256 * wleasenum) + 1+DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx"));

	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if(up>wleasenum) up = wleasenum;
	int cmd_cnt = 0;
    
	if(wleasenum > 0)
	{
		char cmdtmp[MAXLEN]="";
		char cmdtmp1[MAXLEN]="";
		strcpy(cmdtmp, nvram_safe_get(name));
		char word[256]="";
		char *next, *wordlist=cmdtmp;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		foreach(word, wordlist, next)
		{
			cmd_cnt++;
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cmd_cnt:%d", cmd_cnt);
			if ((cmd_cnt>down)&&(cmd_cnt<=up))
			{
				i = cmd_cnt-1;
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV)
				char groupID[32] = "";
#elif HAVE_FF62535000239393_ROUERT
				char service_name[64]="";
#else
				char devaddr[32] = "";
#endif

#ifdef HAVE_FF2620220721BP5V
				char product_id[128] = "";
				char device_id[128] = "";
#else
				char aliyun_sub_prokey[128] = "";
				char aliyun_sub_pre[128] = "";
				char aliyun_sub_key[128] = "";
#endif
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV)
				sprintf( groupID, "groupID%d%d", idx, i );
#elif HAVE_FF62535000239393_ROUERT
                sprintf(service_name, "service_name%d%d", idx, i);
#else
				sprintf( devaddr, "devaddr%d%d", idx, i );
#endif

#ifdef HAVE_FF2620220721BP5V
				sprintf(product_id, "product_id%d%d", idx, i);
				sprintf(device_id, "device_id%d%d", idx, i);
#else
				sprintf(aliyun_sub_prokey, "aliyun_sub_prokey%d%d", idx, i);
				sprintf(aliyun_sub_pre, "aliyun_sub_pre%d%d", idx, i);
				sprintf(aliyun_sub_key, "aliyun_sub_key%d%d", idx, i);
#endif

				if(type==CMD_DEL)
				{
					char index[32]="";
					sprintf(index,"idx_subdev_%d", i);
					char *pt_idx = websGetVar(wp, index, "");
					int id = atoi(pt_idx);
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s=%d", index, id);
					if(id == 1)
					{
						continue;
					}
				}
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV)
				char *pt_groupID = websGetVar( wp, groupID, "" );
#elif HAVE_FF62535000239393_ROUERT
				char *pt_service_name = websGetVar(wp, service_name, "");
#else

				char *pt_devaddr = websGetVar( wp, devaddr, "" );
#endif

#ifdef HAVE_FF2620220721BP5V
				char *product_id_prokey = websGetVar(wp, product_id, "");
				char *device_id_prokey = websGetVar(wp, device_id, "");
#else
				char *pt_aliyun_sub_prokey = websGetVar(wp, aliyun_sub_prokey, "");
				char *pt_aliyun_sub_pre = websGetVar(wp, aliyun_sub_pre, "");
				char *pt_aliyun_sub_key = websGetVar(wp, aliyun_sub_key, "");
#endif

#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV)
				strcat( wleases, pt_groupID );
				strcat(wleases, ",");
#elif HAVE_FF62535000239393_ROUERT
				strcat(wleases, pt_service_name);
				strcat( wleases, "," );
#else
				strcat( wleases, pt_devaddr );
				strcat(wleases, ",");
#endif

#ifdef HAVE_FF2620220721BP5V
				strcat(wleases, product_id_prokey);
				strcat(wleases, ",");
				strcat(wleases, device_id_prokey);
				strcat(wleases, " ");
#else
				strcat(wleases, pt_aliyun_sub_prokey);
				strcat(wleases, ",");
				strcat(wleases, pt_aliyun_sub_pre);
				strcat(wleases, ",");
				strcat(wleases, pt_aliyun_sub_key);
				strcat(wleases, " ");
#endif
				lastcnt++;
				strcat(cmdtmp1, wleases);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"wleases:%s", wleases);
				memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
			}
			else
			{
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"word:%s", word);
				lastcnt++;
			}
		}
		while(cmd_cnt<wleasenum)
		{
			cmd_cnt++;
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cmd_cnt:%d", cmd_cnt);
			if ((cmd_cnt>down)&&(cmd_cnt<=up))
			{
				i = cmd_cnt-1;
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV)
				char groupID[32] = "";
#elif HAVE_FF62535000239393_ROUERT
				char service_name[64]="";
#else
				char devaddr[32] = "";
#endif

#ifdef HAVE_FF2620220721BP5V
				char product_id[128] = "";
				char device_id[128] = "";
#else
				char aliyun_sub_prokey[128] = "";
				char aliyun_sub_pre[128] = "";
				char aliyun_sub_key[128] = "";
#endif
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV)
				sprintf( groupID, "groupID%d%d", idx, i );
#elif HAVE_FF62535000239393_ROUERT
				sprintf(service_name, "service_name%d%d", idx, i);
#else
				sprintf( devaddr, "devaddr%d%d", idx, i );
#endif
#ifdef HAVE_FF2620220721BP5V
				sprintf(product_id, "product_id%d%d", idx, i);
				sprintf(device_id, "device_id%d%d", idx, i);
#else
				sprintf(aliyun_sub_prokey, "aliyun_sub_prokey%d%d", idx, i);
				sprintf(aliyun_sub_pre, "aliyun_sub_pre%d%d", idx, i);
				sprintf(aliyun_sub_key, "aliyun_sub_key%d%d", idx, i);
#endif
				if (type == CMD_DEL)
				{
					char index[32]="";
					sprintf(index,"idx_subdev_%d", i);
					char *pt_idx = websGetVar(wp, index, "");
					int id = atoi(pt_idx);
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s=%d", index, id);
					if(id == 1)
					{
						continue;
					}
				}
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV)
				char *pt_groupID = websGetVar( wp, groupID, "" );
#elif HAVE_FF62535000239393_ROUERT
				char *pt_service_name = websGetVar(wp, service_name, "");
#else
				char *pt_devaddr = websGetVar( wp, devaddr, "" );
#endif
#ifdef HAVE_FF2620220721BP5V
				char *product_id_prokey = websGetVar(wp, product_id, "");
				char *device_id_prokey = websGetVar(wp, device_id, "");
#else
				char *pt_aliyun_sub_prokey = websGetVar(wp, aliyun_sub_prokey, "");
				char *pt_aliyun_sub_pre = websGetVar(wp, aliyun_sub_pre, "");
				char *pt_aliyun_sub_key = websGetVar(wp, aliyun_sub_key, "");
#endif
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV)
				strcat( wleases, pt_groupID );
                strcat(wleases, ",");
#elif HAVE_FF62535000239393_ROUERT
				strcat(wleases, pt_service_name);
				strcat(wleases, ",");
#else
				strcat( wleases, pt_devaddr );
				strcat( wleases, "," );
#endif
#ifdef HAVE_FF2620220721BP5V
				strcat(wleases, product_id_prokey);
				strcat(wleases, ",");
				strcat(wleases, device_id_prokey);
				strcat(wleases, ",");
#else
				strcat(wleases, pt_aliyun_sub_prokey);
				strcat(wleases, ",");
				strcat(wleases, pt_aliyun_sub_pre);
				strcat(wleases, ",");
				strcat(wleases, pt_aliyun_sub_key);
				strcat(wleases, " ");
#endif
				lastcnt++;
				strcat(cmdtmp1, wleases);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"wleases:%s", wleases);
				memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
			}
			else
			{
				lastcnt++;
			}

		}

		nvram_set(name, cmdtmp1);
		//set_plc_data(name, page_idx, wleases, lastcnt);
		char lastcount[20]="";
		sprintf(lastcount, "%d", lastcnt);
		nvram_set(count,lastcount);
		int totalpage = lastcnt/MAXNUM+(lastcnt%MAXNUM==0?0:1);
		if(lastcnt==0) totalpage = 1;
		if(page_idx+1>totalpage)
		{
			unsigned char page[32]="";
			sprintf(page, "%d", page_idx-1);
			nvram_set("page_idx", page);
		}
	}
	nvram_commit();
	free(wleases);
}



void add_subdev_param(webs_t wp)
{
#ifdef HAVE_FF2620220721BP5V
	add_plc_cmd(wp, "hainay_subdev_cnt", "hainay_subdev_list");
#else
	add_plc_cmd(wp, "aliyun_subdev_cnt", "aliyun_subdev_list");
#endif
}

void save_subdev_param(webs_t wp)
{
	edit_subdev_param(wp, atoi(nvram_safe_get("chn")), CMD_SAVE);
}

void del_subdev_param(webs_t wp)
{
	edit_subdev_param(wp, atoi(nvram_safe_get("chn")), CMD_DEL);
}

#endif
#ifdef HAVE_FF62536000187BD4
void edit_serviceid_param(webs_t wp, int idx, unsigned char type)
{
	char name[64] = "";
	char count[64] = "";

	sprintf(count, "huaweiyun_serviceid_cfg_cnt%d", idx);
	sprintf(name, "huaweiyun_serviceid_cfg_list%d", idx);
	reset_page(count);
	char *wln = nvram_safe_get(count);

	if (wln == NULL || strlen(wln) == 0)
	{
		return;
	}
	int wleasenum = atoi(wln);
	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;
	wleases = (char *)safe_malloc((256 * wleasenum) + 1 + DATA_ID_LEN);
	memset(wleases, 0, (256 * wleasenum) + 1 + DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx"));

	int down = page_idx * MAXNUM;
	int up = (page_idx + 1) * MAXNUM;
	if (up > wleasenum)
		up = wleasenum;
	int cmd_cnt = 0;

	if (wleasenum > 0)
	{
		char cmdtmp[MAXLEN] = "";
		char cmdtmp1[MAXLEN] = "";
		strcpy(cmdtmp, nvram_safe_get(name));
		char word[256] = "";
		char *next, *wordlist = cmdtmp;
		APP_TRACE("[%s](%d)", __func__, __LINE__);
		foreach (word, wordlist, next)
		{
			cmd_cnt++;
			APP_TRACE("[%s](%d)cmd_cnt:%d", __func__, __LINE__, cmd_cnt);
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				i = cmd_cnt - 1;

				char service_id[32] = "";

				char devaddr[128] = "";
				char data_id[128] = "";

				sprintf(service_id, "service_id%d%d", idx, i);
				sprintf(devaddr, "devaddr%d%d", idx, i);
				sprintf(data_id, "data_id%d%d", idx, i);

				if (type == CMD_DEL)
				{
					char index[32] = "";
					sprintf(index, "idx_serviceid_%d", i);
					char *pt_idx = websGetVar(wp, index, "");
					int id = atoi(pt_idx);
					APP_TRACE("%s=%d", index, id);
					if (id == 1)
					{
						continue;
					}
				}

				char *pt_service_id = websGetVar(wp, service_id, "");

				char *pt_devaddr = websGetVar(wp, devaddr, "");
				char *pt_data_id = websGetVar(wp, data_id, "");

				strcat(wleases, pt_service_id);
				strcat(wleases, ",");
				strcat(wleases, pt_devaddr);
				strcat(wleases, ",");
				strcat(wleases, pt_data_id);
				strcat(wleases, " ");
				lastcnt++;
				strcat(cmdtmp1, wleases);
				APP_TRACE("[%s](%d)wleases:%s", __func__, __LINE__, wleases);
				memset(wleases, 0, (140 * wleasenum) + 1 + DATA_ID_LEN);
			}
			else
			{
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				APP_TRACE("[%s](%d)word:%s", __func__, __LINE__, word);
				lastcnt++;
			}
		}
		while (cmd_cnt < wleasenum)
		{
			cmd_cnt++;
			APP_TRACE("[%s](%d)cmd_cnt:%d", __func__, __LINE__, cmd_cnt);
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				i = cmd_cnt - 1;
				APP_TRACE("[%s](%d)", __func__, __LINE__);

				char service_id[32] = "";

				char devaddr[128] = "";
				char data_id[128] = "";

				sprintf(service_id, "service_id%d%d", idx, i);
				sprintf(devaddr, "devaddr%d%d", idx, i);
				sprintf(data_id, "data_id%d%d", idx, i);

				if (type == CMD_DEL)
				{
					char index[32] = "";
					sprintf(index, "idx_serviceid_%d", i);
					char *pt_idx = websGetVar(wp, index, "");
					int id = atoi(pt_idx);
					APP_TRACE("%s=%d", index, id);
					if (id == 1)
					{
						continue;
					}
				}
				char *pt_service_id = websGetVar(wp, service_id, "");

				char *pt_devaddr = websGetVar(wp, devaddr, "");
				char *pt_data_id = websGetVar(wp, data_id, "");

				strcat(wleases, pt_service_id);
				strcat(wleases, ",");
				strcat(wleases, pt_devaddr);
				strcat(wleases, ",");
				strcat(wleases, pt_data_id);
				strcat(wleases, " ");
				lastcnt++;
				strcat(cmdtmp1, wleases);
				APP_TRACE("[%s](%d)wleases:%s", __func__, __LINE__, wleases);
				memset(wleases, 0, (140 * wleasenum) + 1 + DATA_ID_LEN);
			}
			else
			{
				lastcnt++;
			}
		}

		nvram_set(name, cmdtmp1);
		// set_plc_data(name, page_idx, wleases, lastcnt);
		char lastcount[20] = "";
		sprintf(lastcount, "%d", lastcnt);
		nvram_set(count, lastcount);
		int totalpage = lastcnt / MAXNUM + (lastcnt % MAXNUM == 0 ? 0 : 1);
		if (lastcnt == 0)
			totalpage = 1;
		if (page_idx + 1 > totalpage)
		{
			unsigned char page[32] = "";
			sprintf(page, "%d", page_idx - 1);
			nvram_set("page_idx", page);
		}
	}
	nvram_commit();
	free(wleases);
}

void add_serviceid_param(webs_t wp)
{
	add_plc_cmd(wp, "huaweiyun_serviceid_cfg_cnt", "huaweiyun_serviceid_cfg_list");

}

void del_serviceid_param(webs_t wp)
{
	edit_serviceid_param(wp, atoi(nvram_safe_get("chn")), CMD_DEL);
}

void save_serviceid_param(webs_t wp)
{
	edit_serviceid_param(wp, atoi(nvram_safe_get("chn")), CMD_SAVE);
}
#endif
#ifdef HAVE_FF9120200214W6ER
void edit_dev_param(webs_t wp, int idx, unsigned char type)
{
	char name[64] = "";
	char count[64] = "";

	sprintf(count, "dev_para_cnt%d", idx);
	sprintf(name, "dev_para_list%d", idx);
	reset_page(count);
	char *wln = nvram_safe_get(count);

	if (wln == NULL || strlen(wln) == 0)
	{
		return;
	}
	int wleasenum = atoi(wln);
	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;
	wleases = (char *)safe_malloc((256 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (256 * wleasenum) + 1+DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx"));

	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if(up>wleasenum) up = wleasenum;
	int cmd_cnt = 0;
    
	if(wleasenum > 0)
	{
		char cmdtmp[MAXLEN]="";
		char cmdtmp1[MAXLEN]="";
		strcpy(cmdtmp, nvram_safe_get(name));
		char word[256]="";
		char *next, *wordlist=cmdtmp;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		foreach(word, wordlist, next)
		{
			cmd_cnt++;
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cmd_cnt:%d", cmd_cnt);
			if ((cmd_cnt>down)&&(cmd_cnt<=up))
			{
				i = cmd_cnt - 1;

				char devaddr[32] = "";

				char dev_pid[128] = "";
				char dev_seq[128] = "";
				char dev_gid[128] = "";
				char dev_eid[128] = "";
				char dev_ismanualenter[128] = "";
				sprintf(devaddr, "devaddr%d%d", idx, i);
				sprintf(dev_pid, "dev_pid%d%d", idx, i);
				sprintf(dev_seq, "dev_seq%d%d", idx, i);
				sprintf(dev_gid, "dev_gid%d%d", idx, i);
				sprintf(dev_eid, "dev_eid%d%d", idx, i);
				sprintf(dev_ismanualenter, "dev_ismanualenter%d%d", idx, i);
				if (type == CMD_DEL)
				{
					char index[32] = "";
					sprintf(index, "idx_devpara_%d", i);
					char *pt_idx = websGetVar(wp, index, "");
					int id = atoi(pt_idx);
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s=%d", index, id);
					if(id == 1)
					{
						continue;
					}
				}

				char *pt_devaddr = websGetVar(wp, devaddr, "");

				char *pt_dev_pid = websGetVar(wp, dev_pid, "");
				char *pt_dev_seq = websGetVar(wp, dev_seq, "");
				char *pt_dev_gid = websGetVar(wp, dev_gid, "");
				char *pt_dev_eid = websGetVar(wp, dev_eid, "");
				char *pt_dev_ismanualenter= websGetVar(wp, dev_ismanualenter, "");

				strcat(wleases, pt_devaddr);
				strcat(wleases, ",");

				strcat(wleases, pt_dev_pid);
				strcat(wleases, ",");
				strcat(wleases, pt_dev_seq);
				strcat(wleases, ",");
				strcat(wleases, pt_dev_gid);
				strcat(wleases, ",");
				strcat(wleases, pt_dev_eid);
				strcat(wleases, ",");
				strcat(wleases, pt_dev_ismanualenter);
				strcat(wleases, " ");
				lastcnt++;
				strcat(cmdtmp1, wleases);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"wleases:%s", wleases);
				memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
			}
			else
			{
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"word:%s", word);
				lastcnt++;
			}
		}
		while(cmd_cnt<wleasenum)
		{
			cmd_cnt++;
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cmd_cnt:%d", cmd_cnt);
			if ((cmd_cnt>down)&&(cmd_cnt<=up))
			{
				i = cmd_cnt-1;

				char devaddr[32] = "";

				char dev_pid[128] = "";
				char dev_seq[128] = "";
				char dev_gid[128] = "";
				char dev_eid[128] = "";
				char dev_ismanualenter[128] = "";
				sprintf(devaddr, "devaddr%d%d", idx, i);
				sprintf(dev_pid, "dev_pid%d%d", idx, i);
				sprintf(dev_seq, "dev_seq%d%d", idx, i);
				sprintf(dev_gid, "dev_gid%d%d", idx, i);
				sprintf(dev_eid, "dev_eid%d%d", idx, i);
				sprintf(dev_ismanualenter, "dev_ismanualenter%d%d", idx, i);
				if (type == CMD_DEL)
				{
					char index[32] = "";
					sprintf(index, "idx_devpara_%d", i);
					char *pt_idx = websGetVar(wp, index, "");
					int id = atoi(pt_idx);
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s=%d", index, id);
					if(id == 1)
					{
						continue;
					}
				}
				char *pt_devaddr = websGetVar(wp, devaddr, "");

				char *pt_dev_pid = websGetVar(wp, dev_pid, "");
				char *pt_dev_seq = websGetVar(wp, dev_seq, "");
				char *pt_dev_gid = websGetVar(wp, dev_gid, "");
				char *pt_dev_eid = websGetVar(wp, dev_eid, "");
				char *pt_dev_ismanualenter= websGetVar(wp, dev_ismanualenter, "");
				strcat(wleases, pt_devaddr);
				strcat(wleases, ",");

				strcat(wleases, pt_dev_pid);
				strcat(wleases, ",");
				strcat(wleases, pt_dev_seq);
				strcat(wleases, ",");
				strcat(wleases, pt_dev_gid);
				strcat(wleases, ",");
				strcat(wleases, pt_dev_eid);
				strcat(wleases, ",");
				strcat(wleases, pt_dev_ismanualenter);
				strcat(wleases, " ");
				lastcnt++;
				strcat(cmdtmp1, wleases);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"wleases:%s", wleases);
				memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
			}
			else
			{
				lastcnt++;
			}

		}

		nvram_set(name, cmdtmp1);
		//set_plc_data(name, page_idx, wleases, lastcnt);
		char lastcount[20]="";
		sprintf(lastcount, "%d", lastcnt);
		nvram_set(count,lastcount);
		int totalpage = lastcnt/MAXNUM+(lastcnt%MAXNUM==0?0:1);
		if(lastcnt==0) totalpage = 1;
		if(page_idx+1>totalpage)
		{
			unsigned char page[32]="";
			sprintf(page, "%d", page_idx-1);
			nvram_set("page_idx", page);
		}
	}
	nvram_commit();
	free(wleases);
}

void add_dev_param(webs_t wp)
{
	add_plc_cmd(wp, "dev_para_cnt", "dev_para_list");
}

void del_dev_param(webs_t wp)
{
	edit_dev_param(wp, atoi(nvram_safe_get("chn")), CMD_DEL);
}

void save_dev_param(webs_t wp)
{
	edit_dev_param(wp, atoi(nvram_safe_get("chn")), CMD_SAVE);
}
#endif

#ifdef HAVE_FF6251100140476E
void add_custom_cmd(webs_t wp, char *cnt, char *cmd)
{
	char word[256]="";
	char *next, *wordlist;
	int count = 0;

	char name[64]="";
	char num[64]="";
	sprintf(num, "%s", cnt);
	sprintf(name, "%s", cmd);
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) 
	{
		wordlist = nvram_safe_get(name);
		foreach(word, wordlist, next) 
		{
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	nvram_commit();
	return;		
}

void add_custom_param(webs_t wp)
{
	add_custom_cmd(wp, "custom_cnt", "custom_list");
}
void save_custom_param(webs_t wp)
{
	char name[64]= "custom_list";
	char count[64]= "custom_cnt";
	
	char *wln = nvram_safe_get(count);
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1);
	memset(wleases, 0, (140 * wleasenum) + 1);
	
	if(wleasenum > 0)
	{
		for (i = 0; i < wleasenum; i++) 
		{
			char fieldname[64]="";
			char fieldcontent[64]="";
				
			sprintf(fieldname, "fieldname%d", i);
			sprintf(fieldcontent, "fieldcontent%d", i);
			
			char *pt_fieldname = websGetVar(wp, fieldname, "");
			char *pt_fieldcontent = websGetVar(wp, fieldcontent, "");

			strcat(wleases, pt_fieldname);
			strcat(wleases, ",");
			strcat(wleases, pt_fieldcontent);
		
			strcat(wleases, " ");
		}
		nvram_set(name, wleases);
	}
	nvram_commit();
	free(wleases);
}
void del_custom_param(webs_t wp)
{
	char word[256]="";
	int realcount = 0;
	char *next, *wordlist, *newwordlist;
	char *val = websGetVar(wp, "del_value", NULL);

	char data_ctrl[64] = "custom_list";
	char data_ctrl_count[64] = "custom_cnt";
	
	if (val == NULL)
		return;
	int todel = atoi(val);

	wordlist = nvram_safe_get(data_ctrl);
	newwordlist = (char *)safe_malloc(strlen(wordlist)+1);
	memset(newwordlist, 0, strlen(wordlist)+1);
	memset(word, 0, 256);
	int count = 0;

	foreach(word, wordlist, next) 
	{
		if (count != todel) 
		{
			strcat(newwordlist, word);
			strcat(newwordlist, " ");
		}
		count++;
	}

	char var[32];
	realcount = atoi(nvram_safe_get(data_ctrl_count)) - 1;
	sprintf(var, "%d", realcount);
	nvram_set(data_ctrl_count, var);
	nvram_set(data_ctrl, newwordlist);
	nvram_commit();
	free(newwordlist);
	return;
}

#endif

#ifdef HAVE_FF052023111658JO
int save_snmp_param(webs_t wp, char *wleases, char *cmdtmp1, int cmd_cnt, int wleasenum, int *lastcnt, unsigned char type)
{
	int i = cmd_cnt - 1;
	char oid[128] = "", ro_unity[64]="", rw_unity[64]="", rw_unity2[64]="";
	char devaddr[32] = "";
	char portid[64] = "";
	sprintf(oid, "snmp_oid%d", i);
	sprintf(ro_unity, "snmp_ro_unity%d", i);
	sprintf(rw_unity, "snmp_rw_unity%d", i);
	sprintf(rw_unity2, "snmp_rw%d", i);
	sprintf(devaddr, "snmp_staaddr%d", i);
	sprintf(portid, "snmp_portid%d", i);

	if (type == CMD_DEL)
	{
		char index[32] = "";

		sprintf(index, "idx_snmp_%d", i);

		char *pt_idx = websGetVar(wp, index, "");
		int id = atoi(pt_idx);
		if (id == 1)
		{
			return 1;
		}
	}

	char *pt_oid = websGetVar(wp, oid, "");
	char *pt_ro_unity = websGetVar(wp, ro_unity, "");
	char *pt_rw_unity = websGetVar(wp, rw_unity, "");
	char *pt_rw_unity2 = websGetVar(wp, rw_unity2, "");
	char *pt_staaddr = websGetVar(wp, devaddr, "");
	char *pt_pid = websGetVar(wp, portid, "");

	strcat(wleases, pt_staaddr);
	strcat(wleases, ",");
	
	strcat(wleases, pt_oid);
	strcat(wleases, ",");

	strcat(wleases, pt_ro_unity);
	strcat(wleases, ",");

	strcat(wleases, pt_rw_unity);
	strcat(wleases, ",");

	strcat(wleases, pt_pid);
	strcat(wleases, ",");

	strcat(wleases, pt_rw_unity2);
	strcat(wleases, " ");
	
	(*lastcnt)++;
	strcat(cmdtmp1, wleases);
	memset(wleases, 0, (140 * wleasenum) + 1 + DATA_ID_LEN);

	return 0;
}

void edit_snmp_cmd(webs_t wp, unsigned char type)
{
	char name[64] = "";
	char count[64] = "";

	char *chn = websGetVar(wp, "chn", "");

	sprintf(count, "snmp_cnt%s", chn);
	sprintf(name, "snmp_cmd%s", chn);
	reset_page(count);
	char *wln = nvram_safe_get(count);

	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1 + DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1 + DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx"));

	int down = page_idx * MAXNUM;
	int up = (page_idx + 1) * MAXNUM;
	if (up > wleasenum)
		up = wleasenum;
	int cmd_cnt = 0;

	if (wleasenum > 0)
	{
		char cmdtmp[MAXLEN] = "";
		char cmdtmp1[MAXLEN] = "";
		strcpy(cmdtmp, nvram_safe_get(name));
		char word[256] = "";
		char *next, *wordlist = cmdtmp;
		foreach (word, wordlist, next)
		{
			cmd_cnt++;
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				save_snmp_param(wp, wleases, cmdtmp1, cmd_cnt, wleasenum, &lastcnt, type);
			}
			else
			{
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				lastcnt++;
			}
		}

		while (cmd_cnt < wleasenum)
		{
			cmd_cnt++;
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				save_snmp_param(wp, wleases, cmdtmp1, cmd_cnt, wleasenum, &lastcnt, type);
			}
			else
			{
				strcat(cmdtmp1, ",,,, ");
				lastcnt++;
			}
		}
		APP_TRACE("[%s](%d)", __func__, __LINE__);
		nvram_set(name, cmdtmp1);
		// set_plc_data(name, page_idx, wleases, lastcnt);
		if (type == CMD_DEL)
		{
			char lastcount[20] = "";
			sprintf(lastcount, "%d", lastcnt);
			nvram_set(count, lastcount);
			int totalpage = lastcnt / MAXNUM + (lastcnt % MAXNUM == 0 ? 0 : 1);
			if (lastcnt == 0)
				totalpage = 1;
			if (page_idx + 1 > totalpage)
			{
				unsigned char page[32] = "";
				sprintf(page, "%d", page_idx - 1);
				nvram_set("page_idx", page);
			}
		}
	}
	nvram_commit();
	free(wleases);
}
#endif

int opc_ua_have_special_char(char *buf)
{
	int l = strlen(buf);
	int i = 0;
	
	while(i<l) {
		if(buf[i]==',') {
			buf[i]='!';
			//return 1;
		}
		if(buf[i]==' ') {
			buf[i]='&';
			//return 1;
		}
		i++;
	}

	return 0;
}

int save_opcua_param(webs_t wp, char *wleases, char *cmdtmp1, int cmd_cnt, int wleasenum, int *lastcnt, unsigned char type)
{
	int i = cmd_cnt - 1;
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	char groupID[32] = "";
#elif HAVE_FF62535000239393_ROUERT
	char service_name[64]="";
#elif HAVE_FF625310004168A1_AKS
	char deviceID[64]="";
#endif
	char devaddr[32] = "";
	char IdentfierType[32] = "";
	char NsIndex[32] = "";
	char datatype[32] = "";
	char Identfier[256] = "";
	char portid[256] = "";
	char nodeclass[24] = "";
#ifdef HAVE_FF59202101221IBC
	char unit[24] = "";
	sprintf(unit, "unit%d", i);
#endif
#ifdef HAVE_FF9020230208426O
	char	threshold[64] = "";
	char	threshold_condition[64] = "";
	char	eventyp[32] = "";
#endif
#ifdef HAVE_FF62544000359005
	char	eqpId[128] = "";
#endif

#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	sprintf( groupID, "opcua_groupID%d", i );
#elif HAVE_FF62535000239393_ROUERT
	sprintf(service_name, "opcua_service_name%d", i);
#elif HAVE_FF625310004168A1_AKS
	sprintf(deviceID, "opcua_deviceID%d", i);
#endif
	sprintf(devaddr, "opcua_staaddr%d", i);
	sprintf(datatype, "plc_datatype%d", i);
	sprintf(NsIndex, "opcua_ns%d",i);
	sprintf(IdentfierType, "opcua_idt%d",i);
	sprintf(Identfier, "opcua_id%d",i);
	sprintf(nodeclass, "opcua_node%d", i);
	sprintf(portid, "opcua_portid%d", i);
#ifdef HAVE_FF9020230208426O
	sprintf( threshold, "threshold%d", i );
	sprintf( threshold_condition, "threshold_condition%d", i );
	sprintf( eventyp, "opcua_eventyp%d", i );
#endif
#ifdef HAVE_FF62544000359005
	sprintf( eqpId, "eqpId%d", i );
#endif

	if(type==CMD_DEL) {

		char index[32]="";

		sprintf(index,"idx_opcua_%d", i);
		
		char *pt_idx = websGetVar(wp, index, "");
		int id = atoi(pt_idx);
		if(id == 1) {
			return 1;
		}
	}

#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	char *pt_groupID = websGetVar( wp, groupID, "" );
#elif HAVE_FF62535000239393_ROUERT
	char *pt_service_name = websGetVar(wp, service_name, "");
#elif HAVE_FF625310004168A1_AKS
	char *pt_deviceID = websGetVar(wp, deviceID, "");
#endif
#ifdef HAVE_FF59202101221IBC
	char *pt_unit = websGetVar(wp, unit, "");
#endif
	char	*pt_staaddr		= websGetVar( wp, devaddr, "" );
	char	*pt_datatype		= websGetVar( wp, datatype, "" );
	char	*pt_NsIndex		= websGetVar( wp, NsIndex, "" );
	char	*pt_IdentfierType	= websGetVar( wp, IdentfierType, "" );
	char	*pt_Identfier		= websGetVar( wp, Identfier, "" );
	/*char *pt_nodeclass = websGetVar(wp, nodeclass, ""); */
	char	*pt_pid		= websGetVar( wp, portid, "" );
#ifdef HAVE_FF9020230208426O
	char	*pt_threshold	= websGetVar( wp, threshold, "" );
	char	*pt_threshold_condition	= websGetVar( wp, threshold_condition, "" );
	char	*pt_eventyp	= websGetVar( wp, eventyp, "" );
#endif
#ifdef HAVE_FF62544000359005
	char	*pt_eqpId		= websGetVar( wp, eqpId, "" );
#endif
	char tmpid[256]="";
	strcpy(tmpid, pt_Identfier);
	opc_ua_have_special_char(tmpid);

	if(have_spaces(tmpid)) {
		return 1;
	}
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	strcat( wleases, pt_groupID );
	strcat(wleases, ",");
#elif HAVE_FF62535000239393_ROUERT
	strcat(wleases, pt_service_name);
	strcat(wleases, ",");
#elif HAVE_FF625310004168A1_AKS
	strcat(wleases, pt_deviceID);
	strcat(wleases, ",");
#endif
	strcat(wleases, pt_staaddr);
	strcat(wleases, ",");
	strcat(wleases, pt_datatype);
	strcat(wleases, ",");
	strcat(wleases, pt_NsIndex);
	strcat(wleases, ",");
	strcat(wleases, pt_IdentfierType);
	strcat(wleases, ",");

	strcat(wleases, tmpid);
	//strcat(wleases, ",");
	//strcat(wleases, pt_nodeclass);
	sprintf(tmpid, pt_pid);
	opc_ua_have_special_char(tmpid);
	strcat(wleases, ",");
	strcat(wleases, tmpid);
#ifdef HAVE_FF9020230208426O
	strcat( wleases, "," );
	strcat( wleases, pt_threshold );
	strcat( wleases, "," );
	strcat( wleases, pt_threshold_condition );
	strcat( wleases, "," );
	strcat( wleases, pt_eventyp );
#endif
#ifdef HAVE_FF62544000359005
	strcat( wleases, "," );
	strcat( wleases, pt_eqpId );
#endif
#ifdef HAVE_FF59202101221IBC
	strcat(wleases, ",");
	strcat(wleases, pt_unit);
#endif
#ifdef HAVE_COEF_FF62533000163F5A
	add_elm(wp, wleases,  i, "opcua_coef");
#endif
#ifdef HAVE_LK
	add_elm(wp, wleases,i,"opcua_enb");
#endif
#if defined(HAVE_FF2620201009IRML) || defined(HAVE_FF9920230928Z1M9)
	add_elm(wp, wleases, i, "opcua_devicename");
#endif
#ifdef HAVE_SMTGW_ITERATION
	//add_elm(wp, wleases, i, "pubtopic");
	save_custom_elm(wp, wleases, i);
#endif
	strcat(wleases, " ");
	(*lastcnt)++;
	strcat(cmdtmp1, wleases);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);

	return 0;
}

void edit_opcua_cmd(webs_t wp, unsigned char type)
{
	char name[64]="";
	char count[64]="";

	char *chn = websGetVar(wp, "chn", "");
	
	sprintf(count,"opcua_cnt%s",chn);
	sprintf(name,"opcua_cmd%s",chn);
	reset_page(count);
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx"));
	
	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if(up>wleasenum) up = wleasenum;
	int cmd_cnt = 0;

	
	if(wleasenum > 0)
	{
		char cmdtmp[MAXLEN]="";
		char cmdtmp1[MAXLEN]="";
		strcpy(cmdtmp, nvram_safe_get(name));
		char word[256]="";
		char *next, *wordlist=cmdtmp;
		foreach(word, wordlist, next) {
			cmd_cnt++;
			if ((cmd_cnt>down)&&(cmd_cnt<=up)) {
				save_opcua_param( wp, wleases, cmdtmp1,  cmd_cnt,  wleasenum, &lastcnt, type);
			}
			else {
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				lastcnt++;
			}
		}

		while (cmd_cnt < wleasenum)
		{
			cmd_cnt++;
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				save_opcua_param(wp, wleases, cmdtmp1, cmd_cnt, wleasenum, &lastcnt, type);
			}
			else
			{
#ifdef HAVE_FF59202101221IBC
				strcat(cmdtmp1, ",0,0,,1,1,,,,, ");
#else
				strcat(cmdtmp1, ",0,0,,1,1,,,, ");
#endif
				lastcnt++;
			}
		}
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		nvram_set(name, cmdtmp1);
		//set_plc_data(name, page_idx, wleases, lastcnt);
		if(type==CMD_DEL) {
			char lastcount[20]="";
			sprintf(lastcount, "%d", lastcnt);
			nvram_set(count,lastcount);
			int totalpage = lastcnt/MAXNUM+(lastcnt%MAXNUM==0?0:1);
			if(lastcnt==0) totalpage = 1;
			if(page_idx+1>totalpage) {
				unsigned char page[32]="";
				sprintf(page, "%d", page_idx-1);
				nvram_set("page_idx", page);
			}
		}
	}
	nvram_commit();
	free(wleases);
}

void get_plc_addrtype(char *plc_addrtype, int i)
{
	unsigned char devtype[32]="";
	unsigned char devtype_val[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	strcpy(devtype_val, nvram_safe_get(devtype));
	
	if(SIEMENS_PLC_Type_Match(devtype_val)) {
		sprintf(plc_addrtype, "s7_300_addrtype%d", i);
	}else if(SIEMENS_PLC_S7200_PPI_Match(devtype_val)) {
		sprintf(plc_addrtype, "addrtype%d", i);
	}else if(MITSUBSHI_PLC_Type_Match(devtype_val)) {
		sprintf(plc_addrtype, "fx1s_addrtype%d", i);
	}else if(LS_XGB_CNET_plc_match(devtype_val)) {
		sprintf(plc_addrtype, "ls_addrtype%d", i);
	}else {
		sprintf(plc_addrtype, "tm200_addrtype%d", i);
	}
}

void add_plc_cmds(webs_t wp)
{
	char name[64]="";
	char count[64]="";
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));

	get_plc_nvram_cfg(name, count);
	
	if(nvram_match_int(devtype, PLC_OPC_UA)) {
		add_plc_cmd(wp, "opcua_cnt", "opcua_cmd");
	}
	#ifdef HAVE_FF052023111658JO
	else if (nvram_match_int(devtype, PLC_SNMP))
	{
		add_plc_cmd(wp, "snmp_cnt", "snmp_cmd");
	}
	#endif
	else
	{
		add_plc_cmd(wp, count, name);
	}
}

void add_plc_mut_cmds(webs_t wp)
{
	char name[64]="";
	char count[64]="";
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));

	get_plc_nvram_cfg(name, count);
	
	if(nvram_match_int(devtype,PLC_OPC_UA)) 
	{
		add_plc_mut(wp, "plc", count, name);
	}
	else
	{
		add_plc_mut(wp, "plc", count, name);
	}
}

int save_plc_param(webs_t wp, char *wleases, char *cmdtmp1, int cmd_cnt, int wleasenum, int *lastcnt, unsigned char type, char *word)
{
	int i = cmd_cnt-1;
	int skipcnt = 7;
	char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	unsigned char devtype_val[32]="";
	strcpy(devtype_val, nvram_safe_get(devtype));
	int SIEMENS = 0;
	if(SIEMENS_PLC_Type_Match(devtype_val)) {
		SIEMENS = 1;
		skipcnt = 8;
	}
	
	char devaddr[32]="";
	char rgstaddr[32]="";
	char addrtype[32]="";
	char datatype[32]="";
	char rdwr[32]="";
	char portid[32]="";
	char datanum[32]="";
	char addridx[32]="";
#ifdef HAVE_FF6251100081521B
	char devname[64]="";
	char sysid[64]="";
#elif HAVE_FF62536000162198_2
	char gwSn[64]="";
	char limit[32]="";
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	char groupID[32] = "";
#elif HAVE_FF62535000239393_ROUERT
	char service_name[64]="";
#elif HAVE_FF625310004168A1_AKS
	char deviceID[64]="";
#endif
#ifdef HAVE_FF9020230208426O
	char	threshold[64] = "";
	char	threshold_condition[64] = "";
	char	eventyp[32] = "";
#endif
#ifdef HAVE_FF62544000359005
	char	eqpId[128] = "";
#endif
<<<<<<< HEAD
=======
#ifdef	HAVE_FF62543000101CEC_F3x26Q
	char	write_cycle[64] = "";
#endif
#ifdef HAVE_FF59202101221IBC
	char unit[64] = "";
	sprintf(unit, "unit%d", i);
#endif
#ifdef HAVE_FF3620220217P3WK
	char bind_topic[32] = "";
	char change_type[32] = "";
	char change_value[32] = "";
	sprintf(bind_topic, "bind_topic%s%d",nvram_safe_get("chn"),i);
	sprintf(change_type, "change_type%s%d",nvram_safe_get("chn"),i);
	sprintf(change_value, "change_value%s%d",nvram_safe_get("chn"),i);
#endif
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
#ifdef HAVE_FF6251100081521B
	sprintf( devname, "plc_staname%d", i );
	sprintf( sysid, "plc_sysid%d", i );
#elif HAVE_FF62536000162198_2
	sprintf( gwSn, "plc_gwSn%d", i );
	sprintf( limit, "plc_limit%d", i );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	sprintf( groupID, "plc_groupID%d", i );
#elif HAVE_FF62535000239393_ROUERT
	sprintf(service_name, "plc_service_name%d", i);
#elif HAVE_FF625310004168A1_AKS
	sprintf(deviceID, "plc_deviceID%d", i);
#endif
	sprintf( devaddr, "plc_staaddr%d", i );
	sprintf( datatype, "plc_datatype%d", i );
	get_plc_addrtype( addrtype, i );
	if ( SIEMENS )
	{
		sprintf( addridx, "plc_addridx%d", i );
	}
	sprintf( rgstaddr, "plc_addr%d", i );
	sprintf( rdwr, "plc_rdwrtype%d", i );
	sprintf( portid, "plc_portid%d", i );
	sprintf( datanum, "plc_datanum%d", i );
#ifdef HAVE_FF9020230208426O
	sprintf( threshold, "threshold%d", i );
	sprintf( threshold_condition, "threshold_condition%d", i );
	sprintf( eventyp, "plc_eventyp%d", i );
#endif
#ifdef HAVE_FF62544000359005
	sprintf( eqpId, "eqpId%d", i );
#endif
	if(type==CMD_DEL) {

		char index[32]="";

		sprintf(index,"idx_plc_%d", i);
		
		char *pt_idx = websGetVar(wp, index, "");
		int id = atoi(pt_idx);
		if(id == 1) {
			return 1;
		}
	}
#ifdef HAVE_FF6251100081521B
	char *pt_staname = websGetVar(wp, devname, "");
	char *pt_sysid = websGetVar(wp, sysid, "");
#elif HAVE_FF62536000162198_2
	char *pt_gwSn = websGetVar(wp, gwSn, "");
	char *pt_limit = websGetVar(wp, limit, "");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	char 	*pt_groupID = websGetVar( wp, groupID, "" );
#elif HAVE_FF62535000239393_ROUERT
	char *pt_service_name = websGetVar(wp, service_name, "");
#elif HAVE_FF625310004168A1_AKS
	char *pt_deviceID = websGetVar(wp, deviceID, "");
#endif
#ifdef HAVE_FF59202101221IBC
	char *pt_unit = websGetVar(wp, unit, "");
#endif
#ifdef HAVE_FF3620220217P3WK
	char *pt_bind_topic = websGetVar(wp, bind_topic, "");
	char *pt_change_type = websGetVar(wp, change_type, "");
	char *pt_change_value = websGetVar(wp, change_value, "");
#endif
	char	*pt_addridx;
	char	*pt_staaddr	= websGetVar( wp, devaddr, "" );
	char	*pt_datatype	= websGetVar( wp, datatype, "" );
	char	*pt_addrtype	= websGetVar( wp, addrtype, "" );
	char	*pt_rgstaddr	= websGetVar( wp, rgstaddr, "" );
	char	*pt_rdwr	= websGetVar( wp, rdwr, "" );
	char	*pt_datanum	= websGetVar( wp, datanum, "" );
	char	*pt_pid		= websGetVar( wp, portid, "" );
#ifdef HAVE_FF9020230208426O
	char	*pt_threshold	= websGetVar( wp, threshold, "" );
	char	*pt_threshold_condition	= websGetVar( wp, threshold_condition, "" );
	char	*pt_eventyp 	= websGetVar( wp, eventyp, "" );
#endif
#ifdef HAVE_FF62544000359005
	char	*pt_eqpId		= websGetVar( wp, eqpId, "" );
#endif
	if(SIEMENS) {
		pt_addridx = websGetVar(wp, addridx, "");
	}

	if(have_spaces(pt_pid)) {
		opc_ua_have_special_char(pt_pid);
	}
#ifdef HAVE_FF6251100081521B
	strcat(wleases, pt_staname);
	strcat(wleases, ",");
	strcat(wleases, pt_sysid);
	strcat(wleases, ",");
#elif HAVE_FF62536000162198_2
	strcat( wleases, pt_gwSn );
	strcat( wleases, "," );
	strcat( wleases, pt_limit );
	strcat( wleases, "," );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
	strcat( wleases, pt_groupID );
	strcat(wleases, ",");
#elif HAVE_FF62535000239393_ROUERT
	strcat(wleases, pt_service_name);
	strcat(wleases, ",");
#elif HAVE_FF625310004168A1_AKS
	strcat(wleases, pt_deviceID);
	strcat(wleases, ",");
#endif
	strcat(wleases, pt_staaddr);
	strcat(wleases, ",");
	strcat(wleases, pt_datatype);
	strcat(wleases, ",");
	strcat(wleases, pt_addrtype);
	strcat(wleases, ",");
	if(SIEMENS) {
		strcat(wleases, pt_addridx);
		strcat(wleases, ",");
	}
	strcat(wleases, pt_rgstaddr);
	strcat(wleases, ",");
	strcat(wleases, pt_rdwr);
	strcat(wleases, ",");
	strcat(wleases, pt_datanum);
	strcat(wleases, ",");
	strcat(wleases, pt_pid);
#ifdef HAVE_FF3620220217P3WK
	strcat(wleases, ",");
	strcat(wleases, pt_bind_topic);
	strcat(wleases, ",");
	strcat(wleases, pt_change_type);
	strcat(wleases, ",");
	strcat(wleases, pt_change_value);
#endif
#ifdef HAVE_FF59202101221IBC
	strcat(wleases, ",");
	strcat(wleases, pt_unit);
#endif
#ifdef HAVE_FF62544000694C6D
	char IEDName[32]="";
	sprintf(IEDName, "plcIEDName%d%d", atoi(nvram_safe_get("chn")), i);
	char *pt_IEDName = websGetVar(wp, IEDName, "");
	strcat(wleases, ",");
	strcat(wleases, pt_IEDName);

	char CKType[32]="";
	sprintf(CKType, "plcCKType%d%d", atoi(nvram_safe_get("chn")), i);
	char *pt_CKType = websGetVar(wp, CKType, "");
	strcat(wleases, ",");
	strcat(wleases, pt_CKType);

#endif
#ifdef HAVE_FF9020230208426O
	strcat( wleases, "," );
	strcat( wleases, pt_threshold );
	strcat( wleases, "," );
	strcat( wleases, pt_threshold_condition );
	strcat( wleases, "," );
	strcat( wleases, pt_eventyp );
#endif
#ifdef HAVE_FF62544000359005
	strcat( wleases, "," );
	strcat( wleases, pt_eqpId );
#endif
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE)||defined(HAVE_ROUERT_FF78500000043BF6)
	add_elm(wp, wleases,  i, "plc_coef");
#endif
#ifdef HAVE_LK
	add_elm(wp, wleases,i,"plc_enb");
#endif
#if defined(HAVE_FF2620201009IRML) || defined(HAVE_FF9920230928Z1M9)
	add_elm(wp, wleases, i, "plc_devicename");
#endif
#ifdef HAVE_FF722022052403YI
    	add_elm(wp, wleases,  i, "plc_mt");
	add_elm(wp, wleases,  i, "plc_mi");
#endif
#ifdef HAVE_FF62533000172974
	add_elm(wp, wleases,  i, "plc_od");
#endif
#ifdef HAVE_FF3820230308VGNK
	add_elm(wp, wleases,  i, "plc_group");
#endif
#ifdef HAVE_SMTGW_ITERATION
	//add_elm(wp, wleases, i, "pubtopic");
	save_custom_elm(wp, wleases, i);
#endif
	add_edge_calc_attribute(wleases, word, skipcnt);
	strcat(wleases, " ");
	(*lastcnt)++;
	strcat(cmdtmp1, wleases);
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"wleases:%s", wleases);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
	return 0;
}

void edit_plc_cmd(webs_t wp, unsigned char type)
{
#ifdef HAVE_FF62564000194A7B
	FF62564000194A7B_edit_plc_cmd(wp,  type);
	return;
#endif
	char name[64]="";
	char count[64]="";
	unsigned char devtype[32]="";

	char *chn = websGetVar(wp, "chn", "");

	int SIEMENS=0, MITSUBSHI=0, LS_XGB_CNET=0;

	sprintf(devtype, "devtyp%s", chn);
	unsigned char devtype_val[32]="";
	strcpy(devtype_val, nvram_safe_get(devtype));
	
	if(SIEMENS_PLC_Type_Match(devtype_val)) {
		sprintf(count, "s7_300_cmd_cnt%s", chn);
		sprintf(name, "s7_300_cmd%s", chn);
		SIEMENS = 1;
	}else if(SIEMENS_PLC_S7200_PPI_Match(devtype_val)) {
		sprintf(count, "s7_200_cmd_cnt%s", chn);
		sprintf(name, "s7_200_cmd%s", chn);
		
	}
	else if(MITSUBSHI_PLC_Type_Match(devtype_val)) {
		sprintf(count, "fx1s_cmd_cnt%s", chn);
		sprintf(name, "fx1s_cmd%s", chn);
		MITSUBSHI =1;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	}
	else if(LS_XGB_CNET_plc_match(devtype_val)) {
		sprintf(count, "ls_cmd_cnt%s", chn);
		sprintf(name, "ls_cmd%s", chn);
		LS_XGB_CNET = 1;
	}
	else {
		sprintf(count, "tm200_cnt%s", chn);
		sprintf(name, "tm200_cmd%s", chn);
		
	}

	reset_page(count);
	char *wln = nvram_safe_get(count);
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;

	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	wleases = (char *)safe_malloc((140 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx"));
	
	int down = page_idx*MAXNUM;
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"down:%d, page_idx:%d", down, page_idx);
	int up = (page_idx+1)*MAXNUM;
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"up:%d", up);
	if(up>wleasenum) up = wleasenum;
	int cmd_cnt = 0;
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"wleasenum:%d, up:%d", wleasenum, up);
	if(wleasenum > 0)
	{
		char cmdtmp[MAXLEN]="";
		char cmdtmp1[MAXLEN]="";

		data_get(name, cmdtmp,sizeof(cmdtmp));
		char word[256]="";
		char *next, *wordlist=cmdtmp;
		foreach(word, wordlist, next) {
			
			cmd_cnt++;
			if ((cmd_cnt>down)&&(cmd_cnt<=up)) {
				save_plc_param(wp, wleases, cmdtmp1, cmd_cnt, wleasenum, &lastcnt, type,word);
			}
			else {
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"word:%s", word);
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				lastcnt++;
			}
		}

		while (cmd_cnt < wleasenum)
		{
			cmd_cnt++;
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				save_plc_param(wp, wleases, cmdtmp1, cmd_cnt, wleasenum, &lastcnt, type, NULL);
			}
			else
			{
#ifdef HAVE_FF59202101221IBC
				strcat(cmdtmp1, ",0,0,,1,1,,,,, ");
#elif HAVE_FF3620220217P3WK
				strcat(cmdtmp1, ",0,0,,1,1,,,,,,, ");
#else
				strcat(cmdtmp1, ",0,0,,1,1,,,, ");
#endif
					//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cmdtmp1:%s", cmdtmp1);
					lastcnt++;
				}
				
		}

		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nvram set %s", name);

		data_set(name, cmdtmp1);
		//set_plc_data(name, page_idx, wleases, lastcnt);
		if(type==CMD_DEL) {
			char lastcount[20]="";
			sprintf(lastcount, "%d", lastcnt);
			nvram_set(count,lastcount);
			int totalpage = lastcnt/MAXNUM+(lastcnt%MAXNUM==0?0:1);
			if(lastcnt==0) totalpage = 1;
			if(page_idx+1>totalpage) {
				unsigned char page[32]="";
				sprintf(page, "%d", page_idx-1);
				nvram_set("page_idx", page);
			}
		}
	}
	nvram_commit();
	free(wleases);
}


void save_plc_cmd(webs_t wp)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	if (nvram_match_int(devtype, PLC_OPC_UA))
	{
		edit_opcua_cmd(wp, CMD_SAVE);
	}
	#ifdef HAVE_FF052023111658JO
	else if (nvram_match_int(devtype, PLC_SNMP))
	{
		edit_snmp_cmd(wp, CMD_SAVE);
	}
	#endif
	else
	{
		edit_plc_cmd(wp, CMD_SAVE);
	}
	nvram_commit();
}

void del_plc_cmd(webs_t wp)
{
	//edit_tm200_cmd(wp, CMD_DEL);
	unsigned char devtype[32] = "";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	if (nvram_match_int(devtype, PLC_OPC_UA))
	{
		edit_opcua_cmd(wp, CMD_DEL);
	}
	#ifdef HAVE_FF052023111658JO
	else if (nvram_match_int(devtype, PLC_SNMP))
	{
		edit_snmp_cmd(wp, CMD_DEL);
	}
	#endif
	else
	{
		edit_plc_cmd(wp, CMD_DEL);
	}
	nvram_commit();
}

void bacnet_object_type_switch(const char *object, char  *out)
{
	typedef struct objmap_s {
		unsigned int object_type;
		char msgtype[10];
	}objmap_t;

	objmap_t objmap[]={
		{0, "3"},//OBJECT_ANALOG_INPUT
		{1, "4"},//OBJECT_ANALOG_OUTPUT
		{2, "5"},//OBJECT_ANALOG_VALUE
		{3, "0"},//OBJECT_BINARY_INPUT
		{4, "1"},//OBJECT_BINARY_OUTPUT
		{5, "2"},//OBJECT_BINARY_VALUE
		{13, "6"},//OBJECT_MULTI_STATE_INPUT
		{14, "7"},//OBJECT_MULTI_STATE_OUTPUT
		{19, "8"},//OBJECT_MULTI_STATE_VALUE
	};

	int objtp=atoi(object);
	int i,cnt;

	cnt = sizeof(objmap)/sizeof(objmap[0]);
	for(i=0;i<cnt;i++) {
		objmap_t *o = &objmap[i];
		if(o->object_type==objtp) {
			strcpy(out, o->msgtype);
		}
	}
	
	
}

int add_points_dnp3(char *pointbuf, char *portid, char *count, char *data_type, points_tb_addr_t *dnp3)
{
				
	int datacnt = atoi(count);
	int datatype = atoi(data_type);

	if((strlen(portid)>0)&&(datacnt>0)){
		int i = 0;
		while(i<datacnt) {
			if(datacnt==1) {
				strcat(pointbuf,portid);
			}
			else {
				char dataid[64]="";
				sprintf(dataid,"%s%d", portid, i+1);
				strcat(pointbuf,dataid);
			}
			strcat(pointbuf,",");
			if(datatype==0) {
				//bit
				char yx_addr_str[20]="";
				sprintf(yx_addr_str, "%d", dnp3->di);
				strcat(pointbuf,yx_addr_str);
				strcat(pointbuf,",");
				strcat(pointbuf,"0");
#ifdef  HAVE_ROUERT_FF78500000043BF6
				strcat(pointbuf,",");
				strcat(pointbuf,dnp3->coef);
#endif
				strcat(pointbuf," ");
				dnp3->di++;
			}else {
				
				char yc_addr_str[20]="";
				if(datatype==4||datatype==5) {
					//int 32
					sprintf(yc_addr_str, "%d", dnp3->ai_32bit);
					strcat(pointbuf,yc_addr_str);
					strcat(pointbuf,",");
				
					strcat(pointbuf,"3");
					dnp3->ai_32bit++;
					
				}
				else if(datatype==6) {
					//float
					sprintf(yc_addr_str, "%d", dnp3->ai_flt);
					strcat(pointbuf,yc_addr_str);
					strcat(pointbuf,",");
					strcat(pointbuf,"2");
					dnp3->ai_flt++;
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"dnp3->ai_flt:%d", dnp3->ai_flt);
				}else {
					//int16
					sprintf(yc_addr_str, "%d", dnp3->ai_16bit);
					
					strcat(pointbuf,yc_addr_str);
					strcat(pointbuf,",");
					strcat(pointbuf,"1");
					dnp3->ai_16bit++;
					
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"dnp3->ai_16bit:%d", dnp3->ai_16bit);
				}
#ifdef  HAVE_ROUERT_FF78500000043BF6
				strcat(pointbuf,",");
				strcat(pointbuf,dnp3->coef);
#endif
				strcat(pointbuf," ");
			}
			i++;
		}
	}

	return datacnt;
}

int add_points_bacnet(char *pointbuf, char *portid, char *count, char *data_type, points_tb_addr_t *a)
{

#define MSG_BACNET_BI 0
#define MSG_BACNET_BO 1
#define MSG_BACNET_BV 2
#define MSG_BACNET_AI 3
#define MSG_BACNET_AO 4
#define MSG_BACNET_AV 5
#define MSG_BACNET_MI 6
#define MSG_BACNET_MO 7
#define MSG_BACNET_MV 8

	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"id:%s, a->bac.rgsttype:%s", portid, a->bac.rgsttype);
	if(strlen(a->bac.rgsttype)==0) return 0;

	char trnspro[64]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));

	int datacnt = 1;
	int datatype = atoi(data_type);
	
	
	char bactype[16]="";
	bacnet_object_type_switch(a->bac.rgsttype, bactype);

	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"id:%s, a->bac.rgsttype:%s, bactype:%s", portid, a->bac.rgsttype, bactype);
	if(strlen(portid)<=0) return -1;

	typedef struct bac_s {
		unsigned char bactype;
		int *addr;
	}bac_t;

	bac_t bac[]={
		{MSG_BACNET_BI, &a->bac.bi},
		{MSG_BACNET_BO, &a->bac.bo},
		{MSG_BACNET_BV, &a->bac.bv},
		{MSG_BACNET_AI, &a->bac.ai},
		{MSG_BACNET_AO, &a->bac.ao},
		{MSG_BACNET_AV, &a->bac.av},
		{MSG_BACNET_MI, &a->bac.mi},
		{MSG_BACNET_MO, &a->bac.mo},
		{MSG_BACNET_MV, &a->bac.mv},
	};

	strcat(pointbuf,portid);
	strcat(pointbuf,",");
	int i,cnt;
	cnt = sizeof(bac)/sizeof(bac[0]);
	bac_t *b = NULL;
	int f = 0;
	for(i=0;i<cnt;i++) {
		b = &bac[i];
		if(b->bactype==atoi(bactype)) {
			f = 1;
			break;
		}
	}
	if(!f) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"portid %s create err!!!", portid);
		return -1;
	}
	char addr_str[20]="";
	
	sprintf(addr_str, "%d", *b->addr);
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"b->bactype:%d, b->addr:%d, addr_str:%s", b->bactype, *b->addr, addr_str);
	(*b->addr)++;
	strcat(pointbuf,addr_str);
	strcat(pointbuf,",");
	strcat(pointbuf,bactype);
			
	strcat(pointbuf," ");
	
	return datacnt;
}


int add_points_104(char *pointbuf, char *portid, char *count, char *data_type, points_tb_addr_t *a)
{

#ifdef HAVE_ZM100_V2
	return add_mdbstcp_point(pointbuf, portid, count, data_type, a);
#endif
	char trnspro[64]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
	if(nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP)) {
		int ret= add_points_bacnet(pointbuf, portid, count, data_type, a);
		if(ret>0)
			return ret;
		else if(ret<0) 
			return 0;
	}

	int datacnt = atoi(count);
	int datatype = atoi(data_type);
	
	if(nvram_match_int(trnspro, TRNS_PROTO_DNP3)) {
		return add_points_dnp3( pointbuf, portid,  count, data_type, a);
	}


	char bactype[16]="";
	if((strlen(portid)>0)&&(datacnt>0)){
		int i = 0;
		while(i<datacnt) {
#ifdef HAVE_FF5620211129SI74
			strcat(pointbuf, a->devaddr);
			strcat(pointbuf, ",");
#endif
			if(datacnt==1) {
				strcat(pointbuf,portid);
			}
			else {
				char dataid[64]="";
				sprintf(dataid,"%s%d", portid, i+1);
				strcat(pointbuf,dataid);
			}
			strcat(pointbuf,",");
			if(datatype==0) {
				
				char yx_addr_str[20]="";
				sprintf(yx_addr_str, "%d", a->di);
#ifdef HAVE_EDGE_CALC
				strcat(pointbuf,"-");//id
				strcat(pointbuf,",");
				strcat(pointbuf,yx_addr_str);
				strcat(pointbuf,",");
				strcat(pointbuf,"0");
				strcat(pointbuf,",");
				strcat(pointbuf,"-");
				strcat(pointbuf,",");
				strcat(pointbuf,"-");
#else
				strcat(pointbuf,yx_addr_str);
				strcat(pointbuf,",");
				strcat(pointbuf,"0");
#endif
#if defined(HAVE_COEF_FF62535000873EBE)||defined(HAVE_ROUERT_FF78500000043BF6)
				strcat(pointbuf,",");
				strcat(pointbuf,a->coef);
#endif
				strcat(pointbuf," ");
				a->di++;
			}else {
				
				char yx_addr_str[20]="";
				sprintf(yx_addr_str, "%d", a->ai_16bit);
#ifdef HAVE_EDGE_CALC
				strcat(pointbuf,"");//id
				strcat(pointbuf,",");
				strcat(pointbuf,yx_addr_str);
				strcat(pointbuf,",");
				if(datatype==4||datatype==5||datatype==6) {
					strcat(pointbuf,"2");
				}else {
					strcat(pointbuf,"1");
				}
				strcat(pointbuf,",");
				strcat(pointbuf,"1.0");
				strcat(pointbuf,",");
				strcat(pointbuf,"0.0");
#else
				strcat(pointbuf,yx_addr_str);
				strcat(pointbuf,",");
				if(datatype==4||datatype==5) {
					//int 32
					if(nvram_match_int(trnspro, TRNS_PROTO_DNP3)) {
						strcat(pointbuf,"3");
					}
					else if(nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP)) {
						strcat(pointbuf,"8");
					}else {
						strcat(pointbuf,"2");
					}
				}
				else if(datatype==6) {
					//float
					if(nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP)) {
						strcat(pointbuf,"5");
					}
					else {
						strcat(pointbuf,"2");
					}
				}else {
					if(nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP)) {
						strcat(pointbuf,"8");
					}
					else {
						strcat(pointbuf,"1");
					}
				}
#if defined(HAVE_COEF_FF62535000873EBE)||defined(HAVE_ROUERT_FF78500000043BF6)
				strcat(pointbuf,",");
				strcat(pointbuf,a->coef);
#endif
#endif
				strcat(pointbuf," ");
				if(nvram_match_int(trnspro, TRNS_PROTO_MDBS_RTU)||nvram_match_int(trnspro, TRNS_PROTO_MDBS_TCP)) {
					if(datatype==4||datatype==5||datatype==6)
						a->ai_16bit++;
				}
				a->ai_16bit++;
				
			}
			i++;
		}
	}

	return datacnt;
}
#ifdef HAVE_IEC101_FF625110001890E0
int add_pointsset_104(char *pointsetbuf, char *portid, char *count, char *data_type, char *startaddr)
{
	int datacnt = atoi(count);
	int datatype = atoi(data_type);
	if((strlen(portid)>0)&&(datacnt>0))
	{
		int i = 0;
		while(i<datacnt)
		{
			strcat(pointsetbuf,portid);
			strcat(pointsetbuf,",");
			int start_addr = atoi(startaddr);
			if(datatype==4 || datatype==5 || datatype==6)
			{
				char rgstaddr[20]="";
				sprintf(rgstaddr, "%d", atoi(portid)+i*2);
				strcat(pointsetbuf,rgstaddr);
				strcat(pointsetbuf," ");
			}
			else
			{
				char rgstaddr[20]="";
				sprintf(rgstaddr, "%d", atoi(portid)+i);
				strcat(pointsetbuf,rgstaddr);
				strcat(pointsetbuf," ");
			}
			i++;
		}
	}

	return datacnt;
}
#endif

#ifdef HAVE_MDBS101
int add_points_mdbs101(char *pointbuf, char *portid, char *count, char *data_type, int *yx_addr, int *yc_addr,
 int *m_yx_addr, int *m_yc_addr, unsigned short rgstaddr, char *devstr)
{
	int datacnt = atoi(count);
	int datatype = atoi(data_type);
	int startaddr = rgstaddr;
	if((rgstaddr>=1)&&(rgstaddr<=6)) return 0;
	if((strlen(portid)>0)&&(datacnt>0)){
		int i = 0;
		while(i<datacnt) {
			strcat(pointbuf,devstr);
			strcat(pointbuf,",");
			
			if(datacnt==1) {
				strcat(pointbuf,portid);
			}
			else {
				char dataid[64]="";
				sprintf(dataid,"%s%d", portid, i+1);
				strcat(pointbuf,dataid);
			}
			strcat(pointbuf,",");

			char rgstaddrstr[64]="";
			sprintf(rgstaddrstr, "%d", startaddr);
			strcat(pointbuf,rgstaddrstr);
			strcat(pointbuf,",");
		
			if(datatype==0) {
				
				char yx_addr_str[20]="";
				sprintf(yx_addr_str, "%d", *m_yx_addr);
				strcat(pointbuf,yx_addr_str);

				if((startaddr>=123)&&(startaddr<=139)) {
					
					char yx_addr_str[20]="";
					sprintf(yx_addr_str, "%d", *yx_addr);
					strcat(pointbuf,",");
					strcat(pointbuf,yx_addr_str);
					(*yx_addr)++;
				}else {
					strcat(pointbuf,",");
					strcat(pointbuf,"-");
				}
				strcat(pointbuf,",");
				strcat(pointbuf,"0");
				strcat(pointbuf," ");
				(*m_yx_addr)++;
			}else {
				
				char yx_addr_str[20]="";
				sprintf(yx_addr_str, "%d", *m_yc_addr);
				strcat(pointbuf,yx_addr_str);
				if((startaddr>=40001)&&(startaddr<=40015)) {
					char yx_addr_str[20]="";
					sprintf(yx_addr_str, "%d", *yc_addr);
					strcat(pointbuf,",");
					strcat(pointbuf,yx_addr_str);
					(*yc_addr)++;
				}else {
					strcat(pointbuf,",");
					strcat(pointbuf,"-");
				}

				strcat(pointbuf,",");
				strcat(pointbuf,"1");
				strcat(pointbuf," ");
				(*m_yc_addr)++;
			}

			
			
			startaddr++;
			i++;
		}
	}

	return datacnt;
}

void quickadd(webs_t wp)
{
	int i;

	unsigned char pointbuf[MAXLEN]="";
	int pointcnt = 0;

	nvram_set_param(wp, "yx_start");
	nvram_set_param(wp, "yc_start");
	nvram_set_param(wp, "m_yx_start");
	nvram_set_param(wp, "m_yc_start");

	int yx_addr = atoi(nvram_safe_get("yx_start"));
	int yc_addr = atoi(nvram_safe_get("yc_start"));
	int m_yx_addr = atoi(nvram_safe_get("m_yx_start"));
	int m_yc_addr = atoi(nvram_safe_get("m_yc_start"));
	
	for(i=1;i<=9;i++) {
		unsigned char chn_en[24]="";
		sprintf(chn_en,"chn_en%d", i);
		if(!nvram_match(chn_en, "1")) continue;

		char index[32]="";
		sprintf(index,"add_chn_%d", i);	
		char *pt_idx = websGetVar(wp, index, "");
		int id = atoi(pt_idx);
		if(id ==1) {
			nvram_set(index, "1");
		}else {
			nvram_set(index, "0");
			continue;
		}

		char devtyp[32]="";
		sprintf(devtyp, "devtyp%d", i);

		char name[48]="";
		
		char word[256]="";
		char *next, *wordlist;
		char cmdlist[MAXLEN] = "";
		
		if(modbus_plc_type_match(nvram_safe_get(devtyp))) {	
			sprintf(name,"mdbscmd_list%d",i);
			
			data_get(name, cmdlist, sizeof(cmdlist));
			wordlist = cmdlist;
			foreach(word, wordlist, next) {
					char *port = word;
					
					char devaddr[10]="";
					char func[10] = "";
					char startaddr[10] = "";
					char s_cnt[10]="";
					char s_type[10]="";
					char portid[32]="";

					strcpy(devaddr, strsep(&port, ","));
					strcpy(func, strsep(&port, ","));
					strcpy(startaddr, strsep(&port, ","));
					strcpy(s_cnt, strsep(&port, ","));
					strcpy(s_type, strsep(&port, ","));
					strcpy(portid, strsep(&port, ","));
					
					pointcnt+=add_points_mdbs101(pointbuf+strlen(pointbuf), portid,s_cnt, s_type, &yx_addr, &yc_addr, &m_yx_addr, &m_yc_addr
						,atoi(startaddr),devaddr);

			}
		}
		
	}

	nvram_set("iec104points",pointbuf);
	char cntstr[24]="";
	sprintf(cntstr, "%d", pointcnt);
	nvram_set("iec104pointscnt",cntstr);
	nvram_commit();
}
void edit_104_points(webs_t wp, unsigned char type)
{
	char name[64]="";
	char count[64]="";

	sprintf(count,"iec104pointscnt");
	sprintf(name,"iec104points");
	reset_ptstab_page(count);
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1);
	memset(wleases, 0, (140 * wleasenum) + 1);

	int page_idx = atoi(nvram_safe_get("page_idx_ptstab"));
	
	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if(up>wleasenum) up = wleasenum;
	int cmd_cnt = 0;
	if(wleasenum > 0)
	{
		char cmdtmp[MAXLEN]="";
		char cmdtmp1[MAXLEN]="";
		strcpy(cmdtmp, nvram_safe_get(name));
		char word[256]="";
		char *next, *wordlist=cmdtmp;
		foreach(word, wordlist, next) {
			
			cmd_cnt++;
			if ((cmd_cnt>down)&&(cmd_cnt<=up)) {
				i = cmd_cnt-1;
				char devaddr[20]="";
				char dataname[64]="";
				char rgstaddr[32]="";
				char infoaddr_mdbs[24]="";
				char infoaddr_101[24]="";
				char datatype[10]="";
				
				sprintf(devaddr, "devaddr%d", i);
				sprintf(dataname, "dataid%d", i);
				sprintf(rgstaddr, "rgstaddr%d",i);
				sprintf(infoaddr_mdbs, "addr_mdbs%d", i);
				sprintf(infoaddr_101, "addr_101%d", i);
				sprintf(datatype, "type%d",i);
				
				char *pt_devaddr= websGetVar(wp, devaddr, "");
				char *pt_dataname = websGetVar(wp, dataname, "");
				char *pt_rgstaddr = websGetVar(wp, rgstaddr, "");
				char *pt_maddr= websGetVar(wp, infoaddr_mdbs, "");
				char *pt_101addr= websGetVar(wp, infoaddr_101, "");
				char *pt_datatype = websGetVar(wp, datatype, "");
				
				if(type==CMD_DEL) {
					char index[32]="";

					sprintf(index,"idx_104_%d", i);
					
					char *pt_idx = websGetVar(wp, index, "");
					int id = atoi(pt_idx);
					if(id == 1) {
						continue;
					}
				}
				
				strcat(wleases, pt_devaddr);
				strcat(wleases, ",");
				if(have_spaces(pt_dataname)) {
					opc_ua_have_special_char(pt_dataname);
				}
				strcat(wleases, pt_dataname);
				strcat(wleases, ",");
				strcat(wleases, pt_rgstaddr);
				strcat(wleases, ",");
				strcat(wleases, pt_maddr);
				strcat(wleases, ",");
				strcat(wleases, pt_101addr);
				strcat(wleases, ",");
				strcat(wleases, pt_datatype);
			
				strcat(wleases, " ");
				lastcnt++;
				strcat(cmdtmp1, wleases);
				memset(wleases, 0, (140 * wleasenum) + 1);
			}
			else {
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				lastcnt++;
			}
		}
		
		nvram_set(name, cmdtmp1);
		//set_plc_data(name, page_idx, wleases, lastcnt);
		char lastcount[20]="";
		sprintf(lastcount, "%d", lastcnt);
		nvram_set(count,lastcount);
		int totalpage = lastcnt/MAXNUM+(lastcnt%MAXNUM==0?0:1);
		if(lastcnt==0) totalpage = 1;
		if(page_idx+1>totalpage) {
			unsigned char page[32]="";
			sprintf(page, "%d", page_idx-1);
			nvram_set("page_idx_ptstab", page);
		}
	}
	nvram_commit();
	free(wleases);
}

#else
int numcmp_match(char *portid, char *dataid)
{
	char name[64]="";
	sprintf(name,"numcompt");

	char cmdtmp[200000]="";
		
	data_get(name, cmdtmp, sizeof(cmdtmp));
	char word[256]="";
	char *next, *wordlist=cmdtmp;
	foreach(word, wordlist, next) {
		char *port = word;
		char dataname[DATA_ID_LEN]="";
		char datatype[DATA_ID_LEN];
		char plcrpt[10]="";
		strcpy(dataname, strsep(&port, ","));
		if(strcmp(dataname, portid)) continue;
		strcpy(dataid, strsep(&port, ","));
		strcpy(plcrpt, strsep(&port, ","));
		if(plcrpt[0]=='1') {
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
			return 1;
		}
		break;
	}
	return 0;
	
}


void quickadd(webs_t wp)
{
	int i;
	char trnspro[64]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
	unsigned char pointbuf[MAXLEN]="";
#ifdef HAVE_IEC101_FF625110001890E0
	unsigned char pointsetbuf[MAXLEN]="";
	int pointsetcnt = 0;
#endif
	int pointcnt = 0;

	char yx_start_str[64]="";
	char yc_start_str[64]="";
	char yc_int32_str[64]="";
	char yc_float_str[64]="";

	int svrchn  = atoi(nvram_safe_get("datasvrchn"));

	sprintf(yx_start_str,"yx_start%d", svrchn);
	sprintf(yc_start_str,"yc_start%d", svrchn);
	sprintf(yc_int32_str,"yc_int32%d", svrchn);
	sprintf(yc_float_str,"yc_float%d", svrchn);

	nvram_set_param_chn(wp, "yx_start", nvram_safe_get("datasvrchn"));
	nvram_set_param_chn(wp, "yc_start",nvram_safe_get("datasvrchn"));
	nvram_set_param_chn(wp, "yc_int32",nvram_safe_get("datasvrchn"));
	nvram_set_param_chn(wp, "yc_float",nvram_safe_get("datasvrchn"));
#ifdef HAVE_SMTGW_GPS
	nvram_set_param(wp, "jd_addr");
	nvram_set_param(wp, "wd_addr");
#endif
	int yx_addr = atoi(nvram_safe_get(yx_start_str));
	int yc_addr = atoi(nvram_safe_get(yc_start_str));
	
	int plc_chn_num=9;
#ifdef HAVE_SMTGW_V25
	plc_chn_num = 6 + atoi(nvram_safe_get("ethcnt"));
#endif

	points_tb_addr_t a;
	memset(&a, 0, sizeof(a));

	if(!nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP)) {
		a.di = yx_addr;
		a.ai_16bit = yc_addr;

		a.ai_32bit = atoi(nvram_safe_get(yc_int32_str));
#ifdef HAVE_FF77300000086E5A_RELAY
		a.ai_flt = yc_addr;
#else
		a.ai_flt= atoi(nvram_safe_get(yc_float_str));
#endif
	}
#ifdef HAVE_ROUERT_FF78500000043BF6
	add_FF78500000043BF6_status(pointbuf, &yx_addr);
	a.di = yx_addr;
	pointcnt+=2;
#endif
	for(i=1;i<=plc_chn_num;i++) {
		unsigned char chn_en[24]="";
		sprintf(chn_en,"chn_en%d", i);
		if(!nvram_match(chn_en, "1")) continue;

#ifdef HAVE_FF77300000086E5A_RELAY
		a.chn = i;
#endif
		char index[32]="";
		sprintf(index,"add_chn_%d", i);	
		char *pt_idx = websGetVar(wp, index, "");
		int id = atoi(pt_idx);
		if(id ==1) {
			nvram_set(index, "1");
		}else {
			nvram_set(index, "0");
			continue;
		}

		char devtyp[32]="";
		sprintf(devtyp, "devtyp%d", i);
		char tp[24]="";
		strcpy(tp, nvram_safe_get(devtyp));
		char name[48]="";
		
		char word[256]="";
		char *next, *wordlist;
		char cmdlist[MAXLEN] = "";

#ifdef HAVE_ZM100_V2
		sprintf(a.chnnum, "%d", i);
#endif
		
		if(modbus_plc_type_match(tp)) {	
#ifdef HAVE_FF77300000086E5A_RELAY
			pointcnt+=FF77300000086E5A_mdbs_quick_add(pointbuf+strlen(pointbuf), i, &a);
			continue;
#endif
			sprintf(name,"mdbscmd_list%d",i);
			data_get(name, cmdlist, sizeof(cmdlist));
			wordlist = cmdlist;
			foreach(word, wordlist, next) {
					char *port = word;
#ifdef HAVE_FF6251100081521B
					char devname[64]="";
					char sysid[64]="";
#elif HAVE_FF62536000162198_2
				char gwSn[64]="";
				char limit[32]="";
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF3620220217P3WK)
                char groupID[32]="";
#elif HAVE_FF62535000239393_ROUERT
				char service_name[64]="";
#elif HAVE_FF625310004168A1_AKS
				char deviceID[64]="";
#endif
				char devaddr[10]="";
				char func[10] = "";
				char startaddr[10] = "";
				char s_cnt[10]="";
				char s_type[10]="";
				char portid[DATA_ID_LEN]="";
#ifdef HAVE_FF9020230208426O
				char	threshold[64] = "";
				char	threshold_condition[64] = "";
				char	eventyp[32] = "";
#endif
#ifdef HAVE_FF62544000359005
				char	eqpId[128] = "";
#endif
#ifdef HAVE_FF6251100081521B
				strcpy(devname, strsep(&port, ","));
				strcpy(sysid, strsep(&port, ","));
#elif HAVE_FF62536000162198_2
				strcpy( gwSn, strsep( &port, "," ) );
				strcpy( limit, strsep( &port, "," ) );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
				strcpy( groupID, strsep( &port, "," ) );
#elif HAVE_FF62535000239393_ROUERT
				strcpy(service_name, strsep(&port, ","));
#elif HAVE_FF625310004168A1_AKS
				strcpy(deviceID, strsep(&port, ","));
#endif
				strcpy(devaddr, strsep(&port, ","));
				strcpy(func, strsep(&port, ","));
				strcpy(startaddr, strsep(&port, ","));
				strcpy(s_cnt, strsep(&port, ","));
				strcpy(s_type, strsep(&port, ","));
				strcpy(portid, strsep(&port, ","));
#ifdef HAVE_FF9020230208426O
				strcpy( threshold, strsep( &port, "," ) );
				strcpy( threshold_condition, strsep( &port, "," ) );
				strcpy( eventyp, strsep( &port, "," ) );
#endif
#ifdef HAVE_FF62544000359005
				strcpy( eqpId, strsep( &port, "," ) );
#endif
#if defined(HAVE_COEF_FF62535000873EBE)||defined(HAVE_ROUERT_FF78500000043BF6)
				strcpy(a.coef, strsep(&port, ","));
#endif
#ifdef HAVE_FF5620211129SI74
				strcpy(a.devaddr, devaddr);
#endif
#ifdef HAVE_ZM100_V2
				sprintf(a.chnnum, "%d", i);
				strcpy(a.devaddr, devaddr);
#endif
				memset(a.bac.rgsttype, 0, sizeof(a.bac.rgsttype));
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), portid,s_cnt, s_type, &a);
				char num_dataid[DATA_ID_LEN]="";
				if(numcmp_match(portid, num_dataid)) {
					pointcnt+=add_points_104(pointbuf+strlen(pointbuf), num_dataid,s_cnt, s_type, &a);
				}
			}
		}
		else if(dlt645_plctype_match(tp)) {	
			sprintf(name,"dlt645_cmd%d",i);
			data_get(name, cmdlist, sizeof(cmdlist));
			wordlist = cmdlist;
			foreach(word, wordlist, next) {
				char *port = word;
#ifdef HAVE_FF6251100081521B
				unsigned char linkname[64] = "";
				unsigned char linksysid[64] = "";
#elif HAVE_FF62536000162198_2
				unsigned char	linkgwSn[64]	= "";
				unsigned char	linklimit[32]	= "";
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
				unsigned char linkgroupID[32] = "";
#elif HAVE_FF62535000239393_ROUERT
				unsigned char linkservice_name[64]="";
#elif HAVE_FF625310004168A1_AKS
				unsigned char deviceID[64]="";
#endif
				unsigned char linkaddr[20] = "";
				unsigned char datatype[10]="";
				unsigned char datatype1[10]="";
				unsigned char datafmt[10]="";
				unsigned char dataoffset[10]="";
				unsigned char rdwr[10]="";
				unsigned char portid[DATA_ID_LEN]="";
#ifdef HAVE_FF9020230208426O
				unsigned char	threshold[64] = "";
				unsigned char	threshold_condition[64] = "";
				unsigned char	eventyp[32] = "";
#endif

#ifdef HAVE_FF62544000359005
				unsigned char	eqpId[128] = "";
#endif
#ifdef HAVE_FF6251100081521B
				strcpy( linkname, strsep( &port, "," ) );
				strcpy( linksysid, strsep( &port, "," ) );
#elif HAVE_FF62536000162198_2
				strcpy( linkgwSn, strsep( &port, "," ) );
				strcpy( linklimit, strsep( &port, "," ) );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
				strcpy( linkgroupID, strsep( &port, "," ) );
#elif HAVE_FF62535000239393_ROUERT
				strcpy(linkservice_name, strsep(&port, ","));
#elif HAVE_FF625310004168A1_AKS
				strcpy(deviceID, strsep(&port, ","));
#endif
				strcpy( linkaddr, strsep( &port, "," ) );
				strcpy( datatype, strsep( &port, "," ) );
				strcpy( datafmt, strsep( &port, "," ) );
				strcpy( dataoffset, strsep( &port, "," ) );
				strcpy( rdwr, strsep( &port, "," ) );
				strcpy( portid, strsep( &port, "," ) );
#ifdef HAVE_FF9020230208426O
				strcpy( threshold, strsep( &port, "," ) );
				strcpy( threshold_condition, strsep( &port, "," ) );
				strcpy( eventyp, strsep( &port, "," ) );
#endif
#ifdef HAVE_FF62544000359005
				strcpy( eqpId, strsep( &port, "," ) );
#endif
#if defined(HAVE_COEF_FF62535000873EBE) || defined(HAVE_ROUERT_FF78500000043BF6)
				strcpy( a.coef, strsep( &port, "," ) );
#endif
#ifdef HAVE_ZM100_V2
				strcpy(a.devaddr, linkaddr);
#endif
				memset(a.bac.rgsttype, 0, sizeof(a.bac.rgsttype));
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), portid,"1", "6", &a);
				char num_dataid[DATA_ID_LEN]="";
				if(numcmp_match(portid, num_dataid)) {
					pointcnt+=add_points_104(pointbuf+strlen(pointbuf), num_dataid, "1", "6", &a);
				}
			}
		}
		
		else {
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
			if(LS_XGB_CNET_plc_match(tp))
			{
				sprintf(name,"ls_cmd%d",i);
			}
			else if(MITSUBSHI_PLC_Type_Match(tp))
			{
				sprintf(name,"fx1s_cmd%d",i);
			}else if(nvram_match_int(devtyp, PLC_S7_200_PPI)){
				sprintf(name,"s7_200_cmd%d",i);
			}
			else if(nvram_match_int(devtyp, PLC_OPC_UA)){
				sprintf(name,"opcua_cmd%d",i);
			}
			else if(SIEMENS_PLC_Type_Match(tp)) {
				sprintf(name,"s7_300_cmd%d",i);
			
			}else {
				sprintf(name,"tm200_cmd%d",i);
			}
			strcpy(cmdlist,nvram_safe_get(name));
			data_get(name, cmdlist, sizeof(cmdlist));
			wordlist = cmdlist;
			foreach(word, wordlist, next) {
				char *port = word;
				char portid[DATA_ID_LEN]="";
				char type[10]="";
				char rgsttype[32]="";
				char cnt[10]="";
				char devaddr[32]="";

				strcpy(devaddr,strsep(&port, ","));//devaddr
				strcpy(type, strsep(&port, ","));
			        strcpy(rgsttype,strsep(&port, ","));//rgst type
#ifdef HAVE_BACNET
			        if(smtgw_nv_match_int(tp, PLC_BACNET)) {
					strcpy(a.bac.rgsttype, rgsttype);
				}
				else {
					memset(a.bac.rgsttype, 0, sizeof(a.bac.rgsttype));
				}
#endif
			        if(SIEMENS_PLC_Type_Match(tp)) {
					strsep(&port, ",");//rgst index
				}
			       
				strsep(&port, ",");//start address
				strsep(&port, ",");//read ,write
				if(nvram_match_int(devtyp, PLC_OPC_UA)){
					strcpy(portid, strsep(&port, ","));
					strcpy(cnt, "1");
				}
				else if(nvram_match_int(devtyp, PLC_BACNET)) {
					strsep(&port, ",");
					char *p;
					if(p=strsep(&port, ",")) strcpy(portid, p);
					strcpy(cnt, "1");
				}
				else
				{
					strcpy(cnt, strsep(&port, ","));
					strcpy(portid, strsep(&port, ","));
				}
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"portid:%s, type:%s", portid, type);
#if defined(HAVE_COEF_FF62535000873EBE)||defined(HAVE_ROUERT_FF78500000043BF6)
				strcpy(a.coef, strsep(&port, ","));
#endif
#ifdef HAVE_ZM100_V2
				strcpy(a.devaddr, devaddr);
#endif
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), portid,cnt, type, &a);
				char num_dataid[DATA_ID_LEN]="";
				if(numcmp_match(portid, num_dataid)) {
					pointcnt+=add_points_104(pointbuf+strlen(pointbuf), num_dataid,cnt, type, &a);
				}
			}
			
			
		}
		
		if((i==6)&&nvram_match("chn_en6", "1")){
#ifdef HAVE_ZM100_V2
		        strcpy(a.devaddr, "IO");
#endif
			
#ifdef HAVE_ZM100
			a.di = 3324;
			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("io_in1_id"), "1", "0", &a);
			a.di = 3334;
			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("io_in2_id"), "1", "0", &a);
			a.di = 3344;
			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("io_in3_id"), "1", "0", &a);
			a.di = 3354;
			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("io_in4_id"), "1", "0", &a);

			a.di = 0;
			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("io_out1_id"), "1", "0", &a);
			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("io_out2_id"), "1", "0", &a);
			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("io_out3_id"), "1", "0", &a);
			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("io_out4_id"), "1", "0", &a);
            if(nvram_match("adc_calc_enable","1") && nvram_match("hart_app_en","1")){
                a.ai_16bit = 3013;
    			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI1", "1", "6", &a);
                a.ai_16bit = 3025;
    			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI2", "1", "6", &a);
                a.ai_16bit = 3045;
    			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI3", "1", "6", &a);
                a.ai_16bit = 3065;
    			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI4", "1", "6", &a);
                a.ai_16bit = 3085;
    			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI5", "1", "6", &a);
                a.ai_16bit = 3105;
    			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI6", "1", "6", &a);
                a.ai_16bit = 3125;
    			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI7", "1", "6", &a);
                a.ai_16bit = 3145;
    			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI8", "1", "6", &a);
            }

#else
			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("io_in1_id"), "1", "0", &a);
			pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("io_in2_id"), "1", "0", &a);
#endif

<<<<<<< HEAD
		}
=======
		#if defined(HAVE_FGD100_V1_1)
			if((i==7)&&nvram_match("chn_en7", "1")){
				
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("adc_in1_id"), "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("adc_in2_id"), "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("adc_in3_id"), "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("adc_in4_id"), "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("adc_in5_id"), "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("adc_in6_id"), "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("adc_in7_id"), "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), nvram_safe_get("adc_in8_id"), "1", "6", &a);
				
				

				#if 0
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI1", "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI2", "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI3", "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI4", "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI5", "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI6", "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI7", "1", "6", &a);
				pointcnt+=add_points_104(pointbuf+strlen(pointbuf), "data_AI8", "1", "6", &a);
				#endif
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码


	}

	char iec104points[32]="";
#ifdef HAVE_ZM100_V2
	sprintf(iec104points,"mdbstcp%s", nvram_safe_get("datasvrchn"));
#else
	sprintf(iec104points,"iec104points%s", nvram_safe_get("datasvrchn"));
#endif
	char iec104pointscnt[32]="";
	sprintf(iec104pointscnt,"iec104pointscnt%s", nvram_safe_get("datasvrchn"));
	data_set(iec104points,pointbuf);
	char cntstr[24]="";
	sprintf(cntstr, "%d", pointcnt);
	nvram_set(iec104pointscnt,cntstr);
#ifdef HAVE_IEC101_FF625110001890E0
	nvram_set("iec104_set_points",pointsetbuf);
	char cntsetstr[24]="";
	sprintf(cntsetstr, "%d", pointsetcnt);
	nvram_set("iec104_set_pointscnt",cntsetstr);
#endif
	nvram_commit();
}

void save_data_points_elm(webs_t wp, char *wleases, char *cmdtmp1, int cmd_cnt, int wleasenum, int *lastcnt, unsigned char type, char *word)
{
	int i = cmd_cnt - 1;			
#ifdef HAVE_FF6251100081521B
	char devname[64] = "";
	char sysid[64] = "";
#elif HAVE_FF5620211129SI74
	char modaddr[32] = "";
#elif HAVE_FF62536000162198_2
	char gwSn[64] = "";
	char limit[32] = "";
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG)
	char groupID[32] = "";
#elif HAVE_FF62535000239393_FG100
	char service_name[64] = "";
#endif
	char devid[64] = "";
	char devip[64] = "";
	char devport[64] = "";
#ifdef HAVE_FF6251100081521B
	sprintf(devname, "dataname%d", i);
	sprintf(sysid, "sysid%d", i);
#elif HAVE_FF5620211129SI74
	sprintf(modaddr, "modaddr%d", i);
#elif HAVE_FF62536000162198_2
	sprintf(gwSn, "gwSn%d", i);
	sprintf(limit, "limit%d", i);
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG)
	sprintf(groupID, "groupID%d", i);
#elif HAVE_FF62535000239393_FG100
	sprintf(service_name, "service_name%d", i);
#endif
	sprintf(devid, "dataid%d", i);
	sprintf(devip, "infoaddr%d", i);
	sprintf(devport, "type%d", i);
#ifdef HAVE_FF6251100081521B
	char *pt_devname = websGetVar(wp, devname, "");
	char *pt_sysid = websGetVar(wp, sysid, "");
#elif HAVE_FF5620211129SI74
	char *pt_modaddr = websGetVar(wp, modaddr, "");
#elif HAVE_FF62536000162198_2
	char *pt_gwSn = websGetVar(wp, gwSn, "");
	char *pt_limit = websGetVar(wp, limit, "");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG)
	char *pt_groupID = websGetVar(wp, groupID, "");
#elif HAVE_FF62535000239393_FG100
	char *pt_service_name = websGetVar(wp, service_name, "");

#endif
	char *pt_devid = websGetVar(wp, devid, "");
	char *pt_devip = websGetVar(wp, devip, "");
	char *pt_devport = websGetVar(wp, devport, "");
#if defined(HAVE_COEF_FF62535000873EBE) || defined(HAVE_FG100_FF78500000043BF6)
	char coef[24] = "";
	sprintf(coef, "coef%d", i);
	char *pt_cf = websGetVar(wp, coef, "");
#endif

	if (type == CMD_DEL)
	{
		char index[32] = "";

		sprintf(index, "idx_104_%d", i);

		char *pt_idx = websGetVar(wp, index, "");
		int id = atoi(pt_idx);
		if (id == 1)
		{
			return;
		}
	}

#ifdef HAVE_FF6251100081521B
	strcat(wleases, pt_devname);
	strcat(wleases, ",");
	strcat(wleases, pt_sysid);
	strcat(wleases, ",");
#elif HAVE_FF5620211129SI74
	strcat(wleases, pt_modaddr);
	strcat(wleases, ",");
#elif HAVE_FF62536000162198_2
	strcat(wleases, pt_gwSn);
	strcat(wleases, ",");
	strcat(wleases, pt_limit);
	strcat(wleases, ",");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG)
	strcat(wleases, pt_groupID);
	strcat(wleases, ",");
#elif HAVE_FF62535000239393_FG100
	strcat(wleases, pt_service_name);
	strcat(wleases, ",");
#endif
	if (have_spaces(pt_devid))
	{
		opc_ua_have_special_char(pt_devid);
	}
	strcat(wleases, pt_devid);
	strcat(wleases, ",");
	strcat(wleases, pt_devip);
	strcat(wleases, ",");
	strcat(wleases, pt_devport);
#if defined(HAVE_COEF_FF62535000873EBE) || defined(HAVE_FG100_FF78500000043BF6)
	strcat(wleases, ",");
	APP_TRACE("[%s](%d)pt_cf:%s", __func__, __LINE__, pt_cf);
	strcat(wleases, pt_cf);
#endif

	strcat(wleases, " ");
	(*lastcnt)++;
	strcat(cmdtmp1, wleases);
	memset(wleases, 0, (140 * wleasenum) + 1 + DATA_ID_LEN);
			
}

void edit_104_points(webs_t wp, unsigned char type)
{
#ifdef HAVE_ZM100_V2
	edit_mdbstcp_points(wp, type);
	return;
#endif

#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_edit_104_points(wp, type);
	return;
#endif
	char name[64]="";
	char count[64]="";

	sprintf(count,"iec104pointscnt%s",nvram_safe_get("datasvrchn"));
	sprintf(name,"iec104points%s",nvram_safe_get("datasvrchn"));
	reset_ptstab_page(count);
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx_ptstab"));
	
	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if(up>wleasenum) up = wleasenum;
	int cmd_cnt = 0;
	if(wleasenum > 0)
	{
		char cmdtmp[MAXLEN]="";
		char cmdtmp1[MAXLEN]="";
		//strcpy(cmdtmp, nvram_safe_get(name));
		data_get(name, cmdtmp, sizeof(cmdtmp));
		char word[256]="";
		char *next, *wordlist=cmdtmp;
		foreach(word, wordlist, next) {
			
			cmd_cnt++;
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				save_data_points_elm(wp, wleases,  cmdtmp1,  cmd_cnt,  wleasenum, &lastcnt,  type, word);
#if 0
				i = cmd_cnt - 1;
#ifdef HAVE_EDGE_CALC
				char dataname[48] = "";
				char dataid[48]="";
				char infoaddr[32]="";
				char datatype[24]="";
				char coef[24]="";
				char offset[24]="";

				sprintf(dataname, "name%d", i);
				sprintf(dataid, "dataid%d", i);
				sprintf(infoaddr, "infoaddr%d",i);
				sprintf(datatype, "type%d", i);
				sprintf(coef, "coef%d", i);
				sprintf(offset, "offset%d",i);

				char *pt_nm = websGetVar(wp, dataname, "");
				char *pt_id = websGetVar(wp, dataid, "");
				char *pt_ad = websGetVar(wp, infoaddr, "");
				char *pt_tp = websGetVar(wp, datatype, "");
				char *pt_cf = websGetVar(wp, coef, "");
				char *pt_of = websGetVar(wp, offset, "");
#else
#ifdef HAVE_FF6251100081521B
				char devname[64] = "";
				char sysid[64] = "";
#elif HAVE_FF5620211129SI74
				char modaddr[32] = "";
#elif HAVE_FF62536000162198_2
				char gwSn[64] = "";
				char limit[32] = "";
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV)|| defined(HAVE_FF3620220217P3WK)
				char groupID[32] = "";
#elif HAVE_FF62535000239393_ROUERT
				char service_name[64]="";
#elif HAVE_FF625310004168A1_AKS
				char deviceID[64]="";
#endif
				char	devid[64]	= "";
				char	devip[64]	= "";
				char	devport[64]	= "";
#ifdef HAVE_FF6251100081521B
				sprintf( devname, "dataname%d", i );
				sprintf(sysid, "sysid%d", i);
#elif HAVE_FF5620211129SI74
				sprintf(modaddr, "modaddr%d", i);
#elif HAVE_FF62536000162198_2
				sprintf( gwSn, "gwSn%d", i );
				sprintf( limit, "limit%d", i );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
				sprintf( groupID, "groupID%d", i );
#elif HAVE_FF62535000239393_ROUERT
				sprintf(service_name, "service_name%d", i);
#elif HAVE_FF625310004168A1_AKS
				sprintf(deviceID, "deviceID%d", i);
#endif
				sprintf( devid, "dataid%d", i );
				sprintf( devip, "infoaddr%d", i );
				sprintf( devport, "type%d", i );
#ifdef HAVE_FF6251100081521B
				char	*pt_devname	= websGetVar( wp, devname, "" );
				char *pt_sysid = websGetVar(wp, sysid, "");
#elif HAVE_FF5620211129SI74
				char *pt_modaddr = websGetVar(wp, modaddr, "");
#elif HAVE_FF62536000162198_2
				char	*pt_gwSn	= websGetVar( wp, gwSn, "" );
				char	*pt_limit	= websGetVar( wp, limit, "" );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
                char *pt_groupID = websGetVar(wp, groupID, "");
#elif HAVE_FF62535000239393_ROUERT
				char *pt_service_name = websGetVar(wp, service_name, "");
#elif HAVE_FF625310004168A1_AKS
				char *pt_deviceID = websGetVar(wp, deviceID, "");
#endif
				char *pt_devid = websGetVar(wp, devid, "");
				char *pt_devip = websGetVar(wp, devip, "");
			char *pt_devport = websGetVar(wp, devport, "");
#if defined(HAVE_COEF_FF62535000873EBE)||defined(HAVE_ROUERT_FF78500000043BF6)
				char coef[24]="";
				sprintf(coef, "coef%d", i);
				char *pt_cf = websGetVar(wp, coef, "");
#endif
#endif
				if(type==CMD_DEL) {
					char index[32]="";

					sprintf(index,"idx_104_%d", i);
					
					char *pt_idx = websGetVar(wp, index, "");
					int id = atoi(pt_idx);
					if(id == 1) {
						continue;
					}
				}
#ifdef HAVE_EDGE_CALC
				strcat(wleases, pt_nm);
				strcat(wleases, ",");
				strcat(wleases, pt_id);
				strcat(wleases, ",");
				strcat(wleases, pt_ad);
				strcat(wleases, ",");
				strcat(wleases, pt_tp);
				strcat(wleases, ",");
				strcat(wleases, pt_cf);
				strcat(wleases, ",");
				strcat(wleases, pt_of);
#else
#ifdef HAVE_FF6251100081521B
			strcat(wleases, pt_devname);
			strcat(wleases, ",");
			strcat(wleases, pt_sysid);
				strcat(wleases, ",");
#elif HAVE_FF5620211129SI74
				strcat(wleases, pt_modaddr);
				strcat(wleases, ",");
#elif HAVE_FF62536000162198_2
				strcat( wleases, pt_gwSn );
				strcat( wleases, "," );
				strcat( wleases, pt_limit );
				strcat( wleases, "," );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF625310012896D7_LIKONG) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
				strcat( wleases, pt_groupID );
				strcat( wleases, "," );
#elif HAVE_FF62535000239393_ROUERT
				strcat(wleases, pt_service_name);
				strcat(wleases, ",");
#elif HAVE_FF625310004168A1_AKS
				strcat(wleases, pt_deviceID);
				strcat(wleases, ",");
#endif
			if(have_spaces(pt_devid)) {
				opc_ua_have_special_char(pt_devid);
			}
			strcat(wleases, pt_devid);
			strcat(wleases, ",");
			strcat(wleases, pt_devip);
			strcat(wleases, ",");
			strcat(wleases, pt_devport);
#if defined(HAVE_COEF_FF62535000873EBE)||defined(HAVE_ROUERT_FF78500000043BF6)
			strcat(wleases, ",");
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"pt_cf:%s", pt_cf);
			strcat(wleases, pt_cf);
#endif
#endif
			strcat(wleases, " ");
			lastcnt++;
			strcat(cmdtmp1, wleases);
			memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
#endif
			}
			else
			{
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				lastcnt++;
			}
		}

		while (cmd_cnt < wleasenum)
		{
			cmd_cnt++;
			if ((cmd_cnt > down) && (cmd_cnt <= up))
			{
				save_data_points_elm(wp, wleases,  cmdtmp1,  cmd_cnt,  wleasenum, &lastcnt,  type, NULL);
				//          save_plc_param(wp, wleases, cmdtmp1, cmd_cnt, wleasenum, &lastcnt, type, NULL);
			}
			else
			{

				strcat(cmdtmp1, ",,,,,,,,, ");

				// APP_TRACE("[%s](%d)cmdtmp1:%s", __func__, __LINE__, cmdtmp1);
				lastcnt++;
			}
		}

		APP_TRACE("[%s](%d)nvram set %s", __func__, __LINE__, name);

		data_set(name, cmdtmp1);
		// set_plc_data(name, page_idx, wleases, lastcnt);
		char lastcount[20] = "";
		sprintf(lastcount, "%d", lastcnt);
		nvram_set(count, lastcount);
		int totalpage = lastcnt / MAXNUM + (lastcnt % MAXNUM == 0 ? 0 : 1);
		if (lastcnt == 0)
			totalpage = 1;
		if (page_idx + 1 > totalpage)
		{
			unsigned char page[32] = "";
			sprintf(page, "%d", page_idx - 1);
			nvram_set("page_idx_ptstab", page);
		}
	}
	nvram_commit();
	free(wleases);
}
#endif



void save_points(webs_t wp)
{
	edit_104_points(wp, CMD_SAVE);
}

void add_points(webs_t wp)
{
        char word[256]="";
        char *next, *wordlist;
        int count = 0;

	char name[64] = "";
	char num[64] = "";
	char temp[1024*64]="";

	sprintf(num, "iec104pointscnt%s", nvram_safe_get("datasvrchn"));
	sprintf(name, "iec104points%s", nvram_safe_get("datasvrchn"));


	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0)
	{
		wordlist = nvram_safe_get(name);
		foreach (word, wordlist, next)
		{
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32] = "";

	sprintf(temp,"%s",nvram_safe_get(name));
	
	strcat(temp," ");
#ifdef HAVE_FF5620211129SI74
	strcat(temp,",");
#endif
	strcat(temp,",");
	strcat(temp,",");
	strcat(temp,"1");
	nvram_set(name,temp);

	sprintf(var, "%d", realcount);
	nvram_set(num, var);

        nvram_commit();
        return;
}

void del_points(webs_t wp)
{
	edit_104_points(wp, CMD_DEL);
}

#ifdef HAVE_MDBS101
void edit_downpoints(webs_t wp, unsigned char type)
{
	char name[64]="";
	char count[64]="";

	sprintf(count,"iec104_set_pointscnt");
	sprintf(name,"iec104_set_points");
	
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int pointcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1);
	memset(wleases, 0, (140 * wleasenum) + 1);
	
	if(wleasenum > 0)
	{
		for (i = 0; i < wleasenum; i++) {
#ifdef HAVE_FF6251100081521B
			char devname[64]="";
			char sysid[64]="";
#elif HAVE_FF62536000162198_2
			char	gwSn[64]	= "";
			char	limit[32]	= "";
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
			char groupID[32] = "";
#elif HAVE_FF625310004168A1_AKS
			char deviceID[64]="";
#endif
			char devaddr[32]="";
			char dataname[64]="";
			char rgstaddr[24]="";
			char downaddr[10]="";
#ifdef HAVE_FF6251100081521B
			sprintf(devname, "setdataname%d", i);
			sprintf(sysid, "setsysid%d", i);
#elif HAVE_FF62536000162198_2
			sprintf( gwSn, "setgwSn%d", i );
			sprintf( limit, "setlimit%d", i );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
			sprintf( groupID, "setgroupID%d", i );
#elif HAVE_FF62535000239393_ROUERT
			sprintf(service_name, "setservice_name%d", i);
#elif HAVE_FF625310004168A1_AKS
			sprintf(deviceID, "deviceID%d", i);
#endif
			sprintf(devaddr, "setdev%d", i);
			sprintf(dataname, "setdataid%d", i);
			sprintf(rgstaddr, "setrgstaddr%d", i);
			sprintf(downaddr, "setdownaddr%d", i);
#ifdef HAVE_FF6251100081521B
			char *pt_devname = websGetVar(wp, devname, "");
			char *pt_sysid = websGetVar(wp, sysid, "");
#elif HAVE_FF62536000162198_2
			char	*pt_gwSn	= websGetVar( wp, gwSn, "" );
			char	*pt_limit	= websGetVar( wp, limit, "" );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
			char  *pt_groupID = websGetVar( wp, groupID, "" );
#elif HAVE_FF62535000239393_ROUERT
			char *pt_service_name = websGetVar(wp, service_name, "");
#elif HAVE_FF625310004168A1_AKS
			char *pt_deviceID = websGetVar(wp, deviceID, "");
#endif
			char *pt_devaddr = websGetVar(wp, devaddr, "");
			char *pt_dn = websGetVar(wp, dataname, "");
			char *pt_rgstaddr= websGetVar(wp, rgstaddr, "");
			char *pt_down = websGetVar(wp, downaddr, "");

			if(type==CMD_DEL)
			{
				char index[32]="";
				sprintf(index,"idx_set104_%d", i);
				char *pt_idx = websGetVar(wp, index, "");
				int id = atoi(pt_idx);
				if(id == 1)
				{
					continue;
				}
			}
#ifdef HAVE_FF6251100081521B
			strcat(wleases, pt_devname);
			strcat(wleases, ",");
			strcat(wleases, pt_sysid);
			strcat(wleases, ",");
#elif HAVE_FF62536000162198_2
			strcat( wleases, pt_gwSn );
			strcat( wleases, "," );
			strcat( wleases, pt_limit );
			strcat( wleases, "," );
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
			strcat( wleases, pt_groupID );
			strcat( wleases, "," );
#elif HAVE_FF62535000239393_ROUERT
			strcat(wleases, pt_service_name);
			strcat(wleases, ",");
#elif HAVE_FF625310004168A1_AKS
			strcat(wleases, pt_deviceID);
			strcat(wleases, ",");
#endif
			strcat(wleases, pt_devaddr);
			strcat(wleases, ",");
			strcat(wleases, pt_dn);
			strcat(wleases, ",");
			strcat(wleases, pt_rgstaddr);
			strcat(wleases, ",");
			strcat(wleases, pt_down);
			
			strcat(wleases, " ");
			pointcnt++;
		}
		nvram_set(name, wleases);
		char cntstr[24]="";
		sprintf(cntstr, "%d", pointcnt);
		nvram_set(count, cntstr);
	}
	nvram_commit();
	free(wleases);
}
#else
void edit_downpoints(webs_t wp, unsigned char type)
{
#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_edit_104_write_points(wp, type);
	return;
#endif
	char name[64]="";
	char count[64]="";

	sprintf(count,"iec104_set_pointscnt");
	sprintf(name,"iec104_set_points");
	
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int pointcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
	
	if(wleasenum > 0)
	{
		for (i = 0; i < wleasenum; i++) {
			char devid[64]="";
			char devip[64]="";
			char devport[64]="";
			
			sprintf(devid, "setdataid%d", i);
			sprintf(devip, "setinfoaddr%d", i);
			sprintf(devport, "settype%d", i);
			
			char *pt_devid = websGetVar(wp, devid, "");
			char *pt_devip = websGetVar(wp, devip, "");
			char *pt_devport = websGetVar(wp, devport, "");
			
			if(type==CMD_DEL) {
				char index[32]="";
				sprintf(index,"idx_set104_%d", i);		
				char *pt_idx = websGetVar(wp, index, "");
				int id = atoi(pt_idx);
				if(id == 1) {
					continue;
				}
			}
			if(have_spaces(pt_devid)) {
				opc_ua_have_special_char(pt_devid);
			}
			strcat(wleases, pt_devid);
			strcat(wleases, ",");
			strcat(wleases, pt_devip);
			strcat(wleases, ",");
			strcat(wleases, pt_devport);
			strcat(wleases, " ");
			pointcnt++;
		}
		data_set(name, wleases);
		char cntstr[24]="";
		sprintf(cntstr, "%d", pointcnt);
		nvram_set(count, cntstr);
	}
	nvram_commit();
	free(wleases);
}
#endif
void save_downpoints(webs_t wp)
{

	edit_downpoints(wp, CMD_SAVE);
}

void del_downpoints(webs_t wp)
{
	edit_downpoints(wp, CMD_DEL);
}

void add_downpoints(webs_t wp)
{
	char word[256]="";
	char *next, *wordlist;
	int count = 0;
	
	char name[64]="";
	char num[64]="";

	sprintf(num,"iec104_set_pointscnt");
	sprintf(name,"iec104_set_points");
	
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) {
		wordlist = nvram_safe_get(name);
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	
	nvram_commit();
	return;		
}

void edit_calc(webs_t wp, unsigned char type)
{
	char name[64]="";
	char count[64]="";

	sprintf(count,"calccnt");
	sprintf(name,"calcpts");
	
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int pointcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1);
	memset(wleases, 0, (140 * wleasenum) + 1);
	
	if(wleasenum > 0)
	{
		for (i = 0; i < wleasenum; i++) {
			char devid[64]="";
			char devip[64]="";
			char devport[64]="";
			
			sprintf(devid, "calcstr%d", i);
			sprintf(devip, "calcaddr%d", i);
			
			char *pt_devid = websGetVar(wp, devid, "");
			char *pt_devip = websGetVar(wp, devip, "");
			
			if(type==CMD_DEL) {
				char index[32]="";
				sprintf(index,"idx_calc_%d", i);
				char *pt_idx = websGetVar(wp, index, "");
				int id = atoi(pt_idx);
				if(id == 1) {
					continue;
				}
			}
			strcat(wleases, pt_devid);
			strcat(wleases, ",");
			strcat(wleases, pt_devip);
			
			strcat(wleases, " ");
			pointcnt++;
		}
		nvram_set(name, wleases);
		char cntstr[24]="";
		sprintf(cntstr, "%d", pointcnt);
		nvram_set(count, cntstr);
	}
	nvram_commit();
	free(wleases);
}
void del_calc(webs_t wp)
{
	edit_calc(wp, CMD_DEL);
}

void save_calc(webs_t wp)
{
	edit_calc(wp, CMD_SAVE);
}
void add_calc(webs_t wp)
{
	char word[256]="";
	char *next, *wordlist;
	int count = 0;
	
	char name[64]="";
	char num[64]="";

	sprintf(num,"calccnt");
	sprintf(name,"calcpts");
	
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) {
		wordlist = nvram_safe_get(name);
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	
	nvram_commit();
	return;		
}

void next_page(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("page_idx"));
	page_idx++;

	char devtyp[32]="";
	char count[64]="";

	get_plc_count(count);
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if(page_idx>=totalpage-1) page_idx = totalpage-1;
	char page[32]="";
	sprintf(page,"%d",page_idx);
	nvram_set("page_idx", page);
}

void front_page(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("page_idx"));
	page_idx--;
	if(page_idx<0) page_idx = 0;

	char page[32]="";
	sprintf(page,"%d",page_idx);
	nvram_set("page_idx", page);
}

void jmp_page(webs_t wp)
{
	char *jmp = websGetVar(wp, "jmp", NULL);
	int jmp_pg = atoi(jmp)-1;
	//char devtyp[32]="";
	char count[64]="";
	get_plc_count(count);
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if((jmp_pg>=0)&&(jmp_pg<totalpage)) {
		char page[32]="";
		sprintf(page,"%d",jmp_pg);
		nvram_set("page_idx", page);
	}
	
}

void front_page_pointstab(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("page_idx_ptstab"));
	page_idx--;
	if(page_idx<0) page_idx = 0;

	char page[32]="";
	sprintf(page,"%d",page_idx);
	nvram_set("page_idx_ptstab", page);
}

void jmp_page_pointstab(webs_t wp)
{
	char *jmp = websGetVar(wp, "jmp", NULL);
	int jmp_pg = atoi(jmp)-1;
	char devtyp[32]="";
	char count[64]="";
	
	sprintf(count,"iec104pointscnt%s", nvram_safe_get("datasvrchn"));
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if((jmp_pg>=0)&&(jmp_pg<totalpage)) {
		char page[32]="";
		sprintf(page,"%d",jmp_pg);
		nvram_set("page_idx_ptstab", page);
	}
	
}

void next_page_pointstab(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("page_idx_ptstab"));
	page_idx++;
	char devtyp[32]="";
	char count[64]="";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));

	sprintf(count,"iec104pointscnt%s", nvram_safe_get("datasvrchn"));

	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if(page_idx>=totalpage-1) page_idx = totalpage-1;
	char page[32]="";
	sprintf(page,"%d",page_idx);
	nvram_set("page_idx_ptstab", page);
}

void save_opc_ua_cli_dev(webs_t wp)
{
	char *opc_cli_num = websGetVar(wp, "opc_cli_num", "");
	if(strcmp(opc_cli_num,"undefined"))
		nvram_set("opc_dev",opc_cli_num);
	
	
}

void opc_cli_value_set(webs_t wp,char *nvstr, char *opc_cli_num)
{
	char nvname[128]="";
	sprintf(nvname, "%s_%s_%s", nvstr, nvram_safe_get("chn"), opc_cli_num);
	char *nvvalue = websGetVar(wp, nvstr, "");
	nvram_set(nvname, nvvalue);
}
void save_opc_ua_cli(webs_t wp)
{
	char *opc_cli_num = websGetVar(wp, "opc_cli_num", "");
	if(!strcmp(opc_cli_num,"undefined")) return;
	nvram_set("opc_dev",opc_cli_num);
	opc_cli_value_set(wp, "authset", opc_cli_num);
	opc_cli_value_set(wp, "scyset", opc_cli_num);
	opc_cli_value_set(wp, "opc_ua_usr", opc_cli_num);
	opc_cli_value_set(wp, "opc_ua_pwd", opc_cli_num);
	opc_cli_value_set(wp, "opc_ca", opc_cli_num);
	opc_cli_value_set(wp, "opc_key", opc_cli_num);

}
void oneclickclear(webs_t wp)
{
	DIR 			*dir;
	struct dirent	*d;
	char filename[128] = "";
	char dirc[32]="";
	char dirc_tf[32]="";
	char store_mode[64] = "";
	sprintf(store_mode, "store_mode%s", nvram_safe_get("datasvrchn"));
	if(nvram_match(store_mode, "1") || nvram_match(store_mode, "3"))
	{
		strcpy(dirc,"/tmp/root");
		dir = opendir(dirc);
		if (!dir)
		{
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cannot open dir %s", dirc);
			return -1;
		}

		while ((d = readdir(dir)) != NULL)
		{
			if(strstr(d->d_name, "FF_BKDATA_"))
			{
				memset(filename, 0, sizeof(filename));
				sprintf(filename, "%s/%s", dirc, d->d_name);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"filename = %s\n", filename);
				unlink(filename);
			}
		}
		closedir(dir);
	}
	if(nvram_match(store_mode, "2") || nvram_match(store_mode, "3"))
	{
		strcpy(dirc_tf,"/tmp/sda1");
		dir = opendir(dirc_tf);
		if (!dir)
		{
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cannot open dir %s", dirc_tf);
			return -1;
		}

		while ((d = readdir(dir)) != NULL)
		{
			if(strstr(d->d_name, "FF_BKDATA_"))
			{
				memset(filename, 0, sizeof(filename));
				sprintf(filename, "%s/%s", dirc_tf, d->d_name);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"filename = %s\n", filename);
				unlink(filename);
			}
		}
		closedir(dir);
	}
}

void opc_ua_data_create(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"opc_ua_data_create ...");
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));
	char cmd_cnt_s[32]="";
	sprintf(cmd_cnt_s, "tcpdev_cnt%s", chn);
	if(0==atoi(nvram_safe_get(cmd_cnt_s))) return;
	system("killall smtgw;sleep 1;smtgw create");
}

void bacnet_scan(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"bacnet_scan ...");
	nvram_set("web_bacnet_scan","1");
	char nv[64]="";
	sprintf(nv, "tm200_cmd%s", nvram_safe_get("chn"));
	nvram_unset(nv);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	char nvcnt[64]="";
	sprintf(nvcnt, "tm200_cnt%s", nvram_safe_get("chn"));
	nvram_unset(nvcnt);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	system("bacwi");
	char devlist[4096]="";
   	 int devlistlen = 0;
	 
        strcpy(devlist,nvram_safe_get("bacdevlist"));
	devlistlen = strlen(devlist);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");	
	if(devlistlen>0) {
		char *port = devlist;
		char *p;

		while(p=strsep(&port, ",")) {
			char devices[24]="";
			strcpy(devices, p);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"dev elm:%s", devices);
			char cmd[64]="";
			sprintf(cmd, "bacrpm %s 8 %s 76", devices,devices);
			system(cmd);
			
		}
	}
	else {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"bacnet_scan fail!!!");
	}
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	nvram_unset("web_bacnet_scan");
}

int get_last_chn_num()
{
	char word[256]="";
	char *next, *wordlist;
	
	char chnlist[32]="";
	sprintf(chnlist, "chnlist");
	char cmdlist[MAXLEN] = "";
	
	strcpy(cmdlist,nvram_safe_get(chnlist));

	wordlist = cmdlist;

	char chn[10]="";

	foreach(word, wordlist, next) {
		strcpy(chn, word);
	}

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"last chn:%s", chn);
	
	return atoi(chn);
	
}


void del_last_chn_num()
{
	char word[256]="";
	char *next, *wordlist;
	
	char chnlist[32]="";
	sprintf(chnlist, "chnlist");
	char cmdlist[MAXLEN] = "";
	
	strcpy(cmdlist,nvram_safe_get(chnlist));

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"org:%s\n", cmdlist);

	int len = strlen(cmdlist);
	int cnt = get_delimiter_cnt(cmdlist, ' ');
	if(cnt>7) {
		char *p = &cmdlist[len-2];
		char *p0 = p;
		while((*p!=' ')&&(*p!='\0')) p--;

		char tmp[10]="";
		strncpy(tmp, p+1, p0-p);

		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"del:%s\n", tmp);

		smtgw_clean_data_by_chn(tmp);
		
		char newbuf[MAXLEN]="";
		strncpy(newbuf, cmdlist, len-strlen(tmp)-1);

		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"new:%s\n", newbuf);

		nvram_set("chnlist", newbuf);
		smtgw_chncnt_sub();
	}
}

#ifdef HAVE_FF3620220217P3WK
void add_group(webs_t wp)
{
	APP_TRACE("add_group ...");
	int pagecnt = atoi(nvram_safe_get("pointgroupcnt"));
	pagecnt++;
	// if(pagecnt>3) pagecnt = 3;
	char page[64] = "";
	sprintf(page, "%d", pagecnt);
	nvram_set("pointgroupcnt", page);
	nvram_commit();
}

void del_group(webs_t wp)
{
	int chn = atoi(nvram_safe_get("groupchn"));
	int pagecnt = atoi(nvram_safe_get("pointgroupcnt"));
	pagecnt--;
	if (pagecnt < 1)
		pagecnt = 1;
	char page[64] = "";
	sprintf(page, "%d", pagecnt);
	nvram_set("pointgroupcnt", page);

	nvram_set("groupchn", "1");
	nvram_commit();
}
#endif
void add_int(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"add_int ...");
	int pagecnt = atoi(nvram_safe_get("ethcnt"));
	pagecnt++;
	//if(pagecnt>3) pagecnt = 3;
	char page[64]="";
	sprintf(page,"%d", pagecnt);
	nvram_set("ethcnt",page);
	char chn_en[48]="";
	sprintf(chn_en, "chn_en%d", pagecnt+6);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"set %s=0", chn_en);
	nvram_set(chn_en, "0");
	char rtuontcp[24]="";
	sprintf(rtuontcp,"rtuontcp%d", pagecnt+6);
	nvram_set(rtuontcp, "0");

	int newchn = get_last_chn_num()+1;
	char chnstr[24]="";
	sprintf(chnstr,"%d", newchn);

	char chnlist[MAXLEN]="";
	strcpy(chnlist, nvram_safe_get("chnlist"));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cur chnlist:%s", chnlist);
	strcat(chnlist, chnstr);
	strcat(chnlist, " ");
	nvram_set("chnlist", chnlist);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"new chnlist:%s", chnlist);
	smtgw_chncnt_add();
	nvram_commit();
}

void del_int(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"del_int ...");
	int chn = atoi(nvram_safe_get("chn"));
	int pagecnt = atoi(nvram_safe_get("ethcnt"));
	pagecnt--;
	if(pagecnt<1) pagecnt = 1;
	char page[64]="";
	sprintf(page,"%d", pagecnt);
	nvram_set("ethcnt",page);
	char chn_en[48]="";
	sprintf(chn_en, "chn_en%d", pagecnt+7);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"set %s=0", chn_en);
	
	nvram_set(chn_en, "0");
	nvram_set("chn", "7");
	del_last_chn_num();
	nvram_commit();
}

//#if defined(HAVE_MDBS_SMS)||defined(HAVE_FF_MQTT)||defined(HAVE_AK_MQTT)
#if 1
void edit_sms_alarm_threshold(webs_t wp, unsigned char type)
{
	char name[64]="";
	char count[64]="";

	sprintf(count,"alram_thresh_cnt");
	sprintf(name,"alram_thresh_list");
	
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int pointcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
	
	if(wleasenum > 0)
	{
		for (i = 0; i < wleasenum; i++) {
			char devid[DATA_ID_LEN]="";
			char devip[64]="";
			char devport[64]="";
			
			sprintf(devid, "threshid%d", i);
			sprintf(devip, "threshval%d", i);
			
			char *pt_devid = websGetVar(wp, devid, "");
			char *pt_devip = websGetVar(wp, devip, "");
			
			if(type==CMD_DEL) {
				char index[32]="";
				sprintf(index,"idx_thresh_%d", i);
				char *pt_idx = websGetVar(wp, index, "");
				int id = atoi(pt_idx);
				if(id == 1) {
					continue;
				}
			}
			strcat(wleases, pt_devid);
			strcat(wleases, ",");
			strcat(wleases, pt_devip);
//#if defined(HAVE_FF_MQTT)||defined(HAVE_AK_MQTT)
			char rules[64]="";
			sprintf(devip, "threshrule%d", i);
			char *pt_rules = websGetVar(wp, devip, "");
			strcat(wleases, ",");
			strcat(wleases, pt_rules);
//#endif
			strcat(wleases, " ");
			pointcnt++;
		}
		nvram_set(name, wleases);
		char cntstr[24]="";
		sprintf(cntstr, "%d", pointcnt);
		nvram_set(count, cntstr);
	}
	nvram_commit();
	free(wleases);
}

void del_sms_alarm_threshold(webs_t wp)
{
	edit_sms_alarm_threshold(wp, CMD_DEL);
}

void save_sms_alarm_threshold(webs_t wp)
{
	edit_sms_alarm_threshold(wp, CMD_SAVE);
}

void add_sms_alarm_threshold(webs_t wp)
{
	char word[256]="";
	char *next, *wordlist;
	int count = 0;
	
	char name[64]="";
	char num[64]="";

	sprintf(num,"alram_thresh_cnt");
	sprintf(name,"alram_thresh_list");
	
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) {
		wordlist = nvram_safe_get(name);
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	
	nvram_commit();
	return;		
}


#endif

void save_numcmp_dataid(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	char *pt_id = websGetVar(wp, "dataid_val", "");
	nvram_set("dataid", pt_id);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"dataid:%s", pt_id);
}

void save_numcmp(webs_t wp)
{
	
	char *pt_id = websGetVar(wp, "dataid_val", "");
	char dataidval[DATA_ID_LEN] = "";
	operation_dataid_switch(pt_id, dataidval);
	nvram_set("dataid", dataidval);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"dataid:%s", dataidval);
	char *pt_type = websGetVar(wp, "operation_type", "");
#ifdef HAVE_FF6620231109EUWD
	char *pt_devname = websGetVar(wp, "devname_val", "");
	char devnameval[DATA_ID_LEN] = "";
	nvram_set("devname", pt_devname);
	APP_TRACE("[%s](%d)devname:%s", __func__, __LINE__, pt_devname);
#endif
	char operation[10]="";
	strcpy(operation, pt_type);
	char name[64]="";
	char count[64]="";

	sprintf(count,"numcompt_cnt");
	sprintf(name,"numcompt");

	char cmdtmp[MAXLEN]="";
	char cmdtmp1[MAXLEN]="";
		
	data_get(name, cmdtmp, sizeof(cmdtmp));
	char word[256]="";
	char *next, *wordlist=cmdtmp;
	foreach(word, wordlist, next) {
		char tmp[128]="";
		strcpy(tmp, word);
		char *port = tmp;
		char dataname[DATA_ID_LEN]="";

		char upper_limit[256] = "";
		char lower_limit[24] = "";
		char upper_scale[24] = "";
		char lower_scale[24] = "";

		if(!strcmp(operation,"1")) {
			strcpy(upper_limit, websGetVar(wp, "upper_limit", ""));
			strcpy(lower_limit, websGetVar(wp, "lower_limit", ""));
			strcpy(upper_scale, websGetVar(wp, "scale_upper", ""));
			strcpy(lower_scale, websGetVar(wp, "scale_lower", ""));
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"upper_limit:%s", upper_limit);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"lower_limit:%s", lower_limit);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"upper_scale:%s", upper_scale);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"lower_scale:%s", lower_scale);
		}
		else if (!strcmp(operation, "0"))
		{
			strcpy(upper_limit, websGetVar(wp, "gain", ""));
			strcpy(lower_limit, websGetVar(wp, "offset", ""));
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"gain:%s", upper_limit);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"offset:%s", lower_limit);
		}
		else if (!strcmp(operation, "2"))
		{
			strcpy(upper_limit, websGetVar(wp, "custom", ""));
			APP_TRACE("custom:%s", upper_limit);
		}
#ifdef HAVE_FF0820220318C0QL_ROUERT
		else if (!strcmp(operation, "3"))
		{
			strcpy(upper_limit, websGetVar(wp, "threshold_condition", ""));
			strcpy(lower_limit, websGetVar(wp, "threshold", ""));
			strcpy(upper_scale, websGetVar(wp, "fixed_value", ""));
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"threshold_condition:%s", upper_limit);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"threshold:%s", lower_limit);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"fixed_value:%s", upper_scale);
		}
#endif	
#ifdef HAVE_FF6620231109EUWD
		char devname[DATA_ID_LEN] = "";
		strcpy(devname, strsep(&port, ","));
#endif	
		strcpy(dataname, strsep(&port, ","));
#ifdef HAVE_FF6620231109EUWD
		if (nvram_match("dataid", dataname) && nvram_match("devname", devname))
#else
		if (nvram_match("dataid", dataname))
#endif
		{

			char datatype[64] = "";
			char rpplc[10] = "";

			strcpy(datatype, strsep(&port, ","));
			strcpy(rpplc, strsep(&port, ","));
#ifdef HAVE_FF6620231109EUWD
			strcat(cmdtmp1, devname);
			strcat(cmdtmp1, ",");
#endif
			strcat(cmdtmp1, dataname);
			strcat(cmdtmp1, ",");
			strcat(cmdtmp1, datatype);
			strcat(cmdtmp1, ",");
			strcat(cmdtmp1, rpplc);
			strcat(cmdtmp1, ",");
			strcat(cmdtmp1, operation);
			strcat(cmdtmp1, ",");
			strcat(cmdtmp1, upper_limit);
			strcat(cmdtmp1, ",");
			strcat(cmdtmp1, lower_limit);
			strcat(cmdtmp1, ",");
			strcat(cmdtmp1, upper_scale);
			strcat(cmdtmp1, ",");
			strcat(cmdtmp1, lower_scale);

			strcat(cmdtmp1, " ");
			//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"ss:%s", cmdtmp1);
			
		}else {
			strcat(cmdtmp1, word);
			strcat(cmdtmp1, " ");
		}

		
		
			
	}
	data_set(name, cmdtmp1);
	
}

void edit_ncpcmd(webs_t wp, unsigned char type)
{
	char name[64]="";
	char count[64]="";

	sprintf(count,"numcompt_cnt");
	sprintf(name,"numcompt");
	reset_ncp_page(count);
	char *wln = nvram_safe_get(count);
	
	if (wln == NULL || strlen(wln) == 0)
		return;
	int wleasenum = atoi(wln);

	if (wleasenum == 0)
		return;
	char *wleases;
	int i;
	int lastcnt = 0;

	wleases = (char *)safe_malloc((140 * wleasenum) + 1+DATA_ID_LEN);
	memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);

	int page_idx = atoi(nvram_safe_get("page_idx_ncp"));
	
	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if(up>wleasenum) up = wleasenum;
	int cmd_cnt = 0;
	if(wleasenum > 0)
	{
		char cmdtmp[MAXLEN]="";
		char cmdtmp1[MAXLEN]="";
		data_get(name, cmdtmp, sizeof(cmdtmp));
		char word[256]="";
		char *next, *wordlist=cmdtmp;
		foreach(word, wordlist, next) {
			
			cmd_cnt++;
			if ((cmd_cnt>down)&&(cmd_cnt<=up)) {

				char tmp[128]="";
				strcpy(tmp, word);
				char tmp1[256] = "";
				char tmp2[24] = "";
				char tmp3[24] = "";
				char tmp4[24] = "";
				char tmp5[24] = "";
				char *port = tmp;
#ifdef HAVE_FF6620231109EUWD
				strsep(&port, ",");
#endif
				strsep(&port, ",");
				strsep(&port, ",");
				strsep(&port, ",");
				strcpy(tmp1, strsep(&port, ","));
				strcpy(tmp2, strsep(&port, ","));
				strcpy(tmp3, strsep(&port, ","));
				strcpy(tmp4, strsep(&port, ","));
				strcpy(tmp5, strsep(&port, ","));

				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"tmp1:%s,tmp2:%s,tmp3:%s,tmp4:%s,tmp5:%s", tmp1, tmp2, tmp3, tmp4, tmp5);
			
				i = cmd_cnt-1;
				char dataname[DATA_ID_LEN]="";
				char datatype[DATA_ID_LEN]="";
				char rpplcval[24]="";
				
				sprintf(dataname, "ncpid%d", i);
				sprintf(datatype, "ncptp%d", i);
				sprintf(rpplcval, "plcrp_enb%d", i);
#ifdef HAVE_FF6620231109EUWD
				char devname[DATA_ID_LEN] = "";
				sprintf(devname, "ncpdevname%d", i);
#endif
				if (type == CMD_DEL)
				{

					char index[32] = "";

					sprintf(index, "idx_ncp_%d", i);

					char *pt_idx = websGetVar(wp, index, "");
					int id = atoi(pt_idx);
					if (id == 1)
					{
						continue;
					}
				}
				
				
				char *pt_id = websGetVar(wp, dataname, "");
				char *pt_tp = websGetVar(wp, datatype, "");
				char *pt_rp = websGetVar(wp, rpplcval, "");
#ifdef HAVE_FF6620231109EUWD
				char *pt_devname = websGetVar(wp, devname, "");
				strcat(wleases, pt_devname);
				strcat(wleases, ",");
#endif
				// if(have_spaces(pt_id)) continue;
				if (have_spaces(pt_id))
				{
					opc_ua_have_special_char(pt_id);
				}
				strcat(wleases, pt_id);
				strcat(wleases, ",");
				strcat(wleases, pt_tp);
				strcat(wleases, ",");
				strcat(wleases, pt_rp);
				strcat(wleases, ",");
				strcat(wleases, tmp1);
				strcat(wleases, ",");
				strcat(wleases, tmp2);
				strcat(wleases, ",");
				strcat(wleases, tmp3);
				strcat(wleases, ",");
				strcat(wleases, tmp4);
				strcat(wleases, ",");
				strcat(wleases, tmp5);

				strcat(wleases, " ");
				lastcnt++;
				strcat(cmdtmp1, wleases);
				memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
			}
			else {
				strcat(cmdtmp1, word);
				strcat(cmdtmp1, " ");
				lastcnt++;
			}
		}
		
		while(cmd_cnt<wleasenum){
				cmd_cnt++;
				if ((cmd_cnt>down)&&(cmd_cnt<=up)) {
					i = cmd_cnt-1;
					char dataname[DATA_ID_LEN]="";
					char datatype[DATA_ID_LEN]="";
				char rpplcval[24] = "";
#ifdef HAVE_FF6620231109EUWD
				char devname[DATA_ID_LEN] = "";
				sprintf(devname, "ncpdevname%d", i);
#endif
				sprintf(dataname, "ncpid%d", i);
					sprintf(datatype, "ncptp%d", i);
					sprintf(rpplcval, "plcrp_enb%d",i);

					if(type==CMD_DEL) {
						char index[32]="";

						sprintf(index,"idx_ncp_%d", i);
						
						char *pt_idx = websGetVar(wp, index, "");
						int id = atoi(pt_idx);
						if(id == 1) {
							continue;
						}
					}
					
					char *pt_id = websGetVar(wp, dataname, "");
					char *pt_tp = websGetVar(wp, datatype, "");
				char *pt_rp = websGetVar(wp, rpplcval, "");
#ifdef HAVE_FF6620231109EUWD
				char *pt_devname = websGetVar(wp, devname, "");
				strcat(wleases, pt_devname);
				strcat(wleases, ",");
#endif
					//if(have_spaces(pt_id)) continue;
					if(have_spaces(pt_id)) {
						opc_ua_have_special_char(pt_id);
					}
					strcat(wleases, pt_id);
					strcat(wleases, ",");
					strcat(wleases, pt_tp);
					strcat(wleases, ",");
					strcat(wleases, pt_rp);
#ifdef HAVE_ROUERT_FF78500000043BF6
					strcat(wleases, "0");
					strcat(wleases, ",");
#endif					
					strcat(wleases, ",");
					strcat(wleases, "0");
					strcat(wleases, ",");
					strcat(wleases, "");
					strcat(wleases, ",");
					strcat(wleases, "");
					strcat(wleases, ",");
					strcat(wleases, "");
					strcat(wleases, ",");
					strcat(wleases, "");
				
					strcat(wleases, " ");
					lastcnt++;
					strcat(cmdtmp1, wleases);
					memset(wleases, 0, (140 * wleasenum) + 1+DATA_ID_LEN);
				}
			else
			{
#ifdef HAVE_FF6620231109EUWD
				strcat(cmdtmp1, ",,,0,,,,,,, ");
#else
				strcat(cmdtmp1, ",,0,,,,,,, ");
#endif
				lastcnt++;
			}
				
		}
		
		data_set(name, cmdtmp1);
		//set_plc_data(name, page_idx, wleases, lastcnt);
		if(type==CMD_DEL) {
			char lastcount[20]="";
			sprintf(lastcount, "%d", lastcnt);
			nvram_set(count,lastcount);
			int totalpage = lastcnt/MAXNUM+(lastcnt%MAXNUM==0?0:1);
			if(lastcnt==0) totalpage = 1;
			if(page_idx+1>totalpage) {
				unsigned char page[32]="";
				sprintf(page, "%d", page_idx-1);
				nvram_set("page_idx_ncp", page);
			}
		}
	}
	nvram_commit();
	free(wleases);
}

void del_ncpcmd(webs_t wp)
{
	edit_ncpcmd(wp, CMD_DEL);
}

void save_ncpcmd(webs_t wp)
{
	edit_ncpcmd(wp, CMD_SAVE);
#ifdef HAVE_FF62544000149B8B
	EVENT_RECORD("%s|%s|配置网关应用数值运算操作.\n", nvram_default_get("http_client_ip", "NONE"), nvram_default_get("http_client_mac", "NONE"));
#endif
}

void add_ncpcmd(webs_t wp)
{
	char word[256]="";
	char *next;
	char wordlist[MAXLEN]="";
	int count = 0;
	
	char name[64]="";
	char num[64]="";

	sprintf(num,"numcompt_cnt");
	sprintf(name,"numcompt");
	
	int realcount = atoi(nvram_safe_get(num));

	if (realcount == 0) {
		data_get(name, wordlist, sizeof(wordlist));
		foreach(word, wordlist, next) {
			count++;
		}
		realcount = count;
	}
	realcount++;
	char var[32]="";

	sprintf(var, "%d", realcount);
	nvram_set(num, var);
	
	nvram_commit();
}

void front_page_ncp(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("page_idx_ncp"));
	page_idx--;
	if(page_idx<0) page_idx = 0;

	char page[32]="";
	sprintf(page,"%d",page_idx);
	nvram_set("page_idx_ncp", page);
}

void jmp_page_ncp(webs_t wp)
{
	char *jmp = websGetVar(wp, "jmp", NULL);
	int jmp_pg = atoi(jmp)-1;
	char devtyp[32]="";
	char count[64]="";
	
	sprintf(count,"numcompt_cnt");
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if((jmp_pg>=0)&&(jmp_pg<totalpage)) {
		char page[32]="";
		sprintf(page,"%d",jmp_pg);
		nvram_set("page_idx_ncp", page);
	}
	
}

void next_page_ncp(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("page_idx_ncp"));
	page_idx++;

	char count[64]="";
	sprintf(count,"numcompt_cnt");

	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if(page_idx>=totalpage-1) page_idx = totalpage-1;
	char page[32]="";
	sprintf(page,"%d",page_idx);
	nvram_set("page_idx_ncp", page);
}

#ifdef HAVE_FF6620231109EUWD
void second_pqmtc_front_page_datastat(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("second_pqmtc_page_idx_stat"));
	page_idx--;
	if (page_idx < 0)
		page_idx = 0;

	char page[32] = "";
	sprintf(page, "%d", page_idx);
	nvram_set("second_pqmtc_page_idx_stat", page);
}

void second_pqmtc_jmp_page_datastat(webs_t wp)
{
	char *jmp = websGetVar(wp, "jmp", NULL);
	int jmp_pg = atoi(jmp) - 1;
	char devtyp[32] = "";
	char count[64] = "";
	sprintf(count, "second_pqmtc_datacnt");
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt / MAXNUM + (maxcnt % MAXNUM == 0 ? 0 : 1);
	if ((jmp_pg >= 0) && (jmp_pg < totalpage))
	{
		char page[32] = "";
		sprintf(page, "%d", jmp_pg);
		nvram_set("second_pqmtc_page_idx_stat", page);
	}
}

void second_pqmtc_next_page_datastat(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("second_pqmtc_page_idx_stat"));
	page_idx++;
	char devtyp[32] = "";
	char count[64] = "";

	sprintf(count, "second_pqmtc_datacnt");

	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt / MAXNUM + (maxcnt % MAXNUM == 0 ? 0 : 1);
	if (page_idx >= totalpage - 1)
		page_idx = totalpage - 1;
	char page[32] = "";
	sprintf(page, "%d", page_idx);
	nvram_set("second_pqmtc_page_idx_stat", page);
}

void pqmtc_front_page_datastat(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("pqmtc_page_idx_stat"));
	page_idx--;
	if (page_idx < 0)
		page_idx = 0;

	char page[32] = "";
	sprintf(page, "%d", page_idx);
	nvram_set("pqmtc_page_idx_stat", page);
}

void pqmtc_jmp_page_datastat(webs_t wp)
{
	char *jmp = websGetVar(wp, "jmp", NULL);
	int jmp_pg = atoi(jmp) - 1;
	char devtyp[32] = "";
	char count[64] = "";
	sprintf(count, "pqmtc_datacnt");
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt / MAXNUM + (maxcnt % MAXNUM == 0 ? 0 : 1);
	if ((jmp_pg >= 0) && (jmp_pg < totalpage))
	{
		char page[32] = "";
		sprintf(page, "%d", jmp_pg);
		nvram_set("pqmtc_page_idx_stat", page);
	}
}

void pqmtc_next_page_datastat(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("pqmtc_page_idx_stat"));
	page_idx++;
	char devtyp[32] = "";
	char count[64] = "";

	sprintf(count, "pqmtc_datacnt");

	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt / MAXNUM + (maxcnt % MAXNUM == 0 ? 0 : 1);
	if (page_idx >= totalpage - 1)
		page_idx = totalpage - 1;
	char page[32] = "";
	sprintf(page, "%d", page_idx);
	nvram_set("pqmtc_page_idx_stat", page);
}
#endif
#ifdef HAVE_DATA_PAGING

void front_page_datastat(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("page_idx_stat"));
	page_idx--;
	if(page_idx<0) page_idx = 0;

	char page[32]="";
	sprintf(page,"%d",page_idx);
	nvram_set("page_idx_stat", page);
}

void jmp_page_datastat(webs_t wp)
{
	char *jmp = websGetVar(wp, "jmp", NULL);
	int jmp_pg = atoi(jmp)-1;
	char devtyp[32]="";
	char count[64]="";
	sprintf(count,"datacnt");
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if((jmp_pg>=0)&&(jmp_pg<totalpage)) {
		char page[32]="";
		sprintf(page,"%d",jmp_pg);
		nvram_set("page_idx_stat", page);
	}
	
}

void next_page_datastat(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("page_idx_stat"));
	page_idx++;
	char devtyp[32]="";
	char count[64]="";

	sprintf(count,"datacnt");

	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if(page_idx>=totalpage-1) page_idx = totalpage-1;
	char page[32]="";
	sprintf(page,"%d",page_idx);
	nvram_set("page_idx_stat", page);
}
#endif
#ifdef HAVE_FF62511000835C60
void task_intsel_change( webs_t wp )
{
	char *taskchn = websGetVar( wp, "taskchn", NULL );
	unsigned char taskchn_str[32] = "";
	sprintf(taskchn_str, "taskchn%s", nvram_safe_get("datasvrchn"));
	nvram_set( taskchn_str, taskchn );
}
#endif
#ifdef HAVE_FF31202212028ET4
void FF31202212028ET4_front_page_datastat(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("FF31202212028ET4_page_idx_stat"));
	page_idx--;
	if(page_idx<0) page_idx = 0;

	char page[64]="";
	sprintf(page,"%d",page_idx);
	nvram_set("FF31202212028ET4_page_idx_stat", page);
}

void FF31202212028ET4_jmp_page_datastat(webs_t wp)
{
	char *jmp = websGetVar(wp, "FF31202212028ET4_jmp", NULL);
	int jmp_pg = atoi(jmp)-1;
	char count[64]="";
	sprintf(count,"FF31202212028ET4_datacnt");
	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if((jmp_pg>=0)&&(jmp_pg<totalpage)) 
	{
		char page[64]="";
		sprintf(page,"%d",jmp_pg);
		nvram_set("FF31202212028ET4_page_idx_stat", page);
	}
	
}

void FF31202212028ET4_next_page_datastat(webs_t wp)
{
	int page_idx = atoi(nvram_safe_get("FF31202212028ET4_page_idx_stat"));
	page_idx++;
	char count[64]="";
	sprintf(count,"FF31202212028ET4_datacnt");

	int maxcnt = atoi(nvram_safe_get(count));
	int totalpage = maxcnt/MAXNUM+(maxcnt%MAXNUM==0?0:1);
	if(page_idx>=totalpage-1) page_idx = totalpage-1;
	char page[64]="";
	sprintf(page,"%d",page_idx);
	nvram_set("FF31202212028ET4_page_idx_stat", page);
}
#endif
