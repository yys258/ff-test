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
#include "widget.h"
#include "../../plctype.h"
#include "../../center_pro.h"
#include "point_tab.h"

void ej_nvram_get_chn(webs_t wp, int argc, char_t ** argv)
{
        char *chn = nvram_safe_get("chn");
        char arg0[64] = "";
        sprintf(arg0,"%s%s",argv[0], chn);
        websWrite(wp, "%s", nvram_safe_get(arg0));
}

void ej_nvram_get_svrchn(webs_t wp, int argc, char_t ** argv)
{
        char *chn = nvram_safe_get("datasvrchn");
        char arg0[64] = "";
        sprintf(arg0,"%s%s",argv[0], chn);
        websWrite(wp, "%s", nvram_safe_get(arg0));
}

void ej_nvram_get_opc_ua(webs_t wp, int argc, char_t ** argv)
{
	char *chn = nvram_safe_get("chn");
	char *opc_dev = nvram_safe_get("opc_dev");
       char arg0[64] = "";
       sprintf(arg0,"%s_%s_%s",argv[0], chn, opc_dev);
       websWrite(wp, "%s", nvram_safe_get(arg0));
}

void ej_datasvrcnt(webs_t wp, int argc, char_t ** argv)
{
	char *cnt = "5";
#ifdef HAVE_TEN_CENTER_SMTGW
        cnt = "10";
#endif
#ifdef  HAVE_SW
	cnt = "8";
#endif
	websWrite(wp, "%s", cnt);
}

void ej_nvram_get_menu_tabidx(webs_t wp, int argc, char_t ** argv)
{
	char *chn = nvram_safe_get("chn");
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
		if(!strcmp(word, chn)) {
			break;
		}
	}

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"get idx:%d, chn:%s", cnt, chn);
       websWrite(wp, "%d", cnt);
}

void ej_show_form_head(webs_t wp, int argc, char_t ** argv)
{
	if(nvram_match("import_index","1")) {
		websWrite(wp, "<form name=\"firmware\" method=\"post\" action=\"numcmpt_import.cgi\" enctype=\"multipart/form-data\">");
	}
	else {
		websWrite(wp, "<form name=\"firmware\" method=\"post\" action=\"points_list.cgi\" enctype=\"multipart/form-data\">");
	}
	
}

void ej_show_cancel_back(webs_t wp, int argc, char_t ** argv)
{
	if(nvram_match("import_index","1")) {
		websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" name=\\\"close_button\\\"   value=\\\"\" + sbutton.cancel+ \"\\\" onclick=\\\"window.location.href='/numcompt_v25.asp'\\\" />\");\n");
	}
	else {
		websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\"  name=\\\"close_button\\\"  value=\\\"\" + sbutton.cancel + \"\\\" onclick=\\\"window.location.href='/collsvr.asp'\\\" />\");\n");
	}
	nvram_unset("import_index");
}

void ej_nvram_selected_opc_ua_js(webs_t wp,int argc, char_t ** argv)
{
#ifndef FASTWEB
        if (argc < 2) ;
        {
                websError(wp, 400, "Insufficient args\n");
                return;
        }
#endif
        char *chn = nvram_safe_get("chn");
	 char *opc_dev = nvram_safe_get("opc_dev");
        char arg0[64] = "";
        sprintf(arg0,"%s_%s_%s",argv[0], chn, opc_dev);
        if (nvram_match(arg0, argv[1])) {
                websWrite(wp, "selected=\\\"selected\\\"");
        }
}

void ej_nvram_selected_chn_js(webs_t wp,int argc, char_t ** argv)
{
#ifndef FASTWEB
        if (argc < 2) ;
        {
                websError(wp, 400, "Insufficient args\n");
                return;
        }
#endif
        char *chn = nvram_safe_get("chn");
        char arg0[64] = "";
        sprintf(arg0,"%s%s",argv[0], chn);
        if (nvram_match(arg0, argv[1])) {
                websWrite(wp, "selected=\\\"selected\\\"");
        }
}

void ej_nvram_selected_com_js(webs_t wp,int argc, char_t ** argv)
{
#ifndef FASTWEB
        if (argc < 2) ;
        {
                websError(wp, 400, "Insufficient args\n");
                return;
        }
#endif
        char *chn = nvram_safe_get("comidx_101");
        char arg0[64] = "";
        sprintf(arg0,"com_%s%s",argv[0], chn);
        if (nvram_match(arg0, argv[1])) {
                websWrite(wp, "selected=\\\"selected\\\"");
        }
}

void ej_nvram_checked_chn(webs_t wp, int argc, char_t ** argv)
{

#ifdef FASTWEB
        if (argc < 2) {
                websError(wp, 400, "Insufficient args\n");
                return;
        }
#endif
        char *chn = nvram_safe_get("chn");
        char arg0[64] = "";
        sprintf(arg0,"%s%s",argv[0], chn);
        if (nvram_match(arg0, argv[1])) {
                websWrite(wp, "checked=\"checked\"");
        }

        return;
}

void  ej_nvram_else_match_chn(webs_t wp, int argc, char_t ** argv)
{

#ifndef FASTWEB
        if (argc < 4) {
                websError(wp, 400, "Insufficient args\n");
                return;
        }
#endif
        char *chn = nvram_safe_get("chn");
		
        char arg0[64] = "";
        sprintf(arg0,"%s%s",argv[0], chn);
        if (nvram_match(arg0, argv[1]))
                websWrite(wp, argv[2]);
        else
                websWrite(wp, argv[3]);

        return;
}

void  ej_nvram_else_match_svrchn(webs_t wp, int argc, char_t ** argv)
{

#ifndef FASTWEB
        if (argc < 4) {
                websError(wp, 400, "Insufficient args\n");
                return;
        }
#endif
        char *chn = nvram_safe_get("datasvrchn");
		
        char arg0[64] = "";
        sprintf(arg0,"%s%s",argv[0], chn);
        if (nvram_match(arg0, argv[1]))
                websWrite(wp, argv[2]);
        else
                websWrite(wp, argv[3]);

        return;
}
#if defined(HAVE_FF3720200314Q0LX_WX)||defined(HAVE_FF2820220530I7RW)
void ej_show_http_token(webs_t wp)
{
    char http_token[48]="";
	sprintf(http_token, "http_token%s", nvram_safe_get("datasvrchn"));
    websWrite(wp, "<div class=\"setting\" id=\"id_http_token\">");
	websWrite(wp, "<div class=\"label\">Token</div>");
	websWrite(wp, "<textarea rows=\"4\" placeholder=\"The text box supports a maximum of 128 bytes.\" cols=\"80\" name=\"http_token\" maxlength=\"128\">%s</textarea>", nvram_safe_get(http_token));
	websWrite(wp, "</div>");
}
#endif

void ej_get_plc_data_count(webs_t wp)
{
	char count[32]="";
	get_plc_count(count);
	websWrite(wp, nvram_default_get(count,"0"));
}

void get_plc_type_str(char *devtyp, char *plcstr)
{
	typedef struct plc_str {
		unsigned int devtyp;
		unsigned char plcstr[64];
	}plc_str_t;

	plc_str_t plc[]={
		{PLC_MDBS_RTU, "ModbusRtu"},
		{PLC_S7_200_PPI, "S7-200-PPI"},
		{PLC_S7_300_MPI, "S7-300-MPI"},
		{PLC_S7_300_TCP, "S7-300-TCP"},
		{PLC_S7_SMT200, "S7-200-SMART"},
		{PLC_S7_SMT200_TCP, "S7-200-SMART"},
		{PLC_S7_1200, "S7-1200-TCP"},
		{PLC_FX1S, "FX0-FX1-FX2"},
		{PLC_IEC_101_MASTER, "101"},
		{PLC_IEC_104_MASTER, "104"},
		{PLC_DLT645_2007, "DLT645-2007"},
		{PLC_DLT645_1997, "DLT645_1997"},
		{PLC_MDBS_TCP, "ModbusTCP"},
		{PLC_LS_XGB_CNET, "LS_XGB_CNET"},
		{PLC_LS_XGB_CNET_TCP, "LS_XGB_CNET"},
		{PLC_TM200, "Schneider_mdbs_rtu"},
		{PLC_TM200_TCP, "Schneider_mdbs_tcp"},
		{PLC_HOLLYSYS_LK220, "hollysys(LK220)"},
		{PLC_HOLLYSYS_LK220_TCP, "hollysys(LK220)"},
		{PLC_HOLLYSYS_LK210, "hollysys(LK210)"},
		{PLC_HOLLYSYS_LK210_TCP, "hollysys(LK210)"},
		{PLC_THINGET_XD_XL, "THINGET_XD_XL"},
		{PLC_THINGET_XD_XL_TCP, "THINGET_XD_XL"},
		{PLC_THINGET_XC, "THINGET_XC"},
		{PLC_THINGET_XC_TCP, "THINGET_XC_TCP"},
		{PLC_HAIWELL_MDBS_ASCII, "HAIWELL_ASCII"},
		{PLC_HAIWELL_MDBS_RTU, "HAIWELL_RTU"},
		{PLC_FX3U_3G, "FX3U_3G"},
		{PLC_FX5U, "FX5U"},
		{PLC_MITSUBSHI_MELSEC_ETHBIN, "Mitsubshi Melsec EthBin"},
		{PLC_MITSUBSHI_MELSEC_ETHASCII, "Mitsubishi Melsec EthASCII"},
		{PLC_DELTA_DVP, "Delta Dvp"},
		{PLC_INVANCE_H1UH2U_RTU, "INOVANCE_H1UH2U_RTU"},
		{PLC_INVANCE_H1UH2U_TCP, "INOVANCE_H1UH2U_TCP"},
		{PLC_INVANCE_H3U_RTU, "INOVANCE_H3U_RTU"},
		{PLC_INVANCE_H3U_TCP, "INOVANCE_H3U_TCP"},
		{PLC_INVANCE_H5U_RTU, "INOVANCE_H5U_RTU"},
		{PLC_INVANCE_H5U_TCP, "INOVANCE_H5U_TCP"},
		{PLC_MITSUBISHI_Q02, "MITSUBISHI_Q02"},
		{PLC_OPC_UA, "OPC_UA"},
		{PLC_DNP3, "DNP3.0"},
		{PLC_M_BUS, "CJT188"},
		{PLC_OMRON_CS_CJ, "OMRON_CJ_CS"},
		{PLC_OMRON_CS_CJ_TCP, "OMRON_CJ_CS_TCP"},
		{PLC_OMRON_CV, "OMRON_CV"},
		{PLC_PANASONIC_FPX, "PANASONIC_FPX"},
		{PLC_PANASONIC_FPX_ETH, "PANASONIC_FPX_ETH"},
		{PLC_KEWEI_LP_MDBSRTU, "KEWEI_LP_MDBSRTU"},
		{PLC_KEWEI_LP, "KEWEI_LP"},
		{PLC_FATEK, "FATEK"},
		{PLC_DELTA_DVP_MDBSTCP, "DELTA_DVP_MDBSTCP"},
		{PLC_FX3U_ETH, "FX3U_ETH"},
		{PLC_DELTA_AS228T_TCP, "DELTA_AS228T_TCP"},
		{PLC_MITSUBISHI_Q02U, "MITSUBISHI_Q02U"},
		{PLC_MITSUBISHI_MELSEC4C_QL, "MITSUBISHI_MELSEC4C_QL"},
		{PLC_MDBS_ASCII, "ModbusAscii"},
		{PLC_BACNET, "BACNET"},
		{PLC_ROCKWELL_MIRCOLOGIX, "PLC_ROCKWELL_MIRCOLOGIX"},
		{PLC_PROFINET, "PROFINET"},
#ifdef HAVE_FF6620231109EUWD
		{PLC_PQMTC, "电能质量监测终端通讯"},
#elif HAVE_FF052023111658JO
		{PLC_SNMP, "SNMP"},
#endif
	};

	int plc_cnt = sizeof(plc)/sizeof(plc[0]);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"plc cnt:%d", plc_cnt);
	int i=0;

	for(;i<plc_cnt;i++) {
		plc_str_t *p = &plc[i];
		if(smtgw_nv_match_int(devtyp,p->devtyp)) {
			sprintf(plcstr, p->plcstr);
			return 0;
		}
	}

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"plc type %s unkown!!!", devtyp);
	
}


int isdisplay(int cnt, int realcount)
{
#ifdef HAVE_SMTGW_NEW_WEB
	int page_idx = atoi(nvram_safe_get("page_idx"));
	int totalpage = realcount /MAXNUM+(realcount %MAXNUM==0?0:1);
	if(page_idx+1>totalpage) {
		page_idx = 0;
	}
	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if((cnt>down)&&(cnt<=up)) {
		if(cnt==down+1) {
			char index_st[64]="";
			sprintf(index_st, "%d", cnt);
			nvram_set("index_start",index_st);
		}
		
		char index_ed[64]="";
		sprintf(index_ed, "%d", cnt);
		nvram_set("index_end",index_ed);
		
		return 1;
	}
	else 
		return 0;
#else
	return 1;
#endif
}

int isdisplay_ptstab(int cnt, int realcount)
{

	int page_idx = atoi(nvram_safe_get("page_idx_ptstab"));
	int totalpage = realcount /MAXNUM+(realcount %MAXNUM==0?0:1);
	if(page_idx+1>totalpage) {
		page_idx = 0;
	}
	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if((cnt>down)&&(cnt<=up)) {
		if(cnt==down+1) {
			//char index_st[64]="";
			//sprintf(index_st, "%d", cnt);
			//nvram_set("index_start",index_st);
		}
		
		//char index_ed[64]="";
		//sprintf(index_ed, "%d", cnt);
		//nvram_set("index_end",index_ed);
		
		return 1;
	}
	else 
		return 0;

}


int isdisplay_ncp(int cnt, int realcount)
{

	int page_idx = atoi(nvram_safe_get("page_idx_ncp"));
	int totalpage = realcount /MAXNUM+(realcount %MAXNUM==0?0:1);
	if(page_idx+1>totalpage) {
		page_idx = 0;
	}
	int down = page_idx*MAXNUM;
	int up = (page_idx+1)*MAXNUM;
	if((cnt>down)&&(cnt<=up)) {
		if(cnt==down+1) {
			char index_st[64]="";
			sprintf(index_st, "%d", cnt);
			nvram_set("index_start",index_st);
		}
		
		char index_ed[64]="";
		sprintf(index_ed, "%d", cnt);
		nvram_set("index_end",index_ed);
		
		return 1;
	}
	else 
		return 0;

}

void get_cur_page_cnt(int *curpage, int *totalpage, char *count)
{
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));
	char cmd_cnt_s[48]="";
	sprintf(cmd_cnt_s, "%s%s", count, chn);
	int totalcnt = atoi(nvram_safe_get(cmd_cnt_s));
	*curpage = atoi(nvram_safe_get("page_idx"))+1;
	*totalpage = totalcnt/MAXNUM+(totalcnt%MAXNUM==0?0:1);
	if((*curpage)>(*totalpage)) {
		*curpage = 1;
		nvram_set("page_idx", "0");
	}
	if((*totalpage)==0) *totalpage = 1;
}

void get_cur_page_cnt_ptstab(int *curpage, int *totalpage, char *count)
{

	char cmd_cnt_s[48]="";
	sprintf(cmd_cnt_s, "%s", count);
	int totalcnt = atoi(nvram_safe_get(cmd_cnt_s));
	*curpage = atoi(nvram_safe_get("page_idx_ptstab"))+1;
	*totalpage = totalcnt/MAXNUM+(totalcnt%MAXNUM==0?0:1);
	if((*curpage)>(*totalpage)) {
		*curpage = 1;
		nvram_set("page_idx_ptstab", "0");
	}
	if((*totalpage)==0) *totalpage = 1;
}

void get_cur_page_datastat(int *curpage, int *totalpage, char *count)
{

	char cmd_cnt_s[48]="";
	sprintf(cmd_cnt_s, "%s", count);
	int totalcnt = atoi(nvram_safe_get(cmd_cnt_s));
	*curpage = atoi(nvram_safe_get("page_idx_stat"))+1;
	*totalpage = totalcnt/MAXNUM+(totalcnt%MAXNUM==0?0:1);
	if((*curpage)>(*totalpage)) {
		*curpage = 1;
		nvram_set("page_idx_stat", "0");
	}
	if((*totalpage)==0) *totalpage = 1;
}

void get_cur_page_numcomp(int *curpage, int *totalpage, char *count)
{
	char cmd_cnt_s[48]="";
	sprintf(cmd_cnt_s, "%s", count);
	int totalcnt = atoi(nvram_safe_get(cmd_cnt_s));
	*curpage = atoi(nvram_safe_get("page_idx_ncp"))+1;
	*totalpage = totalcnt/MAXNUM+(totalcnt%MAXNUM==0?0:1);
	if((*curpage)>(*totalpage)) {
		*curpage = 1;
		nvram_set("page_idx_ncp", "0");
	}
	if((*totalpage)==0) *totalpage = 1;
}

#ifdef HAVE_FF2620220721BP5V
void FF2620220721BP5V_show_table_sn(webs_t wp)
{
	websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
}
#endif
void show_table_sn(webs_t wp)
{
#ifdef HAVE_SW
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.h_interface)</script></th>");
#else
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
#endif
}

void ej_show_info_page(webs_t wp,  int argc, char_t ** argv)
{
#ifdef HAVE_SMTGW_V25
	websWrite(wp, "<li><a href=\"datasvr.asp\"><strong><script type=\"text/javascript\">Capture(bmenu.smtgw)</script></strong></a></li>");
#else
	websWrite(wp, "<li><a href=\"smtgw.asp\"><strong><script type=\"text/javascript\">Capture(bmenu.app)</script></strong></a></li>");
#endif
}

char *nvram_safe_get_val_by_chn(char *nvname)
{
	char nv[512]="";
	sprintf(nv, "%s%s", nvname, nvram_safe_get("datasvrchn"));

	return nvram_safe_get(nv);
}
int nvram_value_match_bychn(char *nvname,char *value)
{
	char nv[512]="";
	sprintf(nv, "%s%s", nvname, nvram_safe_get("datasvrchn"));

	return nvram_match(nv, value);
}

int nvram_match_by_svrchn(char *nvname,char *value)
{
	char nv[512]="";
	sprintf(nv, "%s%s", nvname, nvram_safe_get("datasvrchn"));

	return nvram_match(nv, value);
}

int nvram_value_match_by_plc_chn(char *nvname,char *value)
{
	char nv[512]="";
	sprintf(nv, "%s%s", nvname, nvram_safe_get("chn"));

	return nvram_match(nv, value);
}

int nvram_value_match_none(char *nvname,char *value)
{
	return 0;
}

char *nvram_safe_get_by_plcchn(char *nvname)
{
	char nv[512]="";
	sprintf(nv, "%s%s", nvname, nvram_safe_get("chn"));

	return nvram_safe_get(nv);
}

void ej_show_svr_addr(webs_t wp,  int argc, char_t ** argv)
{
	websWrite(wp, "<div id=\"id_svr_addr\">");
#ifdef HAVE_MDBS_SMS
	websWrite(wp, "<div class= \"setting\">");
	websWrite(wp, "<div class = \"label\">%s</div>", live_translate("smtgw.server_addr"));
	websWrite(wp, "<input name=\"ser_remoteip1\" size=\"25\" maxlength=\"40\" value=\"%s\"/>",nvram_safe_get("ser_remoteip1"));
	websWrite(wp, "</div>");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\">%s</div>", live_translate("smtgw.server_port"));
	websWrite(wp, "<input name=\"ser_remoteport1\" size=\"8\" maxlength=\"5\" value=\"%s\"/>",nvram_safe_get("ser_remoteport1"));
	websWrite(wp, "</div>");
#endif
	websWrite(wp, "</div>");
}
void ej_show_listening_port(webs_t wp,  int argc, char_t ** argv)
{
#ifdef HAVE_FIVE_LISTEN_PORT
	websWrite(wp, "<div class=\"setting\" id=\"id_listen_port2\">");
	websWrite(wp, "<div class=\"label\">%s2</div>", live_translate("smtgw.listen_port"));
    	websWrite(wp, "<input name=\"listen_port2\" size=\"8\" maxlength=\"5\" onblur=\"valid_range(this,0,65535,smtgw.listen_port)\" value=\"%s\"/>",nvram_safe_get("listen_port2"));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class=\"setting\" id=\"id_listen_port3\">");
	websWrite(wp, "<div class=\"label\">%s3</div>", live_translate("smtgw.listen_port"));
    	websWrite(wp, "<input name=\"listen_port3\" size=\"8\" maxlength=\"5\" onblur=\"valid_range(this,0,65535,smtgw.listen_port)\" value=\"%s\"/>",nvram_safe_get("listen_port3"));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class=\"setting\" id=\"id_listen_port4\">");
	websWrite(wp, "<div class=\"label\">%s4</div>", live_translate("smtgw.listen_port"));
    	websWrite(wp, "<input name=\"listen_port4\" size=\"8\" maxlength=\"5\" onblur=\"valid_range(this,0,65535,smtgw.listen_port)\" value=\"%s\"/>",nvram_safe_get("listen_port4"));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class=\"setting\" id=\"id_listen_port5\">");
	websWrite(wp, "<div class=\"label\">%s5</div>", live_translate("smtgw.listen_port"));
    	websWrite(wp, "<input name=\"listen_port5\" size=\"8\" maxlength=\"5\" onblur=\"valid_range(this,0,65535,smtgw.listen_port)\" value=\"%s\"/>",nvram_safe_get("listen_port5"));
	websWrite(wp, "</div>");
#endif
	
}
#if defined(HAVE_FF5320220810A8M9) || defined(HAVE_FF9020230208426O) || defined(HAVE_FF3620220217P3WK)
void show_threshold_condition_type(webs_t wp, int count, char *threshold_condition, int idx)
{
	websWrite(wp, "<td><select name=");
	if(idx > 0)
	{
		websWrite(wp, "\"threshold_condition%d%d\">\n", idx, count);
	}
	else
	{
		websWrite(wp, "\"threshold_condition%d\">\n", count);
	}
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (!strcmp(threshold_condition, "0")) 
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "=");
			  
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (!strcmp(threshold_condition, "1")) 
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", ">");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (!strcmp(threshold_condition, "2")) 
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", ">=");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (!strcmp(threshold_condition, "3")) 
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "<");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (!strcmp(threshold_condition, "4")) 
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "<=");

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
	
}
#endif
void show_data_type(int flag, webs_t wp, int count, char *datatype, int idx)
{
	websWrite(wp, "<td><select name=");
	if(flag) {
		unsigned char devtype[32]="";
		sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
		websWrite(wp, "\"datatype00\" id=\"datatype00\" onchange=\"batch_add_datatype_change(%s,%s,'None')\" >\n",nvram_safe_get("chn"),nvram_safe_get(devtype));
		
	}
	else {
		websWrite(wp, "\"datatype%d%d\">\n", idx,count);
	}
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");
	
	s_select_option_t sl[]={
#ifdef HAVE_FF62544000694C6D
		{"127","Custom", datatype},{"126","Curve", datatype},
#else
		{"0","smtgw.bit", datatype}, {"1","smtgw.bytes", datatype}, {"2","smtgw.int16", datatype},
		{"3","smtgw.uint16", datatype},{"4","smtgw.int32", datatype},{"5","smtgw.uint32", datatype},
		{"6","smtgw.flt", datatype},{"7","smtgw.str", datatype},
#endif
		{"8","smtgw.int16bcd", datatype},{"9","smtgw.uint32bcd", datatype},{"10","smtgw.bit1616", datatype},
		{"11","smtgw.bit1632", datatype},{"12","smtgw.bit162", datatype},{"13","smtgw.bit322", datatype},
		{"14","smtgw.flt64", datatype},{"15","INT64", datatype},
#ifdef HAVE_FF2020211109ZZJ5
		{"125","UTF-16", datatype},
#endif
#ifdef HAVE_FF772000000629B4
		{"111","FloatInvert", datatype},
#endif
	};
	int cnt= sizeof(sl)/sizeof(sl[0]);
	int i;
	for(i=0;i<cnt;i++) {
		smtgw_show_select_option(wp, &sl[i]);
	}

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}

void show_rdwr_type(webs_t wp, int count, char *type, char *rdwrtype)
{
	s_select_t s[]={
		{NULL, rdwrtype, "1,2,3","READ,WRITE,BOTH", count,NULL, nvram_value_match_none, type},
	};
	smtgw_show_select_widget(wp, &s[0]);
	
}

#ifdef HAVE_FF9020230208426O
void show_event_type(webs_t wp, int count, char *type, char *eventyp)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"%s%d\">\n", eventyp, count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	  
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (!strcmp(type, "1")) 
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + smtgw.colldata + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (!strcmp(type, "2")) 
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + smtgw.eventdata + \"</option>\");\n");

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
	
}
#endif
void show_keliuji_type(webs_t wp, int count, char *type, char *func, int idx)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"%s%d%d\">\n", func, idx, count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (!strcmp(type, "0")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + smtgw.pin + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (!strcmp(type, "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + smtgw.pout + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (!strcmp(type, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + smtgw.tm + \"</option>\");\n");
			  
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
	
}


void ej_show_ff_mqtt_topic_help(webs_t wp)
{
#ifdef HAVE_FF62531000126088
	return;
#endif
	char trnspro[64]="";
	
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
	if(nvram_match(trnspro, "23")) {
		websWrite(wp, "<dt class=\"term\"><script type=\"text/javascript\">Capture(smtgw.toplist)</script>: </dt>");
		websWrite(wp, "<dd class=\"definition\">Topic/ffgw/SN/system/Devinfo</dd>");

		websWrite(wp, "<dt class=\"term\"><script type=\"text/javascript\">Capture(smtgw.rdata)</script>: </dt>");
		websWrite(wp, "<dd class=\"definition\">Topic/ffgw/SN/system/ReportData</dd>");

		websWrite(wp, "<dt class=\"term\"><script type=\"text/javascript\">Capture(smtgw.alarment)</script>: </dt>");
		websWrite(wp, "<dd class=\"definition\">Topic/ffgw/SN/system/AlarmEvent</dd>");

		websWrite(wp, "<dt class=\"term\"><script type=\"text/javascript\">Capture(smtgw.historydata)</script>: </dt>");
		websWrite(wp, "<dd class=\"definition\">Topic/ffgw/SN/system/HistoryData</dd>");

		websWrite(wp, "<dt class=\"term\"><script type=\"text/javascript\">Capture(smtgw.readdata)</script>: </dt>");
		websWrite(wp, "<dd class=\"definition\">Topic/ffgw/SN/system/ReadData</dd>");

		websWrite(wp, "<dt class=\"term\"><script type=\"text/javascript\">Capture(smtgw.writedata)</script>: </dt>");
		websWrite(wp, "<dd class=\"definition\">Topic/ffgw/SN/system/WriteData</dd>");

		websWrite(wp, "<dt class=\"term\"><script type=\"text/javascript\">Capture(smtgw.writedata_ack)</script>: </dt>");
		websWrite(wp, "<dd class=\"definition\">Topic/ffgw/SN/system/WriteReply</dd>");

		websWrite(wp, "<dt class=\"term\"><script type=\"text/javascript\">Capture(smtgw.rqstdevif)</script>: </dt>");
		websWrite(wp, "<dd class=\"definition\">Topic/ffgw/SN/system/DevinfoRqst</dd>");
		
	}
	
}

#ifdef HAVE_FF62533000172974
void FF62533000172974_show_byte_order(webs_t wp,int count,char *elm, char **port)
{
	char value[48]="";
	if(port) {
		char *p;
		if(p=strsep(&(*port), ",")) strcpy(value, p);
	}

	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"%s_od%d\">\n", elm, count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (!strcmp(value, "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "ABCD");
	  
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (!strcmp(value, "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "DCBA");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (!strcmp(value, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "CDAB");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (!strcmp(value, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "BADC");

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
	
}
#endif

void show_comm_cust_elm(webs_t wp, int count,char *elm, char **port, int f, void *ptr)
{
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE)|| defined(HAVE_ROUERT_FF78500000043BF6) \
	|| defined(HAVE_FF77300000086E5A_RELAY)

	char newelm[DATA_ID_LEN]="";
	if(f) {
		if(*port!=NULL) {
			char *p0 = strsep(&(*port), ",");
			if(p0)
				strcpy(newelm, p0);
		}
	}
#ifdef HAVE_COEF_FF62535000873EBE
	websWrite(wp,"<td><input name=\"%s_coef%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"coef_chk(this)\"/></td>",elm,count, newelm);
#elif HAVE_FF77300000086E5A_RELAY
	 websWrite(wp,"<td><input name=\"%s_enb%d\" value=\"%s\" size=\"8\" maxlength=\"24\" /></td></tr>",elm,count, newelm);
	return;
#else
	websWrite(wp,"<td><input name=\"%s_coef%d\" value=\"%s\" size=\"8\" maxlength=\"24\" /></td>",elm,count, newelm);
#endif
#endif
#if defined(HAVE_FF5320220810A8M9)
	char newelm2[24]="";
	if(f)
	{
		strcpy(newelm2, strsep(&(*port), ","));
	}
	//websWrite(wp,"/></td>");
	websWrite(wp, "<td><input id=\"%s_save%d\" type=\"checkbox\" value=\"1\" name=\"%s_save%d\"", elm, count, elm, count);
	if(!strcmp(newelm2, "1")) 
	{
		websWrite(wp, "checked=\"checked\"");
	}
	websWrite(wp,"/></td>");
#endif
#ifdef HAVE_SW
	show_data_calc(wp, count, ptr);
	return;
//#elif HAVE_SMTGW_V26
	//show_data_edge_calc(wp, count, ptr);
	//return;
#elif defined(HAVE_FF2820220530I7RW)||defined(HAVE_FF7980000009287F)
	show_alram_config(wp, count, ptr);
	return;
#elif HAVE_FF91202208255M5D
	show_edit_config(wp, count, ptr);
	return;
#else
	char newelm1[24]="";
	if(f) {
		strcpy(newelm1, strsep(&(*port), ","));
	}
	 websWrite(wp, "<td><input id=\"%s_enb%d\" type=\"checkbox\" value=\"1\" name=\"%s_enb%d\"", elm, count, elm, count);
        if(!strcmp(newelm1, "1")) {
                websWrite(wp, "checked=\"checked\"");
        }
	websWrite(wp,"/></td>\n");
#endif
      #if defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)
        char devicename[64]="";
    	if(f) {
    	    strcpy(devicename, strsep(&(*port), ","));
    	}
        //websWrite(wp,"/></td>");
        websWrite(wp,"<td><input name=\"%s_devicename%d\" value=\"%s\" size=\"8\" maxlength=\"64\" /></td>",elm,count, devicename);
        websWrite(wp,"</tr>\n");
	#elif HAVE_SMTGW_ITERATION
	show_mqtt_select_pubtopic(wp, port,  count, f);
	#elif HAVE_FF722022052403YI
	show_module( wp,  count, elm, f?port:NULL);
	#elif HAVE_FF62533000172974
	FF62533000172974_show_byte_order(wp, count, elm, f?port:NULL);
	#elif HAVE_FF3820230308VGNK
	show_group(wp, count, elm, f?port:NULL);
        #else
        websWrite(wp,"</tr>\n");
        #endif
}

void show_change_report_enb(webs_t wp, int count, char *enb, char *rp)
{
	
        websWrite(wp, "<td><input id=\"%s_enb%d\" type=\"checkbox\" value=\"1\" name=\"%s_enb%d\"", rp, count, rp, count);
        if(!strcmp(enb, "1")) {
                websWrite(wp, "checked=\"checked\"");
        }
        websWrite(wp,"/></td>\n");
}

#ifdef HAVE_FF2620220721BP5V
void FF2620220721BP5V_show_change_checkbox(webs_t wp)
{
	
	websWrite(wp,"<th style=\"text-align: center;\" colspan=\"2\"><script type=\"text/javascript\">Capture(smtgw.thresholdalarms)</script></th>");
	websWrite(wp,"</tr>");
	websWrite(wp,"<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.thresholdid)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.thresholdvalue)</script></th>");


	
}
#endif
void show_change_checkbox(webs_t wp)
{
#ifdef HAVE_COEF_FF62533000163F5A
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.coef)</script></th>");
#elif HAVE_COEF_FF62535000873EBE
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.proportion)</script></th>");
#endif
#ifdef HAVE_FF2620201009IRML
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.deviceName)</script></th>");
#endif
#ifdef HAVE_MDBS_SMS
	;
//#elif HAVE_SMTGW_V26
//	 websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.edgecalc)</script></th>");
#elif defined(HAVE_SW)||defined(HAVE_FF91202208255M5D)||defined(HAVE_FF7980000009287F)
	 websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.edit)</script></th>");
#elif HAVE_FF2820220530I7RW
	 websWrite(wp,"<th>SMS</th>");
#elif HAVE_FF77300000086E5A_RELAY
	websWrite(wp,"<th>Offset</th>");
#elif HAVE_TURKISH
	//websWrite(wp,"<th>interval(s)</th>");
#elif HAVE_FF5320220810A8M9
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold_condition)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datastore)</script><input type=\"checkbox\" onclick=\"checkboxOnclick_save(this)\" /></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datachangerpt)</script><input type=\"checkbox\" onclick=\"checkboxOnclick(this)\" /></th>");
#else
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datachangerpt)</script><input type=\"checkbox\" onclick=\"checkboxOnclick(this)\" /></th>");
#endif
#ifdef HAVE_FF722022052403YI
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.module_name)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.module_info)</script></th>");
#endif
#ifdef HAVE_FF62533000172974
	websWrite(wp,"<th>Order</th>");
#endif
#ifdef HAVE_FF3820230308VGNK
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.group_name)</script></th>");
#endif
#ifdef HAVE_FF9920230928Z1M9
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.deviceid)</script></th>");
#endif
#ifdef HAVE_SMTGW_ITERATION
	if(check_if_show_mqtt_pubtopic()) {
		websWrite(wp,"<th>Topic</th>");
	}
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script>2</th>");
#endif
#endif
}

void show_s7_data_type(webs_t wp, int count, char *datatype, char *datastr, char *rgsttype)
{
	unsigned char devtype[32]="";
	
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));

	int dp = atoi(nvram_safe_get(devtype));
	
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"%s%d\" id=\"%s%d\" onchange=\"plc_datatype_change(%s,'%s%d',%d,'%s')\" >\n",
		datastr, count,datastr, count,nvram_safe_get(devtype), datastr, count, count,rgsttype);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", datatype);
	websWrite(wp, " selected=\\\"selected\\\"");
	websWrite(wp, ">\" + smtgw.bit + \"</option>\");\n");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}

void show_bind_center_option(webs_t wp, char *val, char *label)
{
	char bindcenter[64]="";

	sprintf(bindcenter, "bindcenter%s", nvram_safe_get("chn"));

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", val);
	if (nvram_match(bindcenter, val)) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	
	if((atoi(label)>=1)&&(atoi(label)<=CENTERCNT)){
		websWrite(wp, ">\" + smtgw.datacenter+\"%s\" + \"</option>\");\n", label);
	}
	else {
		websWrite(wp, ">\" + %s + \"</option>\");\n", label);
	}
}

void show_sw_bind_center(webs_t wp)
{
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.bindcenter)</script></div>");

	int cnt = atoi(nvram_safe_get("centercnt"));
	int i;
	for(i=0;i<cnt;i++) {
		char bindcenter[48]="";
		sprintf(bindcenter, "bind_center%s_%d", nvram_safe_get("chn"), i+1);
		websWrite(wp, "<input id=\"idx_bind_center%d\" type=\"checkbox\" value=\"1\" name=\"bind_center%d\"", i+1, i+1);
		if(nvram_match(bindcenter,"1")) {
			websWrite(wp,"checked=\"checked\"");
		}
		websWrite(wp,"/><span>%d</span>\n", i+1);
	}
	
	websWrite(wp, "</div>");
}

void ej_show_bind_center(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_SW
	return show_sw_bind_center( wp);
#endif
#ifdef HAVE_SMTGW_ITERATION
	check_if_show_mqtt_pubtopic();
#endif
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.bindcenter)</script></div>");
	websWrite(wp, "<select name=\"bindcenter\">");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

#ifdef HAVE_360_IOT
	show_bind_center_option(wp, "0", "smtgw.iot360");
	return;
#endif
#ifndef HAVE_FF9920200616IXVV
	show_bind_center_option(wp, "0", "smtgw.allcenter1");
#endif
	int i;
	char ctstr[10]="";
	for(i=1;i<=CENTERCNT;i++) {
		sprintf(ctstr,"%d", i);
		show_bind_center_option(wp, ctstr, ctstr);
	}
	sprintf(ctstr,"%d", i+1);
	show_bind_center_option(wp, ctstr, "smtgw.disable");

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>");
	websWrite(wp, "</div>");
}

#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET) || defined(HAVE_FF2220220408RFBP) || defined(HAVE_FF2620220721BP5V)
void show_subdev_table_head(webs_t wp)
{
#ifdef HAVE_FF2220220408RFBP
	char *colspan = "6";
#elif HAVE_FF2620220721BP5V
	char *colspan = "4";
#else
	char *colspan = "5";
#endif
	websWrite(wp, "<tr><th colspan=\"%s\"><script type=\"text/javascript\">Capture(smtgw.subdev_cfg)</script></th></tr>", colspan);
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
#ifdef HAVE_FF1620210517M635
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#else
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></th>");
#endif

#ifndef HAVE_FF2620220721BP5V
#ifdef HAVE_FF62532000562275_JETLINK
	if(nvram_match_int("trnspro1",TRNS_PROTO_JETLINKS))
	{
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sub_productId)</script></th>");
	}
	else
#endif
	{
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sub_device_productID)</script></th>");
	}
#endif

#ifdef HAVE_FF1220210121KN7Q
	websWrite(wp,"<th>productId</th>");
	websWrite(wp,"<th>deviceId</th>");
#elif HAVE_FF2620220721BP5V
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.productid2)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.deviceid2)</script></th>");
#elif HAVE_FF8620230726NQ6Q
	websWrite(wp,"<th>Device Name</th>");
	websWrite(wp,"<th>Device ID</th>");
/*#elif HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	websWrite(wp,"<th>Dev Type</th>");
	websWrite(wp,"<th>Dev Imei</th>");
	websWrite(wp,"<th>Dev Name</th>");*/
#else
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.aliyun_sub_name)</script></th>");
#ifdef HAVE_FF62532000562275_JETLINK
	if(nvram_match_int("trnspro1",TRNS_PROTO_JETLINKS))
	{
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sub_deviceId)</script></th>");
	}
	else
#endif
	{
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sub_device_secret)</script></th>");
	}
#endif
	websWrite(wp, "</tr>");
}
#endif
#if defined(HAVE_FF3620220217P3WK)
void show_group_table_head(webs_t wp)
{
	char *colspan = "5";
	websWrite(wp, "<tr><th colspan=\"%s\"><script type=\"text/javascript\">Capture(smtgw.group_cfg)</script></th></tr>", colspan);
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
   	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold_condition)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.reporttopic)</script></th>");
	websWrite(wp, "</tr>");
}
#endif
#ifdef HAVE_FF6251100140476E
void show_custom_table_head(webs_t wp)
{
	char *colspan = "3";
	websWrite(wp, "<tr><th colspan=\"%s\"><script type=\"text/javascript\">Capture(smtgw.customfieldconfig)</script></th></tr>", colspan);
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.fieldname)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.fieldcontent)</script></th>");
	websWrite(wp, "</tr>");
}
#endif


int get_table_head_colspan_num()
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	unsigned char devtype_val[32]="";
	strcpy(devtype_val, nvram_safe_get(devtype));

	int colspan = 0;

	if(modbus_plc_type_match(devtype_val)||smtgw_nv_match_int(devtype_val, PLC_OPC_UA)) {
		colspan=8;
	}
	else if(dlt645_plctype_match(devtype_val)) {
		colspan=7;
	}
	else if(smtgw_nv_match_int(devtype_val, PLC_S7_300_MPI)||smtgw_nv_match_int(devtype_val, PLC_S7_300_TCP)
		||smtgw_nv_match_int(devtype_val, PLC_S7_1200)
		) {
		colspan=10;
	}
	else {
		colspan=9;
	}

#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE) || defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9) \
<<<<<<< HEAD
 || defined(HAVE_FF6253300011388E)||defined(HAVE_ROUERT_FF78500000043BF6) \
 || defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF62533000172974)||defined(HAVE_FF62535000239393_ROUERT)||defined(HAVE_FF3820230308VGNK) \
 || defined(HAVE_FF2620220721BP5V)||defined(HAVE_FF7120200623S31L)||defined(HAVE_FF625310004168A1_AKS) 
=======
 || defined(HAVE_FF6253300011388E)||defined(HAVE_FG100_FF78500000043BF6) \
 || defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF62533000172974)||defined(HAVE_FF62535000239393_FG100)||defined(HAVE_FF3820230308VGNK) \
 || defined(HAVE_FF2620220721BP5V)||defined(HAVE_FF7120200623S31L)||defined(HAVE_FF625310004168A1_AKS) || defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN)
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
 	colspan++;
#elif defined(HAVE_FF722022052403YI)||defined(HAVE_FF04202002146LS0)
	colspan+=2;
 #elif defined(HAVE_FF6251100081521B)||defined(HAVE_FF62536000162198_2)||defined(HAVE_FF62544000694C6D)||defined(HAVE_FF3620220217P3WK)||defined(HAVE_FF0120230811IDRX)
 	colspan+=3;
 #elif defined(HAVE_FF62543000115AD4)
 	colspan--;
 #endif

#ifdef HAVE_SMTGW_ITERATION
	if(check_if_show_mqtt_pubtopic()) {
		colspan++;
	}
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	colspan++;
#endif
#endif

	return colspan;
}

void show_table_head(webs_t wp)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt(&curpage, &totalpage, "mdbscmd_cnt");


	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	int colspan = 8;

	colspan = get_table_head_colspan_num();
	
	if(nvram_match(devtype, "32")) {
		colspan = 5;
	}

	
#if 0
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE) || defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9) \
 || defined(HAVE_FF6253300011388E)||defined(HAVE_ROUERT_FF78500000043BF6) \
 || defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF62533000172974)||defined(HAVE_FF62535000239393_ROUERT)||defined(HAVE_FF3820230308VGNK) \
 || defined(HAVE_FF2620220721BP5V)||defined (HAVE_SMTGW_ITERATION)
	colspan = "9";
#elif HAVE_MDBS_SMS
	colspan = "8";
#elif HAVE_FF6251100081521B
	colspan = "11";
#elif HAVE_FF62536000162198_2
	colspan = "11";
#elif HAVE_FF62544000694C6D
	colspan = "11";
#elif HAVE_FF62543000115AD4
	colspan = "7";
#elif defined(HAVE_FF722022052403YI)||defined(HAVE_FF04202002146LS0)
	colspan = "10";
#elif HAVE_FF7120200623S31L
	colspan = "9";
#endif
#endif

	websWrite(wp, "<tr><th colspan=\"%d\"><script type=\"text/javascript\">Capture(smtgw.mdbscmd)</script>(page %d/total %d)</th></tr>", colspan, curpage, totalpage);

	websWrite(wp, "<tr>");
#ifdef HAVE_FF2620220721BP5V
	FF2620220721BP5V_show_table_sn(wp);
#else
	show_table_sn(wp);
#endif
#ifdef HAVE_FF6251100081521B
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devname)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sysid)</script></th>");
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.proportion)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.limit)</script></th>");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<th>Service</th>");
#elif HAVE_FF625310004168A1_AKS 
	websWrite(wp,"<th>deviceID</th>");
#elif HAVE_FF625310012896D7_LIKONG
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devicecode)</script></th>");
#elif HAVE_FF9920221027C2KV
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#endif

#ifdef HAVE_FF77300000086E5A_RELAY
	websWrite(wp,"<th>Relay</th>");
#elif HAVE_FF2620220721BP5V
	websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></th>");
#else
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></th>");
#endif
	if(nvram_match(devtype, "32"))
	{
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datatyp)</script></th>");
	}
	else
	{
#ifndef HAVE_FF2620220721BP5V
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.func)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.startaddr)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.cnt)</script></th>");
#ifdef HAVE_FF6253300011388E
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></th>");
#endif
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datatyp)</script></th>");
#else
		websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.func)</script></th>");
		websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.startaddr)</script></th>");
		websWrite(wp,"<th rowspan=2 border=\"10px\"><script type=\"text/javascript\">Capture(smtgw.cnt)</script></th>");
		websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.datatyp)</script></th>");
#endif
	}
#ifndef HAVE_FF62543000115AD4
#ifdef HAVE_MQTT_DAZK
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portattribute)</script></th>");
#elif defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	websWrite(wp,"<th>Name</th>");
#elif HAVE_FF2620220721BP5V
	websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
#else
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
#endif
#ifdef HAVE_FF0120230811IDRX
	websWrite(wp,"<th>type</script></th>");
	websWrite(wp,"<th>dev</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.back_dev)</script></th>");
#endif
#ifdef HAVE_FF3620220217P3WK
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.topic_bind)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.change_type)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.change_value)</script></th>");
#endif
#if defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.unit)</script></th>");
#endif
#ifdef HAVE_FF7120200623S31L
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.point)</script></th>");
#endif

#ifdef HAVE_FF62544000694C6D
		websWrite(wp,"<th>IEDName</th>");
		websWrite(wp,"<th>CKType</th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.advsetting)</script></th>");
#endif
#ifdef HAVE_FF04202002146LS0
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataname)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataunit)</script></th>");
#endif
#ifdef	HAVE_FF9020230208426O
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold_condition)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></th>");
#endif
#ifdef	HAVE_FF62544000359005
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.eqpId)</script></th>");
#endif
#ifdef HAVE_FF2620220721BP5V
	FF2620220721BP5V_show_change_checkbox(wp);
#else
	show_change_checkbox(wp);
#endif
#else
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.acqtime)</script></th>");
	
#endif
	websWrite(wp, "</tr>");
}

void show_s7_200_table_head(webs_t wp, char *devtype)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt(&curpage, &totalpage, "s7_200_cmd_cnt");
	
	int colspan = 9;

	colspan = get_table_head_colspan_num();
#if 0
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE)|| defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)|| \
	defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF62535000239393_ROUERT)||defined (HAVE_SMTGW_ITERATION)
	colspan = "10";
#elif HAVE_FF6251100081521B
	colspan = "12";
#elif defined(HAVE_FF62536000162198_2)||defined(HAVE_FF722022052403YI)
	colspan = "11";
#endif
#endif
	websWrite(wp, "<tr><th colspan=\"%d\">S7-200(page %d/total %d)</th></tr>", colspan, curpage, totalpage);

	websWrite(wp, "<tr>");
		show_table_sn(wp);
#ifdef HAVE_FF6251100081521B
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devname)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sysid)</script></th>");
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.proportion)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.limit)</script></th>");
#elif HAVE_FF1620210517M635
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devicecode)</script></th>");
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<th>Service</th>");
#elif HAVE_FF625310004168A1_AKS 
	websWrite(wp,"<th>deviceID</th>");
#elif defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
     websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#elif HAVE_FF625310012896D7_LIKONG
	 websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#endif
		/*
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.staaddr)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datatyp)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.addrtype)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datanum)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
		*/
		show_plc_table_head(wp, nvram_safe_get(devtype));

		show_change_checkbox(wp);
	websWrite(wp, "</tr>");
}

void show_s7_200_tcp_table_head(webs_t wp)
{
	websWrite(wp, "<tr><th colspan=\"8\">S7-200-TCP CMD</th></tr>");
	websWrite(wp, "<tr>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
		websWrite(wp,"<th>ID</th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datatyp)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.addrtype)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datanum)</script></th>");
#ifdef HAVE_MQTT_DAZK
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portattribute)</script></th>");
#else
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
#endif
	websWrite(wp, "</tr>");
}

void show_s7_200_tcp_addr_head(webs_t wp)
{
	websWrite(wp, "<tr><th colspan=\"5\"><script type=\"text/javascript\">Capture(smtgw.devmgmt)</script></th></tr>");
	websWrite(wp, "<tr>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
		websWrite(wp,"<th>ID</th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devip)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devport)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.delcmd)</script></th>");
		
	websWrite(wp, "</tr>");
}

void show_s7_300_tcp_addr_head(webs_t wp)
{
	websWrite(wp, "<tr><th colspan=\"5\"><script type=\"text/javascript\">Capture(smtgw.devmgmt)</script></th></tr>");
	websWrite(wp, "<tr>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.staaddr)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devip)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devport)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.delcmd)</script></th>");
		
	websWrite(wp, "</tr>");
}

void show_s7_300_table_head(webs_t wp)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt(&curpage, &totalpage, "s7_300_cmd_cnt");
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	
	int colspan = 10;
	colspan = get_table_head_colspan_num();
#if 0
	if(nvram_match_int(devtype, PLC_S7_SMT200_TCP)||nvram_match_int(devtype, PLC_S7_SMT200)||nvram_match_int(devtype, PLC_PROFINET)) {
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE)||defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)||defined(HAVE_FF1620210517M635) \
	||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF62535000239393_ROUERT)||defined (HAVE_SMTGW_ITERATION)
		colspan = "10";
#elif defined(HAVE_FF6251100081521B)
		colspan = "11";
#elif HAVE_FF62536000162198_2
		colspan = "10";
#elif HAVE_FF722022052403YI
		colspan = "12";
#else
		colspan = "10";
#endif
	}else {
		
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE)|| defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)||defined(HAVE_FF1620210517M635) \
	||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF62535000239393_ROUERT)
		colspan = "11";
#elif defined(HAVE_FF62536000162198_2)||defined(HAVE_FF722022052403YI)||defined(deHAVE_FF6251100081521B)
		colspan = "12";
#else
		colspan = "11";
#endif
	}
#endif
	websWrite(wp, "<tr><th colspan=\"%d\">S7(%d/%d)</th></tr>", colspan, curpage, totalpage);

	websWrite(wp, "<tr>");
		show_table_sn(wp);
#ifdef HAVE_FF6251100081521B
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devname)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sysid)</script></th>");
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.proportion)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.limit)</script></th>");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<th>Service</th>");
#elif HAVE_FF625310004168A1_AKS 
	websWrite(wp,"<th>deviceID</th>");
#elif HAVE_FF625310012896D7_LIKONG
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devicecode)</script></th>");
#elif HAVE_FF9920221027C2KV
       websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#endif

		show_plc_table_head(wp, nvram_safe_get(devtype));
		show_change_checkbox(wp);
	websWrite(wp, "</tr>");
}

void show_fx1s_table_head(webs_t wp, char *devtype)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt(&curpage, &totalpage, "fx1s_cmd_cnt");
	
	int colspan = 10;
	colspan = get_table_head_colspan_num();

#if 0
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE)|| defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)||defined(HAVE_FF1620210517M635) ||defined(HAVE_FF625310012896D7_LIKONG)||\
	defined(HAVE_FF62535000239393_ROUERT)||defined (HAVE_SMTGW_ITERATION)
	colspan = "10";
#elif HAVE_FF6251100081521B
	colspan = "11";
#elif defined(HAVE_FF6251100081521B)||defined(HAVE_FF722022052403YI)
	colspan = "11";
#else
	colspan = "9";
#endif
#endif
	char plcstr[64]="";
	get_plc_type_str(nvram_safe_get(devtype), plcstr);
	websWrite(wp, "<tr><th colspan=\"%d\">%s(page %d/total %d)</th></tr>",  colspan, plcstr, curpage, totalpage);

	websWrite(wp, "<tr>");
		show_table_sn(wp);
#ifdef HAVE_FF6251100081521B
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devname)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sysid)</script></th>");
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.proportion)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.limit)</script></th>");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<th>Service</th>");
#elif HAVE_FF625310004168A1_AKS 
	websWrite(wp,"<th>deviceID</th>");
#elif HAVE_FF625310012896D7_LIKONG
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devicecode)</script></th>");
#elif HAVE_FF9920221027C2KV
     websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#endif
		show_plc_table_head(wp, nvram_safe_get(devtype));
		show_change_checkbox(wp);
	websWrite(wp, "</tr>");
}

void show_index(webs_t wp, int count)
{
		websWrite(wp, "<tr><td><input id=\"idx_%d\" type=\"checkbox\" value=\"1\" name=\"idx_%d\"", count, count);
		websWrite(wp,"/><span>%d</span></td>\n", count+1);
}

void show_index_by_string(webs_t wp, int count, char *str)
{
		websWrite(wp, "<tr><td style=\"width:40px;\"><input id=\"idx_%s_%d\" type=\"checkbox\" value=\"1\" name=\"idx_%s_%d\"", str, count, str, count);
		websWrite(wp,"/><span>%d</span></td>\n", count+1);
}
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET) || defined(HAVE_FF2220220408RFBP) || defined(HAVE_FF2620220721BP5V)
void show_suvdev_table(webs_t wp, int idx)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	unsigned char chn_en[24]="";
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"devtype:%s", nvram_safe_get(devtype));
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char subdev_cmd[32]="";
	char subdev_cmd_count[32]="";
	char cmdlist[MAXLEN] = "";
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));

#ifdef HAVE_FF2620220721BP5V
	sprintf(subdev_cmd, "hainay_subdev_list%s", chn);
	sprintf(subdev_cmd_count, "hainay_subdev_cnt%s", chn);
#else
	sprintf(subdev_cmd, "aliyun_subdev_list%s", chn);
	sprintf(subdev_cmd_count, "aliyun_subdev_cnt%s", chn);
#endif
	strcpy(cmdlist,nvram_safe_get(subdev_cmd));
	int realcount = atoi(nvram_safe_get(subdev_cmd_count));
	wordlist = cmdlist;

	show_subdev_table_head(wp);
	int cmd_cnt = 0;
	foreach(word, wordlist, next)
	{
#ifdef HAVE_FF1620210517M635
        char groupID[32]="";
#elif HAVE_FF62535000239393_ROUERT
		char service_name[64]="";
#elif HAVE_FF625310004168A1_AKS 
		char deviceID[64]="";
#else
		char devaddr[32]="";
#endif

#ifdef HAVE_FF2620220721BP5V
		char product_id[128]="";
		char device_id[128]="";
#else
		char aliyun_sub_prokey[128]="";
		char aliyun_sub_pre[128]="";
		char aliyun_sub_key[128]="";
#endif
		char *port = word;
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount))
		{
			count++;
			continue;
		}
#ifdef HAVE_FF1620210517M635
        strcpy(groupID, strsep(&port, ","));
#elif HAVE_FF62535000239393_ROUERT
		strcpy(service_name, strsep(&port, ","));
#elif HAVE_FF625310004168A1_AKS
		strcpy(deviceID, strsep(&port, ","));
#else
		strcpy(devaddr, strsep(&port, ","));
#endif

#ifdef HAVE_FF2620220721BP5V
		strcpy(product_id, strsep(&port, ","));
		strcpy(device_id, strsep(&port, ","));
#else
		strcpy(aliyun_sub_prokey, strsep(&port, ","));
		strcpy(aliyun_sub_pre, strsep(&port, ","));
		strcpy(aliyun_sub_key, strsep(&port, ","));
#endif
	    show_index_by_string(wp, count, "subdev");
#ifdef HAVE_FF1620210517M635
        websWrite(wp,"<td><input name=\"groupID%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, count, groupID);
#elif HAVE_FF62535000239393_ROUERT
		websWrite(wp,"<td><input name=\"service_name%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, count, service_name);
#elif HAVE_FF625310004168A1_AKS
		websWrite(wp,"<td><input name=\"deviceID%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\" /></td>",idx, count, deviceID);
#else
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, count, devaddr);
#endif

#ifdef HAVE_FF2620220721BP5V
		websWrite(wp,"<td><input name=\"product_id%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, product_id);
        websWrite(wp,"<td><input name=\"device_id%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, device_id);
#elif HAVE_FF8620230726NQ6Q
		websWrite(wp,"<td><input name=\"aliyun_sub_prokey%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, aliyun_sub_prokey);
        websWrite(wp,"<td><input name=\"aliyun_sub_pre%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, aliyun_sub_pre);
#else
		websWrite(wp,"<td><input name=\"aliyun_sub_prokey%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, aliyun_sub_prokey);
        websWrite(wp,"<td><input name=\"aliyun_sub_pre%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, aliyun_sub_pre);
		websWrite(wp,"<td><input name=\"aliyun_sub_key%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, aliyun_sub_key);

#endif
			count++;	
	}
	
	for (i = count; i < realcount; i++)
	{
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) 
		{
			continue;
		}
		show_index_by_string(wp, i, "subdev");
#ifdef HAVE_FF1620210517M635
        	websWrite(wp,"<td><input name=\"groupID%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, i, "");
#elif HAVE_FF62535000239393_ROUERT
		websWrite(wp,"<td><input name=\"service_name%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, i, "");
#elif HAVE_FF625310004168A1_AKS
		websWrite(wp,"<td><input name=\"deviceID%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\" /></td>",idx, i, "");
#else
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, i, "");
#endif

#ifdef HAVE_FF2620220721BP5V
		websWrite(wp,"<td><input name=\"product_id%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\" /></td>",idx, i, "");
		websWrite(wp,"<td><input name=\"device_id%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, i, "");
#elif HAVE_FF8620230726NQ6Q
		websWrite(wp,"<td><input name=\"aliyun_sub_prokey%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\" /></td>",idx, i, "");
		websWrite(wp,"<td><input name=\"aliyun_sub_pre%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, i, "");
#else
		websWrite(wp,"<td><input name=\"aliyun_sub_prokey%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\" /></td>",idx, i, "");
		websWrite(wp,"<td><input name=\"aliyun_sub_pre%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, i, "");
		websWrite(wp,"<td><input name=\"aliyun_sub_key%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, i, "");
#endif
	}

}

void ej_show_suvdev_table(webs_t wp, int argc, char_t ** argv)
{
    show_suvdev_table(wp, atoi(nvram_safe_get("chn")));
}

#endif

#ifdef HAVE_FF62536000187BD4
void show_serviceid_cfg_table_head(webs_t wp)
{

	char *colspan = "4";
	websWrite(wp, "<tr><th colspan=\"%s\"><script type=\"text/javascript\">Capture(smtgw.service_id_cfg)</script></th></tr>", colspan);
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");

	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.serviceid)</script></th>");

	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></th>");

	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataID)</script></th>");
	websWrite(wp, "</tr>");
}

void show_serviceid_cfg_table(webs_t wp, int idx)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	unsigned char chn_en[24]="";
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	APP_TRACE("[%s](%d)devtype:%s", __func__, __LINE__, nvram_safe_get(devtype));
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char subdev_cmd[32]="";
	char subdev_cmd_count[32]="";
	char cmdlist[MAXLEN] = "";
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));

	sprintf(subdev_cmd, "huaweiyun_serviceid_cfg_list%s", chn);
	sprintf(subdev_cmd_count, "huaweiyun_serviceid_cfg_cnt%s", chn);

	strcpy(cmdlist,nvram_safe_get(subdev_cmd));
	int realcount = atoi(nvram_safe_get(subdev_cmd_count));
	wordlist = cmdlist;

	show_serviceid_cfg_table_head(wp);
	int cmd_cnt = 0;
	foreach(word, wordlist, next)
	{
		char service_id[64]="";
		char devaddr[32]="";
		char data_id[32]="";
		char *port = word;
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount))
		{
			count++;
			continue;
		}
		strcpy(service_id, strsep(&port, ","));
		strcpy(devaddr, strsep(&port, ","));
		strcpy(data_id, strsep(&port, ","));

	    show_index_by_string(wp, count, "serviceid");

		websWrite(wp,"<td><input name=\"service_id%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, count, service_id);

		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, devaddr);
        websWrite(wp,"<td><input name=\"data_id%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, data_id);
			count++;	
	}
	
	for (i = count; i < realcount; i++)
	{
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) 
		{
			continue;
		}
		show_index_by_string(wp, i, "serviceid");
		websWrite(wp,"<td><input name=\"service_id%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, i, "");
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, i, "");
        websWrite(wp,"<td><input name=\"data_id%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, i, "");
	}

}

void ej_show_serviceid_cfg_table(webs_t wp, int argc, char_t ** argv)
{
    show_serviceid_cfg_table(wp, atoi(nvram_safe_get("chn")));
}

#endif

#ifdef HAVE_FF9120200214W6ER
void show_dev_para_table_head(webs_t wp)
{
	char *colspan = "7";
	websWrite(wp, "<tr><th colspan=\"%s\"><script type=\"text/javascript\">Capture(smtgw.dev_para)</script></th></tr>", colspan);
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></th>");

	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.pid)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.seq)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.gid)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.eid)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.ismanualenter)</script></th>");
	websWrite(wp, "</tr>");
}

void show_dev_para_table(webs_t wp, int idx)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	unsigned char chn_en[24]="";
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	APP_TRACE("[%s](%d)devtype:%s", __func__, __LINE__, nvram_safe_get(devtype));
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char subdev_cmd[32]="";
	char subdev_cmd_count[32]="";
	char cmdlist[MAXLEN] = "";
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));

	sprintf(subdev_cmd, "dev_para_list%s", chn);
	sprintf(subdev_cmd_count, "dev_para_cnt%s", chn);

	strcpy(cmdlist,nvram_safe_get(subdev_cmd));
	int realcount = atoi(nvram_safe_get(subdev_cmd_count));
	wordlist = cmdlist;

	show_dev_para_table_head(wp);
	int cmd_cnt = 0;
	foreach(word, wordlist, next)
	{
		char devaddr[32]="";
		char dev_pid[128]="";
		char dev_seq[128]="";
		char dev_gid[128]="";
		char dev_eid[128]="";
		char dev_ismanualenter[128]="";
		char *port = word;
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount))
		{
			count++;
			continue;
		}
		strcpy(devaddr, strsep(&port, ","));


		strcpy(dev_pid, strsep(&port, ","));
		strcpy(dev_seq, strsep(&port, ","));
		strcpy(dev_gid, strsep(&port, ","));
		strcpy(dev_eid, strsep(&port, ","));
		strcpy(dev_ismanualenter, strsep(&port, ","));

	    show_index_by_string(wp, count, "devpara");
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"5\" maxlength=\"24\"	/></td>",idx, count, devaddr);
		websWrite(wp,"<td><input name=\"dev_pid%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, dev_pid);
        websWrite(wp,"<td><input name=\"dev_seq%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, count, dev_seq);
		websWrite(wp,"<td><input name=\"dev_gid%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, count, dev_gid);
		websWrite(wp,"<td><input name=\"dev_eid%d%d\" value=\"%s\" size=\"18\" maxlength=\"128\"	/></td>",idx, count, dev_eid);
		websWrite(wp,"<td><input name=\"dev_ismanualenter%d%d\" value=\"%s\" size=\"5\" maxlength=\"24\"	/></td>",idx, count, dev_ismanualenter);
			count++;	
	}
	
	for (i = count; i < realcount; i++)
	{
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) 
		{
			continue;
		}
		show_index_by_string(wp, i, "devpara");
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, i, "");
		websWrite(wp,"<td><input name=\"dev_pid%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\" /></td>",idx, i, "");
		websWrite(wp,"<td><input name=\"dev_seq%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, i, "");
		websWrite(wp,"<td><input name=\"dev_gid%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\"	/></td>",idx, i, "");
		websWrite(wp,"<td><input name=\"dev_eid%d%d\" value=\"%s\" size=\"12\" maxlength=\"128\" /></td>",idx, i, "");
		websWrite(wp,"<td><input name=\"dev_ismanualenter%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, i, "");
	}

}

void ej_show_dev_para_table(webs_t wp, int argc, char_t ** argv)
{
    show_dev_para_table(wp, atoi(nvram_safe_get("chn")));
}
#endif
#ifdef HAVE_FF0120230811IDRX
char *typ_list[] = {"ai","ao","di","do"};
char *dev_list[] = {"bms","pcs","clu","cell","meter","air","env","transf","手动填写"};
void show_type_item(webs_t wp,int idx,int count,mdbs_param_t *m)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"type%d%d\">\n", idx,count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	for (int i = 0; i < 4; i++)
	{
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", typ_list[i]);
		if (!strcmp(typ_list[i], m->type))
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", typ_list[i]);
	}

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}
void show_dev_item(webs_t wp,int idx,int count,mdbs_param_t *m)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"dev%d%d\">\n", idx,count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	for (int i = 0; i < 9; i++)
	{
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", (i==8)?"manual":dev_list[i]);
		if (!strcmp(dev_list[i], m->dev) || (i == 8 && !strcmp("manual", m->dev)))
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", dev_list[i]);
	}
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}
#endif
#ifdef HAVE_FF6251100140476E
void show_custom_list(webs_t wp)
{
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char cmd_cnt_s[32]= "custom_cnt";
	char cmd_buf[32]= "custom_list";
	
	char cmdlist[MAXLEN] = "";
	strcpy(cmdlist, nvram_safe_get(cmd_buf));
	int realcount = atoi(nvram_safe_get(cmd_cnt_s));
	wordlist = cmdlist;
	show_custom_table_head(wp);
	int cmd_cnt = 0;
	foreach(word, wordlist, next) 
	{
		char *port = word;
		cmd_cnt++;
		char fieldname[64]="";
		char fieldcontent[64]="";

		strcpy(fieldname, strsep(&port, ","));
		strcpy(fieldcontent, strsep(&port, ","));
		show_index(wp, count);
		websWrite(wp,"<td><input name=\"fieldname%d\" value=\"%s\" size=\"40\" maxlength=\"40\"  /></td>", count, fieldname);
		websWrite(wp,"<td><input name=\"fieldcontent%d\" value=\"%s\" size=\"40\" maxlength=\"40\"  /></td>", count, fieldcontent);
		count++;
		
	}
	for (i = count; i < realcount; i++)
	{
		cmd_cnt++;
		show_index(wp, i);
		websWrite(wp,"<td><input name=\"fieldname%d\" value=\"%s\" size=\"40\" maxlength=\"40\"  /></td>",i, "");
		websWrite(wp,"<td><input name=\"fieldcontent%d\" value=\"%s\" size=\"40\" maxlength=\"40\"  /></td>",i, "");
	}
}

void ej_show_custom_list(webs_t wp, int argc, char_t ** argv)
{
	show_custom_list(wp);
}

#endif

void show_mdbs_elm(webs_t wp, int idx, int count, mdbs_param_t *m, char **port)
{

	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	
	show_index(wp, count);
#ifdef HAVE_FF6251100081521B
	websWrite(wp,"<td><input name=\"devname%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",idx,count, m->devname);
	websWrite(wp,"<td><input name=\"sysid%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",idx,count, m->sysid);
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<td><input name=\"gwSn%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"/></td>",idx,count, m->gwSn);
	websWrite(wp,"<td><input name=\"limit%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"/></td>",idx,count, m->limit);
#elif HAVE_FF625310012896D7_LIKONG
	websWrite(wp,"<td><input name=\"groupID%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"/></td>",idx,count, m->groupID);
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
    websWrite(wp,"<td><input name=\"groupID%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"/></td>",idx, count, m->groupID);
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<td><input name=\"service_name%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"/></td>",idx,count, m->service_name);
#elif HAVE_FF625310004168A1_AKS
	websWrite(wp,"<td><input name=\"deviceID%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"/></td>",idx,count, m->deviceID);
#elif HAVE_FF9920221027C2KV
    websWrite(wp,"<td><input name=\"groupID%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"/></td>",idx, count, m->groupID);
#endif
	if(nvram_match_int(devtype, PLC_KELIUJI))
	{
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"16\" maxlength=\"24\"  /></td>",idx,count, m->devaddr);
	}
	else
	{
#ifdef HAVE_FF77300000086E5A_RELAY
		FF77300000086E5A_show_relay(wp,  idx,  count, m->devaddr, NULL);
#else
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\" onblur=\"smtgw_is_number(this,'')\"  /></td>",idx,count, m->devaddr);
#endif
	}
	if(nvram_match_int(devtype, PLC_KELIUJI))
	{
		show_keliuji_type(wp, count, m->func, "func", idx);
	}
	else
	{
		websWrite(wp,"<td><input name=\"func%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx,count, m->func);
		websWrite(wp,"<td><input name=\"startaddr%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx,count, m->startaddr);
		websWrite(wp,"<td><input name=\"cnt%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx, count, m->cnt);
#ifdef HAVE_FF6253300011388E
		show_rdwr_type(wp, count, m->rdwr, "rdwrtype");
#endif
#ifdef HAVE_FF77300000086E5A_RELAY
		FF77300000086E5A_show_data_type(wp,  idx,  count, m->datatype);
#else
		show_data_type(0,wp, count, m->datatype, idx);
#endif
	}
	char portid_tmp[DATA_ID_LEN]="";
	opc_ua_have_special_char_back(m->portid, portid_tmp);
	websWrite(wp,"<td><input name=\"portid%d%d\" value=\"%s\" size=\"8\" maxlength=\"%d\"  onmouseover=\"this.title=this.value\" /></td>",idx, count, portid_tmp, DATA_ID_LEN);
#ifdef HAVE_FF0120230811IDRX
	show_type_item(wp,idx,count,m);
	show_dev_item(wp,idx,count,m);
	websWrite(wp,"<td><input name=\"back_dev%d%d\" value=\"%s\" size=\"6\" maxlength=\"32\" /></td>",idx,count, m->back_dev);
#endif
#if defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	websWrite(wp,"<td><input name=\"unit%d%d\" value=\"%s\" size=\"2\" maxlength=\"10\" /></td>",idx,count, m->unit);
#endif
#ifdef HAVE_FF04202002146LS0
	websWrite(wp,"<td><input name=\"dataname%d%d\" value=\"%s\" size=\"6\" maxlength=\"32\" /></td>",idx,count, m->dataname);
	websWrite(wp,"<td><input name=\"dataunit%d%d\" value=\"%s\" size=\"2\" maxlength=\"10\" /></td>",idx,count, m->dataunit);
#endif

#ifdef HAVE_FF7120200623S31L
	char point[DATA_ID_LEN]={0};
	if(port) {
		strcpy(point, strsep(&(*port), ","));
	}
	websWrite(wp,"<td><input name=\"point%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"smtgw_valid_name(this,'point',SPACE_NO)\" /></td>",idx, count, point);
#endif

#ifdef HAVE_FF62544000694C6D
	char IEDName[64]="";
	if(port) {
		strcpy(IEDName, strsep(&(*port), ","));
	}
	websWrite(wp,"<td><input name=\"IEDName%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"smtgw_valid_name(this,'IEDName',SPACE_NO)\" /></td>",idx, count, IEDName);

	char CKType[64]="";
	if(port) {
		strcpy(CKType, strsep(&(*port), ","));
	}
	websWrite(wp,"<td><input name=\"CKType%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"smtgw_valid_name(this,'CKType',SPACE_NO)\" /></td>",idx, count, CKType);
	websWrite(wp,
		  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.iecpoints + \"\\\" onclick=\\\"window.location.href='/mdbus_iecpoints.asp?index=%s'\\\" />\");\n//]]>\n</script></td>\n",
		  m->portid);
#endif
#ifdef HAVE_FF3620220217P3WK
	show_bind_topic(0, wp,count,m->bind_topic,idx);
	show_change_type(0,wp,count,m->change_type,idx);
	websWrite(wp,"<td><input name=\"change_value%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx,count, m->change_value);
#endif
#ifdef HAVE_FF9020230208426O
	websWrite(wp,"<td><input name=\"threshold%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx,count, m->threshold);
	show_threshold_condition_type(wp, count, m->threshold_condition, idx);
	show_event_type(wp, count, m->eventyp, "eventyp");
#endif
#ifdef HAVE_FF62544000359005
	websWrite(wp,"<td><input name=\"eqpId%d%d\" value=\"%s\" size=\"8\" maxlength=\"128\"/></td>",idx, count, m->eqpId);
#endif
#ifdef HAVE_FF5320220810A8M9
	websWrite(wp,"<td><input name=\"threshold%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx,count, m->threshold);
	show_threshold_condition_type(wp, count, m->threshold_condition, idx);
#endif
#ifndef HAVE_FF62543000115AD4
#ifndef HAVE_FF2620220721BP5V
	show_comm_cust_elm(wp, count, "mdbs", port, port?1:0, (void *)m);
#else
	websWrite(wp,"<td><input name=\"thresholdid%d%d\" value=\"%s\" size=\"8\" maxlength=\"%d\"  onmouseover=\"this.title=this.value\" /></td>",idx,count, m->threshold_id,DATA_ID_LEN);
	websWrite(wp,"<td><input name=\"thresholdvalue%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx,count, m->threshold_value);
#endif
#endif


}

void show_cmd_list(webs_t wp, int idx)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	unsigned char chn_en[24]="";
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	if(!nvram_match(chn_en, "1")) return;
	if(!modbus_plc_type_match(nvram_safe_get(devtype)))
	{
		return;
	}
	
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char cmd_cnt_s[32]="";

#ifdef HAVE_FF2620220721BP5V
	char get_threshold_list_cmd[32]="";
	char threshold_list[2*1024]="";
	
	if(nvram_get(get_threshold_list_cmd) != NULL)
		strcpy(threshold_list,nvram_safe_get(get_threshold_list_cmd));
	char *threshold_next,*threshold_word_list;
	char threshold_word[256] = "";
	threshold_word_list = threshold_list;
#endif

	sprintf(cmd_cnt_s, "mdbscmd_cnt%d", idx);
	char cmd_buf[32]="";
	sprintf(cmd_buf, "mdbscmd_list%d", idx);
	char cmdlist[MAXLEN] = "";
	data_get(cmd_buf, cmdlist, sizeof(cmdlist));
	int realcount = atoi(nvram_safe_get(cmd_cnt_s));
	
	wordlist = cmdlist;

	show_table_head(wp);

	int cmd_cnt = 0;

	mdbs_param_t m;
	char *p;
	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			count++;
			continue;
		}
	
#ifdef HAVE_FF2620220721BP5V
		port[strlen(port)-1]='\0';
#endif
		int delimitercnt = get_delimiter_cnt(word, ',');
		memset(&m, 0, sizeof(mdbs_param_t));

		if(delimitercnt>=5) {
#ifdef HAVE_FF6251100081521B
			if(p=strsep(&port, ",")) strcpy(m.devname,p);
			if(p=strsep(&port, ",")) strcpy(m.sysid,p);
#elif HAVE_FF62536000162198_2
			strcpy(m.gwSn, strsep(&port, ","));
			strcpy(m.limit, strsep(&port, ","));
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
	        strcpy(m.groupID, strsep(&port, ","));
#elif HAVE_FF62535000239393_ROUERT
			strcpy(m.service_name, strsep(&port, ","));
#elif HAVE_FF625310004168A1_AKS
			strcpy(m.deviceID, strsep(&port, ","));
#endif
#ifdef HAVE_FF2620201009IRML
	        strcpy(m.devicename, strsep(&port, ","));
#endif
			strcpy(m.devaddr, strsep(&port, ","));
			strcpy(m.func, strsep(&port, ","));
			strcpy(m.startaddr, strsep(&port, ","));
			strcpy(m.cnt, strsep(&port, ","));
#ifdef HAVE_FF6253300011388E
			strcpy(m.rdwr, strsep(&port, ","));
#endif
			if(p=strsep(&port, ",")) strcpy(m.datatype,p);
			if(p=strsep(&port, ",")) strcpy(m.portid,p);
			
#ifdef HAVE_FF0120230811IDRX
			strcpy(m.type, strsep(&port, ","));
			strcpy(m.dev, strsep(&port, ","));
			strcpy(m.back_dev, strsep(&port, ","));
#endif
#ifdef HAVE_FF3620220217P3WK
			strcpy(m.bind_topic, strsep(&port, ","));
			strcpy(m.change_type, strsep(&port, ","));
			strcpy(m.change_value, strsep(&port, ","));
#endif
#if defined(HAVE_FF59202101221IBC) || defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
			strcpy(m.unit, strsep(&port, ","));
#endif			
#ifdef HAVE_FF2620220721BP5V
			char get_threshold_list_cmd[40]="";
			sprintf(get_threshold_list_cmd,"threshold_mdbs_chn%d_%d_%s",atoi(nvram_safe_get("chn")),atoi(m.devaddr),m.portid);
			char tmp_word[40] ="";
			strcpy(tmp_word,nvram_safe_get(get_threshold_list_cmd));
			char *del = tmp_word;
			if(strstr(del,",")!=NULL)
			{
				strcpy(m.threshold_id, strsep(&del, ","));
				strcpy(m.threshold_value, del);
			}
#endif
#ifdef HAVE_FF5320220810A8M9
			strcpy(m.threshold, strsep(&port, ","));
			strcpy(m.threshold_condition, strsep(&port, ","));
#endif
#ifdef HAVE_FF04202002146LS0
			strcpy(m.dataname, strsep(&port, ","));
			strcpy(m.dataunit, strsep(&port, ","));
#endif
#ifdef HAVE_FF9020230208426O
			strcpy(m.threshold, strsep(&port, ","));
			strcpy(m.threshold_condition, strsep(&port, ","));
			strcpy(m.eventyp, strsep(&port, ","));
#endif
#ifdef HAVE_FF62544000359005
			strcpy(m.eqpId, strsep(&port, ","));
#endif
		}
		show_mdbs_elm(wp,idx, count, &m, &port);
			
		count++;
		
	}
	
	for (i = count; i < realcount; i++){
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			continue;
		}
		memset(&m, 0, sizeof(mdbs_param_t));
		show_mdbs_elm(wp,idx, i, &m, NULL);

	}

}

#ifdef HAVE_FF9020210511VNRB_ROUERT

void show_mdbs_elm_add_read_write(webs_t wp, int idx, int count, mdbs_param_t *m, char **port)
{

	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	
	show_index(wp, count);
#if 0
#ifdef HAVE_FF6251100081521B
	websWrite(wp,"<td><input name=\"devname%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",idx,count, m->devname);
	websWrite(wp,"<td><input name=\"sysid%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",idx,count, m->sysid);
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<td><input name=\"gwSn%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"/></td>",idx,count, m->gwSn);
	websWrite(wp,"<td><input name=\"limit%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"/></td>",idx,count, m->limit);
#elif HAVE_FF625310012896D7_LIKONG
	websWrite(wp,"<td><input name=\"groupID%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"/></td>",idx,count, m->groupID);
#endif
#endif
	if(nvram_match_int(devtype, PLC_KELIUJI))
	{
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"16\" maxlength=\"24\"  /></td>",idx,count, m->devaddr);
	}
	else
	{
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\" onblur=\"smtgw_is_number(this,'')\"  /></td>",idx,count, m->devaddr);
	}
	if(nvram_match_int(devtype, PLC_KELIUJI))
	{
		show_keliuji_type(wp, count, m->func, "func", idx);
	}
	else
	{
		websWrite(wp,"<td><input name=\"func%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx,count, m->func);
		websWrite(wp,"<td><input name=\"startaddr%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx,count, m->startaddr);
		websWrite(wp,"<td><input name=\"cnt%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx, count, m->cnt);
#if 1//def HAVE_FF6253300011388E
		show_rdwr_type(wp, count, m->rdwr, "rdwrtype");
#endif
		show_data_type(0,wp, count, m->datatype, idx);
	}
	char portid_tmp[DATA_ID_LEN]="";
	opc_ua_have_special_char_back(m->portid, portid_tmp);
	websWrite(wp,"<td><input name=\"portid%d%d\" value=\"%s\" size=\"8\" maxlength=\"%d\"  onmouseover=\"this.title=this.value\" /></td>",idx, count, portid_tmp, DATA_ID_LEN);
#if 0//def HAVE_FF62544000694C6D
	char IEDName[64]="";
	if(port) {
		strcpy(IEDName, strsep(&(*port), ","));
	}
	websWrite(wp,"<td><input name=\"IEDName%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"smtgw_valid_name(this,'IEDName',SPACE_NO)\" /></td>",idx, count, IEDName);

	char CKType[64]="";
	if(port) {
		strcpy(CKType, strsep(&(*port), ","));
	}
	websWrite(wp,"<td><input name=\"CKType%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"smtgw_valid_name(this,'CKType',SPACE_NO)\" /></td>",idx, count, CKType);
	websWrite(wp,
		  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.iecpoints + \"\\\" onclick=\\\"window.location.href='/mdbus_iecpoints.asp?index=%s'\\\" />\");\n//]]>\n</script></td>\n",
		  m->portid);
#endif
#ifndef HAVE_FF62543000115AD4
	show_comm_cust_elm(wp, count, "mdbs", port, port?1:0, (void *)m);
#endif


}

void show_cmd_list_add_read_write(webs_t wp, int idx)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	unsigned char chn_en[24]="";
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	if(!nvram_match(chn_en, "1")) return;
	if(!modbus_plc_type_match(nvram_safe_get(devtype)))
	{
		return;
	}
	
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char cmd_cnt_s[32]="";
	sprintf(cmd_cnt_s, "mdbscmd_cnt%d", idx);
	char cmd_buf[32]="";
	sprintf(cmd_buf, "mdbscmd_list%d", idx);
	char cmdlist[MAXLEN] = "";
	strcpy(cmdlist,nvram_safe_get(cmd_buf));

	int realcount = atoi(nvram_safe_get(cmd_cnt_s));
	
	wordlist = cmdlist;

	show_table_head_add_read_write(wp);

	int cmd_cnt = 0;

	mdbs_param_t m;
	
	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		int delimitercnt = get_delimiter_cnt(word, ',');
		memset(&m, 0, sizeof(mdbs_param_t));

		if(delimitercnt>=6) {
#if defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)
	        strcpy(m.devicename, strsep(&port, ","));
#endif
			strcpy(m.devaddr, strsep(&port, ","));
			strcpy(m.func, strsep(&port, ","));
			strcpy(m.startaddr, strsep(&port, ","));
			strcpy(m.cnt, strsep(&port, ","));
#if 1//def HAVE_FF6253300011388E
			strcpy(m.rdwr, strsep(&port, ","));
#endif
			strcpy(m.datatype, strsep(&port, ","));
			strcpy(m.portid, strsep(&port, ","));
		}
		show_mdbs_elm_add_read_write(wp,idx, count, &m, &port);
			
		count++;
		
	}
	
	for (i = count; i < realcount; i++){
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			continue;
		}
		memset(&m, 0, sizeof(mdbs_param_t));
		show_mdbs_elm_add_read_write(wp,idx, i, &m, NULL);

	}

}


#endif

<<<<<<< HEAD
void ej_show_mdbs_cmd_list(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_FF91202111305171
	show_cmd_list_2(wp, atoi(nvram_safe_get("chn")));
#elif HAVE_FF27202111292Y68
	show_FF27202111292Y68_Modbus_list(wp, atoi(nvram_safe_get("chn")));
#elif HAVE_FF62564000194A7B
	FF62564000194A7B_Show_Modbus_list(wp, atoi(nvram_safe_get("chn")));
#else
	show_cmd_list(wp, atoi(nvram_safe_get("chn")));
#endif
=======
#ifdef HAVE_FF3620220217P3WK
typedef struct group_param_s
{
	char chnid[20];
	char device_id[20];
	char data_id[20];
} group_param_t;

int countDistinct(char *devid[], int length, char *distinct[]) {
    int distinctCount = 0;
    int i, j;
    int isDuplicate;

    for (i = 0; i < length; i++) {
        isDuplicate = 0;
        for (j = 0; j < distinctCount; j++) {
            if (strcmp(devid[i], distinct[j]) == 0) {
                isDuplicate = 1;
                break;
            }
        }
        if (!isDuplicate) {
            distinct[distinctCount] = malloc(strlen(devid[i]) + 1);
            if (distinct[distinctCount] == NULL) {
                //printf("ÄÚ´æ·ÖÅäÊ§°Ü\n");
                return -1; 
            }
            strcpy(distinct[distinctCount], devid[i]);
            distinctCount++;
        }
    }

    return distinctCount;
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
}

void get_point_devid(char **devid,int *devid_cnt,char *table)
{
	char word[256] = "";
	char *next, *wordlist;
	char devlist[1280] = "";
	data_get(table, devlist, sizeof(devlist));
	int count=0;
	foreach (word, devlist, next)
	{
		char *port = word;
		char devaddr[10] = "";
		strcpy(devaddr, strsep(&port, ","));
		if(strlen(devaddr) > 0)
		{
			// if(devid[count] == NULL)
			// {
				devid[count] = (char*)malloc(5*sizeof(char));
				strcpy(devid[count],devaddr);
				count++;
			// }
		}
	}
	*devid_cnt = count;

}
void show_associated_point(webs_t wp)
{
	websWrite(wp, "<select name=");
	websWrite(wp, "\"associated_point%d\" \">\n", atoi(nvram_safe_get("groupchn")));
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	char buf[38] = "";
	char associated_point[10] = "";
	sprintf(associated_point,"associated_point%d",atoi(nvram_safe_get("groupchn")));
	sprintf(buf,"grouppoint_cnt%d",atoi(nvram_safe_get("groupchn")));
	int cnt = atoi(nvram_safe_get(buf));
	char associated_point_value[10] = "";
	strcpy(associated_point_value,nvram_safe_get(associated_point));
	s_select_option_t sl[128];
	char tmp_val[10] = "";
	char tmp_lab[10] = "";
	char curval[10] = "";
	for(int i = 0; i < cnt; i++)
	{
		sprintf(tmp_val,"%d",i+1);
		sprintf(tmp_lab,"序号%d",i+1);
		sl[i].option_val = (char*)malloc(10*sizeof(char));
		sl[i].option_lab = (char*)malloc(30*sizeof(char));
		sl[i].curval = (char*)malloc(10*sizeof(char));

		strcpy(sl[i].option_val,tmp_val);
		strcpy(sl[i].option_lab,tmp_lab);
		strcpy(sl[i].curval,associated_point_value);
	}

	for(int k=0;k<cnt;k++) {
		smtgw_show_select_option(wp, &sl[k]);
	}

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");

	for(int ii = 0; ii < cnt; ii++)
	{
		if(sl[ii].option_val != NULL)
			free(sl[ii].option_val);

		if(sl[ii].option_lab != NULL)
			free(sl[ii].option_lab);

		if(sl[ii].curval != NULL)
			free(sl[ii].curval);
	}
}

void ej_show_associated_point(webs_t wp,int argc, char_t ** argv)
{
	show_associated_point(wp);
}

void get_point_dataid(char **dataid,int *dataid_cnt,char *table,char *cur_devid,int cmd_type)
{
	char word[256] = "";
	char *next, *wordlist;
	char devlist[1280] = "";
	data_get(table, devlist, sizeof(devlist));
	int count=0;
	foreach (word, devlist, next)
	{
		char *port = word;
		if(cmd_type == 1 || cmd_type == 4 ||cmd_type == 5 ||cmd_type == 9)
		{
			char portid[128] = "";
			char tmp_devid[10] = "";
			for(int i=0;i<7;i++)
			{
				if(i == 0)strcpy(tmp_devid, strsep(&port, ","));
				if(i != 5 && i != 0)
				{
					strsep(&port, ",");
				}else{
					strcpy(portid, strsep(&port, ","));
				}
			}

			if(strcmp(tmp_devid,cur_devid) != 0)continue;
			if(strlen(portid)>0)
			{
				dataid[count] = (char*)malloc(128*sizeof(char));
				strcpy(dataid[count],portid);
				count++;
			}
		}else if(cmd_type == 2)
		{
			char portid[128] = "";
			char tmp_devid[10] = "";
			for(int i=0;i<6;i++)
			{
				if(i == 0)strcpy(tmp_devid, strsep(&port, ","));
				if(i != 4 && i != 0)
				{
					strsep(&port, ",");
				}else{
					strcpy(portid, strsep(&port, ","));
				}
			}
			if(strcmp(tmp_devid,cur_devid) != 0)continue;
			if(strlen(portid)>0)
			{
				dataid[count] = (char*)malloc(128*sizeof(char));
				strcpy(dataid[count],portid);
				count++;
			}
		}else if(cmd_type == 8)
		{
			char portid[128] = "";
			char tmp_devid[10] = "";
			for(int i=0;i<8;i++)
			{
				if(i == 0)strcpy(tmp_devid, strsep(&port, ","));
				if(i != 6 && i != 0)
				{
					strsep(&port, ",");
				}else{
					strcpy(portid, strsep(&port, ","));
				}
			}

			if(strcmp(tmp_devid,cur_devid) != 0)continue;
			if(strlen(portid)>0)
			{
				dataid[count] = (char*)malloc(128*sizeof(char));
				strcpy(dataid[count],portid);
				count++;
			}
		}
	}
	*dataid_cnt = count;
}

int group_get_table_string(char *cmd, unsigned int devtyp)
{
	int ret = 0;
	if (devtyp == PLC_MITSUBSHI_MELSEC_ETHBIN || devtyp == PLC_MITSUBSHI_MELSEC_ETHASCII || devtyp == PLC_FX1S || devtyp == PLC_FX3U_3G || devtyp == PLC_MITSUBISHI_Q02 || devtyp == PLC_FX5U || devtyp == PLC_FX3U_ETH || devtyp == PLC_MITSUBISHI_Q02U || devtyp == PLC_MITSUBISHI_MELSEC4C_QL)
	{
		sprintf(cmd, "fx1s_cmd");
		ret = 1;
	}
	else if (devtyp == PLC_MDBS_RTU || devtyp == PLC_MDBS_TCP || devtyp == PLC_MDBS_ASCII)
	{
		sprintf(cmd, "mdbscmd_list");
		ret = 2;
	}
	else if (devtyp == PLC_DLT645_1997 || devtyp == PLC_DLT645_2007)
	{
		sprintf(cmd, "dlt645_cmd");
		ret = 3;
	}
	else if (devtyp == PLC_LS_XGB_CNET || devtyp == PLC_LS_XGB_CNET_TCP)
	{
		sprintf(cmd, "ls_cmd");
		ret = 4;
	}
	else if (devtyp == PLC_S7_200_PPI)
	{
		sprintf(cmd, "s7_200_cmd");
		ret = 5;
	}
	else if (devtyp == PLC_OPC_UA)
	{
		sprintf(cmd, "opcua_cmd");
		ret = 6;
	}
	else if (devtyp == PLC_M_BUS)
	{
		sprintf(cmd, "mbus_cmd");
		ret = 7;
	}
	else if (devtyp == PLC_S7_300_MPI || devtyp == PLC_S7_300_TCP || devtyp == PLC_S7_SMT200 || devtyp == PLC_S7_SMT200_TCP || devtyp == PLC_S7_1200 || devtyp == PLC_PROFINET)
	{
		sprintf(cmd, "s7_300_cmd");
		ret = 8;
	}
	else
	{
		sprintf(cmd, "tm200_cmd");
		ret = 9;
	}
	return ret;
}

void show_data_id(webs_t wp, int count, char *dataid_value, char *devid_value,int idx,int chn)
{
	char tmp_chnid[20] = "";
	sprintf(tmp_chnid,"chnid%d%d",idx,count);
	char tmp_chnid_value[5] = "";
	strcpy(tmp_chnid_value,nvram_safe_get(tmp_chnid));

	char tmp_devid[20] = "";
	sprintf(tmp_devid,"devid%d%d",idx,count);
	char tmp_devid_value[20] = "";
	strcpy(tmp_devid_value,nvram_safe_get(tmp_devid));
	char cur_devid[20] = "";
	if(strlen(tmp_devid_value) > 0)
	{
		strcpy(cur_devid,tmp_devid_value);
		nvram_unset(tmp_devid);
	}else{
		strcpy(cur_devid,devid_value);
	}

	int tmp_chn = chn;
	if(strlen(tmp_chnid_value) > 0)
	{
		tmp_chn = atoi(tmp_chnid_value);
		nvram_unset(tmp_chnid);
	}


	char devtyp[30] = "";
	char cmd[30];
	sprintf(devtyp,"devtyp%d",tmp_chn);
	unsigned int devty = atoi(nvram_safe_get(devtyp));
	char *dataid[128];
	int dataid_cnt = 0;

	char table[64] = "";
	char str[64] = "";
	int cmd_type = group_get_table_string(str, devty);
	sprintf(table, "%s%d", str,tmp_chn);
	get_point_dataid(dataid,&dataid_cnt,table,cur_devid,cmd_type);

	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"portid%d%d\" \">\n", idx,count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");
	
	

	s_select_option_t sl[128];
	for(int i = 0; i < dataid_cnt; i++)
	{
		sl[i].option_val = (char*)malloc(128*sizeof(char));
		sl[i].option_lab = (char*)malloc(128*sizeof(char));
		sl[i].curval = (char*)malloc(128*sizeof(char));

		strcpy(sl[i].option_val,dataid[i]);
		strcpy(sl[i].option_lab,dataid[i]);
		strcpy(sl[i].curval,dataid_value);
	}

	for(int k=0;k<dataid_cnt;k++) {
		smtgw_show_select_option(wp, &sl[k]);
	}


	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");

_mem_free:
	for(int ii = 0; ii < dataid_cnt;ii++)
	{
		if(sl[ii].option_val != NULL)
			free(sl[ii].option_val);

		if(sl[ii].option_lab != NULL)
			free(sl[ii].option_lab);

		if(sl[ii].curval != NULL)
			free(sl[ii].curval);
		if(dataid[ii] != NULL)
			free(dataid[ii]);
	}
}

void show_dev_id(webs_t wp, int count, char *devid_value, int idx,int chn)
{
	char tmp_chnid[20] = "";
	sprintf(tmp_chnid,"chnid%d%d",idx,count);
	char tmp_chnid_value[5] = "";
	strcpy(tmp_chnid_value,nvram_safe_get(tmp_chnid));

	char tmp_devid[20] = "";
	sprintf(tmp_devid,"devid%d%d",idx,count);
	char tmp_devid_value[20] = "";
	strcpy(tmp_devid_value,nvram_safe_get(tmp_devid));
	char cur_devid[20] = "";
	if(strlen(tmp_devid_value) > 0)
	{
		strcpy(cur_devid,tmp_devid_value);
	}else{
		strcpy(cur_devid,devid_value);
	}

	int tmp_chn = chn;
	if(strlen(tmp_chnid_value) > 0)
	{
		tmp_chn = atoi(tmp_chnid_value);
		//nvram_unset(tmp_chnid);
	}


	char devtyp[30] = "";
	char cmd[30];
	sprintf(devtyp,"devtyp%d",tmp_chn);
	unsigned int devty = atoi(nvram_safe_get(devtyp));
	char *devid[128];
	int devid_cnt = 0;

	char table[64] = "";
	char str[64] = "";
	group_get_table_string(str, devty);
	sprintf(table, "%s%d", str,tmp_chn);
	get_point_devid(devid,&devid_cnt,table);
	char *distinct[128]; 
    int distinctCount;
    distinctCount = countDistinct(devid, devid_cnt, distinct);

	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"devid%d%d\" onchange=\"group_devid_change(this,this.form.devid%d%d.selectedIndex,this.form)\">\n", idx,count,idx,count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");
	
	

	s_select_option_t sl[128];
	for(int i = 0; i < distinctCount; i++)
	{
		sl[i].option_val = (char*)malloc(10*sizeof(char));
		sl[i].option_lab = (char*)malloc(30*sizeof(char));
		sl[i].curval = (char*)malloc(10*sizeof(char));

		strcpy(sl[i].option_val,distinct[i]);
		strcpy(sl[i].option_lab,distinct[i]);
		strcpy(sl[i].curval,cur_devid);
	}

	for(int k=0;k<distinctCount;k++) {
		smtgw_show_select_option(wp, &sl[k]);
	}


	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");

_mem_free:
	for(int ii = 0; ii < distinctCount;ii++)
	{
		if(sl[ii].option_val != NULL)
			free(sl[ii].option_val);

		if(sl[ii].option_lab != NULL)
			free(sl[ii].option_lab);

		if(sl[ii].curval != NULL)
			free(sl[ii].curval);
		if(distinct[ii] != NULL)
			free(distinct[ii]);
	}

	for(int jj = 0; jj < devid_cnt;jj++)
	{
		if(devid[jj] != NULL)
			free(devid[jj]);
	}
	
}

void show_chn_id(webs_t wp, int count, char *chn_value, int idx)
{
	char tmp_chnid[20] = "";
	sprintf(tmp_chnid,"chnid%d%d",idx,count);
	char tmp_chnid_value[5] = "";
	strcpy(tmp_chnid_value,nvram_safe_get(tmp_chnid));

	char tmp_chn[10] = "";
	if(!strcmp(chn_value,"0"))
	{
		strcpy(tmp_chn,"1");
	}else{
		strcpy(tmp_chn,chn_value);
	}
	

	if(strlen(tmp_chnid_value) > 0)
	{
		strcpy(tmp_chn,tmp_chnid_value);
	}

	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"chnid%d%d\" onchange=\"group_chnid_change(this,this.form.chnid%d%d.selectedIndex,this.form)\">\n", idx,count,idx,count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");
	s_select_option_t sl[10];
	int chn = atoi(nvram_safe_get("chnlistcnt"));
	sl[0].option_val = "1";
	sl[0].option_lab = "COM1";
	sl[0].curval = (char*)malloc(10*sizeof(char));
	strcpy(sl[0].curval,tmp_chn);
	int ethcnt = chn-6;
	char tmp_val[10] = "";
	char tmp_lab[10] = "";
	char curval[10] = "";
	for(int i = 0; i < ethcnt; i++)
	{
		
		sprintf(tmp_val,"%d",i+7);
		sprintf(tmp_lab,"ETH%d",i+1);
		
		sl[i+1].option_val = (char*)malloc(10*sizeof(char));
		sl[i+1].option_lab = (char*)malloc(30*sizeof(char));
		sl[i+1].curval = (char*)malloc(10*sizeof(char));
		strcpy(sl[i+1].option_val,tmp_val);
		strcpy(sl[i+1].option_lab,tmp_lab);
		strcpy(sl[i+1].curval,tmp_chn);
	}

	for(int k=0;k<chn-5;k++) {
		smtgw_show_select_option(wp, &sl[k]);
	}


	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");

_mem_free:
	for(int ii = 0; ii < chn-5;ii++)
	{
		if(ii == 0)
		{
			if(sl[ii].curval != NULL)
				free(sl[ii].curval);

			continue;
		}
		if(sl[ii].option_val != NULL)
			free(sl[ii].option_val);

		if(sl[ii].option_lab != NULL)
			free(sl[ii].option_lab);

		if(sl[ii].curval != NULL)
			free(sl[ii].curval);
	}
}

void show_group_elm(webs_t wp, int idx, int count, group_param_t *m, char **port)
{
	show_index(wp, count);
	show_chn_id(wp,count,m->chnid,idx);
	int tmp_chn = atoi(m->chnid);
	if(tmp_chn == 0)
	{
		tmp_chn = 1;
	}
	show_dev_id(wp,count,m->device_id,idx,tmp_chn);

	char tmp_devid[128] = "";

	if(strlen(m->device_id)>0)
	{
		strcpy(tmp_devid,m->device_id);
	}else{
		strcpy(tmp_devid,"1");
	}
	show_data_id(wp,count,m->data_id,tmp_devid,idx,tmp_chn);
	websWrite(wp,"</tr>\n");
}

void get_cur_page_cnt_group(int *curpage, int *totalpage, char *count)
{
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("groupchn"));
	char cmd_cnt_s[48]="";
	sprintf(cmd_cnt_s, "%s%s", count, chn);
	int totalcnt = atoi(nvram_safe_get(cmd_cnt_s));
	*curpage = atoi(nvram_safe_get("page_idx_group"))+1;
	*totalpage = totalcnt/MAXNUM+(totalcnt%MAXNUM==0?0:1);
	if((*curpage)>(*totalpage)) {
		*curpage = 1;
		nvram_set("page_idx_group", "0");
	}
	if((*totalpage)==0) *totalpage = 1;
}

void show_group_table_head(webs_t wp)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt_group(&curpage, &totalpage, "grouppoint_cnt");

	int colspan = 4;
	
	websWrite(wp, "<tr><th colspan=\"%d\"><script type=\"text/javascript\">Capture(smtgw.group_member)</script>(page %d/total %d)</th></tr>", colspan, curpage, totalpage);

	websWrite(wp, "<tr>");
	show_table_sn(wp);

	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.chnid)</script></th>");

	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devId)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataID)</script></th>");
	websWrite(wp, "</tr>");
	
}

void show_point_list(webs_t wp, int idx)
{
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char cmd_cnt_s[32]="";
	sprintf(cmd_cnt_s, "grouppoint_cnt%d", idx);
	char cmd_buf[32]="";
	sprintf(cmd_buf, "grouppoint_list%d", idx);
	char cmdlist[MAXLEN] = "";
	data_get(cmd_buf, cmdlist, sizeof(cmdlist));
	int realcount = atoi(nvram_safe_get(cmd_cnt_s));
	wordlist = cmdlist;

	show_group_table_head(wp);
	int cmd_cnt = 0;

	group_param_t m;
	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		
		int delimitercnt = get_delimiter_cnt(word, ',');
		memset(&m, 0, sizeof(group_param_t));

		if(delimitercnt>=2) {
			strcpy(m.chnid, strsep(&port, ","));
			strcpy(m.device_id, strsep(&port, ","));
			// strcpy(m.data_id, strsep(&port, ","));	
		}
		if(port==NULL)
		{
			strcpy(m.data_id, "");	
		}else{
			strcpy(m.data_id, port);
		}
			
		show_group_elm(wp,idx, count, &m, NULL);
			
		count++;
	}
	for (i = count; i < realcount; i++){
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			continue;
		}
		memset(&m, 0, sizeof(group_param_t));
		show_group_elm(wp,idx, i, &m, NULL);
	}
}

void ej_show_group_point_list(webs_t wp, int argc, char_t ** argv)
{
	show_point_list(wp, atoi(nvram_safe_get("groupchn")));
}
#endif
#ifdef HAVE_FF6620231109EUWD
#include "../../../customized/FF6620231109EUWD/FF6620231109EUWD.h"
char *datatyp[] = {
    "Ua谐波数据","Ia谐波数据","Ub谐波数据","Ib谐波数据","Uc谐波数据","Ic谐波数据","Pa谐波功率数据","Qa谐波功率数据","Pb谐波功率数据","Qb谐波功率数据","Pc谐波功率数据","Qc谐波功率数据",
	"四相实时数据","四相基本数据MAX","四相基本数据MIN","四相基本数据AVG","四相基本数据CP95","谐波Ua含量数据MAX","谐波Ua含量数据MIN","谐波Ua含量数据AVG","谐波Ua含量数据CP95","谐波Ia含量数据MAX",
	"谐波Ia含量数据MIN","谐波Ia含量数据AVG","谐波Ia含量数据CP95","谐波Ub含量数据MAX","谐波Ub含量数据MIN","谐波Ub含量数据AVG","谐波Ub含量数据CP95","谐波Ib含量数据MAX","谐波Ib含量数据MIN",
	"谐波Ib含量数据AVG","谐波Ib含量数据CP95","谐波Uc含量数据MAX","谐波Uc含量数据MIN","谐波Uc含量数据AVG","谐波Uc含量数据CP95","谐波Ic含量数据MAX","谐波Ic含量数据MIN","谐波Ic含量数据AVG",
	"谐波Ic含量数据CP95","谐波Ua功率数据MAX","谐波Ua功率数据MIN","谐波Ua功率数据AVG","谐波Ua功率数据CP95","谐波Ia功率数据MAX","谐波Ia功率数据MIN","谐波Ia功率数据AVG","谐波Ia功率数据CP95",
	"谐波Ub功率数据MAX","谐波Ub功率数据MIN","谐波Ub功率数据AVG","谐波Ub功率数据CP95","谐波Ib功率数据MAX","谐波Ib功率数据MIN","谐波Ib功率数据AVG","谐波Ib功率数据CP95","谐波Uc功率数据MAX",
	"谐波Uc功率数据MIN","谐波Uc功率数据AVG","谐波Uc功率数据CP95","谐波Ic功率数据MAX","谐波Ic功率数据MIN","谐波Ic功率数据AVG","谐波Ic功率数据CP95"
};



typedef struct pqmtc_param_s
{
	int is_collect; 
	char report_period[10];
	char collect_period[10];
	char nvram_key[48];
} pqmtc_param_t;


void show_pqmtc_table_head(webs_t wp)
{
	// int curpage; 
	// int totalpage;
	// get_cur_page_cnt(&curpage, &totalpage, "mdbscmd_cnt");


	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	int colspan = 5;
	websWrite(wp, "<tr><th colspan=\"%d\"><script type=\"text/javascript\">Capture(smtgw.pqmtc_datalist)</script></th></tr>",colspan);

	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.pqmtc_dataname)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.pqmtc_iscollect)</script><input type=\"checkbox\" onclick=\"pqmtc_checkboxOnclick(this)\" /></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.pqmtc_report_period)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.pqmtc_collect_period)</script></th>");
	// show_change_checkbox(wp);
	websWrite(wp, "</tr>");
	
}

void show_pqmtc_list(webs_t wp, int idx)
{
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));
	char cmd_cnt_s[64]="";
	char word[256]="";
	char *next, *wordlist;
	show_pqmtc_table_head(wp);
	for(int i = 0;i < 65;i++)
	{
		sprintf(cmd_cnt_s, "%s%s", datatyp_key[i],chn);
		char cmd_buf[48]="";
		strcpy(cmd_buf,nvram_safe_get(cmd_cnt_s));
		wordlist = cmd_buf;
		char is_collect[5]="";
		char report[32]="";
		char collect[32]="";
		foreach(word, wordlist, next) {
			char *port = word;

			strcpy(is_collect,strsep(&port,","));
			strcpy(report,strsep(&port,","));
			// if(port!=NULL)strcpy(collect,port);
			strcpy(collect,strsep(&port,","));
		}

		websWrite(wp, "<tr><td>%d</td>\n", i+1);
		websWrite(wp, "<td><input type=\"text\" readonly=\"readonly\" name=\"%s\" value=\"%s\" size=\"16\" maxlength=\"30\"  /></td>",
				datatyp_key[i], datatyp[i]);
		 websWrite(wp, "<td><input id=\"pqmtc_enb%d\" type=\"checkbox\" value=\"1\" name=\"pqmtc_enb%d\"", i, i);
		if(atoi(is_collect) == 1)
		{
			websWrite(wp, "checked=\"checked\"");
		}
		websWrite(wp,"/></td>\n");

		// if(strlen(report) == 0)
		// {
		// 	strcpy(report,"600");
		// }

		// if(strlen(collect) == 0)
		// {
		// 	strcpy(collect,"5000");
		// }
		websWrite(wp,"<td><input name=\"pqmtc_report%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",i,report);
		websWrite(wp,"<td><input name=\"pqmtc_collect%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",i,collect);
	}
}

void ej_show_pqmtc_list(webs_t wp, int argc, char_t ** argv)
{
	show_pqmtc_list(wp, atoi(nvram_safe_get("chn")));
}
#endif
void ej_show_mdbs_cmd_list(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_FF91202111305171
	show_cmd_list_2(wp, atoi(nvram_safe_get("chn")));
#elif HAVE_FF27202111292Y68
	show_FF27202111292Y68_Modbus_list(wp, atoi(nvram_safe_get("chn")));
#elif HAVE_FF62564000194A7B
	FF62564000194A7B_Show_Modbus_list(wp, atoi(nvram_safe_get("chn")));
#elif HAVE_FF9020210511VNRB_FG100
	show_cmd_list_add_read_write(wp, atoi(nvram_safe_get("chn")));
#else
	show_cmd_list(wp, atoi(nvram_safe_get("chn")));
#endif
}

void show_mbus_status(webs_t wp, int count, char *stat)
{
	websWrite(wp, "<td><input type=\"checkbox\" value=\"1\" name=\"stat_%d\"", count);
	if(!strcmp(stat, "1")) {
		websWrite(wp, "checked=\"checked\"");
	}
	websWrite(wp,"/></td>\n");
}


void show_s7_200_rgst_type(webs_t wp, int count, char *datatype)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"addrtype%d\" id=\"addrtype%d\">\n",count, count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "V");
	if (!strcmp(datatype, "V")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "V");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "M");
	if (!strcmp(datatype, "M")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "M");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "Q");
	if (!strcmp(datatype, "Q")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "Q");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "I");
	if (!strcmp(datatype, "I")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "I");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "SM");
	if (!strcmp(datatype, "SM")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "SM");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "S");
	if (!strcmp(datatype, "S")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "S");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "AI");
	if (!strcmp(datatype, "AI")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "AI");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "AQ");
	if (!strcmp(datatype, "AQ")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "AQ");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "C");
	if (!strcmp(datatype, "C")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "C");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "T");
	if (!strcmp(datatype, "T")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "T");

	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}

void show_s7_300_rgst_type(webs_t wp, int count, char *addrtype, char *datatype)
{
	websWrite(wp, "<td><select id=\"s7_300_addrtype%d\" name=", count);
	char devtyp[64]="";
	sprintf(devtyp,"devtyp%s",nvram_safe_get("chn"));
	
	websWrite(wp, "\"s7_300_addrtype%d\" onchange=\"rgsttype_change('%s','plc_addridx%d', 's7_300_addrtype%d')\" >\n",count, nvram_safe_get(devtyp), count, count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", addrtype);
	websWrite(wp, " selected=\\\"selected\\\"");
	websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", "none");
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}


void show_s7_1200_rgst_type(webs_t wp, int count, char *addrtype, char *datatype)
{
	char devtyp[64]="";
	sprintf(devtyp,"devtyp%s",nvram_safe_get("chn"));
	websWrite(wp, "<td><select id=\"s7_300_addrtype%d\" name=", count);
	//websWrite(wp, "\"s7_300_addrtype%d\">\n",count);
	websWrite(wp, "\"s7_300_addrtype%d\" onchange=\"rgsttype_change('%s','plc_addridx%d', 's7_300_addrtype%d')\" >\n",count, nvram_safe_get(devtyp), count, count);
	
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", addrtype);
	websWrite(wp, " selected=\\\"selected\\\"");
	websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", "none");
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}



void show_s7_smt200_rgst_type(webs_t wp, int count, char *addrtype, char *datatype)
{
	char devtyp[64]="";
	sprintf(devtyp,"devtyp%s",nvram_safe_get("chn"));

	websWrite(wp, "<td><select id=\"s7_300_addrtype%d\" name=", count);
	//websWrite(wp, "\"s7_300_addrtype%d\">\n",count);
	websWrite(wp, "\"s7_300_addrtype%d\" onchange=\"rgsttype_change('%s','plc_addridx%d', 's7_300_addrtype%d')\" >\n",count, nvram_safe_get(devtyp), count, count);
	
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", addrtype);
	websWrite(wp, " selected=\\\"selected\\\"");
	websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", "none");
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}

void show_fx1s_rgst_type(webs_t wp, int count, char *datatype, char *type)
{
	websWrite(wp, "<td><select id=\"fx1s_addrtype%d\"name=", count);
	websWrite(wp, "\"fx1s_addrtype%d\">\n",count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", datatype);
	websWrite(wp, " selected=\\\"selected\\\"");
	websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", "none");
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}


void show_SIEMENS_rgst_type(webs_t wp, char *devtyp, int count, char *addrtype, char *datatype)
{
	if(smtgw_nv_match_int(devtyp, PLC_S7_SMT200_TCP)||smtgw_nv_match_int(devtyp, PLC_S7_SMT200)) {
		show_s7_smt200_rgst_type(wp, count, addrtype, datatype);
	}else if(smtgw_nv_match_int(devtyp, PLC_S7_1200)) {
		show_s7_1200_rgst_type(wp, count, addrtype,datatype);
	}
	/*
	else if(smtgw_nv_match_int(devtyp, PLC_PROFINET)) {
		websWrite(wp,"<td><input name=\"s7_300_addrtype%d\" value=\"%s\" size=\"8\" maxlength=\"%d\"  onmouseover=\"this.title=this.value\" /></td>",count, addrtype, 12);
	}
	*/
	else {
		show_s7_300_rgst_type( wp, count, addrtype, datatype);
	}
}

void show_SIEMENS_addridx(webs_t wp, char *devtyp, char *addrtype, int count, char *addridx)
{
	int f = 0;
	if(strlen(addrtype)<2) {
		goto result;
	}
	if(nvram_match_int(devtyp, PLC_S7_300_MPI)||nvram_match_int(devtyp, PLC_S7_300_TCP)) {
		if(!strcmp(addrtype, "DBn_DBX(65534.7)")||!strcmp(addrtype, "DBn.DBW(65534)")
			||!strcmp(addrtype, "DBn.DBD(65534)")||!strcmp(addrtype, "DBn_DBW(65534)")
			||!strcmp(addrtype, "DBn_DBD(65534)")) {
			f = 1;
		}
	}
	if(nvram_match_int(devtyp, PLC_S7_SMT200_TCP)||nvram_match_int(devtyp, PLC_S7_SMT200)) {
		if((!strcmp(addrtype, "VD"))||(!strcmp(addrtype,"VW"))||(!strcmp(addrtype,"VByte"))) {
			f = 1;
		}
	}
	if(nvram_match_int(devtyp, PLC_S7_1200)) {
		if(!strcmp(addrtype, "DBn_DBX(65535.7)")||!strcmp(addrtype, "DBn.DBW(65534)")||!strcmp(addrtype, "DBn.DBD(65532)")) {
			f = 1;
		}
	}
result:
	if(nvram_match_int(devtyp, PLC_S7_SMT200)||nvram_match_int(devtyp, PLC_S7_SMT200_TCP)||nvram_match_int(devtyp, PLC_PROFINET)) {
		;
	}
	else{
		if(f) {
			websWrite(wp,"<td><input id=\"plc_addridx%d\" name=\"plc_addridx%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",count, count, addridx);
		}else {
			websWrite(wp,"<td><input id=\"plc_addridx%d\" name=\"plc_addridx%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  disabled=\"disabled\"/></td>",count, count, addridx);
		}
	}
}

void show_dlt645_table_head(webs_t wp)
{
	
	
	char devtyp[32]="";
	char count[64]="";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));
	int curpage; 
	int totalpage;
	get_cur_page_cnt(&curpage, &totalpage, "dlt645_cnt");
	
#ifdef HAVE_DLT645_MDBSTCP
	websWrite(wp, "<tr><th colspan=\"9\"><script type=\"text/javascript\">Capture(smtgw.datapoint)</script></th></tr>", curpage, totalpage);
#else

	int colspan = 10;
	colspan = get_table_head_colspan_num();
#if 	0
	char *colspan = "7";
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_FF2620220721BP5V) || defined(HAVE_COEF_FF62535000873EBE)|| defined(HAVE_FF2620201009IRML) \
	||defined(HAVE_FF1620210517M635) ||defined(HAVE_FF62535000239393_ROUERT) \
	||defined(HAVE_FF9920230928Z1M9)||defined (HAVE_SMTGW_ITERATION)
	colspan = "8";
#elif HAVE_FF6251100081521B
	colspan = "9";
#elif HAVE_FF62536000162198_2
	colspan = "9";
#elif HAVE_FF62544000694C6D
	colspan = "10";
#endif
#endif
	websWrite(wp, "<tr><th colspan=\"%d\"><script type=\"text/javascript\">Capture(smtgw.datapoint)</script>(page %d/total %d)</th></tr>", colspan, curpage, totalpage);

#endif
	websWrite(wp, "<tr>");

#ifdef HAVE_FF2620220721BP5V
	FF2620220721BP5V_show_table_sn(wp);
#else
	show_table_sn(wp);
#endif
#ifdef HAVE_FF6251100081521B
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devname)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sysid)</script></th>");
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.proportion)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.limit)</script></th>");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<th>Services</th>");
#elif HAVE_FF625310004168A1_AKS 
	websWrite(wp,"<th>deviceID</th>");
#elif HAVE_FF625310012896D7_LIKONG
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devicecode)</script></th>");
#elif HAVE_FF9920221027C2KV
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#endif

#ifndef HAVE_FF2620220721BP5V
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(modbus.link_addr)</script>(HEX)</th>");
	if(nvram_match_int(devtyp, PLC_DLT645_2007))
	{
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.data_type1)</script>(DI3~~DI0)</th>");
	}else {
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.data_type1)</script>(DI1~~DI0)</th>");
	}
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.data_fmt)</script></th>");
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.data_offset)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></th>");
#else
	websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(modbus.link_addr)</script>(HEX)</th>");
	if(nvram_match_int(devtyp, PLC_DLT645_2007))
	{
		websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.data_type1)</script>(DI3~~DI0)</th>");
	}else {
		websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.data_type1)</script>(DI1~~DI0)</th>");
	}
	websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.data_fmt)</script></th>");
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.data_offset)</script></th>");
	websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></th>");
#endif
	
#ifdef HAVE_MQTT_DAZK
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portattribute)</script></th>");
#elif HAVE_FF2620220721BP5V
	websWrite(wp,"<th rowspan=2><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
#else
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
#endif
#ifdef HAVE_FF9020230208426O
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold_condition)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></th>");
#endif
#ifdef HAVE_FF62544000359005
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.eqpId)</script></th>");
#endif
#ifdef HAVE_DLT645_MDBSTCP
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.func)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataaddr)</script></th>");
#endif		
#ifdef HAVE_FF62544000694C6D
	websWrite(wp,"<th>IEDName</th>");
	websWrite(wp,"<th>CKType</th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.advsetting)</script></th>");
#endif

#ifdef HAVE_FF2620220721BP5V
	FF2620220721BP5V_show_change_checkbox(wp);
#else
#ifdef HAVE_FF59202101221IBC
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.unit)</script></th>");
#endif
	show_change_checkbox(wp);
#endif
	websWrite(wp, "</tr>");

}

void show_dtl645_datafmt(webs_t wp, int count, char *type)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"%s%d\">\n", "datafmt", count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (!strcmp(type, "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "XXXXXX.XX");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (!strcmp(type, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "XX.XXXX-YYMMDDhhmm");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (!strcmp(type, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "XXX.X");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (!strcmp(type, "4")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "XXX.XXX");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "5");
	if (!strcmp(type, "5")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "XX.XXXX");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "6");
	if (!strcmp(type, "6")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "X.XXX");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "7");
	if (!strcmp(type, "7")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "XX.XX");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "8");
	if (!strcmp(type, "8")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "XXXXXXXX");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "9");
	if (!strcmp(type, "9")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "YYMMDDWW");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "10");
	if (!strcmp(type, "10")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "hhmmss");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "11");
	if (!strcmp(type, "11")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "XX");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "12");
	if (!strcmp(type, "12")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "XXXX");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "13");
	if (!strcmp(type, "13")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "XXX");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "14");
	if (!strcmp(type, "14")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "NNNNNN");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}

typedef struct dlt645_s {
#ifdef HAVE_FF6251100081521B
	unsigned char linkname[64];
	unsigned char linksysid[64];
#elif HAVE_FF62536000162198_2
	char gwSn[64];
	char limit[32];
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK) 
	char groupID[32];
#elif HAVE_FF62535000239393_ROUERT
	char services_name[64];
#elif HAVE_FF625310004168A1_AKS 
	char deviceID[64];
#endif
	unsigned char linkaddr[20] ;
	unsigned char datatype[10];
	unsigned char datafmt[10];
	unsigned char dataoffset[10];
	unsigned char rdwr[10];
	unsigned char portid[DATA_ID_LEN];
#ifdef HAVE_FF9020230208426O
	char threshold[64];
	char threshold_condition[64];
	char eventyp[10];
#endif
#ifdef HAVE_FF2620220721BP5V
	unsigned char threshold_id[20];
	unsigned char threshold_value[20];
#endif
#ifdef HAVE_FF59202101221IBC
	char unit[10];
#endif
#ifdef HAVE_FF3620220217P3WK
	char threshold[64];
	char threshold_condition[64];
	char reporttopic[128];
#endif
#ifdef HAVE_FF62544000359005
	char eqpId[128];
#endif
}dlt645_t;

void show_dlt645_elm(webs_t wp, int count, char **port, dlt645_t *d)
{
	show_index_by_string(wp, count, "dlt645");
#ifdef HAVE_FF6251100081521B
	websWrite(wp,"<td><input name=\"linkname%d\" value=\"%s\" size=\"10\" maxlength=\"12\"  /></td>",count, d->linkname);
	websWrite(wp,"<td><input name=\"linksysid%d\" value=\"%s\" size=\"10\" maxlength=\"12\"  /></td>",count, d->linksysid);
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<td><input name=\"gwSn%d\" value=\"%s\" size=\"8\" maxlength=\"64\"  /></td>",count, d->gwSn);
	websWrite(wp,"<td><input name=\"limit%d\" value=\"%s\" size=\"8\" maxlength=\"32\"  /></td>",count, d->limit);
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK) 
	websWrite(wp,"<td><input name=\"groupID%d\" value=\"%s\" size=\"8\" maxlength=\"24\"  /></td>",count, d->groupID);
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<td><input name=\"services_name%d\" value=\"%s\" size=\"8\" maxlength=\"64\"  /></td>",count, d->services_name);
#elif HAVE_FF625310004168A1_AKS 
	websWrite(wp,"<td><input name=\"deviceID%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",count, d->deviceID);
#endif
	websWrite(wp,"<td><input name=\"linkaddr%d\" value=\"%s\" size=\"10\" maxlength=\"12\"  /></td>",count, d->linkaddr);
	websWrite(wp,"<td><input name=\"dlt645_datyp%d\" value=\"%s\" size=\"8\" maxlength=\"8\"  /></td>",count, d->datatype);
	show_dtl645_datafmt(wp, count, d->datafmt);
	//websWrite(wp,"<td><input name=\"dataoffset%d\" value=\"%s\" size=\"8\" maxlength=\"24\"  /></td>",count, dataoffset);
	show_rdwr_type(wp, count, d->rdwr,"dlt645_rdwrtype");
	websWrite(wp,"<td><input name=\"dlt645_portid%d\" value=\"%s\" size=\"8\" maxlength=\"%d\" onmouseover=\"this.title=this.value\" onblur=\"smtgw_valid_name(this,smtgw.portid,SPACE_NO)\"/></td>",count, d->portid, DATA_ID_LEN);
#ifdef HAVE_FF9020230208426O
	websWrite(wp,"<td><input name=\"threshold%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	onblur=\"smtgw_is_number(this,'')\" /></td>",count, d->threshold);
	show_threshold_condition_type(wp, count, d->threshold_condition, 0);
	show_event_type(wp, count, d->eventyp, "eventyp");
#endif
#ifdef HAVE_FF62544000359005
	websWrite(wp,"<td><input name=\"eqpId%d\" value=\"%s\" size=\"8\" maxlength=\"128\"  /></td>",count, d->eqpId);
#endif
#ifdef HAVE_FF59202101221IBC
	websWrite(wp,"<td><input name=\"unit%d\" value=\"%s\" size=\"2\" maxlength=\"10\" /></td>",count, d->unit);
#endif
#ifdef HAVE_FF62544000694C6D
	char IEDName[64]="";
	if(port)
		strcpy(IEDName, strsep(&port, ","));
	websWrite(wp,"<td><input name=\"dltIEDName%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"smtgw_valid_name(this,'IEDName',SPACE_NO)\" /></td>",atoi(nvram_safe_get("chn")), count, IEDName);

	char CKType[64]="";
	if(port)
		strcpy(CKType, strsep(&port, ","));
	websWrite(wp,"<td><input name=\"dltCKType%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"smtgw_valid_name(this,'CKType',SPACE_NO)\" /></td>",atoi(nvram_safe_get("chn")), count, CKType);
	websWrite(wp,
		  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.iecpoints + \"\\\" onclick=\\\"window.location.href='/mdbus_iecpoints.asp?index=%s'\\\" />\");\n//]]>\n</script></td>\n",
		  d->portid);
#endif
#ifndef HAVE_FF2620220721BP5V
	show_comm_cust_elm(wp, count, "dlt645", port, port?1:0, (void *)d);
#else
	websWrite(wp,"<td><input name=\"thresholdid%d\" value=\"%s\" size=\"8\" maxlength=\"%d\"  onmouseover=\"this.title=this.value\" /></td>",count, d->threshold_id,DATA_ID_LEN);
	websWrite(wp,"<td><input name=\"thresholdvalue%d\" value=\"%s\" size=\"8\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",count, d->threshold_value);
#endif
	
}

void ej_show_dlt645_07(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_FF62564000194A7B
	FF62564000194A7B_Show_Dlt645(wp,  argc, argv);
	return;
#endif
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char cmd_cnt_s[32]="";
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));

	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	unsigned char chn_en[24]="";
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	if(nvram_match(chn_en, "1")&&(dlt645_plctype_match(nvram_safe_get(devtype)))) {
		;
	}else {
		return;
	}
	
	sprintf(cmd_cnt_s, "dlt645_cnt%s", chn);
	char cmd_buf[32]="";
	sprintf(cmd_buf, "dlt645_cmd%s", chn);
	char cmdlist[MAXLEN] = "";
	data_get(cmd_buf, cmdlist, sizeof(cmdlist));
	int realcount = atoi(nvram_safe_get(cmd_cnt_s));
	
	wordlist = cmdlist;
	
	show_dlt645_table_head(wp);

	int cmd_cnt = 0;
	dlt645_t d645;
	dlt645_t *d = &d645;
		
	foreach(word, wordlist, next) {
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		char *port = word;
#ifdef HAVE_FF2620220721BP5V
		port[strlen(port)-1]='\0';
#endif
		memset(d, 0, sizeof(dlt645_t));
#ifdef HAVE_FF6251100081521B
		strcpy(d->linkname, strsep(&port, ","));
		strcpy(d->linksysid, strsep(&port, ","));
#elif HAVE_FF62536000162198_2
		strcpy(d->gwSn, strsep(&port, ","));
		strcpy(d->limit, strsep(&port, ","));
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF9920221027C2KV)||defined(HAVE_FF3620220217P3WK)
        strcpy(d->groupID, strsep(&port, ","));
#elif HAVE_FF62535000239393_ROUERT
		strcpy(d->services_name, strsep(&port, ","));
#elif HAVE_FF625310004168A1_AKS 
		strcpy(d->deviceID, strsep(&port, ","));
#endif
#ifdef HAVE_FF2620201009IRML
        strcpy(d->linkname, strsep(&port, ","));
#endif
		strcpy(d->linkaddr, strsep(&port, ","));
		strcpy(d->datatype, strsep(&port, ","));
		strcpy(d->datafmt, strsep(&port, ","));
		strcpy(d->dataoffset, strsep(&port, ","));
		strcpy(d->rdwr, strsep(&port, ","));
		strcpy(d->portid, strsep(&port, ","));
#ifdef HAVE_FF9020230208426O
		strcpy(d->threshold, strsep(&port, ","));
		strcpy(d->threshold_condition, strsep(&port, ","));
		strcpy(d->eventyp, strsep(&port, ","));
#endif
#ifdef HAVE_FF62544000359005
		strcpy(d->eqpId, strsep(&port, ","));
#endif
#ifdef HAVE_FF59202101221IBC
		strcpy(d->unit, strsep(&port, ","));
#endif
#ifdef HAVE_FF2620220721BP5V
		char get_threshold_list_cmd[40]="";
		sprintf(get_threshold_list_cmd,"threshold_dlt645_chn%d_%s_%s",atoi(nvram_safe_get("chn")),d->linkaddr,d->portid);
		char tmp_word[40] ="";
		strcpy(tmp_word,nvram_safe_get(get_threshold_list_cmd));
		char *del = tmp_word;
		if(strstr(del,",")!=NULL)
		{
			strcpy(d->threshold_id, strsep(&del, ","));
			strcpy(d->threshold_value, del);
		}
#endif
		show_dlt645_elm(wp, count, &port, d);
		count++;
	}

	for (i = count; i < realcount; i++){
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			continue;
		}
		memset(d, 0, sizeof(dlt645_t));
		show_dlt645_elm(wp, count, NULL, d);
	}
}


void show_smtgw_head(webs_t wp)
{
	websWrite(wp, "<table class=\"table center\" >");
	websWrite(wp, "<tr><th colspan=\"5\"><script type=\"text/javascript\">Capture(smtgw.smtgw_status)</script></th></tr>");
	websWrite(wp, "<tr>");
	websWrite(wp,"<th>SN</th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.chn)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.use)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.bindcenter)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.useproto)</script></th>");
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.connstat)</script></th>");
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
		
	websWrite(wp, "</tr>");
	
}

void show_svr_head(webs_t wp)
{
	websWrite(wp, "<table class=\"table center\" >");
	websWrite(wp, "<tr><th colspan=\"4\"><script type=\"text/javascript\">Capture(smtgw.svrstat)</script></th></tr>");
	websWrite(wp, "<tr>");
	websWrite(wp,"<th>Server</th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.svraddr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.usestat)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.connstat)</script></th>");
    
	websWrite(wp, "</tr>");
	
}

#ifdef HAVE_SMART_LIGHTPOLE

void ej_show_smart_lightpole_status(webs_t wp)
{
    
}
void ej_show_smart_lightpole_ver(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"mcuversion\"> %s </span>&nbsp;\n",nvram_safe_get("mcu_version"));
}
void ej_show_smart_lightpole_temperature(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"temperature\"> %s &#8451;</span>&nbsp;\n",nvram_safe_get("board_temperature"));
}
void ej_show_smart_lightpole_sensor1(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"sensor1\"> %s (mA)</span>&nbsp;\n",nvram_safe_get("sensorampere1"));
}
void ej_show_smart_lightpole_sensor2(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;  
    websWrite(wp, "<span id=\"sensor2\"> %s (mA)</span>&nbsp;\n",nvram_safe_get("sensorampere2"));
    
}
void ej_show_smart_lightpole_DC1(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"DC1\"> %s (mA)</span>&nbsp;\n",nvram_safe_get("DCampere1"));
}
void ej_show_smart_lightpole_DC2(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"DC2\"> %s (mA)</span>&nbsp;\n",nvram_safe_get("DCampere2"));
}
void ej_show_smart_lightpole_chn1dctotalpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn1dctotalpower\"> %s (mWh)</span>&nbsp;\n",nvram_safe_get("chn1_dc_totalpower"));
}
void ej_show_smart_lightpole_chn1dcpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn1dcpower\"> %s (mW)</span>&nbsp;\n",nvram_safe_get("chn1_dc_power"));
}
void ej_show_smart_lightpole_chn2dctotalpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn2dctotalpower\"> %s (mWh)</span>&nbsp;\n",nvram_safe_get("chn2_dc_totalpower"));
}
void ej_show_smart_lightpole_chn2dcpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn2dcpower\"> %s (mW)</span>&nbsp;\n",nvram_safe_get("chn2_dc_power"));
}

void ej_show_smart_lightpole_chn1power(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn1power\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn1_power"));
}
void ej_show_smart_lightpole_chn1totalpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn1totalpower\"> %s (kWh)</span>&nbsp;\n",nvram_safe_get("chn1_totalpower"));
}
void ej_show_smart_lightpole_active_chn1power(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"active_chn1power\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn1_active_power"));
}
void ej_show_smart_lightpole_chn1reactivepower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn1reactivepower\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn1_reactive_power"));
}
void ej_show_smart_lightpole_chn1inspectingpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn1inspectingpower\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn1_inspecting_power"));
}
void ej_show_smart_lightpole_chn1factorpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn1factorpower\"> %s </span>&nbsp;\n",nvram_safe_get("chn1_power_factor"));
}
void ej_show_smart_lightpole_chn2totalpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn2totalpower\"> %s (kWh)</span>&nbsp;\n",nvram_safe_get("chn2_totalpower"));
}
void ej_show_smart_lightpole_active_chn2power(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"active_chn2power\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn2_active_power"));
}
void ej_show_smart_lightpole_chn2power(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn2power\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn2_power"));
}
void ej_show_smart_lightpole_chn2reactivepower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn2reactivepower\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn2_reactive_power"));
}
void ej_show_smart_lightpole_chn2inspectingpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn2inspectingpower\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn2_inspecting_power"));
}
void ej_show_smart_lightpole_chn2factorpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn2factorpower\"> %s </span>&nbsp;\n",nvram_safe_get("chn2_power_factor"));
}
void ej_show_smart_lightpole_chn3power(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn3power\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn3_power"));
}
void ej_show_smart_lightpole_chn3totalpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn3totalpower\"> %s (kWh)</span>&nbsp;\n",nvram_safe_get("chn3_totalpower"));
}
void ej_show_smart_lightpole_active_chn3power(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"active_chn3power\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn3_active_power"));
}
void ej_show_smart_lightpole_chn3reactivepower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn3reactivepower\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn3_reactive_power"));
}
void ej_show_smart_lightpole_chn3inspectingpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn3inspectingpower\"> %s (W)</span>&nbsp;\n",nvram_safe_get("chn3_inspecting_power"));
}
void ej_show_smart_lightpole_chn3factorpower(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("smtgw_en", "1")) return;    
    websWrite(wp, "<span id=\"chn3factorpower\"> %s </span>&nbsp;\n",nvram_safe_get("chn3_power_factor"));
}

#endif


#ifdef HAVE_SMART_LIGHTPOLE

void ej_nvram_checked_ac_chn(webs_t wp, int argc, char_t ** argv)
{

#ifdef FASTWEB
        if (argc < 2) {
                websError(wp, 400, "Insufficient args\n");
                return;
        }
#endif
        char *chn = nvram_safe_get("chn");
        char arg0[64] = "";
        sprintf(arg0,"%s%s",argv[0], chn);
        if (nvram_match(arg0, argv[1])) {
                websWrite(wp, "checked=\"checked\"");
        }

        return;
}

#endif

#ifdef HAVE_ZM100

void ej_show_adc_status(webs_t wp)
{
 
    if(!nvram_match("adc_calc_enable", "1")) return;
    websWrite(wp, "<fieldset>");	
	websWrite(wp, "<legend><script type=\"text/javascript\">Capture(hart_app.orgadcstatus)</script></legend>");	


    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.fristway)</script></div>");
    websWrite(wp, "<span id=\"fristway\"> %s </span>&nbsp;\n",nvram_safe_get("orgdata_AI1"));
    websWrite(wp, "</div>\n");
    
    websWrite(wp, "<br />\n");

    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.secway)</script></div>");
    websWrite(wp, "<span id=\"secway\"> %s </span>&nbsp;\n",nvram_safe_get("orgdata_AI2"));
    websWrite(wp, "</div>\n");

    websWrite(wp, "<br />\n");

    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.thirdway)</script></div>");
    websWrite(wp, "<span id=\"thirdway\"> %s </span>&nbsp;\n",nvram_safe_get("orgdata_AI3"));
    websWrite(wp, "</div>\n");

    websWrite(wp, "<br />\n");

    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.fourthway)</script></div>");
    websWrite(wp, "<span id=\"fourthway\"> %s </span>&nbsp;\n",nvram_safe_get("orgdata_AI4"));
    websWrite(wp, "</div>\n");
    
    websWrite(wp, "<br />\n");
    
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.fifthway)</script></div>");
    websWrite(wp, "<span id=\"fifthway\"> %s </span>&nbsp;\n",nvram_safe_get("orgdata_AI5"));
    websWrite(wp, "</div>\n");

    websWrite(wp, "<br />\n");
    
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.sixthway)</script></div>");
    websWrite(wp, "<span id=\"sixthway\"> %s </span>&nbsp;\n",nvram_safe_get("orgdata_AI6"));
    websWrite(wp, "</div>\n");
    
    websWrite(wp, "<br />\n");
    
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.seventhway)</script></div>");
    websWrite(wp, "<span id=\"seventhway\"> %s </span>&nbsp;\n",nvram_safe_get("orgdata_AI7"));
    websWrite(wp, "</div>\n");

    websWrite(wp, "<br />\n");
    
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.eighthway)</script></div>");
    websWrite(wp, "<span id=\"eighthway\"> %s </span>&nbsp;\n",nvram_safe_get("orgdata_AI8"));
    websWrite(wp, "</div>\n");
    
	websWrite(wp, "</fieldset>");
    
    websWrite(wp, "<fieldset>");
	websWrite(wp, "<legend><script type=\"text/javascript\">Capture(hart_app.adcstatus)</script></legend>");	


    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.fristway)</script></div>");
    websWrite(wp, "<span id=\"fristway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI1"));
    websWrite(wp, "</div>\n");
    
    websWrite(wp, "<br />\n");

    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.secway)</script></div>");
    websWrite(wp, "<span id=\"secway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI2"));
    websWrite(wp, "</div>\n");

    websWrite(wp, "<br />\n");

    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.thirdway)</script></div>");
    websWrite(wp, "<span id=\"thirdway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI3"));
    websWrite(wp, "</div>\n");

    websWrite(wp, "<br />\n");

    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.fourthway)</script></div>");
    websWrite(wp, "<span id=\"fourthway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI4"));
    websWrite(wp, "</div>\n");
    
    websWrite(wp, "<br />\n");
    
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.fifthway)</script></div>");
    websWrite(wp, "<span id=\"fifthway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI5"));
    websWrite(wp, "</div>\n");

    websWrite(wp, "<br />\n");
    
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.sixthway)</script></div>");
    websWrite(wp, "<span id=\"sixthway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI6"));
    websWrite(wp, "</div>\n");
    
    websWrite(wp, "<br />\n");
    
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.seventhway)</script></div>");
    websWrite(wp, "<span id=\"seventhway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI7"));
    websWrite(wp, "</div>\n");

    websWrite(wp, "<br />\n");
    
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(hart_app.eighthway)</script></div>");
    websWrite(wp, "<span id=\"eighthway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI8"));
    websWrite(wp, "</div>\n");
    
	websWrite(wp, "</fieldset>");
}
void ej_show_adc_one_value(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("adc_calc_enable", "1")) return;    
    websWrite(wp, "<span id=\"fristway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI1"));
}
void ej_show_adc_two_value(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("adc_calc_enable", "1")) return;    
    websWrite(wp, "<span id=\"secway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI2"));
}
void ej_show_adc_three_value(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("adc_calc_enable", "1")) return;    
    websWrite(wp, "<span id=\"thirdway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI3"));
}
void ej_show_adc_four_value(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("adc_calc_enable", "1")) return;    
    websWrite(wp, "<span id=\"fourthway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI4"));
}
void ej_show_adc_five_value(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("adc_calc_enable", "1")) return;    
    websWrite(wp, "<span id=\"fifthway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI5"));
}
void ej_show_adc_six_value(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("adc_calc_enable", "1")) return;    
    websWrite(wp, "<span id=\"sixthway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI6"));
}
void ej_show_adc_seven_value(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("adc_calc_enable", "1")) return;    
    websWrite(wp, "<span id=\"seventhway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI7"));
}
void ej_show_adc_eight_value(webs_t wp, int argc, char_t ** argv)
{
    if(!nvram_match("adc_calc_enable", "1")) return;    
    websWrite(wp, "<span id=\"eighthway\"> %s </span>&nbsp;\n",nvram_safe_get("data_AI8"));
}

#endif


void show_protocol_type(char *proto, char *protocol, int i)
{

	unsigned char aplpro[32]="";
	sprintf(aplpro,"aplpro%d", i);

	if(nvram_match(aplpro, "0")){
		get_plc_type_str(nvram_safe_get(proto), protocol);
	}
	#ifdef HAVE_FF7820211207XN78
	else if(nvram_match(aplpro, "2")){
		strcpy(protocol, "METTLER TOLEDO");
	}
	#endif
	else {
		strcpy(protocol, "None");
	}
}


void ej_show_smtgw_status(webs_t wp)
{
	if(!nvram_match("smtgw_en", "1")) return;
	show_smtgw_head(wp);

	int i = 0;
	int countI = 1;

	if(nvram_match("step", "1")) return;
	int chncnt = 9;
#ifdef HAVE_SMTGW_V25
	//chncnt= 6+atoi(nvram_safe_get("ethcnt"));
	chncnt= atoi(nvram_safe_get("chnlistcnt"));
#endif
	for(i=1;i<=chncnt;i++) {
#if 1//def HAVE_SMTGW_V25
		char chnstr[10]="";
		get_chn_num_by_idx(i, chnstr);
		
#endif
		char connstat[32]="";
		char chn[32]="";
		char use[32]="";
		char bindct[32]="";
		char proto[32]="";
		#ifdef HAVE_FF62544002080BBC
		if((i==2) || (i==3) || (i==4) || (i==5))
			continue;
		#endif
		#ifdef HAVE_FF9920200616IXVV
		if(i!=4)
			continue;
		#endif
		
<<<<<<< HEAD
#if defined(HAVE_IPQ4019)||defined(HAVE_FF62531000195555)||defined(HAVE_QCA9531)
=======
#if defined(HAVE_FNR130)
		if((i>=3)&&(i<=5)) continue;
#elif defined(HAVE_SMTGW_R200)||defined(HAVE_IPQ4019)||defined(HAVE_FF62531000195555)||defined(HAVE_QCA9531) || defined(HAVE_SMTGW_3X36)|| defined(HAVE_FF899000000014CF_SMTGW_F3x27)||defined(HAVE_FF3720200421ESEJ_R100)|| \
	  defined(HAVE_FF2820220530I7RW_R100V2) || defined(HAVE_FF62533000369DBD_F3x26) || defined(HAVE_FF77202203077N74)
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
		if((i>=2)&&(i<=5)) continue;
#endif

		if((i<=5)&&(i>=1)) {
			#ifdef HAVE_FF9920200616IXVV
			if(i==4)
				sprintf(chn, "485");
			else
				sprintf(chn, "COM%d", i);
			#else
			sprintf(chn, "COM%d", i);
			#endif
		}else {
#ifdef HAVE_SMTGW_V25
			if(i==6) continue;
			sprintf(chn, "ETH%d", i-6);
#else
			sprintf(chn, "LAN%d", i-5);
#endif
		}
		
		char chn_en[24] = "";
		sprintf(chn_en, "chn_en%s", chnstr);
		if(nvram_match(chn_en, "1")) {
			strcpy(use, "Used");
			char bindcenter[48] = "";
			if(nvram_match("step", "2")) {
				
			}else{
				sprintf(bindcenter, "bindcenter%s", chnstr);
				int bd = atoi(nvram_safe_get(bindcenter));
				if(bd==0) {
					strcpy(bindct, "ALL");
				}else if(bd==6){
					strcpy(bindct, "Closed");
				}else {
					sprintf(bindct, "%s", nvram_safe_get(bindcenter));
				}
			}
			sprintf(proto, "devtyp%s", chnstr);

			if(1==atoi(nvram_safe_get("centerstat"))) {
				strcpy(connstat, "Conneted");
			}else {
				strcpy(connstat, "Connecting");
			}
			
			show_index_by_string(wp, i-1, "stat");
			#ifdef HAVE_FF62544002080BBC
			websWrite(wp,"<td>%d</td>", countI++);
			#else
			websWrite(wp,"<td>%s</td>", chn);
			#endif
			websWrite(wp,"<td>%s</td>", use);
			websWrite(wp,"<td>%s</td>", bindct);
			unsigned char protocol[64]="";
			
			unsigned char devtype[32]="";
			sprintf(devtype,"devtyp%s", chnstr);
			
			show_protocol_type(devtype,protocol, i);
			
			websWrite(wp,"<td>%s</td>", protocol);
			//websWrite(wp,"<td>%s</td>", connstat);
			websWrite(wp, "</td>");
			
		}
		else {
			sprintf(use, "%s", "Not used");
			show_index_by_string(wp, i-1, "stat");
			websWrite(wp,"<td>%s</td>", chn);
			websWrite(wp,"<td>-</td>");
			websWrite(wp,"<td>-</td>");
			websWrite(wp,"<td>-</td>");
			websWrite(wp, "</td>");
			//websWrite(wp,"<td>-</td></tr>");
		}

	}

	websWrite(wp, "</table>");

#ifdef HAVE_SMTGW_V25
	websWrite(wp,"<a href=\"smtgw_data_status_v25.asp\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script></a>&nbsp;&nbsp;");
#ifndef HAVE_FF9920200616IXVV
	websWrite(wp,"<a href=\"smtgw_numcmp_status_v25.asp\"><script type=\"text/javascript\">Capture(smtgw.numcmpstatus)</script></a>");
    #if defined(HAVE_DISPLAY_SUBDEV)
    websWrite(wp,"&nbsp;&nbsp;<a href=\"smtgw_subdev_status_v25.asp\"><script type=\"text/javascript\">Capture(smtgw.subdevstatus)</script></a>");
    #endif
	#if defined(HAVE_FF31202212028ET4)
    websWrite(wp,"&nbsp;&nbsp;<a href=\"FF31202212028ET4_opcua_data_status.asp\"><script type=\"text/javascript\">Capture(smtgw.opcuastatus)</script></a>");
    #endif
#endif
#else
	websWrite(wp,"<a href=\"smtgw_data_status.asp\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script></a>");
#endif
#ifdef HAVE_SMTGW_ITERATION
	websWrite(wp,"&nbsp;&nbsp;<a href=\"history_data_export.cfg\"><script type=\"text/javascript\">Capture(smtgw.data_export)</script></a>");
#endif
#ifdef HAVE_FF6620231109EUWD
	websWrite(wp,"&nbsp;&nbsp;<a href=\"pqmtc_data_status.asp\">电能质量监测采集状态-通道1</a>");
	websWrite(wp,"&nbsp;&nbsp;<a href=\"pqmtc_data_status2.asp\">电能质量监测采集状态-通道2</a>");
#endif
}

void ej_show_smtgw_run_status(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_SMTGW_V25
	return ;
#endif
	websWrite(wp, "<fieldset>");
	websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.smtgw_status)</script></legend>");
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.smtgw_status)</script></div>");
	if(nvram_match("smtgw_en","1")) {
		websWrite(wp, "<span><script type=\"text/javascript\">Capture(share.enabled)</script></span>");
	}else {
		websWrite(wp, "<span><script type=\"text/javascript\">Capture(share.disabled)</script></span>");
	}
	
	websWrite(wp, "</div>");
	ej_show_smtgw_status(wp);
	ej_show_svrcnt_status(wp);
	#ifdef HAVE_SMART_LIGHTPOLE
	ej_show_smart_lightpole_status(wp);
	#endif
    
    #ifdef HAVE_ZM100
	ej_show_adc_status(wp);
	#endif
    
	websWrite(wp, "<br /></fieldset><br />");
}


#ifndef HAVE_IPQ4019
void ej_show_smtgw_status_36(webs_t wp, int argc, char_t ** argv)
{
	if(!nvram_match("smtgw_en", "1")) return;
	show_smtgw_head(wp);

	int i = 0;

	if(nvram_match("step", "1")) return;
	int sn = 0;
	for(i=1;i<=9;i++) {
		char connstat[32]="";
		char chn[32]="";
		char use[32]="";
		char bindct[32]="";
		char proto[32]="";
		if((i==1)||(i==6)||(nvram_match("fullswitch","1")&&(i==7))) {
			;
		}else 
			continue;
		
		if((i<=5)&&(i>=1)) {
			sprintf(chn, "COM");
		}else {
			sprintf(chn, "LAN%d", sn);
		}
		sn++;
		char chn_en[24] = "";
		sprintf(chn_en, "chn_en%d", i);
		if(nvram_match(chn_en, "1")) {
			strcpy(use, "Used");
			char bindcenter[48] = "";
			if(nvram_match("step", "2")) {
				
			}else{
				sprintf(bindcenter, "bindcenter%d", i);
				int bd = atoi(nvram_safe_get(bindcenter));
				if(bd==0) {
					strcpy(bindct, "ALL");
				}else if(bd==6){
					strcpy(bindct, "Closed");
				}else {
					sprintf(bindct, "%s", nvram_safe_get(bindcenter));
				}
			}
			sprintf(proto, "devtyp%d", i);

			if(1==atoi(nvram_safe_get("centerstat"))) {
				strcpy(connstat, "Conneted");
			}else {
				strcpy(connstat, "Connecting");
			}
			
			show_index_by_string(wp, sn-1, "stat");
			websWrite(wp,"<td>%s</td>", chn);
			websWrite(wp,"<td>%s</td>", use);
			websWrite(wp,"<td>%s</td>", bindct);
			unsigned char protocol[64]="";
			//unsigned char aplpro[32]="";
			//sprintf(aplpro,"aplpro%d", i);
			unsigned char devtype[32]="";
			sprintf(devtype,"devtyp%d", i);
			show_protocol_type(devtype, protocol, i);
			
			websWrite(wp,"<td>%s</td>", protocol);
			//websWrite(wp,"<td>%s</td></tr>", connstat);
			
		}
		else {
			sprintf(use, "%s", "Not used");
			show_index_by_string(wp, sn-1, "stat");
			websWrite(wp,"<td>%s</td>", chn);
			websWrite(wp,"<td>-</td>");
			websWrite(wp,"<td>-</td>");
			websWrite(wp,"<td>-</td>");
			websWrite(wp,"<td>-</td></tr>");
		}

	}

	websWrite(wp, "</table>");
#ifdef HAVE_SMTGW_V25
	websWrite(wp,"<a href=\"smtgw_data_status_v25.asp\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script></a>");
#else
	websWrite(wp,"<a href=\"smtgw_data_status.asp\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script></a>");
#endif
}
#endif
#ifdef HAVE_IPQ4019
void ej_show_smtgw_status_36(webs_t wp, int argc, char_t ** argv)
{
	if(!nvram_match("smtgw_en", "1")) return;
	show_smtgw_head(wp);

	int i = 0;

	if(nvram_match("step", "1")) return;
	int sn = 0;
	for(i=1;i<=9;i++) 
	{
		char connstat[32]="";
		char chn[32]="";
		char use[32]="";
		char bindct[32]="";
		char proto[32]="";
		
		if(i == 1) 
		{
			sprintf(chn, "COM1");
		}
		else if((i<=5)&&(i>1)) 
		{
			continue;
		}
		else
		{
			sprintf(chn, "LAN%d", sn);
		}
		sn++;
		char chn_en[24] = "";
		sprintf(chn_en, "chn_en%d", i);
		if(nvram_match(chn_en, "1")) 
		{
			strcpy(use, "Used");
			char bindcenter[48] = "";
			if(nvram_match("step", "2")) 
			{
				
			}
			else
			{
				sprintf(bindcenter, "bindcenter%d", i);
				int bd = atoi(nvram_safe_get(bindcenter));
				if(bd==0)
				{
					strcpy(bindct, "ALL");
				}
				else if(bd==6)
				{
					strcpy(bindct, "Closed");
				}
				else 
				{
					sprintf(bindct, "%s", nvram_safe_get(bindcenter));
				}
			}
			sprintf(proto, "devtyp%d", i);

			if(1==atoi(nvram_safe_get("centerstat"))) 
			{
				strcpy(connstat, "Conneted");
			}
			else 
			{
				strcpy(connstat, "Connecting");
			}
			
			show_index_by_string(wp, sn-1, "stat");
			websWrite(wp,"<td>%s</td>", chn);
			websWrite(wp,"<td>%s</td>", use);
			websWrite(wp,"<td>%s</td>", bindct);
			unsigned char protocol[64]="";
			unsigned char devtype[32]="";
			sprintf(devtype,"devtyp%d", i);
			show_protocol_type(devtype, protocol, i);
			
			websWrite(wp,"<td>%s</td>", protocol);
			
		}
		else 
		{
			sprintf(use, "%s", "Not used");
			show_index_by_string(wp, sn-1, "stat");
			websWrite(wp,"<td>%s</td>", chn);
			websWrite(wp,"<td>-</td>");
			websWrite(wp,"<td>-</td>");
			websWrite(wp,"<td>-</td>");
			websWrite(wp,"<td>-</td></tr>");
		}

	}

	websWrite(wp, "</table>");
#ifdef HAVE_SMTGW_V25
	websWrite(wp,"<a href=\"smtgw_data_status_v25.asp\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script></a>");
#else
	websWrite(wp,"<a href=\"smtgw_data_status.asp\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script></a>");
#endif
}
#endif
void ej_show_svrcnt_status(webs_t wp)
{
	if(!nvram_match("smtgw_en", "1")) return;
	show_svr_head(wp);

	int i = 0;
#ifdef HAVE_FF625330001260A5
	nvram_set("centercnt", "1");
#endif
	int centercnt = atoi(nvram_safe_get("centercnt"));

	for(i=1;i<=centercnt;i++) {
		char ip[64]="";
		char port[20]="";
		char use[32]="";
		char connstat[32]="";
		char trnspro[32]="";
		char wkmode[32]="";
		
#ifdef HAVE_SMTGW_V25
		sprintf(connstat, "connstat%d", i);
		sprintf(trnspro, "trnspro%d", i);
		sprintf(wkmode, "wkmode%d", i);
#else
		if(i==1) {
			sprintf(connstat, "centerstat");
		}else {
			sprintf(connstat, "connstat%d", i);
		}
		sprintf(trnspro, "trnspro");
		sprintf(wkmode, "wkmode");
#endif
		sprintf(ip,"ser_remoteip%d",i);
		sprintf(port,"ser_remoteport%d",i);
		websWrite(wp,"<tr><td>%d</td>", i);
		if(nvram_match_int(trnspro,TRNS_PROTO_IEC104)||nvram_match_int(trnspro,TRNS_PROTO_DLT645_MDBS_TCP)
			||nvram_match_int(trnspro,TRNS_PROTO_MRTU_MTCP)||nvram_match_int(trnspro,TRNS_PROTO_MDBS_TCP))
		{
			if(nvram_match(wkmode,"2"))
			{
				websWrite(wp,"<td>Listening port:%s</td>",  nvram_safe_get("listen_port"));
			}
			else
			{
				websWrite(wp,"<td>%s:%s</td>", nvram_safe_get(ip), nvram_safe_get(port));
			}
		}
		else if(nvram_match_int(trnspro,TRNS_PROTO_OPC_UA))
		{
			char listen_port[64]="";
			sprintf(listen_port, "opcport%d", i);
			websWrite(wp,"<td>Listening port:%s</td>",  nvram_safe_get(listen_port));
		}
		else if(nvram_match_int(trnspro,TRNS_PROTO_MDBS_RTU)||nvram_match_int(trnspro,TRNS_PROTO_BACNET_MSTP))
		{
			char comidx_101[32]="";
			char baudrate[32]="";
			char databit[32]="";
			char stopbit[32]="";
			char parity[32]="";
#ifdef HAVE_SMTGW_V25			
			sprintf(comidx_101, "comidx_101%d", i);
			sprintf(baudrate, "baudrate%d", i);
			sprintf(databit, "databit%d", i);
			sprintf(stopbit, "stopbit%d", i);
			sprintf(parity, "parity%d", i);
#else
			sprintf(comidx_101, "comidx_101");
			sprintf(baudrate, "com_baudrate%d", i);
			sprintf(databit, "com_databit%d", i);
			sprintf(stopbit, "com_stopbit%d", i);
			sprintf(parity, "com_parity%d", i);
#endif
			char parity_str[32]="";
			if(nvram_match(parity,"1")) {
				strcpy(parity_str, "Odd");
			}else if(nvram_match(parity,"2")) {
				strcpy(parity_str, "Even");
			}else if(nvram_match(parity,"0")) {
				strcpy(parity_str, "None");
			}
			
			websWrite(wp,"<td>COM%s,%s,%s,%s,%s</td>", nvram_safe_get(comidx_101), nvram_safe_get(baudrate),
				nvram_safe_get(databit), nvram_safe_get(stopbit), parity_str);
		}
		else if(nvram_match_int(trnspro,TRNS_PROTO_IEC101)||nvram_match_int(trnspro,TRNS_PROTO_DNP3))
		{
			char trnsmode[32]="";
			sprintf(trnsmode, "trnsmode%d", i);
			if(nvram_match(trnsmode,"0")) {
				char comidx_101[32]="";
				char baudrate[32]="";
				char databit[32]="";
				char stopbit[32]="";
				char parity[32]="";
#ifdef HAVE_SMTGW_V25			
				sprintf(comidx_101, "comidx_101%d", i);
				sprintf(baudrate, "baudrate%d", i);
				sprintf(databit, "databit%d", i);
				sprintf(stopbit, "stopbit%d", i);
				sprintf(parity, "parity%d", i);
#else
				sprintf(comidx_101, "comidx_101");
				sprintf(baudrate, "com_baudrate%d", i);
				sprintf(databit, "com_databit%d", i);
				sprintf(stopbit, "com_stopbit%d", i);
				sprintf(parity, "com_parity%d", i);
#endif
				char parity_str[32]="";
				if(nvram_match(parity,"1")) {
					strcpy(parity_str, "Odd");
				}else if(nvram_match(parity,"2")) {
					strcpy(parity_str, "Even");
				}else if(nvram_match(parity,"0")) {
					strcpy(parity_str, "None");
				}
				
				websWrite(wp,"<td>COM%s,%s,%s,%s,%s</td>", nvram_safe_get(comidx_101), nvram_safe_get(baudrate),
					nvram_safe_get(databit), nvram_safe_get(stopbit), parity_str);
			}else if(nvram_match(trnsmode,"1")) {
				websWrite(wp,"<td>%s:%s</td>", nvram_safe_get(ip), nvram_safe_get(port));
			}else if(nvram_match(trnsmode,"2")) {
				char listen_port[64]="";
				sprintf(listen_port, "listen_101port%d", i);
				websWrite(wp,"<td>Listening port:%s</td>",  nvram_safe_get(listen_port));
			}
		}
		else if(nvram_match_int(trnspro,TRNS_PROTO_ALI_YUN))
		{
			websWrite(wp,"<td>Ali cloud</td>");
		}
		else if(nvram_match_int(trnspro,TRNS_PROTO_BACNET_BIP))
		{
			websWrite(wp,"<td>BIP</td>");
		}
		else if(nvram_match_int(trnspro,TRNS_PROTO_HTTP))
		{
			websWrite(wp,"<td>%s</td>", nvram_safe_get(ip));
		}
#ifdef HAVE_SW
		else  if(nvram_match_int(trnspro,TRNS_PROTO_SL651))  {
			char serveraddr[64]="";
			sprintf(serveraddr, "sl651_ipaddr%d", i);
			websWrite(wp,"<td>%s</td>", nvram_safe_get(serveraddr));
		}
#endif
		else
		{
			websWrite(wp,"<td>%s:%s</td>", nvram_safe_get(ip), nvram_safe_get(port));
		}
		websWrite(wp,"<td><script type=\"text/javascript\">Capture(smtgw.usestat_y)</script></td>");

		if(nvram_match_int(trnspro,TRNS_PROTO_IEC104)||nvram_match_int(trnspro,TRNS_PROTO_DLT645_MDBS_TCP)
			||nvram_match_int(trnspro,TRNS_PROTO_MDBS_TCP)||nvram_match_int(trnspro,TRNS_PROTO_MRTU_MTCP))
		{
			if(nvram_match(wkmode,"2"))
			{
				websWrite(wp,"<td>Listened</td>");
			}
			else
			{
				if(nvram_match(connstat, "1"))
				{
					websWrite(wp,"<td>Connected</td>");
				}
				else
				{
					websWrite(wp,"<td>Connecting</td>");
				}
			}
		}
		else if(nvram_match_int(trnspro,TRNS_PROTO_OPC_UA)||nvram_match_int(trnspro,TRNS_PROTO_TCPSVR)||nvram_match_int(trnspro,TRNS_PROTO_BACNET_BIP))
		{
			websWrite(wp,"<td>Listened</td>");
		}
		else if(nvram_match_int(trnspro,TRNS_PROTO_MDBS_RTU)||nvram_match_int(trnspro,TRNS_PROTO_BACNET_MSTP))
		{
			websWrite(wp,"<td></td>");
		}
		else if(nvram_match_int(trnspro,TRNS_PROTO_IEC101)||nvram_match_int(trnspro,TRNS_PROTO_DNP3))
		{
			char trnsmode[32]="";
			sprintf(trnsmode, "trnsmode%d", i);
			if(nvram_match(trnsmode,"0"))
			{
				websWrite(wp,"<td></td>");
			}
			else if(nvram_match(trnsmode,"1"))
			{
				if(nvram_match(connstat, "1"))
				{
					websWrite(wp,"<td>Connected</td>");
				}
				else
				{
					websWrite(wp,"<td>Connecting</td>");
				}
			}
			else if(nvram_match(trnsmode,"2"))
			{
				if(nvram_match(connstat, "1"))
				{
					websWrite(wp,"<td>Connected</td>");
				}
				else
				{
					websWrite(wp,"<td>Listened</td>");
				}
			}
		}
		else
		{
			if(nvram_match(connstat, "1"))
			{
				websWrite(wp,"<td>Connected</td>");
			}
			else
			{
				websWrite(wp,"<td>Connecting</td>");
			}
		}
		
		websWrite(wp, "</tr>");
	}
	websWrite(wp, "</table>");

}
#ifdef HAVE_FF2220221008RFAZ
void ej_show_sm4_info_cfg(webs_t wp)
{
	char sm4_key[64]="";
	char sm4_iv[64]="";
    memset(sm4_key,0x00,sizeof(sm4_key));
    memset(sm4_iv,0x00,sizeof(sm4_iv));
	sprintf(sm4_key, "sm4_key%s", nvram_safe_get("datasvrchn"));
    
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">%s&nbsp;%s</div>","KEY",nvram_safe_get("datasvrchn"));
	websWrite(wp,"<input name=\"sm4_key\" value=\"%s\" size=\"40\" maxlength=\"64\" />",nvram_safe_get(sm4_key));
	websWrite(wp,"</div>");
    
	sprintf(sm4_iv, "sm4_iv%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">%s&nbsp;%s</div>","iv",nvram_safe_get("datasvrchn"));
	websWrite(wp,"<input name=\"sm4_iv\" value=\"%s\" size=\"40\" maxlength=\"64\" />",nvram_safe_get(sm4_iv));
	websWrite(wp,"</div>");
}

#endif

#ifdef HAVE_FF77202203077N74
void ej_show_sm4_cfg(webs_t wp)
{
	char sm4_key[64]="";
    memset(sm4_key,0x00,sizeof(sm4_key));
	sprintf(sm4_key, "sm4_key%s", nvram_safe_get("datasvrchn"));
    
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">%s&nbsp;</div>","SM4 KEY");
	websWrite(wp,"<input name=\"sm4_key\" value=\"%s\" size=\"40\" maxlength=\"64\" />",nvram_safe_get(sm4_key));
	websWrite(wp,"</div>");

	char cameraid[64]="";
    memset(cameraid,0,sizeof(cameraid));
	sprintf(cameraid, "cameraid%s", nvram_safe_get("datasvrchn"));
    
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">%s&nbsp;</div>","CameraID");
	websWrite(wp,"<input name=\"cameraid\" value=\"%s\" size=\"40\" maxlength=\"64\" />",nvram_safe_get(cameraid));
	websWrite(wp,"</div>");
    
}

#endif
void ej_show_mutchange(webs_t wp, int argc, char_t * * argv)
{
	char trnspro[48]="";
	char mutchange[32]="";

	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
	sprintf(mutchange, "mutchange%s", nvram_safe_get("datasvrchn"));

	int show_en = 0;

#ifdef HAVE_SMTGW_V26
	if(nvram_match_int(trnspro,TRNS_PROTO_FF_MQTT_NEW)||nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF)) {
		show_en = 1;
	}
#else
	if(nvram_match_int(trnspro,TRNS_PROTO_FF_MQTT_NEW)) {
		show_en = 1;
	}
#endif

	if(show_en)
	{
		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.mutchange)</script></div>");
		websWrite(wp, "<select name=\"mutchange\" >");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(mutchange, "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.mutchange_single + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match(mutchange, "2")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.mutchange_mult + \"</option>\");\n");

#ifdef HAVE_SMTGW_V26
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
		if (nvram_match(mutchange, "4")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.mutchange_all + \"</option>\");\n");
#endif
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");
						    
		websWrite(wp, "</div>");
	}
}

#ifdef HAVE_FF0420211209DXGL
void show_FF0420211209DXGL(webs_t wp)
{
	char Company[48]="";
	sprintf(Company, "Company%s", nvram_safe_get("datasvrchn"));
	websWrite(wp, "<div class= \"setting\" id=\"id_Company\">");
	websWrite(wp, "<div class = \"label\">Company</div>");
	websWrite(wp, "<input name=\"Company\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(Company));
	websWrite(wp, "</div>");

	char Gateway[48]="";
	sprintf(Gateway, "Gateway%s", nvram_safe_get("datasvrchn"));
	websWrite(wp, "<div class= \"setting\" id=\"id_Gateway\">");
	websWrite(wp, "<div class = \"label\">Gateway</div>");
	websWrite(wp, "<input name=\"Gateway\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(Gateway));
	websWrite(wp, "</div>");
}
#endif
#ifdef HAVE_FF8520230417O8CI
void ej_show_deviceId(webs_t wp)
{
	char deviceID[48]="";
	sprintf(deviceID, "deviceID%s", nvram_safe_get("datasvrchn"));
	websWrite(wp, "<div class= \"setting\" id=\"id_deviceID\">");
	websWrite(wp, "<div class = \"label\">deviceID</div>");
	websWrite(wp, "<input name=\"deviceID\" size=\"40\" maxlength=\"128\" value=\"%s\"/>",nvram_safe_get(deviceID));
	websWrite(wp, "</div>");
}
#endif
#ifdef HAVE_FF9020230208426O
void ej_show_accessKeyId(webs_t wp)
{
	char trnspro[48]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
	if(nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF))
	{
		char accessKeyId[48]="";
		sprintf(accessKeyId, "accessKeyId%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\" id=\"id_accessKeyId\">");
		websWrite(wp, "<div class = \"label\">accessKeyId</div>");
		websWrite(wp, "<input name=\"accessKeyId\" size=\"40\" maxlength=\"128\" value=\"%s\"/>",nvram_safe_get(accessKeyId));
		websWrite(wp, "</div>");

		char username[48]="";
		sprintf(username, "username%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\" id=\"id_username\">");
		websWrite(wp, "<div class = \"label\">username</div>");
		websWrite(wp, "<input name=\"username\" size=\"40\" maxlength=\"128\" value=\"%s\"/>",nvram_safe_get(username));
		websWrite(wp, "</div>");

		char secretCode[48]="";
		sprintf(secretCode, "secretCode%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\" id=\"id_secretCode\">");
		websWrite(wp, "<div class = \"label\">secretCode</div>");
		websWrite(wp, "<input name=\"secretCode\" size=\"40\" maxlength=\"128\" value=\"%s\"/>",nvram_safe_get(secretCode));
		websWrite(wp, "</div>");

		#if 0
		char aes_encry[32]="";
		sprintf(aes_encry, "aes_encry%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.aes_encry)</script></div>");
		websWrite(wp, "<select name=\"aes_encry\" >");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(aes_encry, "0")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + share.disabled + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(aes_encry, "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + share.enable + \"</option>\");\n");
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");
		websWrite(wp, "</div>");
		#endif
	}
}
#endif
#ifdef HAVE_FF6252100019923C_THINGSBOARD
void ej_show_json_report_type(webs_t wp)
{
	char json_report_type[32]="";
	sprintf(json_report_type, "json_report_type%s", nvram_safe_get("datasvrchn"));
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.json_report_type)</script></div>");
	websWrite(wp, "<select name=\"json_report_type\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match(json_report_type, "0")) 
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.type1 + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(json_report_type, "1")) 
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.type2 + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(json_report_type, "2")) 
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.type3 + \"</option>\");\n");
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</div>");
}
#endif
#ifdef HAVE_FF4120230328CHHR
void ej_show_projectId(webs_t wp)
{
    char projectId[64]="";
    sprintf(projectId, "projectId%s", nvram_safe_get("datasvrchn"));
    websWrite(wp, "<div class= \"setting\" id=\"id_projectId\">");
    websWrite(wp, "<div class = \"label\">projectId</div>");
    websWrite(wp, "<input name=\"projectId\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(projectId));
    websWrite(wp, "</div>");
}
#endif

#ifdef HAVE_FF62531000190319_MQTT
void ej_show_mqtt_config(webs_t wp)
{
    char projectName[64]="";
    sprintf(projectName, "projectName%s", nvram_safe_get("datasvrchn"));
    websWrite(wp, "<div class= \"setting\" id=\"id_projectName\">");
    websWrite(wp, "<div class = \"label\">projectName</div>");
    websWrite(wp, "<input name=\"projectName\" size=\"40\" maxlength=\"128\" value=\"%s\"/>",nvram_safe_get(projectName));
    websWrite(wp, "</div>");

	char deviceName[64]="";
    sprintf(deviceName, "deviceName%s", nvram_safe_get("datasvrchn"));
    websWrite(wp, "<div class= \"setting\" id=\"id_deviceName\">");
    websWrite(wp, "<div class = \"label\">deviceName</div>");
    websWrite(wp, "<input name=\"deviceName\" size=\"40\" maxlength=\"128\" value=\"%s\"/>",nvram_safe_get(deviceName));
    websWrite(wp, "</div>");

	char devSN[64]="";
    sprintf(devSN, "devSN%s", nvram_safe_get("datasvrchn"));
    websWrite(wp, "<div class= \"setting\" id=\"id_devSN\">");
    websWrite(wp, "<div class = \"label\">devSN</div>");
    websWrite(wp, "<input name=\"devSN\" size=\"40\" maxlength=\"128\" value=\"%s\"/>",nvram_safe_get(devSN));
    websWrite(wp, "</div>");
}
#endif

void ej_show_clientid(webs_t wp)
{
	char clientid[48]="";
	sprintf(clientid, "clientid%s", nvram_safe_get("datasvrchn"));
	char trnspro[48]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
	#ifdef HAVE_THREE_ELEMENTS
	websWrite(wp,"<div class=\"setting\" id =\"id_type1_2\">");
	#endif
	websWrite(wp, "<div class= \"setting\" id=\"id_clientid\">");
#ifdef HAVE_FF722022052403YI
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.deviceid)</script></div>");
#else
	websWrite(wp, "<div class = \"label\">Clientid</div>");
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
    websWrite(wp, "<input name=\"clientid\" size=\"40\" maxlength=\"160\" value=\"%s\"/>",nvram_safe_get(clientid));
#else
    websWrite(wp, "<input name=\"clientid\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(clientid));
#endif
	websWrite(wp, "</div>");
	#ifdef HAVE_THREE_ELEMENTS
	websWrite(wp, "</div>");
	#endif
#ifdef HAVE_FF1220210121KN7Q
	s_select_t sl[]={
		{"smtgw.hashMethod","hashMethod","0,1,2","hmacmd5,hmacsha1,hmacsha256",0,NULL,nvram_value_match_bychn},
	};
	s_input_t ipt[]={
		{"smtgw.subdev_rpt","subdev_report", 6, 12, nvram_safe_get_val_by_chn,-1},
	};
	//smtgw_show_select_widget(wp, &sl[0]);
	
	if(nvram_match_int(trnspro,TRNS_PROTO_MQTT_HM)) {
		smtgw_show_input_widget(wp, &ipt[0]);
	}
#endif
#ifdef HAVE_GEN_YUN_V4
	if(nvram_match_int(trnspro,TRNS_PROTO_GENYUN_V4)) {
		show_genyun_v4(wp);
	}
#endif
#ifdef HAVE_FF3820230308VGNK
	show_manufacturer_code(wp, trnspro);
#endif


#ifdef HAVE_FF4120230328CHHR
    if(nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF)) {
        ej_show_projectId(wp);
    }
#endif

}
<<<<<<< HEAD
#ifdef HAVE_FF62535000239393_ROUERT
=======
#ifdef HAVE_FF80202210317W0A
void ej_show_device_id(webs_t wp)
{
	char device_id[48]="";
	sprintf(device_id, "device_id%s", nvram_safe_get("datasvrchn"));

	websWrite(wp, "<div class= \"setting\" id=\"id_device_id\">");
	websWrite(wp, "<div class = \"label\">device_id</div>");
	websWrite(wp, "<input name=\"device_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(device_id));
	websWrite(wp, "</div>");
}
#endif

#ifdef HAVE_FF62535000239393_FG100
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
void ej_show_device_model_id(webs_t wp)
{
	char device_model_id[48]="";
	sprintf(device_model_id, "device_model_id%s", nvram_safe_get("datasvrchn"));

	websWrite(wp, "<div class= \"setting\" id=\"id_device_model_id\">");
	websWrite(wp, "<div class = \"label\">Device Modelid</div>");
	websWrite(wp, "<input name=\"device_model_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(device_model_id));
	websWrite(wp, "</div>");
}
#endif

#ifdef HAVE_FF62535000239393
void ej_show_industryid(webs_t wp)
{
	websWrite(wp, "<div class= \"setting\" id=\"id_industryid\">");
	websWrite(wp, "<div class = \"label\">Industryid</div>");
	websWrite(wp, "<input name=\"industryid\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get("industryid"));
	websWrite(wp, "</div>");
}
#endif
#if defined(HAVE_FF8820220827WNJJ) || defined(HAVE_FF8920211022V0OX)
void ej_show_device_status_en(webs_t wp)
{
	char device_status_en[64]="";
	sprintf(device_status_en, "device_status_en%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.device_status_en)</script></div>");
#ifdef HAVE_FF8920211022V0OX
	char device_status_itv[32] = "";
	sprintf(device_status_itv, "device_status_itv%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"device_status_en\" onclick=\"device_status_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(device_status_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"device_status_en\" onclick=\"device_status_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(device_status_en,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp, "</div>");
	
	websWrite(wp, "<div id=\"id_device_status_itv\">");
		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.device_status_itv)</script>(s)</div>");
		websWrite(wp,"<input name=\"device_status_itv\" value=\"%s\" size=\"10\" maxlength=\"12\"  />",nvram_safe_get(device_status_itv));
		websWrite(wp, "</div>");											
	websWrite(wp, "</div>");
#else
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"device_status_en\"  %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(device_status_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"device_status_en\"  %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(device_status_en,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp, "</div>");
#endif
}
#endif

#ifdef HAVE_FF4020220713DNWO
void ej_show_alledit(webs_t wp)
{
	//report time
	char time_id_en[24]="";
	char time_id[50]="";
	sprintf(time_id_en, "time_id_en%s", nvram_safe_get("datasvrchn"));
	sprintf(time_id, "time_id%s", nvram_safe_get("datasvrchn"));
	
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.rpt_intv)</script></div>");

	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"time_id_en\" onclick=\"time_id_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(time_id_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"time_id_en\" onclick=\"time_id_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(time_id_en,  "0") ?"checked=\"checked\"" : "");
	

	websWrite(wp,"<div id=\"time_id_titl\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.timeupflag)</script></div>");
	websWrite(wp, "<input name=\"time_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(time_id));
	websWrite(wp, "</div>");

	//SN
	char sn_id_en[24]="";
	char sn_id[50]="";
	sprintf(sn_id_en, "sn_id_en%s", nvram_safe_get("datasvrchn"));
	sprintf(sn_id, "sn_id%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.SN_num)</script></div>");
	
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"sn_id_en\" onclick=\"sn_id_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(sn_id_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"sn_id_en\" onclick=\"sn_id_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(sn_id_en,  "0") ?"checked=\"checked\"" : "");
		
	
	websWrite(wp,"<div id=\"sn_id_titl\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.SN_numflag)</script></div>");
	websWrite(wp, "<input name=\"sn_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(sn_id));
	websWrite(wp, "</div>");

	//clintid

	char clint_id_en[24]="";
	char clint_id[50]="";
	sprintf(clint_id_en, "clint_id_en%s", nvram_safe_get("datasvrchn"));
	sprintf(clint_id, "clint_id%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.Clint_num)</script></div>");
	
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"clint_id_en\" onclick=\"clint_id_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(clint_id_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"clint_id_en\" onclick=\"clint_id_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(clint_id_en,  "0") ?"checked=\"checked\"" : "");
		
	
	websWrite(wp,"<div id=\"clint_id_titl\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.Clint_numflag)</script></div>");
	websWrite(wp, "<input name=\"clint_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(clint_id));
	websWrite(wp, "</div>");

	//content flags
	char content_id_en[24]="";
	char content_id[50]="";
	sprintf(content_id_en, "content_id_en%s", nvram_safe_get("datasvrchn"));
	sprintf(content_id, "content_id%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.Content_num)</script></div>");
	
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"content_id_en\" onclick=\"content_id_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(content_id_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"content_id_en\" onclick=\"content_id_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(content_id_en,  "0") ?"checked=\"checked\"" : "");
		
	
	websWrite(wp,"<div id=\"content_id_titl\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.Content_numflag)</script></div>");
	websWrite(wp, "<input name=\"content_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(content_id));
	websWrite(wp, "</div>");

	//time down
	char timedown_id_en[24]="";
	char timedown_id[50]="";
	sprintf(timedown_id_en, "timedown_id_en%s", nvram_safe_get("datasvrchn"));
	sprintf(timedown_id, "timedown_id%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.timedown)</script></div>");
	
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"timedown_id_en\" onclick=\"timedown_id_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(timedown_id_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"timedown_id_en\" onclick=\"timedown_id_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(timedown_id_en,  "0") ?"checked=\"checked\"" : "");
		
	
	websWrite(wp,"<div id=\"timedown_id_titl\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.timedownflag)</script></div>");
	websWrite(wp, "<input name=\"timedown_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(timedown_id));
	websWrite(wp, "</div>");

	//sn down flag
	char sndown_id_en[24]="";
	char sndown_id[50]="";
	sprintf(sndown_id_en, "sndown_id_en%s", nvram_safe_get("datasvrchn"));
	sprintf(sndown_id, "sndown_id%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.SNdown_num)</script></div>");
	
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"sndown_id_en\" onclick=\"sndown_id_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(sndown_id_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"sndown_id_en\" onclick=\"sndown_id_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(sndown_id_en,  "0") ?"checked=\"checked\"" : "");
		
	
	websWrite(wp,"<div id=\"sndown_id_titl\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.SNdown_numflag)</script></div>");
	websWrite(wp, "<input name=\"sndown_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(sndown_id));
	websWrite(wp, "</div>");

	//ClientID
	char clintdown_id_en[24]="";
	char clintdown_id[50]="";
	sprintf(clintdown_id_en, "clintdown_id_en%s", nvram_safe_get("datasvrchn"));
	sprintf(clintdown_id, "clintdown_id%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.Clintdown_num)</script></div>");
	
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"clintdown_id_en\" onclick=\"clintdown_id_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(clintdown_id_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"clintdown_id_en\" onclick=\"clintdown_id_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(clintdown_id_en,  "0") ?"checked=\"checked\"" : "");
		
	
	websWrite(wp,"<div id=\"clintdown_id_titl\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.Clintdown_numflag)</script></div>");
	websWrite(wp, "<input name=\"clintdown_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(clintdown_id));
	websWrite(wp, "</div>");

	//slave id
	char slave_id_en[24]="";
	char slavedown_id[50]="";
	sprintf(slave_id_en, "slave_id_en%s", nvram_safe_get("datasvrchn"));
	sprintf(slavedown_id, "slavedown_id%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.slavedown_id)</script></div>");
	
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"slave_id_en\" onclick=\"slavedown_id_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(slave_id_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"slave_id_en\" onclick=\"slavedown_id_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(slave_id_en,  "0") ?"checked=\"checked\"" : "");
		
	
	websWrite(wp,"<div id=\"slavedown_id_titl\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.slavedown_numflag)</script></div>");
	websWrite(wp, "<input name=\"slavedown_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(slavedown_id));
	websWrite(wp, "</div>");

	//data ID flag
	char datadown_id_en[24]="";
	char datadown_id[50]="";
	sprintf(datadown_id_en, "datadown_id_en%s", nvram_safe_get("datasvrchn"));
	sprintf(datadown_id, "datadown_id%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datadown_id)</script></div>");
	
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datadown_id_en\" onclick=\"datadown_id_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(datadown_id_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datadown_id_en\" onclick=\"datadown_id_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(datadown_id_en,  "0") ?"checked=\"checked\"" : "");
		
	
	websWrite(wp,"<div id=\"datatdown_id_titl\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datadown_numflag)</script></div>");
	websWrite(wp, "<input name=\"datadown_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(datadown_id));
	websWrite(wp, "</div>");

	//data flag
	char valuedown_id_en[24]="";
	char valuedown_id[50]="";
	sprintf(valuedown_id_en, "valuedown_id_en%s", nvram_safe_get("datasvrchn"));
	sprintf(valuedown_id, "valuedown_id%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.valuedown_num)</script></div>");
	
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"valuedown_id_en\" onclick=\"valuedown_id_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		nvram_match(valuedown_id_en,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"valuedown_id_en\" onclick=\"valuedown_id_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		nvram_match(valuedown_id_en,  "0") ?"checked=\"checked\"" : "");
		
	
	websWrite(wp,"<div id=\"valuedown_id_titl\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.valuedown_numflag)</script></div>");
	websWrite(wp, "<input name=\"valuedown_id\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(valuedown_id));
	websWrite(wp, "</div>");

	
}
#endif

#ifdef HAVE_FF9920221027C2KV
void ej_show_dataNum(webs_t wp)
{
	char dataNum[50]="";
	sprintf(dataNum, "dataNum%s", nvram_safe_get("datasvrchn"));
	websWrite(wp, "<div class= \"setting\" id=\"id_dataNum\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.dataNum)</script></div>");
	websWrite(wp, "<input name=\"dataNum\" size=\"10\" maxlength=\"9\" value=\"%s\"/>",nvram_safe_get(dataNum));
	websWrite(wp, "</div>");
}
#endif

#ifdef HAVE_MQTT_DAZK
void ej_show_content(webs_t wp)
{
	char msgId[64]="";
	char ProductKey[64]="";
	char deviceName[64]="";
	sprintf(msgId, "msgId%s", nvram_safe_get("datasvrchn"));
	sprintf(ProductKey, "ProductKey%s", nvram_safe_get("datasvrchn"));
	sprintf(deviceName, "deviceName%s", nvram_safe_get("datasvrchn"));

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.msgId)</script></div>");
	websWrite(wp,"<input name=\"msgId\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(msgId));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.ProductKey)</script></div>");
	websWrite(wp,"<input name=\"ProductKey\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(ProductKey));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.deviceName)</script></div>");
	websWrite(wp,"<input name=\"deviceName\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(deviceName));
	websWrite(wp,"</div>");
}
#endif

#ifdef HAVE_FF3020210805FDTM
void show_mqtt_topic_FF3020210805FDTM(webs_t wp)
{
	char mqtt_pubtopic_2[48]="";
	sprintf(mqtt_pubtopic_2, "mqtt_pubtopic_2%s", nvram_safe_get("datasvrchn"));
	char mqtt_pubtopic_3[48]="";
	sprintf(mqtt_pubtopic_3, "mqtt_pubtopic_3%s", nvram_safe_get("datasvrchn"));
	char mqtt_pubtopic_4[48]="";
	sprintf(mqtt_pubtopic_4, "mqtt_pubtopic_4%s", nvram_safe_get("datasvrchn"));
	char mqtt_pubtopic_5[48]="";
	sprintf(mqtt_pubtopic_5, "mqtt_pubtopic_5%s", nvram_safe_get("datasvrchn"));
	
	websWrite(wp, "<div class= \"setting\" id=\"id_pubtopic2\">");
	websWrite(wp, "<div class = \"label\">Publish Topic 2</div>");
	websWrite(wp, "<input name=\"mqtt_pubtopic_2\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_pubtopic_2));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" id=\"id_pubtopic3\">");
	websWrite(wp, "<div class = \"label\">Publish Topic 3</div>");
	websWrite(wp, "<input name=\"mqtt_pubtopic_3\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_pubtopic_3));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" id=\"id_pubtopic4\">");
	websWrite(wp, "<div class = \"label\">Publish Topic 4</div>");
	websWrite(wp, "<input name=\"mqtt_pubtopic_4\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_pubtopic_4));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" id=\"id_pubtopic5\">");
	websWrite(wp, "<div class = \"label\">Publish Topic 5</div>");
	websWrite(wp, "<input name=\"mqtt_pubtopic_5\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_pubtopic_5));
	websWrite(wp, "</div>");
	
}
#endif

void ej_show_mqtt_topic(webs_t wp)
{
//#if defined (HAVE_FF_MQTT)||defined(HAVE_AK_MQTT)
	char trnspro[48]="";
	char usesnstr[20]="";
	char mqtt_pubtopic[48]="";
	char mqtt_subtopic[48]="";
	char clientid[48]="";
#ifdef HAVE_SMTGW_V25
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
	sprintf(usesnstr, "usesn%s", nvram_safe_get("datasvrchn"));
	sprintf(mqtt_pubtopic, "mqtt_pubtopic%s", nvram_safe_get("datasvrchn"));
	sprintf(mqtt_subtopic, "mqtt_subtopic%s", nvram_safe_get("datasvrchn"));
	sprintf(clientid, "clientid%s", nvram_safe_get("datasvrchn"));
#if defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	char mqtt_transtopic[48]="";
	sprintf(mqtt_transtopic, "mqtt_transtopic%s", nvram_safe_get("datasvrchn"));
	char mqtt_trans_pubtopic[48]="";
	sprintf(mqtt_trans_pubtopic, "mqtt_trans_pubtopic%s", nvram_safe_get("datasvrchn"));
#endif
#else
	sprintf(trnspro, "trnspro");
	sprintf(usesnstr, "usesn");
	sprintf(mqtt_pubtopic, "mqtt_pubtopic");
	sprintf(mqtt_subtopic, "mqtt_subtopic");
	sprintf(clientid, "clientid");
#ifdef HAVE_FF6251100081006E
	if(nvram_match_int(trnspro,TRNS_PROTO_DUOBEE))
	{
		memset(mqtt_pubtopic, 0, sizeof(mqtt_pubtopic));
		memset(mqtt_subtopic, 0, sizeof(mqtt_subtopic));
		sprintf(mqtt_pubtopic, "duobee_mqtt_pubtopic");
		sprintf(mqtt_subtopic, "duobee_mqtt_subtopic");
	}
#endif
#ifdef HAVE_FF625440003769D8
	if(nvram_match_int(trnspro,TRNS_PROTO_WTBL))
	{
		memset(mqtt_pubtopic, 0, sizeof(mqtt_pubtopic));
		memset(mqtt_subtopic, 0, sizeof(mqtt_subtopic));
		sprintf(mqtt_pubtopic, "wtbl_mqtt_pubtopic");
		sprintf(mqtt_subtopic, "wtbl_mqtt_subtopic");
	}
#endif
#ifdef HAVE_FF62581000173740
	if(nvram_match_int(trnspro,TRNS_PROTO_EPD))
	{
		memset(mqtt_pubtopic, 0, sizeof(mqtt_pubtopic));
		memset(mqtt_subtopic, 0, sizeof(mqtt_subtopic));
		sprintf(mqtt_pubtopic, "edu_mqtt_pubtopic");
		sprintf(mqtt_subtopic, "edu_mqtt_subtopic");
	}
#endif
#endif
#ifdef HAVE_TURKISH
	if(nvram_match_int(trnspro, TRNS_PROTO_MQTT_FF))
	{
		char mqtt_pubInterval[48]="";
		sprintf(mqtt_pubInterval, "mqtt_interval%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">Publish Interval(s)</div>");
		websWrite(wp, "<input name=\"mqtt_interval\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_pubInterval));
		websWrite(wp, "</div>");
	}
#endif
#ifdef HAVE_FF052023111658JO
	if(nvram_match_int(trnspro, TRNS_PROTO_MQTT_FF))
	{
		char mqtt_siteName[64]="", mqtt_siteType[64]="", mqtt_deviceName[64]="";
		char mqtt_deviceType[64]="", mqtt_csu_type[64]="";
		
		sprintf(mqtt_siteName, "mqtt_siteName%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">siteName</div>");
		websWrite(wp, "<input name=\"mqtt_siteName\" size=\"25\" maxlength=\"60\" value=\"%s\"/>",nvram_safe_get(mqtt_siteName));
		websWrite(wp, "</div>");

		sprintf(mqtt_siteType, "mqtt_siteType%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">siteType</div>");
		websWrite(wp, "<input name=\"mqtt_siteType\" size=\"25\" maxlength=\"60\" value=\"%s\"/>",nvram_safe_get(mqtt_siteType));
		websWrite(wp, "</div>");

		sprintf(mqtt_deviceName, "mqtt_deviceName%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">deviceName</div>");
		websWrite(wp, "<input name=\"mqtt_deviceName\" size=\"25\" maxlength=\"60\" value=\"%s\"/>",nvram_safe_get(mqtt_deviceName));
		websWrite(wp, "</div>");

		sprintf(mqtt_deviceType, "mqtt_deviceType%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">deviceType</div>");
		websWrite(wp, "<input name=\"mqtt_deviceType\" size=\"25\" maxlength=\"60\" value=\"%s\"/>",nvram_safe_get(mqtt_deviceType));
		websWrite(wp, "</div>");

		sprintf(mqtt_csu_type, "mqtt_csu_type%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">csu_type</div>");
		websWrite(wp, "<input name=\"mqtt_csu_type\" size=\"25\" maxlength=\"60\" value=\"%s\"/>",nvram_safe_get(mqtt_csu_type));
		websWrite(wp, "</div>");
	}
#endif
	if(nvram_match_int(trnspro,TRNS_PROTO_FF_MQTT_NEW))
	{
		websWrite(wp, "<div class= \"setting\" id=\"id_pubtopic\">");
		websWrite(wp, "<div class = \"label\">SN/Clientid</div>");
		websWrite(wp, "<td><select name=");
		websWrite(wp, "\"usesn\" onchange=\"sn_change(this.form.usesn.selectedIndex, this.form)\" >\n");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");

		char usesn[32]="";
		strcpy(usesn, nvram_safe_get(usesnstr));
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (!strcmp(usesn, "0")) 
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", "SN");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (!strcmp(usesn, "1")) 
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp,">\" + \"%s\" + \"</option>\");\n", "Clientid");
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");
		websWrite(wp, "</td>");
		websWrite(wp, "</div>");
	}
#ifdef HAVE_FF6251100081006E
	else if(nvram_match_int(trnspro,TRNS_PROTO_DUOBEE))
	{
		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">Publish Topic</div>");
		websWrite(wp, "<input name=\"duobee_mqtt_pubtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_pubtopic));
		websWrite(wp, "</div>");

		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">Subscribe Topic</div>");
		websWrite(wp, "<input name=\"duobee_mqtt_subtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_subtopic));
		websWrite(wp, "</div>");
	}
#endif
#ifdef HAVE_FF6251100081521B
	else if(nvram_match_int(trnspro,TRNS_PROTO_XASN))
	{
		;
	}
#endif
#ifdef HAVE_FF62536000162198
	else if(nvram_matchi(trnspro, TRNS_PROTO_ZHENG_BANG))
	{
		;
	}
#endif
#ifdef HAVE_FF625410001196A0
	else if(nvram_match_int(trnspro,TRNS_PROTO_MIXIOT))
	{
		;
	}
#endif
#ifdef HAVE_FF625440003769D8
	else if(nvram_match_int(trnspro,TRNS_PROTO_WTBL))
	{
		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">Publish Topic</div>");
		websWrite(wp, "<input name=\"wtbl_mqtt_pubtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_pubtopic));
		websWrite(wp, "</div>");

		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">Subscribe Topic</div>");
		websWrite(wp, "<input name=\"wtbl_mqtt_subtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_subtopic));
		websWrite(wp, "</div>");
	}
#endif
#ifdef HAVE_FF62581000173740
	else if(nvram_match_int(trnspro,TRNS_PROTO_EPD))
	{
		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">Publish Topic</div>");
		websWrite(wp, "<input name=\"edu_mqtt_pubtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_pubtopic));
		websWrite(wp, "</div>");

		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">Subscribe Topic</div>");
		websWrite(wp, "<input name=\"edu_mqtt_subtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_subtopic));
		websWrite(wp, "</div>");
	}
#endif
	else 
	{
#ifdef HAVE_SMTGW_ITERATION
		if(nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF)) {
			show_mqtt_mult_topic(wp);
		}
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
		else if(nvram_match_int(trnspro,TRNS_IOT_PLATFORM_ACCESS_PROTOCOL)) {
			;
		}
#endif
		else {
			websWrite(wp, "<div class= \"setting\" id=\"id_pubtopic\">");
			websWrite(wp, "<div class = \"label\">Publish Topic</div>");
			websWrite(wp, "<input name=\"mqtt_pubtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_pubtopic));
			websWrite(wp, "</div>");

		}
#else
#ifndef HAVE_FF3620220217P3WK
		websWrite(wp, "<div class= \"setting\" id=\"id_pubtopic\">");
		websWrite(wp, "<div class = \"label\">Publish Topic</div>");
		websWrite(wp, "<input name=\"mqtt_pubtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_pubtopic));
		websWrite(wp, "</div>");
#endif
#endif
#ifdef HAVE_FF0120230811IDRX
		char mqtt_writedatatopic[48] = "";
		sprintf(mqtt_writedatatopic, "mqtt_writedatatopic%s", nvram_safe_get("datasvrchn"));
		if(nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF))
		{
			websWrite(wp, "<div class= \"setting\" id=\"id_subpotic\">");
			websWrite(wp, "<div class = \"label\">Getdata Subscribe Topic</div>");
			websWrite(wp, "<input name=\"mqtt_subtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_subtopic));
			websWrite(wp, "</div>");
			websWrite(wp, "<div class= \"setting\" id=\"id_writedatatopic\">");
			websWrite(wp, "<div class = \"label\">Writedata Subscribe Topic</div>");
			websWrite(wp, "<input name=\"mqtt_writedatatopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_writedatatopic));
			websWrite(wp, "</div>");
		}
		else{
#endif
		websWrite(wp, "<div class= \"setting\" id=\"id_subpotic\">");
		websWrite(wp, "<div class = \"label\">Subscribe Topic</div>");
		websWrite(wp, "<input name=\"mqtt_subtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_subtopic));
		websWrite(wp, "</div>");
#if defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
		if(nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF))
		{
			websWrite(wp, "<div class= \"setting\" id=\"id_transtopic\">");
			websWrite(wp, "<div class = \"label\">Subscribe Topic(透传)</div>");
			websWrite(wp, "<input name=\"mqtt_transtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_transtopic));
			websWrite(wp, "</div>");
			websWrite(wp, "<div class= \"setting\" id=\"id_tran_pubstopic\">");
			websWrite(wp, "<div class = \"label\">Publish Topic(透传)</div>");
			websWrite(wp, "<input name=\"mqtt_trans_pubtopic\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_trans_pubtopic));
			websWrite(wp, "</div>");
		}
#endif
#ifdef HAVE_FF0120230811IDRX
		}
#endif
#ifdef HAVE_FF62544002080BBC_2
		websWrite(wp, "<div class= \"setting\" id=\"id_cust_subpotic\">");
		websWrite(wp, "<div class = \"label\">Read Subscribe Topic</div>");
		char mqtt_subtopic_read[48]="";
		sprintf(mqtt_subtopic_read, "mqtt_subtopic_read%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<input name=\"mqtt_subtopic_read\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_subtopic_read));
		websWrite(wp, "</div>");
#endif
#ifdef HAVE_FF04202002146LS0
		char AmapKey[48]="";
		sprintf(AmapKey, "AmapKey%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\" id=\"id_AmapKey\">");
		websWrite(wp, "<div class = \"label\">Amap Key</div>");
		websWrite(wp, "<input name=\"AmapKey\" size=\"40\" maxlength=\"256\" value=\"%s\"/>",nvram_safe_get(AmapKey));
		websWrite(wp, "</div>");
#endif		
#ifdef HAVE_FF6255000124101E
	 if(nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF))
	{
		char mqtt_aename[48]="";
		char mqtt_eventname[48]="";
		sprintf(mqtt_aename, "mqtt_aename%s", nvram_safe_get("datasvrchn"));
		sprintf(mqtt_eventname, "mqtt_eventname%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">AENAME</div>");
		websWrite(wp, "<input name=\"mqtt_aename\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_aename));
		websWrite(wp, "</div>");

		websWrite(wp, "<div class= \"setting\">");
		websWrite(wp, "<div class = \"label\">EVENTNAME</div>");
		websWrite(wp, "<input name=\"mqtt_eventname\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(mqtt_eventname));
		websWrite(wp, "</div>");
	}
#endif

	}
#ifdef HAVE_FF3020210805FDTM
	show_mqtt_topic_FF3020210805FDTM(wp);
#endif
#ifdef HAVE_FF625430004416CD
		if(nvram_match_int(trnspro,TRNS_PROTO_CUSTOM_MQTT)){
			char group_name[20]="";
			sprintf(group_name, "group_name%s", nvram_safe_get("datasvrchn"));
			websWrite(wp, "<div class= \"setting\" id=\"id_groupname\">");
			websWrite(wp, "<div class = \"label\">group_name</div>");
			websWrite(wp, "<input name=\"group_name\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(group_name));
			websWrite(wp, "</div>");
		}
#endif
	

}


<<<<<<< HEAD
=======
#ifdef HAVE_FGD100_V1_1
int num_cnt;
void show_io_status(webs_t wp)
{
	APP_TRACE("[%s] [%s] [%d] ",__FILE__,__func__,__LINE__);
	return 0;
	char chn_str[32]="";
	unsigned char devnum[32]="";
	unsigned char portid[DATA_ID_LEN]="";
	unsigned char datatype[6]="";
	unsigned char dataval[255]="";
	char dataid[DATA_ID_LEN]="";
	if(nvram_match("io_in1","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "DI1");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("io_in1_id"));
		websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit"));
		websWrite(wp,"<td>%s</td></tr>", nvram_safe_get("DI1"));
	}

	if(nvram_match("io_in2","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "DI2");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("io_in2_id"));
		websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit"));
		websWrite(wp,"<td>%s</td></tr>", nvram_safe_get("DI2"));
	}

	if(nvram_match("io_in3","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "DI3");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("io_in3_id"));
		websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit"));
		websWrite(wp,"<td>%s</td></tr>", nvram_safe_get("DI3"));
	}

	if(nvram_match("io_in4","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "DI4");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("io_in4_id"));
		websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit"));
		websWrite(wp,"<td>%s</td></tr>", nvram_safe_get("DI4"));
	}



	if(nvram_match("io_out1","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "DO1");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("io_out1_id"));
		websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit"));
		websWrite(wp,"<td>%s</td></tr>", nvram_safe_get("DO1"));
	}

	if(nvram_match("io_out2","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "DO2");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("io_out2_id"));
		websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit"));
		websWrite(wp,"<td>%s</td></tr>", nvram_safe_get("DO2"));
	}

	if(nvram_match("io_out3","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "DO3");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("io_out3_id"));
		websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit"));
		websWrite(wp,"<td>%s</td></tr>", nvram_safe_get("DO3"));
	}

	if(nvram_match("io_out4","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "DO4");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("io_out4_id"));
		websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit"));
		websWrite(wp,"<td>%s</td></tr>", nvram_safe_get("DO4"));
	}
//	return cnt;
	
}
void show_adc_status(webs_t wp)
{
	APP_TRACE("[%s] [%s] [%d] ",__FILE__,__func__,__LINE__);
	return 0;
	char chn_str[32]="";
	unsigned char devnum[32]="";
	unsigned char portid[DATA_ID_LEN]="";
	unsigned char datatype[6]="";
	unsigned char dataval[255]="";
	char dataid[DATA_ID_LEN]="";
	
	if(nvram_match("adc_in1","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "ADC1");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("adc_in1_id"));
		
		if(nvram_match("adc_type","0")){
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.int32"));
		}
		else{
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt"));
		}

		char data_value[32]="";
		if(nvram_match("adc_type","0")){
			sprintf(data_value,"%s",nvram_safe_get("adcdatai1"));
		}
		else if(nvram_match("adc_type","1"))
		{
			sprintf(data_value,"%smA",nvram_safe_get("data_AI1"));
		}
		else{
			sprintf(data_value,"%sV",nvram_safe_get("vtedatai1"));
		}
		
		websWrite(wp,"<td>%s</td></tr>",data_value);
	}

	if(nvram_match("adc_in2","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "ADC2");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("adc_in2_id"));
		if(nvram_match("adc_type","0")){
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.int32"));
		}
		else{
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt"));
		}

		char data_value[32]="";
		if(nvram_match("adc_type","0")){
			sprintf(data_value,"%s",nvram_safe_get("adcdatai2"));
		}
		else if(nvram_match("adc_type","1"))
		{
			sprintf(data_value,"%smA",nvram_safe_get("data_AI2"));
		}
		else{
			sprintf(data_value,"%sV",nvram_safe_get("vtedatai2"));
		}

		websWrite(wp,"<td>%s</td></tr>",data_value);
	}

	if(nvram_match("adc_in3","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "ADC3");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("adc_in3_id"));
		if(nvram_match("adc_type","0")){
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.int32"));
		}
		else{
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt"));
		}

		char data_value[32]="";
		if(nvram_match("adc_type","0")){
			sprintf(data_value,"%s",nvram_safe_get("adcdatai3"));
		}
		else if(nvram_match("adc_type","1"))
		{
			sprintf(data_value,"%smA",nvram_safe_get("data_AI3"));
		}
		else{
			sprintf(data_value,"%sV",nvram_safe_get("vtedatai3"));
		}

		websWrite(wp,"<td>%s</td></tr>",data_value);
	}

	if(nvram_match("adc_in4","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "ADC4");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("adc_in4_id"));
		if(nvram_match("adc_type","0")){
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.int32"));
		}
		else{
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt"));
		}

		char data_value[32]="";
		if(nvram_match("adc_type","0")){
			sprintf(data_value,"%s",nvram_safe_get("adcdatai4"));
		}
		else if(nvram_match("adc_type","1"))
		{
			sprintf(data_value,"%smA",nvram_safe_get("data_AI4"));
		}
		else{
			sprintf(data_value,"%sV",nvram_safe_get("vtedatai4"));
		}

		websWrite(wp,"<td>%s</td></tr>",data_value);
	}

	if(nvram_match("adc_in5","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "ADC5");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("adc_in5_id"));
		if(nvram_match("adc_type","0")){
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.int32"));
		}
		else{
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt"));
		}

		char data_value[32]="";
		if(nvram_match("adc_type","0")){
			sprintf(data_value,"%s",nvram_safe_get("adcdatai5"));
		}
		else if(nvram_match("adc_type","1"))
		{
			sprintf(data_value,"%smA",nvram_safe_get("data_AI5"));
		}
		else{
			sprintf(data_value,"%sV",nvram_safe_get("vtedatai5"));
		}

		websWrite(wp,"<td>%s</td></tr>",data_value);
	}

	if(nvram_match("adc_in6","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "ADC6");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("adc_in6_id"));
		if(nvram_match("adc_type","0")){
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.int32"));
		}
		else{
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt"));
		}

		char data_value[32]="";
		if(nvram_match("adc_type","0")){
			sprintf(data_value,"%s",nvram_safe_get("adcdatai6"));
		}
		else if(nvram_match("adc_type","1"))
		{
			sprintf(data_value,"%smA",nvram_safe_get("data_AI6"));
		}
		else{
			sprintf(data_value,"%sV",nvram_safe_get("vtedatai6"));
		}

		websWrite(wp,"<td>%s</td></tr>",data_value);
	}

	if(nvram_match("adc_in7","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "ADC7");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("adc_in7_id"));
		if(nvram_match("adc_type","0")){
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.int32"));
		}
		else{
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt"));
		}

		char data_value[32]="";
		if(nvram_match("adc_type","0")){
			sprintf(data_value,"%s",nvram_safe_get("adcdatai7"));
		}
		else if(nvram_match("adc_type","1"))
		{
			sprintf(data_value,"%smA",nvram_safe_get("data_AI7"));
		}
		else{
			sprintf(data_value,"%sV",nvram_safe_get("vtedatai7"));
		}

		websWrite(wp,"<td>%s</td></tr>",data_value);
	}

	if(nvram_match("adc_in8","1")){
		num_cnt++;
		websWrite(wp,"<tr><td>%d</td>", num_cnt);
		sprintf(chn_str, "ADC8");
		websWrite(wp,"<td>%s</td>", chn_str);
		websWrite(wp,"<td> </td>");
		websWrite(wp,"<td>%s</td>", nvram_safe_get("adc_in8_id"));
		if(nvram_match("adc_type","0")){
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.int32"));
		}
		else{
			websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt"));
		}

		char data_value[32]="";
		if(nvram_match("adc_type","0")){
			sprintf(data_value,"%s",nvram_safe_get("adcdatai8"));
		}
		else if(nvram_match("adc_type","1"))
		{
			sprintf(data_value,"%smA",nvram_safe_get("data_AI8"));
		}
		else{
			sprintf(data_value,"%sV",nvram_safe_get("vtedatai8"));
		}

		websWrite(wp,"<td>%s</td></tr>",data_value);
	}

}
#endif



>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
void show_smtgw_data_head(webs_t wp)
{
#ifdef HAVE_DATA_PAGING
	int curpage; 
	int totalpage;
	get_cur_page_datastat(&curpage, &totalpage, "datacnt");
#endif
	websWrite(wp, "<table class=\"table center\" id=\"smtgw_data_table\">");
#ifdef HAVE_DATA_PAGING
#ifdef HAVE_NXZL_MBUS
	websWrite(wp, "<tr><th colspan=\"7\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script>(%d/%d)</th></tr>"
	          ,curpage, totalpage);
#else
	websWrite(wp, "<tr><th colspan=\"6\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script>(%d/%d)</th></tr>"
	          ,curpage, totalpage);
#endif
#else
#ifdef HAVE_NXZL_MBUS
	websWrite(wp, "<tr><th colspan=\"7\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script></th></tr>");
#else
	websWrite(wp, "<tr><th colspan=\"6\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script></th></tr>");
#endif
#endif
	websWrite(wp, "<tr>");
	websWrite(wp,"<th>SN</th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.chn)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devnum)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portname)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datatype)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataval)</script></th>");
#ifdef HAVE_NXZL_MBUS
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.util)</script></th>");
#endif
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.connstat)</script></th>");
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
<<<<<<< HEAD
=======
		
	websWrite(wp, "</tr>");
	
}

void show_numcmp_data_head(webs_t wp)
{
#ifdef HAVE_DATA_PAGING
	int curpage; 
	int totalpage;
	get_cur_page_datastat(&curpage, &totalpage, "datacnt");
#endif
	websWrite(wp, "<table class=\"table center\" id=\"smtgw_data_table\">");
#ifdef HAVE_DATA_PAGING
	websWrite(wp, "<tr><th colspan=\"6\"><script type=\"text/javascript\">Capture(smtgw.numcmpstatus)</script>(%d/%d)</th></tr>"
		,curpage, totalpage);
#elif HAVE_FF3320220516WJ5Q
	websWrite(wp, "<tr><th colspan=\"5\"><script type=\"text/javascript\">Capture(smtgw.numcmpstatus)</script></th></tr>");
#else
	websWrite(wp, "<tr><th colspan=\"3\"><script type=\"text/javascript\">Capture(smtgw.numcmpstatus)</script></th></tr>");
#endif
	websWrite(wp, "<tr>");
	websWrite(wp,"<th>SN</th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.data_type)</script></th>");
	
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.numcomp)</script></th>");
#ifdef HAVE_FF3320220516WJ5Q
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.oridata)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.util)</script></th>");
#endif
	websWrite(wp, "</tr>");
	
}



#ifdef HAVE_FGD100_V1_1
void parse_file(webs_t wp)
{
	#ifdef HAVE_FGD100_V1_1
	num_cnt=0;
//	APP_TRACE("[%s] [%s] [%d] ",__FILE__,__func__,__LINE__);
	if(nvram_match("chn_en6","1")){
//		APP_TRACE("[%s] [%s] [%d] ",__FILE__,__func__,__LINE__);
		show_io_status(wp);
	}
	if(nvram_match("chn_en7","1")){
		show_adc_status(wp);
	}
	#endif

#ifdef HAVE_DATA_PAGING
	char file[64]="";
	sprintf(file,"/tmp/root/datalist%d.txt", atoi(nvram_safe_get("page_idx_stat"))+1);
	FILE *fp = fopen(file, "r");
#else
	FILE *fp = fopen("/tmp/root/datalist.txt", "r");
#endif
	if(!fp) {
		return;
	}

	unsigned int ch;
	int step = 0,  i=0;

	unsigned char chn[6]="";
	unsigned char devnum[32]="";
	unsigned char portid[DATA_ID_LEN]="";
	unsigned char datatype[6]="";
	unsigned char dataval[255]="";
	int cnt = atoi(nvram_safe_get("page_idx_stat"))*MAXNUM;
	#ifdef HAVE_FGD100_V1_1
		cnt=cnt+num_cnt;
	#endif
	while((ch=fgetc(fp))!=EOF) {
		if(step==0) {
			if(ch!=',') {
				if(!i)memset(chn, 0, sizeof(chn));
				chn[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
#ifdef HAVE_FGD100_V1_2
		if(atoi(chn)==6) {
			//		sprintf(chn_str, "IO");
					continue;
				}
#endif
		if(step==1) {
			if(ch!=',') {
				if(!i)memset(devnum, 0, sizeof(devnum));
				devnum[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
		if(step==2) {
			if(ch!=',') {
				if(!i)memset(portid, 0, sizeof(portid));
				portid[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}

		if(step==3) {
			if(ch!=',') {
				if(!i)memset(datatype, 0, sizeof(datatype));
				datatype[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
#ifdef HAVE_NXZL_MBUS
		if(step==4)
		{
			if(ch!=',')
			{
				if(!i)memset(dataval, 0, sizeof(dataval));
				dataval[i++] = ch;
			}
			else 
			{
				i = 0;
				step++;
				continue;
			}
		}

		if(step==5)
		{
			if((ch!='\r')&&(ch!='\n')) 
			{
				if(!i)memset(unit, 0, sizeof(unit));
				unit[i++] = ch;
			}
			else 
			{
				i = 0;
				step++;
				continue;
			}
		}
#else
		if(step==4) {
			if((ch!='\r')&&(ch!='\n')) {
				if(!i)memset(dataval, 0, sizeof(dataval));
				dataval[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
#endif
		if(ch=='\n') 
		{
#ifdef HAVE_NXZL_MBUS
			step = 6;
#else
			step = 5;
#endif
			if(ch=='\n') 
			{
				step = 0;
				cnt++;
				websWrite(wp,"<tr><td>%d</td>", cnt);
				char chn_str[32]="";
				
				if((atoi(chn)<=5)&&(atoi(chn)>=1)) {
#ifdef HAVE_FG300
                    #ifdef HAVE_FG310
                    #ifdef HAVE_FG310_MJZH
                    if(atoi(chn)==1) {
						sprintf(chn_str, "RS232");
					}else {
						sprintf(chn_str, "RS485-%d", atoi(chn)-1);
					}
                    #else
                    sprintf(chn_str, "RS485-%d", atoi(chn));
                    #endif
                    #else
					if(atoi(chn)==1) {
						sprintf(chn_str, "RS232");
					}else {
						sprintf(chn_str, "RS485-%d", atoi(chn)-1);
					}
                    #endif
#else
					#ifdef HAVE_FF9920200616IXVV
					if(atoi(chn)==4)
						sprintf(chn_str, "485");
					else
						sprintf(chn_str, "COM%d", atoi(chn));
					#else
					sprintf(chn_str, "COM%d", atoi(chn));
					#endif
#endif
				}
				
	//			else if(atoi(chn)==7) {
	//				sprintf(chn_str, "ADC");
	//			}
				else {
					int idx = get_idx_by_chn_num(chn);
					if(idx==6) 
						sprintf(chn_str, "IO");
					else if(idx==7) {
						sprintf(chn_str, "ADC");
					}
					else {
						sprintf(chn_str, "ETH%d", atoi(chn)-7);
					}
					
				}
				websWrite(wp,"<td>%s</td>", chn_str);
				websWrite(wp,"<td>%s</td>", devnum);
				char dataid[DATA_ID_LEN]="";

				opc_ua_have_special_char_back(portid, dataid);
				websWrite(wp,"<td>%s</td>", dataid);
				
				if (!strcmp(datatype, "0")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit"));
				}else if(!strcmp(datatype, "1")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bytes"));
				}
				else if(!strcmp(datatype, "2")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.int16"));
				}else if(!strcmp(datatype, "3")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.uint16"));
				}else if(!strcmp(datatype, "4")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.int32"));
				}else if(!strcmp(datatype, "5")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.uint32"));
				}else if(!strcmp(datatype, "6")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt"));
				}else if(!strcmp(datatype, "7")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.str"));
				}else if(!strcmp(datatype, "8")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.int16bcd"));
				}else if(!strcmp(datatype, "9")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.uint32bcd"));
				}else if(!strcmp(datatype, "10")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit1616"));
				}else if(!strcmp(datatype, "11")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit1632"));
				}else if(!strcmp(datatype, "12")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit162"));
				}else if(!strcmp(datatype, "13")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit322"));
				}else if(!strcmp(datatype, "14")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt64"));
				}else if(!strcmp(datatype, "15")) {
                                        websWrite(wp,"<td>%s</td>", "INT64");
                                }else if(!strcmp(datatype, "16")) {
                                        websWrite(wp,"<td>%s</td>", live_translate("smtgw.charstr"));
                                }
#ifdef HAVE_FF62544000694C6D
				else if(!strcmp(datatype, "126")) {
					websWrite(wp,"<td>Curve</td>");
				}
				else if(!strcmp(datatype, "127")) {
					websWrite(wp,"<td>Custom</td>");
				}
#endif
				else {
					websWrite(wp,"<td>%s</td>", "Unkown");
				}

				//websWrite(wp,"<td>%s</td>", datatype);<script type=\"text/javascript\">Capture(share.ip)
#ifdef HAVE_NXZL_MBUS
				websWrite(wp,"<td>%s</td>", dataval);
				memset(dataval, 0, sizeof(dataval));

				websWrite(wp,"<td>%s</td></tr>", unit);
#else	
				websWrite(wp,"<td>%s</td></tr>", dataval);
				memset(dataval, 0, sizeof(dataval));
#endif
			}
			i = 0;
			
		}
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
		
	websWrite(wp, "</tr>");
	
}

void show_numcmp_data_head(webs_t wp)
{
#ifdef HAVE_DATA_PAGING
	int curpage; 
	int totalpage;
	get_cur_page_datastat(&curpage, &totalpage, "datacnt");
#endif
	websWrite(wp, "<table class=\"table center\" id=\"smtgw_data_table\">");
#ifdef HAVE_DATA_PAGING
	websWrite(wp, "<tr><th colspan=\"6\"><script type=\"text/javascript\">Capture(smtgw.numcmpstatus)</script>(%d/%d)</th></tr>"
		,curpage, totalpage);
#elif HAVE_FF3320220516WJ5Q
	websWrite(wp, "<tr><th colspan=\"5\"><script type=\"text/javascript\">Capture(smtgw.numcmpstatus)</script></th></tr>");
#else
	websWrite(wp, "<tr><th colspan=\"3\"><script type=\"text/javascript\">Capture(smtgw.numcmpstatus)</script></th></tr>");
#endif
	websWrite(wp, "<tr>");
	websWrite(wp,"<th>SN</th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.data_type)</script></th>");
	
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.numcomp)</script></th>");
#ifdef HAVE_FF3320220516WJ5Q
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.oridata)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.util)</script></th>");
#endif
	websWrite(wp, "</tr>");
	
}


void parse_file(webs_t wp)
{
#ifdef HAVE_DATA_PAGING
	char file[64]="";
	sprintf(file,"/tmp/root/datalist%d.txt", atoi(nvram_safe_get("page_idx_stat"))+1);
	FILE *fp = fopen(file, "r");
#else
	FILE *fp = fopen("/tmp/root/datalist.txt", "r");
#endif
	if(!fp) {
		return;
	}

	unsigned int ch;
	int step = 0,  i=0;

	unsigned char chn[6]="";
	unsigned char devnum[32]="";
	unsigned char portid[DATA_ID_LEN]="";
	unsigned char datatype[6]="";
	unsigned char dataval[255]="";
	int cnt = atoi(nvram_safe_get("page_idx_stat"))*MAXNUM;
	while((ch=fgetc(fp))!=EOF) {
		if(step==0) {
			if(ch!=',') {
				if(!i)memset(chn, 0, sizeof(chn));
				chn[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
		if(step==1) {
			if(ch!=',') {
				if(!i)memset(devnum, 0, sizeof(devnum));
				devnum[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
		if(step==2) {
			if(ch!=',') {
				if(!i)memset(portid, 0, sizeof(portid));
				portid[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}

		if(step==3) {
			if(ch!=',') {
				if(!i)memset(datatype, 0, sizeof(datatype));
				datatype[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
#ifdef HAVE_NXZL_MBUS
		if(step==4)
		{
			if(ch!=',')
			{
				if(!i)memset(dataval, 0, sizeof(dataval));
				dataval[i++] = ch;
			}
			else 
			{
				i = 0;
				step++;
				continue;
			}
		}

		if(step==5)
		{
			if((ch!='\r')&&(ch!='\n')) 
			{
				if(!i)memset(unit, 0, sizeof(unit));
				unit[i++] = ch;
			}
			else 
			{
				i = 0;
				step++;
				continue;
			}
		}
#else
		if(step==4) {
			if((ch!='\r')&&(ch!='\n')) {
				if(!i)memset(dataval, 0, sizeof(dataval));
				dataval[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
#endif
		if(ch=='\n') 
		{
#ifdef HAVE_NXZL_MBUS
			step = 6;
#else
			step = 5;
#endif
			if(ch=='\n') 
			{
				step = 0;
				cnt++;
				websWrite(wp,"<tr><td>%d</td>", cnt);
				char chn_str[32]="";
				
				if((atoi(chn)<=5)&&(atoi(chn)>=1)) {
					#ifdef HAVE_FF9920200616IXVV
					if(atoi(chn)==4)
						sprintf(chn_str, "485");
					else
						sprintf(chn_str, "COM%d", atoi(chn));
					#else
					sprintf(chn_str, "COM%d", atoi(chn));
					#endif
				}
				else if(atoi(chn)==6) {
					sprintf(chn_str, "GPIO");
				}
				else {
					int idx = get_idx_by_chn_num(chn);
					if(idx>0)
						sprintf(chn_str, "ETH%d", idx-6);
					else
						sprintf(chn_str, "ETH%d", atoi(chn)-6);
				}
				websWrite(wp,"<td>%s</td>", chn_str);
				websWrite(wp,"<td>%s</td>", devnum);
				char dataid[DATA_ID_LEN]="";

				opc_ua_have_special_char_back(portid, dataid);
				websWrite(wp,"<td>%s</td>", dataid);
				
				if (!strcmp(datatype, "0")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit"));
				}else if(!strcmp(datatype, "1")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bytes"));
				}
				else if(!strcmp(datatype, "2")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.int16"));
				}else if(!strcmp(datatype, "3")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.uint16"));
				}else if(!strcmp(datatype, "4")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.int32"));
				}else if(!strcmp(datatype, "5")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.uint32"));
				}else if(!strcmp(datatype, "6")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt"));
				}else if(!strcmp(datatype, "7")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.str"));
				}else if(!strcmp(datatype, "8")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.int16bcd"));
				}else if(!strcmp(datatype, "9")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.uint32bcd"));
				}else if(!strcmp(datatype, "10")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit1616"));
				}else if(!strcmp(datatype, "11")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit1632"));
				}else if(!strcmp(datatype, "12")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit162"));
				}else if(!strcmp(datatype, "13")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.bit322"));
				}else if(!strcmp(datatype, "14")) {
					websWrite(wp,"<td>%s</td>", live_translate("smtgw.flt64"));
				}else if(!strcmp(datatype, "15")) {
                                        websWrite(wp,"<td>%s</td>", "INT64");
                                }else if(!strcmp(datatype, "16")) {
                                        websWrite(wp,"<td>%s</td>", live_translate("smtgw.charstr"));
                                }
#ifdef HAVE_FF62544000694C6D
				else if(!strcmp(datatype, "126")) {
					websWrite(wp,"<td>Curve</td>");
				}
				else if(!strcmp(datatype, "127")) {
					websWrite(wp,"<td>Custom</td>");
				}
#endif
#ifdef HAVE_FF772000000629B4
				else if(!strcmp(datatype, "111")){
					websWrite(wp,"<td>FloatInvert</td>");
				}
#endif
				else {
					websWrite(wp,"<td>%s</td>", "Unkown");
				}

				//websWrite(wp,"<td>%s</td>", datatype);<script type=\"text/javascript\">Capture(share.ip)
#ifdef HAVE_NXZL_MBUS
				websWrite(wp,"<td>%s</td>", dataval);
				memset(dataval, 0, sizeof(dataval));

				websWrite(wp,"<td>%s</td></tr>", unit);
#else	
				websWrite(wp,"<td>%s</td></tr>", dataval);
				memset(dataval, 0, sizeof(dataval));
#endif
			}
			i = 0;
			
		}
		
	}

	fclose(fp);
}
#endif
#ifdef HAVE_FGD100_V1_2
int ncpnum=0;
#endif

#ifdef HAVE_FGD100_V1_2
void parse_numcmp_adc_io_file(webs_t wp)
{
	FILE *fp = fopen("/tmp/root/datalist_ncp_adc_io.txt", "r");

	if(!fp) {
		return;
	}
	unsigned int ch;
	int step = 0,  i=0;

	unsigned char portid[64]="";
	unsigned char dataval[64]="";
	int cnt = 0;
	cnt=cnt+ncpnum;
	while((ch=fgetc(fp))!=EOF) {
		if(step==0) {
			if(ch!=',') {
				if(!i)memset(portid, 0, sizeof(portid));
				portid[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
		if(step==1) {
			if(ch!=',') {
				if(!i)memset(dataval, 0, sizeof(dataval));
				dataval[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}

		if(ch=='\n') {
			step = 2;
			if(ch=='\n') {
				step = 0;
				cnt++;
				websWrite(wp,"<tr><td>%d</td>", cnt);
				websWrite(wp,"<td>%s</td>", portid);
				websWrite(wp,"<td>%s</td></tr>", dataval);
				memset(dataval, 0, sizeof(dataval));
			}
			i = 0;
			
		}
		
	}

	fclose(fp);
}

<<<<<<< HEAD
=======
#endif
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码



void parse_numcmp_file(webs_t wp)
{

	FILE *fp = fopen("/tmp/root/datalist_ncp.txt", "r");

	if(!fp) {
		return;
	}

	unsigned int ch;
	int step = 0,  i=0;

	unsigned char portid[64]="";
	unsigned char dataval[64]="";
#ifdef HAVE_FF3320220516WJ5Q
	unsigned char ori_dataval[64]="";
	unsigned char unit[8]="";
#endif
	int cnt = 0;
	while((ch=fgetc(fp))!=EOF) {
		if(step==0) {
			if(ch!=',') {
				if(!i)memset(portid, 0, sizeof(portid));
				portid[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
		if(step==1) {
			if(ch!=',') {
				if(!i)memset(dataval, 0, sizeof(dataval));
				dataval[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
#ifdef HAVE_FF3320220516WJ5Q
		if(step==2) {
			if(ch!=',') {
				if(!i)memset(ori_dataval, 0, sizeof(ori_dataval));
				ori_dataval[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
		if(step==3) {
			if(ch!=',') {
				if(!i)memset(unit, 0, sizeof(unit));
				unit[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
#endif

		if(ch=='\n') {
#ifdef HAVE_FF3320220516WJ5Q
			step = 4;
#else
			step = 2;
#endif
			if(ch=='\n') {
				step = 0;
				cnt++;
				websWrite(wp,"<tr><td>%d</td>", cnt);
				websWrite(wp,"<td>%s</td>", portid);
				websWrite(wp,"<td>%s</td>", dataval);
#ifdef HAVE_FF3320220516WJ5Q
				websWrite(wp,"<td>%s</td>", ori_dataval);
				memset(ori_dataval, 0, sizeof(ori_dataval));
				websWrite(wp,"<td>%s</td>", unit);
				memset(unit, 0, sizeof(unit));
#endif
				websWrite(wp,"</tr>");
				memset(dataval, 0, sizeof(dataval));
			}
			i = 0;
			
		}
		
	}
	#ifdef HAVE_FGD100_V1_2
	ncpnum=cnt;
	#endif
	fclose(fp);
}


void ej_show_mdbs_rtuontcp(webs_t wp, int argc, char_t ** argv)
{
	//return;
	char devtyp[32]="";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));
	if(!nvram_match_int(devtyp, PLC_MDBS_TCP)) return;
	char rtuontcp[32]="";
	sprintf(rtuontcp, "rtuontcp%s", nvram_safe_get("chn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">Modbus RTU Over TCP/IP</div>");
	websWrite(wp,
                          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"rtuontcp\"  %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                           nvram_match(rtuontcp,  "1") ?"checked=\"checked\"" : "");
        websWrite(wp,
                          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"rtuontcp\"  %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                           nvram_match(rtuontcp,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");
	//websWrite(wp,"</div>");

}

void ej_show_optimization(webs_t wp, int argc, char_t ** argv)
{
	//return;
	
	char optimization[32]="";
	sprintf(optimization, "optimization%s", nvram_safe_get("chn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.optimization)</script></div>");
	websWrite(wp,
                          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"optimization\"  %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                           nvram_match(optimization,  "1") ?"checked=\"checked\"" : "");
        websWrite(wp,
                          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"optimization\"  %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                           nvram_match(optimization,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");
	//websWrite(wp,"</div>");

}

void ej_show_zhengbang_dev_list(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_ZHENGBANG
	char devlist[32]="";
	sprintf(devlist, "zhengbang_devlist%s", nvram_safe_get("chn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.devlist)</script></div>");
	websWrite(wp,"<input name=\"zhengbang_devlist\" value=\"%s\" size=\"64\" maxlength=\"512\"  />",nvram_safe_get(devlist));
	websWrite(wp,"</div>");
#endif
}

#ifdef HAVE_FF6620231109EUWD
void pqmtc_parse_file(webs_t wp,int chn_n)
{
	 APP_TRACE("[%s](%d)=================================================================", __func__, __LINE__);
	char file[64]="";
	char pqmtc_page_idx_stat[64] = "";
	char chn_name[10] = "";
	// sprintf(file,"/tmp/root/pqmtc_datalist%d.txt", atoi(nvram_safe_get("pqmtc_page_idx_stat"))+1);
	if(chn_n == 1)
	{
		strcpy(chn_name,"通道1");
		strcpy(pqmtc_page_idx_stat,"pqmtc_page_idx_stat");
		sprintf(file,"/tmp/root/pqmtc_datalist%d-bak.txt", atoi(nvram_safe_get("pqmtc_page_idx_stat"))+1);
	}else{
		strcpy(chn_name,"通道2");
		strcpy(pqmtc_page_idx_stat,"second_pqmtc_page_idx_stat");
		sprintf(file,"/tmp/root/second-pqmtc_datalist%d-bak.txt", atoi(nvram_safe_get("second_pqmtc_page_idx_stat"))+1);
	}
	
	FILE *fp = fopen(file, "r");
	if(!fp) {
		return;
	}

	unsigned int ch;
	int step = 0,  i=0;

	unsigned char chn[6]="";
	unsigned char portid[DATA_ID_LEN]="";
	unsigned char dataval[255]="";
	int f_flag = 0;
	int content_flag = 0;
	int power_flag = 0;
	char pagedata_cnt[30] = "";
	
	sprintf(pagedata_cnt,"pqmtc_page_%d_cnt",atoi(nvram_safe_get(pqmtc_page_idx_stat)));
	int datatyp_cnt = 0;
	if(atoi(nvram_safe_get(pqmtc_page_idx_stat)) > 0)
	{
		char page_cnt[35] = "";
		for(int j = 0;j < atoi(nvram_safe_get(pqmtc_page_idx_stat));j++)
		{
			sprintf(page_cnt,"pqmtc_page_%d_cnt",j);
			datatyp_cnt += atoi(nvram_safe_get(page_cnt));
		}
	}else{
		datatyp_cnt = atoi(nvram_safe_get(pqmtc_page_idx_stat));
	}
	
	int curpage_cnt = 0;
	// int cnt = atoi(nvram_safe_get("pqmtc_page_idx_stat"))*MAXNUM;
	while((ch=fgetc(fp))!=EOF) {
		if(step==0) {
			if(ch!=',') {
				if(!i)memset(chn, 0, sizeof(chn));
				chn[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
		if(step==1) {
			if(ch!=',') {
				if(!i)memset(portid, 0, sizeof(portid));
				portid[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
		if(step==2) {
			if((ch!='\r')&&(ch!='\n')) {
				if(!i)memset(dataval, 0, sizeof(dataval));
				dataval[i++] = ch;
			}else {
				i = 0;
				step++;
				continue;
			}
		}
		if(ch=='\n') 
		{
			step = 3;
			if(ch=='\n') 
			{
				step = 0;
				if(strstr(portid,"THD"))
				{
					datatyp_cnt++;
					curpage_cnt++;
					websWrite(wp,"<tr><td>%d</td>", datatyp_cnt);
					int idx = get_idx_by_chn_num(chn);
					char chnStr[10] = "";
					if(idx>0)
						sprintf(chnStr, "ETH%d", idx-6);
					else
						sprintf(chnStr, "ETH%d", atoi(chn)-6);

					websWrite(wp,"<td>%s</td>", chnStr);
					websWrite(wp,"<td>%s</td>",chn_name);
					char key_part[10] = "";
            		strncpy(key_part, portid, 2);
					char key[20] = "";
					sprintf(key,"%s谐波数据",key_part);
					websWrite(wp,"<td>%s</td>", key);
					websWrite(wp,"<td></td></tr>");
				}else if(strstr(portid,"Fund"))
				{
					datatyp_cnt++;
					curpage_cnt++;
					websWrite(wp,"<tr><td>%d</td>", datatyp_cnt);
					int idx = get_idx_by_chn_num(chn);
					char chnStr[10] = "";
					if(idx>0)
						sprintf(chnStr, "ETH%d", idx-6);
					else
						sprintf(chnStr, "ETH%d", atoi(chn)-6);

					websWrite(wp,"<td>%s</td>", chnStr);
					websWrite(wp,"<td>%s</td>",chn_name);
					char key_part[10] = "";
            		strncpy(key_part, portid, 2);
					char key[20] = "";
					sprintf(key,"%s谐波功率数据",key_part);
					websWrite(wp,"<td>%s</td>", key);
					// websWrite(wp,"<td><button onclick=\"toggleRow(this)\">+</button></td>");
					websWrite(wp,"<td></td></tr>");
				}
				else if(strcmp(portid,"F") == 0)
				{
					datatyp_cnt++;
					curpage_cnt++;
					websWrite(wp,"<tr><td>%d</td>", datatyp_cnt);
					int idx = get_idx_by_chn_num(chn);
					char chnStr[10] = "";
					if(idx>0)
						sprintf(chnStr, "ETH%d", idx-6);
					else
						sprintf(chnStr, "ETH%d", atoi(chn)-6);

					websWrite(wp,"<td>%s</td>", chnStr);
					websWrite(wp,"<td>%s</td>",chn_name);
					// char key_part[10] = "";
            		// strncpy(key_part, portid, 2);
					char key[20] = "";
					sprintf(key,"四相实时数据");
					websWrite(wp,"<td>%s</td>", key);
					// websWrite(wp,"<td><button onclick=\"toggleRow(this)\">+</button></td>");
					websWrite(wp,"<td></td></tr>");
				}else if(portid[0] == 'F' && strlen(portid)>1)
				{
					curpage_cnt++;
					f_flag = 1;
					content_flag = 0;
					power_flag = 0;
					datatyp_cnt++;
					websWrite(wp,"<tr><td>%d</td>", datatyp_cnt);
					int idx = get_idx_by_chn_num(chn);
					char chnStr[10] = "";
					if(idx>0)
						sprintf(chnStr, "ETH%d", idx-6);
					else
						sprintf(chnStr, "ETH%d", atoi(chn)-6);

					websWrite(wp,"<td>%s</td>", chnStr);
					websWrite(wp,"<td>%s</td>",chn_name);
					char key_tail[10] = "";
					int len = strlen(portid);
					int key_tail_cnt = 0;
					if(len == 5)
					{
						key_tail_cnt = 3;
						strncpy(key_tail,portid+len-3,3);
						key_tail[3] = '\0';
					}else{
						key_tail_cnt = 4;
						strncpy(key_tail,portid+len-4,4);
						key_tail[4] = '\0';
					}

					for (int i = 0; i < key_tail_cnt; i++) {
						key_tail[i] = toupper(key_tail[i]);
					}
					char key[20] = "";
					sprintf(key,"四相基本数据%s",key_tail);
					websWrite(wp,"<td>%s</td>", key);
					// websWrite(wp,"<td><button onclick=\"toggleRow(this)\">+</button></td>");
					websWrite(wp,"<td></td></tr>");
				}
				else if((portid[0] == 'U'|| portid[0] == 'I') && strstr(portid,"R3_"))
				{
					curpage_cnt++;
					f_flag = 0;
					power_flag = 0;
					content_flag = 1;
					datatyp_cnt++;
					websWrite(wp,"<tr><td>%d</td>", datatyp_cnt);
					int idx = get_idx_by_chn_num(chn);
					char chnStr[10] = "";
					if(idx>0)
						sprintf(chnStr, "ETH%d", idx-6);
					else
						sprintf(chnStr, "ETH%d", atoi(chn)-6);

					websWrite(wp,"<td>%s</td>", chnStr);
					websWrite(wp,"<td>%s</td>",chn_name);
					int key_tail_cnt = 0;
					if(strstr(portid,"cp95"))
					{
						key_tail_cnt = 4;
					}else{
						key_tail_cnt = 3;
					}
					char key_tail[10] = "";
					int len = strlen(portid);
					
					if(key_tail_cnt == 3)
					{
						strncpy(key_tail,portid+len-3,3);
						key_tail[3] = '\0';
					}else{
						strncpy(key_tail,portid+len-4,4);
						key_tail[4] = '\0';
					}

					for (int i = 0; i < key_tail_cnt; i++) {
						key_tail[i] = toupper(key_tail[i]);
					}

					char key_head[10] = "";
					strncpy(key_head,portid,2);
					char key[20] = "";
					sprintf(key,"谐波%s含量数据%s",key_head,key_tail);
					websWrite(wp,"<td>%s</td>", key);
					// websWrite(wp,"<td><button onclick=\"toggleRow(this)\">+</button></td>");
					websWrite(wp,"<td></td></tr>");
				}
				else if((portid[0] == 'P'|| portid[0] == 'Q') && strstr(portid,"R3_"))
				{
					f_flag = 0;
					content_flag = 0;
					power_flag = 1;
					datatyp_cnt++;
					curpage_cnt++;
					websWrite(wp,"<tr><td>%d</td>", datatyp_cnt);
					int idx = get_idx_by_chn_num(chn);
					char chnStr[10] = "";
					if(idx>0)
						sprintf(chnStr, "ETH%d", idx-6);
					else
						sprintf(chnStr, "ETH%d", atoi(chn)-6);

					websWrite(wp,"<td>%s</td>", chnStr);
					websWrite(wp,"<td>%s</td>",chn_name);
					int key_tail_cnt = 0;
					if(strstr(portid,"cp95"))
					{
						key_tail_cnt = 4;
					}else{
						key_tail_cnt = 3;
					}
					char key_tail[10] = "";
					int len = strlen(portid);
					
					if(key_tail_cnt == 3)
					{
						strncpy(key_tail,portid+len-3,3);
						key_tail[3] = '\0';
					}else{
						strncpy(key_tail,portid+len-4,4);
						key_tail[4] = '\0';
					}

					for (int i = 0; i < key_tail_cnt; i++) {
						key_tail[i] = toupper(key_tail[i]);
					}

					char key_head[10] = "";
					strncpy(key_head,portid,2);
					if(key_head[0] == 'P')
					{
						key_head[0] = 'U';
					}else if(key_head[0] == 'Q'){
						key_head[0] = 'I';
					}
					char key[20] = "";
					sprintf(key,"谐波%s功率数据%s",key_head,key_tail);
					websWrite(wp,"<td>%s</td>", key);
					// websWrite(wp,"<td><button onclick=\"toggleRow(this)\">+</button></td>");
					websWrite(wp,"<td></td></tr>");
				}

				websWrite(wp,"<tr><td></td>");
				char chn_str[32]="";
				
				if((atoi(chn)<=5)&&(atoi(chn)>=1)) {

				}
				else if(atoi(chn)==6) {
					sprintf(chn_str, "GPIO");
				}
				else {
					int idx = get_idx_by_chn_num(chn);
					if(idx>0)
						sprintf(chn_str, "ETH%d", idx-6);
					else
						sprintf(chn_str, "ETH%d", atoi(chn)-6);
				}
				websWrite(wp,"<td></td>", chn_str);
				websWrite(wp,"<td></td>");
				if(f_flag)
				{
					int len = strlen(portid);
					int underscore_index = -1;
					int count = 0;
					for (int i = 0; i < len; i++) {
						if (portid[i] == '_') {
							underscore_index = i;
							break;
						}
					}

					if (underscore_index != -1 && underscore_index < len - 1) {
						count = len - underscore_index - 1;
					}
					char tmp_portid[20] = "";
					strncpy(tmp_portid,portid,len-(count+1));
					websWrite(wp,"<td>%s</td>", portid);
				}
				else if(content_flag)
				{
					int len = strlen(portid);
					int underscore_index = -1;
					int count = 0;
					for (int i = 0; i < len; i++) {
						if (portid[i] == '_') {
							underscore_index = i;
							break;
						}
					}

					if (underscore_index != -1 && underscore_index < len - 1) {
						count = len - underscore_index - 1;
					}
					char tmp_portid[20] = "";
					strncpy(tmp_portid,portid,len-(count+1));
					websWrite(wp,"<td>%s</td>", portid);
				}
				else if(power_flag)
				{
					int len = strlen(portid);
					int underscore_index = -1;
					int count = 0;
					for (int i = 0; i < len; i++) {
						if (portid[i] == '_') {
							underscore_index = i;
							break;
						}
					}

					if (underscore_index != -1 && underscore_index < len - 1) {
						count = len - underscore_index - 1;
					}
					char tmp_portid[20] = "";
					strncpy(tmp_portid,portid,len-(count+1));
					websWrite(wp,"<td>%s</td>", portid);
				}
				else{
					websWrite(wp,"<td>%s</td>", portid);
				}
				// websWrite(wp,"<td></td>");
				websWrite(wp,"<td>%s</td></tr>", dataval);
				memset(dataval, 0, sizeof(dataval));
			}
			i = 0;
			
		}
		
	}
	char cnt[10] = "";
	sprintf(cnt,"%d",curpage_cnt);
	nvram_set(pagedata_cnt,cnt);
	fclose(fp);
	APP_TRACE("[%s](%d)=================================================================", __func__, __LINE__);
}

void show_pqmtc_data_head(webs_t wp)
{
	websWrite(wp, "<table class=\"table center\" id=\"smtgw_data_table\">");
	websWrite(wp, "<tr><th colspan=\"5\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script></th></tr>");
	websWrite(wp, "<tr>");
	websWrite(wp,"<th>序号</th>");
	websWrite(wp,"<th>网关通道</th>");
	websWrite(wp,"<th>监测通道</th>");
	websWrite(wp,"<th>数据名称</th>");
	websWrite(wp,"<th>数值</th>");
	websWrite(wp, "</tr>");
	
}
void ej_show_pqmtc_data_status(webs_t wp, int argc, char_t ** argv)
{
	show_pqmtc_data_head(wp);
	nvram_set("showdata","1");
	int cnt = 0;
	while(nvram_match("showdata","1")) {
		//APP_TRACE("web wait ....\n");
		usleep(10000);
		cnt++;
		if(cnt>=500) 
			break;
	}

	pqmtc_parse_file(wp,1);
	websWrite(wp, "</table>");
}

void ej_show_pqmtc_data2_status(webs_t wp, int argc, char_t ** argv)
{
	show_pqmtc_data_head(wp);
	nvram_set("showdata","1");
	int cnt = 0;
	while(nvram_match("showdata","1")) {
		//APP_TRACE("web wait ....\n");
		usleep(10000);
		cnt++;
		if(cnt>=500) 
			break;
	}

	pqmtc_parse_file(wp,2);
	websWrite(wp, "</table>");
}
#endif
void ej_show_smtgw_data_status(webs_t wp, int argc, char_t ** argv)
{
	show_smtgw_data_head(wp);
	nvram_set("showdata","1");
	int cnt = 0;
	while(nvram_match("showdata","1")) {
		usleep(10000);
		cnt++;
		if(cnt>=500) 
			break;
	}

	parse_file(wp);
	websWrite(wp, "</table>");
}
#ifdef HAVE_FF31202212028ET4
void FF31202212028ET4_parse_file(webs_t wp)
{
	char file[256]="";
	sprintf(file,"/tmp/root/FF31202212028ET4_datalist%d.txt", atoi(nvram_safe_get("FF31202212028ET4_page_idx_stat"))+1);
	FILE *fp = fopen(file, "r");
	if(!fp) 
	{
		return;
	}

	unsigned int ch;
	int step = 0,  i=0;

	unsigned char chn[6]="";
	unsigned char collect[32]="";
	unsigned char portid[DATA_ID_LEN]="";
	unsigned char datatype[6]="";
	unsigned char dataval[255]="";
	int cnt = atoi(nvram_safe_get("FF31202212028ET4_page_idx_stat"))*MAXNUM;
	while((ch=fgetc(fp))!=EOF) 
	{
		if(step==0) 
		{
			if(ch!=',')
			{
				if(!i)memset(chn, 0, sizeof(chn));
				chn[i++] = ch;
			}
			else 
			{
				i = 0;
				step++;
				continue;
			}
		}
		if(step==1) 
		{
			if(ch!=',') 
			{
				if(!i)memset(collect, 0, sizeof(collect));
				collect[i++] = ch;
			}
			else 
			{
				i = 0;
				step++;
				continue;
			}
		}
		if(step==2)
		{
			if(ch!=',') 
			{
				if(!i)memset(portid, 0, sizeof(portid));
				portid[i++] = ch;
			}
			else 
			{
				i = 0;
				step++;
				continue;
			}
		}

		if(step==3) 
		{
			if(ch!=',') 
			{
				if(!i)memset(datatype, 0, sizeof(datatype));
				datatype[i++] = ch;
			}
			else 
			{
				i = 0;
				step++;
				continue;
			}
		}
		if(step==4) 
		{
			if((ch!='\r')&&(ch!='\n'))
			{
				if(!i)memset(dataval, 0, sizeof(dataval));
				dataval[i++] = ch;
			}
			else 
			{
				i = 0;
				step++;
				continue;
			}
		}
		if(ch=='\n') 
		{
			step = 5;
			if(ch=='\n') 
			{
				step = 0;
				cnt++;
				websWrite(wp,"<tr><td>%d</td>", cnt);
				char chn_str[256]="";
				char channelName[128]="";
				sprintf(channelName, "channelName%d", atoi(chn)+6);
				sprintf(chn_str, nvram_safe_get(channelName));
				websWrite(wp,"<td>%s</td>", chn_str);
				websWrite(wp,"<td>%s</td>", collect);
				websWrite(wp,"<td>%s</td>", portid);
				websWrite(wp,"<td>%s</td>", live_translate("smtgw.str"));
				websWrite(wp,"<td>%s</td></tr>", dataval);
				memset(dataval, 0, sizeof(dataval));
			}
			i = 0;
		}
	}
	fclose(fp);
}
void FF31202212028ET4_get_cur_page_datastat(int *curpage, int *totalpage, char *count)
{
	char cmd_cnt_s[48]="";
	sprintf(cmd_cnt_s, "%s", count);
	int totalcnt = atoi(nvram_safe_get(cmd_cnt_s));
	*curpage = atoi(nvram_safe_get("FF31202212028ET4_page_idx_stat"))+1;
	*totalpage = totalcnt/MAXNUM+(totalcnt%MAXNUM==0?0:1);
	if((*curpage)>(*totalpage)) 
	{
		*curpage = 1;
		nvram_set("FF31202212028ET4_page_idx_stat", "0");
	}
	if((*totalpage)==0) *totalpage = 1;
}

void show_FF31202212028ET4_opcua_data_head(webs_t wp)
{
	int curpage; 
	int totalpage;
	FF31202212028ET4_get_cur_page_datastat(&curpage, &totalpage, "FF31202212028ET4_datacnt");
	websWrite(wp, "<table class=\"table center\" id=\"FF31202212028ET4_opcua_data_table\">");
	websWrite(wp, "<tr><th colspan=\"6\"><script type=\"text/javascript\">Capture(smtgw.showstatus)</script>(%d/%d)</th></tr>" ,curpage, totalpage);
	websWrite(wp, "<tr>");
	websWrite(wp, "<th>SN</th>");
	websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.chn)</script></th>");
	websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.collect)</script></th>");
	websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.portname)</script></th>");
	websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.datatype)</script></th>");
	websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.dataval)</script></th>");
	websWrite(wp, "</tr>");
}

void ej_show_FF31202212028ET4_opcua_data_status(webs_t wp, int argc, char_t ** argv)
{
	show_FF31202212028ET4_opcua_data_head(wp);
	nvram_set("FF31202212028ET4_showdata","1");
	int cnt = 0;
	while(nvram_match("FF31202212028ET4_showdata","1")) 
	{
		usleep(10000);
		cnt++;
		if(cnt>=500) 
			break;
	}
	FF31202212028ET4_parse_file(wp);
	websWrite(wp, "</table>");
}
#endif
void ej_show_numcmp_data_status(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_show_numcmp_data_head(wp);
	FF77300000086E5A_parse_numcmp_file(wp);
#else
	show_numcmp_data_head(wp);
	parse_numcmp_file(wp);
#endif
	websWrite(wp, "</table>");
}

#if defined(HAVE_DISPLAY_SUBDEV)
void show_subdev_connect_head(webs_t wp)
{
	websWrite(wp, "<table class=\"table center\" id=\"smtgw_subdev_connect_table\">");
	websWrite(wp, "<tr><th colspan=\"7\"><script type=\"text/javascript\">Capture(smtgw.numcmpstatus)</script></th></tr>");
	websWrite(wp, "<tr>");
    websWrite(wp,"<th>SN</th>");
	websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.chn)</script></th>");
	websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.devnum)</script></th>");
    websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.aliyun_sub_key)</script></th>");
    websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.aliyun_sub_name)</script></th>");
    websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.usestat)</script></th>");
    websWrite(wp, "<th><script type=\"text/javascript\">Capture(smtgw.connstat)</script></th>");
	websWrite(wp, "</tr>");
}
void parse_subdev_connect_file(webs_t wp)
{
    char filename[128] = "";
    sprintf(filename, "/tmp/root/suvdev_status%d.txt", nvram_safe_get("datasvrchn"));
	FILE *fp = fopen(filename, "r");
	if(!fp) 
    {
		return;
	}

	unsigned int ch;
	int step = 0,  i=0;

    unsigned char chn[64]="";
    unsigned char devaddr[64]="";
    unsigned char subproID[64]="";
	unsigned char deviceName[64]="";
	unsigned char join[64]="";
    unsigned char connect[64]="";
	int cnt = 0;
	while((ch=fgetc(fp))!=EOF) 
    {
		if(step==0) 
        {
			if(ch!=',') 
            {
				if(!i)memset(chn, 0, sizeof(chn));
				chn[i++] = ch;
			}
            else 
            {
				i = 0;
				step++;
				continue;
			}
		}
		if(step==1) 
        {
			if(ch!=',') 
            {
				if(!i)memset(devaddr, 0, sizeof(devaddr));
				devaddr[i++] = ch;
			}
            else 
            {
				i = 0;
				step++;
				continue;
			}
		}
        if(step==2) 
        {
			if(ch!=',') 
            {
				if(!i)memset(subproID, 0, sizeof(subproID));
				subproID[i++] = ch;
			}
            else 
            {
				i = 0;
				step++;
				continue;
			}
		}
        if(step==3) 
        {
			if(ch!=',') 
            {
				if(!i)memset(deviceName, 0, sizeof(deviceName));
				deviceName[i++] = ch;
			}
            else 
            {
				i = 0;
				step++;
				continue;
			}
		}
        if(step==4) 
        {
			if(ch!=',') 
            {
				if(!i)memset(join, 0, sizeof(join));
				join[i++] = ch;
			}
            else 
            {
				i = 0;
				step++;
				continue;
			}
		}
        if(step==5) 
        {
			if(ch!=',') 
            {
				if(!i)memset(connect, 0, sizeof(connect));
				connect[i++] = ch;
			}
            else 
            {
				i = 0;
				step++;
				continue;
			}
		}

		if(ch=='\n') 
        {
			step = 6;
			if(ch=='\n')
            {
				step = 0;
				cnt++;
				websWrite(wp,"<tr><td>%d</td>", cnt);
				websWrite(wp,"<td>%s</td>", chn);
                websWrite(wp,"<td>%s</td>", devaddr);
                websWrite(wp,"<td>%s</td>", subproID);
                websWrite(wp,"<td>%s</td>", deviceName);
                websWrite(wp,"<td>%s</td>", join);
				websWrite(wp,"<td>%s</td></tr>", connect);
				memset(chn, 0, sizeof(chn));
                memset(devaddr, 0, sizeof(devaddr));
                memset(subproID, 0, sizeof(subproID));
                memset(deviceName, 0, sizeof(deviceName));
                memset(join, 0, sizeof(join));
                memset(connect, 0, sizeof(connect));
			}
			i = 0;
		}
	}
	fclose(fp);
}

void ej_show_subdev_connect_status(webs_t wp, int argc, char_t ** argv)
{
	show_subdev_connect_head(wp);
	parse_subdev_connect_file(wp);
	websWrite(wp, "</table>");
}
#endif
void ej_show_interface(webs_t wp)
{
#ifdef HAVE_FF62541000159B19
	return;
#endif
	websWrite(wp, "<fieldset>");
	websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.aplpro)</script></legend>");
	websWrite(wp, "<div class=\"Menubox\">");
	websWrite(wp, "<ul>");
	websWrite(wp, "<li id=\"one1\" onclick=\"openTab(this.form,'1')\" class=\"hover\">COM1</li>");
	#if !defined(HAVE_FF62531000195555)
	websWrite(wp, "<li id=\"one6\" onclick=\"openTab(this.form,'6')\" class=\"hover\">LAN1</li>");
	if(nvram_match("fullswitch","1")) {
		websWrite(wp, "<li id=\"one7\" onclick=\"openTab(this.form,'7')\" class=\"hover\">LAN2</li>");
	}
	#endif
	websWrite(wp, "</ul>");
	websWrite(wp, "</div>");
	websWrite(wp, "</fieldset>");
}

void ej_show_advanced_settings(webs_t wp)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
#ifdef HAVE_FF6620231109EUWD
	if(atoi(nvram_safe_get(devtype)) == PLC_PQMTC)return;
#endif
	#if !defined(HAVE_FF62531000195555)
	websWrite(wp, "<script type=\"text/javascript\">");
	websWrite(wp, "//<![CDATA[\r\n");
#ifdef HAVE_SMTGW_V25
	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.advsetting + \"\\\" onclick=\\\"window.location.href='/advsetting_v25.asp'\\\" />\");\n");
#else
	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.advsetting + \"\\\" onclick=\\\"window.location.href='/advsetting.asp'\\\" />\");\n");
#endif
#ifdef HAVE_BACNET
	if(PLC_BACNET==atoi(nvram_safe_get(devtype))) {
		websWrite(wp, "document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.iecpoints + \"\\\" onclick=\\\"bacnet_scan_submit(this.form)\\\" />\");\n");
	}
#endif
	websWrite(wp, "//]]>");
	websWrite(wp, "</script>");
	#endif
}
#ifdef HAVE_SMTGW_LORA
void ej_show_lora_advanced_settings(webs_t wp)
{
    char *chn = nvram_safe_get("chn");
    if(atoi(chn) == 2)
    {
        websWrite(wp, "<br>");
#if !defined(HAVE_FF62531000195555)
    	websWrite(wp, "<script type=\"text/javascript\">");
    	websWrite(wp, "//<![CDATA[\r\n");
#ifdef HAVE_SMTGW_V25
    	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.advsetting + \"\\\" onclick=\\\"window.location.href='/advsetting_v25.asp'\\\" />\");\n");
#else
    	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.advsetting + \"\\\" onclick=\\\"window.location.href='/advsetting.asp'\\\" />\");\n");
#endif
    	websWrite(wp, "//]]>");
    	websWrite(wp, "</script>");
#endif
    }
}
#endif
void ej_show_slaveid_settings(webs_t wp)
{
#ifdef HAVE_DLT645_MDBSTCP
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.mdbsslid)</script></div>");
	websWrite(wp,"<input name=\"mdbsslid\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"valid_range(this,0,255,smtgw.acq_scan) \"/>", nvram_safe_get("mdbsslid"));
	websWrite(wp,"</div>");
#endif
}

void ej_show_rgst_settings(webs_t wp)
{
#ifdef HAVE_DLT645_MDBSTCP
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">Hex</div>");
	
	websWrite(wp, "<select name=");
	websWrite(wp, "\"usehex\">\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match("usehex", "0")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "No");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match("usehex", "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "Yes");

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp,"</div>");
	
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.regstpkg)</script></div>");
	websWrite(wp,"<input name=\"mdbsslrgst\" value=\"%s\" size=\"24\" maxlength=\"48\" />", nvram_safe_get("mdbsslrgst"));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.hrtpkg)</script></div>");
	websWrite(wp,"<input name=\"mdbsslhrt\" value=\"%s\" size=\"24\" maxlength=\"48\" />", nvram_safe_get("mdbsslhrt"));
	websWrite(wp,"</div>");
	
#endif
}

#ifdef HAVE_FF79200000017A15
void ej_show_time_stamp(webs_t wp)
{
         websWrite(wp, "<div  id=\"id_time_stamp\">\n");
                websWrite(wp, "<div class=\"setting\">");
                        websWrite(wp, "<div class=\"label\">time stamp</div>\n");
                        websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" name=\"time_stamp_en\" value=\"1\" %s  />%s&nbsp;\n", nvram_match("time_stamp_en","1") ? "checked=\"checked\"" : "", live_translate("share.enable"));
                        websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" name=\"time_stamp_en\" value=\"0\" %s  />%s\n", nvram_match("time_stamp_en","0") ? "checked=\"checked\"" : "", live_translate("share.disable"));
                websWrite(wp, "</div>\n");
        websWrite(wp, "</div>\n");
}
#endif

void ej_show_iec104_settings(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	char trnspro[48]="";

	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));

	#if !defined(HAVE_FF62531000195555)
	if(nvram_match_int(trnspro,TRNS_PROTO_IEC104)||nvram_match_int(trnspro,TRNS_PROTO_DLT645_MDBS_TCP)||nvram_match_int(trnspro,TRNS_PROTO_IEC101)||nvram_match_int(trnspro,TRNS_PROTO_MDBS_RTU)
		||nvram_match_int(trnspro,TRNS_PROTO_MDBS_TCP)||nvram_match_int(trnspro,TRNS_PROTO_DNP3)||nvram_match_int(trnspro,TRNS_PROTO_BACNET_BIP))
	{
		websWrite(wp, "<script type=\"text/javascript\">");
		websWrite(wp, "//<![CDATA[\r\n");
		websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.iecpoints + \"\\\" onclick=\\\"window.location.href='/iec104_points_v25.asp'\\\" />\");\n");
		websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.iec104ptsout + \"\\\" onclick=\\\"window.location.href='/iec104point.cfg'\\\" />\");\n");
		websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.iec104ptsin + \"\\\" onclick=\\\"window.location.href='/iec104_pointstab_v25.asp'\\\" />\");\n");
		websWrite(wp, "//]]>");
		websWrite(wp, "</script>");
	}
#ifndef HAVE_SMTGW_V26
	else if(nvram_match_int(trnspro,TRNS_PROTO_FF_MQTT_NEW))
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		websWrite(wp, "<script type=\"text/javascript\">");
		websWrite(wp, "//<![CDATA[\r\n");
		websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.alarmsettings + \"\\\" onclick=\\\"window.location.href='/alarmsetting_v25.asp'\\\" />\");\n");
		websWrite(wp, "//]]>");
		websWrite(wp, "</script>");
	}
#endif
	#endif
}

void ej_show_opcsvr_settings(webs_t wp)
{
	websWrite(wp, "<div class= \"setting\" id=\"id_opc_ua\">");
	websWrite(wp, "<div class = \"label\">OPC Listening port</div>");
	websWrite(wp, "<input name=\"opcport\" size=\"8\" maxlength=\"20\" value=\"%s\"/>",nvram_safe_get("opcport"));
	websWrite(wp, "</div>");

}

void ej_show_hj212_settings(webs_t wp)
{
	char devcode[24]="";
	char MN[24]="";
	char PW[24]="";
	char ST[24]="";
	char hj212_reporting_cycle[24]="";
	char MinInterval[24]="";
	char real_time_en[32]="";
	char min_time_en[32]="";
	char hour_time_en[32]="";
	char day_time_en[32]="";

	sprintf(devcode, "devcode%s", nvram_safe_get("datasvrchn"));
	sprintf(MN, "MN%s", nvram_safe_get("datasvrchn"));
	sprintf(PW, "PW%s", nvram_safe_get("datasvrchn"));
	sprintf(ST, "ST%s", nvram_safe_get("datasvrchn"));
	sprintf(hj212_reporting_cycle, "hj212_reporting_cycle%s", nvram_safe_get("datasvrchn"));
	sprintf(MinInterval, "MinInterval%s", nvram_safe_get("datasvrchn"));
	sprintf(real_time_en, "real_time_en%s", nvram_safe_get("datasvrchn"));
	sprintf(min_time_en, "min_time_en%s", nvram_safe_get("datasvrchn"));
	sprintf(hour_time_en, "hour_time_en%s", nvram_safe_get("datasvrchn"));
	sprintf(day_time_en, "day_time_en%s", nvram_safe_get("datasvrchn"));

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\">Devcode</div>");
	websWrite(wp, "<input name=\"devcode\" size=\"8\" maxlength=\"20\" value=\"%s\"/>",nvram_safe_get(devcode));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\">MN</div>");
	websWrite(wp, "<input name=\"MN\" size=\"8\" maxlength=\"24\" value=\"%s\"/>",nvram_safe_get(MN));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\">PW</div>");
	websWrite(wp, "<input name=\"PW\" size=\"8\" maxlength=\"20\" value=\"%s\"/>",nvram_safe_get(PW));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\">ST</div>");
	websWrite(wp, "<input name=\"ST\" size=\"8\" maxlength=\"20\" value=\"%s\"/>",nvram_safe_get(ST));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.Rtdrpt)</script></div>");
  	websWrite(wp, "<input type=\"checkbox\" value=\"1\" name=\"real_time_en\"");
        if(nvram_match(real_time_en, "1")) {
                websWrite(wp, "checked=\"checked\"");
        }
        websWrite(wp,"/>\n");
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.Minrpt)</script></div>");
  	websWrite(wp, "<input type=\"checkbox\" value=\"1\" name=\"min_time_en\"");
        if(nvram_match(min_time_en, "1")) {
                websWrite(wp, "checked=\"checked\"");
        }
        websWrite(wp,"/>\n");
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.Hourrpt)</script></div>");
  	websWrite(wp, "<input type=\"checkbox\" value=\"1\" name=\"hour_time_en\"");
        if(nvram_match(hour_time_en, "1")) {
                websWrite(wp, "checked=\"checked\"");
        }
        websWrite(wp,"/>\n");
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.Dayrpt)</script></div>");
  	websWrite(wp, "<input type=\"checkbox\" value=\"1\" name=\"day_time_en\"");
        if(nvram_match(day_time_en, "1")) {
                websWrite(wp, "checked=\"checked\"");
        }
        websWrite(wp,"/>\n");
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.RtdInterval)</script>Sec</div>");
	websWrite(wp, "<input name=\"hj212_reporting_cycle\" size=\"8\" maxlength=\"20\" value=\"%s\"/>",nvram_safe_get(hj212_reporting_cycle));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.MinInterval)</script>Min</div>");
	websWrite(wp, "<input name=\"MinInterval\" size=\"8\" maxlength=\"20\" value=\"%s\"/>",nvram_safe_get(MinInterval));
	websWrite(wp, "</div>");

}
#ifdef HAVE_FF4020230313O48U
void ej_show_hj212_datastore(webs_t wp)
{
	char datastore[24]="";
	sprintf(datastore, "datastore%s", nvram_safe_get("datasvrchn"));

	//datastore
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datastore)</script></div>");
	websWrite(wp,
              "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datastore\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
               nvram_match(datastore,  "1") ?"checked=\"checked\"" : "");
  	websWrite(wp,
              "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datastore\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
               nvram_match(datastore,  "0") ?"checked=\"checked\"" : "");
	
	websWrite(wp,"</div>");
	websWrite(wp, "<div class=\"submitFooter\">");
	websWrite(wp, "<script type=\"text/javascript\">");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + sbutton.backup + \"\\\" onclick=\\\"window.location.href='/HJ212_C%s_backup.txt'\\\" />\");\n", nvram_safe_get("datasvrchn"),  nvram_safe_get("datasvrchn"));
	websWrite(wp, "//]]>");
	websWrite(wp, "</script>");
	websWrite(wp, "</div>");
}
#endif
void show_bacnet_table_head(webs_t wp)
{
	websWrite(wp,"<th>object-type</th>");
	websWrite(wp,"<th>object-instance</th>");
	websWrite(wp,"<th>property</th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
}

void show_plc_table_head(webs_t wp, char *devtyp)
{
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.staaddr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datatyp)</script></th>");
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"devtyp:%s", devtyp);
	if(smtgw_nv_match_int(devtyp, PLC_BACNET)) {
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		show_bacnet_table_head(wp);
		return;
	}
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.addrtype)</script></th>");
	if(smtgw_nv_match_int(devtyp, PLC_S7_300_TCP)||smtgw_nv_match_int(devtyp, PLC_S7_300_MPI)
		||smtgw_nv_match_int(devtyp, PLC_S7_1200)) {
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.addridx)</script></th>");
	}
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datanum)</script></th>");
#ifdef HAVE_MQTT_DAZK
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portattribute)</script></th>");
#else
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
#endif
#ifdef HAVE_FF9020230208426O
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold_condition)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></th>");
#endif
#ifdef HAVE_FF62544000359005
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.eqpId)</script></th>");
#endif
#ifdef HAVE_FF3620220217P3WK
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.topic_bind)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.change_type)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.change_value)</script></th>");
#endif
#ifdef HAVE_FF59202101221IBC
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.unit)</script></th>");
#endif
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
}

void show_lsxgbcnet_table_head(webs_t wp, char *devtype)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt(&curpage, &totalpage, "ls_cmd_cnt");

	int colspan = 10;
	colspan = get_table_head_colspan_num();
#if 0
	char *colspan = "9";
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE)|| defined(HAVE_FF2620201009IRML)|| defined(HAVE_FF1620210517M635) \
	||defined(HAVE_FF62535000239393_ROUERT)||defined(HAVE_FF9920230928Z1M9)||defined (HAVE_SMTGW_ITERATION)
	colspan = "10";
#elif HAVE_FF6251100081521B
	colspan = "11";
#elif defined(HAVE_FF6251100081521B)||defined(HAVE_FF722022052403YI)
	colspan = "11";
#endif
#endif
	char plcstr[64]="";
	get_plc_type_str(devtype, plcstr);
	websWrite(wp, "<tr><th colspan=\"%d\">%s(page %d/total %d)</th></tr>", colspan, plcstr, curpage, totalpage);

	websWrite(wp, "<tr>");
	show_table_sn(wp);
#ifdef HAVE_FF6251100081521B
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devname)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sysid)</script></th>");
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.proportion)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.limit)</script></th>");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<th>service</th>");
#elif HAVE_FF625310004168A1_AKS 
	websWrite(wp,"<th>deviceID</th>");
#elif HAVE_FF625310012896D7_LIKONG
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devicecode)</script></th>");
#elif HAVE_FF9920221027C2KV
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#endif
	show_plc_table_head(wp, nvram_safe_get(devtype));
	show_change_checkbox(wp);

	websWrite(wp, "</tr>");
}

void show_lsxgbcnet_rgst_type(webs_t wp, int count, char *datatype, char *chn, char *datp)
{

	websWrite(wp, "<td><select id=\"ls_addrtype%d\"name=", count);
	websWrite(wp, "\"ls_addrtype%d\">\n",count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", datatype);
	websWrite(wp, " selected=\\\"selected\\\"");
	websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", "none");
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}

void show_plc_tcp_addr_head(webs_t wp)
{
	char devtyp[32]="";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));
	if(nvram_match_int(devtyp, PLC_OPC_UA)||nvram_match_int(devtyp, PLC_MITSUBISHI_Q02))
	{
		websWrite(wp, "<tr><th colspan=\"6\"><script type=\"text/javascript\">Capture(smtgw.devmgmt)</script></th></tr>");
	}else if(SIEMENS_show_cpu_type_match(nvram_safe_get(devtyp))) {
#ifdef HAVE_MQTT_ONENET
		if(nvram_match_int(devtyp, PLC_S7_SMT200_TCP)) {
			websWrite(wp, "<tr><th colspan=\"9\"><script type=\"text/javascript\">Capture(smtgw.devmgmt)</script></th></tr>");
		}
		else 
#endif
		websWrite(wp, "<tr><th colspan=\"8\"><script type=\"text/javascript\">Capture(smtgw.devmgmt)</script></th></tr>");
	}
	#ifdef HAVE_FF052023111658JO
	else if(nvram_match_int(devtyp, PLC_SNMP)){
		websWrite(wp, "<tr><th colspan=\"5\">SNMP<script type=\"text/javascript\">Capture(bmenu.statuBusMgr)</script></th></tr>");
	}
	#endif
#ifdef HAVE_FF6620231109EUWD
	else if(nvram_match_int(devtyp, PLC_PQMTC)) {
		websWrite(wp, "<tr><th colspan=\"7\"><script type=\"text/javascript\">Capture(smtgw.devmgmt)</script></th></tr>");
	}
#endif
	else {
		websWrite(wp, "<tr><th colspan=\"5\"><script type=\"text/javascript\">Capture(smtgw.devmgmt)</script></th></tr>");
	}
	websWrite(wp, "<tr>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
#ifdef HAVE_FF6620231109EUWD
		if(nvram_match_int(devtyp, PLC_PQMTC))
		{
			websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.pqmtc_devname)</script></th>");
		}else{
#endif
			websWrite(wp,"<th>PLC ID</th>");
#ifdef HAVE_FF6620231109EUWD
		}
#endif
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devip)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devport)</script></th>");
#ifdef HAVE_FF6620231109EUWD
		if(nvram_match_int(devtyp, PLC_PQMTC))
		{
			websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.pqmtc_sdev_id)</script></th>");
			websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.pqmtc_chn1dev_id)</script></th>");
			websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.pqmtc_chn2dev_id)</script></th>");
		}
#endif
		if(nvram_match_int(devtyp, PLC_OPC_UA)) {
			websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.advsetting)</script></th>");
		}
		else if(SIEMENS_show_cpu_type_match(nvram_safe_get(devtyp))) {
			websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.cputype)</script></th>");
			websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.framecout)</script></th>");
			websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.slotcout)</script></th>");
#ifdef HAVE_MQTT_ONENET
			if(nvram_match_int(devtyp, PLC_S7_SMT200_TCP)) {
				websWrite(wp,"<th>LocalTSAP</th>");
			}
#endif
		}
#ifdef HAVE_FF6620231109EUWD
		if(!nvram_match_int(devtyp, PLC_PQMTC))
#endif
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.delcmd)</script></th>");
		
	websWrite(wp, "</tr>");
}



void ej_show_s7300_cpu_type(webs_t wp, int idx, char *cputype)
{

#ifdef HAVE_MQTT_ONENET
	char devtyp[32]="";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));
	char devtyp_str[10]="";
	strcpy(devtyp_str, nvram_safe_get(devtyp));
	if(smtgw_nv_match_int(devtyp_str, PLC_S7_SMT200_TCP)) {
		websWrite(wp, "<td><input name=\"cputype%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				  idx, cputype);
		return;
	}
#endif

	s_select_t s[]={{NULL, "cputype", "1,2,3","PG,OP,PC", idx,NULL, nvram_value_match_none, cputype},};
	smtgw_show_select_widget(wp, &s[0]);
	
}

void ej_show_plc_tcp_devlist(webs_t wp, int argc, char_t ** argv)
{

#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_show_relay_devlist(wp,  argc, argv);
	return;
#endif
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char cmd_cnt_s[32]="";
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));
	
	sprintf(cmd_cnt_s, "tcpdev_cnt%s", chn);
	char cmd_buf[32]="";
	sprintf(cmd_buf, "tcpdev_list%s", chn);
	char cmdlist[MAXLEN] = "";
	strcpy(cmdlist,nvram_safe_get(cmd_buf));

	char devtyp[32]="";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));
	char devtyp_str[10]="";
	strcpy(devtyp_str, nvram_safe_get(devtyp));

	int realcount = atoi(nvram_safe_get(cmd_cnt_s));

	int delimitercnt = get_delimiter_cnt(cmdlist, ',');
	
	wordlist = cmdlist;
#ifdef HAVE_FF6620231109EUWD
	if(nvram_match_int(devtyp, PLC_PQMTC))
	{
		if(realcount != 1)
		{
			realcount = 1;
			nvram_set(cmd_cnt_s,"1");
		}


	}
#endif
	show_plc_tcp_addr_head(wp);	

	foreach(word, wordlist, next) {
		char *port = word;
		char devaddr[64]="";
		char devip[32]="";
		char devport[32]="";

		char param1[32]="";
		char param2[32]="";
		char param3[32]="";
		char param4[32]="";
#ifdef HAVE_FF6620231109EUWD
		char devname[64]= "";
		char sdev_id[32] = "";
		char chn1dev_id[32] = "";
		char chn2dev_id[32] = "";
		if(delimitercnt >=4 && nvram_match_int(devtyp, PLC_PQMTC))
		{
			strcpy(devname,strsep(&port,","));
			strcpy(devip,strsep(&port,","));
			strcpy(devport,strsep(&port,","));
			strcpy(sdev_id,strsep(&port,","));
			strcpy(chn1dev_id,strsep(&port,","));
			strcpy(chn2dev_id,strsep(&port,","));
		}else{
#endif
			strcpy(devaddr,strsep(&port,","));
			strcpy(devip,strsep(&port,","));
			strcpy(devport,strsep(&port,","));
#ifdef HAVE_FF6620231109EUWD
		}
#endif
		if((delimitercnt>=5)&&(SIEMENS_show_cpu_type_match(devtyp_str))) {
			char *p;
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
			if(p=strsep(&port,",")) strcpy(param1, p);
			if(p=strsep(&port,",")) strcpy(param2, p);
			if(p=strsep(&port,",")) strcpy(param3, p);
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
#ifdef HAVE_MQTT_ONENET
			if(p=strsep(&port,",")) strcpy(param4, p);
#endif
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		}

#ifdef HAVE_FF6620231109EUWD
		if(delimitercnt >=4 && nvram_match_int(devtyp, PLC_PQMTC))
		{
			if(count == 1)break;
			websWrite(wp, "<tr><td>%d</td>\n", count+1);
			websWrite(wp, "<td><input name=\"tcpdev_devname%s\" value=\"%s\" size=\"10\" maxlength=\"15\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, devname);
			websWrite(wp, "<td><input name=\"tcpdev_devip%s\" value=\"%s\" size=\"10\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, devip);
			websWrite(wp, "<td><input name=\"tcpdev_devport%s\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, devport);
			websWrite(wp, "<td><input name=\"tcpdev_sdevid%s\" value=\"%s\" size=\"5\" maxlength=\"10\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, sdev_id);
			websWrite(wp, "<td><input name=\"tcpdev_chn1dev_id%s\" value=\"%s\" size=\"5\" maxlength=\"10\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, chn1dev_id);
			websWrite(wp, "<td><input name=\"tcpdev_chn2dev_id%s\" value=\"%s\" size=\"5\" maxlength=\"10\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, chn2dev_id);
		}else{
#endif

			websWrite(wp, "<tr><td>%d</td>\n", count+1);
			websWrite(wp, "<td><input name=\"tcpdev_devid%d\" value=\"%s\" size=\"6\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				count, devaddr);
			websWrite(wp, "<td><input name=\"tcpdev_devip%d\" value=\"%s\" size=\"10\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				count, devip);
			websWrite(wp, "<td><input name=\"tcpdev_devport%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				count, devport);
#ifdef HAVE_FF6620231109EUWD
		}
#endif
		
		if(nvram_match_int(devtyp, PLC_OPC_UA)) {
#ifdef HAVE_SMTGW_V25
			websWrite(wp,
			  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.advsetting + \"\\\" onclick=\\\"window.location.href='/opc_ua_cli_v25.asp?index=%s'\\\" />\");\n//]]>\n</script></td>\n",
			  devaddr);
#else
			websWrite(wp,
			  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.advsetting + \"\\\" onclick=\\\"window.location.href='/opc_ua_cli.asp?index=%s'\\\" />\");\n//]]>\n</script></td>\n",
			  devaddr);
#endif
		}
		else if(SIEMENS_show_cpu_type_match(devtyp_str)) {
			ej_show_s7300_cpu_type(wp, count, param1);
			websWrite(wp, "<td><input name=\"framecout%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  count, param2);
			websWrite(wp, "<td><input name=\"slotcout%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  count, param3);
#ifdef HAVE_S7_200_TCP
			if(smtgw_nv_match_int(devtyp_str, PLC_S7_SMT200_TCP)) {
				websWrite(wp, "<td><input name=\"localtsap%d\" value=\"%s\" size=\"3\" maxlength=\"5\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  count, param4);
			}
#endif
		}
#ifdef HAVE_FF6620231109EUWD
		if(!nvram_match_int(devtyp, PLC_PQMTC))
#endif
		websWrite(wp,
			  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.delcmd + \"\\\" onclick=\\\"del_plc_tcp_dev_submit(this.form,%d)\\\" />\");\n//]]>\n</script></td></tr>\n",
			  count);
		count++;
	}
	for(i=count;i<realcount;i++) {
#ifdef HAVE_FF6620231109EUWD
		if(nvram_match_int(devtyp, PLC_PQMTC))
		{
			websWrite(wp, "<tr><td>%d</td>\n", count+1);
			websWrite(wp, "<td><input name=\"tcpdev_devname%s\" value=\"%s\" size=\"20\" maxlength=\"34\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, "");
			websWrite(wp, "<td><input name=\"tcpdev_devip%s\" value=\"%s\" size=\"10\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, "");
			websWrite(wp, "<td><input name=\"tcpdev_devport%s\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, "");
			websWrite(wp, "<td><input name=\"tcpdev_sdevid%s\" value=\"%s\" size=\"10\" maxlength=\"26\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, "");
			websWrite(wp, "<td><input name=\"tcpdev_chn1dev_id%s\" value=\"%s\" size=\"10\" maxlength=\"26\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, "");
			websWrite(wp, "<td><input name=\"tcpdev_chn2dev_id%s\" value=\"%s\" size=\"10\" maxlength=\"26\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				chn, "");
		}else{
#endif
		websWrite(wp, "<tr><td>%d</td>\n", i+1);

		websWrite(wp, "<td><input name=\"tcpdev_devid%d\" value=\"%s\" size=\"6\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  i, "");
		websWrite(wp, "<td><input name=\"tcpdev_devip%d\" value=\"%s\" size=\"10\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  i, "");
		websWrite(wp, "<td><input name=\"tcpdev_devport%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  i, "");
#ifdef HAVE_FF6620231109EUWD
		}
#endif
		if(SIEMENS_show_cpu_type_match(devtyp_str)) {
			ej_show_s7300_cpu_type(wp, i, "1");
			websWrite(wp, "<td><input name=\"framecout%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  i, "0");
			if(smtgw_nv_match_int(devtyp_str, PLC_S7_1200)) {
				websWrite(wp, "<td><input name=\"slotcout%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				  i, "0");

			}else {
				websWrite(wp, "<td><input name=\"slotcout%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				  i, "2");
			}

#ifdef HAVE_S7_200_TCP
			if(smtgw_nv_match_int(devtyp_str, PLC_S7_SMT200_TCP)) {
				websWrite(wp, "<td><input name=\"localtsap%d\" value=\"%s\" size=\"3\" maxlength=\"5\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>", i, "");
			}
#endif
		}
		/*if(nvram_match(devtyp, "38")) {
			websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.advsetting + \"\\\" onclick=\\\"window.location.href='/opcadv.asp?index=%s'\\\" />\");\n", devaddr);
		}*/
#ifdef HAVE_FF6620231109EUWD
		if(!nvram_match_int(devtyp, PLC_PQMTC))
#endif
		websWrite(wp,
			  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.delcmd + \"\\\" onclick=\\\"del_plc_tcp_dev_submit(this.form,%d)\\\" />\");\n//]]>\n</script></td></tr>\n",
			  i);
	}	
}


void ej_show_tcpplc_devlist(webs_t wp, int argc, char_t ** argv)
{
	int chn = atoi(nvram_safe_get("chn"));
	char devtyp[32]="";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));

	char aplpro[32]="";
	sprintf(aplpro, "aplpro%s", nvram_safe_get("chn"));

	APP_TRACE("%s:%s, argv[0]:%s", aplpro, nvram_safe_get(aplpro), argv[0]);
	if(!nvram_match(aplpro, argv[0])) return;
	
#ifdef HAVE_FF77300000086E5A_RELAY
	if(nvram_match_int(devtyp, PLC_MDBS_RTU)||nvram_match_int(devtyp, PLC_MDBS_TCP)) {
		;
	}
	else {
		if(chn<6) 
			return;
	}
#else
	if(chn<6) 
		return;
#endif
	websWrite(wp, "<table class=\"table center\" >");
	ej_show_plc_tcp_devlist(wp,  argc,  argv);
	websWrite(wp, "</table>");

	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
#ifdef HAVE_FF6620231109EUWD
	if(!nvram_match_int(devtyp, PLC_PQMTC))
	{
#endif
		websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.adddev + \"\\\" onclick=\\\"add_plc_tcp_dev_submit(this.form)\\\" />\");\n");
#ifdef HAVE_FF6620231109EUWD
	}
#endif

	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.savedata + \"\\\" onclick=\\\"save_plc_tcp_dev_submit(this.form)\\\" />\");\n");
	
	if(nvram_match_int(devtyp, PLC_OPC_UA)) {
		websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.iecpoints + \"\\\" onclick=\\\"opcua_create_data_submit(this.form)\\\" />\");\n");
	
	}

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "<br />\n");
}

void show_tm200_rgst(webs_t wp, int count, char *datatype, int datyp)
{
	int chn = atoi(nvram_safe_get("chn"));

	if((chn>=1)&&(chn<=5)) {
		if(datyp==0||datyp==255) {
			websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
			if (!strcmp(datatype, "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp,
					  ">\" + \"%s\" + \"</option>\");\n", "%QX");

			websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
			if (!strcmp(datatype, "2")) {
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp,
					  ">\" + \"%s\" + \"</option>\");\n", "%IX");

			websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
			if (!strcmp(datatype, "3")) {
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp,
					  ">\" + \"%s\" + \"</option>\");\n", "%MX");

			websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
			if (!strcmp(datatype, "4")) {
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp,
					  ">\" + \"%s\" + \"</option>\");\n", "%MULTI");

			
		}
		if(datyp>0)  {
			websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
			if (!strcmp(datatype, "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp,
					  ">\" + \"%s\" + \"</option>\");\n", "%M");
		}
	}
	else{
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (!strcmp(datatype, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "%M");
	}
	
}

void show_hollysy_rgst(webs_t wp, int count, char *datatype, int datyp)
{
		//18,19,20,21 hollysys

	if(datyp==0||datyp==255) {
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (!strcmp(datatype, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp,
				  ">\" + \"%s\" + \"</option>\");\n", "%QX");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (!strcmp(datatype, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp,
				  ">\" + \"%s\" + \"</option>\");\n", "%IX");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
		if (!strcmp(datatype, "3")) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp,
				  ">\" + \"%s\" + \"</option>\");\n", "%MX");
	}
	
	if(datyp>0) {
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "5");
		if (!strcmp(datatype, "5")) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp,
				  ">\" + \"%s\" + \"</option>\");\n", "%QW");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "6");
		if (!strcmp(datatype, "6")) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp,
				  ">\" + \"%s\" + \"</option>\");\n", "%IW");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "7");
		if (!strcmp(datatype, "7")) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp,
				  ">\" + \"%s\" + \"</option>\");\n", "%MW");

			if(datyp==4||datyp==5||datyp==6) {
			websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "8");
			if (!strcmp(datatype, "8")) {
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp,
					  ">\" + \"%s\" + \"</option>\");\n", "%MD");
	     }
	}
}


void show_tm200_rgst_type(webs_t wp, int count, char *datatype, int typ)
{
	unsigned char devtyp[32]="";

	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"tm200_addrtype%d\" id=\"tm200_addrtype%d\">\n",count, count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));

	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	
	char devtype[12]="";
	strcpy(devtype, nvram_safe_get(devtyp));

	int chn =atoi(nvram_safe_get("chn"));

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", datatype);
	websWrite(wp, " selected=\\\"selected\\\"");
	websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", "none");

	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
	
}


void show_tm200_table_head(webs_t wp, char *devtyp)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt(&curpage, &totalpage, "tm200_cnt");


	int colspan = 9;
	colspan = get_table_head_colspan_num();
#if 0
	char *colspan = "9";
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_COEF_FF62535000873EBE)|| defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9) \
	||defined(HAVE_ROUERT_FF78500000043BF6) || defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG) \
	||defined(HAVE_FF62533000172974)|| defined(HAVE_FF62535000239393_ROUERT)||defined(HAVE_FF3820230308VGNK)||defined (HAVE_SMTGW_ITERATION)
	colspan = "10";
#elif defined(HAVE_FF6251100081521B)||defined(HAVE_FF722022052403YI)
	colspan = "11";
#elif HAVE_FF62536000162198_2
	colspan = "12";
#elif HAVE_FF62544000694C6D
	colspan = "12";
#endif
#endif
	char plcstr[64]="";
	get_plc_type_str(devtyp, plcstr);
	websWrite(wp, "<tr><th colspan=\"%d\">%s(page %d/total %d)</th></tr>", colspan, plcstr, curpage, totalpage);
	websWrite(wp, "<tr>");
		show_table_sn(wp);
#ifdef HAVE_FF6251100081521B
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devname)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sysid)</script></th>");
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.proportion)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.limit)</script></th>");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK) 
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<th>service</th>");
#elif HAVE_FF625310004168A1_AKS 
	websWrite(wp,"<th>deviceID</th>");
#elif HAVE_FF625310012896D7_LIKONG
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devicecode)</script></th>");
#elif HAVE_FF9920221027C2KV
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#endif
		show_plc_table_head(wp, devtyp);
#ifdef HAVE_FF62544000694C6D
		websWrite(wp,"<th>IEDName</th>");
		websWrite(wp,"<th>CKType</th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.advsetting)</script></th>");
#endif
		show_change_checkbox(wp);

		
	websWrite(wp, "</tr>");
}

void show_mbus_table_head(webs_t wp)
{
	char *colspan = "7";
#if defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)
    colspan = "10";
#elif defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_FF9020230208426O)
	colspan = "10";
#elif HAVE_FF6251100081521B
	colspan = "12";
#elif HAVE_FF62536000162198_2
	colspan = "12";
#elif HAVE_FF1620210517M635
    colspan = "11";
#elif defined(HAVE_FF62535000239393_ROUERT) || defined(HAVE_FF625310004168A1_AKS)
    colspan = "11";
#elif defined(HAVE_FF62544000359005) || defined(HAVE_FF3620220217P3WK) || defined(HAVE_FF59202101221IBC)
	colspan = "8";
#endif
	websWrite(wp, "<tr><th colspan=\"%s\">CJT188</th></tr>",colspan);
	websWrite(wp, "<tr>");
	show_table_sn(wp);
#ifdef HAVE_FF6251100081521B
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devname)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sysid)</script></th>");
#elif HAVE_FF62536000162198_2
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.proportion)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.limit)</script></th>");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK) 
    websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<th>service</th>");
#elif HAVE_FF625310004168A1_AKS 
	websWrite(wp,"<th>deviceID</th>");
#endif
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.table_no)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.data_type1)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.instrument_type)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
#ifdef HAVE_FF9020230208426O
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold_condition)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></th>");
#endif
#ifdef HAVE_FF62544000359005
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.eqpId)</script></th>");
#endif
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
#ifdef HAVE_FF59202101221IBC
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.unit)</script></th>");
#endif
#ifdef HAVE_LK
	show_change_checkbox(wp);
#endif
	websWrite(wp, "</tr>");
}


void show_mbus_cmd_list(webs_t wp, int idx)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	unsigned char chn_en[24]="";
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"devtype:%s", nvram_safe_get(devtype));
	if(nvram_match(chn_en, "1")&&(nvram_match(devtype, "41")))
	{
		;
	}
	else
	{
		return;
	}
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char mdbs_cmd[32]="";
	char mdbs_cmd_count[32]="";
	char cmdlist[MAXLEN] = "";
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));

	sprintf(mdbs_cmd, "mbus_cmd%s", chn);
	sprintf(mdbs_cmd_count, "mbus_cnt%s", chn);

	strcpy(cmdlist,nvram_safe_get(mdbs_cmd));
	int realcount = atoi(nvram_safe_get(mdbs_cmd_count));
	wordlist = cmdlist;
	
	show_mbus_table_head(wp);
	int cmd_cnt = 0;
	foreach(word, wordlist, next) 
	{
#ifdef HAVE_FF6251100081521B
		char devname[64]="";
		char sysid[64]="";
#elif HAVE_FF62536000162198_2
		char gwSn[64]="";
		char limit[32]="";
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
        char groupID[32]="";
#elif HAVE_FF62535000239393_ROUERT
		char service_name[64]="";
#elif HAVE_FF625310004168A1_AKS 
		char deviceID[64]="";
#endif
#if defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)
		char devicename[64]="";
#endif
		char lead_num[32]="";
		char datanam[32]="";
		char instrument_type[32]="";
		char devaddr[32]="";
		char vendor_code[32]="";
		char controlcode[32]="";
		char datalength[32]="";
		char rdwr[32]="";
		char portid[DATA_ID_LEN]="";
#ifdef HAVE_FF9020230208426O
		char threshold[64]="";
		char threshold_condition[64]="";
		char eventyp[64]="";
#endif
#ifdef HAVE_FF62544000359005
		char eqpId[128]="";
#endif
#ifdef HAVE_FF59202101221IBC
		char unit[10] = "";
#endif
		char *port = word;
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount))
		{
			count++;
			continue;
		}
#ifdef HAVE_FF6251100081521B
		strcpy(devname, strsep(&port, ","));
		strcpy(sysid, strsep(&port, ","));
#elif HAVE_FF62536000162198_2
		strcpy(gwSn, strsep(&port, ","));
		strcpy(limit, strsep(&port, ","));
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
        strcpy(groupID, strsep(&port, ","));
<<<<<<< HEAD
#elif HAVE_FF62535000239393_ROUERT
=======
#elif HAVE_FF62535000239393_FG100
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
        strcpy(service_name, strsep(&port, ","));
#elif HAVE_FF625310004168A1_AKS
		strcpy(deviceID, strsep(&port, ","));
#endif
		strcpy(devaddr, strsep(&port, ","));
		strcpy(datanam, strsep(&port, ","));
		strcpy(instrument_type, strsep(&port, ","));
		strcpy(rdwr, strsep(&port, ","));
		strcpy(portid, strsep(&port, ","));
#ifdef HAVE_FF9020230208426O
		strcpy(threshold, strsep(&port, ","));
		strcpy(threshold_condition, strsep(&port, ","));
		strcpy(eventyp, strsep(&port, ","));
#endif
#ifdef HAVE_FF62544000359005
		strcpy(eqpId, strsep(&port, ","));
#endif
<<<<<<< HEAD
=======
#ifdef HAVE_FF59202101221IBC
		strcpy(unit, strsep(&port, ","));
#endif
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
#ifdef HAVE_LK
			char enb[32]="";
			strcpy(enb, strsep(&port, ","));
#endif
#if defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)
            strcpy(devicename, strsep(&port, ","));
#endif
<<<<<<< HEAD

	     show_index_by_string(wp, count, "mbus");
#ifdef HAVE_FF6251100081521B
	     websWrite(wp,"<td><input name=\"staname%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, count, devname);
	     websWrite(wp,"<td><input name=\"sysid%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, count, sysid);
#elif HAVE_FF62536000162198_2
		websWrite(wp,"<td><input name=\"gwSn%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, count, gwSn);
		websWrite(wp,"<td><input name=\"limit%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, count, limit);
defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
        websWrite(wp,"<td><input name=\"groupID%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\"	/></td>",idx, count, groupID);
#elif HAVE_FF62535000239393_ROUERT
        websWrite(wp,"<td><input name=\"service_name%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, count, service_name);
#elif HAVE_FF625310004168A1_AKS
		websWrite(wp,"<td><input name=\"deviceID%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, count, deviceID);
#endif
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"12\" maxlength=\"24\"	/></td>",idx, count, devaddr);
		websWrite(wp,"<td><input name=\"datanam%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, count, datanam);
		websWrite(wp,"<td><input name=\"instrument_type%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, count, instrument_type);
		show_rdwr_type(wp, count, rdwr,"188_rdwrtype");
		websWrite(wp,"<td><input name=\"portid%d%d\" value=\"%s\" size=\"12\" maxlength=\"%d\"  onmouseover=\"this.title=this.value\" /></td>",idx, count, portid, DATA_ID_LEN);
#ifdef HAVE_FF9020230208426O
		websWrite(wp,"<td><input name=\"threshold%d%d\" value=\"%s\" size=\"4\" maxlength=\"64\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx,count, threshold);
		show_threshold_condition_type(wp, count, threshold_condition, idx);
		show_event_type(wp, count, eventyp, "eventyp");
#endif
#ifdef HAVE_FF62544000359005
		websWrite(wp,"<td><input name=\"eqpId%d%d\" value=\"%s\" size=\"8\" maxlength=\"128\"	/></td>",idx, count, eqpId);
#endif
#ifdef HAVE_LK
			show_change_report_enb(wp, count, enb, "mbus");
=======

	     show_index_by_string(wp, count, "mbus");
#ifdef HAVE_FF6251100081521B
	     websWrite(wp,"<td><input name=\"staname%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, count, devname);
	     websWrite(wp,"<td><input name=\"sysid%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, count, sysid);
#elif HAVE_FF62536000162198_2
		websWrite(wp,"<td><input name=\"gwSn%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, count, gwSn);
		websWrite(wp,"<td><input name=\"limit%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, count, limit);
defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
        websWrite(wp,"<td><input name=\"groupID%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\"	/></td>",idx, count, groupID);

#elif HAVE_FF62535000239393_FG100
        websWrite(wp,"<td><input name=\"service_name%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, count, service_name);
#elif HAVE_FF625310004168A1_AKS
		websWrite(wp,"<td><input name=\"deviceID%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, count, deviceID);
#endif
		websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"12\" maxlength=\"24\"	/></td>",idx, count, devaddr);
		websWrite(wp,"<td><input name=\"datanam%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, count, datanam);
		websWrite(wp,"<td><input name=\"instrument_type%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, count, instrument_type);
		show_rdwr_type(wp, count, rdwr,"188_rdwrtype");
		websWrite(wp,"<td><input name=\"portid%d%d\" value=\"%s\" size=\"12\" maxlength=\"%d\"  onmouseover=\"this.title=this.value\" /></td>",idx, count, portid, DATA_ID_LEN);
#ifdef HAVE_FF9020230208426O
		websWrite(wp,"<td><input name=\"threshold%d%d\" value=\"%s\" size=\"4\" maxlength=\"64\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx,count, threshold);
		show_threshold_condition_type(wp, count, threshold_condition, idx);
		show_event_type(wp, count, eventyp, "eventyp");
#endif
#ifdef HAVE_FF62544000359005
		websWrite(wp,"<td><input name=\"eqpId%d%d\" value=\"%s\" size=\"8\" maxlength=\"128\"	/></td>",idx, count, eqpId);
#endif
#ifdef HAVE_FF59202101221IBC
		websWrite(wp,"<td><input name=\"unit%d%d\" value=\"%s\" size=\"2\" maxlength=\"10\" /></td>",idx,count, unit);
#endif
#ifdef HAVE_LK
			show_change_report_enb(wp, count, enb, "mbus");
#endif
            #if defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)
            websWrite(wp,"<td><input name=\"devicename%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, count, devicename);
            #endif
			count++;	
		}
		for (i = count; i < realcount; i++)
		{
			cmd_cnt++;
			if(!isdisplay(cmd_cnt, realcount)) 
			{
				continue;
			}
			show_index_by_string(wp, i, "mbus");
#ifdef HAVE_FF6251100081521B
			websWrite(wp,"<td><input name=\"staname%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, i, "");
			websWrite(wp,"<td><input name=\"mbus_sysid%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, i, "");
#elif HAVE_FF62536000162198_2
		    websWrite(wp,"<td><input name=\"gwSn%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, i, "");
		    websWrite(wp,"<td><input name=\"limit%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, i, "");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
            websWrite(wp,"<td><input name=\"groupID%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\"	/></td>",idx, i, "");
#elif HAVE_FF62535000239393_FG100
            websWrite(wp,"<td><input name=\"service_name%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, i, "");
#elif HAVE_FF625310004168A1_AKS
			websWrite(wp,"<td><input name=\"deviceID%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, i, "");
#endif
			websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"12\" maxlength=\"24\"	/></td>",idx, i, "");
			websWrite(wp,"<td><input name=\"datanam%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, i, "");
			websWrite(wp,"<td><input name=\"instrument_type%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, i, "");
			show_rdwr_type(wp, i, "","188_rdwrtype");
			websWrite(wp,"<td><input name=\"portid%d%d\" value=\"%s\" size=\"12\" maxlength=\"%d\"  onblur=\"smtgw_valid_name(this,smtgw.portid,SPACE_NO)\"/></td>",idx, i, "", DATA_ID_LEN);
#ifdef HAVE_FF9020230208426O
			websWrite(wp,"<td><input name=\"threshold%d%d\" value=\"%s\" size=\"4\" maxlength=\"64\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx, i, "");
			show_threshold_condition_type(wp, i, "", idx);
			show_event_type(wp, i, "", "eventyp");
#endif
#ifdef HAVE_FF62544000359005
			websWrite(wp,"<td><input name=\"eqpId%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\"	/></td>",idx, i, "");
#endif
#ifdef HAVE_FF59202101221IBC
			websWrite(wp,"<td><input name=\"unit%d%d\" value=\"%s\" size=\"2\" maxlength=\"10\" /></td>",idx,i, "");
#endif
#ifdef HAVE_LK
			show_change_report_enb(wp, i, "", "mbus");
#endif
            #if defined(HAVE_FF2620201009IRML)||defined(HAVE_FF9920230928Z1M9)
            websWrite(wp,"<td><input name=\"devicename%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\"	/></td>",idx, i, "");
            #endif
		}
}


void ej_show_mbus_cmd_list(webs_t wp, int argc, char_t ** argv)
{
	show_mbus_cmd_list(wp, atoi(nvram_safe_get("chn")));
}

#ifdef HAVE_FF052023111658JO
typedef struct snmp_pa_s {
	char devaddr[32];
	char ro_community[64];
	char rw_community[64];//cnt
	char oid[128];
	char portid[DATA_ID_LEN];
	char change[8];
	char snmp_rw[64];
}snmp_pa_t;

void show_snmp_elm(webs_t wp, int count, char **port, snmp_pa_t *o)
{
	show_index_by_string(wp, count, "snmp");
       websWrite(wp,"<td><input name=\"snmp_staaddr%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",count, o->devaddr);
	websWrite(wp,"<td><input name=\"snmp_oid%d\" value=\"%s\" size=\"20\" maxlength=\"64\"  /></td>",count, o->oid);
	websWrite(wp,"<td><input name=\"snmp_ro_unity%d\" value=\"%s\" size=\"5\" maxlength=\"64\"  /></td>",count, o->ro_community);
	websWrite(wp,"<td><input name=\"snmp_rw%d\" value=\"%s\" size=\"5\" maxlength=\"64\"  /></td>",count, o->snmp_rw);
	websWrite(wp,"<td><input name=\"snmp_rw_unity%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",count, o->rw_community);
	websWrite(wp,"<td><input name=\"snmp_portid%d\" value=\"%s\" size=\"16\" maxlength=\"256\"  onmouseover=\"this.title=this.value\" /></td>",count, o->portid);
	//show_comm_cust_elm(wp, count, "snmp", port, port?1:0, (void *)o);
}

void show_snmp_table_head(webs_t wp)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt(&curpage, &totalpage, "snmp_cnt");

	char *colspan = "9";

	websWrite(wp, "<tr><th colspan=\"%s\">SNMP(page %d/total %d)</th></tr>", colspan, curpage, totalpage);
	
	websWrite(wp, "<tr>");
	show_table_sn(wp);
	websWrite(wp,"<th>PLC ID</th>");
       websWrite(wp,"<th>OID</th>");
	websWrite(wp,"<th>RO Community</th>");
	websWrite(wp,"<th>RW Community</th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.cnt)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
	//show_change_checkbox(wp);
		
	websWrite(wp, "</tr>");
}

void show_snmp_cmd_list(webs_t wp)
{
	unsigned char devtype[32]="";
	unsigned char chn_en[24]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	if(nvram_match(chn_en, "1")&&(nvram_match_int(devtype, PLC_SNMP))) {
		//63 snmp
	}else {
		return;
	}
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char cmd_cnt_s[32]="";
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));
	
	sprintf(cmd_cnt_s, "snmp_cnt%s", chn);
	char cmd_buf[32]="";
	sprintf(cmd_buf, "snmp_cmd%s", chn);
	char cmdlist[MAXLEN*5] = "";
	strcpy(cmdlist,nvram_safe_get(cmd_buf));

	int realcount = atoi(nvram_safe_get(cmd_cnt_s));
	
	wordlist = cmdlist;

	snmp_pa_t opc_pa;
	snmp_pa_t *o;
	
	show_snmp_table_head(wp);
	int cmd_cnt = 0;
	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		memset(&opc_pa, 0, sizeof(opc_pa));
		o = &opc_pa;

		strcpy(o->devaddr, strsep(&port, ","));
       	strcpy(o->oid, strsep(&port, ","));
		strcpy(o->ro_community, strsep(&port, ","));
		strcpy(o->rw_community, strsep(&port, ","));
		strcpy(o->portid, strsep(&port, ","));
		char *pSnmpRw = strsep(&port, ",");
		if(pSnmpRw != NULL)	strcpy(o->snmp_rw, pSnmpRw);
		show_snmp_elm(wp, count, &port, o);

		count++;
	}

	for (i = count; i < realcount; i++){
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			continue;
		}
		memset(&opc_pa, 0, sizeof(opc_pa));
		o = &opc_pa;
		show_snmp_elm(wp, i,NULL, o);
	}
}

void ej_show_snmp_tcp_devlist(webs_t wp, int argc, char_t ** argv)
{
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char cmd_cnt_s[32]="";
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));
	
	sprintf(cmd_cnt_s, "tcpdev_cnt%s", chn);
	char cmd_buf[32]="";
	sprintf(cmd_buf, "tcpdev_list%s", chn);
	char cmdlist[MAXLEN] = "";
	strcpy(cmdlist,nvram_safe_get(cmd_buf));

	char devtyp[32]="";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));
	char devtyp_str[10]="";
	strcpy(devtyp_str, nvram_safe_get(devtyp));

	int realcount = atoi(nvram_safe_get(cmd_cnt_s));

	int delimitercnt = get_delimiter_cnt(cmdlist, ',');
	
	wordlist = cmdlist;

	show_plc_tcp_addr_head(wp);	

	foreach(word, wordlist, next) {
		char *port = word;
		char devaddr[64]="";
		char devip[32]="";
		char devport[32]="";

		char param1[32]="";
		char param2[32]="";
		char param3[32]="";
		char param4[32]="";
			
		strcpy(devaddr,strsep(&port,","));
		strcpy(devip,strsep(&port,","));
		strcpy(devport,strsep(&port,","));
		if((delimitercnt>=5)&&(SIEMENS_show_cpu_type_match(devtyp_str))) {
			char *p;
			APP_TRACE("[%s](%d)", __func__, __LINE__);
			if(p=strsep(&port,",")) strcpy(param1, p);
			if(p=strsep(&port,",")) strcpy(param2, p);
			if(p=strsep(&port,",")) strcpy(param3, p);
			APP_TRACE("[%s](%d)", __func__, __LINE__);
		}

		websWrite(wp, "<tr><td>%d</td>\n", count+1);
		websWrite(wp, "<td><input name=\"tcpdev_devid%d\" value=\"%s\" size=\"6\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  count, devaddr);
		websWrite(wp, "<td><input name=\"tcpdev_devip%d\" value=\"%s\" size=\"10\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  count, devip);
		websWrite(wp, "<td><input name=\"tcpdev_devport%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  count, devport);
		if(nvram_match_int(devtyp, PLC_OPC_UA)) {
#ifdef HAVE_SMTGW_V25
			websWrite(wp,
			  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.advsetting + \"\\\" onclick=\\\"window.location.href='/opc_ua_cli_v25.asp?index=%s'\\\" />\");\n//]]>\n</script></td>\n",
			  devaddr);
#else
			websWrite(wp,
			  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.advsetting + \"\\\" onclick=\\\"window.location.href='/opc_ua_cli.asp?index=%s'\\\" />\");\n//]]>\n</script></td>\n",
			  devaddr);
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
#endif
		}
		else if(SIEMENS_show_cpu_type_match(devtyp_str)) {
			ej_show_s7300_cpu_type(wp, count, param1);
			websWrite(wp, "<td><input name=\"framecout%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  count, param2);
			websWrite(wp, "<td><input name=\"slotcout%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  count, param3);
#ifdef HAVE_S7_200_TCP
			if(smtgw_nv_match_int(devtyp_str, PLC_S7_SMT200_TCP)) {
				websWrite(wp, "<td><input name=\"localtsap%d\" value=\"%s\" size=\"3\" maxlength=\"5\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  count, param4);
			}
<<<<<<< HEAD
			show_index_by_string(wp, i, "mbus");
#ifdef HAVE_FF6251100081521B
			websWrite(wp,"<td><input name=\"staname%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, i, "");
			websWrite(wp,"<td><input name=\"mbus_sysid%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, i, "");
#elif HAVE_FF62536000162198_2
		    websWrite(wp,"<td><input name=\"gwSn%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, i, "");
		    websWrite(wp,"<td><input name=\"limit%d%d\" value=\"%s\" size=\"8\" maxlength=\"32\"	/></td>",idx, i, "");
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF3620220217P3WK)
            websWrite(wp,"<td><input name=\"groupID%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\"	/></td>",idx, i, "");
#elif HAVE_FF62535000239393_ROUERT
            websWrite(wp,"<td><input name=\"service_name%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, i, "");
#elif HAVE_FF625310004168A1_AKS
			websWrite(wp,"<td><input name=\"deviceID%d%d\" value=\"%s\" size=\"8\" maxlength=\"64\"	/></td>",idx, i, "");
#endif
			websWrite(wp,"<td><input name=\"devaddr%d%d\" value=\"%s\" size=\"12\" maxlength=\"24\"	/></td>",idx, i, "");
			websWrite(wp,"<td><input name=\"datanam%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, i, "");
			websWrite(wp,"<td><input name=\"instrument_type%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"	/></td>",idx, i, "");
			show_rdwr_type(wp, i, "","188_rdwrtype");
			websWrite(wp,"<td><input name=\"portid%d%d\" value=\"%s\" size=\"12\" maxlength=\"%d\"  onblur=\"smtgw_valid_name(this,smtgw.portid,SPACE_NO)\"/></td>",idx, i, "", DATA_ID_LEN);
#ifdef HAVE_FF9020230208426O
			websWrite(wp,"<td><input name=\"threshold%d%d\" value=\"%s\" size=\"4\" maxlength=\"64\"  onblur=\"smtgw_is_number(this,'')\" /></td>",idx, i, "");
			show_threshold_condition_type(wp, i, "", idx);
			show_event_type(wp, i, "", "eventyp");
#endif
#ifdef HAVE_FF62544000359005
			websWrite(wp,"<td><input name=\"eqpId%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\"	/></td>",idx, i, "");
=======
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
#endif
		}
		websWrite(wp,
			  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.delcmd + \"\\\" onclick=\\\"del_plc_tcp_dev_submit(this.form,%d)\\\" />\");\n//]]>\n</script></td></tr>\n",
			  count);
		count++;
	}
	for(i=count;i<realcount;i++) {
		websWrite(wp, "<tr><td>%d</td>\n", i+1);

		websWrite(wp, "<td><input name=\"tcpdev_devid%d\" value=\"%s\" size=\"6\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  i, "");
		websWrite(wp, "<td><input name=\"tcpdev_devip%d\" value=\"%s\" size=\"10\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  i, "");
		websWrite(wp, "<td><input name=\"tcpdev_devport%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  i, "");
		if(SIEMENS_show_cpu_type_match(devtyp_str)) {
			ej_show_s7300_cpu_type(wp, i, "1");
			websWrite(wp, "<td><input name=\"framecout%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
			  i, "0");
			if(smtgw_nv_match_int(devtyp_str, PLC_S7_1200)) {
				websWrite(wp, "<td><input name=\"slotcout%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				  i, "0");

			}else {
				websWrite(wp, "<td><input name=\"slotcout%d\" value=\"%s\" size=\"3\" maxlength=\"4\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>",
				  i, "2");
			}

#ifdef HAVE_S7_200_TCP
			if(smtgw_nv_match_int(devtyp_str, PLC_S7_SMT200_TCP)) {
				websWrite(wp, "<td><input name=\"localtsap%d\" value=\"%s\" size=\"3\" maxlength=\"5\" onblur=\"valid_name(this,smtgw.devaddr,SPACE_NO)\" /></td>", i, "");
			}
#endif
		}

		websWrite(wp,
			  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.delcmd + \"\\\" onclick=\\\"del_plc_tcp_dev_submit(this.form,%d)\\\" />\");\n//]]>\n</script></td></tr>\n",
			  i);
	}	
}
void ej_show_snmpplc_devlist(webs_t wp, int argc, char_t ** argv)
{
	int chn = atoi(nvram_safe_get("chn"));
	char devtyp[32]="";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));

	char aplpro[32]="";
	sprintf(aplpro, "aplpro%s", nvram_safe_get("chn"));

	APP_TRACE("%s:%s, argv[0]:%s", aplpro, nvram_safe_get(aplpro), argv[0]);
	if(!nvram_match(aplpro, argv[0])) return;
	
	if(chn<6) 
		return;

	websWrite(wp, "<table class=\"table center\" >");
	ej_show_snmp_tcp_devlist(wp,  argc,  argv);
	websWrite(wp, "</table>");

	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.adddev + \"\\\" onclick=\\\"add_plc_tcp_dev_submit(this.form)\\\" />\");\n");
	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.savedata + \"\\\" onclick=\\\"save_plc_tcp_dev_submit(this.form)\\\" />\");\n");
	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.savedata + \"\\\" onclick=\\\"save_plc_tcp_dev_submit(this.form)\\\" />\");\n");

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "<br />\n");
}
#endif

#ifdef HAVE_IEC1012104
int show_1012104_trans()
{
	char aplpro[32]="";
	unsigned char devtype[32]="";
	sprintf(aplpro, "aplpro%s", nvram_safe_get("chn"));
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	if(nvram_match(aplpro, "1")&&nvram_match_int(devtype, PLC_IEC_101_MASTER)) {
		return 1;
	}
	return 0;
}
#endif

typedef struct plc_param_s {
#ifdef HAVE_FF6251100081521B
	char devname[64];
	char sysid[64];
#elif HAVE_FF62536000162198_2
	char gwSn[64];
	char limit[32];
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
    char groupID[32];
#elif HAVE_FF62535000239393_ROUERT
		char service_name[64];
#elif HAVE_FF625310004168A1_AKS
	char deviceID[64];
#endif
#ifdef HAVE_FF59202101221IBC
	char unit[10];
#endif
#ifdef HAVE_FF3620220217P3WK
	char bind_topic[10];
	char change_type[5];
	char change_value[10];
#endif
	char devaddr[48];
	char startaddr[48];
	char addrtype[48];
	char addridx[48];
	char datatype[48];
	char rdwr[48];
	char portid[DATA_ID_LEN*2];
	char datanum[48];
#ifdef HAVE_FF9020230208426O
	char threshold[64];
	char threshold_condition[64];
	char eventyp[32];
#endif
#ifdef HAVE_FF3620220217P3WK
	char threshold[64];
	char threshold_condition[64];
	char reporttopic[128];
#endif
#ifdef HAVE_FF62544000359005
	char eqpId[128];
#endif
}
plc_param_t;

void show_plc_elm_param(webs_t wp, int count, char *devtype, char *chn, char **port, plc_param_t *pa)
{
	int SIEMENS=0, SIEMENS_PPI=0, MITSUBSHI=0, LS_XGB_CNET=0;
	unsigned char devtype_val[32]="";
	strcpy(devtype_val, nvram_safe_get(devtype));

	if(SIEMENS_PLC_Type_Match(devtype_val)) {
		SIEMENS = 1;
	}
	else if(MITSUBSHI_PLC_Type_Match(devtype_val)) {
		MITSUBSHI =1;
	}
	else if(SIEMENS_PLC_S7200_PPI_Match(devtype_val)) {
		SIEMENS_PPI =1;
	}
	else if(LS_XGB_CNET_plc_match(devtype_val)) {
		LS_XGB_CNET = 1;
	}
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"pa->datanum:%s", pa->datanum);
	show_index_by_string(wp, count, "plc");
#ifdef HAVE_FF6251100081521B
	websWrite(wp,"<td><input name=\"plc_staname%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",count, pa->devname);
	websWrite(wp,"<td><input name=\"plc_sysid%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",count, pa->sysid);
#elif HAVE_FF62536000162198_2
		websWrite(wp,"<td><input name=\"plc_gwSn%d\" value=\"%s\" size=\"8\" maxlength=\"64\"  /></td>",count, pa->gwSn);
		websWrite(wp,"<td><input name=\"plc_limit%d\" value=\"%s\" size=\"8\" maxlength=\"32\"  /></td>",count, pa->limit);
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF9920221027C2KV)|| defined(HAVE_FF3620220217P3WK)
        websWrite(wp,"<td><input name=\"plc_groupID%d\" value=\"%s\" size=\"8\" maxlength=\"24\"  /></td>",count, pa->groupID);
#elif defined(HAVE_FF62535000239393_ROUERT)
        websWrite(wp,"<td><input name=\"plc_service_name%d\" value=\"%s\" size=\"8\" maxlength=\"64\"  /></td>",count, pa->service_name);
#elif HAVE_FF625310004168A1_AKS
		websWrite(wp,"<td><input name=\"plc_deviceID%d\" value=\"%s\" size=\"8\" maxlength=\"64\"  /></td>",count, pa->deviceID);
#endif
		websWrite(wp,"<td><input name=\"plc_staaddr%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",count, pa->devaddr);

		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"pa->datanum:%s", pa->datanum);
		 show_s7_data_type( wp, count, pa->datatype, "plc_datatype", pa->addrtype);
		//websWrite(wp,"<td><input name=\"tm200_addrtype%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",count, "%M");

		if(SIEMENS) {
			show_SIEMENS_rgst_type(wp, nvram_safe_get(devtype), count,  pa->addrtype, pa->datatype);
			show_SIEMENS_addridx(wp, devtype, pa->addrtype, count, pa->addridx);
		}else if(SIEMENS_PPI) {
			show_s7_200_rgst_type(wp, count, pa->addrtype);
		}
		else if(MITSUBSHI) {
			show_fx1s_rgst_type(wp, count, pa->addrtype, pa->datatype);
		}else if(LS_XGB_CNET) {
			show_lsxgbcnet_rgst_type(wp, count, pa->addrtype, chn,pa->datatype);
		}
		else if(atoi(devtype_val)==PLC_BACNET||rockwell_plctype_match(devtype_val)) {
			websWrite(wp,"<td><input name=\"tm200_addrtype%d\" value=\"%s\" size=\"8\" maxlength=\"%d\"  onmouseover=\"this.title=this.value\" /></td>",count, pa->addrtype, 12);
		}
		else {
			show_tm200_rgst_type( wp, count, pa->addrtype, atoi(pa->datatype));
		}
 
		websWrite(wp,"<td><input name=\"plc_addr%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_hexval(this)\" /></td>",count, pa->startaddr);

		if(atoi(devtype_val)==PLC_BACNET) {
			websWrite(wp,"<td><input name=\"plc_datanum%d\" value=\"%s\" size=\"8\" maxlength=\"%d\"  onmouseover=\"this.title=this.value\" /></td>",count, pa->datanum, 12);
			show_rdwr_type(wp, count, pa->rdwr,"plc_rdwrtype");
		}
		else {
			show_rdwr_type(wp, count, pa->rdwr,"plc_rdwrtype");
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"pa->datanum:%s", pa->datanum);
			websWrite(wp,"<td><input name=\"plc_datanum%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,' ')\" /></td>",count, pa->datanum);
		}

		
		
		char portid_tmp[DATA_ID_LEN]="";
		opc_ua_have_special_char_back(pa->portid, portid_tmp);
		
		websWrite(wp,"<td><input name=\"plc_portid%d\" value=\"%s\" size=\"8\" maxlength=\"%d\"  onmouseover=\"this.title=this.value\" /></td>",count, portid_tmp, DATA_ID_LEN);
#ifdef	HAVE_FF9020230208426O
		websWrite(wp,"<td><input name=\"threshold%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",count, pa->threshold);
		show_threshold_condition_type(wp, count, pa->threshold_condition, 0);
		show_event_type(wp, count, pa->eventyp,"plc_eventyp");
#endif	 
#ifdef HAVE_FF62544000359005
		websWrite(wp,"<td><input name=\"eqpId%d\" value=\"%s\" size=\"8\" maxlength=\"24\"  /></td>",count, pa->eqpId);
#endif
#ifdef HAVE_FF59202101221IBC
		websWrite(wp,"<td><input name=\"unit%d\" value=\"%s\" size=\"2\" maxlength=\"10\" onmouseover=\"this.title=this.value\"/></td>",count,pa->unit);
#endif	
#ifdef HAVE_FF62544000694C6D
		char IEDName[64]="";
		if(!port) {
			strcpy(IEDName, strsep(&(*port), ","));
		}
		websWrite(wp,"<td><input name=\"plcIEDName%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"smtgw_valid_name(this,'IEDName',SPACE_NO)\" /></td>",atoi(nvram_safe_get("chn")), count, IEDName);

		char CKType[64]="";
		if(!port) {
			strcpy(CKType, strsep(&(*port), ","));
		}
		websWrite(wp,"<td><input name=\"plcCKType%d%d\" value=\"%s\" size=\"8\" maxlength=\"24\" onblur=\"smtgw_valid_name(this,'CKType',SPACE_NO)\" /></td>",atoi(nvram_safe_get("chn")), count, CKType);
		websWrite(wp,
			  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.iecpoints + \"\\\" onclick=\\\"window.location.href='/mdbus_iecpoints.asp?index=%s'\\\" />\");\n//]]>\n</script></td>\n",
			  pa->portid);
#endif
#ifdef HAVE_FF3620220217P3WK
		show_bind_topic(0, wp,count,pa->bind_topic,atoi(nvram_safe_get("chn")));
		show_change_type(0,wp,count,pa->change_type,atoi(nvram_safe_get("chn")));
		websWrite(wp,"<td><input name=\"change_value%d%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",atoi(nvram_safe_get("chn")),count, pa->change_value);
#endif
		show_comm_cust_elm(wp, count, "plc", port, port?1:0, (void *)pa);
		 
}

void ej_show_plc_cmd_list(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_FF62564000194A7B
	FF62564000194A7B_Show_Plc_Cmd_List(wp,  argc, argv);
	return;
#endif
	unsigned char devtype[32]="";
	unsigned char devtype_val[32]="";
	unsigned char chn_en[24]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"devtyp:%s", nvram_safe_get(devtype));
	if(!nvram_match(chn_en, "1")) return;

	strcpy(devtype_val, nvram_safe_get(devtype));
	if(misc_plc_match(devtype_val)) {
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		if(nvram_match_int(devtype, PLC_OPC_UA)) {
			show_opcua_cmd_list(wp);
			return;
		}
		#ifdef HAVE_FF052023111658JO
		else if(nvram_match_int(devtype, PLC_SNMP)) {
			APP_TRACE("[%s](%d)", __func__, __LINE__);
			show_snmp_cmd_list(wp);
			APP_TRACE("[%s](%d)", __func__, __LINE__);
			return;
		}
		#endif
	}
	else {
		if(!(SIEMENS_PLC_Type_Match(devtype_val)||MITSUBSHI_PLC_Type_Match(devtype_val)||LS_XGB_CNET_plc_match(devtype_val)||SIEMENS_PLC_S7200_PPI_Match(devtype_val)))
		return;
	}
 
	int i,count = 0, SIEMENS=0, SIEMENS_PPI=0, MITSUBSHI=0, LS_XGB_CNET=0;
	char word[512]="";
	char *next, *wordlist;
	char cmd_cnt_s[32]="";
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));
	char cmd_buf[32]="";
	char cmdlist[MAXLEN] = "";
	int delimiter_cnt = 7;

	if(SIEMENS_PLC_Type_Match(devtype_val)) {
		sprintf(cmd_cnt_s, "s7_300_cmd_cnt%s", chn);
		sprintf(cmd_buf, "s7_300_cmd%s", chn);
		show_s7_300_table_head(wp);
		SIEMENS = 1;
		delimiter_cnt = 8;
	}
	else if(MITSUBSHI_PLC_Type_Match(devtype_val)) {
		sprintf(cmd_cnt_s, "fx1s_cmd_cnt%s", chn);
		sprintf(cmd_buf, "fx1s_cmd%s", chn);
		show_fx1s_table_head(wp, devtype);
		MITSUBSHI =1;
	}
	else if(SIEMENS_PLC_S7200_PPI_Match(devtype_val)) {
		sprintf(cmd_cnt_s, "s7_200_cmd_cnt%s", chn);
		sprintf(cmd_buf, "s7_200_cmd%s", chn);
		show_s7_200_table_head(wp, nvram_safe_get(devtype));
		SIEMENS_PPI =1;
	}
	else if(LS_XGB_CNET_plc_match(devtype_val)) {
		sprintf(cmd_cnt_s, "ls_cmd_cnt%s", chn);
		sprintf(cmd_buf, "ls_cmd%s", chn);
		show_lsxgbcnet_table_head(wp, nvram_safe_get(devtype));
		LS_XGB_CNET = 1;
	}
	else {
		sprintf(cmd_cnt_s, "tm200_cnt%s", chn);
		sprintf(cmd_buf, "tm200_cmd%s", chn);
		show_tm200_table_head(wp, nvram_safe_get(devtype));
	}

	data_get(cmd_buf, cmdlist, sizeof(cmdlist));
	int realcount = atoi(nvram_safe_get(cmd_cnt_s));
	wordlist = cmdlist;
	int cmd_cnt = 0;

	plc_param_t plc_pa, *pa;
	memset(&plc_pa, 0, sizeof(plc_pa));
	pa=&plc_pa;

	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"word:%s", word);
		int delimitercnt = get_delimiter_cnt(word, ',');
		
		memset(&plc_pa, 0, sizeof(plc_pa));
		pa=&plc_pa;

 		if(delimitercnt>=delimiter_cnt) {
#ifdef HAVE_FF6251100081521B
			strcpy(pa->devname, strsep(&port, ","));
			strcpy(pa->sysid, strsep(&port, ","));
#elif HAVE_FF62536000162198_2
			strcpy(pa->gwSn, strsep(&port, ","));
			strcpy(pa->limit, strsep(&port, ","));
#elif defined(HAVE_FF1620210517M635)||defined(HAVE_FF625310012896D7_LIKONG)||defined(HAVE_FF9920221027C2KV)|| defined(HAVE_FF3620220217P3WK)
	        strcpy(pa->groupID, strsep(&port, ","));
#elif HAVE_FF62535000239393_ROUERT
			strcpy(pa->service_name, strsep(&port, ","));
#elif HAVE_FF625310004168A1_AKS
			strcpy(pa->deviceID, strsep(&port, ","));
#endif
			strcpy(pa->devaddr, strsep(&port, ","));
			strcpy(pa->datatype, strsep(&port, ","));
			strcpy(pa->addrtype, strsep(&port, ","));
			if(SIEMENS) {
				strcpy(pa->addridx, strsep(&port, ","));
			}
			strcpy(pa->startaddr, strsep(&port, ","));
			strcpy(pa->rdwr, strsep(&port, ","));
			strcpy(pa->datanum, strsep(&port, ","));
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"pa->datanum:%s", pa->datanum);
			strcpy(pa->portid, strsep(&port, ","));
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"pa->portid:%s", pa->portid);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"=============");
#ifdef	HAVE_FF9020230208426O
			strcpy(pa->threshold, strsep(&port, ","));
			strcpy(pa->threshold_condition, strsep(&port, ","));
			strcpy(pa->eventyp, strsep(&port, ","));
#endif
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"=============");
#ifdef HAVE_FF62544000359005
			strcpy(pa->eqpId, strsep(&port, ","));
#endif
#ifdef HAVE_FF3620220217P3WK
			strcpy(pa->bind_topic, strsep(&port, ","));
			strcpy(pa->change_type, strsep(&port, ","));
			strcpy(pa->change_value, strsep(&port, ","));
#endif
#ifdef HAVE_FF59202101221IBC
			strcpy(pa->unit, strsep(&port, ","));
#endif
 		}

 		show_plc_elm_param(wp, count, devtype, chn, &port, pa);
		count++;
		
	}

	for (i = count; i < realcount; i++){
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			continue;
		}
 		memset(&plc_pa, 0, sizeof(plc_pa));
		show_plc_elm_param(wp, i, devtype, chn, NULL, pa); 
	}
	
}

void ej_show_comm_plc_data_type(webs_t wp, int argc, char_t ** argv)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	websWrite(wp, "<fieldset>");
	websWrite(wp, "<legend><script type=\"text/javascript\">Capture(smtgw.datatyp)</script></legend>");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.datatyp)</script></div>");
	if(dlt645_plctype_match(nvram_safe_get(devtype)))
	{
		show_dtl645_datafmt(wp, 0, "");
	}
	else
	{
#ifdef HAVE_FF77300000086E5A_RELAY
		FF77300000086E5A_show_data_type(wp, 0,0, "");
#else
		show_data_type(1,wp, 0, "", 0);
#endif
	}
	websWrite(wp, "</div>");
	websWrite(wp, "</fieldset>");
	
}

void ej_show_trns_proto_cfg(webs_t wp, int argc, char_t ** argv)
{
	char trnsprosel[64]="";
#ifdef HAVE_SMTGW_V25
	sprintf(trnsprosel, "trnsprosel%s", nvram_safe_get("datasvrchn"));
#else
	sprintf(trnsprosel, "trnsprosel");
#endif
#ifdef HAVE_FF62581000173740
	nvram_set(trnsprosel, "2");
#endif
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.trnspro)</script></div>");
	websWrite(wp, "<select name=");
	websWrite(wp, "\"trnsprosel\" onchange=\"trns_proto_cfg_change(this.form.trnsprosel.selectedIndex, this.form)\" >\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	
#if !defined(HAVE_FF62581000173740)
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(trnsprosel, "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + smtgw.trns + \"</option>\");\n");
#endif
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(trnsprosel, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + smtgw.acqmode + \"</option>\");\n");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</div>");
}


void ej_show_trns_proto_subcfg(webs_t wp, int argc, char_t ** argv)
{
	char trnsprosel[48]="";
	sprintf(trnsprosel, "trnsprosel%s", nvram_safe_get("datasvrchn"));
	if (nvram_match(trnsprosel, "1")) return;
	char trnsprosubsel[64]="";
#ifdef HAVE_SMTGW_V25
	sprintf(trnsprosubsel, "trnsprosubsel%s", nvram_safe_get("datasvrchn"));
#else
	sprintf(trnsprosubsel, "trnsprosubsel");
#endif
#ifdef HAVE_FF62581000173740
	nvram_set(trnsprosubsel, "2");
#endif
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.aplproto)</script></div>");
	websWrite(wp, "<select name=");
	websWrite(wp, "\"trnsprosubsel\" onchange=\"trns_proto_subcfg_change(this.form.trnsprosubsel.selectedIndex, this.form)\" >\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

#if defined(HAVE_FF62544000694C6D) || defined(HAVE_FF1220210311EDSU) || defined(HAVE_FF62500000003199_HTTP) || defined(HAVE_FF3720200314Q0LX) || defined(HAVE_FF625110011401C5_HTTP) \
	|| defined(HAVE_FF3720200421ESEJ) || defined(HAVE_FF70202304116500) || defined(HAVE_FF625310015053EB) || defined(HAVE_FF6253300015819B_HTTP) || defined(HAVE_FF59202101221IBC)
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(trnsprosubsel, "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,">\" + \"HTTP\" + \"</option>\");\n");
#endif

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(trnsprosubsel, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"MQTT\" + \"</option>\");\n");
#ifndef HAVE_FF62581000173740
#ifndef HAVE_FF625610001202D2_FNR200
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(trnsprosubsel, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + cloud_app.titl + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (nvram_match(trnsprosubsel, "4")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + smtgw.prosw + \"</option>\");\n");
/*
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "5");
	if (nvram_match("trnsprosubsel", "5")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"WebSocket\" + \"</option>\");\n");*/
#endif
#endif
#ifdef HAVE_RESTFUL
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "6");
	if (nvram_match(trnsprosubsel, "6"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,">\" + \"RESTFUL\" + \"</option>\");\n");
#endif
#if defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "7");
	if (nvram_match(trnsprosubsel, "7"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,">\" + \"HTTP SERVER\" + \"</option>\");\n");
#endif
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</div>");
}


void ej_show_plc_sta_addr(webs_t wp, int argc, char_t ** argv)
{
#ifdef  HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_show_relay_batch(wp, argc, argv);
	return;
#endif
	websWrite(wp, "<fieldset>");
	websWrite(wp, "<legend><script type=\"text/javascript\">Capture(smtgw.staaddr)</script></legend>");
	s_input_t ipt[]={
		{"smtgw.staaddr","staaddr", 12, 40, nvram_safe_get,-1},
		{"smtgw.increment","staaddr_inc", 12, 40, nvram_safe_get,-1},
	};
	smtgw_show_input_widget(wp, &ipt[0]);
	smtgw_show_input_widget(wp, &ipt[1]);
	websWrite(wp, "</fieldset>");
}

void ej_show_comm_addrtype(webs_t wp, int argc, char_t ** argv)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	
	//int devtyp = atoi(nvram_safe_get(devtype));
	unsigned char devtype_val[32]="";
	strcpy(devtype_val, nvram_safe_get(devtype));
		
	websWrite(wp, "<fieldset>");

	if(modbus_plc_type_match(devtype_val)) {
		websWrite(wp, "<legend><script type=\"text/javascript\">Capture(smtgw.func)</script></legend>");
	}
	else {
		websWrite(wp, "<legend><script type=\"text/javascript\">Capture(smtgw.addrtype)</script></legend>");
	}

	websWrite(wp, "<div class=\"setting\">");
	if(modbus_plc_type_match(devtype_val)) {
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.func)</script></div>");
	}
	else {
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.addrtype)</script></div>");
	}
	if(modbus_plc_type_match(devtype_val))
	{
		websWrite(wp, "<td><select name=");
		websWrite(wp, "\"mdbs_func\" id=\"mdbs_func\">\n");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		
		websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
		websWrite(wp,">\" + \"1\" + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
		websWrite(wp,">\" + \"2\" + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"3\\\"");
		websWrite(wp,">\" + \"3\" + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"4\\\"");
		websWrite(wp,">\" + \"4\" + \"</option>\");\n");
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");
		websWrite(wp, "</td>");
	}
	else if(nvram_match_int(devtype, PLC_S7_200_PPI))
	{
		show_s7_200_rgst_type(wp, 0, "");
	}
	else if(nvram_match_int(devtype, PLC_S7_300_MPI)||nvram_match_int(devtype, PLC_S7_300_TCP))
	{
		show_s7_300_rgst_type( wp, 0, "", "0");
	}
	else if(MITSUBSHI_PLC_Type_Match(devtype_val))
	{
		show_fx1s_rgst_type( wp, 0, "","0");
	}
	else if(dlt645_plctype_match(devtype_val))
	{
		websWrite(wp, "<div class= \"setting\">");
		//websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.data_type1)</script></div>");
		websWrite(wp,"<input name=\"dlt645_datyp\" value=\"%s\" size=\"8\" maxlength=\"24\"  />(<script type=\"text/javascript\">Capture(smtgw.data_type1)</script>)", "");
		websWrite(wp, "</div>");
	}
	else if(nvram_match_int(devtype, PLC_S7_SMT200_TCP)||nvram_match_int(devtype, PLC_S7_SMT200)||nvram_match_int(devtype, PLC_PROFINET))
	{
		show_s7_smt200_rgst_type(wp, 0, "","0");
	}
	else if(nvram_match_int(devtype, PLC_S7_1200))
	{
		show_s7_1200_rgst_type(wp, 0, "","0");
	}
	else if(LS_XGB_CNET_plc_match(devtype_val))
	{
		//show_lsxgbcnet_rgst_type_1(wp, 0, "", nvram_safe_get("chn"), "");
		show_lsxgbcnet_rgst_type(wp, 0, "", nvram_safe_get("chn"), "0");
	}
	else 
	{
		//show_tm200_rgst_type_1( wp,0, "", 0);
		show_tm200_rgst_type( wp,0, "", 0);
	}
	websWrite(wp, "</div>");
	websWrite(wp, "</fieldset>");
}

void ej_show_start_addr(webs_t wp, int argc, char_t ** argv)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	if(dlt645_plctype_match(nvram_safe_get(devtype))) return;
	websWrite(wp,"<fieldset>");
	websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.startaddr)</script></legend>");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.startaddr)</script></div>");
	websWrite(wp, "<input name=\"startaddr\" size=\"12\" maxlength=\"40\"  value=\"\" onblur=\"smtgw_is_number(this,'')\"/>");		             		
	websWrite(wp, "</div>");		              	
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.increment)</script></div>");
	websWrite(wp, "<input name=\"startaddr_inc\" size=\"12\" maxlength=\"40\" onblur=\"valid_range(this,0,65535,smtgw.increment)\" value=\"1\"/>");	
	websWrite(wp, "</div>");	
	websWrite(wp, "</fieldset>");
}

void ej_show_data_num(webs_t wp, int argc, char_t ** argv)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	if(dlt645_plctype_match(nvram_safe_get(devtype))) return;
	websWrite(wp,"<fieldset>");
	websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.datanum)</script></legend>");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.datanum)</script></div>");
	websWrite(wp, "<input name=\"datanum\" size=\"12\" maxlength=\"40\"  value=\"1\" onblur=\"valid_range(this,0,65535,smtgw.increment)\" />");		             		
	websWrite(wp, "</div>");		              	
	
	websWrite(wp, "</fieldset>");
}

void ej_show_dataid_mode(webs_t wp, int argc, char_t ** argv)
{

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "\n");

	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.id_suffix)</script></div>");
	websWrite(wp, "<select name=\"dataid_mode\" onchange=\"dataid_mode_change(this.form.dataid_mode.selectedIndex, this.form)\" >\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match("dataid_mode", "0"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.accaddr + \"</option>\");\n");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match("dataid_mode", "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.regaddr+ \"</option>\");\n");
	websWrite(wp, "//]]>\n");
	websWrite(wp, "</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</div>");
		
	
}

void ej_show_tap_tun(webs_t wp, int argc, char_t ** argv)
{

#if 1
	return;
#endif
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\">TAP/TUN</div>");
	websWrite(wp, "<select name=\"devmode\">\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match("devmode", "0"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"TAP\" + \"</option>\");\n");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match("devmode", "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"TUN\" + \"</option>\");\n");
	websWrite(wp, "//]]>\n");
	websWrite(wp, "</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</div>");
		
	
}

void ej_show_rdwr(webs_t wp, int argc, char_t ** argv)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "devtype = %s\n", devtype);
	if(modbus_plc_type_match(nvram_safe_get(devtype)))
	{
		websWrite(wp,"<fieldset>");
		websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></legend>");
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></div>");
		websWrite(wp, "<input name=\"rdwr\" size=\"12\" maxlength=\"40\"  value=\"\"/>");
		websWrite(wp, "</div>");

		websWrite(wp, "</fieldset>");
	}
	else
	{					
		websWrite(wp,"<fieldset>");
		websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></legend>");
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.rdwr)</script></div>");
		websWrite(wp, "<select name=\"rdwr\">");
		websWrite(wp, "<script type=\"text/javascript\">");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match("rdwr", "1"))
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"READ\" + \"</option>\");\n");
		
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match("rdwr", "2"))
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"WRITE\" + \"</option>\");\n");
		
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
		if (nvram_match("rdwr", "3"))
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"BOTH\" + \"</option>\");\n");
		websWrite(wp, "</script>");
		websWrite(wp, "</select>");
		websWrite(wp, "</div>");
		websWrite(wp, "</fieldset>");
	}
}
void ej_show_write_cycle(webs_t wp, int argc, char_t ** argv)
{

}
void ej_show_eqpId(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_FF62544000359005
	websWrite(wp,"<fieldset>");
	websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.eqpId)</script></legend>");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.eqpId)</script></div>");
	websWrite(wp, "<input name=\"eqpId\" size=\"12\" maxlength=\"128\" value=\"\"/>");		             		
	websWrite(wp, "</div>");		              	
	websWrite(wp, "</fieldset>");
#endif
}

void ej_show_threshold(webs_t wp, int argc, char_t ** argv)
{
#if defined(HAVE_FF9020230208426O) || defined(HAVE_FF3620220217P3WK)
	websWrite(wp,"<fieldset>");
	websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.threshold)</script></legend>");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.threshold)</script></div>");
	websWrite(wp, "<input name=\"threshold\" size=\"12\" maxlength=\"64\"  value=\"\" onblur=\"smtgw_is_number(this,'')\"/>");		             		
	websWrite(wp, "</div>");		              	
	websWrite(wp, "</fieldset>");
#endif
}
void ej_show_threshold_condition_type(webs_t wp, int argc, char_t ** argv)
{
#if defined(HAVE_FF9020230208426O) || defined(HAVE_FF3620220217P3WK)
	websWrite(wp,"<fieldset>");
	websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.threshold_condition)</script></legend>");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.threshold_condition)</script></div>");
	websWrite(wp, "<select name=\"threshold_condition\">");
	websWrite(wp, "<script type=\"text/javascript\">");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match("threshold_condition", "0"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "=");
			  
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match("threshold_condition", "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", ">");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match("threshold_condition", "2"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", ">=");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match("threshold_condition", "3"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "<");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (nvram_match("threshold_condition", "4"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "<=");

	websWrite(wp, "</script>");
	websWrite(wp, "</select>");
	websWrite(wp, "</div>");
	websWrite(wp, "</fieldset>");
#endif	
}

void ej_show_eventyp(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_FF9020230208426O
	websWrite(wp,"<fieldset>");
	websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></legend>");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></div>");
	websWrite(wp, "<select name=\"eventyp\">");
	websWrite(wp, "<script type=\"text/javascript\">");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match("eventyp", "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.colldata + \"</option>\");\n");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match("eventyp", "2"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.eventdata + \"</option>\");\n");
	
	websWrite(wp, "</script>");
	websWrite(wp, "</select>");
	websWrite(wp, "</div>");
	websWrite(wp, "</fieldset>");
#endif
}
void ej_show_reporttopic(webs_t wp, int argc, char_t ** argv)
{
#if defined(HAVE_FF3620220217P3WK)
	websWrite(wp,"<fieldset>");
	websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.reporttopic)</script></legend>");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.reporttopic)</script></div>");
	websWrite(wp, "<input name=\"reporttopic\" size=\"16\" maxlength=\"128\"  value=\"\" onblur=\"this.title=this.value\"/>");		             		
	websWrite(wp, "</div>");		              	
	websWrite(wp, "</fieldset>");
#endif
}
void ej_show_101_balance(webs_t wp, int argc, char_t ** argv)
{
	unsigned char devtype[32]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	if(!nvram_match_int(devtype, PLC_IEC_101_MASTER)) return;
	char balance[32]="";
	sprintf(balance, "balance%s", nvram_safe_get("chn"));
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.banlance)</script></div>");
	websWrite(wp, "<select name=\"balance\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match(balance, "0")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"No\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(balance, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"Yes\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");
}


void ej_show_start_address(webs_t wp, int argc, char_t ** argv)
{
	char trnspro[32]="";

	char yx_start_str[64]="";
	char yc_start_str[64]="";
	char yc_int32_str[64]="";
	char yc_float_str[64]="";

	int svrchn  = atoi(nvram_safe_get("datasvrchn"));

	sprintf(yx_start_str,"yx_start%d", svrchn);
	sprintf(yc_start_str,"yc_start%d", svrchn);
	sprintf(yc_int32_str,"yc_int32%d", svrchn);
	sprintf(yc_float_str,"yc_float%d", svrchn);
	
	sprintf(trnspro, "trnspro%d", svrchn);
	//if(nvram_match(trnspro, TRNS_PROTO_DNP3)) return;
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.yx_start)</script></div>");
	websWrite(wp,"<input name=\"yx_start\" value=\"%s\" size=\"8\" maxlength=\"10\"  />", nvram_safe_get(yx_start_str));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.yc_start)</script></div>");
	websWrite(wp,"<input name=\"yc_start\" value=\"%s\" size=\"8\" maxlength=\"10\"  />", nvram_safe_get(yc_start_str));
	websWrite(wp,"</div>");

	if(nvram_match_int(trnspro, TRNS_PROTO_DNP3)) {
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">AI_32bit</div>");
		websWrite(wp,"<input name=\"yc_int32\" value=\"%s\" size=\"8\" maxlength=\"10\"  />", nvram_safe_get(yc_int32_str));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">AI_float</div>");
		websWrite(wp,"<input name=\"yc_float\" value=\"%s\" size=\"8\" maxlength=\"10\"  />", nvram_safe_get(yc_float_str));
		websWrite(wp,"</div>");
	}
}

void ej_show_gps_cfg(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_SMTGW_GPS
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(status_gpsi.lon)</script></div>");
	websWrite(wp,"<input name=\"jd_addr\" value=\"%s\" size=\"8\" maxlength=\"24\"  />", nvram_safe_get("jd_addr"));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(status_gpsi.lat)</script></div>");
	websWrite(wp,"<input name=\"wd_addr\" value=\"%s\" size=\"8\" maxlength=\"24\"  />", nvram_safe_get("wd_addr"));
	websWrite(wp,"</div>");
#endif
}

void ej_show_mdbs_cfg(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_MDBS101
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">Modbus<script type=\"text/javascript\">Capture(smtgw.yx_start)</script></div>");
	websWrite(wp,"<input name=\"m_yx_start\" value=\"%s\" size=\"8\" maxlength=\"24\"  />", nvram_safe_get("m_yx_start"));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">Modbus<script type=\"text/javascript\">Capture(smtgw.yc_start)</script></div>");
	websWrite(wp,"<input name=\"m_yc_start\" value=\"%s\" size=\"8\" maxlength=\"24\"  />", nvram_safe_get("m_yc_start"));
	websWrite(wp,"</div>");
#endif
}

void ej_quick_add(webs_t wp, int argc, char_t ** argv)
{
	unsigned char protocol[64]="";

	int i,count=0;
	int plc_chn_num=9;
#ifdef HAVE_SMTGW_V25
	//plc_chn_num = 6+atoi(nvram_safe_get("ethcnt"));
	plc_chn_num = atoi(nvram_safe_get("chnlistcnt"));
#endif
	for(i=1;i<=plc_chn_num;i++) {
#if 1//def HAVE_SMTGW_V25
		char chnstr[10]="";
		get_chn_num_by_idx(i, chnstr);	
#endif
		unsigned char chn_en[24]="";
		sprintf(chn_en, "chn_en%s",chnstr);
		if(!nvram_match(chn_en, "1")) continue;
		unsigned char aplpro[24]="";
		
		if(i!=6) {
			sprintf(aplpro, "aplpro%s", chnstr);
			if(!nvram_match(aplpro, "0")) continue;
		}
		
		unsigned char devtype[32]="";
		sprintf(devtype,"devtyp%s", chnstr);

			unsigned char bindcenter[32]="";
			sprintf(bindcenter,"bindcenter%s", chnstr);
			int centidx = atoi(nvram_safe_get(bindcenter));
			int centcnt = atoi(nvram_safe_get("centercnt"));
			int j = 0, f=0;
			
			for(j=0;j<centcnt;j++) {
				if((centidx==0)||(centidx==(j+1))) {
					unsigned char trnspro[32]="";
#ifdef HAVE_SMTGW_V25
					sprintf(trnspro, "trnspro%d", j+1);
#else
					if(j == 0)
					{
						sprintf(trnspro, "%s", "trnspro");
					}
					else
					{
						sprintf(trnspro, "trnspro%d", j+1);
					}
#endif
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s=%s", trnspro, nvram_safe_get(trnspro));
					if(nvram_match_int(trnspro, TRNS_PROTO_DLT645_MDBS_TCP)||nvram_match_int(trnspro, TRNS_PROTO_MDBS_RTU)||nvram_match_int(trnspro, TRNS_PROTO_MDBS_TCP)
						||nvram_match_int(trnspro, TRNS_PROTO_IEC101)||nvram_match_int(trnspro, TRNS_PROTO_IEC104)||nvram_match_int(trnspro, TRNS_PROTO_DNP3)
						||nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP))
					{
						f = 1;
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
					}
				}
				
			}
			if(!f) continue;

		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		show_protocol_type(devtype,protocol, atoi(chnstr));

		websWrite(wp,"<div class=\"setting\">");
		if(i<6) {

	#ifdef HAVE_FF9920200616IXVV
			websWrite(wp,"<div class=\"label\">485</div>");
	#else
			websWrite(wp,"<div class=\"label\">COM%d(%s)</div>", i,protocol);
	#endif
		}
#ifdef HAVE_SMTGW_V25
		else if(i==6) {
			websWrite(wp,"<div class=\"label\">IO</div>");
		}
#endif
		else {
#ifdef HAVE_SMTGW_V25
			
			websWrite(wp,"<div class=\"label\">ETH%d(%s)</div>", i-6,protocol);
#else
			websWrite(wp,"<div class=\"label\">LAN%d(%s)</div>", i-5,protocol);
#endif
		}
        
		char add_chn[48]="";
		sprintf(add_chn,"add_chn_%d", i);
              websWrite(wp, "<input  type=\"checkbox\" value=\"1\" name=\"add_chn_%d\"",i);
	       if(nvram_match(add_chn, "1")) {
	             websWrite(wp, "checked=\"checked\"");
	       }
        	websWrite(wp,"/>\n");
		websWrite(wp,"</div>");
		count++;
	}
	if(count==0) return;
	websWrite(wp,
			  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.quickadd + \"\\\" onclick=\\\"quickadd_submit(this.form)\\\" />\");\n//]]>\n</script></td></tr>\n");
}

void show_iec104_pointtab_head(webs_t wp)
{
	int curpage; 
	int totalpage;
	char iec104pointscnt[32]="";
	sprintf(iec104pointscnt,"iec104pointscnt%s", nvram_safe_get("datasvrchn"));
	
	get_cur_page_cnt_ptstab(&curpage, &totalpage, iec104pointscnt);
#ifdef HAVE_ROUERT_FF2120210617X1RW
	websWrite(wp, "<tr><th colspan=\"5\">single point configuration(page %d/total %d)</th></tr>", curpage, totalpage);
#elif defined(HAVE_COEF_FF62535000873EBE)||defined(HAVE_ROUERT_FF78500000043BF6)
	websWrite(wp, "<tr><th colspan=\"5\"><script type=\"text/javascript\">Capture(smtgw.datapoint)</script>(page %d/total %d)</th></tr>", curpage, totalpage);
#else
	websWrite(wp, "<tr><th colspan=\"4\"><script type=\"text/javascript\">Capture(smtgw.datapoint)</script>(page %d/total %d)</th></tr>", curpage, totalpage);
#endif
	websWrite(wp, "<tr>");
	show_table_sn(wp);
	
#ifdef HAVE_FF5620211129SI74
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(modbus.modaddr)</script></th>");
#endif 

	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataID)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.infoaddr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></th>");
#ifdef HAVE_COEF_FF62535000873EBE
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.proportion)</script></th>");
#endif
#ifdef HAVE_ROUERT_FF78500000043BF6
	websWrite(wp,"<th>Description</th>");
#endif
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.selall)</script><input type=\"checkbox\" onclick=\"checkboxOnclick(this)\" /></th>");

	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
		
	websWrite(wp, "</tr>");
}

void show_iec104_setpointtab_head(webs_t wp)
{
	websWrite(wp, "<tr><th colspan=\"4\"><script type=\"text/javascript\">Capture(smtgw.downcfg)</script></th></tr>");
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
	
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataID)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.downaddr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datatyp)</script></th>");
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.selall)</script><input type=\"checkbox\" onclick=\"checkboxOnclick(this)\" /></th>");

	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
		
	websWrite(wp, "</tr>");
}
void show_slave_data_type(webs_t wp, int count, char *datatype,  char *typename)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"%s%d\"  >\n", typename, count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");
#ifdef HAVE_ROUERT_FF78500000043BF6
	show_FF78500000043BF6_104_data_type(wp, datatype);
#else
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (!strcmp(datatype, "0")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + smtgw.yx + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (!strcmp(datatype, "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}

	websWrite(wp, ">\" + smtgw.yc + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (!strcmp(datatype, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + smtgw.flt + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (!strcmp(datatype, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"INT32\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (!strcmp(datatype, "4")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + smtgw.dbyx + \"</option>\");\n");

#ifdef HAVE_FF7220210819X5ML
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "5");
	if (!strcmp(datatype, "5")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"Three Points\" + \"</option>\");\n");
#endif
#endif
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}


void show_bacnet_data_type(webs_t wp, int count, char *datatype,  char *typename)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"%s%d\"  >\n", typename, count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (!strcmp(datatype, "0")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"BI\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (!strcmp(datatype, "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"BO\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (!strcmp(datatype, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"BV\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (!strcmp(datatype, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"AI\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (!strcmp(datatype, "4")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"AO\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "5");
	if (!strcmp(datatype, "5")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"AV\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "6");
	if (!strcmp(datatype, "6")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"MI\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "7");
	if (!strcmp(datatype, "7")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"MO\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "8");
	if (!strcmp(datatype, "8")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"MV\" + \"</option>\");\n");

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}


void show_dnp3_data_type(webs_t wp, int count, char *datatype)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"type%d\"  >\n", count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");
#ifdef HAVE_ROUERT_FF78500000043BF6
	show_FF78500000043BF6_dnp3_data_type(wp, datatype);
#else
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (!strcmp(datatype, "0")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"DI\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (!strcmp(datatype, "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"AI_bit16\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (!strcmp(datatype, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"AI_Float\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (!strcmp(datatype, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"AI_bit32\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (!strcmp(datatype, "4")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"Double Point\" + \"</option>\");\n");
#endif
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}

void ej_show_iec104_pointtab(webs_t wp, int argc, char_t ** argv)
{
	char trnspro[64]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
#ifdef HAVE_MDBS101
	void show_iec101_mdbs_ptstab(webs_t wp);
	show_iec101_mdbs_ptstab(wp);
	return;
#elif HAVE_EDGE_CALC
	void show_edge_calc(webs_t wp);
	show_edge_calc(wp);
	return;
#elif HAVE_ZM100_V2
	show_modbus_tcp_point_table(wp);
	return;
#elif HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_show_iec104_pointtab(wp);
	return;
#endif
	show_iec104_pointtab_head(wp);

	char word[256]="";
	char *next, *wordlist;
	char cmdlist[MAXLEN] = "";
	char iec104points[32]="";
	sprintf(iec104points,"iec104points%s", nvram_safe_get("datasvrchn"));
	char iec104pointscnt[32]="";
	sprintf(iec104pointscnt,"iec104pointscnt%s", nvram_safe_get("datasvrchn"));
	
	data_get(iec104points, cmdlist, sizeof(cmdlist));

	int realcount = atoi(nvram_safe_get(iec104pointscnt));
	int count = 0;
	wordlist = cmdlist;
	int cmd_cnt = 0;
	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay_ptstab(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		char dataname[64]="";
		char infoaddr[24]="";
		char datatype[10]="";

#ifdef HAVE_FF5620211129SI74
		char modaddr[32]="";
		char modaddr_str[32]="";
		strcpy(modaddr, strsep(&port, ","));
		sprintf(modaddr_str,"modaddr%d",count);
		nvram_set(modaddr_str,modaddr);
#endif

		strcpy(dataname, strsep(&port, ","));
		strcpy(infoaddr, strsep(&port, ","));
		strcpy(datatype, strsep(&port, ","));
#ifdef HAVE_COEF_FF62535000873EBE
		char coef[24]="";
		strcpy(coef, strsep(&port, ","));
#endif
		show_index_by_string(wp, count, "104");

		char portid_tmp[DATA_ID_LEN]="";
		opc_ua_have_special_char_back(dataname, portid_tmp);

#ifdef HAVE_FF5620211129SI74
		websWrite(wp,"<td><input name=\"modaddr%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",count, modaddr);
#endif

		websWrite(wp,"<td><input name=\"dataid%d\" value=\"%s\" size=\"30\" maxlength=\"24\"  /></td>",count, portid_tmp);
		websWrite(wp,"<td><input name=\"infoaddr%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, infoaddr);
		if(nvram_match_int(trnspro, TRNS_PROTO_DNP3)) {
			show_dnp3_data_type(wp,count, datatype);
		}
		else if(nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP)) {
			show_bacnet_data_type(wp,count, datatype, "type");
		}
		else {
			show_slave_data_type(wp,count, datatype,"type");
		}
		
#if defined(HAVE_ROUERT_FF78500000043BF6)||defined(HAVE_COEF_FF62535000873EBE)
		char coef[32]="";
		strcpy(coef, strsep(&port, ","));
		websWrite(wp,"<td><input name=\"coef%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",count, coef);
#endif
		count++;
	}

	int i = 0;
	for (i = count; i < realcount; i++){
		cmd_cnt++;
		if(!isdisplay_ptstab(cmd_cnt, realcount)) {
			continue;
		}
		show_index_by_string(wp, i, "104");
		websWrite(wp,"<td><input name=\"dataid%d\" value=\"%s\" size=\"30\" maxlength=\"24\"  /></td>",i, "");
		websWrite(wp,"<td><input name=\"infoaddr%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",i, "");
		if(nvram_match_int(trnspro, TRNS_PROTO_DNP3)) {
			show_dnp3_data_type(wp,i, "");
		}
		else if(nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP)) {
			show_bacnet_data_type(wp,i, "", "type");
		}
		else {
			show_slave_data_type(wp,i, "","type");
		}
		#if defined(HAVE_FG100_FF78500000043BF6)||defined(HAVE_COEF_FF62535000873EBE)
		websWrite(wp,"<td><input name=\"coef%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",i, "");
		#endif
	}
	
}


void ej_show_iec104_down_setting(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_MDBS101
	void show_mdbs101_down_setting(webs_t wp);
	show_mdbs101_down_setting(wp);
	return;
#endif
#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_show_iec104_write_pointtab(wp);
	return;
#endif
	char trnspro[64]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
	show_iec104_setpointtab_head(wp);
	char word[256]="";
	char *next, *wordlist;
	char cmdlist[MAXLEN] = "";
	//strcpy(cmdlist,nvram_safe_get("iec104_set_points"));
	data_get("iec104_set_points", cmdlist, sizeof(cmdlist));

	int realcount = atoi(nvram_safe_get("iec104_set_pointscnt"));
	int count = 0;
	wordlist = cmdlist;
	
	foreach(word, wordlist, next) {
		char *port = word;
		char dataname[DATA_ID_LEN]="";
		char infoaddr[24]="";
		char datatype[10]="";

		char *p;

		if(p=strsep(&port, ",")) strcpy(dataname, p);
		if(p=strsep(&port, ",")) strcpy(infoaddr, p);
		if(p=strsep(&port, ",")) strcpy(datatype, p);
		
		show_index_by_string(wp, count, "set104");
		char portid_tmp[DATA_ID_LEN]="";
		opc_ua_have_special_char_back(dataname, portid_tmp);
		websWrite(wp,"<td><input name=\"setdataid%d\" value=\"%s\" size=\"10\" maxlength=\"%d\"  /></td>",count, portid_tmp, DATA_ID_LEN);
		websWrite(wp,"<td><input name=\"setinfoaddr%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, infoaddr);
		if(nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP))
			show_bacnet_data_type(wp,count, datatype,"settype");//"settype"
		else
			show_slave_data_type(wp,count, datatype,"settype");
		
		count++;
	}
	int totalcount = count;
	int i = 0;
	
	for (i = count; i < realcount; i++){
		show_index_by_string(wp, i, "set104");
		
		websWrite(wp,"<td><input name=\"setdataid%d\" value=\"%s\" size=\"10\" maxlength=\"%d\"  /></td>",i, "", DATA_ID_LEN);
		websWrite(wp,"<td><input name=\"setinfoaddr%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",i, "");
		if(nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP))
			show_bacnet_data_type(wp,i, "","settype");//"bactype"
		else
			show_slave_data_type(wp,i, "","settype");//"type"
	}
}

#ifdef HAVE_MDBS101
void show_iec101_mdbs_pointtab_head(webs_t wp)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt_ptstab(&curpage, &totalpage, "iec104pointscnt");
	
	websWrite(wp, "<tr><th colspan=\"7\"><script type=\"text/javascript\">Capture(smtgw.datapoint)</script>(page %d/total %d)</th></tr>", curpage, totalpage);
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataID)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.rgstaddr)</script></th>");
	websWrite(wp,"<th>mdbs<script type=\"text/javascript\">Capture(smtgw.infoaddr)</script></th>");
	websWrite(wp,"<th>101<script type=\"text/javascript\">Capture(smtgw.infoaddr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></th>");
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.selall)</script><input type=\"checkbox\" onclick=\"checkboxOnclick(this)\" /></th>");

	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
		
	websWrite(wp, "</tr>");
}

void show_iec101_mdbs_ptstab(webs_t wp)
{
	show_iec101_mdbs_pointtab_head(wp);

	char word[256]="";
	char *next, *wordlist;
	char cmdlist[MAXLEN] = "";
	strcpy(cmdlist,nvram_safe_get("iec104points"));

	int realcount = atoi(nvram_safe_get("iec104pointscnt"));
	int count = 0;
	wordlist = cmdlist;
	int cmd_cnt = 0;
	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay_ptstab(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		char devaddr[20]="";
		char dataname[64]="";
		char rgstaddr[32]="";
		char infoaddr_mdbs[24]="";
		char infoaddr_101[24]="";
		char datatype[10]="";

		strcpy(devaddr, strsep(&port, ","));
		strcpy(dataname, strsep(&port, ","));
		strcpy(rgstaddr, strsep(&port, ","));
		strcpy(infoaddr_mdbs, strsep(&port, ","));
		strcpy(infoaddr_101, strsep(&port, ","));
		strcpy(datatype, strsep(&port, ","));
		
		show_index_by_string(wp, count, "104");
		websWrite(wp,"<td><input name=\"devaddr%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",count, devaddr);
		websWrite(wp,"<td><input name=\"dataid%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",count, dataname);
		websWrite(wp,"<td><input name=\"rgstaddr%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",count, rgstaddr);
		websWrite(wp,"<td><input name=\"addr_mdbs%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, infoaddr_mdbs);
		websWrite(wp,"<td><input name=\"addr_101%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, infoaddr_101);
		
		show_slave_data_type(wp,count, datatype,"type");
		
		count++;
	}
	
}

void show_mdbs101_setpointtab_head(webs_t wp)
{
	websWrite(wp, "<tr><th colspan=\"5\"><script type=\"text/javascript\">Capture(smtgw.downcfg)</script></th></tr>");
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
	
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataID)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.rgstaddr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.downaddr)</script></th>");
	
	websWrite(wp, "</tr>");
}

void ej_show_smtgw_app(webs_t wp, int argc, char_t * * argv)
{
#ifdef HAVE_SMTGW_V25
	websWrite(wp, "<li><a href=\"datasvr.asp\"><strong><script type=\"text/javascript\">Capture(bmenu.datasvr)</script></strong></a></li>");
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"ej_show_smtgw_app ...");
#else
	websWrite(wp, "<li><a href=\"smtgw.asp\"><strong><script type=\"text/javascript\">Capture(bmenu.smtgw)</script></strong></a></li>");
#endif
}

void show_mdbs101_down_setting(webs_t wp)
{

	show_mdbs101_setpointtab_head(wp);
	char word[256]="";
	char *next, *wordlist;
	char cmdlist[MAXLEN] = "";
	strcpy(cmdlist,nvram_safe_get("iec104_set_points"));

	int realcount = atoi(nvram_safe_get("iec104_set_pointscnt"));
	int count = 0;
	wordlist = cmdlist;
	
	foreach(word, wordlist, next) {
		char *port = word;
		char devaddr[32]="";
		char dataname[64]="";
		char rgstaddr[24]="";
		char downaddr[10]="";

		strcpy(devaddr, strsep(&port, ","));
		strcpy(dataname, strsep(&port, ","));
		strcpy(rgstaddr, strsep(&port, ","));
		strcpy(downaddr, strsep(&port, ","));
		
		show_index_by_string(wp, count, "set104");
		websWrite(wp,"<td><input name=\"setdev%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",count, devaddr);
		websWrite(wp,"<td><input name=\"setdataid%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, dataname);
		websWrite(wp,"<td><input name=\"setrgstaddr%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",count, rgstaddr);
		websWrite(wp,"<td><input name=\"setdownaddr%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, downaddr);
		
		count++;
	}
	int totalcount = count;
	int i = 0;
	
	for (i = count; i < realcount; i++){
		show_index_by_string(wp, i, "set104");
		
		websWrite(wp,"<td><input name=\"setdev%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",i, "");
		websWrite(wp,"<td><input name=\"setdataid%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",i, "");
		websWrite(wp,"<td><input name=\"setrgstaddr%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",i, "");
		websWrite(wp,"<td><input name=\"setdownaddr%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",i, "");
		
	}
}


#endif

#ifdef HAVE_EDGE_CALC
void show_edge_points_head(webs_t wp)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt_ptstab(&curpage, &totalpage, "iec104pointscnt");
	
	websWrite(wp, "<tr><th colspan=\"7\"><script type=\"text/javascript\">Capture(smtgw.datapoint)</script>(page %d/total %d)</th></tr>", curpage, totalpage);
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataID)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.idtype)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.infoaddr)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></th>");
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.coef)</script></th>");
	//websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.offset)</script></th>");
	
	websWrite(wp, "</tr>");
}

void show_edge_calc(webs_t wp)
{
	show_edge_points_head(wp);

	char word[256]="";
	char *next, *wordlist;
	char cmdlist[MAXLEN] = "";
	strcpy(cmdlist,nvram_safe_get("iec104points"));

	int realcount = atoi(nvram_safe_get("iec104pointscnt"));
	int count = 0;
	wordlist = cmdlist;
	int cmd_cnt = 0;
	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay_ptstab(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		char dataname[48]="";
		char dataid[48]="";
		char infoaddr[32]="";
		char datatype[24]="";
		char coef[24]="";
		char offset[24]="";

		strcpy(dataname, strsep(&port, ","));
		strcpy(dataid, strsep(&port, ","));
		strcpy(infoaddr, strsep(&port, ","));
		strcpy(datatype, strsep(&port, ","));
		strcpy(coef, strsep(&port, ","));
		strcpy(offset, strsep(&port, ","));
		
		show_index_by_string(wp, count, "104");
		websWrite(wp,"<td><input name=\"name%d\" value=\"%s\" size=\"10\" maxlength=\"32\"  /></td>",count, dataname);
		websWrite(wp,"<td><input name=\"dataid%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",count, dataid);
		websWrite(wp,"<td><input name=\"infoaddr%d\" value=\"%s\" size=\"10\" maxlength=\"24\"  /></td>",count, infoaddr);
		show_slave_data_type(wp,count, datatype,"type");//"type"
		//websWrite(wp,"<td><input name=\"coef%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, coef);
		
		//websWrite(wp,"<td><input name=\"offset%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, offset);
		
		
		
		count++;
	}
	
}

void show_data_edge_calc_head(webs_t wp)
{
	websWrite(wp, "<tr><th colspan=\"3\"><script type=\"text/javascript\">Capture(smtgw.edgecalc)</script></th></tr>");
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
	
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datacalc)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.infoaddr)</script></th>");
	
		
	websWrite(wp, "</tr>");
}

void ej_show_data_edge_calc(webs_t wp, int argc, char_t ** argv)
{

	show_data_edge_calc_head(wp);
	char word[256]="";
	char *next, *wordlist;
	char cmdlist[MAXLEN] = "";
	strcpy(cmdlist,nvram_safe_get("calcpts"));

	int realcount = atoi(nvram_safe_get("calccnt"));
	int count = 0;
	wordlist = cmdlist;
	
	foreach(word, wordlist, next) {
		char *port = word;
		char dataname[64]="";
		char infoaddr[24]="";
		
		strcpy(dataname, strsep(&port, ","));
		strcpy(infoaddr, strsep(&port, ","));
		
		show_index_by_string(wp, count, "calc");
		
		websWrite(wp,"<td><input name=\"calcstr%d\" value=\"%s\" size=\"30\" maxlength=\"64\"  /></td>",count, dataname);
		websWrite(wp,"<td><input name=\"calcaddr%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, infoaddr);
		
		count++;
	}
	int totalcount = count;
	int i = 0;
	
	for (i = count; i < realcount; i++){
		show_index_by_string(wp, i, "calc");
		
		websWrite(wp,"<td><input name=\"calcstr%d\" value=\"%s\" size=\"30\" maxlength=\"64\"  /></td>",i, "");
		websWrite(wp,"<td><input name=\"calcaddr%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",i, "");
	}
}
#endif

void show_numcompt_head(webs_t wp)
{
	int curpage; 
	int totalpage;
	get_cur_page_numcomp(&curpage, &totalpage, "numcompt_cnt");
#ifdef HAVE_FF6620231109EUWD
	char *colspan = "6";
#else
	char *colspan = "5";
#endif
	websWrite(wp, "<tr><th colspan=\"%s\">page %d/total %d</th></tr>", colspan, curpage, totalpage);
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
#ifdef HAVE_FF6620231109EUWD
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.pqmtc_devname)</script></th>");
#endif
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataID)</script></th>");
#ifdef HAVE_ROUERT_FF78500000043BF6
	websWrite(wp,"<th>Dead band</th>");
	websWrite(wp,"<th>DI invert value</th>");
#else
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.data_type1)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.rpplcval)</script></th>");
#endif
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.edit)</script></th>");
	
	websWrite(wp, "</tr>");
}


void ej_show_numcompt_tab(webs_t wp)
{
	show_numcompt_head(wp);

	char word[256]="";
	char *next, *wordlist;
	char cmdlist[MAXLEN] = "";

	data_get("numcompt", cmdlist, sizeof(cmdlist));

	int realcount = atoi(nvram_safe_get("numcompt_cnt"));
	int count = 0;
	wordlist = cmdlist;
	int cmd_cnt = 0;
	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay_ncp(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		char dataname[DATA_ID_LEN]="";
		char datatype[DATA_ID_LEN]="";
		char rpplcval[24]="";
#ifdef HAVE_FF6620231109EUWD
		char devname[DATA_ID_LEN]="";
		strcpy(devname, strsep(&port, ","));
#endif
		strcpy(dataname, strsep(&port, ","));
		strcpy(datatype, strsep(&port, ","));
		strcpy(rpplcval, strsep(&port, ","));
		
		show_index_by_string(wp, count, "ncp");
		char portid_tmp[DATA_ID_LEN]="";
		opc_ua_have_special_char_back(dataname, portid_tmp);
#ifdef HAVE_FF6620231109EUWD
		websWrite(wp,"<td><input name=\"ncpdevname%d\" value=\"%s\" size=\"18\" maxlength=\"64\"  /></td>",count, devname);
#endif
		websWrite(wp,"<td><input name=\"ncpid%d\" value=\"%s\" size=\"18\" maxlength=\"64\"  /></td>",count, portid_tmp);
		websWrite(wp,"<td><input name=\"ncptp%d\" value=\"%s\" size=\"18\" maxlength=\"64\"  /></td>",count, datatype);
		show_change_report_enb(wp, count, rpplcval, "plcrp");
		if(strlen(dataname)) {
#ifdef HAVE_FF6620231109EUWD
			websWrite(wp,
				  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.edit + \"\\\" onclick=\\\"window.location.href='/numcmp_v25.asp?dataid=%s&devname=%s'\\\"/>\");\n//]]>\n</script></td></tr>\n",
				 dataname,devname);
#else	
			websWrite(wp,
				  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.edit + \"\\\" onclick=\\\"window.location.href='/numcmp_v25.asp?dataid=%s'\\\"/>\");\n//]]>\n</script></td></tr>\n",
				 dataname);
#endif
		}
		else {
			websWrite(wp,"<td></td></tr>");
		}
		
		count++;
	}
	int totalcount = count;
	int i = 0;
	
	for (i = count; i < realcount; i++){
		cmd_cnt++;
		if(!isdisplay_ncp(cmd_cnt, realcount)) 
		{
			continue;
		}
		show_index_by_string(wp, i, "ncp");
#ifdef HAVE_FF6620231109EUWD
		websWrite(wp,"<td><input name=\"ncpdevname%d\" value=\"%s\" size=\"18\" maxlength=\"64\"  /></td>",i, "");
#endif
		websWrite(wp,"<td><input name=\"ncpid%d\" value=\"%s\" size=\"18\" maxlength=\"64\"  /></td>",i, "");
		websWrite(wp,"<td><input name=\"ncptp%d\" value=\"%s\" size=\"18\" maxlength=\"64\"  /></td>",i, "");
		show_change_report_enb(wp, i, "", "plcrp");
		websWrite(wp,"<td></td></tr>");
		//websWrite(wp,
		//	  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.edit + \"\\\" onclick=\\\"window.location.href='/numcmp_v25.asp?dataid=%s'\\\"/>\");\n//]]>\n</script></td></tr>\n",
		//	 "");
	}
}

void show_dev_mgmt_head(webs_t wp)
{

	char *colspan = "7";

	websWrite(wp, "<tr><th colspan=\"%s\"></th></tr>", colspan);
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
	
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.chn)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.enb)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.bindcenter)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.devtyp)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.edit)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.delcmd)</script></th>");
	
	websWrite(wp, "</tr>");
}


void ej_show_plc_dev_mgmt_tab(webs_t wp)
{
	show_dev_mgmt_head(wp);

	char word[256]="";
	char *next, *wordlist;
	char cmdlist[MAXLEN] = "";
	data_get("numcompt", cmdlist, sizeof(cmdlist));
	int realcount = atoi(nvram_safe_get("numcompt_cnt"));
	int count = 0;
	wordlist = cmdlist;
	int cmd_cnt = 0;
	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay_ncp(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		char dataname[64]="";
		char datatype[24]="";
		char rpplcval[24]="";
		
		strcpy(dataname, strsep(&port, ","));
		strcpy(datatype, strsep(&port, ","));
		strcpy(rpplcval, strsep(&port, ","));
		
		show_index_by_string(wp, count, "ncp");
		
		websWrite(wp,"<td><input name=\"ncpid%d\" value=\"%s\" size=\"18\" maxlength=\"64\"  /></td>",count, dataname);
		websWrite(wp,"<td><input name=\"ncptp%d\" value=\"%s\" size=\"18\" maxlength=\"64\"  /></td>",count, datatype);
		show_change_report_enb(wp, count, rpplcval, "plcrp");
		if(strlen(dataname)) {
			websWrite(wp,
				  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.edit + \"\\\" onclick=\\\"window.location.href='/numcmp_v25.asp?dataid=%s'\\\"/>\");\n//]]>\n</script></td></tr>\n",
				 dataname);
		}
		else {
			websWrite(wp,"<td></td></tr>");
		}
		count++;
	}
	int totalcount = count;
	int i = 0;
	
	for (i = count; i < realcount; i++){
		cmd_cnt++;
		if(!isdisplay_ncp(cmd_cnt, realcount)) 
		{
			continue;
		}
		show_index_by_string(wp, i, "ncp");
		
		websWrite(wp,"<td><input name=\"ncpid%d\" value=\"%s\" size=\"18\" maxlength=\"64\"  /></td>",i, "");
		websWrite(wp,"<td><input name=\"ncptp%d\" value=\"%s\" size=\"18\" maxlength=\"64\"  /></td>",i, "");
		show_change_report_enb(wp, i, "", "plcrp");
		websWrite(wp,"<td></td></tr>");
		
		//websWrite(wp,
		//	  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.edit + \"\\\" onclick=\\\"window.location.href='/numcmp_v25.asp?dataid=%s'\\\"/>\");\n//]]>\n</script></td></tr>\n",
		//	 "");
	}
}

int operation_dataid_match(char *operation_type)
{
	char tmpdata[DATA_ID_LEN]="";
	char dataid[DATA_ID_LEN]="";
	strcpy(tmpdata, nvram_safe_get("dataid"));
	operation_dataid_switch(tmpdata, dataid);
	
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"find Dataid:%s", dataid);
#ifdef HAVE_FF6620231109EUWD
	char dev_name[DATA_ID_LEN]="";
	strcpy(dev_name, nvram_safe_get("devname"));
#endif
	char name[64]="";
	char count[64]="";

	sprintf(count,"numcompt_cnt");
	sprintf(name,"numcompt");

	char cmdtmp[MAXLEN]="";
		
	data_get(name, cmdtmp, sizeof(cmdtmp));
	char word[256]="";
	char *next, *wordlist=cmdtmp;
	foreach(word, wordlist, next) {
		char *port = word;
		
		char dataname[64]="";
		char operation[10]="";
#ifdef HAVE_FF6620231109EUWD
		char devname[10]="";
		strcpy(devname, strsep(&port, ","));
#endif
		strcpy(dataname, strsep(&port, ","));
#ifdef HAVE_FF6620231109EUWD
		if(strcmp(dataname, dataid) || strcmp(dev_name, devname)) continue;
#else
		//if(strcmp(dataname, dataid)) continue;
		if(!strstr(dataname, dataid)) continue;
#endif
		strsep(&port, ",");
		strsep(&port, ",");
#ifdef HAVE_ROUERT_FF78500000043BF6
		char en[10]="";
		strcpy(en, strsep(&port, ","));
#endif
		strcpy(operation, strsep(&port, ","));
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"find operation:%s", operation);
		if(!strcmp(operation, operation_type)) return 1;
			
	}

	return 0;

	
}

void ej_nvram_get_numcmp(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_FF77300000086E5A_RELAY
	return FF77300000086E5A_nvram_get_numcmp( wp,  argc, argv);
#endif
	char dataid[64]="";
	strcpy(dataid, nvram_safe_get("dataid"));
#ifdef HAVE_FF6620231109EUWD
	char devname[64]="";
	strcpy(devname, nvram_safe_get("devname"));
#endif
	char elm[32]="";
	strcpy(elm, argv[0]);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"elm:%s", elm);
	char name[64]="";
	char count[64]="";

	sprintf(count,"numcompt_cnt");
	sprintf(name,"numcompt");

	char cmdtmp[MAXLEN]="";
		
	data_get(name, cmdtmp, sizeof(cmdtmp));
	char word[256]="";
	char *next, *wordlist=cmdtmp;
	foreach(word, wordlist, next) {
		char *port = word;
		char dataname[DATA_ID_LEN]="";
		char operation[10]="";

		char upper_limit[24]="";
		char lower_limit[24]="";
		char upper_scale[24]="";
		char lower_scale[24]="";
#ifdef HAVE_FF3320220516WJ5Q
		char smtgw_util[8]="";
		char true_mean[64]="";
		char false_mean[64]="";
#endif
#ifdef HAVE_FF6620231109EUWD
		char dev_name[DATA_ID_LEN]="";	
		strcpy(dev_name, strsep(&port, ","));
#endif
		strcpy(dataname, strsep(&port, ","));
		//if(strcmp(dataname, dataid)) continue;
		if(!strstr(dataname, dataid)) continue;
		strsep(&port, ",");
		strsep(&port, ",");
#ifdef HAVE_ROUERT_FF78500000043BF6
		char en[10]="";
		strcpy(en, strsep(&port, ","));
#endif
		char *p;
		if(p=strsep(&port, ",")) strcpy(operation, p);
		if(p=strsep(&port, ",")) strcpy(upper_limit, p);
		if(p=strsep(&port, ",")) strcpy(lower_limit, p);
		if(p=strsep(&port, ",")) strcpy(upper_scale, p);
		if(p=strsep(&port, ",")) strcpy(lower_scale, p);
#ifdef HAVE_FF3320220516WJ5Q
		if(p=strsep(&port, ",")) strcpy(smtgw_util, p);
		if(p=strsep(&port, ",")) strcpy(true_mean, p);
		if(p=strsep(&port, ",")) strcpy(false_mean, p);
#endif
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"operation:%s, upper_limit:%s,lower_limit:%s,upper_scale:%s, lower_scale:%s", operation, upper_limit,lower_limit, upper_scale, lower_scale);
		if(!strcmp(elm, "upper_limit")) {
			websWrite(wp, "%s", upper_limit);
			return;
		}
		else if(!strcmp(elm, "lower_limit")) {
			websWrite(wp, "%s", lower_limit);
			return;
		}
		else if(!strcmp(elm, "scale_upper")) {
			websWrite(wp, "%s", upper_scale);
			return;
		}
		else if(!strcmp(elm, "scale_lower")) {
			websWrite(wp, "%s", lower_scale);
			return;
		}
		else if(!strcmp(elm, "gain")) {
			websWrite(wp, "%s", upper_limit);
			return;
		}
		else if(!strcmp(elm, "offset")) {
			websWrite(wp, "%s", lower_limit);
			return;
		}
		else if(!strcmp(elm, "custom")) {
			websWrite(wp, "%s", upper_limit);
			return;
		}
		else if(!strcmp(elm, "operation_type")) {
			websWrite(wp, "%s", operation);
			return;
		}
#ifdef HAVE_FF3320220516WJ5Q
		else if(!strcmp(elm, "smtgw_util")) {
			websWrite(wp, "%s", smtgw_util);
			return;
		}
		else if(!strcmp(elm, "true_mean")) {
			websWrite(wp, "%s", true_mean);
			return;
		}
		else if(!strcmp(elm, "false_mean")) {
			websWrite(wp, "%s", false_mean);
			return;
		}
#endif
#ifdef HAVE_FF0820220318C0QL_ROUERT
		else if(!strcmp(elm, "threshold_condition")) {
			websWrite(wp, "%s", upper_limit);
			return;
		}
		else if(!strcmp(elm, "threshold")) {
			websWrite(wp, "%s", lower_limit);
			return;
		}
		else if(!strcmp(elm, "fixed_value")) {
			websWrite(wp, "%s", upper_scale);
			return;
		}
#endif
		else {
			websWrite(wp, "%s", "");return;
		}
			
	}

}

void ej_show_operation_type(webs_t wp)
{
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.operation_type)</script></div>");
	websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"operation_type\" onclick=\"operation_type_enable(this, 1)\" %s><script type=\"text/javascript\">Capture(smtgw.scale_conversion)</script></input>&nbsp;\n",
                       operation_dataid_match( "1") ?"checked=\"checked\"" : "");
          websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"operation_type\" onclick=\"operation_type_enable(this, 0)\" %s><script type=\"text/javascript\">Capture(smtgw.zooming)</script></input>\n",
                       operation_dataid_match("0") ?"checked=\"checked\"" : "");

          websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"2\"  name=\"operation_type\" onclick=\"operation_type_enable(this, 2)\" %s><script type=\"text/javascript\">Capture(smtgw.custom)</script></input>\n",
                       operation_dataid_match("2") ?"checked=\"checked\"" : "");
#ifdef HAVE_FF0820220318C0QL_ROUERT 
		 websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"3\"  name=\"operation_type\" onclick=\"operation_type_enable(this, 3)\" %s><script type=\"text/javascript\">Capture(smtgw.addrules)</script></input>\n",
                       operation_dataid_match("3") ?"checked=\"checked\"" : "");
#endif
	websWrite(wp,"</div>");
}

void show_trns_protocol(webs_t wp, int val, char *label)
{
	char trnspro[64]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
	
	websWrite(wp, "document.write(\"<option value=\\\"%d\\\"", val);
	
	if (nvram_match_int(trnspro, val)) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", label);
	
}

void ej_show_trns_proto(webs_t wp, int argc, char_t ** argv)
{
	char trnsprosel[48]="";
	sprintf(trnsprosel, "trnsprosel%s", nvram_safe_get("datasvrchn"));

	if(nvram_match(trnsprosel,"1")) 
    {
#ifdef HAVE_FF62543000115AD4
		show_trns_protocol(wp, TRNS_PROTO_COM4, "COM4");
#endif
		//trns
		show_trns_protocol(wp, TRNS_PROTO_PORT, "PORT");
		show_trns_protocol(wp, TRNS_PROTO_CUSTOM, "Custom");
		show_trns_protocol(wp, TRNS_PROTO_DCTCP, "DCTCP");
		show_trns_protocol(wp, TRNS_PROTO_DCUDP, "DCUDP");
		show_trns_protocol(wp, TRNS_PROTO_TCPSVR, "TCPSVR");
#ifdef HAVE_FF5920210715SR9K_ROUERT
		show_trns_protocol(wp, TRNS_PROTO_PUREUDP, "PUER UDP");
		show_trns_protocol(wp, TRNS_PROTO_PURETCP, "PURE TCP");
#endif
#ifdef HAVE_FF62511000835C60
		show_trns_protocol(wp, TRNS_PROTO_COM, "COM");
#endif
	}
    else
    {
		char trnsprosubsel[48]="";
#ifdef HAVE_SMTGW_V25
		sprintf(trnsprosubsel, "trnsprosubsel%s", nvram_safe_get("datasvrchn"));
#else
		sprintf(trnsprosubsel, "trnsprosubsel");
#endif
		if(nvram_match(trnsprosubsel,"1"))
		{
#if defined(HAVE_FF62544000694C6D) || defined(HAVE_FF1220210311EDSU) || defined(HAVE_FF62500000003199_HTTP) || defined(HAVE_FF3720200314Q0LX) || defined(HAVE_FF625110011401C5_HTTP) \
	|| defined(HAVE_FF3720200421ESEJ) || defined(HAVE_FF70202304116500) || defined(HAVE_FF625310015053EB) || defined(HAVE_FF6253300015819B_HTTP)
			//http
			show_trns_protocol(wp, TRNS_PROTO_HTTP, "HTTP");
#elif defined(HAVE_FF59202101221IBC)
			show_trns_protocol(wp, TRNS_PROTO_HTTP, "木牛");
#endif
#if defined(HAVE_FF3720200421ESEJ)||defined(HAVE_FF00202408085TVK)
			show_trns_protocol(wp, TRNS_PROTO_HTTPS, "HTTPS");
#endif
		}
		else if(nvram_match(trnsprosubsel,"2"))
		{
#ifndef HAVE_FF62581000173740
			//Mqtt
#ifdef HAVE_LK_MQTT
			show_trns_protocol(wp, TRNS_PROTO_MQTT_FF, "LKMQTT");
#elif HAVE_FF2020211109ZZJ5
			show_trns_protocol(wp, TRNS_PROTO_MQTT_FF, "JW-MQTT");
#else
			show_trns_protocol(wp, TRNS_PROTO_MQTT_FF, "MQTT");
#endif
#endif
#if defined(HAVE_FF4020220713DNWO) || defined(HAVE_FF8620230726NQ6Q) || defined(HAVE_FF625430004416CD) ||defined(HAVE_FF3620200214HPJL)
			show_trns_protocol(wp, TRNS_PROTO_CUSTOM_MQTT, "CUSTOM_MQTT");
#endif
#ifdef HAVE_FF62535000239393_ROUERT
			show_trns_protocol(wp, TRNS_PROTO_YD_MQTT, "YD_MQTT");
#endif
#ifdef HAVE_FF6253100011046B
			show_trns_protocol(wp, TRNS_PROTO_WPG_MQTT, "WPG_MQTT");
#endif

#ifndef HAVE_FF62581000173740
#ifdef HAVE_AK_MQTT
			show_trns_protocol(wp, TRNS_PROTO_FF_MQTT_NEW, "AK_MQTT");
			show_trns_protocol(wp, TRNS_PROTO_MQTT_YK, "YK_MQTT");
#else
			show_trns_protocol(wp, TRNS_PROTO_FF_MQTT_NEW, "FF_MQTT");
#endif
#endif
#ifdef HAVE_FF62532000219C7B
			show_trns_protocol(wp, TRNS_PROTO_UCLOUD, live_translate("smtgw.ucloud"));
#endif
#ifdef HAVE_FF6251100081006E
			show_trns_protocol(wp, TRNS_PROTO_DUOBEE, live_translate("smtgw.duobee"));
#endif
#ifdef HAVE_FF625330001260A5
			show_trns_protocol(wp, TRNS_PROTO_UNICLOUD, live_translate("smtgw.unicloud"));
#endif
#ifdef HAVE_FF625440003769D8
			show_trns_protocol(wp, TRNS_PROTO_WTBL, live_translate("smtgw.wtbl"));
#endif
#ifdef HAVE_FF62533000369DBD
			show_trns_protocol(wp, TRNS_PROTO_TELIT, live_translate("smtgw.telit"));
#endif
#ifdef HAVE_FF27202011244GQL
			show_trns_protocol(wp, TRNS_PROTO_COSMO, live_translate("smtgw.cosmo"));
#endif
#ifdef HAVE_FF6251100140476E
			show_trns_protocol(wp, TRNS_PROTO_SANY, live_translate("smtgw.sanyplatform"));
#endif
#ifdef HAVE_FF625610001202D2_FNR200
                       show_trns_protocol(wp, TRNS_PROTO_ZTE_IP_SOLIDIFIED, live_translate("smtgw.zte"));
                       show_trns_protocol(wp, TRNS_PROTO_ZTE_VXLAN, live_translate("smtgw.zte1"));
#endif

#ifdef HAVE_FF62533000243162
			show_trns_protocol(wp, TRNS_PROTO_KANEDA, live_translate("smtgw.kaneda"));
#endif
#ifdef HAVE_FF62581000173740
			show_trns_protocol(wp, TRNS_PROTO_EPD, "MQTT EPD");
#endif
#ifdef HAVE_FF625420001837F4_YK
			show_trns_protocol(wp, TRNS_PROTO_YK_MQTT, "YK_MQTT");
#endif
#ifdef HAVE_HUAWEI_IOTDA
			#ifdef HAVE_FF80202210317W0A
			show_trns_protocol(wp, TRNS_PROTO_HUAWEI_IOTDA, "华为云数字工厂");
			#else
			show_trns_protocol(wp, TRNS_PROTO_HUAWEI_IOTDA, "HuaWei-IoTDA");
			#endif
#endif
#ifdef HAVE_FF3620220217P3WK
			show_trns_protocol(wp, TRNS_PROTO_CY,live_translate("smtgw.cyyy"));
#endif

			if(nvram_match("mqtt_trans","1")) {
				show_trns_protocol(wp, TRNS_PROTO_MQTT_TRNS, "MQTT_TRANS");
			}
			
#ifdef HAVE_FF62551000197E1D
			show_trns_protocol(wp, TRNS_PROTO_YYXT, live_translate("smtgw.yyxt"));
#endif
#ifdef HAVE_ROMA_FF62537000140D17
			show_trns_protocol(wp, TRNS_PROTO_ROMA, "MQTT_ROMA");
#endif
#ifdef HAVE_FF62542000125940
			show_trns_protocol(wp, TRNS_PROTO_QLS_MQTT, "QLS_MQTT");
#endif
#ifdef HAVE_FF625310012896D7_LIKONG
			show_trns_protocol(wp, TRNS_PROTO_LIKONG, "MQTT_LK");
#endif
#ifdef HAVE_FF722022052403YI
			show_trns_protocol(wp, TRNS_PROTO_MQTT_EDGE, "MQTT_Edge");
#endif
#ifdef HAVE_FF9920230928Z1M9
			show_trns_protocol(wp, TRNS_PROTO_MQTT_ZF, live_translate("smtgw.zf_mqtt"));
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
			show_trns_protocol(wp, TRNS_IOT_PLATFORM_ACCESS_PROTOCOL, "\xe7\x89\xa9\xe8\x81\x94\xe6\x84\x9f\xe7\x9f\xa5\xe5\xb9\xb3\xe5\x8f\xb0");
#endif
			
		}
		else if(nvram_match(trnsprosubsel,"3"))
		{
			//Clould
			show_trns_protocol(wp, TRNS_PROTO_ALI_YUN, live_translate("smtgw.aliyun"));
			show_trns_protocol(wp, TRNS_PROTO_BAIDU_IOT, live_translate("smtgw.baidu_iot"));
			show_trns_protocol(wp, TRNS_PROTO_MQTT_PUAOYUN, live_translate("smtgw.mqtt_puaoyun"));
			show_trns_protocol(wp, TRNS_PROTO_MQTT_GIZWITS, live_translate("smtgw.mqtt_gizwits"));
			show_trns_protocol(wp, TRNS_PROTO_AZURE, "Azure");
#ifdef HAVE_CTWING
			show_trns_protocol(wp, TRNS_PROTO_CTWING, live_translate("smtgw.qwing_ucloud"));
#endif
#ifdef HAVE_CTWING_NEW
			show_trns_protocol(wp, TRNS_PROTO_CTWING_NEW, live_translate("smtgw.qwing_ucloud"));
#endif
			#ifdef HAVE_FF62536000162198
			char szProtoBang[8]="";
			sprintf(szProtoBang, "%d", TRNS_PROTO_ZHENG_BANG);
			show_trns_protocol(wp, szProtoBang, live_translate("smtgw.zhengbang_iot"));
			#endif
			#ifdef HAVE_ONENET_HY
			show_trns_protocol(wp, TRNS_PROTO_ONENET_HY, live_translate("smtgw.onenet_hy"));
			#endif
			#ifdef HAVE_MQTT_ONENET
			/*show_trns_protocol(wp, TRNS_PROTO_ONENET, live_translate("smtgw.onenet"));
			show_trns_protocol(wp, TRNS_PROTO_ONENET_IOT, live_translate("smtgw.onenet_iot"));
			show_trns_protocol(wp, TRNS_PROTO_ONENET_STUDIO, "oneNET Studio");*/
			if(nvram_match("language", "chinese_simplified"))
			{
				show_trns_protocol(wp, TRNS_PROTO_ONENET_STUDIO, "OneNET物联网开放平台");
			}
			else
			{
				show_trns_protocol(wp, TRNS_PROTO_ONENET_STUDIO, "OneNET IoT Open Platform");
			}
#endif
#ifdef HAVE_FF6251100081521B
			show_trns_protocol(wp, TRNS_PROTO_XASN, live_translate("smtgw.xasn"));
#endif
#ifdef HAVE_ZHENGBANG
			show_trns_protocol(wp, TRNS_PROTO_ZHENGBANG, live_translate("smtgw.zhengbangyun_feed"));
#endif
#ifdef HAVE_FF625410001196A0
			show_trns_protocol(wp, TRNS_PROTO_MIXIOT, live_translate("smtgw.mixiot"));
#endif
#ifdef HAVE_FF62533000233ACD
			show_trns_protocol(wp, TRNS_PROTO_YUNKE_HAIRONG, live_translate("smtgw.hairong"));
#endif
#ifdef HAVE_MQTT_DAZK
			show_trns_protocol(wp, TRNS_PROTO_DAZK, live_translate("smtgw.dazk"));
#endif
#ifdef HAVE_GENYUN
			show_trns_protocol(wp, TRNS_PROTO_GENYUN, live_translate("smtgw.genyun"));
#endif
#ifdef HAVE_GEN_YUN_V4
			show_trns_protocol(wp, TRNS_PROTO_GENYUN_V4, live_translate("smtgw.genyun_v4"));
#endif
#ifdef HAVE_FF62536000162198_2
			show_trns_protocol(wp, TRNS_PROTO_ZHENGBANG_YUN, live_translate("smtgw.zhengbangyun"));
#endif
#ifdef HAVE_FF8520200404P0LL_2
			show_trns_protocol(wp, TRNS_PROTO_SANYUN, live_translate("smtgw.sanyun"));
#endif
#ifdef HAVE_HUAWEI_IOTDA
			#ifdef HAVE_FF80202210317W0A
			show_trns_protocol(wp, TRNS_PROTO_HUAWEI_IOTDA, "华为云数字工厂");
			#else
			show_trns_protocol(wp, TRNS_PROTO_HUAWEI_IOTDA, "HuaWei-IoTDA");
			#endif
#endif
#ifdef HAVE_FF6253300011388E
			show_trns_protocol(wp, TRNS_PROTO_UNILINK, live_translate("smtgw.unilink"));
#endif
#ifdef HAVE_FF62564000194A7B
			show_trns_protocol(wp, TRNS_PROTO_KC, live_translate("smtgw.kc"));
#endif
#ifdef HAVE_YFGW
			show_trns_protocol(wp, TRNS_PROTO_YFGW, live_translate("smtgw.yfgw"));
#endif
#ifdef HAVE_FF70202304116500
			show_trns_protocol(wp, TRNS_PROTO_VITO, live_translate("smtgw.vito"));
#endif
#ifdef HAVE_FF625310015053EB
			show_trns_protocol(wp, TRNS_PROTO_CTWING, live_translate("smtgw.qwing_ucloud"));
#endif
#ifdef HAVE_FF7980000009287F
            show_trns_protocol(wp, TRNS_PROTO_ITALY_MQTT, "Digicom Mqtt");
#endif
#ifdef HAVE_FF3420220524CD19
            show_trns_protocol(wp, TRNS_PROTO_RUBAN_IOT, live_translate("smtgw.ruban_iot"));
#endif
#ifdef HAVE_FF625350005989AD_G100
            show_trns_protocol(wp, TRNS_PROTO_QZDX, live_translate("smtgw.qzdx_mqtt"));
#endif
#ifdef HAVE_FF9920221027C2KV
            show_trns_protocol(wp, TRNS_PROTO_FZSW, live_translate("smtgw.fzsw_mqtt"));
#endif
#ifdef HAVE_FF6254400014381E
            show_trns_protocol(wp, TRNS_PROTO_DQY, live_translate("smtgw.dqy_mqtt"));
#endif
#ifdef HAVE_FF62536000139F7C
			show_trns_protocol(wp, TRNS_PROTO_LKPT, live_translate("smtgw.lkpt"));
#endif
#ifdef HAVE_FF1220210121KN7Q
		 show_trns_protocol(wp, TRNS_PROTO_MQTT_HM, "Humi");
#endif
#ifdef HAVE_FF2220220408RFBP
			show_trns_protocol(wp, TRNS_PROTO_TXY, live_translate("smtgw.txy_mqtt"));
#endif
#ifdef HAVE_FF62532000562275_JETLINK
			show_trns_protocol(wp, TRNS_PROTO_JETLINKS, live_translate("smtgw.jetlinks_mqtt"));
#endif
#ifdef HAVE_MQTT_CGY2
			show_trns_protocol(wp, TRNS_PROTO_CGY, live_translate("smtgw.cgy_mqtt"));
#endif
#ifdef HAVE_FF3820230308VGNK
		  	show_trns_protocol(wp, TRNS_PROTO_WZSW, live_translate("smtgw.wzsw"));
#endif
#ifdef HAVE_FF62531000190319_MQTT
		  	show_trns_protocol(wp, TRNS_PROTO_PANDA_MQTT, "panda-mqtt");
#endif
#ifdef HAVE_FF8520230417O8CI
		  	show_trns_protocol(wp, TRNS_PROTO_YSD_MQTT, "YSD_MQTT");
#endif
#ifdef HAVE_FF625310004168A1_AKS
			show_trns_protocol(wp, TRNS_PROTO_AKS_MQTT, "AKS MQTT");
#endif	
#ifdef HAVE_FF6253300015819B_MQTT
			show_trns_protocol(wp, TRNS_PROTO_IOT_MQTT, "IOT MQTT");
#endif	
#ifdef HAVE_FF6253300015819B_AES
			show_trns_protocol(wp, TRNS_PROTO_AES_MQTT, "MQTT-AES");
#endif	
		}else if(nvram_match(trnsprosubsel,"4")) {
			//protocol conversion
            #ifdef HAVE_FF1120221107APSU
            show_trns_protocol(wp, TRNS_PROTO_TCP_RZHCIOT, "TCP-RZHCIOT");
            #endif
			show_trns_protocol(wp, TRNS_PROTO_MRTU_MTCP, "MTCP/MRTU");
			//show_trns_protocol(wp, TRNS_PROTO_DLT645_MDBS_TCP, "DLT645->Mdbstcp");
			show_trns_protocol(wp, TRNS_PROTO_MDBS_RTU, "MODBUS_RTU");
			show_trns_protocol(wp, TRNS_PROTO_MDBS_TCP, "MODBUS_TCP");
			show_trns_protocol(wp, TRNS_PROTO_IEC101, "101");
			show_trns_protocol(wp, TRNS_PROTO_IEC104, "104");
			show_trns_protocol(wp, TRNS_PROTO_DNP3, "DNP3.0");
#ifdef HAVE_BACNET
			show_trns_protocol(wp, TRNS_PROTO_BACNET_BIP, "Bacnet_BIP");
#endif
			//show_trns_protocol(wp, TRNS_PROTO_BACNET_MSTP, "Bacnet_MSTP");
			show_trns_protocol(wp, TRNS_PROTO_OPC_UA, "OPC_UA");
			show_trns_protocol(wp, TRNS_PROTO_HJ212, "HJ212");
			show_trns_protocol(wp, TRNS_PROTO_SL651, "SL651");
		}
		else if(nvram_match(trnsprosubsel,"5"))
		{
			
			//websocket
			show_trns_protocol(wp, TRNS_PROTO_HTTP, "HTTP");
		}
		else if(nvram_match(trnsprosubsel,"6"))
		{
#ifdef HAVE_RESTFUL
			//restful
			show_trns_protocol(wp, TRNS_PROTO_RESTFUL, "RESTFUL");
#endif
		}
		else if(nvram_match(trnsprosubsel,"7"))
		{
#if defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
			//http server
			show_trns_protocol(wp, TRNS_PROTO_HTTP_SERVER, "HTTP SERVER");
#endif
		}
	}
}


void show_alarm_thresh_rule(webs_t wp, int count, char *datatype)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"threshrule%d\">\n",count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (!strcmp(datatype, "0")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "<");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (!strcmp(datatype, "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", ">");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (!strcmp(datatype, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "=");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (!strcmp(datatype, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "<=");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (!strcmp(datatype, "4")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", ">=");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "5");
	if (!strcmp(datatype, "5")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "!=");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "6");
	if (!strcmp(datatype, "6")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "&");


	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}

void show_alarm_threshold_head(webs_t wp)
{
//#if defined (HAVE_FF_MQTT)||defined(HAVE_AK_MQTT)
#if 1
	websWrite(wp, "<tr><th colspan=\"4\"><script type=\"text/javascript\">Capture(smtgw.alarmsettings)</script></th></tr>");
	websWrite(wp, "<tr>");
	websWrite(wp,"<th>SN</th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.dataID)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.alarmthrsh)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.ruls)</script></th>");	
	websWrite(wp, "</tr>");
#else
	websWrite(wp, "<tr><th colspan=\"3\">Data Alarm threshold</th></tr>");
	websWrite(wp, "<tr>");
	websWrite(wp,"<th>SN</th>");
	websWrite(wp,"<th>Data</th>");
	websWrite(wp,"<th>Threshold</th>");
		
	websWrite(wp, "</tr>");
#endif
	
}

void ej_show_alarm_threshold(webs_t wp, int argc, char_t ** argv)
{
	show_alarm_threshold_head(wp);

	char word[256]="";
	char *next, *wordlist;
	char cmdlist[MAXLEN] = "";
	strcpy(cmdlist,nvram_safe_get("alram_thresh_list"));

	int realcount = atoi(nvram_safe_get("alram_thresh_cnt"));
	int count = 0;
	wordlist = cmdlist;
	
	foreach(word, wordlist, next) {
		char *port = word;
		char dataid[64]="";
		char thresh[64]="";

		strcpy(dataid, strsep(&port, ","));
		strcpy(thresh, strsep(&port, ","));
		show_index_by_string(wp, count, "thresh");
		
		websWrite(wp,"<td><input name=\"threshid%d\" value=\"%s\" size=\"30\" maxlength=\"64\"  /></td>",count, dataid);
		websWrite(wp,"<td><input name=\"threshval%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, thresh);
//#if defined (HAVE_FF_MQTT)||defined(HAVE_AK_MQTT)
#if 1
		char rule[3]="";
		strcpy(rule, strsep(&port, ","));
		show_alarm_thresh_rule(wp, count, rule);
		//websWrite(wp,"<td><input name=\"threshrule%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",count, rule);
#endif
		count++;
		
	}
	int totalcount = count;
	int i = 0;
	
	for (i = count; i < realcount; i++){
		show_index_by_string(wp, i, "thresh");
		
		websWrite(wp,"<td><input name=\"threshid%d\" value=\"%s\" size=\"30\" maxlength=\"64\"  /></td>",i, "");
		websWrite(wp,"<td><input name=\"threshval%d\" value=\"%s\" size=\"6\" maxlength=\"24\"  /></td>",i, "");
//#if defined (HAVE_FF_MQTT)||defined(HAVE_AK_MQTT)
#if 1
		show_alarm_thresh_rule(wp, i, "");
#endif
	}
}


void show_opcua_IdentfierType(webs_t wp, int count, char *type, char *str)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"%s%d\">\n", str, count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (!strcmp(type, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "String");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (!strcmp(type, "0")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "Numeric");
/*
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (!strcmp(type, "4")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "Guid");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (!strcmp(type, "4")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "Guid");
			  
*/	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
	
}



void show_opcua_nodeclass(webs_t wp, int count, char *type, char *str)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"%s%d\">\n", str, count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (!strcmp(type, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "Variable");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (!strcmp(type, "1")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp,
			  ">\" + \"%s\" + \"</option>\");\n", "Object");

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
	
}


void show_opcua_table_head(webs_t wp)
{
	int curpage; 
	int totalpage;
	get_cur_page_cnt(&curpage, &totalpage, "opcua_cnt");


	char *colspan = "9";
#if defined(HAVE_COEF_FF62533000163F5A) || defined(HAVE_FF62544000359005) || defined(HAVE_FF3620220217P3WK) || defined(HAVE_FF59202101221IBC)
	colspan = "10";
#elif defined(HAVE_FF9020230208426O)
	colspan = "12";
#endif
#ifdef HAVE_FF2620201009IRML
        colspan = "7";
#elif defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF62535000239393_ROUERT) || defined(HAVE_FF625310004168A1_AKS)
        colspan = "9";
#endif
    

	websWrite(wp, "<tr><th colspan=\"%s\">OPC_UA(page %d/total %d)</th></tr>", colspan, curpage, totalpage);
	
	websWrite(wp, "<tr>");
		show_table_sn(wp);
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
        websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.groupID)</script></th>");
#elif HAVE_FF62535000239393_ROUERT
		websWrite(wp,"<th>service</th>");
#elif HAVE_FF625310004168A1_AKS 
		websWrite(wp,"<th>deviceID</th>");
#endif
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.staaddr)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.datatyp)</script></th>");
		websWrite(wp,"<th>NsIndex</th>");
		websWrite(wp,"<th>IdentfierType</th>");
		websWrite(wp,"<th>Identfier</th>");
		
		//websWrite(wp,"<th>NodeClass</th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.portid)</script></th>");
#ifdef HAVE_FF9020230208426O
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.threshold_condition)</script></th>");
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></th>");
#endif
#ifdef HAVE_FF62544000359005
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.eqpId)</script></th>");
#endif
#ifdef HAVE_FF59202101221IBC
		websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.unit)</script></th>");
#endif
		show_change_checkbox(wp);

		
	websWrite(wp, "</tr>");
}

int opc_ua_have_special_char_back(char *buf, char *out)
{
	int l = strlen(buf);
	int i = 0, j=0;
	//&quot;Tag4&quot;
	
	while(i<l) {
		if(buf[i]=='!') {
			out[j++]=',';
			//return 1;
			i++;
		}
		else if(buf[i]=='&') {
			out[j++]=' ';
			//return 1;
			i++;
		}else if(buf[i]=='"') {
			strcpy(out+j,"&quot;");
			i++;
			j+=strlen("&quot;");
		}else {
			out[j++] = buf[i++];
		}
		
	}
	
	return 0;
}

typedef struct opc_ua_pa_s {
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
   	 char groupID[32];
#elif HAVE_FF62535000239393_ROUERT
	char service_name[64];
#elif HAVE_FF625310004168A1_AKS 
	char deviceID[64];
#endif
	char devaddr[32];
	char IdentfierType[32];
	char NsIndex[32];
	char datatype[32];
	char Identfier[256];
#ifdef HAVE_FF59202101221IBC
	char unit[10];
#endif	
	char portid[256];
	char nodeclass[24];
#ifdef HAVE_FF9020230208426O
	char threshold[64];
	char threshold_condition[64];
	char eventyp[32];
#endif
#ifdef HAVE_FF3620220217P3WK
	char threshold[64];
	char threshold_condition[64];
	char reporttopic[128];
#endif
#ifdef HAVE_FF62544000359005
	char eqpId[128];
#endif
}opc_ua_pa_t;

void show_opc_ua_elm(webs_t wp, int count, char **port, opc_ua_pa_t *o)
{
	show_index_by_string(wp, count, "opcua");
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
    websWrite(wp,"<td><input name=\"opcua_groupID%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",count, o->groupID);
#elif HAVE_FF62535000239393_ROUERT
	websWrite(wp,"<td><input name=\"opcua_service_name%d\" value=\"%s\" size=\"4\" maxlength=\"64\"  /></td>",count, o->service_name);
#elif HAVE_FF625310004168A1_AKS 
	websWrite(wp,"<td><input name=\"opcua_deviceID%d\" value=\"%s\" size=\"4\" maxlength=\"64\"  /></td>",count, o->deviceID);
#endif
	websWrite(wp,"<td><input name=\"opcua_staaddr%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  /></td>",count, o->devaddr);
	show_s7_data_type( wp, count, o->datatype, "plc_datatype","");
	websWrite(wp,"<td><input name=\"opcua_ns%d\" value=\"%s\" size=\"2\" maxlength=\"12\"  /></td>",count, o->NsIndex);
	show_opcua_IdentfierType(wp, count, o->IdentfierType, "opcua_idt");
	
	websWrite(wp,"<td><input name=\"opcua_id%d\" value=\"%s\" size=\"16\" maxlength=\"256\"  onmouseover=\"this.title=this.value\" /></td>",count, o->Identfier);
	//show_opcua_nodeclass(wp, count, nodeclass, "opcua_node");
	websWrite(wp,"<td><input name=\"opcua_portid%d\" value=\"%s\" size=\"16\" maxlength=\"256\"  onmouseover=\"this.title=this.value\" /></td>",count, o->portid);
#ifdef HAVE_FF9020230208426O
	websWrite(wp,"<td><input name=\"threshold%d\" value=\"%s\" size=\"4\" maxlength=\"24\"  onblur=\"smtgw_is_number(this,'')\" /></td>",count, o->threshold);
	show_threshold_condition_type(wp, count, o->threshold_condition, 0);
	show_event_type(wp, count, o->eventyp, "opcua_eventyp");
#endif
#ifdef HAVE_FF62544000359005
	websWrite(wp,"<td><input name=\"eqpId%d\" value=\"%s\" size=\"4\" maxlength=\"128\"  /></td>",count, o->eqpId);
#endif
#ifdef HAVE_FF59202101221IBC
	websWrite(wp,"<td><input name=\"unit%d\" value=\"%s\" size=\"2\" maxlength=\"10\"  onmouseover=\"this.title=this.value\" /></td>",count, o->unit);
#endif
	show_comm_cust_elm(wp, count, "opcua", port, port?1:0, (void *)o);
		
}

void show_opcua_cmd_list(webs_t wp)
{

	unsigned char devtype[32]="";
	unsigned char chn_en[24]="";
	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	sprintf(chn_en, "chn_en%s", nvram_safe_get("chn"));
	if(nvram_match(chn_en, "1")&&(nvram_match_int(devtype, PLC_OPC_UA))) {
		//40 opc_ua
	}else {
		return;
	}
	int i,count = 0;
	char word[256]="";
	char *next, *wordlist;
	char cmd_cnt_s[32]="";
	char chn[4] = "";
	strcpy(chn,nvram_safe_get("chn"));
	
	sprintf(cmd_cnt_s, "opcua_cnt%s", chn);
	char cmd_buf[32]="";
	sprintf(cmd_buf, "opcua_cmd%s", chn);
	char cmdlist[MAXLEN*5] = "";
	strcpy(cmdlist,nvram_safe_get(cmd_buf));

	int realcount = atoi(nvram_safe_get(cmd_cnt_s));
	
	wordlist = cmdlist;

	opc_ua_pa_t opc_pa;
	opc_ua_pa_t *o;
	
	show_opcua_table_head(wp);
	int cmd_cnt = 0;
	foreach(word, wordlist, next) {
		char *port = word;
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			count++;
			continue;
		}
		memset(&opc_pa, 0, sizeof(opc_pa));
		o = &opc_pa;
		
		char Identfier[256]="";
		char dataid[256]="";
#if defined(HAVE_FF1620210517M635) || defined(HAVE_FF9920221027C2KV) || defined(HAVE_FF3620220217P3WK)
        strcpy(o->groupID, strsep(&port, ","));
#elif HAVE_FF62535000239393_ROUERT
		strcpy(o->service_name, strsep(&port, ","));
#elif HAVE_FF625310004168A1_AKS 
		strcpy(o->deviceID, strsep(&port, ","));
#endif
		strcpy(o->devaddr, strsep(&port, ","));
		strcpy(o->datatype, strsep(&port, ","));
		strcpy(o->NsIndex, strsep(&port, ","));
		strcpy(o->IdentfierType, strsep(&port, ","));
		strcpy(o->Identfier, strsep(&port, ","));
		
		opc_ua_have_special_char_back(Identfier, o->Identfier);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Identfier2:%s", o->Identfier);
		//strcpy(nodeclass, strsep(&port, ","));
		strcpy(dataid, strsep(&port, ","));
		opc_ua_have_special_char_back(dataid, o->portid);
#ifdef HAVE_FF9020230208426O
		strcpy(o->threshold, strsep(&port, ","));
		strcpy(o->threshold_condition, strsep(&port, ","));
		strcpy(o->eventyp, strsep(&port, ","));
#endif
#ifdef HAVE_FF62544000359005
		strcpy(o->eqpId, strsep(&port, ","));
#endif
#ifdef HAVE_FF59202101221IBC
		strcpy(o->unit, strsep(&port, ","));
#endif
		show_opc_ua_elm(wp, count, &port, o);

		count++;
		
	}

	for (i = count; i < realcount; i++){
		cmd_cnt++;
		if(!isdisplay(cmd_cnt, realcount)) {
			continue;
		}
		memset(&opc_pa, 0, sizeof(opc_pa));
		o = &opc_pa;
		show_opc_ua_elm(wp, i,NULL, o);
	}
}

void show_eth_menu(webs_t wp)
{
	int fixnum = 6;

	int i = 0, j=0;

	int ethcnt = atoi(nvram_safe_get("chnlistcnt"))-6;
	if(ethcnt<=0) {
		ethcnt = 1;

		nvram_set("chnlistcnt","7");
		nvram_set("chnlist", "1 2 3 4 5 6 7 ");
	}
	
	for(i=fixnum;i<fixnum+ethcnt;i++) {
		websWrite(wp,"<li id=\"one%d\" onclick=\"openTab(this.form,'%d')\" >ETH%d</li>", 1+i, 1+i, ++j);
		
	}
}

#ifdef HAVE_FF6251100140476E
void show_FF6251100140476E(webs_t wp)
{
	websWrite(wp,"<li id=\"one1\" onclick=\"openTab(this.form,'1')\" class=\"hover\">COM1</li>");
	websWrite(wp,"<li id=\"one6\" onclick=\"openTab(this.form,'6')\" >LAN1</li>");
	websWrite(wp,"<li id=\"one7\" onclick=\"openTab(this.form,'7')\" >LAN2</li>");
	websWrite(wp,"<li id=\"one8\" onclick=\"openTab(this.form,'8')\" >LAN3</li>");
	websWrite(wp,"<li id=\"one9\" onclick=\"openTab(this.form,'9')\" >LAN4</li>");
	websWrite(wp,"<li id=\"one10\" onclick=\"openTab(this.form,'10')\" >IO</li>");
}
#endif

<<<<<<< HEAD
=======
#if defined( HAVE_FNR130)||defined(HAVE_FNR120_CMIOT_MR880)
void show_fnr130_menubox_tab(webs_t wp)
{
				

	websWrite(wp,"<li id=\"one1\" onclick=\"openTab(this.form,'1')\" class=\"hover\">COM1</li>");
	websWrite(wp,"<li id=\"one2\" onclick=\"openTab(this.form,'2')\" >COM2</li>");

	show_eth_menu(wp);

}
#endif

#ifdef HAVE_IPQ4019
void show_fnr100_menubox_tab(webs_t wp)
{
	websWrite(wp,"<li id=\"one1\" onclick=\"openTab(this.form,'1')\" class=\"hover\">COM1</li>");
	show_eth_menu(wp);
}
#endif
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码

#ifdef HAVE_MTK7622
void show_mtk7622_menubox_tab(webs_t wp)
{
	websWrite(wp,"<li id=\"one1\" onclick=\"openTab(this.form,'1')\" class=\"hover\">RS232</li>");
	websWrite(wp,"<li id=\"one2\" onclick=\"openTab(this.form,'2')\" class=\"hover\">RS485-1</li>");
	websWrite(wp,"<li id=\"one3\" onclick=\"openTab(this.form,'3')\" class=\"hover\">RS485-2</li>");
	websWrite(wp,"<li id=\"one6\" onclick=\"openTab(this.form,'6')\" >IO</li>");
	show_eth_menu(wp);
}
#endif

<<<<<<< HEAD
=======
#if defined(HAVE_QCA9531) || defined(HAVE_FF3720200421ESEJ_R100)|| defined(HAVE_FF2820220530I7RW_R100V2) ||defined(HAVE_FF85900000052250)
void show_f3x26q_tab(webs_t wp)
{
	websWrite(wp,"<li id=\"one1\" onclick=\"openTab(this.form,'1')\" class=\"hover\">COM1</li>");
	show_eth_menu(wp);
}
#endif
#ifdef HAVE_FF3620220217P3WK
void ej_show_pointgroup_menubox_tab(webs_t wp)
{
	int fixnum = 6;

	int i = 0, j=0;
	int cnt = atoi(nvram_safe_get("pointgroupcnt"));
	char groupchn[10] = "";
	strcpy(groupchn,nvram_safe_get("groupchn"));
	if(strlen(groupchn) <= 0)
		nvram_set("groupchn","1");
	if(cnt<=1) {
		cnt = 1;
		nvram_set("pointgroupcnt","1");

		websWrite(wp,"<li id=\"one1\" onclick=\"openGroupTab(this.form,'1')\"  class=\"hover\">分组1</li>");
		return;
	}
	
	for(i=0;i<cnt;i++) {
		websWrite(wp,"<li id=\"one%d\" onclick=\"openGroupTab(this.form,'%d')\" >分组%d</li>", 1+i, 1+i, 1+i);
		
	}
}
#endif

>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
void ej_show_menubox_tab(webs_t wp, int argc, char_t ** argv)
{
		
#if HAVE_FF6251100140476E
	show_FF6251100140476E(wp);
<<<<<<< HEAD
=======
#elif defined(HAVE_FNR130)||defined(HAVE_FNR120_CMIOT_MR880)
	show_fnr130_menubox_tab(wp);
#elif  HAVE_IPQ4019
	show_fnr100_menubox_tab(wp);
#elif defined(HAVE_QCA9531) || defined(HAVE_FF3720200421ESEJ_R100) || defined(HAVE_FF2820220530I7RW_R100V2) ||defined(HAVE_FF85900000052250)
	show_f3x26q_tab(wp);
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
#elif HAVE_MTK7622
	show_mtk7622_menubox_tab(wp);
#else 

#ifdef HAVE_FF9920200616IXVV

	websWrite(wp,"<li id=\"one4\" onclick=\"openTab(this.form,'4')\" >485</li>");
//	show_eth_menu(wp);

#else
	websWrite(wp,"<li id=\"one1\" onclick=\"openTab(this.form,'1')\" class=\"hover\">COM1</li>");
<<<<<<< HEAD
=======
#ifndef HAVE_FF899000000014CF_SMTGW_F3x27
#ifdef HAVE_SMTGW_LORA
    websWrite(wp,"<li id=\"one2\" onclick=\"openTab(this.form,'2')\" >LORA</li>");
#endif
#if !(defined(HAVE_FF62533000369DBD_F3x26) || defined(HAVE_FF79100000068288) || defined(HAVE_SMTGW_R100)||defined(HAVE_IPQ4019)||defined(HAVE_QCA9531)|| defined(HAVE_FF3720200421ESEJ_R100)||defined(HAVE_SMTGW_R200) || defined(HAVE_SMTGW_3X36) || defined(HAVE_SMTGW_LORA) || defined(HAVE_FF77202203077N74))
	websWrite(wp,"<li id=\"one2\" onclick=\"openTab(this.form,'2')\" >COM2</li>");
	websWrite(wp,"<li id=\"one3\" onclick=\"openTab(this.form,'3')\" >COM3</li>");
#ifndef HAVE_FF62543000115AD4
	websWrite(wp,"<li id=\"one4\" onclick=\"openTab(this.form,'4')\" >COM4</li>");
#endif
#endif
#if !(defined(HAVE_F3x26TB_SER) || defined(HAVE_SMTGW_LORA) || defined(HAVE_SMTGW_R100) || defined(HAVE_FF79100000068288) || defined(HAVE_FF62533000369DBD_F3x26) || defined(HAVE_SMTGW_R200) || defined(HAVE_FF77202203077N74))
#if	!defined(HAVE_IPQ4019)
	websWrite(wp,"<li id=\"one5\" onclick=\"openTab(this.form,'5')\" >COM5</li>");
#endif
	websWrite(wp,"<li id=\"one6\" onclick=\"openTab(this.form,'6')\" >IO</li>");
#endif

#ifdef HAVE_SMTGW_R200
	websWrite(wp,"<li id=\"one6\" onclick=\"openTab(this.form,'6')\" >IO</li>");
#endif
#ifdef HAVE_FGD100_V1_1
	websWrite(wp,"<li id=\"one7\" onclick=\"openTab(this.form,'7')\" >ADC</li>");
#endif
#endif
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
	show_eth_menu(wp);
#endif
#endif

}
#ifdef HAVE_FF3620220217P3WK
#define MAX_TOPIC_CNT 10
void ej_show_topic_options(webs_t wp, int argc, char_t ** argv)
{
	int i = 0;
	char topiccnt[10] = "";
	sprintf(topiccnt,"topiccnt%s",nvram_safe_get("datasvrchn"));
	for(i=1;i<=MAX_TOPIC_CNT;i++) {
		char cntstr[10]="";
		sprintf(cntstr,"%d", i);
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", cntstr);
		if (nvram_match(topiccnt, cntstr)) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp,
				  ">\" + \"%s\" + \"</option>\");\n", cntstr);
	}
}

void show_bind_topic(int flag, webs_t wp, int count, char *topic_value, int idx)
{
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"bind_topic%d%d\">\n", idx,count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");
	s_select_option_t sl[50];
	int centcnt = atoi(nvram_safe_get("centercnt"));
	int topiccnt = 0;
	char pub_topic[128] = "";
	//char pub_topic_value[20] = "";
	char lab[256] = "";

	char topiccnt_val[10] = "";
	for(int i = 0; i < centcnt;i++)
	{
		sprintf(topiccnt_val,"topiccnt%d",i+1);
		int topiccnt_i = atoi(nvram_safe_get(topiccnt_val));
		for(int j = 0; j < topiccnt_i;j++)
		{
			sprintf(pub_topic,"pub_topic%d%d",i+1,j);
			//sprintf(pub_topic_value,"%d%d",i+1,j);
			if(strlen(nvram_safe_get(pub_topic)) > 0)
			{
				sprintf(lab,"数据中心%dTopic%d:{%s}",i+1,j+1,nvram_safe_get(pub_topic));
				sl[topiccnt].option_val = (char*)malloc(10*sizeof(char));
				sl[topiccnt].option_lab = (char*)malloc(256*sizeof(char));
				sl[topiccnt].curval = (char*)malloc(10*sizeof(char));
				sprintf(sl[topiccnt].option_val,"%d%d",i+1,j);
				//strcpy(sl[topiccnt].option_val,pub_topic_value);
				strcpy(sl[topiccnt].option_lab,lab);
				strcpy(sl[topiccnt].curval,topic_value);
				topiccnt++;
			}
		}
	}
	for(int k=0;k<topiccnt;k++) {
		smtgw_show_select_option(wp, &sl[k]);
	}

	if(topiccnt == 0)
	{
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\" selected=\\\"selected\\\">\" + \"%s\" + \"</option>\");\n","00","无");
	
	}
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");

_mem_free:
	for(int ii = 0; ii < topiccnt;ii++)
	{
		if(sl[ii].option_val != NULL)
			free(sl[ii].option_val);

		if(sl[ii].option_lab != NULL)
			free(sl[ii].option_lab);

		if(sl[ii].curval != NULL)
			free(sl[ii].curval);
	}
}
void show_change_type(int flag, webs_t wp, int count, char *change_type_value, int idx)
{
	websWrite(wp, "<td><select name=");
	// if(flag) {
	// 	unsigned char devtype[32]="";
	// 	sprintf(devtype, "devtyp%s", nvram_safe_get("chn"));
	// 	websWrite(wp, "\"datatype00\" id=\"datatype00\" onchange=\"batch_add_datatype_change(%s,%s,'None')\" >\n",nvram_safe_get("chn"),nvram_safe_get(devtype));
		
	// }
	// else {
		websWrite(wp, "\"change_type%d%d\">\n", idx,count);
	//}
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	s_select_option_t sl[]={
		{"1","smtgw.increase", change_type_value}, {"2","smtgw.reduce", change_type_value},
	};
	int cnt= sizeof(sl)/sizeof(sl[0]);
	int i;
	for(i=0;i<cnt;i++) {
		smtgw_show_select_option(wp, &sl[i]);
	}

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}
#endif


void ej_show_center_options(webs_t wp, int argc, char_t ** argv)
{
	int i = 0;
	
	for(i=1;i<=CENTERCNT;i++) {
		char cntstr[10]="";
		sprintf(cntstr,"%d", i);
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", cntstr);
		if (nvram_match("centercnt", cntstr)) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp,
				  ">\" + \"%s\" + \"</option>\");\n", cntstr);
	}

}

#ifdef HAVE_FF3620220217P3WK
void ej_show_mult_topic_input(webs_t wp, int argc, char_t ** argv)
{
	int i = 0;
	char topiccnt[10] = "";
	char datasvrchn[10] = "";
	strcpy(datasvrchn,nvram_safe_get("datasvrchn"));
	sprintf(topiccnt,"topiccnt%s",datasvrchn);

	int cnt = atoi(nvram_safe_get(topiccnt));
	char pub_topic[10] = "";
	for(i=0;i<cnt;i++) {
		sprintf(pub_topic,"pub_topic%s%d",datasvrchn,i);
		websWrite(wp, "<div class= \"setting\" id=\"id_pubtopic%d\">",i);
		websWrite(wp, "<div class = \"label\">Publish Topic %d</div>",i+1);
		websWrite(wp, "<input name=\"%s\" size=\"25\" maxlength=\"80\" value=\"%s\"/>",pub_topic,nvram_safe_get(pub_topic));
		websWrite(wp, "</div>");
		
	}
}
#endif

void ej_show_datasvr_menubox_tab(webs_t wp, int argc, char_t ** argv)
{
	int i = 0;

	int centcnt = atoi(nvram_safe_get("centercnt"));

	for(i=0;i<centcnt;i++) {
#ifdef HAVE_ROUERT_FF78500000043BF6
		if(i==0)
			websWrite(wp,"<li id=\"datasvrone%d\" onclick=\"Datasvr_openTab(this.form,'%d')\" class=\"hover\">Master %d</li>", i+1, i+1, i+1);
		else
			websWrite(wp,"<li id=\"datasvrone%d\" onclick=\"Datasvr_openTab(this.form,'%d')\" >Master %d</li>", i+1, i+1, i+1);
#else
		if(i==0)
			websWrite(wp,"<li id=\"datasvrone%d\" onclick=\"Datasvr_openTab(this.form,'%d')\" class=\"hover\"><script type=\"text/javascript\">Capture(smtgw.datacenter)</script>%d</li>", i+1, i+1, i+1);
		else
			websWrite(wp,"<li id=\"datasvrone%d\" onclick=\"Datasvr_openTab(this.form,'%d')\" ><script type=\"text/javascript\">Capture(smtgw.datacenter)</script>%d</li>", i+1, i+1, i+1);
#endif
		
	}
}
#if defined(HAVE_DISPLAY_SUBDEV)
void ej_show_subdev_datasvr_menubox_tab(webs_t wp, int argc, char_t ** argv)
{
	int i = 0;

	int centcnt = atoi(nvram_safe_get("centercnt"));

	for(i=0;i<centcnt;i++)
    {
		if(i==0)
			websWrite(wp,"<li id=\"subdevdatasvrone%d\" onclick=\"Subdev_Datasvr_openTab(this.form,'%d')\" class=\"hover\"><script type=\"text/javascript\">Capture(smtgw.datacenter)</script>%d</li>", i+1, i+1, i+1);
		else
			websWrite(wp,"<li id=\"subdevdatasvrone%d\" onclick=\"Subdev_Datasvr_openTab(this.form,'%d')\" ><script type=\"text/javascript\">Capture(smtgw.datacenter)</script>%d</li>", i+1, i+1, i+1);
	}
}
#endif
void show_remote_address(webs_t wp)
{

	char trnspro[64]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));

	s_input_t s[] =  {
		{"smtgw.server_addr", "ser_remoteip", 30, 84, nvram_safe_get_val_by_chn,-1},
		{"smtgw.server_port", "ser_remoteport", 6, 24, nvram_safe_get_val_by_chn,-1},
	};
		
    #ifdef HAVE_FF13202108201D1M
    char port_s[24]="";
    sprintf(port_s, "ser_switch_port%s", nvram_safe_get("datasvrchn"));
    #endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	show_center_enable(wp);
#endif	
	websWrite(wp, "<div id=\"id_remote_client\">");
	
	//if(!nvram_match_int(trnspro,TRNS_PROTO_ALI_YUN)) {
		smtgw_show_input_widget(wp, &s[0]);
	//}
    
    #ifdef HAVE_FF13202108201D1M
  
    if(nvram_match(trnspro, "58")) {
        websWrite(wp,"<div class=\"setting\">");
    	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.env_port)</script>&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
    	websWrite(wp,"<input name=\"ser_remoteport\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get(port));
    	websWrite(wp,"</div>");

        websWrite(wp,"<div class=\"setting\">");
    	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.switch_port)</script>&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
    	websWrite(wp,"<input name=\"ser_switch_port\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get(port_s));
    	websWrite(wp,"</div>");
    	websWrite(wp,"</div>");
    } else {
        websWrite(wp,"<div class=\"setting\">");
    	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.server_port)</script>&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
    	websWrite(wp,"<input name=\"ser_remoteport\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get(port));
    	websWrite(wp,"</div>");
        websWrite(wp,"</div>");
    }
    #else
	smtgw_show_input_widget(wp, &s[1]);
    websWrite(wp,"</div>");
    #endif

}

void show_listen_port(webs_t wp)
{
	char listen_port[64]="";
	sprintf(listen_port, "listen_port%s", nvram_safe_get("datasvrchn"));
		
	websWrite(wp, "<div id=\"id_listen_port\">");
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.listen_port)</script></div>");
	websWrite(wp,"<input name=\"listen_port\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(listen_port));
	websWrite(wp,"</div>");
	websWrite(wp,"</div>");
}

void show_modbus_addr(webs_t wp)
{
#ifdef HAVE_FF5620211129SI74
	return;
#endif
    #ifdef HAVE_FF13202108201D1M
    char trnspro[64]="";
    sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
    if(!nvram_match(trnspro, "58")) {
        char modbus_addr[64]="";
    	sprintf(modbus_addr, "mdbsslid%s", nvram_safe_get("datasvrchn"));
    	websWrite(wp, "<div id=\"id_modbus_addr\">");
    	websWrite(wp,"<div class=\"setting\">");
    	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.modaddr)</script></div>");
    	websWrite(wp,"<input name=\"mdbsslid\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(modbus_addr));
    	websWrite(wp,"</div>");
    	websWrite(wp,"</div>");
    }
    #else
	char modbus_addr[64]="";
	sprintf(modbus_addr, "mdbsslid%s", nvram_safe_get("datasvrchn"));
	websWrite(wp, "<div id=\"id_modbus_addr\">");
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.modaddr)</script></div>");
	websWrite(wp,"<input name=\"mdbsslid\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(modbus_addr));
	websWrite(wp,"</div>");
	websWrite(wp,"</div>");
    #endif
    #ifdef HAVE_ZM100
    char well_type[64]="";
    sprintf(well_type, "well_type%s", nvram_safe_get("datasvrchn"));

    char pre_meter_type1[64]="";
    sprintf(pre_meter_type1, "pre_meter_type1%s", nvram_safe_get("datasvrchn"));
    char pre_meter_type2[64]="";
    sprintf(pre_meter_type2, "pre_meter_type2%s", nvram_safe_get("datasvrchn"));
    char pre_meter_type3[64]="";
    sprintf(pre_meter_type3, "pre_meter_type3%s", nvram_safe_get("datasvrchn"));

    char temp_meter_type[64]="";
    sprintf(temp_meter_type, "temp_meter_type%s", nvram_safe_get("datasvrchn"));
    websWrite(wp, "<div class=\"setting\">");
    websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.well_name)</script></div>");
	websWrite(wp,"<input name=\"well_name1\" value=\"%s\" size=\"18\"maxlength=\"24\"/>&nbsp;&nbsp;&nbsp;&nbsp;",nvram_safe_get("well_name1"));
    websWrite(wp, "</div>");



	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.gongtu_col_point)</script></div>");
	websWrite(wp,"<input name=\"gongtu_col_point\" value=\"%s\" size=\"8\" maxlength=\"20\"/>",nvram_safe_get("gongtu_col_point"));
	websWrite(wp,"</div>");

    websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.gongtu_up_time)</script></div>");
	websWrite(wp,"<input name=\"gongtu_up_time\" value=\"%s\" size=\"8\" maxlength=\"20\"/>",nvram_safe_get("gongtu_up_time"));
	websWrite(wp,"</div>");

    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(modbus.gongtu_mode)</script></div>");
	websWrite(wp, "<select name=");
	websWrite(wp, "\"gongtu_mode\" onchange=\"Well_type_change(this.form.well_type.selectedIndex, this.form)\" >\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match("gongtu_mode", "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.gongtu_real + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match("gongtu_mode", "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.gongtu_orgin + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match("gongtu_mode", "3"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.gongtu_simu + \"</option>\");\n");
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</div>");


    
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(modbus.well_type)</script></div>");
	websWrite(wp, "<select name=");
	websWrite(wp, "\"well_type\" onchange=\"Well_type_change(this.form.well_type.selectedIndex, this.form)\" >\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(well_type, "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.oil_well + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(well_type, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.gas_well + \"</option>\");\n");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</div>");
    websWrite(wp, "<div id=\"id_oil_well\">");

    websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.pressure_group_num)</script></div>");
	websWrite(wp,"<input name=\"p_group_num1\" value=\"%s\" size=\"4\" maxlength=\"10\"  />&nbsp;&nbsp;&nbsp;&nbsp;",nvram_safe_get("p_group_num1"));
    websWrite(wp,"<input name=\"p_meter_num1\" value=\"%s\" size=\"4\" maxlength=\"10\"  />&nbsp;&nbsp;&nbsp;&nbsp;",nvram_safe_get("p_meter_num1"));

    websWrite(wp, "<select name=");
	websWrite(wp, "\"pre_meter_type1\">\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(pre_meter_type1, "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.oil_pressure + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(pre_meter_type1, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.back_pressure + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(pre_meter_type1, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.casing_pressure + \"</option>\");\n");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
    websWrite(wp,"</div>");

    websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.pressure_group_num)</script></div>");
	websWrite(wp,"<input name=\"p_group_num2\" value=\"%s\" size=\"4\" maxlength=\"10\"  />&nbsp;&nbsp;&nbsp;&nbsp;",nvram_safe_get("p_group_num2"));
    websWrite(wp,"<input name=\"p_meter_num2\" value=\"%s\" size=\"4\" maxlength=\"10\"  />&nbsp;&nbsp;&nbsp;&nbsp;",nvram_safe_get("p_meter_num2"));

    websWrite(wp, "<select name=");
	websWrite(wp, "\"pre_meter_type2\">\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(pre_meter_type2, "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.oil_pressure + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(pre_meter_type2, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.back_pressure + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(pre_meter_type2, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.casing_pressure + \"</option>\");\n");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
    websWrite(wp,"</div>");

    websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.pressure_group_num)</script></div>");
	websWrite(wp,"<input name=\"p_group_num3\" value=\"%s\" size=\"4\" maxlength=\"10\"  />&nbsp;&nbsp;&nbsp;&nbsp;",nvram_safe_get("p_group_num3"));
    websWrite(wp,"<input name=\"p_meter_num3\" value=\"%s\" size=\"4\" maxlength=\"10\"  />&nbsp;&nbsp;&nbsp;&nbsp;",nvram_safe_get("p_meter_num3"));

    websWrite(wp, "<select name=");
	websWrite(wp, "\"pre_meter_type3\">\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(pre_meter_type3, "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.oil_pressure + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(pre_meter_type3, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.back_pressure + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(pre_meter_type3, "3")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.casing_pressure + \"</option>\");\n");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
    websWrite(wp,"</div>");

    /*websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.temperature_group_num)</script></div>");
	websWrite(wp,"<input name=\"t_group_num\" value=\"%s\" size=\"4\" maxlength=\"10\"  />&nbsp;&nbsp;&nbsp;&nbsp;",nvram_safe_get("t_group_num"));
    websWrite(wp,"<input name=\"t_meter_num\" value=\"%s\" size=\"4\" maxlength=\"10\"  />&nbsp;&nbsp;&nbsp;&nbsp;",nvram_safe_get("t_meter_num"));
	

    websWrite(wp, "<select name=");
	websWrite(wp, "\"temp_meter_type\" >\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(temp_meter_type, "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.oil_well + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(temp_meter_type, "2")) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + modbus.gas_well + \"</option>\");\n");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
    websWrite(wp,"</div>");*/
    
    websWrite(wp,"</div>");
    #endif
}


void show_ff_manufacturer(webs_t wp)
{
	char trnspro[48]="";
	char ff_manufacturer[32]="";
#ifdef HAVE_SMTGW_V25
	sprintf(ff_manufacturer, "ff_manufacturer%s", nvram_safe_get("datasvrchn"));
#else
	sprintf(ff_manufacturer, "ff_manufacturer");
#endif
	
		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.manufacturer)</script></div>");
		websWrite(wp, "<select name=\"ff_manufacturer\" >");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(ff_manufacturer, "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.default + \"</option>\");\n");

		
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");
						    
		websWrite(wp, "</div>");
	
}

void show_custom_fmt(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	s_select_t s[]={
		{"smtgw.pkgformt", "pkgformt", "1,2","Text,Hex", -1,NULL, nvram_match_by_svrchn},
	};
	smtgw_show_select_widget(wp, &s[0]);
}

void show_custom_pkg(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	s_spaceradio_t s[]= {
		{"smtgw.custom_pkg_en","custom_pkg_en","custom_pkg_enable_v25", nvram_match_by_svrchn},
	};
	smtgw_show_spaceradio_widget(wp, &s[0]);
}

void show_rgst_hrt(webs_t wp)
{
	websWrite(wp,"<div  id=\"id_custom_pkg\">");
	show_custom_fmt(wp);
	s_input_t s[] =  {
		{"smtgw.regstpkg", "regstpkg", 40, 64, nvram_safe_get_val_by_chn,-1},
		{"smtgw.hrtpkg", "hrtpkg", 40, 64, nvram_safe_get_val_by_chn,-1},
	};
	smtgw_show_input_widget(wp, &s[0]);
	smtgw_show_input_widget(wp, &s[1]);
	
	websWrite(wp,"</div>");
}
#ifdef HAVE_FF62511000835C60
void  ej_nvram_else_match_taskchn(webs_t wp, int argc, char_t ** argv)
{
	char taskchn[48]="";
	sprintf(taskchn, "taskchn%s", nvram_safe_get("datasvrchn"));
    char arg0[64] = "";
    sprintf(arg0,"%s%s",argv[0], nvram_safe_get(taskchn));
    if (nvram_match(arg0, argv[1]))
            websWrite(wp, argv[2]);
    else
            websWrite(wp, argv[3]);
    return;
}

void show_menumession_tab(webs_t wp)
{
	websWrite(wp,"<li id=\"taskone1\" onclick=\"Task_openTab(this.form,'1')\" class=\"hover\">TASK1</li>");
	websWrite(wp,"<li id=\"taskone2\" onclick=\"Task_openTab(this.form,'2')\" >TASK2</li>");
	websWrite(wp,"<li id=\"taskone3\" onclick=\"Task_openTab(this.form,'3')\" >TASK3</li>");
	websWrite(wp,"<li id=\"taskone4\" onclick=\"Task_openTab(this.form,'4')\" >TASK4</li>");
	websWrite(wp,"<li id=\"taskone5\" onclick=\"Task_openTab(this.form,'5')\" >TASK5</li>");
	websWrite(wp,"<li id=\"taskone6\" onclick=\"Task_openTab(this.form,'6')\" >TASK6</li>");
}

void show_base_collect_mession(webs_t wp)
{
	char taskchn[48]="";
	sprintf(taskchn, "taskchn%s", nvram_safe_get("datasvrchn"));
	char taskchn_en[48]="";
	sprintf(taskchn_en, "taskchn_en%s", nvram_safe_get(taskchn));
	char proto_check[48]="";
	sprintf(proto_check, "proto_check%s", nvram_safe_get(taskchn));
	char rtu_aplproto[48]="";
	sprintf(rtu_aplproto, "rtu_aplproto%s", nvram_safe_get(taskchn));
	char task_rtu_addr[48]="";
	sprintf(task_rtu_addr, "task_rtu_addr%s", nvram_safe_get(taskchn));
	char task_rtu_wellnum[48]="";
	sprintf(task_rtu_wellnum, "task_rtu_wellnum%s", nvram_safe_get(taskchn));
	char oilpressure_aplproto[48]="";
	sprintf(oilpressure_aplproto, "oilpressure_aplproto%s", nvram_safe_get(taskchn));
	char oilpressure_addr[48]="";
	sprintf(oilpressure_addr, "oilpressure_addr%s", nvram_safe_get(taskchn));
	char caspressure_aplproto[48]="";
	sprintf(caspressure_aplproto, "caspressure_aplproto%s", nvram_safe_get(taskchn));
	char caspressure_addr[48]="";
	sprintf(caspressure_addr, "caspressure_addr%s", nvram_safe_get(taskchn));
	char flow_aplproto[48]="";
	sprintf(flow_aplproto, "flow_aplproto%s", nvram_safe_get(taskchn));
	char flow_addr[48]="";
	sprintf(flow_addr, "flow_addr%s", nvram_safe_get(taskchn));
	char block_valve_aplproto[48]="";
	sprintf(block_valve_aplproto, "block_valve_aplproto%s", nvram_safe_get(taskchn));
	char block_valve_addr[48]="";
	sprintf(block_valve_addr, "block_valve_addr%s", nvram_safe_get(taskchn));
	

    websWrite(wp, "<div id=\"id_gwiddr\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.gwipaddr)</script></div>");
	websWrite(wp, "<input name=\"gwipaddr\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get("gwipaddr"));
	websWrite(wp, "</div>");
    websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_jffs_per\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.jffs_clrper)</script></div>");
	websWrite(wp, "<input name=\"jffs_per\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get("jffs_per"));
	websWrite(wp, "</div>");
    websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_record_max\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.record_max)</script></div>");
	websWrite(wp, "<input name=\"record_max\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get("record_max"));
	websWrite(wp, "</div>");
    websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_delete_num\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.delete_num)</script></div>");
	websWrite(wp, "<input name=\"delete_num\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get("delete_num"));
	websWrite(wp, "</div>");
    websWrite(wp, "</div>");
#if 0
    websWrite(wp, "<div id=\"id_collect_mession_cnt\">");
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.collect_mession_cnt)</script></div>");
	websWrite(wp, "<select name=\"collect_mession_cnt\" \">");
	websWrite(wp, "<script type=\"text/javascript\">\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match("collect_mession_cnt", "1")) 
    {
	    websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + 1 + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match("collect_mession_cnt", "2")) 
    {
	    websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + 2 + \"</option>\");\n");

    websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match("collect_mession_cnt", "3")) 
    {
	    websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + 3 + \"</option>\");\n");

    websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (nvram_match("collect_mession_cnt", "4")) 
    {
	    websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + 4 + \"</option>\");\n");

    websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "5");
	if (nvram_match("collect_mession_cnt", "5")) 
    {
	    websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + 5 + \"</option>\");\n");

    websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "6");
	if (nvram_match("collect_mession_cnt", "6")) 
    {
	    websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + 6 + \"</option>\");\n");
	websWrite(wp, "</script>\n");
	websWrite(wp, "</select>\n");
					    
	websWrite(wp, "</div>");
    websWrite(wp, "</div>");
#endif	
	websWrite(wp, "<div id=\"id_battery_addr\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.battery_addr)</script></div>");
	websWrite(wp, "<input name=\"battery_addr\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get("battery_addr"));
	websWrite(wp, "</div>");
    websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_battery_aplproto\">");
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.battery_aplproto)</script></div>");
	websWrite(wp, "<select name=\"battery_aplproto\" \">");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match("battery_aplproto", "0")) 
    {
	    websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + share.none + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match("battery_aplproto", "1")) 
    {
	    websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"ViewStar\" + \"</option>\");\n");
	websWrite(wp, "</script>\n");
	websWrite(wp, "</select>\n");					    
	websWrite(wp, "</div>");
    websWrite(wp, "</div>");
	
	websWrite(wp, "<div id=\"id_storage_mode\">");
    websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\">Storage Mode</div>");
	websWrite(wp, "<select name=\"storage_mode\" \">");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match("storage_mode", "0")) 
    {
	    websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"Mem\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match("storage_mode", "1")) 
    {
	    websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"TF Card\" + \"</option>\");\n");
	websWrite(wp, "</script>\n");
	websWrite(wp, "</select>\n");					    
	websWrite(wp, "</div>");
    websWrite(wp, "</div>");
		
    websWrite(wp, "<div id=\"id_collect_mession\">");
    websWrite(wp, "<fieldset>");
    websWrite(wp, "<legend><script type=\"text/javascript\">Capture(smtgw.task_config)</script></legend>");
    websWrite(wp, "<div class=\"Menubox\">");
    websWrite(wp, "<ul>");
    show_menumession_tab(wp);
    websWrite(wp, "</ul>");
    websWrite(wp, "</div>");
    websWrite(wp, "</fieldset>");

	websWrite(wp, "<div style=\"overflow-x:auto;\">");
	websWrite(wp, "<fieldset>");

	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.enb)</script></div>");
	websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"taskchn_en\" onclick=\"task_cfg_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(smtgw.enable)</script></input>&nbsp;\n", nvram_match(taskchn_en,  "1") ?"checked=\"checked\"" : "");
    websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"taskchn_en\" onclick=\"task_cfg_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(smtgw.disable)</script></input>\n", nvram_match(taskchn_en,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp, "</div>");
	
	websWrite(wp, "<div id=\"id_task_cfg\">");
	#if 0
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.catype)</script></div>");
	websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"proto_check\"  %s>OTHER</input>&nbsp;\n", nvram_match(proto_check,  "1") ?"checked=\"checked\"" : "");
    websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"proto_check\"  %s>RTU</input>\n", nvram_match(proto_check,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp, "</div>");
	#endif
	//if(!nvram_match(proto_check, "1"))
	{
	    websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.rtu_aplproto)</script></div>");
		websWrite(wp, "<select name=\"rtu_aplproto\" \">");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(rtu_aplproto, "0")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.none_rtu + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(rtu_aplproto, "1")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.tengkong_rtu + \"</option>\");\n");
	    websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match(rtu_aplproto, "2")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.tengkong_rtu_cq + \"</option>\");\n");
		websWrite(wp, "</script>\n");
		websWrite(wp, "</select>\n");					    
	    websWrite(wp, "</div>");
		
		websWrite(wp, "<div id=\"id_task_rtu_addr\">");
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.devaddr)</script></div>");
		websWrite(wp, "<input name=\"task_rtu_addr\" value=\"%s\" size=\"6\" maxlength=\"24\"  />", nvram_safe_get(task_rtu_addr));
		websWrite(wp, "</div>");
	    websWrite(wp, "</div>");

		websWrite(wp, "<div id=\"id_task_rtu_wellnum\">");
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.wellnum)</script></div>");
		websWrite(wp, "<input name=\"task_rtu_wellnum\" value=\"%s\" size=\"6\" maxlength=\"24\"  />", nvram_safe_get(task_rtu_wellnum));
		websWrite(wp, "</div>");
	    websWrite(wp, "</div>");
	}
	//else
	{
		//----------------1
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.oilpressure_aplproto)</script></div>");
		websWrite(wp, "<select name=\"oilpressure_aplproto\" \">");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(oilpressure_aplproto, "0")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + share.none + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(oilpressure_aplproto, "1")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"ACD(ASCII)\" + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match(oilpressure_aplproto, "2")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"ACD(Modbus)\" + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
		if (nvram_match(oilpressure_aplproto, "3")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_xajz + \"</option>\");\n");
		websWrite(wp, "</script>\n");
		websWrite(wp, "</select>\n");					    
	    websWrite(wp, "</div>");
		
		websWrite(wp, "<div id=\"id_oilpressure_addr\">");
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.oilpressure_addr)</script></div>");
		websWrite(wp, "<input name=\"oilpressure_addr\" value=\"%s\" size=\"6\" maxlength=\"24\"  />", nvram_safe_get(oilpressure_addr));
		websWrite(wp, "</div>");
	    websWrite(wp, "</div>");
		//-----------------2
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.caspressure_aplproto)</script></div>");
		websWrite(wp, "<select name=\"caspressure_aplproto\" \">");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(caspressure_aplproto, "0")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + share.none + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(caspressure_aplproto, "1")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"ACD(ASCII)\" + \"</option>\");\n");
	    websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match(caspressure_aplproto, "2")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"ACD(Modbus)\" + \"</option>\");\n");
	    websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	    if (nvram_match(caspressure_aplproto, "3")) 
	    {
	        websWrite(wp, " selected=\\\"selected\\\"");
	    }
	    websWrite(wp, ">\"  + smtgw.protocol_xajz + \"</option>\");\n");
		websWrite(wp, "</script>\n");
		websWrite(wp, "</select>\n");					    
	    websWrite(wp, "</div>");
		
		websWrite(wp, "<div id=\"id_caspressure_addr\">");
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.caspressure_addr)</script></div>");
		websWrite(wp, "<input name=\"caspressure_addr\" value=\"%s\" size=\"6\" maxlength=\"24\"  />", nvram_safe_get(caspressure_addr));
		websWrite(wp, "</div>");
	    websWrite(wp, "</div>");
		//-----------3
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.flow_aplproto)</script></div>");
		websWrite(wp, "<select name=\"flow_aplproto\" \">");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(flow_aplproto, "0")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + share.none + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(flow_aplproto, "1")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_jy + \"</option>\");\n");
	    websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match(flow_aplproto, "2")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_fx + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
		if (nvram_match(flow_aplproto, "3")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_qylx + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
		if (nvram_match(flow_aplproto, "4")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_tx_1_2 + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "5");
		if (nvram_match(flow_aplproto, "5")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_tx_1_3 + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "6");
		if (nvram_match(flow_aplproto, "6")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_tx_a2 + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "7");
		if (nvram_match(flow_aplproto, "7")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_zy + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "8");
		if (nvram_match(flow_aplproto, "8")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_hh + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "9");
		if (nvram_match(flow_aplproto, "9")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_yn + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "10");
		if (nvram_match(flow_aplproto, "10")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_tiwgf + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "11");
		if (nvram_match(flow_aplproto, "11")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"ACD(Modbus)\" + \"</option>\");\n");
	    websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "12");
	    if (nvram_match(flow_aplproto, "12")) 
	    {
	        websWrite(wp, " selected=\\\"selected\\\"");
	    }
	    websWrite(wp, ">\"  + smtgw.protocol_xajz + \"</option>\");\n");
		websWrite(wp, "</script>\n");
		websWrite(wp, "</select>\n");					    
	    websWrite(wp, "</div>");
		
		websWrite(wp, "<div id=\"id_flow_addr\">");
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.flow_addr)</script></div>");
		websWrite(wp, "<input name=\"flow_addr\" value=\"%s\" size=\"6\" maxlength=\"24\"  />", nvram_safe_get(flow_addr));
		websWrite(wp, "</div>");
	    websWrite(wp, "</div>");
		//---------4
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.block_valve_aplproto)</script></div>");
		websWrite(wp, "<select name=\"block_valve_aplproto\" \">");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(block_valve_aplproto, "0")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + share.none + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(block_valve_aplproto, "1")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_ht_3 + \"</option>\");\n");
	    websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match(block_valve_aplproto, "2")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_ht_hl + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
		if (nvram_match(block_valve_aplproto, "3")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_stc + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
		if (nvram_match(block_valve_aplproto, "4")) 
	    {
		    websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.protocol_zbd + \"</option>\");\n");
		websWrite(wp, "</script>\n");
		websWrite(wp, "</select>\n");					    
	    websWrite(wp, "</div>");
		
		websWrite(wp, "<div id=\"id_block_valve_addr\">");
		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.block_valve_addr)</script></div>");
		websWrite(wp, "<input name=\"block_valve_addr\" value=\"%s\" size=\"6\" maxlength=\"24\"  />", nvram_safe_get(block_valve_addr));
		websWrite(wp, "</div>");
	    websWrite(wp, "</div>");
	}
	//-------5
	websWrite(wp, "</div>");//id_task_cfg
	
	websWrite(wp, "</fieldset>");
	
	websWrite(wp, "</div>");	
    websWrite(wp, "</div>");
}
#endif
void show_datastore(webs_t wp)
{
	char trnspro[48]="";
	char store_mode[32]="";
	char clear_data[24]="";
	sprintf(store_mode, "store_mode%s", nvram_safe_get("datasvrchn"));
	sprintf(clear_data, "clear_data%s", nvram_safe_get("datasvrchn"));

	websWrite(wp,"<div id=\"id_data_store\">");
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\">Mode</div>");
	websWrite(wp, "<select name=\"store_mode\" onchange=\"clear_data_change_v25(this.form.store_mode.selectedIndex,this.form)\">");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(store_mode, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"None\" + \"</option>\");\n");
	
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(store_mode, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"TF\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (nvram_match(store_mode, "4")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"EMMC\" + \"</option>\");\n");

	#ifdef HAVE_FF3920230828PADJ
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(store_mode, "3")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"JFFS\" + \"</option>\");\n");
	#endif

#ifdef HAVE_SQLITE_HISTORY_DATA
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(store_mode, "3"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"SQLITE\" + \"</option>\");\n");

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");

	websWrite(wp, "</div>");
	websWrite(wp,"<div class=\"setting\" id=\"id_clear\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.cleardata)</script></div>");
	websWrite(wp,
			  "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"clear_data\" onclick=\"clear_datastore_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
			  nvram_match(clear_data,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
			  "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"clear_data\" onclick=\"clear_datastore_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
			  nvram_match(clear_data,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");
	
	websWrite(wp,"<div id=\"id_clear_data_store\">");
	char store_size[24]="";
	sprintf(store_size, "store_size%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.store_size)</script></div>");
	websWrite(wp,"<input name=\"store_size\" value=\"%s\" size=\"10\" maxlength=\"9\"	/>",nvram_safe_get(store_size));
	websWrite(wp,"</div>");
	websWrite(wp,"</div>");

	websWrite(wp, "</div>");
#else
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
					    
	websWrite(wp, "</div>");

	websWrite(wp,"<div class=\"setting\" id=\"id_clear\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.cleardata)</script></div>");
	websWrite(wp,
                          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"clear_data\"  %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                           nvram_match(clear_data,  "1") ?"checked=\"checked\"" : "");
        websWrite(wp,
                          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"clear_data\"  %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                           nvram_match(clear_data,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");

	#ifdef HAVE_FF3920230828PADJ
	char store_mode_jffs[32]="";
	char jffs_store_line[64]="";
	sprintf(jffs_store_line,"jffs_store_line%s",nvram_safe_get("datasvrchn"));
	sprintf(store_mode_jffs, "store_mode%s", nvram_safe_get("datasvrchn"));
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));
	if(nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF)&&nvram_match(store_mode_jffs,"3")){
		int jffs_line;
		
		if(nvram_match(clear_data,"1")){
			APP_TRACE("[%s] [%s] [%d] trace jffs file!!!!datasvrchn=%s",__FILE__,__func__,__LINE__,nvram_safe_get("datasvrchn"));
			sysprintf("rm -rf /jffs/tmp/FF_BKDATA_C%s",nvram_safe_get("datasvrchn"));
			
			nvram_set(jffs_store_line,"0");
		}
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp," <div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.jffs_store_line)</script></div>");
		websWrite(wp, "<span id=\"id_jffs_store_line\">%s</span>&nbsp",nvram_safe_get(jffs_store_line));
		websWrite(wp,"</div>");
	}
	#endif

	websWrite(wp, "</div>");
	
#endif
	
}


void ej_show_opc_ua_ca(webs_t wp)
{
	
	websWrite(wp, "<div class=\"submitFooter\">");
	websWrite(wp, "<script type=\"text/javascript\">");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.importca + \"\\\" onclick=\\\"window.location.href='/opc_ua_ca_v25.asp'\\\" />\");\n");
	//document.write("<input class=\"button\" type=\"button\" name=\"importca\" value=\"" + smtgw.importca + "\" onclick=\"window.location.href ='/smtgw_mqtt_ca.asp';\" />");
					  		
	websWrite(wp, "//]]>");
	websWrite(wp, "</script>");
	websWrite(wp, "</div>");	
	
}

#include <openssl/x509.h>
#include <openssl/bio.h>
char* read_x509_text(char* lpCertData,int ulDataLen){
    X509 *m_pX509;
    m_pX509 = d2i_X509(NULL, (unsigned char const **)&lpCertData, ulDataLen);

    if (m_pX509 == NULL) 
    {
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"read x509 err\n");
        return NULL;
    }

    BIO *mem = BIO_new(BIO_s_mem());
    X509_print(mem,m_pX509);/* Full x509 msg */
	BUF_MEM *bptr;
	BIO_get_mem_ptr(mem, &bptr);
	BIO_set_close(mem, BIO_NOCLOSE);
	BIO_free(mem);/* BIO_free() ï¿½ï¿½ï¿½Í·ï¿½BUF_MEMï¿½á¹¹ */

	char* text_data = malloc(strlen(bptr->data) + 1);
	strcpy(text_data,bptr->data);
	BUF_MEM_free(bptr);
    return text_data;
}


char* read_rsa_text(char* lpCertData,int ulDataLen){
    RSA* m_pRSA = d2i_RSAPrivateKey(NULL, (unsigned char const **)&lpCertData, ulDataLen);

    if (m_pRSA == NULL) 
    {
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"read rsa err\n");
        return NULL;
    }

    BIO *mem = BIO_new(BIO_s_mem());
    RSA_print(mem,m_pRSA,0);/* Full x509 msg */
	BUF_MEM *bptr;
	BIO_get_mem_ptr(mem, &bptr);
	BIO_set_close(mem, BIO_NOCLOSE);
	BIO_free(mem);/* BIO_free() ï¿½ï¿½ï¿½Í·ï¿½BUF_MEMï¿½á¹¹ */

	char* text_data = malloc(strlen(bptr->data) + 1);
	strcpy(text_data,bptr->data);
	BUF_MEM_free(bptr);
    return text_data;
}

char* loadNvramFile(const char *const path,int* file_size) 
{
    const char* fp_hex =  nvram_safe_get(path);
    if(!strlen(fp_hex)) {
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"no file name %s\n",path);
        return NULL;
    }

    *file_size = strlen(fp_hex)/2;
    char*file = malloc(*file_size);
    if(file) {
	 int i;
        for( i = 0;i<*file_size;i++){
            file[i] = prvucMBCHAR2BIN(fp_hex[2*i])*0x10 +prvucMBCHAR2BIN(fp_hex[2*i+1]);
        }
    } else {
        *file_size = 0;
    }
    return file;
}

void print_web_line(webs_t wp,char* msg){
	if(!strlen(msg))
		return;
	char* msg_body = strstr(msg,":");
	msg_body[0] = '\0';
	msg_body+=1;
	int i =0;
	while(msg_body[0] == ' ' || msg_body[0] == '\r' || msg_body[0] == '\n'){
		msg_body++;
	}

	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\">%s</div>",strlen(msg)?msg:"None");
	websWrite(wp, "<div class=\"label\">%s</div>",strlen(msg_body)?msg_body:"None");
	websWrite(wp, "</div>");
}

void _show_opc_ua_ca_info(webs_t wp,char* ca_name){
	int ca_size = 0;
	char* ca_file = loadNvramFile(ca_name,&ca_size);
	if(ca_file){
		char* ca_text = read_x509_text(ca_file,ca_size);
		if(ca_text != NULL){
			char* Version = strstr(ca_text,"Version");
			char* SN = strstr(ca_text,"Serial Number");
			char* Algorithm = strstr(ca_text,"Algorithm");
			char* VA_Before = strstr(ca_text,"Not Before");
			char* VA_After = strstr(ca_text,"Not After");

			if(Version){
				strstr(Version,"\n")[0] = '\0';
				print_web_line(wp,Version);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s\n",Version);
			}

			
			if(SN){
				(strstr(SN,"Signature Algorithm") - 1)[0] = '\0';
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s\n",SN);
				print_web_line(wp,SN);
			}

			
			if(Algorithm){
				strstr(Algorithm,"\n")[0] = '\0';
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s\n",Algorithm);
				print_web_line(wp,Algorithm);
			}
			
			if(VA_Before){
				strstr(VA_Before,"\n")[0] = '\0';
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s\n",VA_Before);
				print_web_line(wp,VA_Before);
			}

			
			if(VA_After){
				strstr(VA_After,"\n")[0] = '\0';
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s\n",VA_After);
				print_web_line(wp,VA_After);
			}
			
			free(ca_text);
		}else{
			char err_msg[32] = "";
			sprintf(err_msg,"Error:File format error");
			print_web_line(wp,&err_msg);
		}
		free(ca_file);
	}else{
		char err_msg[32] = "";
		sprintf(err_msg,"Info:No file");
		print_web_line(wp,&err_msg);
	}
}


void ej_show_opc_ua_server_ca_info(webs_t wp)
{
	char ca_query[32]="";
	char *chn = nvram_safe_get("chn");
	char *opc_dev = nvram_safe_get("opc_dev");
	sprintf(ca_query,"opc_ua_ser_cert_%s_%s",chn, opc_dev);
	_show_opc_ua_ca_info(wp,ca_query);
}

void ej_show_opc_ua_local_ca_info(webs_t wp)
{
	_show_opc_ua_ca_info(wp,"opc_ua_cert");
}

#include <openssl/md5.h>
void ej_show_opc_ua_server_key_info(webs_t wp)
{
#define     MD5_LENGTH           16
MD5_CTX  ctx;
	const char msg_head[] = "MD5:";
	unsigned char  md[MD5_LENGTH];
	//char buf[sizeof(msg_head) + MD5_LENGTH*3+1] = "";
	char buf[512] = "";
	int key_size = 0;
	char* key_file = loadNvramFile("opc_ua_key",&key_size);
	if(key_file){
		char* rsa_text = read_rsa_text(key_file,key_size);
		if(rsa_text){
			strstr(rsa_text,"\n")[0] = '\0';
			char* rsa_info = malloc(strlen(rsa_text) + strlen("Info:") + 1);
			sprintf(rsa_info,"Info:%s",rsa_text);
			print_web_line(wp,rsa_info);
			free(rsa_info);
			free(rsa_text);

			MD5_Init(&ctx);
			MD5_Update(&ctx, key_file, key_size);
			MD5_Final(md, &ctx);
			strcat(buf, msg_head);
			int i;
			for (  i = 0; i < MD5_LENGTH; ++i) {
				char tmp[4] = "";
				sprintf(tmp, "%02X:", md[i]);
				strcat(buf, tmp);
			}
			buf[MD5_LENGTH*3] = '\0';
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"MD5 = %s\n",buf);
		}else{
			sprintf(buf,"Error:File format error");
		}
		free(key_file);
	}else{
		sprintf(buf,"Info:No file");
	}
	print_web_line(wp,buf);

}
#ifdef HAVE_FF8520200404P0LL_2
void show_sanyun_params(webs_t wp)
{
	char sanyun_mqtt_num_pre[48]="";
	char sanyun_upload_timeout[48]="";
	sprintf(sanyun_mqtt_num_pre, "sanyun_mqtt_num_pre%s", nvram_safe_get("datasvrchn"));
	sprintf(sanyun_upload_timeout, "sanyun_upload_timeout%s", nvram_safe_get("datasvrchn"));
	
	websWrite(wp, "<div class= \"setting\" id=\"id_num_pre\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.num_pre)</script></div>");
	websWrite(wp, "<input name=\"sanyun_mqtt_num_pre\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(sanyun_mqtt_num_pre));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" id=\"id_upload_timeout\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.upload_timeout)</script></div>");
	websWrite(wp, "<input name=\"sanyun_upload_timeout\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(sanyun_upload_timeout));
	websWrite(wp, "</div>");
}
#endif
#ifdef HAVE_FF62533000233ACD
void show_mdbs_devID(webs_t wp)
{
	char mdbsnum[48]="";
	char Slave_1[48]="";
	char Slave_2[48]="";
	char Slave_3[48]="";
	char Slave_4[48]="";
	sprintf(mdbsnum, "mdbsnum%s", nvram_safe_get("datasvrchn"));
	sprintf(Slave_1, "Slave_1%s", nvram_safe_get("datasvrchn"));
	sprintf(Slave_2, "Slave_2%s", nvram_safe_get("datasvrchn"));
	sprintf(Slave_3, "Slave_3%s", nvram_safe_get("datasvrchn"));
	sprintf(Slave_4, "Slave_4%s", nvram_safe_get("datasvrchn"));

	websWrite(wp,"<div id=\"id_mdbs_devID\">");
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.mdbsnum)</script></div>");
	websWrite(wp, "<select name=\"mdbsnum\" onchange=\"mdbs_devID_change(this.form.mdbsnum.selectedIndex,this.form)\">");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(mdbsnum, "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + 1 + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(mdbsnum, "2"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + 2 + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(mdbsnum, "3"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + 3 + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (nvram_match(mdbsnum, "4"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"	+ 4 + \"</option>\");\n");

	//websWrite(wp, "</div>");
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");

	websWrite(wp, "<div id=\"id_Slave_1\">");
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\">Slave 1</div>");
	websWrite(wp,"<input name=\"Slave_1\" value=\"%s\" size=\"8\" maxlength=\"10\"  />",nvram_safe_get(Slave_1));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_Slave_2\">");
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\">Slave 2</div>");
	websWrite(wp,"<input name=\"Slave_2\" value=\"%s\" size=\"8\" maxlength=\"10\"  />",nvram_safe_get(Slave_2));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_Slave_3\">");
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\">Slave 3</div>");
	websWrite(wp,"<input name=\"Slave_3\" value=\"%s\" size=\"8\" maxlength=\"10\"  />",nvram_safe_get(Slave_3));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_Slave_4\">");
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\">Slave 4</div>");
	websWrite(wp,"<input name=\"Slave_4\" value=\"%s\" size=\"8\" maxlength=\"10\"  />",nvram_safe_get(Slave_4));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");
}
#endif
#ifdef HAVE_MQTT_ONENET
void show_onenet_productname(webs_t wp)
{
	char registtype[48]="";
	char productname[128]="";
	sprintf(productname, "productname%s", nvram_safe_get("datasvrchn"));
	sprintf(registtype, "registtype%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.registtype)</script></div>");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"registtype\" onclick=\"registtype_v25(this, true)\" %s><script type=\"text/javascript\">Capture(smtgw.man_regist)</script></input>&nbsp;\n",
	          nvram_match(registtype,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"registtype\" onclick=\"registtype_v25(this, false)\" %s><script type=\"text/javascript\">Capture(smtgw.auto_regist)</script></input>\n",
	          nvram_match(registtype,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");

	websWrite(wp, "<div class= \"setting\" id=\"id_productname\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.productname)</script></div>");
	websWrite(wp, "<input name=\"productname\" size=\"40\" maxlength=\"128\" value=\"%s\"/>",nvram_safe_get(productname));
	websWrite(wp, "</div>");
}
#endif

#ifdef HAVE_FF36202002147XF9
void show_trns_report_intv(webs_t wp)
{
	char rpt_intv[32]="";
	sprintf(rpt_intv, "rpt_intv%s", nvram_safe_get("datasvrchn"));
	
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.rpt_intv)</script>(s)</div>");
	websWrite(wp,"<input name=\"rpt_intv\" value=\"%s\" size=\"12\" maxlength=\"24\"  />",nvram_safe_get(rpt_intv));
	websWrite(wp, "</div>");
}
#endif

#ifdef HAVE_FF2120210707MPFH
void show_FF2120210707MPFH_ioctrl(webs_t wp)
{
		
	char do_string_h[32]="";
	sprintf(do_string_h, "do_string_h%s", nvram_safe_get("datasvrchn"));

	char do_string_l[32]="";
	sprintf(do_string_l, "do_string_l%s", nvram_safe_get("datasvrchn"));

	char do_ishex[32]="";
	sprintf(do_ishex, "do_ishex%s", nvram_safe_get("datasvrchn"));

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">DO ASCII/HEX</div>");
	websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"0\" name=\"do_ishex\" %s />ASCII&nbsp;\n", nvram_match(do_ishex, "0") ? "checked=\"checked\"" : "");
	websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"1\" name=\"do_ishex\" %s />HEX\n", nvram_match(do_ishex, "1") ? "checked=\"checked\"" : "");
	websWrite(wp,"</div>");
	
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\">DO High level</div>");
	websWrite(wp,"<input name=\"do_string_h\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(do_string_h));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\">DO Low level</div>");
	websWrite(wp,"<input name=\"do_string_l\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(do_string_l));
	websWrite(wp, "</div>");

	

	char relay_string_h[32]="";
	sprintf(relay_string_h, "relay_string_h%s", nvram_safe_get("datasvrchn"));

	char relay_string_l[32]="";
	sprintf(relay_string_l, "relay_string_l%s", nvram_safe_get("datasvrchn"));

	char relay_ishex[32]="";
	sprintf(relay_ishex, "relay_ishex%s", nvram_safe_get("datasvrchn"));

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">Relay ASCII/HEX</div>");
	websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"0\" name=\"relay_ishex\" %s />ASCII&nbsp;\n", nvram_match(relay_ishex, "0") ? "checked=\"checked\"" : "");
	websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"1\" name=\"relay_ishex\" %s />HEX\n", nvram_match(relay_ishex, "1") ? "checked=\"checked\"" : "");
	websWrite(wp,"</div>");
	
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\">Realy High level</div>");
	websWrite(wp,"<input name=\"relay_string_h\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(relay_string_h));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\">Relay Low level</div>");
	websWrite(wp,"<input name=\"relay_string_l\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(relay_string_l));
	websWrite(wp, "</div>");



}
#endif

void show_mqtt_ssl(webs_t wp)
{

	s_spaceradio_t s[]= {
		{"smtgw.usemqttenc","mqtt_enc","mqtt_tls_enable_v25", nvram_match_by_svrchn},
	};
	smtgw_show_spaceradio_widget(wp, &s[0]);

	websWrite(wp,"<div id=\"id_mqtt_tls\">");
	s_select_t sl[]={{"smtgw.sslmode","sslmode","1,2,3","smtgw.sslmode1,smtgw.sslmode2,smtgw.sslmode3",-1,"sslmode_change",nvram_value_match_bychn},};
	smtgw_show_select_widget(wp, &sl[0]);
	websWrite(wp, "<div id=\"id_psk\">");
		s_input_t ipt[]={
			{"PSK","mqtt_psk", 40, 64, nvram_safe_get_val_by_chn,-1},
			{"PSK Identity","mqtt_psk_id", 40, 64, nvram_safe_get_val_by_chn,-1},
		};
		smtgw_show_input_widget(wp, &ipt[0]);
		smtgw_show_input_widget(wp, &ipt[1]);
	websWrite(wp, "</div>");	

	websWrite(wp, "<div id=\"id_ca\">");
		websWrite(wp, "<div class=\"submitFooter\">");
		websWrite(wp, "<script type=\"text/javascript\">");
		websWrite(wp, "//<![CDATA[\n");
		websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.importca + \"\\\" onclick=\\\"window.location.href='/smtgw_mqtt_ca_v25.asp'\\\" />\");\n");		  		
		websWrite(wp, "//]]>");
		websWrite(wp, "</script>");
		websWrite(wp, "</div>");
#ifdef HAVE_FF77202203077N74
		s_select_t sl2[]={{"Certificate Format","cer_mode","0,1","PEM,KS",-1,NULL, nvram_match_by_svrchn},};
		smtgw_show_select_widget(wp, &sl2[0]);
#endif
		
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

}

void show_ali_connect_type(webs_t wp)
{
	
		char connect_type[32]="";
		sprintf(connect_type, "connect_type%s", nvram_safe_get("datasvrchn"));

		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.connect_type)</script></div>");
		websWrite(wp, "<select name=\"connect_type\" onchange=\"aliyun_connect_type_change(this.form.connect_type.selectedIndex,this.form)\">");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(connect_type, "0")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.direct_type + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(connect_type, "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.gateway_type + \"</option>\");\n");

#ifdef HAVE_FF62544000333442
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(connect_type, "2"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.mmqm_type + \"</option>\");\n");
#endif
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");
						    
		websWrite(wp, "</div>");
	
}


#ifdef HAVE_THREE_ELEMENTS
void show_ali_chose_connect_type(webs_t wp)
{
	
		char ali_connect_type[32]="";
		sprintf(ali_connect_type, "ali_connect_type%s", nvram_safe_get("datasvrchn"));

		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.ali_connect_type)</script></div>");
		websWrite(wp, "<select name=\"ali_connect_type\" onchange=\"aliyun_connect_type_chose(this.form.connect_type.selectedIndex,this.form)\">");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(ali_connect_type, "0")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.type1 + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(ali_connect_type, "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.type2 + \"</option>\");\n");
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");
		websWrite(wp, "</div>");
}
void show_ali_mqtt_region(webs_t wp)
{
		char mqtt_region[64]="",mqtt_region_custom[64]="";
		sprintf(mqtt_region, "mqtt_region%s", nvram_safe_get("datasvrchn"));
		sprintf(mqtt_region_custom, "mqtt_region_custom%s", nvram_safe_get("datasvrchn"));

		websWrite(wp,"<div class=\"setting\" id =\"id_type1_5\">");
		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.region)</script></div>");
		websWrite(wp, "<select name=\"mqtt_region\" onchange=\"aliyun_region_select(this.form.mqtt_region.selectedIndex,this.form)\">");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(mqtt_region, "0")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.cn_shanghai + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(mqtt_region, "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.cn_shenzhen + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match(mqtt_region, "2")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.cn_beijing + \"</option>\");\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
		if (nvram_match(mqtt_region, "3")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + smtgw.custom + \"</option>\");\n");
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");
		websWrite(wp, "</div>");
		

		websWrite(wp,"<div class=\"setting\" id =\"id_type1_4\">");
		websWrite(wp,"<div class=\"setting\">");
    		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.region_custom)</script></div>");
    		websWrite(wp,"<input name=\"mqtt_region_custom\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_region_custom));
    		websWrite(wp,"</div>");
		websWrite(wp,"</div>");
		websWrite(wp,"</div>");
}
#endif
void show_101_connect_type(webs_t wp)
{
	s_select_t sl[]={{"smtgw.connect_type","trnsmode","0,1,2","SERIAL,TCPCLI,TCPSVR",-1,"SelTrnsMode_V25",nvram_value_match_bychn},};
	smtgw_show_select_widget(wp, &sl[0]);
}


void show_mdbs_rtu2tcp_connect_type(webs_t wp)
{

	char trnspro[64]="";
	char trnsproval[64]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));

#ifdef HAVE_FF13202108201D1M 
	strcpy(trnsproval,"58");
#elif HAVE_FF1120221107APSU
	strcpy(trnsproval,"106");
#else
	strcpy(trnsproval,"53");
#endif

	if(!nvram_match(trnspro, trnsproval)) {
		s_select_t sl[]={{"smtgw.wkmode","wkmode","2,1","smtgw.svr,smtgw.cli",-1,"wkmode_change_v25",nvram_value_match_bychn},};
		smtgw_show_select_widget(wp, &sl[0]);
	}
	else {
		s_select_t sl[]={{"smtgw.wkmode","wkmode","1","smtgw.cli",-1,"wkmode_change_v25",nvram_value_match_bychn},};
		smtgw_show_select_widget(wp, &sl[0]);
	}
	
        
}


void FF62511000835C60_show_com_param(webs_t wp)
{
	char comidx_101[32]="";
	char com_baudrate[32]="";
	char com_databit[32]="";
	char com_stopbit[32]="";
	char com_parity[32]="";
	char com_flowcontrol[32]="";
	
	sprintf(comidx_101, "comidx_101%s", nvram_safe_get("datasvrchn"));
	sprintf(com_baudrate, "com_baudrate%s", nvram_safe_get(comidx_101));
	sprintf(com_databit, "com_databit%s", nvram_safe_get(comidx_101));
	sprintf(com_stopbit, "com_stopbit%s", nvram_safe_get(comidx_101));
	sprintf(com_parity, "com_parity%s", nvram_safe_get(comidx_101));
	sprintf(com_flowcontrol, "com_flowcontrol%s", nvram_safe_get(comidx_101));

	websWrite(wp, "<div id= \"id_serial\" >");
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.selcom)</script></div>");
	websWrite(wp, "<select name=\"comidx_101\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
		
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(comidx_101, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"COM1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(comidx_101, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"COM2\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(comidx_101, "3")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"COM3\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4");
	if (nvram_match(comidx_101, "4")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"COM4\" + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "5");
	if (nvram_match(comidx_101, "5")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"COM5\" + \"</option>\");\n");
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.baudrate)</script></div>");
	websWrite(wp, "<select name=\"com_baudrate\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "9600");
	if (nvram_match(com_baudrate, "9600")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"9600\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "110");
	if (nvram_match(com_baudrate, "110")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"110\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "300");
	if (nvram_match(com_baudrate, "300")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"300\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1200");
	if (nvram_match(com_baudrate, "1200")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1200\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2400");
	if (nvram_match(com_baudrate, "2400")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2400\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "4800");
	if (nvram_match(com_baudrate, "4800")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"4800\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "19200");
	if (nvram_match(com_baudrate, "19200")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"19200\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "38400");
	if (nvram_match(com_baudrate, "38400")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"38400\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "57600");
	if (nvram_match(com_baudrate, "57600")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"57600\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "115200");
	if (nvram_match(com_baudrate, "115200")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"115200\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "230400");
	if (nvram_match(com_baudrate, "230400")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"230400\" + \"</option>\");\n");

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.databit)</script></div>");
	websWrite(wp, "<select name=\"com_databit\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "8");
	if (nvram_match(com_databit, "8")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"8\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "7");
	if (nvram_match(com_databit, "7")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"7\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "6");
	if (nvram_match(com_databit, "6")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"6\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "5");
	if (nvram_match(com_databit, "5")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"5\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.stopbit)</script></div>");
	websWrite(wp, "<select name=\"com_stopbit\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(com_stopbit, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(com_stopbit, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.parity)</script></div>");
	websWrite(wp, "<select name=\"com_parity\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match(com_parity, "0")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.parity_n + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(com_parity, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.parity_o + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(com_parity, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.parity_e + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.flowcontrol)</script></div>");
	websWrite(wp, "<select name=\"com_flowcontrol\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match(com_flowcontrol, "0")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.parity_n + \"</option>\");\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(com_flowcontrol, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.flowcontrol_h + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(com_flowcontrol, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + smtgw.flowcontrol_s + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");//id_serial
}

void show_com_param(webs_t wp)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	websWrite(wp, "<div id= \"id_serial\" >");

	s_select_t sl[]={
		{"smtgw.selcom","comidx_101","1,2,3,4,5","COM1,COM2,COM3,COM4,COM5",-1,NULL,nvram_value_match_bychn},
		{"smtgw.baudrate","baudrate","9600,110,300,1200,2400,4800,19200,38400,57600,115200,230400","9600,110,300,1200,2400,4800,19200,38400,57600,115200,230400",-1,NULL,nvram_value_match_bychn},
		{"smtgw.databit","databit","8,7,6,5","8,7,6,5",-1,NULL,nvram_value_match_bychn},
		{"smtgw.stopbit","stopbit","1,2","1,2",-1,NULL,nvram_value_match_bychn},
		{"smtgw.parity","parity","0,1,2","smtgw.parity_n,smtgw.parity_o,smtgw.parity_e",-1,NULL,nvram_value_match_bychn},
		{"smtgw.flowcontrol","flowcontrol","0,1,2","smtgw.parity_n,smtgw.flowcontrol_h,smtgw.flowcontrol_s",-1,NULL,nvram_value_match_bychn},
	};
	smtgw_show_select_widget(wp, &sl[0]);
	smtgw_show_select_widget(wp, &sl[1]);
	smtgw_show_select_widget(wp, &sl[2]);
	smtgw_show_select_widget(wp, &sl[3]);
	smtgw_show_select_widget(wp, &sl[4]);
	smtgw_show_select_widget(wp, &sl[5]);

	websWrite(wp, "</div>");//id_serial
}

void ej_show_ali_trnsproto_cfg(webs_t wp)
{
	char	trnspro[64] = "";
	char	trns[64]	= "";
	sprintf( trns, "trnspro%s", nvram_safe_get("datasvrchn") );
	strcpy( trnspro, nvram_safe_get( trns ) );
	//ali cloud
	char ali_subdev_check_cycle[64]="";
	char ali_product_key[64]="";
	char ali_product_secret[64]="";
	char ali_device_name[64]="";
	char ali_device_secret[64]="";
	char ali_report_cycle[64]="";
	char ali_datachange[64]="";
	char ali_custom_topic[64]="";
	char ali_custom_pubtopic[64]="";
	char ali_custom_subtopic[64]="";
	#ifdef HAVE_THREE_ELEMENTS
	char ali_RandomNum[64]="";
	
	sprintf(ali_RandomNum, "ali_RandomNum%s", nvram_safe_get("datasvrchn"));
	#endif
		
	sprintf(ali_subdev_check_cycle, "ali_subdev_check_cycle%s", nvram_safe_get("datasvrchn"));
	sprintf(ali_product_key, "ali_product_key%s", nvram_safe_get("datasvrchn"));
	sprintf(ali_product_secret, "ali_product_secret%s", nvram_safe_get("datasvrchn"));
	sprintf(ali_device_name, "ali_device_name%s", nvram_safe_get("datasvrchn"));
	sprintf(ali_device_secret, "ali_device_secret%s", nvram_safe_get("datasvrchn"));
	sprintf(ali_report_cycle, "ali_report_cycle%s", nvram_safe_get("datasvrchn"));
	sprintf(ali_datachange, "ali_datachange%s", nvram_safe_get("datasvrchn"));
	sprintf(ali_custom_topic, "ali_custom_topic%s", nvram_safe_get("datasvrchn"));
	sprintf(ali_custom_pubtopic, "ali_custom_pubtopic%s", nvram_safe_get("datasvrchn"));
	sprintf(ali_custom_subtopic, "ali_custom_subtopic%s", nvram_safe_get("datasvrchn"));
#ifdef HAVE_FF62544000333442
	char accessKey_id[128]="";
	char accessKey_secret[128]="";
	sprintf(accessKey_id, "accessKey_id%s", nvram_safe_get("datasvrchn"));
	sprintf(accessKey_secret, "accessKey_secret%s", nvram_safe_get("datasvrchn"));
#endif
#ifndef HAVE_ALI_IOT_MDBS_NEW
	show_remote_address(wp);
#endif
	show_ali_connect_type(wp);

	websWrite(wp,"<div class=\"setting\" id =\"id_subdev_check_cycle\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.subdev_check_cycle)</script></div>");
	websWrite(wp,"<input name=\"ali_subdev_check_cycle\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(ali_subdev_check_cycle));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\" id =\"id_aliyun_param\">");
	websWrite(wp,"<div class=\"setting\">");
#ifdef HAVE_FF62532000562275_JETLINK
	if(smtgw_nv_match_int( trnspro, TRNS_PROTO_JETLINKS ))
	{
		char productId[64]="";
		char secureId[64]="";
		char secureKey[64]="";
		sprintf(productId, "productId%s", nvram_safe_get("datasvrchn"));
		sprintf(secureId, "secureId%s", nvram_safe_get("datasvrchn"));
		sprintf(secureKey, "secureKey%s", nvram_safe_get("datasvrchn"));

		websWrite(wp,"<div class=\"label\">productId</div>");
		websWrite(wp,"<input name=\"productId\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(productId));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">secureId</div>");
		websWrite(wp,"<input name=\"secureId\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(secureId));
		websWrite(wp,"</div>");

	    websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">secureKey</div>");
		websWrite(wp,"<input name=\"secureKey\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(secureKey));
		websWrite(wp,"</div>");
	}
#else
#if defined(HAVE_FF2220220408RFBP)
	if(smtgw_nv_match_int( trnspro, TRNS_PROTO_TXY ))
	{
		websWrite(wp,"<div class=\"label\">ProductID</div>");
	}
	else if(smtgw_nv_match_int( trnspro, TRNS_PROTO_ALI_YUN ) )
	{
		websWrite(wp,"<div class=\"label\">ProductKey</div>");
	}
#else
	websWrite(wp,"<div class=\"label\">ProductKey</div>");
#endif
	websWrite(wp,"<input name=\"ali_product_key\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(ali_product_key));
	websWrite(wp,"</div>");

    websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">DeviceName</div>");
	websWrite(wp,"<input name=\"ali_device_name\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(ali_device_name));
	websWrite(wp,"</div>");
    
#ifndef HAVE_ALI_IOT_MDBS_NEW
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">ProductSecret</div>");
	websWrite(wp,"<input name=\"ali_product_secret\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(ali_product_secret));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">DeviceSecret</div>");
	websWrite(wp,"<input name=\"ali_device_secret\" value=\"%s\" size=\"35\" maxlength=\"64\"  />",nvram_safe_get(ali_device_secret));
	websWrite(wp,"</div>");
#endif
#if defined(HAVE_FF2220220408RFBP)
	if(smtgw_nv_match_int( trnspro, TRNS_PROTO_TXY ))
	{
		char txy_devicekey[64]="";
		sprintf(txy_devicekey, "txy_devicekey%s", nvram_safe_get("datasvrchn"));
		
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">DeviceSecret</div>");
		websWrite(wp,"<input name=\"ali_device_secret\" value=\"%s\" size=\"35\" maxlength=\"64\"  />",nvram_safe_get(ali_device_secret));
		websWrite(wp,"</div>");
		
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">Devicekey</div>");
		websWrite(wp,"<input name=\"txy_devicekey\" value=\"%s\" size=\"35\" maxlength=\"64\"  />",nvram_safe_get(txy_devicekey));
		websWrite(wp,"</div>");
	}
#endif
#endif
	websWrite(wp,"</div>");
#ifdef HAVE_FF62544000333442
	websWrite(wp,"<div class=\"setting\" id =\"id_aliyun_mmqm_param\">");
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">AccessKey ID</div>");
	websWrite(wp,"<input name=\"accessKey_id\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(accessKey_id));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">AccessKey Secret</div>");
	websWrite(wp,"<input name=\"accessKey_secret\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(accessKey_secret));
	websWrite(wp,"</div>");
	websWrite(wp,"</div>");
#endif
//#if 0
#ifdef HAVE_THREE_ELEMENTS
	if(smtgw_nv_match_int( trnspro, TRNS_PROTO_ALI_YUN ))
	{
		show_ali_mqtt_region(wp);
		show_ali_chose_connect_type(wp);
		websWrite(wp,"<div class=\"setting\" id =\"id_type1_1\">");
		websWrite(wp,"<div class=\"setting\">");
	        websWrite(wp,"<div class=\"label\">RandomNum</div>");
	        websWrite(wp,"<input name=\"ali_RandomNum\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(ali_RandomNum));
	        websWrite(wp,"</div>");
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">DeviceSecret</div>");
		websWrite(wp,"<input name=\"ali_device_secret\" value=\"%s\" size=\"35\" maxlength=\"64\"  />",nvram_safe_get(ali_device_secret));
		websWrite(wp,"</div>");
		//ej_show_clientid(wp);
		char ali_encytype[64]="";
		sprintf(ali_encytype, "ali_encytype%s", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.hashMethod)</script></div>");
		websWrite(wp,"<select name=\"%s\">", "ali_encytype");
		websWrite(wp,"<script type=\"text/javascript\">");

		websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
		if (nvram_match(ali_encytype, "1"))
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"Md5\" + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
		if (nvram_match(ali_encytype, "2"))
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"Sha1\" + \"</option>\");\n");
		websWrite(wp,"</script>");
		websWrite(wp,"</select>");
		websWrite(wp,"</div>");
		websWrite(wp,"</div>");
	}
#endif
#if defined(HAVE_FF2220220408RFBP)
	if(smtgw_nv_match_int( trnspro, TRNS_PROTO_TXY ))
	{
		char dynreg[64]="";
		sprintf(dynreg, "dynreg%s", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.dynreg)</script></div>");
		websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"dynreg\" onclick=\"mqtt_dynreg_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                       nvram_match(dynreg,  "1") ?"checked=\"checked\"" : "");
       	websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"dynreg\" onclick=\"mqtt_dynreg_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                       nvram_match(dynreg,  "0") ?"checked=\"checked\"" : "");
		websWrite(wp,"</div>"); 

		websWrite(wp,"<div id=\"id_mqtt_dynreg\">");
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">ProductSecret</div>");
		websWrite(wp,"<input name=\"ali_product_secret\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(ali_product_secret));
		websWrite(wp,"</div>");
		websWrite(wp,"</div>"); 
		
		char tengxunyun_year[64]="";
		sprintf(tengxunyun_year, "tengxunyun_year%s", nvram_safe_get("datasvrchn"));
		char tengxunyun_mon[64]="";
		sprintf(tengxunyun_mon, "tengxunyun_mon%s", nvram_safe_get("datasvrchn"));
		char tengxunyun_day[64]="";
		sprintf(tengxunyun_day, "tengxunyun_day%s", nvram_safe_get("datasvrchn"));
		char tengxunyun_hour[64]="";
		sprintf(tengxunyun_hour, "tengxunyun_hour%s", nvram_safe_get("datasvrchn"));
		char tengxunyun_min[64]="";
		sprintf(tengxunyun_min, "tengxunyun_min%s", nvram_safe_get("datasvrchn"));
		char tengxunyun_sec[64]="";
		sprintf(tengxunyun_sec, "tengxunyun_sec%s", nvram_safe_get("datasvrchn"));

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.close_time)</script></div>");
		websWrite(wp,"<input class=\"num\" maxtlength=\"4\" value=\"%s\" size=\"4\" id=\"tengxunyun_year\" name=\"tengxunyun_year\" onblur=\"valid_range(this,1970,2069,'Year')\"  onblur=\"valid_rang(this,1970,2069,'Year')\" />-\
		<input class=\"num\" maxtlength=\"2\" value=\"%s\" size=\"2\" id=\"onenet_mon\" name=\"tengxunyun_mon\" onblur=\"valid_range(this,1,12,'Month')\" />-\
		<input class=\"num\" maxtlength=\"2\" value=\"%s\" size=\"2\" id=\"onenet_day\" name=\"tengxunyun_day\" onblur=\"valid_range(this,1,31,'Day')\" />&nbsp\
		<input class=\"num\" maxtlength=\"2\" value=\"%s\" size=\"2\" id=\"onenet_hour\" name=\"tengxunyun_hour\" onblur=\"valid_range(this,0,23,'Hour')\" />:\
		<input class=\"num\" maxtlength=\"2\" value=\"%s\" size=\"2\" id=\"onenet_min\" name=\"tengxunyun_min\" onblur=\"valid_range(this,0,59,'Minute')\" />:\
		<input class=\"num\" maxtlength=\"2\" value=\"%s\" size=\"2\" id=\"onenet_sec\" name=\"tengxunyun_sec\" onblur=\"valid_range(this,0,59,'Second')\" />&nbsp&nbsp&nbsp",
		          nvram_safe_get(tengxunyun_year),
		          nvram_safe_get(tengxunyun_mon),
		          nvram_safe_get(tengxunyun_day),
		          nvram_safe_get(tengxunyun_hour),
		          nvram_safe_get(tengxunyun_min),
		          nvram_safe_get(tengxunyun_sec));
		websWrite(wp,"</div>");
				
		char ali_encytype[64]="";
		sprintf(ali_encytype, "ali_encytype%s", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.hashMethod)</script></div>");
		websWrite(wp,"<select name=\"%s\">", "ali_encytype");
		websWrite(wp,"<script type=\"text/javascript\">");

		websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
		if (nvram_match(ali_encytype, "1"))
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"HMAC-Sha1\" + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
		if (nvram_match(ali_encytype, "2"))
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"HMAC-Sha256\" + \"</option>\");\n");
		websWrite(wp,"</script>");
		websWrite(wp,"</select>");
		websWrite(wp,"</div>");
	}
#endif
#ifndef HAVE_ALI_IOT_MDBS_NEW
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
	websWrite(wp,"<input name=\"ali_report_cycle\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(ali_report_cycle));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datachange)</script></div>");
	websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"ali_datachange\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                       nvram_match(ali_datachange,  "1") ?"checked=\"checked\"" : "");
       websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"ali_datachange\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                       nvram_match(ali_datachange,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");
#endif
#if defined(HAVE_FF2220220408RFBP) || defined(HAVE_FF62532000562275_JETLINK)
	if(smtgw_nv_match_int( trnspro, TRNS_PROTO_TXY ) || smtgw_nv_match_int( trnspro, TRNS_PROTO_JETLINKS ))
	{
		return;
	}
#endif
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.custom_topic)</script></div>");
	websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"ali_custom_topic\" onclick=\"custom_topic_enable(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                       nvram_match(ali_custom_topic,  "1") ?"checked=\"checked\"" : "");
          websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"ali_custom_topic\" onclick=\"custom_topic_enable(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                       nvram_match(ali_custom_topic,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");

	websWrite(wp, "<div id=\"id_custom_topic\">");
		websWrite(wp, "<div class=\"setting\" id=\"id_custom_pubtopic\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(cloud_app.custom_pubtopic)</script></div>");
		websWrite(wp, "<div title=\"Custom topic format:/{ProductKey}/${deviceName}/user/XXX,Please enter XXX field!\"><input name=\"ali_custom_pubtopic\" size=\"32\" maxlength=\"128\" value=\"%s\"></div>", nvram_safe_get(ali_custom_pubtopic));
		websWrite(wp, "</div>");
		
		websWrite(wp, "<div class=\"setting\" id=\"id_custom_subtopic\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(cloud_app.custom_subtopic)</script></div>");
		websWrite(wp, "<div title=\"Custom topic format:/{ProductKey}/${deviceName}/user/XXX,Please enter XXX field!\"><input name=\"ali_custom_subtopic\" size=\"32\" maxlength=\"128\" value=\"%s\"></div>",  nvram_safe_get(ali_custom_subtopic));
		websWrite(wp,"</div>");
	websWrite(wp,"</div>");
	
}
#if defined(HAVE_FF6253300011388E)
void ej_show_aliyun_sub_params(webs_t wp)
{
	char display[32] = "";
	if(((nvram_match_int("trnspro1",TRNS_PROTO_ALI_YUN) || nvram_match_int("trnspro1",TRNS_PROTO_UNILINK)) && nvram_match("connect_type1","1") && nvram_match("datasvrchn","1")) 
		|| ((nvram_match_int("trnspro2",TRNS_PROTO_ALI_YUN) || nvram_match_int("trnspro1",TRNS_PROTO_UNILINK)) && nvram_match("connect_type2","1") && nvram_match("datasvrchn","2"))
		|| ((nvram_match_int("trnspro3",TRNS_PROTO_ALI_YUN) || nvram_match_int("trnspro1",TRNS_PROTO_UNILINK)) && nvram_match("connect_type3","1") && nvram_match("datasvrchn","3"))
		|| ((nvram_match_int("trnspro4",TRNS_PROTO_ALI_YUN) || nvram_match_int("trnspro1",TRNS_PROTO_UNILINK)) && nvram_match("connect_type4","1") && nvram_match("datasvrchn","4"))
		|| ((nvram_match_int("trnspro5",TRNS_PROTO_ALI_YUN) || nvram_match_int("trnspro1",TRNS_PROTO_UNILINK)) && nvram_match("connect_type5","1") && nvram_match("datasvrchn","5")))
	{
		sprintf(display, "%s", "display: block;");
	}
	else
	{
		sprintf(display, "%s", "display: none;");
	}

	char aliyun_sub_pre[64]="";
	char aliyun_sub_key[64]="";
	sprintf(aliyun_sub_pre, "aliyun_sub_pre%s", nvram_safe_get("chn"));
	sprintf(aliyun_sub_key, "aliyun_sub_key%s", nvram_safe_get("chn"));
	websWrite(wp,"<div class=\"setting\" id =\"id_aliyun_sub_pre\" style=\"%s\">", display);
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.aliyun_sub_pre)</script></div>");
	websWrite(wp,"<input name=\"aliyun_sub_pre\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(aliyun_sub_pre));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\" id =\"id_aliyun_sub_key\" style=\"%s\">", display);
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.aliyun_sub_key)</script></div>");
	websWrite(wp,"<input name=\"aliyun_sub_key\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(aliyun_sub_key));
	websWrite(wp,"</div>");
}
#endif
#ifdef HAVE_FF70202304116500
void ej_show_vito_params(webs_t wp){
        if(!nvram_match_int("trnspro1",TRNS_PROTO_VITO)) {
                return;
        }

	char deviceid[64]="";
	char devicename[128]="";
	char brand[128]="";
	char model[128]="";
	char devicetype[64]="";
        sprintf(deviceid, "vito_deviceid%s", nvram_safe_get("chn"));
        sprintf(devicename, "vito_devicename%s", nvram_safe_get("chn"));
        sprintf(brand, "vito_brand%s", nvram_safe_get("chn"));
        sprintf(model, "vito_model%s", nvram_safe_get("chn"));
        sprintf(devicetype, "vito_devicetype%s", nvram_safe_get("chn"));

        websWrite(wp,"<div class=\"setting\" id =\"id_vito_deviceid\">");
        websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_deviceid)</script></div>");
        websWrite(wp,"<input name=\"vito_deviceid\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(deviceid));
        websWrite(wp,"</div>");
	
	websWrite(wp,"<div class=\"setting\" id =\"id_vito_devicename\">");
        websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_devicename)</script></div>");
        websWrite(wp,"<input name=\"vito_devicename\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(devicename));
        websWrite(wp,"</div>");
	
	websWrite(wp,"<div class=\"setting\" id =\"id_vito_brand\">");
        websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_brand)</script></div>");
        websWrite(wp,"<input name=\"vito_brand\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(brand));
        websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\" id =\"id_vito_model\">");
        websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_model)</script></div>");
        websWrite(wp,"<input name=\"vito_model\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(model));
        websWrite(wp,"</div>");
	
	websWrite(wp,"<div class=\"setting\" id =\"id_vito_devicetype\">");
        websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_devicetype)</script></div>");
        websWrite(wp,"<input name=\"vito_devicetype\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(devicetype));
        websWrite(wp,"</div>");
}
#endif
#ifdef HAVE_FF6253300011388E
void ej_show_unilink_trnsproto_cfg(webs_t wp)
{
	//unilink cloud
	char unilink_subdev_check_cycle[64]="";
	char unilink_pk[64]="";
	char unilink_devId[64]="";
	char unilink_devSecret[64]="";
	char unilink_random[64]="";
	char unilink_cmdnam[64]="";
	char ali_report_cycle[64]="";

	sprintf(unilink_subdev_check_cycle, "unilink_subdev_check_cycle%s", nvram_safe_get("datasvrchn"));
	sprintf(unilink_pk, "unilink_pk%s", nvram_safe_get("datasvrchn"));
	sprintf(unilink_devId, "unilink_devId%s", nvram_safe_get("datasvrchn"));
	sprintf(unilink_devSecret, "unilink_devSecret%s", nvram_safe_get("datasvrchn"));
	sprintf(unilink_random, "unilink_random%s", nvram_safe_get("datasvrchn"));
	sprintf(unilink_cmdnam, "unilink_cmdnam%s", nvram_safe_get("datasvrchn"));
	show_remote_address(wp);
	show_ali_connect_type(wp);

	websWrite(wp,"<div class=\"setting\" id =\"id_subdev_check_cycle\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.subdev_check_cycle)</script></div>");
	websWrite(wp,"<input name=\"unilink_subdev_check_cycle\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(unilink_subdev_check_cycle));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.pk)</script></div>");
	websWrite(wp,"<input name=\"unilink_pk\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(unilink_pk));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.devId)</script></div>");
	websWrite(wp,"<input name=\"unilink_devId\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(unilink_devId));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.devSecret)</script></div>");
	websWrite(wp,"<input name=\"unilink_devSecret\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(unilink_devSecret));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.random)</script></div>");
	websWrite(wp,"<input name=\"unilink_random\" value=\"%s\" size=\"35\" maxlength=\"64\"  />",nvram_safe_get(unilink_random));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datanam)</script></div>");
	websWrite(wp,"<input name=\"unilink_cmdnam\" value=\"%s\" size=\"35\" maxlength=\"64\"  />",nvram_safe_get(unilink_cmdnam));
	websWrite(wp,"</div>");

	char unilink_hashMethod[64]="";
	sprintf(unilink_hashMethod, "unilink_hashMethod%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.hashMethod)</script></div>");
	websWrite(wp,"<select name=\"%s\">", "unilink_hashMethod");
	websWrite(wp,"<script type=\"text/javascript\">");

	websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
	if (nvram_match(unilink_hashMethod, "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"HmacMD5\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
	if (nvram_match(unilink_hashMethod, "2"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"HmacSHA1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"3\\\"");
	if (nvram_match(unilink_hashMethod, "3"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"HmacSHA256\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"4\\\"");
	if (nvram_match(unilink_hashMethod, "4"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"HmacSHA512\" + \"</option>\");\n");
	websWrite(wp,"</script>");
	websWrite(wp,"</select>");
	websWrite(wp,"</div>");

	char mqtt_keepalive[64]="";
	sprintf(mqtt_keepalive, "mqtt_keepalive%s", nvram_safe_get("datasvrchn"));
	
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
	websWrite(wp,"<input name=\"mqtt_keepalive\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_keepalive));
	websWrite(wp,"</div>");

	char maxnode[24]="";
	sprintf(maxnode, "maxnode%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.reportcount)</script></div>");
	websWrite(wp,"<input name=\"maxnode\" value=\"%s\" size=\"10\" maxlength=\"9\"	/>",nvram_safe_get(maxnode));
	websWrite(wp,"</div>");
	

	char datachange[24]="";
	sprintf(datachange, "datachange%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datachange)</script></div>");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
	          nvram_match(datachange,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
	          nvram_match(datachange,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");

	char datastore[24]="";
	sprintf(datastore, "datastore%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datastore)</script></div>");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
	          nvram_match(datastore,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
	          nvram_match(datastore,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");

	show_datastore(wp);
	show_mqtt_ssl(wp);
}
#endif
#ifdef HAVE_YFGW
void ej_show_yfgw_trnsproto_cfg(webs_t wp)
{
	//yfgw cloud
	char yfgw_pk[64]="";
	char yfgw_devKey[64]="";
	char yfgw_devSecret[64]="";
	char ali_report_cycle[64]="";

	sprintf(yfgw_pk, "yfgw_pk%s", nvram_safe_get("datasvrchn"));
	sprintf(yfgw_devKey, "yfgw_devKey%s", nvram_safe_get("datasvrchn"));
	sprintf(yfgw_devSecret, "yfgw_devSecret%s", nvram_safe_get("datasvrchn"));
	show_remote_address(wp);

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.pk)</script></div>");
	websWrite(wp,"<input name=\"yfgw_pk\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(yfgw_pk));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.devicekey)</script></div>");
	websWrite(wp,"<input name=\"yfgw_devKey\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(yfgw_devKey));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.devSecret)</script></div>");
	websWrite(wp,"<input name=\"yfgw_devSecret\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(yfgw_devSecret));
	websWrite(wp,"</div>");

	char yfgw_hashMethod[64]="";
	sprintf(yfgw_hashMethod, "yfgw_hashMethod%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.hashMethod)</script></div>");
	websWrite(wp,"<select name=\"%s\">", "yfgw_hashMethod");
	websWrite(wp,"<script type=\"text/javascript\">");

	websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
	if (nvram_match(yfgw_hashMethod, "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"HmacMD5\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
	if (nvram_match(yfgw_hashMethod, "2"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"HmacSHA1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"3\\\"");
	if (nvram_match(yfgw_hashMethod, "3"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"HmacSHA256\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"4\\\"");
	if (nvram_match(yfgw_hashMethod, "4"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"HmacSHA512\" + \"</option>\");\n");
	websWrite(wp,"</script>");
	websWrite(wp,"</select>");
	websWrite(wp,"</div>");

	char mqtt_keepalive[64]="";
	sprintf(mqtt_keepalive, "mqtt_keepalive%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
	websWrite(wp,"<input name=\"mqtt_keepalive\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_keepalive));
	websWrite(wp,"</div>");

	char maxnode[24]="";
	sprintf(maxnode, "maxnode%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.reportcount)</script></div>");
	websWrite(wp,"<input name=\"maxnode\" value=\"%s\" size=\"10\" maxlength=\"9\"	/>",nvram_safe_get(maxnode));
	websWrite(wp,"</div>");

	char datachange[24]="";
	sprintf(datachange, "datachange%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datachange)</script></div>");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
	          nvram_match(datachange,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
	          nvram_match(datachange,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");

	char datastore[24]="";
	sprintf(datastore, "datastore%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datastore)</script></div>");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
	          nvram_match(datastore,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
	          nvram_match(datastore,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");

	show_datastore(wp);
	show_mqtt_ssl(wp);
#ifdef HAVE_FF62533000369DBD_F3x26
	char data_status[24]="";
	sprintf(data_status, "data_status%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.data_status)</script></div>");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"data_status\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
	          nvram_match(data_status,  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,
	          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"data_status\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
	          nvram_match(data_status,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");
#endif
}
#endif

#ifdef HAVE_FF70202304116500
void ej_show_vito_trnsproto_cfg(webs_t wp){
	char http_report_cycle[64] = "";
	char ip[48]="";
	char port[24]="";
	char deviceid[64]="";
	char devicename[128]="";
	char brand[128]="";
	char model[128]="";
	char devicetype[64]="";

	sprintf(http_report_cycle, "http_report_cycle%s", nvram_safe_get("datasvrchn"));
	sprintf(ip, "ser_remoteip%s", nvram_safe_get("datasvrchn"));
	sprintf(port, "ser_remoteport%s", nvram_safe_get("datasvrchn"));
	sprintf(deviceid, "vito_deviceid%s", nvram_safe_get("datasvrchn"));
	sprintf(devicename, "vito_devicename%s", nvram_safe_get("datasvrchn"));
	sprintf(brand, "vito_brand%s", nvram_safe_get("datasvrchn"));
	sprintf(model, "vito_model%s", nvram_safe_get("datasvrchn"));
	sprintf(devicetype, "vito_devicetype%s", nvram_safe_get("datasvrchn"));

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_url1)</script>&nbsp;</div>");
	websWrite(wp,"<input name=\"ser_remoteport\" value=\"%s\" size=\"30\" maxlength=\"256\"  />",nvram_safe_get(port));
	websWrite(wp,"</div>");

	websWrite(wp, "<div id=\"id_remote_client\">");
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_url2)</script>&nbsp;</div>");
	websWrite(wp,"<input name=\"ser_remoteip\" value=\"%s\" size=\"30\" maxlength=\"256\"  />",nvram_safe_get(ip));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\" id =\"id_vito_deviceid\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_deviceid)</script></div>");
	websWrite(wp,"<input name=\"vito_deviceid\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(deviceid));
	websWrite(wp,"</div>");
	
	websWrite(wp,"<div class=\"setting\" id =\"id_vito_devicename\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_devicename)</script></div>");
	websWrite(wp,"<input name=\"vito_devicename\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(devicename));
	websWrite(wp,"</div>");
	
	websWrite(wp,"<div class=\"setting\" id =\"id_vito_brand\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_brand)</script></div>");
	websWrite(wp,"<input name=\"vito_brand\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(brand));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\" id =\"id_vito_model\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_model)</script></div>");
	websWrite(wp,"<input name=\"vito_model\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(model));
	websWrite(wp,"</div>");
	
	websWrite(wp,"<div class=\"setting\" id =\"id_vito_devicetype\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.vito_devicetype)</script></div>");
	websWrite(wp,"<input name=\"vito_devicetype\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(devicetype));
	websWrite(wp,"</div>");

	// char http_method[64] = "";
	// sprintf(http_method, "http_method%s", nvram_safe_get("datasvrchn"));

	// websWrite(wp, "<div class=\"setting\">");
	// websWrite(wp, "<div class=\"label\">Method</div>");
	// websWrite(wp, "<select name=\"%s\">", "http_method");
	// websWrite(wp, "<script type=\"text/javascript\">");

	// websWrite(wp, "document.write(\"<option value=\\\"0\\\"");
	// if (nvram_match(http_method, "0"))
	// {
	// 		websWrite(wp, " selected=\\\"selected\\\"");
	// }
	// websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", live_translate("smtgw.vitomode1"));

	// websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
	// if (nvram_match(http_method, "1"))
	// {
	// 		websWrite(wp, " selected=\\\"selected\\\"");
	// }
	// websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", live_translate("smtgw.vitomode2"));
	// websWrite(wp,"</script>");
	// websWrite(wp,"</select>");
	// websWrite(wp,"</div>");
	// websWrite(wp,"</div>");
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
	websWrite(wp,"<input name=\"http_report_cycle\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(http_report_cycle));
	websWrite(wp,"</div>");
}

#endif

void ej_show_iec101_acq_linkaddr(webs_t wp)
{
	unsigned char devtyp[32]="";
	sprintf(devtyp, "devtyp%s", nvram_safe_get("chn"));
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");

	if(!nvram_match_int(devtyp, PLC_IEC_101_MASTER)) return;
	
	char linklen[64]="";
	sprintf(linklen, "linkaddr_len%s", nvram_safe_get("chn"));
	
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.linklen)</script></div>");
	websWrite(wp, "<select name=\"linkaddr_len\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(linklen, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(linklen, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");
}


void show_iec_listening_port(webs_t wp)
{
	websWrite(wp, "<div id=\"id_101_port\">");
	s_input_t ipt[]={{"smtgw.listen_port","listen_101port", 8, 20, nvram_safe_get_val_by_chn,-1},};
	smtgw_show_input_widget(wp, &ipt[0]);
	websWrite(wp, "</div>");
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
}

void show_dnp3_slave(webs_t wp)
{
	show_101_connect_type(wp);
	show_com_param(wp);
	show_remote_address(wp);
	show_iec_listening_port(wp);
	
	s_input_t ipt[]={
		{"modbus.lk_rmt_addr","dnp3desaddr", 8, 20, nvram_safe_get_val_by_chn,-1},
		{"modbus.lk_lcl_addr","dnp3locladdr", 8, 20, nvram_safe_get_val_by_chn,-1},
	};
	smtgw_show_input_widget(wp, &ipt[0]);
	smtgw_show_input_widget(wp, &ipt[1]);
	
#ifdef HAVE_ROUERT_FF78500000043BF6
	ej_show_comloss_sim_status(wp);
#endif
}

void show_iec101_trnsproto_cfg(webs_t wp)
{
	char listen_101port[64]="";
	sprintf(listen_101port, "listen_101port%s", nvram_safe_get("datasvrchn"));

	char pubaddr[64]="";
	sprintf(pubaddr, "pubaddr%s", nvram_safe_get("datasvrchn"));

	char linkaddr[64]="";
	sprintf(linkaddr, "linkaddr%s", nvram_safe_get("datasvrchn"));

	char banlance[64]="";
	sprintf(banlance, "banlance%s", nvram_safe_get("datasvrchn"));
	
	char linklen[64]="";
	sprintf(linklen, "linklen%s", nvram_safe_get("datasvrchn"));

	char commlen[64]="";
	sprintf(commlen, "commlen%s", nvram_safe_get("datasvrchn"));

	char resnlen[64]="";
	sprintf(resnlen, "resnlen%s", nvram_safe_get("datasvrchn"));

	char infolen[64]="";
	sprintf(infolen, "infolen%s", nvram_safe_get("datasvrchn"));

	show_101_connect_type(wp);
	show_com_param(wp);
	show_remote_address(wp);
	show_iec_listening_port(wp);
/*
	websWrite(wp, "<div id=\"id_101_port\">");
		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.listen_port)</script></div>");
		websWrite(wp,"<input name=\"listen_101port\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(listen_101port));
		websWrite(wp, "</div>");											
	websWrite(wp, "</div>");
*/
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.pubaddr)</script></div>");
	websWrite(wp,"<input name=\"pubaddr\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(pubaddr));
	websWrite(wp, "</div>");	

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.linkaddr)</script></div>");
	websWrite(wp,"<input name=\"linkaddr\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(linkaddr));
	websWrite(wp, "</div>");	

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.banlance)</script></div>");
	websWrite(wp, "<select name=\"banlance\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
	if (nvram_match(banlance, "0")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"No\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(banlance, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"Yes\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.linklen)</script></div>");
	websWrite(wp, "<select name=\"linklen\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(linklen, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(linklen, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.commlen)</script></div>");
	websWrite(wp, "<select name=\"commlen\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(commlen, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(commlen, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.resnlen)</script></div>");
	websWrite(wp, "<select name=\"resnlen\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(resnlen, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(resnlen, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.infolen)</script></div>");
	websWrite(wp, "<select name=\"infolen\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(infolen, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(infolen, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(infolen, "3")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"3\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	
}
#ifdef HAVE_FF5320220810A8M9
void ej_show_104_control_param(webs_t wp)
{
	char mqtt_keepalive[64]="";
	sprintf(mqtt_keepalive, "mqtt_keepalive%s", nvram_safe_get("datasvrchn"));
	char T0_num[64]="";
	sprintf(T0_num, "T0_num%s", nvram_safe_get("datasvrchn"));
	char T1_num[64]="";
	sprintf(T1_num, "T1_num%s", nvram_safe_get("datasvrchn"));
	char T2_num[64]="";
	sprintf(T2_num, "T2_num%s", nvram_safe_get("datasvrchn"));
	char T3_num[64]="";
	sprintf(T3_num, "T3_num%s", nvram_safe_get("datasvrchn"));
	char K_num[64]="";
	sprintf(K_num, "K_num%s", nvram_safe_get("datasvrchn"));
	char W_num[64]="";
	sprintf(W_num, "W_num%s", nvram_safe_get("datasvrchn"));
	char dis_num[64]="";
	sprintf(dis_num, "dis_num%s", nvram_safe_get("datasvrchn"));

	websWrite(wp, "<div id=\"id_mqtt_keepalive\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.cyclealive)</script></div>");
	websWrite(wp, "<input name=\"mqtt_keepalive\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(mqtt_keepalive));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_T0_num\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\">T0(s)</div>");
	websWrite(wp, "<input name=\"T0_num\" value=\"%s\" size=\"8\" maxlength=\"20\" onblur=\"valid_range(this,1,255,smtgw.cyclealive)\"/>",nvram_safe_get(T0_num));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_T1_num\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\">T1(s)</div>");
	websWrite(wp, "<input name=\"T1_num\" value=\"%s\" size=\"8\" maxlength=\"20\" onblur=\"valid_range(this,1,255,smtgw.cyclealive)\"/>",nvram_safe_get(T1_num));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_T2_num\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\">T2(s)</div>");
	websWrite(wp, "<input name=\"T2_num\" value=\"%s\" size=\"8\" maxlength=\"20\" onblur=\"valid_range(this,1,255,smtgw.cyclealive)\"/>",nvram_safe_get(T2_num));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_T3_num\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\">T3(s)</div>");
	websWrite(wp, "<input name=\"T3_num\" value=\"%s\" size=\"8\" maxlength=\"20\" onblur=\"valid_range(this,1,255,smtgw.cyclealive)\"/>",nvram_safe_get(T3_num));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_K_num\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\">K(APDUs)</div>");
	websWrite(wp, "<input name=\"K_num\" value=\"%s\" size=\"8\" maxlength=\"20\" onblur=\"valid_range(this,1,32767,smtgw.cyclealive)\"/>",nvram_safe_get(K_num));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_W_num\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\">K(APDUs)</div>");
	websWrite(wp, "<input name=\"W_num\" value=\"%s\" size=\"8\" maxlength=\"20\" onblur=\"valid_range(this,1,32767,smtgw.cyclealive)\"/>",nvram_safe_get(W_num));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");

	websWrite(wp, "<div id=\"id_dis_num\">");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.disconnectnum)</script></div>");
	websWrite(wp, "<input name=\"dis_num\" value=\"%s\" size=\"8\" maxlength=\"20\" onblur=\"valid_range(this,1,300,smtgw.disconnectnum)\"/>",nvram_safe_get(dis_num));
	websWrite(wp, "</div>");
	websWrite(wp, "</div>");
}
#endif
void show_iec104_trnsproto_cfg(webs_t wp)
{
	
	char linkaddr[64]="";
	sprintf(linkaddr, "linkaddr%s", nvram_safe_get("datasvrchn"));

	char linklen[64]="";
	sprintf(linklen, "linklen%s", nvram_safe_get("datasvrchn"));

	char commlen[64]="";
	sprintf(commlen, "commlen%s", nvram_safe_get("datasvrchn"));

	char resnlen[64]="";
	sprintf(resnlen, "resnlen%s", nvram_safe_get("datasvrchn"));

	char infolen[64]="";
	sprintf(infolen, "infolen%s", nvram_safe_get("datasvrchn"));

	//char listen_port[64]="";
	//sprintf(listen_port, "listen_port%s", nvram_safe_get("datasvrchn"));

	show_mdbs_rtu2tcp_connect_type(wp);
	show_remote_address(wp);
	show_listen_port(wp);
/*
	websWrite(wp, "<div id=\"id_listen_port\">");
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.listen_port)</script></div>");
	websWrite(wp,"<input name=\"listen_port\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(listen_port));
	websWrite(wp,"</div>");
	websWrite(wp,"</div>");
*/
	websWrite(wp, "<div class= \"setting\" >");
#ifdef HAVE_ROUERT_FF78500000043BF6
	websWrite(wp, "<div class=\"label\">Commond Address</div>");
#elif HAVE_FF77300000086E5A_RELAY
	websWrite(wp, "<div class=\"label\">ASDU address</div>");
#else
	websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.linkaddr)</script></div>");
#endif
	websWrite(wp,"<input name=\"linkaddr\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(linkaddr));
	websWrite(wp, "</div>");	
#if 0
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.linklen)</script></div>");
	websWrite(wp, "<select name=\"linklen\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(linklen, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(linklen, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");
#endif
	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.commlen)</script></div>");
	websWrite(wp, "<select name=\"commlen\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(commlen, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(commlen, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.resnlen)</script></div>");
	websWrite(wp, "<select name=\"resnlen\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(resnlen, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(resnlen, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(resnlen, "3")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"3\" + \"</option>\");\n");
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");

	websWrite(wp, "<div class= \"setting\" >");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.infolen)</script></div>");
	websWrite(wp, "<select name=\"infolen\" >");
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
	if (nvram_match(infolen, "1")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
	if (nvram_match(infolen, "2")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
	if (nvram_match(infolen, "3")) {
			websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\"  + \"3\" + \"</option>\");\n");
		
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");		    
	websWrite(wp, "</div>");
#ifdef HAVE_ROUERT_FF78500000043BF6
	ej_show_comloss_sim_status(wp);
#endif
	s_input_t ipt[]={{"smtgw.reporttime","per_cyc", 6, 12, nvram_safe_get_val_by_chn,-1},};
	smtgw_show_input_widget(wp, &ipt[0]);
#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_show_T(wp);
#endif
#ifdef HAVE_FF5320220810A8M9
	ej_show_104_control_param(wp);
#endif
}


void ej_show_puaoyun_trnsproto_cfg(webs_t wp)
{
	char deviceid[24]="";
	char mqttuser[24]="";
	char mqttreport[24]="";
	char pswd[24]="";
	char key[24]="";

	sprintf(deviceid, "deviceid%s", nvram_safe_get("datasvrchn"));
	sprintf(mqttuser, "mqttuser%s", nvram_safe_get("datasvrchn"));
	sprintf(mqttreport, "mqttreport%s", nvram_safe_get("datasvrchn"));
	sprintf(pswd, "pswd%s", nvram_safe_get("datasvrchn"));
	sprintf(key, "key%s", nvram_safe_get("datasvrchn"));

	show_remote_address(wp);

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.devid)</script></div>");
	websWrite(wp,"<input name=\"deviceid\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(deviceid));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.mqttuser)</script></div>");
	websWrite(wp,"<input name=\"mqttuser\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(mqttuser));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.mqttreport)</script></div>");
	websWrite(wp,"<input name=\"mqttreport\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(mqttreport));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.pswd)</script></div>");
	websWrite(wp,"<input name=\"pswd\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(pswd));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.prodkey)</script></div>");
	websWrite(wp,"<input name=\"key\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(key));
	websWrite(wp,"</div>");
	
}

void ej_show_interface_id(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_FF62533000172974
	char intid[32]="";
	sprintf(intid, "intid%s", nvram_safe_get("chn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.intfid)</script></div>");
	websWrite(wp,"<input name=\"intid\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(intid));
	websWrite(wp,"</div>");
#endif
}

void ej_show_slidcode(webs_t wp, int argc, char_t ** argv)
{
#ifdef HAVE_GENYUN
	char EquipCode[32]="";
	sprintf(EquipCode, "EquipCode%s", nvram_safe_get("datasvrchn"));
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">EquipCode</div>");
	websWrite(wp,"<input name=\"EquipCode\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(EquipCode));
	websWrite(wp,"</div>");
#endif
}

#ifdef HAVE_FF62533000172974
void ej_show_svr_link_check(webs_t wp, int argc, char_t ** argv)
{
	char svrchk[32] = "";
	sprintf(svrchk, "svrchk%s", nvram_safe_get("datasvrchn"));

	char svrchkintv[32] = "";
	sprintf(svrchkintv, "svrchkintv%s", nvram_safe_get("datasvrchn"));
	
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.svrchk)</script></div>");
	websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"svrchk\" onclick=\"svr_link_check_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                       nvram_match(svrchk,  "1") ?"checked=\"checked\"" : "");
          websWrite(wp,
                      "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"svrchk\" onclick=\"svr_link_check_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                       nvram_match(svrchk,  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");

	websWrite(wp, "<div id=\"id_svrchk\">");
		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.svrchkintv)</script>(s)</div>");
		websWrite(wp,"<input name=\"svrchkintv\" value=\"%s\" size=\"10\" maxlength=\"12\"  />",nvram_safe_get(svrchkintv));
		websWrite(wp, "</div>");											
	websWrite(wp, "</div>");
}
#endif
#ifdef HAVE_ZHENGBANG
void show_zhengbang_cfg(webs_t wp)
{
		show_remote_address(wp);

		char devsn[32]="";
		char datachange[32]="";
		char heatbeattime[32]="";
		
		sprintf(datachange, "datachange%s", nvram_safe_get("datasvrchn"));
		sprintf(devsn, "devcode%s", nvram_safe_get("datasvrchn"));
		sprintf(heatbeattime, "heatbeattime%s", nvram_safe_get("datasvrchn"));
		
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.devsn)</script></div>");
		websWrite(wp,"<input name=\"devcode\" value=\"%s\" size=\"24\" maxlength=\"20\"  />",nvram_safe_get(devsn));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.heatbeattime)</script></div>");
		websWrite(wp,"<input name=\"heatbeattime\" value=\"%s\" size=\"10\" maxlength=\"12\"  />",nvram_safe_get(heatbeattime));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datachange)</script></div>");
		websWrite(wp,
                          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                           nvram_match(datachange,  "1") ?"checked=\"checked\"" : "");
              websWrite(wp,
                          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                           nvram_match(datachange,  "0") ?"checked=\"checked\"" : "");
		websWrite(wp,"</div>");
}
#endif

#ifdef HAVE_IEC1012104
void ej_show_iec101_cfg(webs_t wp)
{
	char aplpro[32]="";
	sprintf(aplpro, "aplpro%s", nvram_safe_get("chn"));
	if(nvram_match(aplpro, "1")) {
		websWrite(wp,"</br>");
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.linkaddr)</script></div>");
		websWrite(wp,"<input name=\"xlinkaddr\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get("xlinkaddr"));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.comm_addr)</script></div>");
		websWrite(wp,"<input name=\"xcomm_addr\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get("xcomm_addr"));
		websWrite(wp,"</div>");

		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.linklen)</script></div>");
		websWrite(wp, "<select name=\"xlinklen\" >");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match("xlinklen", "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match("xlinklen", "2")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");
			
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");		    
		websWrite(wp, "</div>");

		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.commlen)</script></div>");
		websWrite(wp, "<select name=\"xcommlen\" >");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match("xcommlen", "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match("xcommlen", "2")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");
			
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");		    
		websWrite(wp, "</div>");

		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.resnlen)</script></div>");
		websWrite(wp, "<select name=\"xresnlen\" >");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match("xresnlen", "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match("xresnlen", "2")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");
			
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");		    
		websWrite(wp, "</div>");

		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.infolen)</script></div>");
		websWrite(wp, "<select name=\"xinfolen\" >");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match("xinfolen", "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"1\" + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
		if (nvram_match("xinfolen", "2")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"2\" + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "3");
		if (nvram_match("xinfolen", "3")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"3\" + \"</option>\");\n");
			
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");		    
		websWrite(wp, "</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.fullcall_cycle)</script></div>");
		websWrite(wp,"<input name=\"xfullcall_cycle\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get("xfullcall_cycle"));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(modbus.timesyn)</script></div>");
		websWrite(wp,"<input name=\"xtimesyn\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get("xtimesyn"));
		websWrite(wp,"</div>");

		char balance[32]="";
		sprintf(balance, "xbalance");
		websWrite(wp, "<div class= \"setting\" >");
		websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.banlance)</script></div>");
		websWrite(wp, "<select name=\"xbalance\" >");
		websWrite(wp, "<script type=\"text/javascript\">\n");
		websWrite(wp, "//<![CDATA[\n");
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "0");
		if (nvram_match(balance, "0")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"No\" + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
		if (nvram_match(balance, "1")) {
				websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\"  + \"Yes\" + \"</option>\");\n");
			
		websWrite(wp, " //]]>\n</script>\n");
		websWrite(wp, "</select>\n");		    
		websWrite(wp, "</div>");


	}
	
}

#endif			

#if defined( HAVE_FF1820200115Z1CN)||defined(HAVE_FF62533000172974)
void ej_show_string_order(webs_t wp)
{
	s_select_t sl[]={
		{"String","str_order","0,1,2,3","ABCD,DCBA,CDAB,BADC",-1,NULL,nvram_value_match_by_plc_chn},
	};
	smtgw_show_select_widget(wp, &sl[0]);
}

void ej_show_string_order_down(webs_t wp)
{
	s_select_t sl[]={
		{"String","str_order_d","0,1,2,3","ABCD,DCBA,CDAB,BADC",-1,NULL,nvram_value_match_by_plc_chn},
	};
	smtgw_show_select_widget(wp, &sl[0]);
}

#endif

void ej_show_bit64_up(webs_t wp)
{
	s_select_t sl[]={
		{"bit64","bit64_order","0,1,2,3","ABCDEFGH,HGFEDCBA,GHEFCDAB,BADCFEHG",-1,NULL,nvram_value_match_by_plc_chn},
		{"smtgw.flt64","flt64_order","0,1,2,3","ABCDEFGH,HGFEDCBA,GHEFCDAB,BADCFEHG",-1,NULL,nvram_value_match_by_plc_chn},
	};
	smtgw_show_select_widget(wp, &sl[0]);
	smtgw_show_select_widget(wp, &sl[1]);
}

void ej_show_bit64_down(webs_t wp)
{
	s_select_t sl[]={
		{"bit64","bit64_order_d","0,1,2,3","ABCDEFGH,HGFEDCBA,GHEFCDAB,BADCFEHG",-1,NULL,nvram_value_match_by_plc_chn},
		{"smtgw.flt64","flt64_order_d","0,1,2,3","ABCDEFGH,HGFEDCBA,GHEFCDAB,BADCFEHG",-1,NULL,nvram_value_match_by_plc_chn},
	};
	smtgw_show_select_widget(wp, &sl[0]);
	smtgw_show_select_widget(wp, &sl[1]);
}

#if defined(HAVE_FF772000000629B4)
void show_http_dev_id_info(webs_t wp)
{
	char http_report_devid[65]="";
	sprintf(http_report_devid, 		"http_report_devid%s", 		nvram_safe_get("datasvrchn"));
	
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\">Clientid</div>");
	websWrite(wp,"<input name=\"http_report_devid\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(http_report_devid));
	websWrite(wp,"</div>");
}
#endif

#if defined(HAVE_FF8720221208N4WX)
void show_http_parameter_info(webs_t wp)
{
	char http_report_username[65]="", http_report_password[65]="", http_report_devid[65]="", http_report_srvname[65]="";
	sprintf(http_report_username, 	"http_report_username%s", 	nvram_safe_get("datasvrchn"));
	sprintf(http_report_password, 	"http_report_password%s", 	nvram_safe_get("datasvrchn"));
	sprintf(http_report_devid, 		"http_report_devid%s", 		nvram_safe_get("datasvrchn"));
	sprintf(http_report_srvname, 	"http_report_srvname%s", 	nvram_safe_get("datasvrchn"));
	
	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(share.srv)</script></div>");
	websWrite(wp,"<input name=\"http_report_srvname\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(http_report_srvname));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(share.usrname)</script></div>");
	websWrite(wp,"<input name=\"http_report_username\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(http_report_username));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(share.passwd)</script></div>");
	websWrite(wp,"<input name=\"http_report_password\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(http_report_password));
	websWrite(wp,"</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(management.remote_manager_devid)</script></div>");
	websWrite(wp,"<input name=\"http_report_devid\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(http_report_devid));
	websWrite(wp,"</div>");
}
#endif

int show_mqtt_proto_match(char *trnspro)
{
	if(smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_FF)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_FF_MQTT_NEW)
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_BAIDU_IOT)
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
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_ONENET_STUDIO)
#endif
#ifdef HAVE_FF6251100081521B
        ||smtgw_nv_match_int(trnspro, TRNS_PROTO_XASN)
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
#ifdef HAVE_FF625350005989AD_G100
	    ||smtgw_nv_match_int(trnspro, TRNS_PROTO_QZDX)
#endif
#ifdef HAVE_FF9920221027C2KV
	    ||smtgw_nv_match_int(trnspro, TRNS_PROTO_FZSW)
#endif
#ifdef HAVE_FF6254400014381E
	    ||smtgw_nv_match_int(trnspro, TRNS_PROTO_DQY)
#endif
#ifdef HAVE_FF4020220713DNWO
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_CUSTOM_MQTT)
#endif
#ifdef HAVE_FF62536000139F7C
		||smtgw_nv_match_int(trnspro, TRNS_PROTO_LKPT)
#endif
#ifdef HAVE_FF4020220713DNWO
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_CUSTOM_MQTT)
#endif
#ifdef HAVE_FF1220210121KN7Q
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_HM)
#endif
#ifdef HAVE_FF722022052403YI
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_EDGE)
#endif
#ifdef HAVE_FF62535000239393_ROUERT
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_YD_MQTT)
#endif
#ifdef HAVE_FF3820230308VGNK
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_WZSW)
#endif
#ifdef HAVE_FF6253100011046B
			||smtgw_nv_match_int(trnspro, TRNS_PROTO_WPG_MQTT)
#endif
#ifdef HAVE_CTWING_NEW
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_CTWING_NEW)
#endif
#ifdef HAVE_AK_MQTT
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_MQTT_YK)
#endif
#ifdef HAVE_FF9920230928Z1M9
	||smtgw_nv_match_int(trnspro,TRNS_PROTO_MQTT_ZF)
#endif
#ifdef HAVE_FF3620220217P3WK
	||smtgw_nv_match_int(trnspro,TRNS_PROTO_CY)
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	||smtgw_nv_match_int(trnspro,TRNS_IOT_PLATFORM_ACCESS_PROTOCOL)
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
#ifdef HAVE_FF3820230308VGNK
	||smtgw_nv_match_int(trnspro, TRNS_PROTO_WZSW)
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

void ej_show_mult_topic_settings(webs_t wp)
{
		APP_TRACE("[%s](%d)", __func__, __LINE__);
		websWrite(wp, "<script type=\"text/javascript\">");
		websWrite(wp, "//<![CDATA[\r\n");
		websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.multtopic + \"\\\" onclick=\\\"window.location.href='/multtopic_setting.asp'\\\" />\");\n");
		websWrite(wp, "//]]>");
		websWrite(wp, "</script>");
}

void ej_show_various_trnsproto_cfg(webs_t wp, int argc, char_t ** argv)
{
	char trnspro[64]="";
	sprintf(trnspro, "trnspro%s", nvram_safe_get("datasvrchn"));

	if(show_mqtt_proto_match(nvram_safe_get(trnspro)))
	{
		//mqtt, ff_mqtt,baidu tian gong

#ifdef HAVE_FF62533000172974
		if(nvram_match_int(trnspro,TRNS_PROTO_FF_MQTT_NEW)||nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF)) 
        	{
			ej_show_svr_link_check(wp, argc, argv);
		}
#endif
#ifdef HAVE_FF62564000194A7B
		if(nvram_match_int(trnspro,TRNS_PROTO_KC)) 
        	{
			FF62564000194A7B_show_mqtt_cfg(wp, argc, argv);
			return;
		}
#endif
#ifdef HAVE_FF625310012896D7_LIKONG
		if(nvram_match_int(trnspro,TRNS_PROTO_LIKONG)) {
			show_FF625310012896D7_config(wp);
		}
#endif
		show_remote_address(wp);

		char mqtt_username[64]="";
		char mqtt_pswd[64]="";
		char mqtt_keepalive[64]="";
		char maxnode[24]="";
		char datachange[24]="";
		char datastore[24]="";
		char store_mode[24]="";
		char clear_data[24]="";
		
		sprintf(mqtt_username, "mqtt_username%s", nvram_safe_get("datasvrchn"));
		sprintf(mqtt_pswd, "mqtt_pswd%s", nvram_safe_get("datasvrchn"));
		sprintf(mqtt_keepalive, "mqtt_keepalive%s", nvram_safe_get("datasvrchn"));
		sprintf(maxnode, "maxnode%s", nvram_safe_get("datasvrchn"));
		sprintf(datachange, "datachange%s", nvram_safe_get("datasvrchn"));
		sprintf(datastore, "datastore%s", nvram_safe_get("datasvrchn"));
		sprintf(store_mode, "store_mode%s", nvram_safe_get("datasvrchn"));
		sprintf(clear_data, "clear_data%s", nvram_safe_get("datasvrchn"));
#ifdef HAVE_FF6251100081521B
		if(nvram_match_int(trnspro, TRNS_PROTO_XASN))
		{
			char mqtt_pkey[80]="";
			sprintf(mqtt_pkey, "mqtt_pkey%s", nvram_safe_get("datasvrchn"));
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\">pKey</div>");
			websWrite(wp,"<input name=\"mqtt_pkey\" value=\"%s\" size=\"25\" maxlength=\"80\"  />",nvram_safe_get(mqtt_pkey));
			websWrite(wp,"</div>");
			char clientid[48]="";
			char val[48] = "";
			sprintf(clientid, "clientid%s", nvram_safe_get("datasvrchn"));
			sprintf(val, "%sD%s", nvram_safe_get(mqtt_pkey), nvram_safe_get("SN"));
			nvram_set(clientid, val);
		}
#endif
#ifdef HAVE_MQTT_CGY2
		if(nvram_match_int(trnspro, TRNS_PROTO_CGY))
		{
			char mqtt_heatbeattime[64]="";
            sprintf(mqtt_heatbeattime, "mqtt_heatbeattime%s", nvram_safe_get("datasvrchn"));
            websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.heatbeattime)</script></div>");
			websWrite(wp,"<input name=\"mqtt_heatbeattime\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_heatbeattime));
			websWrite(wp,"</div>");

			char mqtt_eventtime[64]="";
            sprintf(mqtt_eventtime, "mqtt_eventtime%s", nvram_safe_get("datasvrchn"));
            websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.eventtime)</script></div>");
			websWrite(wp,"<input name=\"mqtt_eventtime\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_eventtime));
			websWrite(wp,"</div>");
		}
#endif
#ifdef HAVE_FF7980000009287F
        if(nvram_match_int(trnspro, TRNS_PROTO_ITALY_MQTT))
		{
			char mqtt_owner[80]="";
			sprintf(mqtt_owner, "mqtt_owner%s", nvram_safe_get("datasvrchn"));
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\">owner</div>");
			websWrite(wp,"<input name=\"mqtt_owner\" value=\"%s\" size=\"25\" maxlength=\"80\"  />",nvram_safe_get(mqtt_owner));
			websWrite(wp,"</div>");

            		char mqtt_qos[64]="";
			sprintf(mqtt_qos, "mqtt_qos%s", nvram_safe_get("datasvrchn"));
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\">QOS</div>");
			websWrite(wp,"<select name=\"%s\">", "mqtt_qos");
			websWrite(wp,"<script type=\"text/javascript\">");
			websWrite(wp, "document.write(\"<option value=\\\"0\\\"");
			if (nvram_match(mqtt_qos, "0"))
			{
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\" + \"QOS0\" + \"</option>\");\n");
			websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
			if (nvram_match(mqtt_qos, "1"))
			{
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\" + \"QOS1\" + \"</option>\");\n");
			websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
			if (nvram_match(mqtt_qos, "2"))
			{
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\" + \"QOS2\" + \"</option>\");\n");
			websWrite(wp,"</script>");
			websWrite(wp,"</select>");
			websWrite(wp,"</div>");
		}
#endif
#ifdef HAVE_FF62533000233ACD
		if(nvram_match_int(trnspro, TRNS_PROTO_YUNKE_HAIRONG))
		{
			show_mdbs_devID(wp);
		}
#endif
#ifdef HAVE_MQTT_ONENET
		if(nvram_match_int(trnspro,TRNS_PROTO_ONENET)
            ||nvram_match_int(trnspro,TRNS_PROTO_ONENET_IOT)
            ||nvram_match_int(trnspro,TRNS_PROTO_ONENET_STUDIO))
		{
			char onenet_productid[64]="";
			char onenet_deviceid[64]="";
			char onenet_authinfo[256]="";
			char reporttype[64]="";
			sprintf(onenet_productid, "onenet_productid%s", nvram_safe_get("datasvrchn"));
			sprintf(onenet_deviceid, "onenet_deviceid%s", nvram_safe_get("datasvrchn"));
			sprintf(onenet_authinfo, "onenet_authinfo%s", nvram_safe_get("datasvrchn"));
			sprintf(reporttype, "reporttype%s", nvram_safe_get("datasvrchn"));

			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.productid)</script></div>");
			websWrite(wp,"<input name=\"onenet_productid\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(onenet_productid));
			websWrite(wp,"</div>");
			if(!nvram_match_int(trnspro,TRNS_PROTO_ONENET_STUDIO))
			{
				websWrite(wp,"<div class=\"setting\">");
				websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.deviceid)</script></div>");
				websWrite(wp,"<input name=\"onenet_deviceid\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(onenet_deviceid));
				websWrite(wp,"</div>");
			}

			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.authinfo)</script></div>");
			websWrite(wp,"<input name=\"onenet_authinfo\" value=\"%s\" size=\"40\" maxlength=\"256\"  />",nvram_safe_get(onenet_authinfo));
			websWrite(wp,"</div>");

			if(nvram_match_int(trnspro,TRNS_PROTO_ONENET_IOT)||nvram_match_int(trnspro,TRNS_PROTO_ONENET_STUDIO))
			{
				char onenet_year[64]="";
				sprintf(onenet_year, "onenet_year%s", nvram_safe_get("datasvrchn"));
				char onenet_mon[64]="";
				sprintf(onenet_mon, "onenet_mon%s", nvram_safe_get("datasvrchn"));
				char onenet_day[64]="";
				sprintf(onenet_day, "onenet_day%s", nvram_safe_get("datasvrchn"));
				char onenet_hour[64]="";
				sprintf(onenet_hour, "onenet_hour%s", nvram_safe_get("datasvrchn"));
				char onenet_min[64]="";
				sprintf(onenet_min, "onenet_min%s", nvram_safe_get("datasvrchn"));
				char onenet_sec[64]="";
				sprintf(onenet_sec, "onenet_sec%s", nvram_safe_get("datasvrchn"));

				websWrite(wp,"<div class=\"setting\">");
				websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.close_time)</script></div>");
				websWrite(wp,"<input class=\"num\" maxtlength=\"4\" value=\"%s\" size=\"4\" id=\"onenet_year\" name=\"onenet_year\" onblur=\"valid_range(this,1970,2069,'Year')\"  onblur=\"valid_rang(this,1970,2069,'Year')\" />-\
				<input class=\"num\" maxtlength=\"2\" value=\"%s\" size=\"2\" id=\"onenet_mon\" name=\"onenet_mon\" onblur=\"valid_range(this,1,12,'Month')\" />-\
				<input class=\"num\" maxtlength=\"2\" value=\"%s\" size=\"2\" id=\"onenet_day\" name=\"onenet_day\" onblur=\"valid_range(this,1,31,'Day')\" />&nbsp\
				<input class=\"num\" maxtlength=\"2\" value=\"%s\" size=\"2\" id=\"onenet_hour\" name=\"onenet_hour\" onblur=\"valid_range(this,0,23,'Hour')\" />:\
				<input class=\"num\" maxtlength=\"2\" value=\"%s\" size=\"2\" id=\"onenet_min\" name=\"onenet_min\" onblur=\"valid_range(this,0,59,'Minute')\" />:\
				<input class=\"num\" maxtlength=\"2\" value=\"%s\" size=\"2\" id=\"onenet_sec\" name=\"onenet_sec\" onblur=\"valid_range(this,0,59,'Second')\" />&nbsp&nbsp&nbsp",
				          nvram_safe_get(onenet_year),
				          nvram_safe_get(onenet_mon),
				          nvram_safe_get(onenet_day),
				          nvram_safe_get(onenet_hour),
				          nvram_safe_get(onenet_min),
				          nvram_safe_get(onenet_sec));
				websWrite(wp,"</div>");
				char onenet_encytype[64]="";
				sprintf(onenet_encytype, "onenet_encytype%s", nvram_safe_get("datasvrchn"));
				websWrite(wp,"<div class=\"setting\">");
				websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.hashMethod)</script></div>");
				websWrite(wp,"<select name=\"%s\">", "onenet_encytype");
				websWrite(wp,"<script type=\"text/javascript\">");
				websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
				if (nvram_match(onenet_encytype, "1"))
				{
					websWrite(wp, " selected=\\\"selected\\\"");
				}
				websWrite(wp, ">\" + \"Md5\" + \"</option>\");\n");
				websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
				if (nvram_match(onenet_encytype, "2"))
				{
					websWrite(wp, " selected=\\\"selected\\\"");
				}
				websWrite(wp, ">\" + \"Sha1\" + \"</option>\");\n");
				websWrite(wp, "document.write(\"<option value=\\\"3\\\"");
				if (nvram_match(onenet_encytype, "3"))
				{
					websWrite(wp, " selected=\\\"selected\\\"");
				}
				websWrite(wp, ">\" + \"Sha256\" + \"</option>\");\n");
				websWrite(wp,"</script>");
				websWrite(wp,"</select>");
				websWrite(wp,"</div>");
				if(nvram_match_int(trnspro,TRNS_PROTO_ONENET_STUDIO))
				{
					show_onenet_productname(wp);
                    char ali_subdev_check_cycle[64]="";
	                sprintf(ali_subdev_check_cycle, "ali_subdev_check_cycle%s", nvram_safe_get("datasvrchn"));
                    show_ali_connect_type(wp);
                    websWrite(wp,"<div class=\"setting\" id =\"id_subdev_check_cycle\">");
                    websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.subdev_check_cycle)</script></div>");
                    websWrite(wp,"<input name=\"ali_subdev_check_cycle\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(ali_subdev_check_cycle));
                    websWrite(wp,"</div>");
				}
			}
			else if(nvram_match_int(trnspro,TRNS_PROTO_ONENET))
			{
				websWrite(wp,"<div class=\"setting\">");
				websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></div>");
				websWrite(wp,"<select name=\"%s\">", "reporttype");
				websWrite(wp,"<script type=\"text/javascript\">");
				websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
				if (nvram_match(reporttype, "1"))
				{
					websWrite(wp, " selected=\\\"selected\\\"");
				}
				websWrite(wp, ">\" + \"Json data format1\" + \"</option>\");\n");

				websWrite(wp, "document.write(\"<option value=\\\"3\\\"");
				if (nvram_match(reporttype, "3"))
				{
					websWrite(wp, " selected=\\\"selected\\\"");
				}
				websWrite(wp, ">\" + \"Json data format2\" + \"</option>\");\n");
				websWrite(wp,"</script>");
				websWrite(wp,"</select>");
				websWrite(wp,"</div>");
			}
		}
#endif
        if(!nvram_match_int(trnspro, TRNS_PROTO_ONENET) 
            && !nvram_match_int(trnspro, TRNS_PROTO_ONENET_IOT) 
            && !nvram_match_int(trnspro, TRNS_PROTO_ONENET_STUDIO)
#ifdef HAVE_FF2220220408RFBP
			&& !nvram_match_int(trnspro, TRNS_PROTO_TXY)
#endif
#ifdef HAVE_FF62532000562275_JETLINK
			&& !nvram_match_int(trnspro, TRNS_PROTO_JETLINKS)
#endif
            )
        {
        	#ifdef HAVE_THREE_ELEMENTS
        	websWrite(wp,"<div class=\"setting\" id =\"id_type1_3\">");
		#endif
    		websWrite(wp,"<div class=\"setting\">");
    		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.mqttuser)</script></div>");
    		websWrite(wp,"<input name=\"mqtt_username\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_username));
    		websWrite(wp,"</div>");

    		websWrite(wp,"<div class=\"setting\">");
    		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.pswd)</script></div>");
#ifdef HAVE_FF7980000009287F
		websWrite(wp,"<input type=\"password\" name=\"mqtt_pswd\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(mqtt_pswd));
#else
    		websWrite(wp,"<input name=\"mqtt_pswd\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(mqtt_pswd));
#endif
    		websWrite(wp,"</div>");
		#ifdef HAVE_THREE_ELEMENTS
		websWrite(wp,"</div>");
		#endif
        }
		if(nvram_match_int(trnspro, TRNS_PROTO_MQTT_FF)
            ||nvram_match_int(trnspro, TRNS_PROTO_FF_MQTT_NEW)
			||nvram_match_int(trnspro, TRNS_PROTO_MQTT_TRNS)
			||nvram_match_int(trnspro, TRNS_PROTO_QLS_MQTT)
			||nvram_match_int(trnspro, TRNS_PROTO_BAIDU_IOT)
#ifdef HAVE_FF62533000243162
            ||nvram_match_int(trnspro, TRNS_PROTO_KANEDA)
#endif
#ifdef HAVE_FF62551000197E1D
            ||nvram_match_int(trnspro, TRNS_PROTO_YYXT)
#endif
#ifdef HAVE_FF62533000233ACD
            ||nvram_match_int(trnspro, TRNS_PROTO_YUNKE_HAIRONG)
#endif
#ifdef HAVE_MQTT_DAZK
            ||nvram_match_int(trnspro, TRNS_PROTO_DAZK)
#endif
#ifdef HAVE_FF625310015053EB
			||nvram_match_int(trnspro, TRNS_PROTO_CTWING)
#endif
#ifdef HAVE_FF3420220524CD19
            ||nvram_match_int(trnspro, TRNS_PROTO_RUBAN_IOT)
#endif
#ifdef HAVE_FF625350005989AD_G100
			||nvram_match_int(trnspro, TRNS_PROTO_QZDX)
#endif
#ifdef HAVE_FF9920221027C2KV
            ||nvram_match_int(trnspro, TRNS_PROTO_FZSW)
#endif
#ifdef HAVE_FF4020220713DNWO
			||nvram_match_int(trnspro, TRNS_PROTO_CUSTOM_MQTT)
#endif
#ifdef HAVE_FF62536000139F7C
			||nvram_match_int(trnspro, TRNS_PROTO_LKPT)
#endif
#ifdef HAVE_FF1220210121KN7Q
			||nvram_match_int(trnspro, TRNS_PROTO_MQTT_HM)
#endif
#ifdef HAVE_FF62535000239393_ROUERT
			||nvram_match_int(trnspro, TRNS_PROTO_YD_MQTT)
#endif
#ifdef HAVE_FF6253100011046B
			||nvram_match_int(trnspro, TRNS_PROTO_WPG_MQTT)
#endif

#ifdef HAVE_FF3820230308VGNK
			||nvram_match_int(trnspro, TRNS_PROTO_WZSW)
#endif
#ifdef HAVE_FF3820230308VGNK
			||nvram_match_int(trnspro, TRNS_PROTO_WZSW)
#endif
#ifdef HAVE_AK_MQTT
			||nvram_match_int(trnspro, TRNS_PROTO_MQTT_YK)
#endif
#ifdef HAVE_FF3620220217P3WK
			||nvram_match_int(trnspro, TRNS_PROTO_CY)
#endif
#ifdef HAVE_FF8520230417O8CI
			||nvram_match_int(trnspro, TRNS_PROTO_YSD_MQTT)
#endif
#ifdef HAVE_FF625310004168A1_AKS
			||nvram_match_int(trnspro, TRNS_PROTO_AKS_MQTT)
#endif
#ifdef HAVE_FF6253300015819B_MQTT
			||nvram_match_int(trnspro, TRNS_PROTO_IOT_MQTT)
#endif
#ifdef HAVE_FF6253300015819B_AES
			||nvram_match_int(trnspro, TRNS_PROTO_AES_MQTT)
#endif
			||nvram_match_int(trnspro, TRNS_PROTO_HUAWEI_IOTDA)
			)
		{
#if !(defined(HAVE_FF0420211209DXGL)) && !(defined(HAVE_FF8520230417O8CI)) && !(defined(HAVE_FF80202210317W0A))
			ej_show_mqtt_topic(wp);
#endif
		}
#ifdef HAVE_FF80202210317W0A
		if(nvram_match_int(trnspro, TRNS_PROTO_HUAWEI_IOTDA))
		{
			ej_show_device_id(wp);
		}
#endif
#ifdef HAVE_FF3620220217P3WK
		if(nvram_match_int(trnspro, TRNS_PROTO_CY))
		{
			ej_show_mult_topic_settings(wp);
		}
#endif
		if(!nvram_match_int(trnspro, TRNS_PROTO_XASN) 
#ifdef HAVE_MQTT_ONENET
            && !nvram_match_int(trnspro, TRNS_PROTO_ONENET) 
            && !nvram_match_int(trnspro, TRNS_PROTO_ONENET_IOT) 
            && !nvram_match_int(trnspro, TRNS_PROTO_ONENET_STUDIO) 
#endif
#ifdef HAVE_FF8520200404P0LL_2
            && !nvram_match_int(trnspro, TRNS_PROTO_SANYUN)
#endif
#ifdef HAVE_FF2220220408RFBP
			&& !nvram_match_int(trnspro, TRNS_PROTO_TXY)
#endif
            )
		{
#ifdef HAVE_HUAWEI_IOTDA
	#ifndef HAVE_FF80202210317W0A
			if(nvram_match_int(trnspro, TRNS_PROTO_HUAWEI_IOTDA))
			{
				char serviceid[48]="";
				sprintf(serviceid, "serviceid%s", nvram_safe_get("datasvrchn"));
				websWrite(wp, "<div class= \"setting\" id=\"id_serviceid\">");
				websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(bmenu.services)</script> ID</div>");
				websWrite(wp, "<input name=\"serviceid\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(serviceid));
				websWrite(wp, "</div>");
			}
	#endif
#endif
#ifdef HAVE_FF0420211209DXGL
			show_FF0420211209DXGL(wp);
#endif

#ifdef HAVE_FF722022052403YI
			show_FF722022052403YI(wp);
#endif
#ifdef HAVE_FF9020230208426O
			ej_show_accessKeyId(wp);
#else
			ej_show_clientid(wp);
#endif
#ifdef HAVE_FF62531000190319_MQTT
			if(nvram_match_int(trnspro, TRNS_PROTO_PANDA_MQTT))
			{
				ej_show_accessKeyId(wp);
			}
#endif
#ifdef HAVE_FF8520230417O8CI
			if(nvram_match_int(trnspro, TRNS_PROTO_YSD_MQTT))
			{
				ej_show_deviceId(wp);
			}
#endif
#ifdef HAVE_FF6252100019923C_THINGSBOARD
			if(nvram_match_int(trnspro, TRNS_PROTO_MQTT_FF))
			{
				ej_show_json_report_type(wp);
			}
#endif
#if defined(HAVE_FF8820220827WNJJ) || defined(HAVE_FF8920211022V0OX)
			if(nvram_match_int(trnspro, TRNS_PROTO_MQTT_FF))
			{
				ej_show_device_status_en(wp);
			}
#endif
#ifdef HAVE_FF2220221008RFAZ
            if(nvram_match_int(trnspro, TRNS_PROTO_MQTT_TRNS)){
            }
#endif

		}

#ifdef HAVE_FF4020220713DNWO
		if(nvram_match_int(trnspro, TRNS_PROTO_CUSTOM_MQTT))
		{
			ej_show_alledit(wp);
		}
#endif
#ifdef HAVE_FF62535000239393_ROUERT
		if(nvram_match_int(trnspro, TRNS_PROTO_YD_MQTT))
		{
			ej_show_device_model_id(wp);
		}
#endif
#ifdef HAVE_FF9920221027C2KV
		if(nvram_match_int(trnspro, TRNS_PROTO_FZSW ))
		{
			ej_show_dataNum(wp);
		}
#endif


#ifdef HAVE_FF62535000239393
        if(nvram_match_int(trnspro, TRNS_PROTO_MQTT_FF))
        {
            ej_show_industryid(wp);
        }
#endif
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_FF2220220408RFBP) || defined(HAVE_FF62532000562275_JETLINK)
		if(nvram_match_int(trnspro, TRNS_PROTO_ALI_YUN)
			#ifdef HAVE_FF2220220408RFBP
			|| nvram_match_int(trnspro, TRNS_PROTO_TXY)
			#endif
			#ifdef HAVE_FF62532000562275_JETLINK
			|| nvram_match_int(trnspro, TRNS_PROTO_JETLINKS)
			#endif
			)
		{
			ej_show_ali_trnsproto_cfg(wp);
		}
#endif
#ifdef HAVE_MQTT_DAZK
		if(nvram_match_int(trnspro, TRNS_PROTO_DAZK))
		{
			ej_show_content(wp);
		}
#endif
#ifdef HAVE_FF8520200404P0LL_2
		if(nvram_match_int(trnspro, TRNS_PROTO_SANYUN))
		{
			show_sanyun_params(wp);
		}
#endif
#ifdef HAVE_FF625310015053EB
		if(nvram_match_int(trnspro, TRNS_PROTO_CTWING))
		{
			char flow_limit_onoff[64]="";
            char flow_type[64]="";
			char flow_limit_threshold[64]="";
			char weak_signal_threshold[64]="";
			char cpu_utilization_threshold[64]="";
			char cpu_temperature_threshold[64]="";
			char mem_utilization_threshold[64]="";
			char mqtt_transfer_itv[64]="";
			char mqtt_data_itv[64]="";
			char mqtt_info_itv[64]="";
			sprintf(flow_limit_onoff, "flow_limit_onoff%s", nvram_safe_get("datasvrchn"));
            sprintf(flow_type, "flow_type%s", nvram_safe_get("datasvrchn"));
			sprintf(flow_limit_threshold, "flow_limit_threshold%s", nvram_safe_get("datasvrchn"));
			sprintf(weak_signal_threshold, "weak_signal_threshold%s", nvram_safe_get("datasvrchn"));
			sprintf(cpu_utilization_threshold, "cpu_utilization_threshold%s", nvram_safe_get("datasvrchn"));
			sprintf(cpu_temperature_threshold, "cpu_temperature_threshold%s", nvram_safe_get("datasvrchn"));
			sprintf(mem_utilization_threshold, "mem_utilization_threshold%s", nvram_safe_get("datasvrchn"));
			sprintf(mqtt_transfer_itv, "mqtt_transfer_itv%s", nvram_safe_get("datasvrchn"));
			sprintf(mqtt_data_itv, "mqtt_data_itv%s", nvram_safe_get("datasvrchn"));
			sprintf(mqtt_info_itv, "mqtt_info_itv%s", nvram_safe_get("datasvrchn"));

			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.flow_limit_onoff)</script></div>");
			websWrite(wp,
			          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"flow_limit_onoff\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
			          nvram_match(flow_limit_onoff,  "1") ?"checked=\"checked\"" : "");
			websWrite(wp,
			          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"flow_limit_onoff\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
			          nvram_match(flow_limit_onoff,  "0") ?"checked=\"checked\"" : "");
			websWrite(wp,"</div>");

            websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.flow_type)</script></div>");
			websWrite(wp,
			          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"flow_type\" %s><script type=\"text/javascript\">Capture(smtgw.monflow)</script></input>&nbsp;\n",
			          nvram_match(flow_type,  "1") ?"checked=\"checked\"" : "");
			websWrite(wp,
			          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"flow_type\" %s><script type=\"text/javascript\">Capture(smtgw.dayflow)</script></input>\n",
			          nvram_match(flow_type,  "0") ?"checked=\"checked\"" : "");
			websWrite(wp,"</div>");
	
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.flow_limit_threshold)</script></div>");
			websWrite(wp,"<input name=\"flow_limit_threshold\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(flow_limit_threshold));
			websWrite(wp,"</div>");

			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.weak_signal_threshold)</script></div>");
			websWrite(wp,"<input name=\"weak_signal_threshold\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(weak_signal_threshold));
			websWrite(wp,"</div>");
			
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.cpu_utilization_threshold)</script></div>");
			websWrite(wp,"<input name=\"cpu_utilization_threshold\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(cpu_utilization_threshold));
			websWrite(wp,"</div>");

			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.cpu_temperature_threshold)</script></div>");
			websWrite(wp,"<input name=\"cpu_temperature_threshold\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(cpu_temperature_threshold));
			websWrite(wp,"</div>");
			
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.mem_utilization_threshold)</script></div>");
			websWrite(wp,"<input name=\"mem_utilization_threshold\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mem_utilization_threshold));
			websWrite(wp,"</div>");
			
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.transfer_itv)</script></div>");
			websWrite(wp,"<input name=\"mqtt_transfer_itv\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_transfer_itv));
			websWrite(wp,"</div>");

			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.data_itv)</script></div>");
			websWrite(wp,"<input name=\"mqtt_data_itv\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_data_itv));
			websWrite(wp,"</div>");

			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.info_itv)</script></div>");
			websWrite(wp,"<input name=\"mqtt_info_itv\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_info_itv));
			websWrite(wp,"</div>");
		}
#endif
#ifdef HAVE_FF3420220524CD19
        if(nvram_match_int(trnspro, TRNS_PROTO_RUBAN_IOT))
        {
            char reporttype[64]="";
            sprintf(reporttype, "reporttype%s", nvram_safe_get("datasvrchn"));
            websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.reporttype)</script></div>");
			websWrite(wp,"<select name=\"%s\">", "reporttype");
			websWrite(wp,"<script type=\"text/javascript\">");
			websWrite(wp, "document.write(\"<option value=\\\"0\\\"");
			if (nvram_match(reporttype, "0"))
			{
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\" + \"Json data format1\" + \"</option>\");\n");

			websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
			if (nvram_match(reporttype, "1"))
			{
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\" + \"Json data format2\" + \"</option>\");\n");
			websWrite(wp,"</script>");
			websWrite(wp,"</select>");
			websWrite(wp,"</div>");
        }
#endif
#ifdef HAVE_FF6253300015819B_MQTT
		if(nvram_match_int(trnspro, TRNS_PROTO_IOT_MQTT))
		{
			char http_sm4_key[128] = "", http_sm4_iv[128] = "";
			sprintf(http_sm4_key, "http_sm4_key%s", nvram_safe_get("datasvrchn"));
			sprintf(http_sm4_iv, "http_sm4_iv%s", nvram_safe_get("datasvrchn"));
			
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\">SM4 KEY&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
			websWrite(wp,"<input name=\"http_sm4_key\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(http_sm4_key));
			websWrite(wp,"</div>");
	
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\">SM4 IV&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
			websWrite(wp,"<input name=\"http_sm4_iv\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(http_sm4_iv));
			websWrite(wp,"</div>");
		}
#endif
#ifdef HAVE_FF6253300015819B_AES
		if(nvram_match_int(trnspro, TRNS_PROTO_AES_MQTT))
		{
			char enterpriseId[128] = "", aesKey[128] = "", aesIv[128] = "";
			sprintf(enterpriseId, "enterpriseId%s", nvram_safe_get("datasvrchn"));
			sprintf(aesKey, "aesKey%s", nvram_safe_get("datasvrchn"));
			sprintf(aesIv, "aesIv%s", nvram_safe_get("datasvrchn"));
			
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\">enterpriseId&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
			websWrite(wp,"<input name=\"enterpriseId\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(enterpriseId));
			websWrite(wp,"</div>");
	
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\">aesKey&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
			websWrite(wp,"<input name=\"aesKey\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(aesKey));
			websWrite(wp,"</div>");

			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\">aesIv&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
			websWrite(wp,"<input name=\"aesIv\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(aesIv));
			websWrite(wp,"</div>");
		}
#endif

		if(!nvram_match_int(trnspro, TRNS_PROTO_MQTT_TRNS)
#ifdef HAVE_FF62533000233ACD
            && !nvram_match_int(trnspro, TRNS_PROTO_YUNKE_HAIRONG)
#endif
            ) 
        {
#ifdef HAVE_SMTGW_V26
			show_data_report_enable(wp);
#endif
			#ifdef HAVE_FF3920230828PADJ
			char mqtt_numtime[48]="";
			char send_data_time[24]="";
			sprintf(mqtt_numtime, "mqtt_numtime%s", nvram_safe_get("datasvrchn"));
			sprintf(send_data_time, "send_data_time%s", nvram_safe_get("datasvrchn"));
			websWrite(wp,"<div class=\"setting\">");
    			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.send_data_time)</script></div>");
    			websWrite(wp,
    	                          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"send_data_time\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
    	                           nvram_match(send_data_time,  "1") ?"checked=\"checked\"" : "");
    	              websWrite(wp,
    	                          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"send_data_time\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
    	                           nvram_match(send_data_time,  "0") ?"checked=\"checked\"" : "");
    			websWrite(wp,"</div>");

			websWrite(wp,"<div id=\"id_mqtt_time\">");
			if(nvram_match(send_data_time,"0")){
				websWrite(wp, "<div class= \"setting\">");
				websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.send_times)</script></div>");
			//	websWrite(wp, "<div class = \"label\">Num of times</div>");
				websWrite(wp, "<input name=\"mqtt_numtime\" size=\"10\" maxlength=\"16\" value=\"%s\"/>",nvram_safe_get(mqtt_numtime));
				websWrite(wp, "</div>");
			}
			
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
			websWrite(wp,"<input name=\"mqtt_keepalive\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_keepalive));
			websWrite(wp,"</div>");
			websWrite(wp,"</div>");
#endif
			websWrite(wp,"<div id=\"id_mqtt_rpt\">");
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
			websWrite(wp,"<input name=\"mqtt_keepalive\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_keepalive));
			websWrite(wp,"</div>");
#if defined(HAVE_FF7980000009287F) || defined(HAVE_FF3420220524CD19)
            if(nvram_match_int(trnspro, TRNS_PROTO_ITALY_MQTT) || nvram_match_int(trnspro, TRNS_PROTO_RUBAN_IOT) || nvram_match_int(trnspro, TRNS_PROTO_FF_MQTT_NEW))
            {
                char mqtt_heatbeattime[64]="";
                sprintf(mqtt_heatbeattime, "mqtt_heatbeattime%s", nvram_safe_get("datasvrchn"));
                websWrite(wp,"<div class=\"setting\">");
    			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.heatbeattime)</script></div>");
    			websWrite(wp,"<input name=\"mqtt_heatbeattime\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_heatbeattime));
    			websWrite(wp,"</div>");
		  show_ftpsvr_config(wp);
            }
#endif
#ifdef HAVE_FF91202111305171
			show_batch_report_cfg(wp);
#else
#ifdef HAVE_FF7980000009287F
            if(!nvram_match_int(trnspro, TRNS_PROTO_ITALY_MQTT))
#endif
            {
    			websWrite(wp,"<div class=\"setting\">");
    			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.reportcount)</script></div>");
    			websWrite(wp,"<input name=\"maxnode\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(maxnode));
    			websWrite(wp,"</div>");
			websWrite(wp,"</div>");
            }
#endif
#ifdef HAVE_FF7980000009287F
            if(!nvram_match_int(trnspro, TRNS_PROTO_ITALY_MQTT))
#endif
            {
    		#if 0
		#else
				#ifndef HAVE_FF3720200421ESEJ
			websWrite(wp,"<div class=\"setting\">");
    			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datachange)</script></div>");
    			websWrite(wp,
    	                          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
    	                           nvram_match(datachange,  "1") ?"checked=\"checked\"" : "");
    	              websWrite(wp,
    	                          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
    	                           nvram_match(datachange,  "0") ?"checked=\"checked\"" : "");
    			websWrite(wp,"</div>");
				#endif
		#endif
				#ifndef HAVE_FF3720200421ESEJ
    			ej_show_mutchange(wp, argc, argv);
				#endif
				
    			websWrite(wp,"<div class=\"setting\">");
    			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datastore)</script></div>");
    			websWrite(wp,
    	                          "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
    	                           nvram_match(datastore,  "1") ?"checked=\"checked\"" : "");
    	              websWrite(wp,
    	                          "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
    	                           nvram_match(datastore,  "0") ?"checked=\"checked\"" : "");
    			websWrite(wp,"</div>");
    			show_datastore(wp);
            }
		}
		if(nvram_match_int(trnspro, TRNS_PROTO_GENYUN)) 
        {
			ej_show_slidcode(wp, argc, argv);
		}
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
		if(nvram_match_int(trnspro,TRNS_IOT_PLATFORM_ACCESS_PROTOCOL)) {
			show_iot_platform_config(wp);
		}
#endif
		
		if(!nvram_match_int(trnspro, TRNS_PROTO_YYXT) && !nvram_match_int(trnspro, TRNS_PROTO_YUNKE_HAIRONG))
		{
			show_mqtt_ssl(wp);
			ej_show_iec104_settings(wp);
		}
#ifdef HAVE_FF1020240627YSZ3
		if(nvram_match_int(trnspro, TRNS_PROTO_MQTT_TRNS))
		{
			char heartbeat_interval[64] = "";
			sprintf(heartbeat_interval, "heartbeat_interval%s", nvram_safe_get("datasvrchn")); 
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.heartbeat_interval)</script></div>");
			websWrite(wp, "<input name=\"heartbeat_interval\" size=\"6\" maxlength=\"24\" value=\"%s\"/>",nvram_safe_get(heartbeat_interval));
			websWrite(wp,"</div>");
		}
#endif
	}
    #ifdef HAVE_ONENET_HY
	else if(nvram_match_int(trnspro,TRNS_PROTO_ONENET_HY))
	{
		char PRO_ID[64]="";
		char PRO_KEY[64]="";
		char mqtt_keepalive[64]="";
		char datachange[24]="";
		char imsi_funcid[64]="";
		char imei_funcid[64]="";
		char lac_funcid[9]="";
		char cid_funcid[9]="";
		char solfver_funcid[9]="";

		sprintf(PRO_ID, "PRO_ID%s", nvram_safe_get("datasvrchn"));
		sprintf(PRO_KEY, "PRO_KEY%s", nvram_safe_get("datasvrchn"));
		sprintf(mqtt_keepalive, "mqtt_keepalive%s", nvram_safe_get("datasvrchn"));
		sprintf(datachange, "datachange%s", nvram_safe_get("datasvrchn"));
		sprintf(imsi_funcid, "imsi_funcid%s", nvram_safe_get("datasvrchn"));
		sprintf(imei_funcid, "imei_funcid%s", nvram_safe_get("datasvrchn"));
		sprintf(lac_funcid, "lac_funcid%s", nvram_safe_get("datasvrchn"));
		sprintf(cid_funcid, "cid_funcid%s", nvram_safe_get("datasvrchn"));
		sprintf(solfver_funcid, "solfver_funcid%s", nvram_safe_get("datasvrchn"));

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">Product ID</div>");
		websWrite(wp,"<input name=\"PRO_ID\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(PRO_ID));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">Product KEY</div>");
		websWrite(wp,"<input name=\"PRO_KEY\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(PRO_KEY));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
		websWrite(wp,"<input name=\"mqtt_keepalive\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_keepalive));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datachange)</script></div>");
		websWrite(wp,"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		          nvram_match(datachange,  "1") ?"checked=\"checked\"" : "");
		websWrite(wp,"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		          nvram_match(datachange,  "0") ?"checked=\"checked\"" : "");
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">IMSI FuncId</div>");
		websWrite(wp,"<input name=\"imsi_funcid\" value=\"%s\" size=\"8\" maxlength=\"64\"  />",nvram_safe_get(imsi_funcid));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">IMEI FuncId</div>");
		websWrite(wp,"<input name=\"imei_funcid\" value=\"%s\" size=\"8\" maxlength=\"64\"  />",nvram_safe_get(imei_funcid));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">LAC FuncId</div>");
		websWrite(wp,"<input name=\"lac_funcid\" value=\"%s\" size=\"8\" maxlength=\"9\"  />",nvram_safe_get(lac_funcid));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">CID FuncId</div>");
		websWrite(wp,"<input name=\"cid_funcid\" value=\"%s\" size=\"8\" maxlength=\"9\"  />",nvram_safe_get(cid_funcid));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">Solfware Version FuncId</div>");
		websWrite(wp,"<input name=\"solfver_funcid\" value=\"%s\" size=\"8\" maxlength=\"9\"  />",nvram_safe_get(solfver_funcid));
		websWrite(wp,"</div>");
	}
#endif
	else if(nvram_match_int(trnspro, TRNS_PROTO_PORT)||nvram_match_int(trnspro, TRNS_PROTO_DCTCP)||nvram_match_int(trnspro, TRNS_PROTO_CUSTOM)
		||nvram_match_int(trnspro, TRNS_PROTO_DCUDP)
#ifdef HAVE_FF5920210715SR9K_ROUERT
		||nvram_match_int(trnspro, TRNS_PROTO_PUREUDP)||nvram_match_int(trnspro, TRNS_PROTO_PURETCP)
#endif
#ifdef HAVE_FF62511000835C60
		||nvram_match_int(trnspro, TRNS_PROTO_COM)
#endif
	)
	{
#ifdef HAVE_FF62511000835C60
		if(nvram_match_int(trnspro, TRNS_PROTO_COM))
		{
			FF62511000835C60_show_com_param(wp);
		}
		else
		{
#endif
			//tcp_dtu, dctcp, custom
			show_remote_address(wp);
#ifdef HAVE_FF62511000835C60
		}
#endif
		if(nvram_match_int(trnspro, TRNS_PROTO_CUSTOM) 
#ifdef HAVE_FF62511000835C60			
			|| nvram_match_int(trnspro, TRNS_PROTO_COM)
#endif
		)
		{
			#ifdef HAVE_FF62511000835C60
			show_base_collect_mession( wp);
            #else
            show_rgst_hrt( wp);
            #endif
		}
#ifdef HAVE_FF5920210715SR9K_ROUERT
		else if(nvram_match_int(trnspro, TRNS_PROTO_PUREUDP)||nvram_match_int(trnspro, TRNS_PROTO_PURETCP))
		{
		//nothing
		}
#endif
        else
        {
			char dtudeviceid[64]="";
			char device_number[64]="";
			sprintf(dtudeviceid, "dtudeviceid%s", nvram_safe_get("datasvrchn"));
			sprintf(device_number, "device_number%s", nvram_safe_get("datasvrchn"));
			
			websWrite(wp, "<div id=\"id_port\">");
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.devid)</script></div>");
			websWrite(wp,"<input name=\"dtudeviceid\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(dtudeviceid));
			websWrite(wp,"</div>");
            
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.device_number)</script></div>");
			websWrite(wp,"<input name=\"device_number\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(device_number));
			websWrite(wp,"</div>");
			websWrite(wp,"</div>");
			
			#ifdef HAVE_FF2020231017D4A6
			char regst_intv[64]="";
			sprintf(regst_intv, "regst_intv%s", nvram_safe_get("datasvrchn"));
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.regst_intv)</script></div>");
			websWrite(wp,"<input name=\"regst_intv\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(regst_intv));
			websWrite(wp,"</div>");
			websWrite(wp,"</div>");
			#endif
		}
#ifdef HAVE_FF36202002147XF9
 		show_trns_report_intv(wp);
#endif
#ifdef HAVE_FF2120210707MPFH
		show_FF2120210707MPFH_ioctrl(wp);
#endif
	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_ALI_YUN))
	{
        #ifndef HAVE_ALI_IOT_MDBS_NEW
		//ali cloud
		ej_show_ali_trnsproto_cfg(wp);
        #endif
	}
#ifdef HAVE_FF6253300011388E
	else if(nvram_match_int(trnspro, TRNS_PROTO_UNILINK))
	{
		//unilink cloud
		ej_show_unilink_trnsproto_cfg(wp);
	}
#endif
#ifdef HAVE_YFGW
	else if(nvram_match_int(trnspro, TRNS_PROTO_YFGW))
	{
		//yfgw cloud
		ej_show_yfgw_trnsproto_cfg(wp);
	}
#endif
#ifdef HAVE_FF70202304116500
	else if(nvram_match_int(trnspro, TRNS_PROTO_VITO))
        {
                //vito cloud
                ej_show_vito_trnsproto_cfg(wp);
        }
#endif
	else if(nvram_match_int(trnspro, TRNS_PROTO_MQTT_PUAOYUN))
	{
		ej_show_puaoyun_trnsproto_cfg(wp);
	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_MQTT_GIZWITS))
	{
		//gizwits
		//show_remote_address(wp);
		char gizwitskey[64]="";
		sprintf(gizwitskey, "gizwitskey%s", nvram_safe_get("datasvrchn"));
		websWrite(wp, "<div id=\"id_gizwitskey\">");
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.prodkey)</script></div>");
		websWrite(wp,"<input name=\"gizwitskey\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(gizwitskey));
		websWrite(wp,"</div>");
	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_AZURE))
	{
		//Azure
		//show_remote_address(wp);
		char azure_connect_string[64]="";
		sprintf(azure_connect_string, "azure_connect_string%s", nvram_safe_get("datasvrchn"));

		websWrite(wp, "<div id=\"id_azure_ctrl\">");
		websWrite(wp, "<div class=\"setting\" id=\"id_connectStr\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(cloud_app.connectStr)</script></div>");
		websWrite(wp,"<textarea rows=\"4\" cols=\"50\" name=\"azure_connect_string\" maxlength=\"200\">%s</textarea>", nvram_safe_get(azure_connect_string));
		websWrite(wp,"</div>");
		websWrite(wp,"</div>");
	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_TCPCLI) || nvram_match_int(trnspro, TRNS_PROTO_MRTU_MTCP)
		||nvram_match_int(trnspro, TRNS_PROTO_DLT645_MDBS_TCP)||nvram_match_int(trnspro, TRNS_PROTO_MDBS_TCP)
		#ifdef HAVE_FF1120221107APSU
        || nvram_match_int(trnspro,TRNS_PROTO_TCP_RZHCIOT)
        #endif
    )
	{


        #ifdef HAVE_FF1120221107APSU
        show_mdbs_rtu2tcp_connect_type(wp);
		show_remote_address(wp);
        if(!nvram_match_int(trnspro, TRNS_PROTO_TCP_RZHCIOT)){
            show_listen_port(wp);
		    show_modbus_addr(wp);
        }
        #else
        show_mdbs_rtu2tcp_connect_type(wp);
		show_remote_address(wp);
		show_listen_port(wp);
        show_modbus_addr(wp);
        #endif
#ifdef HAVE_FF_CLOUD
		show_rgst_hrt(wp);
#endif
#ifdef HAVE_FF1120221107APSU
        if(nvram_match_int(trnspro, TRNS_PROTO_TCP_RZHCIOT)){
            show_up_cycle(wp);
        }
#endif

#ifdef HAVE_FF62561000176FAB
		if(nvram_match_int(trnspro, TRNS_PROTO_DLT645_MDBS_TCP))
		{
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script>&nbsp;</div>");
			websWrite(wp,"<input name=\"report_intv\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get("report_intv"));
			websWrite(wp,"</div>");
		}
#endif

		if(nvram_match_int(trnspro, TRNS_PROTO_MDBS_TCP)||nvram_match_int(trnspro, TRNS_PROTO_DLT645_MDBS_TCP))
		{
			char wkmode[32]="";
			sprintf(wkmode, "wkmode%s", nvram_safe_get("datasvrchn"));
			
			if (nvram_match(wkmode, "1")) {
				show_custom_pkg(wp);
				show_rgst_hrt(wp);
			}
            //#ifndef HAVE_ZM100
			ej_show_iec104_settings(wp);
			//#endif
		}

		#ifdef HAVE_FF33202403282IOD
		if(nvram_match_int(trnspro, TRNS_PROTO_MDBS_TCP)){
			char flt32_order_modbus_tcp_up[64]="";
	            	sprintf(flt32_order_modbus_tcp_up, "flt32_order_modbus_tcp_up%s", nvram_safe_get("datasvrchn"));
			APP_TRACE("[%s] [%s] [%d]  flt32_order_modbus_tcp_up=%d  %s",__FILE__,__func__,__LINE__,atoi(nvram_safe_get(flt32_order_modbus_tcp_up)),nvram_safe_get(flt32_order_modbus_tcp_up));
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class = \"label\">FLoat 32</div>");
			websWrite(wp,"<select name=\"flt32_order_modbus_tcp_up\">");
			websWrite(wp,"<script type=\"text/javascript\">\n");
			websWrite(wp,"//<![CDATA[\n");
			websWrite(wp, "document.write(\"<option value=\\\"0\\\"");
			if (nvram_match(flt32_order_modbus_tcp_up, "0"))
			{
			websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\" + \"ABCD\" + \"</option>\");\n");
				
			websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
			if (nvram_match(flt32_order_modbus_tcp_up, "1"))
			{
			websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\" + \"DCBA\" + \"</option>\");\n");

			websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
			if (nvram_match(flt32_order_modbus_tcp_up, "2"))
			{
			websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\" + \"CDAB\" + \"</option>\");\n");

			websWrite(wp, "document.write(\"<option value=\\\"3\\\"");
			if (nvram_match(flt32_order_modbus_tcp_up, "3"))
			{
			websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\" + \"BADC\" + \"</option>\");\n");

			#if 0
			websWrite(wp, "document.write(\"<option value=\\\"4\\\"");
			if (nvram_match(flt32_order_modbus_tcp_up, "4"))
			{
			websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\" + \"close\" + \"</option>\");\n");
			#endif

			websWrite(wp,"//]]>\n");
			websWrite(wp,"</script>");
			websWrite(wp,"</select>");
			websWrite(wp," </div>");
		}
		#endif


	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_OPC_UA))
	{
		//opc ua svr
		char opcport[64]="";
		sprintf(opcport, "opcport%s", nvram_safe_get("datasvrchn"));

		websWrite(wp, "<div id=\"id_opc_ua\">");
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">OPC Listening port</div>");
		websWrite(wp,"<input name=\"opcport\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(opcport));
		websWrite(wp,"</div>");
#ifdef	HAVE_FF31202212028ET4
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">Custom GateWay Name</div>");
		websWrite(wp,"<input name=\"GWName\" value=\"%s\" size=\"40\" maxlength=\"256\"  />",nvram_safe_get("GWName"));
		websWrite(wp, "</div>");
#endif
	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_HJ212))
	{
		//hj212
		show_remote_address(wp);
		ej_show_hj212_settings(wp);
		#ifdef HAVE_FF4020230313O48U
		ej_show_hj212_datastore(wp);
		#endif
	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_IEC101))
	{
		//IEC101
		show_iec101_trnsproto_cfg(wp);
		ej_show_iec104_settings(wp);


	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_IEC104))
	{
		//IEC104
		show_iec104_trnsproto_cfg(wp);
		#ifdef HAVE_FF79200000017A15
                ej_show_time_stamp(wp);
                #endif
		ej_show_iec104_settings(wp);

	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_DNP3))
	{
		//IECDNP3
		show_dnp3_slave(wp);
		ej_show_iec104_settings(wp);


	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_MDBS_RTU))
	{
		//modbus rtu slave
		show_com_param(wp);
        show_modbus_addr(wp);
        //#ifndef HAVE_ZM100
		ej_show_iec104_settings(wp);
        //#endif
	}
#ifdef HAVE_BACNET
	else if(nvram_match_int(trnspro, TRNS_PROTO_BACNET_MSTP))
	{
		//bacnet mstp
		char bac_devid[64]="";
		sprintf(bac_devid, "bac_devid%s", nvram_safe_get("datasvrchn"));

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">Dev ID</div>");
		websWrite(wp,"<input name=\"bac_devid\" value=\"%s\" size=\"6\" maxlength=\"6\"  />",nvram_safe_get(bac_devid));
		websWrite(wp,"</div>");
		show_com_param(wp);

	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_BACNET_BIP))
	{
		//bacnet bip
		
		s_input_t ipt[]={
			{"Dev ID","bac_devid", 6, 12, nvram_safe_get_val_by_chn, -1},
		};
		s_select_t sl[]={
			{"smtgw.chn","bac_int","0,1","LAN,WAN",-1,NULL,nvram_value_match_bychn},
		};
		smtgw_show_select_widget(wp, &sl[0]);
		smtgw_show_input_widget(wp, &ipt[0]);

		show_listen_port(wp);
		ej_show_iec104_settings(wp);
	}
#endif
	else if(nvram_match_int(trnspro, TRNS_PROTO_HTTP) || nvram_match_int(trnspro, TRNS_PROTO_HTTPS))
	{
		// HTTP
#if defined(HAVE_FF62544000694C6D) || defined(HAVE_FF1220210311EDSU) || defined(HAVE_FF62500000003199_HTTP) || defined(HAVE_FF3720200314Q0LX) || defined(HAVE_FF625110011401C5_HTTP) \
	|| defined(HAVE_FF3720200421ESEJ) || defined(HAVE_FF70202304116500) || defined(HAVE_FF625310015053EB) || defined(HAVE_FF6253300015819B_HTTP)|| defined(HAVE_FF59202101221IBC)
		char http_report_cycle[64] = "";
		char ip[48]="";
		sprintf(http_report_cycle, "http_report_cycle%s", nvram_safe_get("datasvrchn"));
#ifdef HAVE_FF3720200314Q0LX
        char http_heart_cycle[64] = "";
		sprintf(http_heart_cycle, "http_heart_cycle%s", nvram_safe_get("datasvrchn"));
#endif
		char port[24]="";
		sprintf(ip, "ser_remoteip%s", nvram_safe_get("datasvrchn"));
		sprintf(port, "ser_remoteport%s", nvram_safe_get("datasvrchn"));

		websWrite(wp, "<div id=\"id_remote_client\">");
        websWrite(wp,"<div class=\"setting\">");
        websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.server_addr)</script>&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
        websWrite(wp,"<input name=\"ser_remoteip\" value=\"%s\" size=\"30\" maxlength=\"84\"  />",nvram_safe_get(ip));
        websWrite(wp,"</div>");
#if defined(HAVE_FF62500000003199_HTTP) || defined(HAVE_FF625110011401C5_HTTP)|| defined(HAVE_FF3720200421ESEJ) || defined(HAVE_FF70202304116500) || defined(HAVE_FF6253300015819B_HTTP)
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.server_port)</script>&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<input name=\"ser_remoteport\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get(port));
		websWrite(wp,"</div>");
#endif
#ifdef HAVE_FF6253300015819B_HTTP
		char http_appId[128] = "", http_appSecret[128] = "", http_sm4_key[128] = "", http_sm4_iv[128] = "";
		sprintf(http_appId, "http_appId%s", nvram_safe_get("datasvrchn"));
		sprintf(http_appSecret, "http_appSecret%s", nvram_safe_get("datasvrchn"));
		sprintf(http_sm4_key, "http_sm4_key%s", nvram_safe_get("datasvrchn"));
		sprintf(http_sm4_iv, "http_sm4_iv%s", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<div class=\"setting\">");
        websWrite(wp,"<div class=\"label\">appId&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
        websWrite(wp,"<input name=\"http_appId\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(http_appId));
        websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
        websWrite(wp,"<div class=\"label\">appSecret&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
        websWrite(wp,"<input name=\"http_appSecret\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(http_appSecret));
        websWrite(wp,"</div>");
		
		websWrite(wp,"<div class=\"setting\">");
        websWrite(wp,"<div class=\"label\">SM4 KEY&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
        websWrite(wp,"<input name=\"http_sm4_key\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(http_sm4_key));
        websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
        websWrite(wp,"<div class=\"label\">SM4 IV&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
        websWrite(wp,"<input name=\"http_sm4_iv\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(http_sm4_iv));
        websWrite(wp,"</div>");
#endif
#if defined(HAVE_FF625110011401C5_HTTP)
        char http_api[64] = "", http_method[64] = "";
        sprintf(http_api, "http_api%s", nvram_safe_get("datasvrchn"));
        sprintf(http_method, "http_method%s", nvram_safe_get("datasvrchn"));
        websWrite(wp,"<div class=\"setting\">");
        websWrite(wp,"<div class=\"label\">API&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
        websWrite(wp,"<input name=\"http_api\" value=\"%s\" size=\"30\" maxlength=\"84\"  />",nvram_safe_get(http_api));
        websWrite(wp,"</div>");

        websWrite(wp, "<div class=\"setting\">");
    	websWrite(wp, "<div class=\"label\">Method</div>");
    	websWrite(wp, "<select name=\"%s\">", "http_method");
    	websWrite(wp, "<script type=\"text/javascript\">");

    	websWrite(wp, "document.write(\"<option value=\\\"0\\\"");
    	if (nvram_match(http_method, "0"))
    	{
    		websWrite(wp, " selected=\\\"selected\\\"");
    	}
    	websWrite(wp, ">\" + \"POST\" + \"</option>\");\n");

    	websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
    	if (nvram_match(http_method, "1"))
    	{
    		websWrite(wp, " selected=\\\"selected\\\"");
    	}
    	websWrite(wp, ">\" + \"GET\" + \"</option>\");\n");

    	websWrite(wp,"</script>");
    	websWrite(wp,"</select>");
    	websWrite(wp,"</div>");
#endif
#if defined(HAVE_FF772000000629B4)
	show_http_dev_id_info(wp);
#endif
#ifdef HAVE_FF70202304116500
		uint8_t orgId[128] = "", boxID[128] = "";
        sprintf(orgId, "orgId%s", nvram_safe_get("datasvrchn"));
        sprintf(boxID, "boxID%s", nvram_safe_get("datasvrchn"));
        websWrite(wp,"<div class=\"setting\">");
        websWrite(wp,"<div class=\"label\">orgId&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
        websWrite(wp,"<input name=\"orgId\" value=\"%s\" size=\"30\" maxlength=\"84\"  />",nvram_safe_get(orgId));
        websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
        websWrite(wp,"<div class=\"label\">boxID&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
        websWrite(wp,"<input name=\"boxID\" value=\"%s\" size=\"30\" maxlength=\"84\"  />",nvram_safe_get(boxID));
        websWrite(wp,"</div>");
#endif
#if defined(HAVE_FF8720221208N4WX)
		show_http_parameter_info(wp);
#endif
		websWrite(wp,"</div>");
#ifdef HAVE_FF3720200314Q0LX
        websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.heatbeattime)</script></div>");
		websWrite(wp,"<input name=\"http_heart_cycle\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(http_heart_cycle));
		websWrite(wp,"</div>");
#endif
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
		websWrite(wp,"<input name=\"http_report_cycle\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_default_get(http_report_cycle, "60"));
		websWrite(wp,"</div>");
#if defined(HAVE_FF3720200421ESEJ) || defined(HAVE_FF59202101221IBC)
		char datastore[24]="";
		sprintf(datastore, "datastore%s", nvram_safe_get("datasvrchn"));

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datastore)</script></div>");
		websWrite(wp,
			"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
				nvram_match(datastore,  "1") ?"checked=\"checked\"" : "");
		websWrite(wp,
			"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
				nvram_match(datastore,  "0") ?"checked=\"checked\"" : "");
		websWrite(wp,"</div>");

		show_datastore(wp);
#endif
		
#if defined(HAVE_FF3720200314Q0LX_WX)||defined(HAVE_FF2820220530I7RW)
        ej_show_http_token(wp);
#endif
#endif

#ifdef HAVE_FF2820220530I7RW
		show_mqtt_ssl(wp);
#endif

#ifdef HAVE_FF1220210311EDSU
		char eqpId[128] = "";
		sprintf(eqpId, "eqpId%s", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.eqpId)</script>&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<input name=\"eqpId\" value=\"%s\" size=\"30\" maxlength=\"128\"  />",nvram_safe_get(eqpId));
		websWrite(wp,"</div>");


		char datastore[64] = "";
		sprintf(datastore, "datastore%s", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datastore);</script>&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<input class=\"spaceradio\" type=\"radio\" value=\"1\" name=\"datastore\""); 
		if (nvram_match(datastore, "1")) 
		{
			websWrite(wp, " checked=\\\"checked\\\"");
		}
		websWrite(wp,"onclick=\"datastore_enable_v25(document.centercfg.datastore, true)\" /><script type=\"text/javascript\">Capture(share.enable)</script>&nbsp;\n");

		websWrite(wp,"<input class=\"spaceradio\" type=\"radio\" value=\"0\" name=\"datastore\""); 
		if (nvram_match(datastore, "0")) 
		{
			websWrite(wp, " checked=\\\"checked\\\"");
		}
		websWrite(wp,"onclick=\"datastore_enable_v25(document.centercfg.datastore, false)\" /><script type=\"text/javascript\">Capture(share.disable)</script>&nbsp;\n");
		
		websWrite(wp,"</div>");

		char store_mode[64] = "";
		sprintf(store_mode, "store_mode%s", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<div id=\"id_data_store\">");
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class = \"label\">Mode</div>");
		websWrite(wp,"<select name=\"store_mode\" onchange=\"show_store_size_v25(this, %s)\">", nvram_safe_get(store_mode));
		websWrite(wp,"<script type=\"text/javascript\">");

		websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
		if (nvram_match(store_mode, "1")) 
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"None\" + \"</option>\");\n");
		
		websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
		if (nvram_match(store_mode, "2")) 
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"TF_card\" + \"</option>\");\n");

		websWrite(wp, "document.write(\"<option value=\\\"3\\\"");
		if (nvram_match(store_mode, "3")) 
		{
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"None + TF_card\" + \"</option>\");\n");					  
		websWrite(wp,"</script>");
		websWrite(wp,"</select>");
		websWrite(wp,"</div>");

		char store_size[48]="";
		sprintf(store_size, "store_size%s", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<div id=\"id_store_size\">");
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.store_size)</script>&nbsp;%s</div>", "(1 - 100)");
		websWrite(wp,"<input name=\"store_size\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(store_size));
		websWrite(wp,"</div>");
		websWrite(wp,"</div>");

		websWrite(wp,"<div id=\"id_clear_store\">");
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<input class=\"button\" type=\"button\" value=\"One Click Clear\" onclick=\"oneclickclear_submit(this.form);\" />");
		websWrite(wp,"</div>");
		
		websWrite(wp,"</div>");
#endif
	}
	else if(nvram_match_int(trnspro, TRNS_PROTO_TCPSVR)) 
	{
		show_listen_port(wp);
#ifdef HAVE_FF62511000835C60
		show_base_collect_mession( wp);
#endif
	}
	#ifdef HAVE_FF62536000162198
	else if(nvram_matchi(trnspro,TRNS_PROTO_ZHENG_BANG)){		
		show_remote_address(wp);
		char mqtt_username[64]="";
		char mqtt_pswd[64]="";
		char mqtt_keepalive[64]="";
		char maxnode[24]="";
		char datachange[24]="";
		char datastore[24]="";
		char store_mode[24]="";
		char clear_data[24]="";
		char box_name[256]="";
		char hrt[256]="", hrt_hex[8]="";
		
		sprintf(mqtt_username, "mqtt_username%s", nvram_safe_get("datasvrchn"));
		sprintf(mqtt_pswd, "mqtt_pswd%s", nvram_safe_get("datasvrchn"));
		sprintf(mqtt_keepalive, "mqtt_keepalive%s", nvram_safe_get("datasvrchn"));
		sprintf(maxnode, "maxnode%s", nvram_safe_get("datasvrchn"));
		sprintf(datachange, "datachange%s", nvram_safe_get("datasvrchn"));
		sprintf(datastore, "datastore%s", nvram_safe_get("datasvrchn"));
		sprintf(store_mode, "store_mode%s", nvram_safe_get("datasvrchn"));
		sprintf(clear_data, "clear_data%s", nvram_safe_get("datasvrchn"));
		sprintf(box_name, "boxname%s", nvram_safe_get("datasvrchn"));
		sprintf(hrt, "hrt%s", nvram_safe_get("datasvrchn"));
		sprintf(hrt_hex, "hrt_hex%s", nvram_safe_get("datasvrchn"));
		
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.mqttuser)</script></div>");
		websWrite(wp,"<input name=\"mqtt_username\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_username));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.pswd)</script></div>");
		websWrite(wp,"<input name=\"mqtt_pswd\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_pswd));
		websWrite(wp,"</div>");

		ej_show_mqtt_topic(wp);
		ej_show_clientid(wp);

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.boxname)</script></div>");
		websWrite(wp,"<input name=\"boxname\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(box_name));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
		websWrite(wp,"<input name=\"mqtt_keepalive\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_keepalive));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.reportcount)</script></div>");
		websWrite(wp,"<input name=\"maxnode\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(maxnode));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\">ASCII/HEX</div>");
		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"1\" name=\"hrt_hex\" %s /><script type=\"text/javascript\">Capture(share.enable)</script>&nbsp;\n", nvram_match(hrt_hex, "1") ? "checked=\"checked\"" : "");
		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"0\" name=\"hrt_hex\" %s /><script type=\"text/javascript\">Capture(share.disable)</script>\n", nvram_match(hrt_hex, "0") ? "checked=\"checked\"" : "");
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.hrt)</script></div>");
		websWrite(wp,"<input name=\"hrt\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(hrt));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datachange)</script></div>");
		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                           nvram_match(datachange,  "1") ?"checked=\"checked\"" : "");
   		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                           nvram_match(datachange,  "0") ?"checked=\"checked\"" : "");
		websWrite(wp,"</div>");

		ej_show_mutchange(wp, argc, argv);

		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datastore)</script></div>");
		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                           nvram_match(datastore,  "1") ?"checked=\"checked\"" : "");
    	websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                           nvram_match(datastore,  "0") ?"checked=\"checked\"" : "");
		websWrite(wp, "</div>");
	
		show_datastore(wp);
		show_mqtt_ssl(wp);
		ej_show_iec104_settings(wp);
	}
	#endif
#ifdef HAVE_FF62543000115AD4
	else if(nvram_match_int(trnspro, TRNS_PROTO_COM4))
	{
		//modbus rtu slave
		show_com_param(wp);
		

	}
#endif
#ifdef HAVE_ZHENGBANG
	else if(nvram_match_int(trnspro, TRNS_PROTO_ZHENGBANG))
	{
		show_zhengbang_cfg(wp);
	}
#endif
#ifdef HAVE_FF62536000162198_2
	else if(nvram_match_int(trnspro,TRNS_PROTO_ZHENGBANG_YUN))
	{
		show_remote_address(wp);
		char mqtt_username[64]="";
		char mqtt_pswd[64]="";
		char mqtt_keepalive[64]="";
		char maxnode[24]="";
		char datachange[24]="";
		char datastore[24]="";
		char store_mode[24]="";
		char clear_data[24]="";
		char box_name[256]="";
		char clientid[48]="";

		sprintf(mqtt_username, "mqtt_username%s", nvram_safe_get("datasvrchn"));
		sprintf(mqtt_pswd, "mqtt_pswd%s", nvram_safe_get("datasvrchn"));
		sprintf(mqtt_keepalive, "mqtt_keepalive%s", nvram_safe_get("datasvrchn"));
		sprintf(maxnode, "maxnode%s", nvram_safe_get("datasvrchn"));
		sprintf(datachange, "datachange%s", nvram_safe_get("datasvrchn"));
		sprintf(datastore, "datastore%s", nvram_safe_get("datasvrchn"));
		sprintf(store_mode, "store_mode%s", nvram_safe_get("datasvrchn"));
		sprintf(clear_data, "clear_data%s", nvram_safe_get("datasvrchn"));
		sprintf(box_name, "boxname%s", nvram_safe_get("datasvrchn"));
		sprintf(clientid, "clientid%s", nvram_safe_get("datasvrchn"));

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.mqttuser)</script></div>");
		websWrite(wp,"<input name=\"mqtt_username\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_username));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.pswd)</script></div>");
		websWrite(wp,"<input name=\"mqtt_pswd\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_pswd));
		websWrite(wp,"</div>");

		//ej_show_mqtt_topic(wp);
		websWrite(wp, "<div class= \"setting\" id=\"id_clientid\">");
		websWrite(wp, "<div class = \"label\">Clientid</div>");
		websWrite(wp, "<input name=\"clientid\" size=\"40\" maxlength=\"80\" value=\"%s\"/>",nvram_safe_get(clientid));
		websWrite(wp, "</div>");


		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.boxname)</script></div>");
		websWrite(wp,"<input name=\"boxname\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(box_name));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\"v>Capture(smtgw.keepalive)</script></div>");
		websWrite(wp,"<input name=\"mqtt_keepalive\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_keepalive));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.reportcount)</script></div>");
		websWrite(wp,"<input name=\"maxnode\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(maxnode));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datachange)</script></div>");
		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		          nvram_match(datachange,  "1") ?"checked=\"checked\"" : "");
		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datachange\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		          nvram_match(datachange,  "0") ?"checked=\"checked\"" : "");
		websWrite(wp,"</div>");

		ej_show_mutchange(wp, argc, argv);

		websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.datastore)</script></div>");
		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
		          nvram_match(datastore,  "1") ?"checked=\"checked\"" : "");
		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"datastore\" onclick=\"datastore_enable_v25(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
		          nvram_match(datastore,  "0") ?"checked=\"checked\"" : "");
		websWrite(wp, "</div>");

		show_datastore(wp);
		show_mqtt_ssl(wp);
	}
#endif
#ifdef HAVE_RESTFUL
	else if(nvram_match_int(trnspro,TRNS_PROTO_RESTFUL))
	{
		char conscience[128] = "";
		char deviceName[128] = "";
		char curlopt_timeout[64] = "";
		char restful_register_cycle[64] = "";
		char restful_heart_cycle[64] = "";
		char restful_flow_cycle[64] = "";
		char restful_info_cycle[64] = "";

		sprintf(conscience, "conscience%s", nvram_safe_get("datasvrchn"));
		sprintf(deviceName, "device_name%s", nvram_safe_get("datasvrchn"));
		sprintf(curlopt_timeout, "curlopt_timeout%s", nvram_safe_get("datasvrchn"));
		sprintf(restful_register_cycle, "restful_register_cycle%s", nvram_safe_get("datasvrchn"));
		sprintf(restful_heart_cycle, "restful_heart_cycle%s", nvram_safe_get("datasvrchn"));
		sprintf(restful_flow_cycle, "restful_flow_cycle%s", nvram_safe_get("datasvrchn"));
		sprintf(restful_info_cycle, "restful_info_cycle%s", nvram_safe_get("datasvrchn"));

		show_remote_address(wp);
#ifdef HAVE_FF62511000824C6D
		char http_catalogue[128] = "";
		sprintf(http_catalogue, "http_catalogue%s", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.http_catalogue)</script></div>");
		websWrite(wp,"<input name=\"http_catalogue\" value=\"%s\" size=\"30\" maxlength=\"128\"  />",nvram_safe_get(http_catalogue));
		websWrite(wp,"</div>");

		char reporttime[128] = "";
		sprintf(reporttime, "reporttime%s", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.reporttime)</script></div>");
		websWrite(wp,"<input name=\"reporttime\" value=\"%s\" size=\"30\" maxlength=\"128\"  />",nvram_safe_get(reporttime));
		websWrite(wp,"</div>");
#else
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.conscience)</script></div>");
		websWrite(wp,"<input name=\"conscience\" value=\"%s\" size=\"30\" maxlength=\"128\"  />",nvram_safe_get(conscience));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.deviceName)</script></div>");
		websWrite(wp,"<input name=\"device_name\" value=\"%s\" size=\"30\" maxlength=\"128\"  />",nvram_safe_get(deviceName));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.curlopt_timeout)</script></div>");
		websWrite(wp,"<input name=\"curlopt_timeout\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(curlopt_timeout));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.restful_register_cycle)</script></div>");
		websWrite(wp,"<input name=\"restful_register_cycle\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(restful_register_cycle));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.restful_heart_cycle)</script></div>");
		websWrite(wp,"<input name=\"restful_heart_cycle\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(restful_heart_cycle));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.restful_flow_cycle)</script></div>");
		websWrite(wp,"<input name=\"restful_flow_cycle\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(restful_flow_cycle));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.restful_info_cycle)</script></div>");
		websWrite(wp,"<input name=\"restful_info_cycle\" value=\"%s\" size=\"20\" maxlength=\"64\"  />",nvram_safe_get(restful_info_cycle));
		websWrite(wp,"</div>");
#endif
	}
#endif
#if defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
	else if(nvram_match_int(trnspro,TRNS_PROTO_HTTP_SERVER))
	{
		char port[24]="";
		char http_username[64]="";
		char http_pswd[64]="";
		char login_timeout[128] = "";
		
		sprintf(port, "listen_port%s", nvram_safe_get("datasvrchn"));
		sprintf(http_username, "http_user%s", nvram_safe_get("datasvrchn"));
		sprintf(http_pswd, "http_pswd%s", nvram_safe_get("datasvrchn"));
		sprintf(login_timeout, "login_timeout%s", nvram_safe_get("datasvrchn"));
		
		websWrite(wp, "<div id=\"id_remote_server\">");
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.listen_port)</script>&nbsp;%s</div>", nvram_safe_get("datasvrchn"));
		websWrite(wp,"<input name=\"listen_port\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get(port));
		websWrite(wp,"</div>");
#ifndef HAVE_FF625320005038CF		
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.http_mqttuser)</script></div>");
		websWrite(wp,"<input name=\"http_user\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(http_username));
		websWrite(wp,"</div>");

		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.pswd)</script></div>");
		websWrite(wp,"<input name=\"http_pswd\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(http_pswd));
		websWrite(wp,"</div>");
	
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.login_timeout)</script></div>");
		websWrite(wp,"<input name=\"login_timeout\" value=\"%s\" size=\"30\" maxlength=\"128\"  />",nvram_safe_get(login_timeout));
		websWrite(wp,"</div>");
#endif	
		websWrite(wp,"</div>");
	}
#endif
#ifdef HAVE_SW
	else if(nvram_match_int(trnspro,TRNS_PROTO_SL651)) {
		show_sl651(wp);
	}
#endif
#ifdef HAVE_FF625610001202D2_FNR200
       else if(nvram_match_int(trnspro, TRNS_PROTO_ZTE_IP_SOLIDIFIED)){    
               show_remote_address(wp);
               char mqtt_username[64]="";
               char mqtt_pswd[64]="";
               char mqtt_keepalive[64]="";
               char mqtt_groupid[64]="";
               //char mqtt_key[64]="";
               //char mqtt_iv[64]="";
               sprintf(mqtt_username, "mqtt_username%s", nvram_safe_get("datasvrchn"));
               sprintf(mqtt_pswd, "mqtt_pswd%s", nvram_safe_get("datasvrchn"));
               sprintf(mqtt_groupid, "mqtt_groupid%s", nvram_safe_get("datasvrchn"));
               sprintf(mqtt_keepalive, "mqtt_keepalive%s", nvram_safe_get("datasvrchn"));
               //sprintf(mqtt_key, "mqtt_key%s", nvram_safe_get("datasvrchn"));
               //sprintf(mqtt_iv, "mqtt_iv%s", nvram_safe_get("datasvrchn"));
               
               websWrite(wp,"<div class=\"setting\">");
               websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.mqttuser)</script></div>");
               websWrite(wp,"<input name=\"mqtt_username\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_username));
               websWrite(wp,"</div>");

               websWrite(wp,"<div class=\"setting\">");
               websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.pswd)</script></div>");
               websWrite(wp,"<input name=\"mqtt_pswd\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_pswd));
               websWrite(wp,"</div>");

               websWrite(wp,"<div class=\"setting\">");
               websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.groupid)</script></div>");
               websWrite(wp,"<input name=\"mqtt_groupid\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_groupid));
               websWrite(wp,"</div>");
               
               websWrite(wp,"<div class=\"setting\">");
               websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
               websWrite(wp,"<input name=\"mqtt_keepalive\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_keepalive));
               websWrite(wp,"</div>");

               //websWrite(wp,"<div class=\"setting\">");
               //websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.key)</script></div>");
               //websWrite(wp,"<input name=\"mqtt_key\" value=\"%s\" size=\"30\" maxlength=\"30\"  />",nvram_safe_get(mqtt_key));
               //websWrite(wp,"</div>");
               //websWrite(wp,"<div class=\"setting\">");
               //websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.iv)</script></div>");
               //websWrite(wp,"<input name=\"mqtt_iv\" value=\"%s\" size=\"30\" maxlength=\"30\"  />",nvram_safe_get(mqtt_iv));
               //websWrite(wp,"</div>");
               
               show_mqtt_ssl(wp);
       }
       else if(nvram_match_int(trnspro, TRNS_PROTO_ZTE_VXLAN)){
               show_remote_address(wp);
               char mqtt_groupid[64]="";
               char mqtt_username[64]="";
               char mqtt_pswd[64]="";
               char mqtt_keepalive[64]="";

               sprintf(mqtt_username, "mqtt_username%s", nvram_safe_get("datasvrchn"));
               sprintf(mqtt_pswd, "mqtt_pswd%s", nvram_safe_get("datasvrchn"));
               sprintf(mqtt_groupid, "mqtt_groupid%s", nvram_safe_get("datasvrchn"));
               sprintf(mqtt_keepalive, "mqtt_keepalive%s", nvram_safe_get("datasvrchn"));
               
               websWrite(wp,"<div class=\"setting\">");
               websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.mqttuser)</script></div>");
               websWrite(wp,"<input name=\"mqtt_username\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_username));
               websWrite(wp,"</div>");

               websWrite(wp,"<div class=\"setting\">");
               websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.pswd)</script></div>");
               websWrite(wp,"<input name=\"mqtt_pswd\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_pswd));
               websWrite(wp,"</div>");

               websWrite(wp,"<div class=\"setting\">");
               websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.groupid)</script></div>");
               websWrite(wp,"<input name=\"mqtt_groupid\" value=\"%s\" size=\"40\" maxlength=\"64\"  />",nvram_safe_get(mqtt_groupid));
               websWrite(wp,"</div>");

               websWrite(wp,"<div class=\"setting\">");
               websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.keepalive)</script></div>");
               websWrite(wp,"<input name=\"mqtt_keepalive\" value=\"%s\" size=\"10\" maxlength=\"9\"  />",nvram_safe_get(mqtt_keepalive));
               websWrite(wp,"</div>");
               //show_mqtt_ssl(wp);
       }
#endif
}
#ifdef HAVE_SMTGW_LORA
void ej_show_lora_param(webs_t wp)
{
    char *chn = nvram_safe_get("chn");
    if(atoi(chn) == 2)
    {
        websWrite(wp, "<fieldset>");
        websWrite(wp, "<legend><script type=\"text/javascript\">Capture(lora_app.legend)</script></legend>");
        websWrite(wp, "<div id=\"ids_lora_app\">");
        websWrite(wp, "<div class=\"setting\" id=\"id_lora_id\">");
		websWrite(wp, "<div class=\"label\">LORA ID</div>");
		websWrite(wp, "<input name=\"loraid\" size=\"13\" maxlength=\"8\" value=\"%s\"/>", nvram_safe_get("loraid"));
		websWrite(wp, "</div>");

        websWrite(wp, "<div class=\"setting\" id=\"id_lora_trans_addr\">");
        websWrite(wp, "<div class=\"label\">%s</div>", live_translate("zigbee_app.zigbee_trans_addr"));
	    websWrite(wp, "<input name=\"zigbee_trans_addr\" size=\"11\" maxlength=\"5\" value=\"%s\"/>", nvram_safe_get("zigbee_trans_addr"));
		websWrite(wp, "</div>");

        websWrite(wp, "<div class=\"setting\" id=\"network_id\">");
		websWrite(wp, "<div class=\"label\">%s</div>", live_translate("lora_app.netwkid"));
		websWrite(wp, "<input name=\"netwkid\" size=\"8\" maxlength=\"5\" onblur=\"valid_range(this,0,65535,lora_app.netwkid)\" value=\"%s\">", nvram_safe_get("netwkid"));
		websWrite(wp, "</div>");

        websWrite(wp, "<div class=\"setting\" id=\"id_lora_lfr\">");
		websWrite(wp, "<div class=\"label\">%s</div>", live_translate("lora_app.lfr"));
		websWrite(wp, "<input name=\"lora_lfr\" size=\"8\" maxlength=\"8\" value=\"%s\"/>", nvram_safe_get("lora_lfr"));
		websWrite(wp, "</div>");

        websWrite(wp, "<div class=\"setting\" id=\"id_lora_pwr\">");
		websWrite(wp, "<div class=\"label\">%s</div>", live_translate("lora_app.pwr"));
		websWrite(wp, "<input name=\"lora_pwr\" size=\"8\" maxlength=\"8\" value=\"%s\"/>", nvram_safe_get("lora_pwr"));
		websWrite(wp, "</div>");

        websWrite(wp, "<div class= \"setting\" id=\"id_airspeed\">");
		websWrite(wp, "<div class = \"label\">%s</div>", live_translate("lora_app.airspeed"));
		websWrite(wp, "<select name=\"lora_airspeed\">");
        websWrite(wp, "<script type=\"text/javascript\">");
        
        websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
    	if (nvram_match("lora_airspeed", "1"))
    	{
    		websWrite(wp, " selected=\\\"selected\\\"");
    	}
    	websWrite(wp, ">\" + \"1\" + \"</option>\");\n");

    	websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
    	if (nvram_match("lora_airspeed", "2"))
    	{
    		websWrite(wp, " selected=\\\"selected\\\"");
    	}
    	websWrite(wp, ">\" + \"2\" + \"</option>\");\n");

        websWrite(wp, "document.write(\"<option value=\\\"3\\\"");
    	if (nvram_match("lora_airspeed", "3"))
    	{
    		websWrite(wp, " selected=\\\"selected\\\"");
    	}
    	websWrite(wp, ">\" + \"3\" + \"</option>\");\n");

    	websWrite(wp, "document.write(\"<option value=\\\"4\\\"");
    	if (nvram_match("lora_airspeed", "4"))
    	{
    		websWrite(wp, " selected=\\\"selected\\\"");
    	}
    	websWrite(wp, ">\" + \"4\" + \"</option>\");\n");

        websWrite(wp, "document.write(\"<option value=\\\"5\\\"");
    	if (nvram_match("lora_airspeed", "5"))
    	{
    		websWrite(wp, " selected=\\\"selected\\\"");
    	}
    	websWrite(wp, ">\" + \"5\" + \"</option>\");\n");

    	websWrite(wp, "document.write(\"<option value=\\\"6\\\"");
    	if (nvram_match("lora_airspeed", "6"))
    	{
    		websWrite(wp, " selected=\\\"selected\\\"");
    	}
    	websWrite(wp, ">\" + \"6\" + \"</option>\");\n");
        websWrite(wp, "</script>");
        websWrite(wp, "</select>");
		websWrite(wp, "</div>");

        websWrite(wp, "<div class=\"setting\" id=\"id_pre_cycle_time\">");
		websWrite(wp, "<div class=\"label\">%s</div>", live_translate("lora_app.pre_cycle_time"));
		websWrite(wp, "<input name=\"pre_cycle_time\" size=\"8\" maxlength=\"5\" onblur=\"valid_range(this,0,5,lora_app.pre_cycle_time)\" value=\"%s\">", nvram_safe_get("pre_cycle_time"));
		websWrite(wp, "</div>");

        websWrite(wp, "<div class=\"setting\" id=\"id_zigbee_recv_inter\">");
		websWrite(wp, "<div class=\"label\">%s</div>", live_translate("lora_app.recv_inter"));
		websWrite(wp, "<input name=\"zigbee_recv_interval\" size=\"11\" maxlength=\"4\" value=\"%s\"/>", nvram_safe_get("zigbee_recv_interval"));
		websWrite(wp, "</div>");

        websWrite(wp, "<div class=\"setting\">");
		websWrite(wp, "<div class=\"label\">%s</div>", live_translate("hloraapp.modver"));
		websWrite(wp, "%s&nbsp;", nvram_safe_get("modver"));
	    websWrite(wp, "</div>");

        websWrite(wp, "<div class=\"submitFooter\">");
		websWrite(wp, "<script type=\"text/javascript\">");
		websWrite(wp, "document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" name=\\\"Upgrade_b\\\" value=\\\"\" + lora_app.Upgrade_b + \"\\\" onclick=\\\"window.location.href ='/lora_upgrade.asp';\\\" />\");");
		websWrite(wp, "</script>");
		websWrite(wp, "</div>");

        websWrite(wp, "<div class=\"submitFooter\">");
		websWrite(wp, "<script type=\"text/javascript\">");
		websWrite(wp, "document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" name=\\\"Restore_b\\\" value=\\\"\" + lora_app.Lora_restore + \"\\\" onclick=\\\"window.location.href ='/lora_factory_defaults.asp';\\\" />\");");
		websWrite(wp, "</script>");
		websWrite(wp, "</div>");
        
        websWrite(wp, "</fieldset>");
    }
}
#endif
#ifdef HAVE_FF6253300015819B_20231024
void ej_show_lora_io_param(webs_t wp)
{
	int chn = atoi(nvram_safe_get("chn"));
	char lora_io_control[24]="";
	if(nvram_match("chn","2")){
		sprintf(lora_io_control,"lora_io_control%s",nvram_safe_get("chn"));
		websWrite(wp,"<div class=\"setting\">");
		//websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.lora_io_control)</script></div>");
		websWrite(wp,"<div class=\"label\">%s</div>",live_translate("smtgw.lora_io_control"));
		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"lora_io_control\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
                           nvram_match(lora_io_control,  "1") ?"checked=\"checked\"" : "");
   		websWrite(wp, "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"lora_io_control\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
                           nvram_match(lora_io_control,  "0") ?"checked=\"checked\"" : "");
		websWrite(wp,"</div>");
	}

}
#endif
#if defined(HAVE_FF3320220516WJ5Q) || defined(HAVE_FF0820220318C0QL_ROUERT)
void ej_show_button_advanced_settings(webs_t wp)
{
    websWrite(wp, "<br>");
	websWrite(wp, "<script type=\"text/javascript\">");
	websWrite(wp, "//<![CDATA[\r\n");
	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.ifname + \"\\\" onclick=\\\"window.location.href='/ifnamesetting.asp'\\\" />\");\n");
	websWrite(wp,"document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.numcmpstatus + \"\\\" onclick=\\\"window.location.href='/smtgw_numcmp_status_v25.asp'\\\" />\");\n");
	websWrite(wp, "//]]>");
	websWrite(wp, "</script>");
}

void ej_show_io_control(webs_t wp)
{
	websWrite(wp, "<div class=\"setting\" id=\"id_io_out3\">");
    websWrite(wp, "<div class=\"label\">%s</div>", nvram_default_get("io_out3_id", "DO"));
  	websWrite(wp, "<input type=\"checkbox\" value=\"1\" name=\"io_out3\"");
    if(nvram_match("io_out3", "1")) 
	{
        websWrite(wp, "checked=\"checked\"");
		set_gpio(DO0_GE1_TXD1_OUTPUT0, 1);
    }
	else
	{
		set_gpio(DO0_GE1_TXD1_OUTPUT0, 0);
	}
    websWrite(wp,"/>\n");
	websWrite(wp, "</div>");

	websWrite(wp, "<div class=\"setting\" id=\"id_io_out4\">");
    websWrite(wp, "<div class=\"label\">%s</div>", nvram_default_get("relay_id", "relay"));
	websWrite(wp, "<input type=\"checkbox\" value=\"1\" name=\"io_out4\"");
    if(nvram_match("io_out4", "1")) 
	{
        websWrite(wp, "checked=\"checked\"");
		set_gpio(GE1_RXD0_OUTPUT0, 1);
    }
	else
	{
		set_gpio(GE1_RXD0_OUTPUT0, 0);
	}
    websWrite(wp,"/>\n");
	websWrite(wp, "</div>");
}
void ej_show_custom_button(webs_t wp)
{	
	char devlist[1024*1024]="";
	char word[256]="";
	char *next, *wordlist;
	strcpy(devlist, nvram_safe_get("write_msg_list"));
	websWrite(wp, "<table id=\"ButtonTable\" border=\"1\">");
	foreach(word, devlist, next)
	{
		char *port = word;
		char write_name[128]="";
		char smtgw_intsel[4]="";
		char write_msg[256]="";
#ifdef HAVE_FF0820220318C0QL_ROUERT
		char write_ip[64]="";
		char write_port[64]="";
		char write_distribution_mode[64]="";
		char write_itv[64]="";
#endif
		strcpy(write_name, strsep(&port, ","));
		strcpy(smtgw_intsel, strsep(&port, ","));
#ifdef HAVE_FF0820220318C0QL_ROUERT
		strcpy(write_ip, strsep(&port, ","));
		strcpy(write_port, strsep(&port, ","));
		strcpy(write_distribution_mode, strsep(&port, ","));
		strcpy(write_itv, strsep(&port, ","));
#endif
		strcpy(write_msg, strsep(&port, ","));
		websWrite(wp, "<tr>");
#ifdef HAVE_FF0820220318C0QL_ROUERT
		websWrite(wp,"<td><input class=\"button\" type=\"button\" value=\"%s\" onclick=\"fun_custom_button_submit(this.form, '%s', %s, '%s', '%s', %s, '%s', '%s');\"></td>", write_name, write_name, smtgw_intsel, write_ip, write_port, write_distribution_mode, write_itv, write_msg);
#else
		websWrite(wp,"<td><input class=\"button\" type=\"button\" value=\"%s\" onclick=\"fun_custom_button_submit(this.form, '%s', %s, '%s');\"></td>", write_name, write_name, smtgw_intsel, write_msg);
#endif
		websWrite(wp,"<td><input class=\"button\" type=\"button\" value=\"%s\" onclick=\"del_custom_button_submit(this.form, this, '%s');\"></td>", live_translate("smtgw.delcmd"), write_name);
		websWrite(wp, "</tr>");
	}
	websWrite(wp, "</table>");
}
void ej_show_ifname_setting(webs_t wp)
{
	websWrite(wp, "<div class=\"setting\" id=\"id_do_name\">");
    websWrite(wp, "<div class=\"label\">DO</div>");
    websWrite(wp, "<input name=\"id_do_name\" size=\"10\" maxlength=\"32\" value=\"%s\"/>&nbsp;", nvram_safe_get("io_out3_id"));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class=\"setting\" id=\"id_relay_name\">");
    websWrite(wp, "<div class=\"label\">relay</div>");
    websWrite(wp, "<input name=\"id_relay_name\" size=\"10\" maxlength=\"32\" value=\"%s\"/>&nbsp;", nvram_safe_get("relay_id"));
	websWrite(wp, "</div>");
}
void ej_show_button_setting(webs_t wp)
{
	websWrite(wp, "<div class=\"setting\" id=\"id_write_name\">");
    websWrite(wp, "<div class=\"label\">%s</div>", live_translate("gre.name"));
    websWrite(wp, "<input name=\"write_name\" size=\"40\" maxlength=\"128\" value=\"%s\"/>&nbsp;", nvram_safe_get("write_name"));
	websWrite(wp, "</div>");
	
	websWrite(wp, "<div class= \"setting\" id=\"id_intsel\">");
	websWrite(wp, "<div class = \"label\">%s</div>", live_translate("smtgw.intsel"));
	websWrite(wp, "<select name=\"smtgw_intsel\">");
    websWrite(wp, "<script type=\"text/javascript\">");
    
    websWrite(wp, "document.write(\"<option value=\\\"1\\\"");
	if (nvram_match("smtgw_intsel", "1"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"COM1\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"2\\\"");
	if (nvram_match("smtgw_intsel", "2"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"COM2\" + \"</option>\");\n");

    websWrite(wp, "document.write(\"<option value=\\\"3\\\"");
	if (nvram_match("smtgw_intsel", "3"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"COM3\" + \"</option>\");\n");

	websWrite(wp, "document.write(\"<option value=\\\"4\\\"");
	if (nvram_match("smtgw_intsel", "4"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"COM4\" + \"</option>\");\n");

    websWrite(wp, "document.write(\"<option value=\\\"5\\\"");
	if (nvram_match("smtgw_intsel", "5"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"COM5\" + \"</option>\");\n");
#ifdef HAVE_FF0820220318C0QL_ROUERT
	websWrite(wp, "document.write(\"<option value=\\\"6\\\"");
	if (nvram_match("smtgw_intsel", "6"))
	{
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	websWrite(wp, ">\" + \"ETH\" + \"</option>\");\n");
#endif
    websWrite(wp, "</script>");
    websWrite(wp, "</select>");
	websWrite(wp, "</div>");
	
#ifdef HAVE_FF0820220318C0QL_ROUERT
	websWrite(wp, "<div class=\"setting\" id=\"id_write_ip\">");
    websWrite(wp, "<div class=\"label\">%s</div>", live_translate("smtgw.server_addr"));
    websWrite(wp, "<input name=\"write_ip\" size=\"40\" maxlength=\"40\" value=\"%s\"/>&nbsp;", nvram_safe_get("write_ip"));
	websWrite(wp, "</div>");

	websWrite(wp, "<div class=\"setting\" id=\"id_write_port\">");
    websWrite(wp, "<div class=\"label\">%s</div>", live_translate("smtgw.server_port"));
    websWrite(wp, "<input name=\"write_port\" size=\"40\" maxlength=\"40\" value=\"%s\"/>&nbsp;", nvram_safe_get("write_port"));
	websWrite(wp, "</div>");

	websWrite(wp,"<div class=\"setting\">");
	websWrite(wp, "<div class=\"label\">%s</div>", live_translate("smtgw.distribution_mode"));
	websWrite(wp,"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"write_distribution_mode\" %s><script type=\"text/javascript\">Capture(smtgw.timing)</script></input>&nbsp;\n",
           nvram_match("write_distribution_mode",  "1") ?"checked=\"checked\"" : "");
	websWrite(wp,"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"write_distribution_mode\" %s><script type=\"text/javascript\">Capture(smtgw.immediately)</script></input>\n",
           nvram_match("write_distribution_mode",  "0") ?"checked=\"checked\"" : "");
	websWrite(wp,"</div>");

	websWrite(wp, "<div class=\"setting\" id=\"id_write_itv\">");
    websWrite(wp, "<div class=\"label\">%s</div>", live_translate("smtgw.distribution_cycle"));
    websWrite(wp, "<input name=\"write_itv\" size=\"40\" maxlength=\"40\" value=\"%s\"/>&nbsp;", nvram_safe_get("write_itv"));
	websWrite(wp, "</div>");
#endif

	websWrite(wp, "<div class=\"setting\" id=\"id_write_msg\">");
    websWrite(wp, "<div class=\"label\">%s</div>", live_translate("diag.cmd"));
    websWrite(wp, "<input name=\"write_msg\" size=\"64\" maxlength=\"256\" value=\"%s\"/>&nbsp;", nvram_safe_get("write_msg"));
	websWrite(wp, "</div>");
}
static void ifstat_save_file()
{
	uint8_t cmd[256] = "";
	sprintf(cmd, "ifstat -niS br0 > /tmp/root/.ifstat-br0&");
	system(cmd);
	memset(cmd, 0, sizeof(cmd));
	sprintf(cmd, "ifstat -niS usb0 > /tmp/root/.ifstat-usb0&");
	system(cmd);
	memset(cmd, 0, sizeof(cmd));
	sprintf(cmd, "ifstat -niS vlan2 > /tmp/root/.ifstat-vlan2&");
	system(cmd);
	memset(cmd, 0, sizeof(cmd));
	sprintf(cmd, "ifstat -niS ra0 > /tmp/root/.ifstat-ra0&");
	system(cmd);
	memset(cmd, 0, sizeof(cmd));
	sprintf(cmd, "ifstat -niS rai0 > /tmp/root/.ifstat-rai0&");
	system(cmd);
	memset(cmd, 0, sizeof(cmd));
	sprintf(cmd, "ifstat -niS tun1 > /tmp/root/.ifstat-tun1&");
	system(cmd);
	sleep(2);
	system("killall ifstat");
}
static void ifstat_get_Bps(uint8_t *ifname, uint8_t *UpLinkRate, uint8_t *DownLinkRate)
{
	uint8_t result[256] = "";
	FILE *fp = NULL;
	uint8_t filename[128] = "";
	sprintf(filename, "/tmp/root/.ifstat_info-%s", ifname);
	fp = fopen(filename, "r");
	if(fp == NULL)
	{
		return;
	}
	while(fgets(result, sizeof(result), fp))
	{
		if(strlen(result) > 0)
		{
			if(!strcasestr(result, ifname) && !strcasestr(result, "KB/s"))
			{
				break;
			}
		}
	}
	float f1 = 0.0, f2 = 0.0;
	int cnt = sscanf(result, "%f %f", &f1, &f2);
	if(cnt == 2)
	{
		sprintf(DownLinkRate, "%.2f KB/s", f1);
		sprintf(UpLinkRate, "%.2f KB/s", f2);
	}
	else
	{
		sprintf(DownLinkRate, "0.00 KB/s", f1);
		sprintf(UpLinkRate, "0.00 KB/s", f2);
	}
	fclose(fp);
}
static void get_wan_uptime(uint8_t *out)
{
	float sys_uptime;
	float uptime;
	int days, minutes, ret = 0;
	FILE *fp, *fp2;

	if (nvram_match("wan_proto", "disabled"))
	{
		sprintf(out, "00d 00h 00m 00s");
		return;
	}
#if defined(HAVE_IPV6)
	char *ipv6addr = NULL;
    if (nvram_match("ipv6_typ", "ipv6native") || nvram_match("ipv6_typ", "ip6gre") || nvram_match("ipv6_typ", "ipv6dslite"))
        ipv6addr = getifaddr(get_wan_face(), AF_INET6, 0);
#endif
	if (nvram_match("wan_ipaddr", "0.0.0.0")
#if defined(HAVE_IPV6)
		&& !ipv6addr
#endif
	)
	{
		sprintf(out, "00d 00h 00m 00s");
		return;
	}
	if (!(fp = fopen("/tmp/.wanuptime", "r"))) 
	{
		sprintf(out, "00d 00h 00m 00s");
		return;
	}
	if (!feof(fp) && fscanf(fp, "%f", &uptime) == 1) 
	{
		fp2 = fopen("/proc/uptime", "r");
		fscanf(fp2, "%f", &sys_uptime);
		fclose(fp2);
		uptime = sys_uptime - uptime;
		days = (int)uptime / (60 * 60 * 24);
		if (days)
		{
			ret = sprintf(out, "%dd ", days, (days == 1 ? "" : "s"));
		}
		minutes = (int)uptime / 60;
		ret = sprintf(out+ret, "%02dh %02dm %02ds", (minutes / 60) % 24, minutes % 60, (int)uptime % 60);
	}
	fclose(fp);
	return;
}
#ifdef HAVE_DUALSIM
static void get_bkup_wan_uptime(uint8_t *out)
{
	float sys_uptime;
	float uptime;
	int days, minutes, ret = 0;
	FILE *fp, *fp2;

	if (nvram_match("bkup_wan_proto", "disabled"))
	{
		sprintf(out, "00d 00h 00m 00s");
		return;
	}
	if (nvram_match("bkup_wan_ipaddr", "0.0.0.0")) 
	{
		sprintf(out, "00d 00h 00m 00s");
		return;
	}
	if (!(fp = fopen("/tmp/.bkupwanuptime", "r"))) 
	{
		sprintf(out, "00d 00h 00m 00s");
		return;
	}
	if (!feof(fp) && fscanf(fp, "%f", &uptime) == 1) 
	{
		fp2 = fopen("/proc/uptime", "r");
		fscanf(fp2, "%f", &sys_uptime);
		fclose(fp2);
		uptime = sys_uptime - uptime;
		days = (int)uptime / (60 * 60 * 24);
		if (days)
		{
			ret = sprintf(out, "%dd ", days, (days == 1 ? "" : "s"));
		}
		minutes = (int)uptime / 60;
		ret = sprintf(out+ret, "%02dh %02dm %02ds", (minutes / 60) % 24, minutes % 60, (int)uptime % 60);
	}
	fclose(fp);
	return;
}
#endif

static void my_system(const uint8_t *cmd, uint8_t *res)
{
    uint8_t result[10240] = {0};
	uint8_t buf[1024] = {0};
    FILE *fp = NULL;
    if( (fp = popen(cmd, "r")) == NULL )
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"popen error!\n");
        return;
    }
    while (fgets(buf, sizeof(buf), fp))
	{
        strcat(result, buf);
    }
    pclose(fp);
	strcpy(res, result);
}
static void get_openvpn_connected_time(uint8_t *out)
{
	uint8_t result[256] = "";
	my_system("/bin/echo \"state\" | /usr/bin/nc 127.0.0.1 16 | grep CONNECTED | awk -F \",\" '{printf $1}'", result);
	if(strlen(result) > 0)
	{
		time_t timenow, openvpn_time;
		time(&timenow);
		openvpn_time = timenow - atoi(result);
		int ret = 0, minutes = 0;
		int days = (int)openvpn_time / (60 * 60 * 24);
		if (days)
		{
			ret = sprintf(out, "%dd ", days, (days == 1 ? "" : "s"));
		}
		minutes = (int)openvpn_time / 60;
		ret = sprintf(out+ret, "%02dh %02dm %02ds", (minutes / 60) % 24, minutes % 60, (int)openvpn_time % 60);
	}
	else
	{
		sprintf(out, "00d 00h 00m 00s");
		return;
	}
	
}
void ej_show_inface_info(webs_t wp)
{
	uint8_t Uplink[32]= "", Downlink[32] = "";
	//ifstat_save_file();
	int ethernetLinkStatus = 0;
	uint8_t cmd[128] = "", res[256] = "";
	my_system("cat /proc/ethernetLinkStatus", res);
	if(strlen(res) > 0)
	{
		ethernetLinkStatus = atoi(res);
	}
    websWrite(wp, "<div id=\"id_test_ifname\" class=\"setting\">");
	/* LAN */
    websWrite(wp, "<div id=\"id_lan_status\" class=\"setting\" >");
	websWrite(wp, "<div style=\"width:18em;height:24em;float:left;background:#e8e8e8;color:#000\">");
	websWrite(wp, "<div id=\"id_openvpn_bmp\">LAN-%s</div><img src=\"images/ifname_connect.png\">", nvram_default_get("lan_ifname", "br0"));
	if((ethernetLinkStatus&0x02) != 0)
	{
		websWrite(wp, "<p id=\"line_lan1\">LAN-1 Link detected: UP</p>");
	}
	else
	{
		websWrite(wp, "<p id=\"line_lan1\">LAN-1 Link detected: DOWN</p>");
	}
	if((ethernetLinkStatus&0x04) != 0)
	{
		websWrite(wp, "<p id=\"line_lan2\">LAN-2 Link detected: UP</p>");
	}
	else
	{
		websWrite(wp, "<p id=\"line_lan2\">LAN-2 Link detected: DOWN</p>");
	}
	if((ethernetLinkStatus&0x08) != 0)
	{
		websWrite(wp, "<p id=\"line_lan3\">LAN-3 Link detected: UP</p>");
	}
	else
	{
		websWrite(wp, "<p id=\"line_lan3\">LAN-3 Link detected: DOWN</p>");
	}
	if((ethernetLinkStatus&0x10) != 0)
	{
		websWrite(wp, "<p id=\"line_lan4\">LAN-4 Link detected: UP</p>");
	}
	else
	{
		websWrite(wp, "<p id=\"line_lan4\">LAN-4 Link detected: DOWN</p>");
	}
	websWrite(wp, "</div></div>");
	
	websWrite(wp, "<div style=\"width:32em;height:24em;float:left;background:#e8e8e8;color:#000\"><div class=\"setting\">");
	
	websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("share.proto"));
	websWrite(wp, "%s</div><div class=\"setting\">", live_translate("idx.static_ip"));
	
	websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("status_router.sys_up"));
	memset(res, 0, sizeof(res));
	my_system("cat /proc/uptime| awk -F. '{run_days=$1 / 86400;run_hour=($1 % 86400)/3600;run_minute=($1 % 3600)/60;run_second=$1 % 60;DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,\"%02dd %02dh %02dm %02ds\",run_days,run_hour,run_minute,run_second)}'", res);
	if(strlen(res) > 0)
	{
		websWrite(wp, "%s</div><div class=\"setting\">", res);
	}
	else
	{
		websWrite(wp, "%s</div><div class=\"setting\">", "00d 00h 00m 00s");
	}
	
	websWrite(wp, "<div class=\"label\">MAC:</div>");
	websWrite(wp, "%s</div><div class=\"setting\">", nvram_safe_get("lan_hwaddr"));

	websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.rx"));
	memset(res, 0, sizeof(res));
	sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{print $2}' | awk -F \" \" '{printf $1 $2 $3}'", nvram_default_get("lan_ifname", "br0"));
	my_system(cmd, res);
	if(strlen(res) > 0)
	{
		websWrite(wp, "%s</div><div class=\"setting\">", res);
	}
	else
	{
		websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
	}

	websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.tx"));
	memset(cmd, 0, sizeof(cmd));
	memset(res, 0, sizeof(res));
	sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{printf $3}'", nvram_default_get("lan_ifname", "br0"));
	my_system(cmd, res);
	if(strlen(res) > 0)
	{
		websWrite(wp, "%s</div><div class=\"setting\">", res);
	}
	else
	{
		websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
	}

	websWrite(wp, "<div class=\"label\">IPv4:</div>");
	websWrite(wp, "%s</div><div class=\"setting\">", nvram_safe_get("lan_ipaddr"));

	websWrite(wp, "<div class=\"label\">IPv6:</div>");
	memset(cmd, 0, sizeof(cmd));
	memset(res, 0, sizeof(res));
	sprintf(cmd, "ifconfig %s | grep \"inet6 addr:\" | awk -F \" Scope\" '{printf $1}' | awk -F \"addr: \" '{printf $2}'", nvram_default_get("lan_ifname", "br0"));
	my_system(cmd, res);
	if(strlen(res) > 0)
	{
		websWrite(wp, "%s</div><div class=\"setting\">", res);
	}
	else
	{
		websWrite(wp, "%s</div><div class=\"setting\">", "0000::0000:0000:0000:0000/64");
	}
	
	ifstat_get_Bps(nvram_default_get("lan_ifname", "br0"), Uplink, Downlink);
	websWrite(wp, "<div class=\"label\">Uplink:</div>");
	websWrite(wp, "%s</div><div class=\"setting\">", Uplink);

	websWrite(wp, "<div class=\"label\">Downlink:</div>");
	websWrite(wp, "%s</div></div><br>", Downlink);
	/* OPENVPN */
	if(nvram_match("openvpn_enable", "1") || nvram_match("openvpncl_enable", "1"))
	{
		websWrite(wp, "<div id=\"id_openvpn_status\" class=\"setting\">");
		websWrite(wp, "<div style=\"width:18em;height:24em;float:left;\">");
		websWrite(wp, "<div id=\"id_openvpn_bmp\">OPENVPN-tun1</div>");
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "/bin/echo \"state\" | /usr/bin/nc 127.0.0.1 16 | awk -F \",\" '{ print $2,$3}'");
		my_system(cmd, res);
		if(strlen(res) > 0 && strcasestr(res, "CONNECTED SUCCESS"))
		{
			websWrite(wp, "<img src=\"images/ifname_connect.png\">");
		}
		else
		{
			websWrite(wp, "<img src=\"images/ifname_disconnect.png\">");
		}
		websWrite(wp, "</div><div style=\"width:32em;height:24em;float:left;\"><div class=\"setting\">");
		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("share.proto"));
		websWrite(wp, "%s</div><div class=\"setting\">", nvram_default_get("openvpncl_proto", "TCP"));
		
		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("status_router.sys_up"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		get_openvpn_connected_time(res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0d 0h 0m 0s");
		}
		
		websWrite(wp, "<div class=\"label\">MAC:</div>");
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig tun1 | grep \"HWaddr\" | awk -F \":\" '{print $2}' | awk -F \" \" '{printf $3}'");
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "00:00:00:00:00:00");
		}

		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.rx"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig tun1 | grep  \"RX bytes\" | awk -F \":\" '{print $2}' | awk -F \" \" '{printf $1 $2 $3}'");
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
		}

		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.tx"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig tun1 | grep  \"RX bytes\" | awk -F \":\" '{printf $3}'");
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
		}

		websWrite(wp, "<div class=\"label\">IPv4:</div>");
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig tun1 | grep \"inet addr\" | awk -F \":\" '{print $2}' | awk -F \" \" '{printf $1}'");
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0.0.0.0");
		}

		websWrite(wp, "<div class=\"label\">IPv6:</div>");
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig tun1 | grep \"inet6 addr:\" | awk -F \" Scope\" '{printf $1}' | awk -F \"addr: \" '{printf $2}'");
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0000::0000:0000:0000:0000/64");
		}

		ifstat_get_Bps(nvram_default_get("openvpn_ifname", "tun1"), Uplink, Downlink);
		websWrite(wp, "<div class=\"label\">Uplink:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", Uplink);

		websWrite(wp, "<div class=\"label\">Downlink:</div>");
		websWrite(wp, "%s</div></div><br>", Downlink);
	}
	/* WAN */
	if(!nvram_match("wan_proto", "disabled"))
	{
		websWrite(wp, "<div id=\"id_wan_status\" class=\"setting\">");
		websWrite(wp, "<div style=\"width:18em;height:24em;float:left;background:#e8e8e8;color:#000\">");
		if(nvram_match("wan_proto", "static"))
		{
			websWrite(wp, "<div id=\"id_wan_bmp\">WAN-%s</div>", nvram_default_get("wan_ifname2", "vlan2"));
		}
		else
		{
			websWrite(wp, "<div id=\"id_wan_bmp\">WAN-%s</div>", nvram_default_get("wan_ifname", "usb0"));
		}
		if(!nvram_match("wan_ipaddr", "") && !nvram_match("wan_ipaddr", "0.0.0.0"))
		{
			websWrite(wp, "<img src=\"images/ifname_connect.png\">");
		}
		else
		{
			websWrite(wp, "<img src=\"images/ifname_disconnect.png\">");
		}
		if((ethernetLinkStatus&0x01) != 0)
		{
			websWrite(wp, "<p id=\"line_wan\">WAN Link detected: UP</p>");
		}
		else
		{
			websWrite(wp, "<p id=\"line_wan\">WAN Link detected: DOWN</p>");
		}
		websWrite(wp, "</div><div style=\"width:32em;height:24em;float:left;background:#e8e8e8;color:#000\"><div class=\"setting\">");
		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("share.proto"));
		if(nvram_match("wan_proto", "static"))
		{
			websWrite(wp, "%s</div><div class=\"setting\">", live_translate("idx.static_ip"));
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", live_translate("service.dhcp_legend"));
		}
		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("status_router.sys_up"));
		memset(res, 0, sizeof(res));
		get_wan_uptime(res);
		websWrite(wp, "%s</div><div class=\"setting\">", res);
		
		websWrite(wp, "<div class=\"label\">MAC:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", nvram_safe_get("wan_hwaddr"));

		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.rx"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		if(nvram_match("wan_proto", "static"))
		{
			sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{print $2}' | awk -F \" \" '{printf $1 $2 $3}'", nvram_default_get("wan_ifname2", "vlan2"));
		}
		else
		{
			sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{print $2}' | awk -F \" \" '{printf $1 $2 $3}'", nvram_default_get("wan_ifname", "usb0"));
		}
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
		}

		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.tx"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		if(nvram_match("wan_proto", "static"))
		{
			sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{printf $3}'", nvram_default_get("wan_ifname2", "vlan2"));
		}
		else
		{
			sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{printf $3}'", nvram_default_get("wan_ifname", "usb0"));
		}
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
		}

		websWrite(wp, "<div class=\"label\">IPv4:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", nvram_safe_get("wan_ipaddr"));

		websWrite(wp, "<div class=\"label\">IPv6:</div>");
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		if(nvram_match("wan_proto", "static"))
		{
			sprintf(cmd, "ifconfig %s | grep \"inet6 addr:\" | awk -F \" Scope\" '{printf $1}' | awk -F \"addr: \" '{printf $2}'", nvram_default_get("wan_ifname2", "vlan2"));
			ifstat_get_Bps(nvram_default_get("wan_ifname2", "vlan2"), Uplink, Downlink);
		}
		else
		{
			sprintf(cmd, "ifconfig %s | grep \"inet6 addr:\" | awk -F \" Scope\" '{printf $1}' | awk -F \"addr: \" '{printf $2}'", nvram_default_get("wan_ifname", "usb0"));
			ifstat_get_Bps(nvram_default_get("wan_ifname", "usb0"), Uplink, Downlink);
		}
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0000::0000:0000:0000:0000/64");
		}

		websWrite(wp, "<div class=\"label\">Uplink:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", Uplink);

		websWrite(wp, "<div class=\"label\">Downlink:</div>");
		websWrite(wp, "%s</div></div><br>", Downlink);
	}
	
	/* WAN-BKUP */
	if(!nvram_match("bkup_wan_proto", "disabled") && !nvram_match("dualfailover", "0"))
	{
		websWrite(wp, "<div id=\"id_bkup_wan_status\" class=\"setting\">");
		websWrite(wp, "<div style=\"width:18em;height:24em;float:left;\">");
		if(nvram_match("bkup_wan_proto", "static"))
		{
			websWrite(wp, "<div id=\"id_bkup_wan_bmp\">BKUP_WAN-%s</div>", nvram_default_get("bkup_wan_ifname2", "vlan2"));
		}
		else
		{
			websWrite(wp, "<div id=\"id_wan_bmp\">BKUP_WAN-%s</div>", nvram_default_get("bkup_wan_ifname", "usb0"));
		}
		if(!nvram_match("bkup_wan_ipaddr", "") && !nvram_match("bkup_wan_ipaddr", "0.0.0.0"))
		{
			websWrite(wp, "<img src=\"images/ifname_connect.png\">");
		}
		else
		{
			websWrite(wp, "<img src=\"images/ifname_disconnect.png\">");
		}
		if((ethernetLinkStatus&0x01) != 0)
		{
			websWrite(wp, "<p id=\"line_wan\">WAN Link detected: UP</p>");
		}
		else
		{
			websWrite(wp, "<p id=\"line_wan\">WAN Link detected: DOWN</p>");
		}
		websWrite(wp, "</div><div style=\"width:32em;height:24em;float:left;\"><div class=\"setting\">");
		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("share.proto"));
		if(nvram_match("bkup_wan_proto", "static"))
		{
			websWrite(wp, "%s</div><div class=\"setting\">", live_translate("idx.static_ip"));
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", live_translate("service.dhcp_legend"));
		}
		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("status_router.sys_up"));
		memset(res, 0, sizeof(res));
		get_bkup_wan_uptime(res);
		websWrite(wp, "%s</div><div class=\"setting\">", res);
		
		websWrite(wp, "<div class=\"label\">MAC:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", nvram_safe_get("bkup_wan_hwaddr"));

		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.rx"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		if(nvram_match("bkup_wan_proto", "static"))
		{
			sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{print $2}' | awk -F \" \" '{printf $1 $2 $3}'", nvram_default_get("bkup_wan_ifname2", "vlan2"));
		}
		else
		{
			sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{print $2}' | awk -F \" \" '{printf $1 $2 $3}'", nvram_default_get("bkup_wan_ifname", "usb0"));
		}
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
		}

		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.tx"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		if(nvram_match("bkup_wan_proto", "static"))
		{
			sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{printf $3}'", nvram_default_get("bkup_wan_ifname2", "vlan2"));
		}
		else
		{
			sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{printf $3}'", nvram_default_get("bkup_wan_ifname", "usb0"));
		}
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
		}

		websWrite(wp, "<div class=\"label\">IPv4:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", nvram_safe_get("bkup_wan_ipaddr"));

		websWrite(wp, "<div class=\"label\">IPv6:</div>");
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		if(nvram_match("bkup_wan_proto", "static"))
		{
			sprintf(cmd, "ifconfig %s | grep \"inet6 addr:\" | awk -F \" Scope\" '{printf $1}' | awk -F \"addr: \" '{printf $2}'", nvram_default_get("bkup_wan_ifname2", "vlan2"));
			ifstat_get_Bps(nvram_default_get("bkup_wan_ifname2", "vlan2"), Uplink, Downlink);
		}
		else
		{
			sprintf(cmd, "ifconfig %s | grep \"inet6 addr:\" | awk -F \" Scope\" '{printf $1}' | awk -F \"addr: \" '{printf $2}'", nvram_default_get("bkup_wan_ifname", "usb0"));
			ifstat_get_Bps(nvram_default_get("bkup_wan_ifname", "usb0"), Uplink, Downlink);
		}
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0000::0000:0000:0000:0000/64");
		}

		websWrite(wp, "<div class=\"label\">Uplink:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", Uplink);

		websWrite(wp, "<div class=\"label\">Downlink:</div>");
		websWrite(wp, "%s</div></div><br>", Downlink);
	}
	
	/* WiFI-2.4G */
	if(!nvram_match("wl0_net_mode", "disabled"))
	{
		websWrite(wp, "<div id=\"id_wwan0_status\" class=\"setting\">");
		websWrite(wp, "<div style=\"width:18em;height:24em;float:left;background:#e8e8e8;color:#000\">");
		websWrite(wp, "<div id=\"id_wwan0_bmp\">WWAN-%s</div>", nvram_default_get("wl0_ifname", "ra0"));
		websWrite(wp, "<img src=\"images/ifname_connect.png\"></div>");
		websWrite(wp, "<div style=\"width:32em;height:24em;float:left;background:#e8e8e8;color:#000\"><div class=\"setting\">");
		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("share.proto"));
		websWrite(wp, "%s</div><div class=\"setting\">", "IEEE802.11b/g/n/ac");
		
		websWrite(wp, "<div class=\"label\">SSID:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", nvram_safe_get("wl0_ssid"));

		websWrite(wp, "<div class=\"label\">MAC:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", nvram_safe_get("wl0_hwaddr"));

		websWrite(wp, "<div class=\"label\">IPv6:</div>");
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig %s | grep \"inet6 addr:\" | awk -F \" Scope\" '{printf $1}' | awk -F \"addr: \" '{printf $2}'", nvram_default_get("wl0_ifname", "ra0"));
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		
		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.rx"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{print $2}' | awk -F \" \" '{printf $1 $2 $3}'", nvram_default_get("wl0_ifname", "ra0"));
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
		}

		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.tx"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{printf $3}'", nvram_default_get("wl0_ifname", "ra0"));
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
		}

		ifstat_get_Bps(nvram_default_get("wl0_ifname", "ra0"), Uplink, Downlink);
		websWrite(wp, "<div class=\"label\">Uplink:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", Uplink);

		websWrite(wp, "<div class=\"label\">Downlink:</div>");
		websWrite(wp, "%s</div></div><br>", Downlink);
	}

	/* WiFI-5G */
	if(!nvram_match("wl0_5G_net_mode", "disabled"))
	{
		websWrite(wp, "<div id=\"id_wwan1_status\" class=\"setting\">");
		websWrite(wp, "<div style=\"width:18em;height:24em;float:left;\">");
		websWrite(wp, "<div id=\"id_wwan1_bmp\">WWAN-%s</div><img src=\"images/ifname_connect.png\"></div>", nvram_default_get("wl0_5G_ifname", "rai0"));
		websWrite(wp, "<div style=\"width:32em;height:24em;float:left;\"><div class=\"setting\">");
		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("share.proto"));
		websWrite(wp, "%s</div><div class=\"setting\">", "IEEE802.11b/g/n/ac");
		
		websWrite(wp, "<div class=\"label\">SSID:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", nvram_safe_get("wl0_5G_ssid"));
		
		websWrite(wp, "<div class=\"label\">MAC:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", nvram_safe_get("wl0_5G_hwaddr"));

		websWrite(wp, "<div class=\"label\">IPv6:</div>");
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig %s | grep \"inet6 addr:\" | awk -F \" Scope\" '{printf $1}' | awk -F \"addr: \" '{printf $2}'", nvram_default_get("wl0_5G_ifname", "rai0"));
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}

		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.rx"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{print $2}' | awk -F \" \" '{printf $1 $2 $3}'", nvram_default_get("wl0_5G_ifname", "rai0"));
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
		}

		websWrite(wp, "<div class=\"label\">%s:</div>", live_translate("smtgw.tx"));
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		sprintf(cmd, "ifconfig %s | grep  \"RX bytes\" | awk -F \":\" '{printf $3}'", nvram_default_get("wl0_5G_ifname", "rai0"));
		my_system(cmd, res);
		if(strlen(res) > 0)
		{
			websWrite(wp, "%s</div><div class=\"setting\">", res);
		}
		else
		{
			websWrite(wp, "%s</div><div class=\"setting\">", "0(0.0MiB)");
		}

		ifstat_get_Bps(nvram_default_get("wl0_5G_ifname", "rai0"), Uplink, Downlink);
		websWrite(wp, "<div class=\"label\">Uplink:</div>");
		websWrite(wp, "%s</div><div class=\"setting\">", Uplink);

		websWrite(wp, "<div class=\"label\">Downlink:</div>");
		websWrite(wp, "%s</div></div><br>", Downlink);
		websWrite(wp, "</div><br>");
	}
}
#endif
#if defined(HAVE_FF7820211207XN78) || defined(HAVE_FF31202212028ET4)
void ej_show_mettler_param(webs_t wp)
{
	int chn = atoi(nvram_safe_get("chn"));
	char aplpro[32]="";
	sprintf(aplpro, "aplpro%s", nvram_safe_get("chn"));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"  aplpro=%s",nvram_safe_get(aplpro));
	if(nvram_match(aplpro,"2"))
	{
		if(chn > 6)
		{
			char tcp_conntype[32]="";
			sprintf(tcp_conntype, "tcp_conntype%d", chn);

			websWrite(wp, "<div class= \"setting\" >");
			websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.wkmode)</script></div>");
			websWrite(wp, "<select name=\"tcp_conntype\" onchange=\"tcp_conntype_change_v25(this.form.tcp_conntype.selectedIndex,this.form)\">");
			websWrite(wp, "<script type=\"text/javascript\">\n");
			websWrite(wp, "//<![CDATA[\n");
			
			websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "1");
			if (nvram_match(tcp_conntype, "1")) 
			{
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\"  + smtgw.cli + \"</option>\");\n");

			websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", "2");
			if (nvram_match(tcp_conntype, "2")) 
			{
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			websWrite(wp, ">\"  + smtgw.svr + \"</option>\");\n");

			websWrite(wp, " //]]>\n</script>\n");
			websWrite(wp, "</select>\n");
							    
			websWrite(wp, "</div>");

			char mettler_ip[64]="";
			char mettler_port[64]="";
			sprintf(mettler_ip, "mettler_ip%d", chn);
			sprintf(mettler_port, "mettler_port%d", chn);
			websWrite(wp, "<div id=\"id_mettler_svr_addr\">");
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.server_addr)</script></div>");
			websWrite(wp,"<input name=\"mettler_ip\" value=\"%s\" size=\"30\" maxlength=\"84\"  />",nvram_safe_get(mettler_ip));
			websWrite(wp,"</div>");
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.server_port)</script></div>");
			websWrite(wp,"<input name=\"mettler_port\" value=\"%s\" size=\"6\" maxlength=\"24\"  />",nvram_safe_get(mettler_port));
			websWrite(wp,"</div>");
			websWrite(wp,"</div>");
		
			char mettler_listen_port[64]="";
			sprintf(mettler_listen_port, "mettler_listen_port%d", chn);
				
			websWrite(wp, "<div id=\"id_mettler_listen_port\">");
			websWrite(wp,"<div class=\"setting\">");
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.listen_port)</script></div>");
			websWrite(wp,"<input name=\"mettler_listen_port\" value=\"%s\" size=\"8\" maxlength=\"20\"  />",nvram_safe_get(mettler_listen_port));
			websWrite(wp,"</div>");
			websWrite(wp,"</div>");
		}
#ifdef HAVE_FF7820211207XN78
		char deviceName[64]="";
		sprintf(deviceName, "deviceName%d", chn);
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.deviceName)</script></div>");
		websWrite(wp,"<input name=\"deviceName\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(deviceName));
		websWrite(wp,"</div>");

		char checksum[64]="";
		sprintf(checksum, "checksum%d", chn);
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.checksum)</script></div>");
		websWrite(wp,"<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"checksum\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
	           nvram_match(checksum,  "1") ?"checked=\"checked\"" : "");
		websWrite(wp,"<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"checksum\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
	           nvram_match(checksum,  "0") ?"checked=\"checked\"" : "");
		websWrite(wp,"</div>");
#endif
#ifdef HAVE_FF31202212028ET4
		uint8_t channelName[128]="";
		sprintf(channelName, "channelName%d", chn);
		websWrite(wp,"<div class=\"setting\">");
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.chn)</script></div>");
		websWrite(wp,"<input name=\"channelName\" value=\"%s\" size=\"40\" maxlength=\"128\"  />",nvram_safe_get(channelName));
		websWrite(wp,"</div>");
#endif
	}
}
#endif
#ifdef HAVE_FF7120200623S31L
void ej_show_point(webs_t wp, int argc, char_t ** argv)
{
	unsigned char point[32]="";
	sprintf(point, "point%s", nvram_safe_get("chn"));
	if(dlt645_plctype_match(nvram_safe_get(point))) return;
	websWrite(wp,"<fieldset>");
	websWrite(wp,"<legend><script type=\"text/javascript\">Capture(smtgw.point)</script></legend>");
	websWrite(wp, "<div class=\"setting\">");
	websWrite(wp, "<div class = \"label\"><script type=\"text/javascript\">Capture(smtgw.point)</script></div>");
	websWrite(wp, "<input name=\"point\" size=\"12\" maxlength=\"40\"  value=\"1\" onblur=\"smtgw_valid_name(this,'point',SPACE_NO)\" />");		             		
	websWrite(wp, "</div>");		              	
	
	websWrite(wp, "</fieldset>");
}
#endif


#ifdef HAVE_FF62511000508AE8
void ej_show_smtgw_io_time3(webs_t wp, int argc, char_t ** argv)
{

        websWrite(wp,"<div class=\"setting\" id=\"id_io_time3\">");
        websWrite(wp,"<div class=\"label\">%s</div>", live_translate("smtgw.time"));
        websWrite(wp, "<input name=\"io_time3_id\" size=\"10\" maxlength=\"32\" value=\"%s\"/>&nbsp;",nvram_safe_get("io_time3_id"));
        websWrite(wp, "</div>");

        websWrite(wp,"<div class=\"setting\" id=\"id_io_init3\">");
        websWrite(wp,"<div class=\"label\">%s</div>", live_translate("smtgw.io_init"));
        websWrite(wp, "<input name=\"io_init3\" size=\"10\" maxlength=\"32\" onblur=\"valid_range(this,0,1,smtgw.io_init)\" value=\"%s\"/>&nbsp;",nvram_safe_get("io_init3"));
        websWrite(wp, "</div>");


}

void ej_show_smtgw_io_relay(webs_t wp, int argc, char_t ** argv)
{

        websWrite(wp,"<div class=\"setting\" id=\"id_io_time4\">");
        websWrite(wp,"<div class=\"label\">%s</div>", live_translate("smtgw.time"));
        websWrite(wp, "<input name=\"io_time4_id\" size=\"10\" maxlength=\"32\" value=\"%s\"/>&nbsp;",nvram_safe_get("io_time4_id"));
        websWrite(wp, "</div>");

        websWrite(wp,"<div class=\"setting\" id=\"id_io_relay\">");
        websWrite(wp,"<div class=\"label\">%s</div>", live_translate("smtgw.io_init"));
        websWrite(wp, "<input name=\"io_relay\" size=\"10\" maxlength=\"32\" onblur=\"valid_range(this,0,1,smtgw.io_init)\" value=\"%s\"/>&nbsp;",nvram_safe_get("io_relay"));
        websWrite(wp, "</div>");


}

#endif
#ifdef HAVE_FF0820220318C0QL_ROUERT
void ej_nvram_selected_js_numcmp(webs_t wp, int argc, char_t ** argv)
{

#ifndef FASTWEB
	if (argc < 2) ;
	{
		websError(wp, 400, "Insufficient args\n");
		return;
	}
#endif
	char *threshold_condition = websGetVar(wp, "threshold_condition", "");
	if (atoi(threshold_condition) == atoi(argv[1])) {
		websWrite(wp, "selected=\\\"selected\\\"");
	}
	return;
}
#endif
