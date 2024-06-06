#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>   
#include <errno.h> 
#include <pthread.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <termios.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <stdarg.h>
#include <syslog.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>

#include "timeout.h"
#include "common.h"
#include "log.h"
#if defined(HAVE_FF62500000003199_HTTP) || defined(HAVE_FF625110011401C5_HTTP) || defined(HAVE_FF3720200421ESEJ) || defined(HAVE_FF59202101221IBC)
#include "url_parser.h"
#endif
// #ifdef HAVE_FF6620231109EUWD
// extern int report_period_t_cnt;
// extern report_period_t array[2000];
// #endif
extern fds_t fds[5];

ct_t ct[MAXCENTERNUM];


ct_t *get_mult_center(int idx)
{
	if(idx>MAXCENTERNUM) 
		return NULL;
	if(idx<0) 
		return NULL;
	return &ct[idx];
}

void *mult_trns_center_hander(void *arg)
{
	ct_t *ct  = (ct_t *)arg;
	int chn = ct->idx+1;
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,  "svrchn%d enable", chn);
	while (1) {
		mult_center_proc((ct_t *)arg);
		sleep(3);
	}
}

int muli_center_bind_check(ct_t *ct, unsigned char bindcenter)
{
#ifdef HAVE_SW
	return center_bind_check(ct, bindcenter);
#else
	if (bindcenter == 0 || bindcenter == (ct->idx + 1))
		return 1;
	return 0;
#endif
}
#if defined(HAVE_FG310) || defined(HAVE_FF1120221107APSU)
void *mult_tcpcli_trns_center_hander(void *arg)
{
	ct_t *ct  = (ct_t *)arg;
	int chn = ct->idx+1;
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,  "svrchn%d enable", chn);
    char mqtt_keepalive[64]="";
    memset(mqtt_keepalive, 0,sizeof(mqtt_keepalive));
    sprintf(mqtt_keepalive,"mqtt_keepalive%d", ct->idx+1);
    ct->rpt_intv = atoi(nvram_safe_get(mqtt_keepalive));
	while (1) {
		mult_tcpcli_center_proc((ct_t *)arg);
		sleep(3);
	}
}
void muli_fg300_tcpcli_init(int i)
{
	char store_mode[64]="";
        sprintf(store_mode,"store_mode%d", i+1);
        char datastore[64]="";
        sprintf(datastore,"datastore%d", i+1);
        char clear_data[64]="";
        sprintf(clear_data,"clear_data%d", i+1);
        ct[i].pa.mqtt_s.datastore=atoi(nvram_safe_get(datastore));
        ct[i].pa.mqtt_s.store_mode=atoi(nvram_safe_get(store_mode));
        ct[i].pa.mqtt_s.clear_data=atoi(nvram_safe_get(clear_data));
        ct[i].pa.mqtt_s.restoremsgflag=0;
        if(ct[i].pa.mqtt_s.datastore) {
            ct[i].pa.mqtt_s.history_data.data = (char *)malloc(HISTORY_BUF_LEN);
            memset(ct[i].pa.mqtt_s.history_data.data, 0, HISTORY_BUF_LEN);
            ct[i].pa.mqtt_s.history_data.datalen = 0;
        }else {
        	ct[i].pa.mqtt_s.history_data.data = NULL;
        	ct[i].pa.mqtt_s.history_data.datalen = 0;
        }
        ct_tcp_trans_t * p = &ct[i].pa.tcp_trns;
        #ifdef HAVE_FF13202108201D1M
        char switch_upcycle[32]="";
        sprintf(switch_upcycle, "switch_upcycle%d",i+1);
        p->hrtintv = atoi(nvram_default_get(switch_upcycle, "60"));
        #else
        p->hrtintv = atoi(nvram_default_get("regst_intv", "60"));
        #endif
        p->bShouldChkSvr = 0;
        p->hrttimeout = 0;
        p->login = 0;
        p->regsttimeout = 0;
        p->ucShouldReport = 0;
       
}
#endif

#ifdef HAVE_THREE_ELEMENTS
void strtobig(char * token_str)
{
	char s[1024]="";
	int i;
	sprintf(s,token_str);
	for (i = 0; s[i]!='\0'; i++) {
		if(s[i] >= 'a' && s[i] <= 'z') {
			s[i] = s[i] -32;
		}
	}
	sprintf(token_str,s);
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"  token=%s  \r  s=%s",token_str,s);
}

#endif

void multi_trans_center_init(int i)
{
	ct_tcp_trans_t * p = &ct[i].pa.tcp_trns;
	#ifdef HAVE_FF2020231017D4A6
	char regst_intv[32]="";
	sprintf(regst_intv,"regst_intv%d",i+1);
	p->hrtintv = atoi(nvram_safe_get(regst_intv));
	#else
	p->hrtintv = atoi(nvram_default_get("regst_intv", "60"));
	#endif
	p->bShouldChkSvr = 0;
	p->hrttimeout = 0;
	p->login = 0;
	p->regsttimeout = 0;
	p->online_check_intv = 180;
#ifdef HAVE_FF36202002147XF9
	char rpt_intv[24]="";
	sprintf(rpt_intv, "rpt_intv%d", i+1);
	ct[i].rpt_intv = atoi(nvram_safe_get(rpt_intv));
	nvram_set("optimization","0");
#endif

}

void multi_mdbstcp_center_init(int i)
{
	ct_mdbstcp_t *p = &ct[i].pa.mdbstcp_s;
	char wkmode[64]="";
	sprintf(wkmode,"wkmode%d", i+1);
	char listen_port[64]="";
	sprintf(listen_port,"listen_port%d", i+1);
    		char modbus_addr[64]="";
	sprintf(modbus_addr,"mdbsslid%d", i+1);
	char custom_pkg_en[64]="";
	sprintf(custom_pkg_en,"custom_pkg_en%d", i+1);
	p->wkmode = atoi(nvram_safe_get(wkmode));
	p->listen_port = atoi(nvram_safe_get(listen_port));
	p->mdbsslid = atoi(nvram_safe_get(modbus_addr));
	p->custom_pkg_en = atoi(nvram_safe_get(custom_pkg_en));
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,  "start mdbstcp slave v25, p->wkmode:%d",p->wkmode);
	APP_TRACE("[%s] [%s] [%d]  modbus tcp",__FILE__,__func__,__LINE__);
	#ifdef HAVE_FF33202403282IOD
	char flt32_order_modbus_tcp_up[64] = "";
	sprintf(flt32_order_modbus_tcp_up, "flt32_order_modbus_tcp_up%d", i+1);
	p->flt32_order_modbus_tcp_up = atoi(nvram_safe_get(flt32_order_modbus_tcp_up));

	APP_TRACE("[%s] [%s] [%d]  modbus tcp p->flt32_order_modbus_tcp_up=%d",__FILE__,__func__,__LINE__,p->flt32_order_modbus_tcp_up);
	#endif
#ifdef HAVE_ZM100
	 zm100_io_addr_init(&ct[i]);
#endif
}

void multi_mdbsrtu_center_init(int i)
{
	ct_mdbsrtu_t *p = &ct[i].pa.mdbsrtu_s;
	char comidx_101[64]="";
	sprintf(comidx_101,"comidx_101%d", i+1);
	    char modbus_addr[64]="";
	sprintf(modbus_addr,"mdbsslid%d", i+1);
	p->comidx = atoi(nvram_safe_get(comidx_101));
	p->mdbsslid = atoi(nvram_safe_get(modbus_addr));
	
}

void multi_tcpsvr_center_init(int i)
{
	char wkmode[64]="";
	sprintf(wkmode,"wkmode%d", i+1);
	char listen_port[64]="";
	sprintf(listen_port,"listen_port%d", i+1);

	ct_tcp_trans_t * p = &ct[i].pa.tcp_trns;
	p->listen_port = atoi(nvram_safe_get(listen_port));
	p->wkmode = atoi(nvram_safe_get(wkmode));

	p->hrtintv = atoi(nvram_default_get("regst_intv", "60"));
	p->bShouldChkSvr = 0;
	p->hrttimeout = 0;
	p->login = 0;
	p->regsttimeout = 0;

	if(ct[i].proto==TRNS_PROTO_TCPSVR) {
		p->wkmode= 2;
	}

}

void multi_104_center_init(int i)
{
	ct_104_t *p = &ct[i].pa.p_104_s;
	char wkmode[64]="";
	sprintf(wkmode,"wkmode%d", i+1);
	char listen_port[64]="";
	sprintf(listen_port,"listen_port%d", i+1);
	char linkaddr[64]="";
	sprintf(linkaddr,"linkaddr%d", i+1);
	char linklen[64]="";
	sprintf(linklen,"linklen%d", i+1);
	char commlen[64]="";
	sprintf(commlen,"commlen%d", i+1);
	char resnlen[64]="";
	sprintf(resnlen,"resnlen%d", i+1);
	char infolen[64]="";
	sprintf(infolen,"infolen%d", i+1);
			
	p->wkmode = atoi(nvram_safe_get(wkmode));
	p->listen_port = atoi(nvram_safe_get(listen_port));
	p->linkaddr = atoi(nvram_safe_get(linkaddr));
	p->linklen = atoi(nvram_safe_get(linklen));
	p->commlen = atoi(nvram_safe_get(commlen));
	p->infolen = atoi(nvram_safe_get(infolen));
	p->resnlen= atoi(nvram_safe_get(resnlen));

	iec104_slave_init(&ct[i]);

}

void multi_101_center_init(int i)
{
	ct_101_t *p = &ct[i].pa.p_101_s;
	char comidx_101[64]="";
	sprintf(comidx_101,"comidx_101%d", i+1);
	char linkaddr[64]="";
	sprintf(linkaddr,"linkaddr%d", i+1);
	char linklen[64]="";
	sprintf(linklen,"linklen%d", i+1);
	char commlen[64]="";
	sprintf(commlen,"commlen%d", i+1);
	char resnlen[64]="";
	sprintf(resnlen,"resnlen%d", i+1);
	char infolen[64]="";
	sprintf(infolen,"infolen%d", i+1);
	char pubaddr[64]="";
	sprintf(pubaddr,"pubaddr%d", i+1);
	char listen_port[64]="";
	sprintf(listen_port,"listen_101port%d", i+1);
	char banlance[64]="";
	sprintf(banlance,"banlance%d", i+1);
	char trnsmode[64]="";
	sprintf(trnsmode,"trnsmode%d", i+1);
			
	p->comidx = atoi(nvram_safe_get(comidx_101));
	p->linkaddr = atoi(nvram_safe_get(linkaddr));
	p->linklen = atoi(nvram_safe_get(linklen));
	p->commlen = atoi(nvram_safe_get(commlen));
	p->infolen = atoi(nvram_safe_get(infolen));
	p->pubaddr= atoi(nvram_safe_get(pubaddr));
	p->listen_101port= atoi(nvram_safe_get(listen_port));
	p->banlance = atoi(nvram_safe_get(banlance));
	p->trnsmode = atoi(nvram_safe_get(trnsmode));
	p->pubaddr = atoi(nvram_safe_get(pubaddr));
	p->resnlen= atoi(nvram_safe_get(resnlen));

	iec101_slave_init_v25(&ct[i]);
			
}

void multi_ali_center_init(int i)
{
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,  "---");
	ct_ali_yun_t *p = &ct[i].pa.ali_s;
	int port = 6000+i+1;
	p->aliskfd = -1;
	char ali_report_cycle[64]="";
	sprintf(ali_report_cycle,"ali_report_cycle%d", i+1);
	char ali_subdev_check_cycle[64]="";
	sprintf(ali_subdev_check_cycle,"ali_subdev_check_cycle%d", i+1);
	char connect_type[64]="";
	sprintf(connect_type,"connect_type%d", i+1);
	char ali_datachange[64]="";
	sprintf(ali_datachange,"ali_datachange%d", i+1);

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,  "---");
	
	p->ali_report_cycle = atoi(nvram_safe_get(ali_report_cycle));
	p->ali_subdev_check_cycle = atoi(nvram_safe_get(ali_subdev_check_cycle));
	p->connect_type = atoi(nvram_safe_get(connect_type));
	p->ali_datachange = atoi(nvram_safe_get(ali_datachange));

	char ali_iot_mdbs[48]="";
	sprintf(ali_iot_mdbs, "ali_iot_mdbs%d", i+1);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,  "---");
	nvram_set("ali_iot_enable", "1");
	//system("startservice ali_iot_mdbs");
}
#if defined(HAVE_FF62500000003199_HTTP) || defined(HAVE_FF625110011401C5_HTTP)
#include "url_parser.h"
#endif
void multi_http_center_init(int i)
{
	char http_report_cycle[64]="",ser_remoteip[64]="",ser_remoteport[64]="";
	sprintf(http_report_cycle,"http_report_cycle%d", i+1);
	char store_mode[64]="";
	sprintf(store_mode,"store_mode%d", i+1);
	char datastore[64]="";
	sprintf(datastore,"datastore%d", i+1);
	char clear_data[64]="";
	sprintf(clear_data,"clear_data%d", i+1);
	ct[i].pa.mqtt_s.mqtt_keepalive=atoi(nvram_safe_get(http_report_cycle));
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "===============\n");
	ct_curl_t* curl_s = &ct[i].pa.curl_s;
	curl_s->http_report_cycle = atoi(nvram_safe_get(http_report_cycle));
#if defined(HAVE_FF3720200421ESEJ) || defined(HAVE_FF59202101221IBC)
	ct[i].pa.mqtt_s.datastore = atoi(nvram_safe_get(datastore));
	ct[i].pa.mqtt_s.store_mode = atoi(nvram_safe_get(store_mode));
	ct[i].pa.mqtt_s.clear_data = atoi(nvram_safe_get(clear_data));

	if(ct[i].pa.mqtt_s.datastore) 
    {
		ct[i].pa.mqtt_s.history_data.data = (char *)malloc(HISTORY_BUF_LEN);
		memset(ct[i].pa.mqtt_s.history_data.data, 0, HISTORY_BUF_LEN);
		ct[i].pa.mqtt_s.history_data.datalen = 0;
	}
    else 
    {
		ct[i].pa.mqtt_s.history_data.data = NULL;
		ct[i].pa.mqtt_s.history_data.datalen = 0;
	}
#ifdef HAVE_FF59202101221IBC
	ct[i].pa.mqtt_s.restoremsgflag = 0;
#endif
#endif
#ifdef HAVE_FF3720200314Q0LX
    char http_heart_cycle[64]="";
    sprintf(http_heart_cycle,"http_heart_cycle%d", i+1);
    curl_s->http_heart_cycle = atoi(nvram_safe_get(http_heart_cycle));
#endif
#ifdef HAVE_FF2820220530I7RW
	char mqtt_enc[64] = "", sslmode[64] = "";
	sprintf(mqtt_enc, "mqtt_enc%d", i + 1);
	sprintf(sslmode, "sslmode%d", i + 1);

	ct[i].pa.mqtt_s.mqtt_enc = atoi(nvram_safe_get(mqtt_enc));
	ct[i].pa.mqtt_s.sslmode = atoi(nvram_safe_get(sslmode));
	if (ct[i].pa.mqtt_s.mqtt_enc == 1)
	{
		common_int_ca_file_mul(i);
	}
#endif
#ifdef HAVE_FF6253300015819B_HTTP
	char http_appId[128] = "", http_appSecret[128] = "", http_sm4_key[128] = "", http_sm4_iv[128] = "";
	sprintf(http_appId, "http_appId%d", i+1);
	sprintf(http_appSecret, "http_appSecret%d", i+1);
	sprintf(http_sm4_key, "http_sm4_key%d", i+1);
	sprintf(http_sm4_iv, "http_sm4_iv%d", i+1);
	sprintf(curl_s->http_appId, nvram_safe_get(http_appId));
	sprintf(curl_s->http_appSecret, nvram_safe_get(http_appSecret));
	sprintf(curl_s->http_sm4_key, nvram_safe_get(http_sm4_key));
	sprintf(curl_s->http_sm4_iv, nvram_safe_get(http_sm4_iv));
	FF6253300015819B_remove_blank(curl_s->http_appId);
	FF6253300015819B_remove_blank(curl_s->http_appSecret);
	FF6253300015819B_remove_blank(curl_s->http_sm4_key);
	FF6253300015819B_remove_blank(curl_s->http_sm4_iv);
	nvram_set(http_appId, curl_s->http_appId);
	nvram_set(http_appSecret, curl_s->http_appSecret);
	nvram_set(http_sm4_key, curl_s->http_sm4_key);
	nvram_set(http_sm4_iv, curl_s->http_sm4_iv);
#endif

	sprintf(ser_remoteip,"ser_remoteip%d", i+1);
	sprintf(ser_remoteport,"ser_remoteport%d", i+1);
#if defined(HAVE_FF62500000003199_HTTP) || defined(HAVE_FF625110011401C5_HTTP)
	if(strstr(nvram_safe_get(ser_remoteip), "http") != NULL)
	{
		url_data_t *url_info = NULL;
		url_info = url_parse(nvram_safe_get(ser_remoteip));
		if (NULL == url_info)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "%s error..., exit!", ser_remoteip);
			exit(0);
		}
		url_data_inspect(url_info);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "herf:%s\n", nvram_safe_get(ser_remoteip));
		char *hostname = url_get_host(nvram_safe_get(ser_remoteip));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "hostname:%s\n", hostname);

		char *path = url_get_path(nvram_safe_get(ser_remoteip));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "path:%s\n", path);

		char *host = url_get_host(nvram_safe_get(ser_remoteip));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "host:%s\n", host);

		char *proto = url_get_protocol(nvram_safe_get(ser_remoteip));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "proto:%s\n", proto);

		char *auth = url_get_auth(nvram_safe_get(ser_remoteip));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "auth:%s\n", auth);

		char *search = url_get_search(nvram_safe_get(ser_remoteip));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "search:%s\n", search);

		char *hash = url_get_hash(nvram_safe_get(ser_remoteip));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "hash:%s\n", hash);

		char *query = url_get_query(nvram_safe_get(ser_remoteip));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "query:%s\n", query);

		char *port = url_get_port(nvram_safe_get(ser_remoteip));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "port:%s\n", port);
		sprintf(curl_s->url, host);
		sprintf(curl_s->port, port);
		sprintf(curl_s->path, path);
	}
	else
#endif
	// #if defined(HAVE_FF3720200421ESEJ)
	// 		//	http://opc.data-temflo.com/postdata
	// 		char trnspro[16]="";
	// 		sprintf(trnspro, "trnspro%d", i + 1);
	// 		if ((strstr(nvram_safe_get(ser_remoteip), "http") != NULL) && (atoi(nvram_safe_get(trnspro)) != TRNS_PROTO_HTTPS))
	// 		{

	// 			char *host = NULL;
	// 			char *path = NULL;
	// 			char *url_info = nvram_safe_get(ser_remoteip);
	// 			char *p1 = strstr(url_info, "http://");
	// 			if (p1)
	// 			{
	// 				// memset(curl_s->url, 0 ,strlen(curl_s->url));
	// 				// memset(curl_s->path, 0 ,strlen(curl_s->path));

	// 				p1 += strlen("http://");
	// 				APP_TRACE("p1:%s", p1);
	// 				char str1[64] = "";
	// 				strcpy(str1, p1);
	// 				char *host = strtok_r(str1, "/", &path);
	// 				if (host)
	// 					sprintf(curl_s->url, "%s", host);
	// 				if (path)
	// 					sprintf(curl_s->path, "%s", path);

	// 				APP_TRACE("[%s][%s][%d]host:%s", __FILE__, __FUNCTION__, __LINE__, curl_s->url);
	// 				APP_TRACE("[%s][%s][%d]path:%s", __FILE__, __FUNCTION__, __LINE__, curl_s->path);
	// 				APP_TRACE("[%s][%s][%d]port:%s", __FILE__, __FUNCTION__, __LINE__, nvram_safe_get(ser_remoteport));
	// 			}
	// 			sprintf(curl_s->port, nvram_safe_get(ser_remoteport));
	// 		}
	// 		else
	// #endif
	{
		sprintf(curl_s->url,nvram_safe_get(ser_remoteip));
		sprintf(curl_s->port,nvram_safe_get(ser_remoteport));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "========curl_s->url = %s=======\n", curl_s->url);
#ifdef HAVE_FF625110011401C5_HTTP
        char http_api[64] = "";
        sprintf(http_api,"http_api%d", i+1);
        sprintf(curl_s->path,nvram_safe_get(http_api));
#endif
	}
#ifdef HAVE_FF625110011401C5_HTTP
	char http_method[64] = "", http_token[64] = "";
	sprintf(http_method, "http_method%d", i + 1);
	sprintf(curl_s->method, nvram_safe_get(http_method));

	sprintf(http_token, "http_token%d", i + 1);
	sprintf(curl_s->http_token, nvram_safe_get(http_token));
#endif
#ifdef HAVE_FF00202408085TVK
	char http_device_type[65] = "", http_device_name[65] = "";
	sprintf(http_device_type, "http_device_type%d", i + 1);
	sprintf(http_device_name, "http_device_name%d", i + 1);

	sprintf(curl_s->http_device_type, nvram_safe_get(http_device_type));
	sprintf(curl_s->http_device_name, nvram_safe_get(http_device_name));
#endif
#if defined(HAVE_FF8720221208N4WX) || defined(HAVE_FF772000000629B4)
	char http_report_username[65] = "", http_report_password[65] = "", http_report_devid[65] = "", http_report_srvname[65] = "";
	sprintf(http_report_username, "http_report_username%d", i + 1);
	sprintf(http_report_password, "http_report_password%d", i + 1);
	sprintf(http_report_devid, "http_report_devid%d", i + 1);
	sprintf(http_report_srvname, "http_report_srvname%d", i + 1);

	sprintf(curl_s->http_report_username,	nvram_safe_get(http_report_username));
	sprintf(curl_s->http_report_password,	nvram_safe_get(http_report_password));
	sprintf(curl_s->http_report_devid,		nvram_safe_get(http_report_devid));
	sprintf(curl_s->http_report_srvname,	nvram_safe_get(http_report_srvname));
#endif
#ifdef HAVE_FF1220210311EDSU
	char eqpId[128] = "";
	sprintf(eqpId,"eqpId%d", i+1);
	sprintf(curl_s->eqpId, nvram_safe_get(eqpId));
	ct[i].pa.mqtt_s.datastore=atoi(nvram_safe_get(datastore));
	ct[i].pa.mqtt_s.store_mode=atoi(nvram_safe_get(store_mode));
	curl_s->datastore = atoi(nvram_safe_get(datastore));
	curl_s->store_mode = atoi(nvram_safe_get(store_mode));
	char ip[64] = "", port[10] = "", page[256] = "";
	custom_parse_url(nvram_safe_get(ser_remoteip), ip, port, page);
	sprintf(ct[i].pa.mqtt_s.m2msvrip, ip);
	sprintf(ct[i].pa.mqtt_s.m2msvrport, port);
	sprintf(ct[i].pa.mqtt_s.m2msvrpage, page);
	pthread_t taskfd;
	extern void *towencrane_http_history_thread(void *arg);
	int res = pthread_create(&taskfd, NULL, towencrane_http_history_thread, &ct[i]);
	if (res != 0)
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"create towencrane_http_history_thread fail.\n");
	}
	else
	{
		prctl(PR_SET_NAME, "towencrane_http_history");
	}
#elif HAVE_FF625110011401C5_HTTP
#else
	sprintf(ct[i].pa.mqtt_s.m2msvrip, nvram_safe_get(ser_remoteip));
#ifdef HAVE_FF3720200314Q0LX
    FF3720200314Q0LX_url_parse(ct[i].pa.mqtt_s.m2msvrip);
#endif
#endif			

}
#if defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
void multi_http_srv_center_init(int i)
{
    char listen_port[24]="";
    char http_username[64]="";
    char http_pswd[68]="";

    sprintf(listen_port, "listen_port%d", i+1);
    sprintf(http_username,"http_user%d", i+1);
    sprintf(http_pswd,"http_pswd%d", i+1);
    ct_curl_t* curl_s = &ct[i].pa.curl_s;
    sprintf(curl_s->port, nvram_safe_get(listen_port));
    sprintf(curl_s->http_username, nvram_safe_get(http_username));
    sprintf(curl_s->http_pswd, nvram_safe_get(http_pswd));
}
#endif
#ifdef HAVE_RESTFUL
void multi_restful_center_init(int i)
{
#ifdef HAVE_FF62511000824C6D
    char http_catalogue[128] = "";
	char reporttime[128] = "";
	sprintf(http_catalogue, "http_catalogue%d", i+1);
	sprintf(reporttime, "reporttime%d", i+1);
	sprintf(ct[i].pa.mqtt_s.http_catalogue, nvram_safe_get(http_catalogue));
	ct[i].pa.mqtt_s.reporttime=atoi(nvram_safe_get(reporttime));
	ct_curl_t* curl_s = &ct[i].pa.curl_s;
	sprintf(curl_s->http_catalogue, nvram_safe_get(http_catalogue));
	curl_s->reporttime = atoi(nvram_safe_get(reporttime));
	sprintf(curl_s->url, nvram_safe_get(ipstr));
	sprintf(curl_s->port, nvram_safe_get(portstr));
#else
    char conscience[128] = "";
	char deviceName[128] = "";
	char curlopt_timeout[64] = "";
	char restful_regisetr_cycle[64] = "";
	char restful_heart_cycle[64] = "";
	char restful_flow_cycle[64] = "";
	char restful_info_cycle[64] = "";

	sprintf(conscience, "conscience%d", i+1);
	sprintf(deviceName, "device_name%d", i+1);
	sprintf(curlopt_timeout, "curlopt_timeout%d", i+1);
	sprintf(restful_regisetr_cycle, "restful_register_cycle%d", i+1);
	sprintf(restful_heart_cycle, "restful_heart_cycle%d", i+1);
	sprintf(restful_flow_cycle, "restful_flow_cycle%d", i+1);
	sprintf(restful_info_cycle, "restful_info_cycle%d", i+1);

	sprintf(ct[i].pa.mqtt_s.conscience, nvram_safe_get(conscience));
	sprintf(ct[i].pa.mqtt_s.deviceName, nvram_safe_get(deviceName));
	ct[i].pa.mqtt_s.curlopt_timeout=atoi(nvram_safe_get(curlopt_timeout));
	ct[i].pa.mqtt_s.restful_regisetr_cycle=atoi(nvram_safe_get(restful_regisetr_cycle));
	ct[i].pa.mqtt_s.restful_heart_cycle=atoi(nvram_safe_get(restful_heart_cycle));
	ct[i].pa.mqtt_s.restful_flow_cycle=atoi(nvram_safe_get(restful_flow_cycle));
	ct[i].pa.mqtt_s.restful_info_cycle=atoi(nvram_safe_get(restful_info_cycle));
	sprintf(ct[i].pa.mqtt_s.m2msvrip, nvram_safe_get(ipstr));
	sprintf(ct[i].pa.mqtt_s.m2msvrport, nvram_safe_get(portstr));

	ct_curl_t* curl_s = &ct[i].pa.curl_s;
	sprintf(curl_s->conscience, nvram_safe_get(conscience));
	sprintf(curl_s->deviceName, nvram_safe_get(deviceName));
	curl_s->curlopt_timeout = atoi(nvram_safe_get(curlopt_timeout));
	curl_s->restful_regisetr_cycle = atoi(nvram_safe_get(restful_regisetr_cycle));
	curl_s->restful_heart_cycle = atoi(nvram_safe_get(restful_heart_cycle));
	curl_s->restful_flow_cycle = atoi(nvram_safe_get(restful_flow_cycle));
	curl_s->restful_info_cycle = atoi(nvram_safe_get(restful_info_cycle));
	sprintf(curl_s->url, nvram_safe_get(ipstr));
	sprintf(curl_s->port, nvram_safe_get(portstr));
#endif
}
#endif

int multi_mqtt_proto_match(int i)
{
	int proto = ct[i].proto;
	
	if(proto==TRNS_PROTO_MQTT_FF
        ||proto==TRNS_PROTO_FF_MQTT_NEW
        ||proto==TRNS_PROTO_BAIDU_IOT
        ||proto==TRNS_PROTO_MQTT_PUAOYUN
        ||proto==TRNS_PROTO_MQTT_TRNS
#ifdef HAVE_MQTT_ONENET
        ||proto==TRNS_PROTO_ONENET
        ||proto==TRNS_PROTO_ONENET_IOT
        ||proto==TRNS_PROTO_ONENET_STUDIO
#endif
#ifdef HAVE_FF62536000162198
        ||proto==TRNS_PROTO_ZHENG_BANG
#endif
#ifdef HAVE_FF62536000162198_2
        ||proto==TRNS_PROTO_ZHENG_BANG_YUN
#endif
#ifdef HAVE_GENYUN
        ||proto==TRNS_PROTO_GENYUN
#endif
#ifdef HAVE_FF6251100081521B
        ||proto==TRNS_PROTO_XASN
#endif
#ifdef HAVE_FF62533000243162
        ||proto==TRNS_PROTO_KANEDA
#endif
#ifdef HAVE_FF625410001196A0
        ||proto==TRNS_PROTO_MIXIOT
#endif
#ifdef HAVE_FF625420001837F4_YK
        ||proto==TRNS_PROTO_YK_MQTT
#endif
#ifdef HAVE_HUAWEI_IOTDA
        ||proto==TRNS_PROTO_HUAWEI_IOTDA
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
        ||proto==TRNS_PROTO_ALI_YUN
#endif
#ifdef HAVE_FF8520200404P0LL_2
        ||proto==TRNS_PROTO_SANYUN
#endif
#ifdef HAVE_ROMA_FF62537000140D17
        ||proto==TRNS_PROTO_ROMA
#endif
#ifdef HAVE_FF62542000125940
        ||proto==TRNS_PROTO_QLS_MQTT
#endif
#ifdef HAVE_FF6253300011388E
        ||proto==TRNS_PROTO_UNILINK
#endif
#ifdef HAVE_YFGW
	        ||proto==TRNS_PROTO_YFGW
#endif
#ifdef HAVE_FF62564000194A7B
        ||proto==TRNS_PROTO_KC
#endif
#ifdef HAVE_FF7980000009287F
        ||proto==TRNS_PROTO_ITALY_MQTT
#endif
#ifdef HAVE_FF722022052403YI
	||proto==TRNS_PROTO_MQTT_EDGE
#endif
#ifdef HAVE_FF625310012896D7_LIKONG
	||proto==TRNS_PROTO_LIKONG
#endif
#ifdef HAVE_FF7220200404H394_F3X26Q_GW
		||proto==TRNS_SP_MQTT
#endif
#ifdef HAVE_FF625350005989AD_G100
        ||proto==TRNS_PROTO_QZDX
#endif
#ifdef HAVE_FF9920221027C2KV
        ||proto==TRNS_PROTO_FZSW
#endif
#ifdef HAVE_FF6254400014381E
        ||proto==TRNS_PROTO_DQY
#endif
#ifdef HAVE_FF4020220713DNWO
		||proto==TRNS_PROTO_CUSTOM_MQTT
#endif
#ifdef HAVE_FF625310015053EB
		||proto==TRNS_PROTO_CTWING
#endif
#ifdef HAVE_FF62536000139F7C
		||proto==TRNS_PROTO_LKPT
#endif
#ifdef HAVE_FF6253100011046B
		|| proto == TRNS_PROTO_WPG_MQTT
#endif

#ifdef HAVE_FF1220210121KN7Q
		|| proto == TRNS_PROTO_MQTT_HM
#endif
#ifdef HAVE_CTWING_NEW
		|| proto == TRNS_PROTO_CTWING_NEW
#endif
#ifdef HAVE_FF9920230928Z1M9
		|| proto == TRNS_PROTO_MQTT_ZF
#endif
#ifdef HAVE_FF2220220408RFBP
		||proto==TRNS_PROTO_TXY
#endif
#ifdef HAVE_MQTT_CGY2
		||proto==TRNS_PROTO_CGY
#endif
#ifdef HAVE_FF62535000239393_FG100
	|| proto==TRNS_PROTO_YD_MQTT
#endif
#ifdef HAVE_FF1220210121KN7Q
        ||proto==TRNS_PROTO_MQTT_HM
#endif
#ifdef HAVE_FF3820230308VGNK
       ||proto==TRNS_PROTO_WZSW
#endif
#ifdef HAVE_GEN_YUN_V4
	||proto==TRNS_PROTO_GENYUN_V4
#endif
#ifdef HAVE_FF62531000190319_MQTT
		||proto==TRNS_PROTO_PANDA_MQTT
#endif
#ifdef HAVE_FF8520230417O8CI
		||proto==TRNS_PROTO_YSD_MQTT
#endif
#ifdef HAVE_FF625310004168A1_AKS
		||proto==TRNS_PROTO_AKS_MQTT
#endif
#ifdef HAVE_FF62532000562275_JETLINK
		||proto==TRNS_PROTO_JETLINKS
#endif
#ifdef HAVE_FF6253300015819B_MQTT
		||proto==TRNS_PROTO_IOT_MQTT
#endif
#ifdef HAVE_FF6253300015819B_AES
		||proto==TRNS_PROTO_AES_MQTT
#endif
#ifdef HAVE_FF625610001202D2_FNR200
		|| proto == TRNS_PROTO_ZTE_IP_SOLIDIFIED || proto == TRNS_PROTO_ZTE_VXLAN
#endif
#ifdef HAVE_FF3620220217P3WK
		|| proto == TRNS_PROTO_CY
#endif
			)
	{
		return 1;
	}
	return 0;
}

void multi_mqtt_center_init(int i)
{
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,  "chnsvr %d use ff mqtt ", i+1);

	char ipstr[128]="";
	char portstr[24]="";
	sprintf(ipstr, "ser_remoteip%d", i+1);
	sprintf(portstr, "ser_remoteport%d", i+1);

	int trnspro = ct[i].proto;

	pthread_mutex_init(&ct[i].pa.mqtt_s.history_data.mutex, NULL);
#ifdef HAVE_SMTGW_ITERATION
	rule_engine_push_init(&ct[i]);
#endif
	if (trnspro == TRNS_PROTO_MQTT_PUAOYUN)
	{
		ct[i].pa.mqtt_s.rgststat = 0;
		char mqttreport[64]="";
		sprintf(mqttreport,"mqttreport%d", i+1);
		ct[i].pa.mqtt_s.mqtt_keepalive=atoi(nvram_safe_get(mqttreport));
	}
    else 
    {
#ifdef HAVE_FF62535000239393_FG100
		char device_model_id[64]="";
		sprintf(device_model_id,"device_model_id%d", i+1);
		if(strlen(nvram_safe_get(device_model_id)) > 0)
		{
			strcpy(ct[i].pa.mqtt_s.device_model_id,  nvram_safe_get(device_model_id));
		}
		else
		{
			strcpy(ct[i].pa.mqtt_s.device_model_id,  "null");
		}
#endif
#ifdef HAVE_FF2620220721BP5V
		ct[i].svrchn = i + 1;
#endif
		char clientid[64]="";
		sprintf(clientid,"clientid%d", i+1);
#ifdef HAVE_FF62564000194A7B
		sprintf(ct[i].pa.mqtt_s.clientid,  "%s/%s_pc_win",  nvram_safe_get(clientid), nvram_safe_get("SN"));
#else
		if(strlen(nvram_safe_get(clientid)) > 0)
		{
			strcpy(ct[i].pa.mqtt_s.clientid,  nvram_safe_get(clientid));
		}
		else
		{
#ifdef HAVE_FF7980000009287F
            if(trnspro==TRNS_PROTO_ITALY_MQTT)
            {
                char cmd_str[64] = "nvram get et0macaddr_safe | awk -F \":\" '{printf $5 $6}'";
                char results[16] = "";
                my_system(cmd_str, results);
                sprintf(ct[i].pa.mqtt_s.clientid, "F3X26Q%s", results);
            }
#else
			strcpy(ct[i].pa.mqtt_s.clientid,  nvram_safe_get("SN"));
#endif
		}
#endif
#ifdef HAVE_HUAWEI_IOTDA
		char serviceid[64]="";
		sprintf(serviceid,"serviceid%d", i+1);
#ifdef HAVE_FF62536000187BD4
		char cmdtmp[2400] = "";
		int service_id_count = 0;
		strcpy(cmdtmp, nvram_safe_get(serviceid));
		char *wordlist = cmdtmp;
		char *token = strtok(wordlist, ",");

		while (token != NULL)
		{
			strcpy(ct[i].pa.mqtt_s.services_ids[service_id_count], token);
			service_id_count++;
			token = strtok(NULL, ",");
		}
		ct[i].pa.mqtt_s.servicesid_count = service_id_count;
#endif
		if(strlen(nvram_safe_get(serviceid)) > 0)
		{
			strcpy(ct[i].pa.mqtt_s.services_id,  nvram_safe_get(serviceid));
		}
#endif
		strcpy(ct[i].pa.mqtt_s.portstr,  nvram_safe_get(portstr));

		char mqtt_psk[64]="";
		sprintf(mqtt_psk,"mqtt_psk%d", i+1);
		char mqtt_psk_id[64]="";
		sprintf(mqtt_psk_id,"mqtt_psk_id%d", i+1);
		char mqtt_enc[64]="";
		sprintf(mqtt_enc,"mqtt_enc%d", i+1);
		char sslmode[64]="";
		sprintf(sslmode,"sslmode%d", i+1);
		char mqtt_username[64]="";
		sprintf(mqtt_username,"mqtt_username%d", i+1);
		char mqtt_pswd[64]="";
		sprintf(mqtt_pswd,"mqtt_pswd%d", i+1);
		char mqtt_pubtopic[64]="";
		sprintf(mqtt_pubtopic,"mqtt_pubtopic%d", i+1);
		char mqtt_subtopic[64]="";
		sprintf(mqtt_subtopic,"mqtt_subtopic%d", i+1);
		char mqtt_keepalive[64]="";
		sprintf(mqtt_keepalive,"mqtt_keepalive%d", i+1);
		char datachange[64]="";
		sprintf(datachange,"datachange%d", i+1);
		char maxnode[64]="";
		sprintf(maxnode,"maxnode%d", i+1);
		char store_mode[64]="";
		sprintf(store_mode,"store_mode%d", i+1);
		char datastore[64]="";
		sprintf(datastore,"datastore%d", i+1);
		char clear_data[64]="";
		sprintf(clear_data,"clear_data%d", i+1);
#ifdef HAVE_FF3620220217P3WK
		char multtopic_cnt[10] = "";
		char multtopic[128] = "";
		sprintf(multtopic_cnt, "topiccnt%d", i + 1);
		int cnt = atoi(nvram_safe_get(multtopic_cnt));
		APP_TRACE("[st]%s:%d", multtopic_cnt, cnt);
		ct[i].pa.mqtt_s.multopic_cnt = cnt;
		for (int ii = 0; ii < cnt; ii++)
		{
			sprintf(multtopic, "pub_topic%d%d", i + 1, ii);
			strcpy(ct[i].pa.mqtt_s.mult_topic[ii], nvram_safe_get(multtopic));
		}
#endif
		strcpy(ct[i].pa.mqtt_s.psk, nvram_safe_get(mqtt_psk));
		strcpy(ct[i].pa.mqtt_s.pskid, nvram_safe_get(mqtt_psk_id));
		ct[i].pa.mqtt_s.mqtt_enc=atoi(nvram_safe_get(mqtt_enc));
		ct[i].pa.mqtt_s.sslmode=atoi(nvram_safe_get(sslmode));
		ct[i].pa.mqtt_s.mqtt_keepalive=atoi(nvram_safe_get(mqtt_keepalive));
		ct[i].pa.mqtt_s.datachange_report=atoi(nvram_safe_get(datachange));
		ct[i].pa.mqtt_s.maxnode=atoi(nvram_safe_get(maxnode));
		ct[i].pa.mqtt_s.datastore=atoi(nvram_safe_get(datastore));
		ct[i].pa.mqtt_s.store_mode=atoi(nvram_safe_get(store_mode));
		ct[i].pa.mqtt_s.clear_data=atoi(nvram_safe_get(clear_data));
		ct[i].pa.mqtt_s.restoremsgflag=0;
		strcpy(ct[i].pa.mqtt_s.mqtt_username, nvram_safe_get(mqtt_username));
		strcpy(ct[i].pa.mqtt_s.mqtt_pswd, nvram_safe_get(mqtt_pswd));

#ifdef HAVE_FF3820220210PBUQ
		char costm_pubtopic[128];
		char tmp_sec_1[20] = "";
		char tmp_sec_2[20] = "";
		char tmp_sec_3[20] = "";
		char tmp_sec_4[20] = "";
		strcpy(costm_pubtopic, nvram_safe_get(mqtt_pubtopic));
		if (strstr(costm_pubtopic, "stateserver/iot/state"))
		{
			char *token;
			char *delimiter = "/";
			char *original = strdup(costm_pubtopic);
			token = strsep(&original, delimiter);
			int i = 1;
			while (token != NULL)
			{
				switch (i++)
				{
				case 1:
					strcpy(tmp_sec_1, token);
					break;
				case 2:
					strcpy(tmp_sec_2, token);
					break;
				case 3:
					strcpy(tmp_sec_3, token);
					break;
				case 4:
					strcpy(tmp_sec_4, token);
					break;
				}
				token = strsep(&original, delimiter);
			}

			if (strlen(tmp_sec_4) == 0)
			{
				if (strlen(nvram_safe_get(clientid)) > 0)
				{
					if (costm_pubtopic[strlen(costm_pubtopic) - 1] == '/')
					{
						strcat(costm_pubtopic, nvram_safe_get(clientid));
					}
					else
					{
						strcat(costm_pubtopic, "/");
						strcat(costm_pubtopic, nvram_safe_get(clientid));
					}
				}
				else
				{
					if (costm_pubtopic[strlen(costm_pubtopic) - 1] == '/')
					{
						strcat(costm_pubtopic, nvram_safe_get("SN"));
					}
					else
					{
						strcat(costm_pubtopic, "/");
						strcat(costm_pubtopic, nvram_safe_get("SN"));
					}
				}
			}
			nvram_set("FF3820220210PBUQ_topic_flag", "1");
		}
		else
		{
			nvram_set("FF3820220210PBUQ_topic_flag", "0");
		}

		strcpy(ct[i].pa.mqtt_s.subtopic, nvram_safe_get(mqtt_subtopic));
		strcpy(ct[i].pa.mqtt_s.pubtopic, costm_pubtopic);
		nvram_commit();
#elif defined(HAVE_FF625610001202D2_FNR200)
		char mqtt_groupid[64] = "";
		sprintf(mqtt_groupid, "mqtt_groupid%d", i + 1);
		char pub_topic[128] = "";
		char sub_topic[128] = "";

		if (ct[i].proto == TRNS_PROTO_ZTE_IP_SOLIDIFIED)
		{
			sprintf(pub_topic, "idservice/up/%s/%s", nvram_safe_get(mqtt_groupid), nvram_safe_get("imei"));
			sprintf(sub_topic, "idservice/down/%s/%s", nvram_safe_get(mqtt_groupid), nvram_safe_get("imei"));
			strcpy(ct[i].pa.mqtt_s.pubtopic, pub_topic);
			strcpy(ct[i].pa.mqtt_s.subtopic, sub_topic);
		}
		else if (ct[i].proto == TRNS_PROTO_ZTE_VXLAN)
		{
			sprintf(pub_topic, "vxlan/up/%s/%s", nvram_safe_get(mqtt_groupid), nvram_safe_get("imei"));
			sprintf(sub_topic, "vxlan/down/%s/%s", nvram_safe_get(mqtt_groupid), nvram_safe_get("imei"));
			strcpy(ct[i].pa.mqtt_s.pubtopic, pub_topic);
			strcpy(ct[i].pa.mqtt_s.subtopic, sub_topic);
			strcpy(ct[i].pa.mqtt_s.cpe_state, "ready");
			system("ff_vxlan stop");
		}

#else
#ifdef HAVE_FF0120230811IDRX
		char mqtt_writedatatopic[64] = "";
		sprintf(mqtt_writedatatopic, "mqtt_writedatatopic%d", i + 1);
		strcpy(ct[i].pa.mqtt_s.writedatatopic, nvram_safe_get(mqtt_writedatatopic));
#endif
		strcpy(ct[i].pa.mqtt_s.subtopic, nvram_safe_get(mqtt_subtopic));
		strcpy(ct[i].pa.mqtt_s.pubtopic, nvram_safe_get(mqtt_pubtopic));
#endif

#ifdef HAVE_FF2020211109ZZJ5
		FF2020211109ZZJ5_param_init(&ct[i]);
#endif
		if (ct[i].pa.mqtt_s.datastore)
		{
			ct[i].pa.mqtt_s.history_data.data = (char *)common_malloc(HISTORY_BUF_LEN);
			memset(ct[i].pa.mqtt_s.history_data.data, 0, HISTORY_BUF_LEN);
			ct[i].pa.mqtt_s.history_data.datalen = 0;
		}
        else 
        {
			ct[i].pa.mqtt_s.history_data.data = NULL;
			ct[i].pa.mqtt_s.history_data.datalen = 0;
		}
#ifdef HAVE_FF9020230208426O
		if(ct[i].proto==TRNS_PROTO_MQTT_FF)
		{
			char aes_encry[64]="";
			sprintf(aes_encry,"aes_encry%d", i+1);
			ct[i].pa.mqtt_s.aes_encry = atoi(nvram_safe_get(aes_encry));
			char accessKeyID[64]="";
			sprintf(accessKeyID,"accessKeyId%d", i+1);
			strcpy(ct[i].pa.mqtt_s.accessKeyID, nvram_safe_get(accessKeyID));
			char secretCode[64]="";
			sprintf(secretCode,"secretCode%d", i+1);
			strcpy(ct[i].pa.mqtt_s.secretCode, nvram_safe_get(secretCode));
			char userName[64]="";
			sprintf(userName,"username%d", i+1);
			strcpy(ct[i].pa.mqtt_s.userName, nvram_safe_get(userName));
			sprintf(ct[i].pa.mqtt_s.auth_reply, "platform/%s/common", ct[i].pa.mqtt_s.accessKeyID);
		}
#endif
#ifdef HAVE_FF6252100019923C_THINGSBOARD
		if(ct[i].proto==TRNS_PROTO_MQTT_FF)
		{
			uint8_t json_report_type[64]="";
			sprintf(json_report_type,"json_report_type%d", i+1);
			ct[i].pa.mqtt_s.json_report_type = atoi(nvram_safe_get(json_report_type));
		}
#endif

		if (ct[i].proto == TRNS_PROTO_FF_MQTT_NEW || ct[i].proto == TRNS_PROTO_MQTT_FF
#if defined(HAVE_FF4020220713DNWO) ||defined(HAVE_FF3620200214HPJL)
			|| ct[i].proto == TRNS_PROTO_CUSTOM_MQTT
#endif
#ifdef HAVE_FF62535000239393_FG100
		||ct[i].proto==TRNS_PROTO_YD_MQTT
#endif
#ifdef HAVE_FF6253100011046B
			|| ct[i].proto == TRNS_PROTO_WPG_MQTT
#endif
#ifdef HAVE_FF625310004168A1_AKS
			|| ct[i].proto == TRNS_PROTO_AKS_MQTT
#endif
#ifdef HAVE_FF6253300015819B_MQTT
			|| ct[i].proto==TRNS_PROTO_IOT_MQTT
#endif
#ifdef HAVE_FF6253300015819B_AES
			|| ct[i].proto==TRNS_PROTO_AES_MQTT
#endif
		) 
        {
			char usesn[64]="";
			sprintf(usesn,"usesn%d", i+1);
			char mutchange[64]="";
			sprintf(mutchange,"mutchange%d", i+1);
				
			ct[i].pa.mqtt_s.usesn=atoi(nvram_safe_get(usesn));
			ct[i].pa.mqtt_s.mutchange=atoi(nvram_safe_get(mutchange));
#ifdef HAVE_FF62533000172974
			ct_mqtt_t *p = &ct[i].pa.mqtt_s;
			char svrchkintv_str[32]="";
			sprintf(svrchkintv_str, "svrchkintv%d", i+1);
			p->svrchkintv = atoi(nvram_safe_get(svrchkintv_str));
			char svrchk[32]="";
			sprintf(svrchk, "svrchk%d", i+1);
			p->svrchken= atoi(nvram_safe_get(svrchk));
			p->svrchkintv_time = 0;
			nvram_unset("history_store");
			
#endif
#ifdef HAVE_FF6253300015819B_MQTT
			if (ct[i].proto == TRNS_PROTO_IOT_MQTT)
			{
				uint8_t sm4_key[128] = "", sm4_iv[128] = "";
				sprintf(sm4_key, "http_sm4_key%d", i+1);
				sprintf(sm4_iv, "http_sm4_iv%d", i+1);
				sprintf(ct[i].pa.mqtt_s.sm4_key, nvram_safe_get(sm4_key));
				sprintf(ct[i].pa.mqtt_s.sm4_iv, nvram_safe_get(sm4_iv));
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "ct[%d].pa.mqtt_s.sm4_key = %s", i, ct[i].pa.mqtt_s.sm4_key);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "ct[%d].pa.mqtt_s.sm4_iv = %s", i, ct[i].pa.mqtt_s.sm4_iv);
				FF6253300015819B_remove_blank(ct[i].pa.mqtt_s.sm4_key);
				FF6253300015819B_remove_blank(ct[i].pa.mqtt_s.sm4_iv);
				nvram_set(sm4_key, ct[i].pa.mqtt_s.sm4_key);
				nvram_set(sm4_iv, ct[i].pa.mqtt_s.sm4_iv);
				if(strlen(ct[i].pa.mqtt_s.subtopic) == 0)
			 	{
			 		sprintf(ct[i].pa.mqtt_s.subtopic, "FK_%s_SEND", nvram_safe_get("SN"));
					nvram_set(mqtt_subtopic, ct[i].pa.mqtt_s.subtopic);
			 	}
			}
#endif
#ifdef HAVE_FF6253300015819B_AES
			if (ct[i].proto == TRNS_PROTO_AES_MQTT)
			{
				uint8_t enterpriseId[128] = "", aesKey[128] = "", aesIv[128] = "";
				sprintf(enterpriseId, "enterpriseId%d", i+1);
				sprintf(aesKey, "aesKey%d", i+1);
				sprintf(ct[i].pa.mqtt_s.enterpriseId, nvram_safe_get(enterpriseId));
				sprintf(ct[i].pa.mqtt_s.aesKey, nvram_safe_get(aesKey));
				sprintf(ct[i].pa.mqtt_s.aesIv, nvram_safe_get(aesIv));
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "ct[%d].pa.mqtt_s.enterpriseId = %s", i, ct[i].pa.mqtt_s.enterpriseId);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "ct[%d].pa.mqtt_s.aesKey = %s", i, ct[i].pa.mqtt_s.aesKey);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "ct[%d].pa.mqtt_s.aesIv = %s", i, ct[i].pa.mqtt_s.aesIv);
				FF6253300015819B_remove_blank(ct[i].pa.mqtt_s.enterpriseId);
				FF6253300015819B_remove_blank(ct[i].pa.mqtt_s.aesKey);
				FF6253300015819B_remove_blank(ct[i].pa.mqtt_s.aesIv);
				nvram_set(enterpriseId, ct[i].pa.mqtt_s.enterpriseId);
				nvram_set(aesKey, ct[i].pa.mqtt_s.aesKey);
				nvram_set(aesIv, ct[i].pa.mqtt_s.aesIv);
			}
#endif
#ifdef HAVE_TURKISH
			time_t timenow;
			time(&timenow);
			
			char sInterval[32]="";
			sprintf(sInterval, "mqtt_interval%d", i+1);
			ct[i].pa.mqtt_s.interval = atoi(nvram_safe_get(sInterval));

			ct[i].pa.mqtt_s.last_interval = timenow;
#endif
#ifdef HAVE_FF052023111658JO
			char mqtt_siteName[64] = "", mqtt_siteType[64] = "", mqtt_deviceName[64] = "";
			char mqtt_deviceType[64] = "", mqtt_csu_type[64] = "";

			sprintf(mqtt_siteName, "mqtt_siteName%d", i + 1);
			strcpy(ct[i].pa.mqtt_s.mqtt_siteName, nvram_safe_get(mqtt_siteName));

			sprintf(mqtt_siteType, "mqtt_siteType%d", i + 1);
			strcpy(ct[i].pa.mqtt_s.mqtt_siteType, nvram_safe_get(mqtt_siteType));

			sprintf(mqtt_deviceName, "mqtt_deviceName%d", i + 1);
			strcpy(ct[i].pa.mqtt_s.mqtt_deviceName, nvram_safe_get(mqtt_deviceName));

			sprintf(mqtt_deviceType, "mqtt_deviceType%d", i + 1);
			strcpy(ct[i].pa.mqtt_s.mqtt_deviceType, nvram_safe_get(mqtt_deviceType));

			sprintf(mqtt_csu_type, "mqtt_csu_type%d", i + 1);
			strcpy(ct[i].pa.mqtt_s.mqtt_csu_type, nvram_safe_get(mqtt_csu_type));
#endif
			 char mqtt_heatbeattime[32]="";
			 sprintf(mqtt_heatbeattime,"mqtt_heatbeattime%d", i+1);
			strcpy(ct[i].pa.mqtt_s.mqtt_heatbeattime, nvram_safe_get(mqtt_heatbeattime));
#ifdef HAVE_FF6255000124101E
			if (ct[i].proto == TRNS_PROTO_MQTT_FF)
			{
				char mqtt_aename[64] = "";
				sprintf(mqtt_aename, "mqtt_aename%d", i + 1);
				strcpy(ct[i].pa.mqtt_s.mqtt_aename, nvram_safe_get(mqtt_aename));
				char mqtt_eventname[64] = "";
				sprintf(mqtt_eventname, "mqtt_eventname%d", i + 1);
				strcpy(ct[i].pa.mqtt_s.mqtt_eventname, nvram_safe_get(mqtt_eventname));

#ifdef HAVE_FF3920230828PADJ
				char send_data_time[64] = "";
				char mqtt_numtime[64] = "";
				sprintf(send_data_time, "send_data_time%d", i + 1);
				//	APP_TRACE("[%s] [%s] [%d]  send_data_time=%s  send_data_time=%s   i=%d",__FILE__,__func__,__LINE__,send_data_time,nvram_safe_get(send_data_time),i);
				strcpy(ct[i].pa.mqtt_s.send_data_time, nvram_safe_get(send_data_time));

				sprintf(mqtt_numtime, "mqtt_numtime%d", i + 1);
				ct[i].pa.mqtt_s.mqtt_numtime = atoi(nvram_safe_get(mqtt_numtime));
				// strcpy(ct[i].pa.mqtt_s.mqtt_numtime, nvram_safe_get(mqtt_numtime));
#endif
			}
#endif
		}
        else if(ct[i].proto==TRNS_PROTO_BAIDU_IOT) 
        {
#if 0      
		   char *p0;
		   char devID[128] = "";
		   p0=strchr(nvram_safe_get(mqtt_username), '/');
		    if(p0)
		    {
		        SMTGW_LOG(LOG_LEVEL_NORMAL, "devID = [%s]\n",p0+1);
				strcpy(devID, p0+1);
				APP_DUMP_BUFFER(strlen(devID), devID);
		    }
		    else
		    {
		        SMTGW_LOG(LOG_LEVEL_ERR, "devID Not Found!\n"); 
				sprintf(devID, "%s", nvram_safe_get(mqtt_username));
		    }
			sprintf(ct[i].pa.mqtt_s.pubtopic, "$baidu/iot/shadow/%s/update", devID);
			sprintf(ct[i].pa.mqtt_s.subtopic, "$baidu/iot/shadow/%s/delta", devID);
			#endif
		}
#ifdef HAVE_FF7220200404H394_F3X26Q_GW
	else if(ct[i].proto==TRNS_SP_MQTT) 
        {
			char usesn[64]="";
			sprintf(usesn,"usesn%d", i+1);
			char mutchange[64]="";
			sprintf(mutchange,"mutchange%d", i+1);
				
			ct[i].pa.mqtt_s.usesn=atoi(nvram_safe_get(usesn));
			ct[i].pa.mqtt_s.mutchange=atoi(nvram_safe_get(mutchange));
			 char mqtt_heatbeattime[32]="",mqtt_changetime[32]="",mqtt_changetime_enable[32]="";
			sprintf(mqtt_heatbeattime,"mqtt_heatbeattime%d", i+1);
			strcpy(ct[i].pa.mqtt_s.mqtt_heatbeattime, nvram_safe_get(mqtt_heatbeattime));
			sprintf(mqtt_changetime,"mqtt_changetime%d", i+1);
			strcpy(ct[i].pa.mqtt_s.mqtt_changetime, nvram_safe_get(mqtt_changetime));
			sprintf(mqtt_changetime_enable,"mqtt_changetime_enable%d", i+1);
			strcpy(ct[i].pa.mqtt_s.mqtt_changetime_enable, nvram_safe_get(mqtt_changetime_enable));
		}
#endif
#ifdef HAVE_FF722022052403YI
		else if(ct[i].proto==TRNS_PROTO_MQTT_EDGE) 
	        {
				 char mqtt_heatbeattime[32]="";
				sprintf(mqtt_heatbeattime,"mqtt_heatbeattime%d", i+1);
				strcpy(ct[i].pa.mqtt_s.mqtt_heatbeattime, nvram_safe_get(mqtt_heatbeattime));
		}
#endif
#ifdef HAVE_FF9920221027C2KV
		else if(ct[i].proto==TRNS_PROTO_FZSW) 
		{
			char sdataNum[64]="";
			sprintf(sdataNum,"dataNum%d", i+1);
			ct[i].pa.mqtt_s.sdataNum=atoi(nvram_safe_get(sdataNum));
		}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
        else if(ct[i].proto==TRNS_PROTO_ALI_YUN)
        {
            char ali_product_key[64]="";
            char ali_device_name[64]="";
            //char ali_report_cycle[64]="";
            char ali_custom_topic[64] = "";
            char connect_type[128] = "";
           // #if 0
            #ifdef HAVE_THREE_ELEMENTS
            char ali_product_secret[128]="";
            char ali_device_secret[128]="";
            char mqtt_enc[128] = "";
		char ali_RandomNum[128]="";
		char ali_connect_type[32]="";
		char mqtt_region[64]="";
		char mqtt_region_custom[64]="";
		//char mqtt_keepalive[64]="";
		//sprintf(mqtt_keepalive,"mqtt_keepalive%d", i+1);
#endif
		sprintf(ali_product_key,"ali_product_key%d", i+1);
		sprintf(ali_device_name,"ali_device_name%d", i+1);
		//sprintf(ali_report_cycle,"ali_report_cycle%d", i+1);
		sprintf(ali_custom_topic,"ali_custom_topic%d", i+1);
		sprintf(connect_type, "connect_type%d", i+1);
#ifdef HAVE_FF6253300015819B_ALI
#endif
#ifdef HAVE_THREE_ELEMENTS
		sprintf(mqtt_region_custom,"mqtt_region_custom%d", i+1);
		sprintf(mqtt_region,"mqtt_region%d", i+1);
		sprintf(ali_product_secret,"ali_product_secret%d", i+1);
		sprintf(ali_device_secret,"ali_device_secret%d", i+1);
		sprintf(mqtt_enc, "mqtt_enc%d", i+1);
		sprintf(ali_RandomNum, "ali_RandomNum%d", i+1);
		sprintf(ali_connect_type, "ali_connect_type%d", i+1);
#endif
		ct[i].pa.mqtt_s.ali = (ct_ali_iot_t *)malloc(sizeof(ct_ali_iot_t));
		if(!ct[i].pa.mqtt_s.ali)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "malloc fail, exit");
			exit(0);
		}
		ct_ali_iot_t *ali = ct[i].pa.mqtt_s.ali;
		//#if 0
#ifdef HAVE_THREE_ELEMENTS
		if(nvram_match(ali_connect_type,"0"))
		{
			//ct[i].pa.mqtt_s.mqtt_keepalive=atoi(nvram_safe_get(mqtt_keepalive));
	           // ct[i].pa.mqtt_s.mqtt_keepalive=atoi(nvram_safe_get(ali_report_cycle));
            memset(ct[i].ip, 0, sizeof(ct[i].ip));

			#ifdef HAVE_FF6253300015819B_ALI
            sprintf(ct[i].ip, "%s", nvram_safe_get(ipstr));
			#else
			if(nvram_match(mqtt_region, "0"))
				sprintf(ct[i].ip, "%s.iot-as-mqtt.cn-shanghai.aliyuncs.com", nvram_safe_get(ali_product_key));
			else if(nvram_match(mqtt_region, "1"))
				sprintf(ct[i].ip, "%s.iot-as-mqtt.cn-shenzhen.aliyuncs.com", nvram_safe_get(ali_product_key));
			else if(nvram_match(mqtt_region, "2"))
				sprintf(ct[i].ip, "%s.iot-as-mqtt.cn-beijing.aliyuncs.com", nvram_safe_get(ali_product_key));
			else
				sprintf(ct[i].ip, "%s.iot-as-mqtt.%s.aliyuncs.com", nvram_safe_get(ali_product_key), nvram_safe_get(mqtt_region_custom));
			#endif
            memset(ct[i].pa.mqtt_s.mqtt_username, 0, sizeof(ct[i].pa.mqtt_s.mqtt_username));
            sprintf(ct[i].pa.mqtt_s.mqtt_username, "%s&%s", nvram_safe_get(ali_device_name), nvram_safe_get(ali_product_key));
            int ret = Ali_Iot_Get_Token(i+1);
            unsigned char token[256] = "";
            sprintf(token, "%s", nvram_safe_get("aliyun_token"));
            memset(ct[i].pa.mqtt_s.mqtt_pswd, 0, sizeof(ct[i].pa.mqtt_s.mqtt_pswd));
				
			#ifdef HAVE_FF6253300015819B_ALI
			strtobig(token);
			#endif
            strcpy(ct[i].pa.mqtt_s.mqtt_pswd, token);
            memset(ct[i].pa.mqtt_s.clientid, 0, sizeof(ct[i].pa.mqtt_s.clientid));
            if(ret == 1)
            {
	            		sprintf(ct[i].pa.mqtt_s.clientid, "%s|securemode=3,signmethod=hmacmd5|", nvram_safe_get(ali_RandomNum));
	                //sprintf(ct[i].pa.mqtt_s.clientid, "%s|securemode=3,signmethod=hmacmd5|", "12345");
            }
            else if(ret == 2)
            {
	            		sprintf(ct[i].pa.mqtt_s.clientid, "%s|securemode=3,signmethod=hmacsha1|", nvram_safe_get(ali_RandomNum));
	                //sprintf(ct[i].pa.mqtt_s.clientid, "%s|securemode=3,signmethod=hmacsha1|", "12345");
	            }
            }
            #endif
            sprintf(ali->property_post, "/sys/%s/%s/thing/event/property/post", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
            sprintf(ali->property_post_reply, "/sys/%s/%s/thing/event/property/post_reply", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
            sprintf(ali->property_set, "/sys/%s/%s/thing/service/property/set", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
            sprintf(ali->property_set_reply, "/sys/%s/%s/thing/service/property/set_reply", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
            ali->ali_custom_topic = 0;
            if(nvram_match(ali_custom_topic, "1"))
            {
                char ali_custom_pubtopic[64] = "";
                char ali_custom_subtopic[64] = "";
                sprintf(ali_custom_pubtopic,"ali_custom_pubtopic%d", i+1);
                sprintf(ali_custom_subtopic,"ali_custom_subtopic%d", i+1);
                ali->ali_custom_topic = 1;
                sprintf(ali->custom_pubtopic, "/%s/%s/user/%s", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name), nvram_safe_get(ali_custom_pubtopic));
                sprintf(ali->custom_subtopic, "/%s/%s/user/%s", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name), nvram_safe_get(ali_custom_subtopic));
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------ct[%d].pa.mqtt_s.custom_pubtopic = %s\n", i, ali->custom_pubtopic);
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------ct[%d].pa.mqtt_s.custom_subtopic = %s\n", i, ali->custom_subtopic);
            }
            
            if(nvram_match(connect_type, "1"))
            {
                sprintf(ali->property_pack_post, "/sys/%s/%s/thing/event/property/pack/post", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->property_pack_post_reply, "/sys/%s/%s/thing/event/property/pack/post_reply", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->sub_register, "/sys/%s/%s/thing/sub/register", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->sub_register_reply, "/sys/%s/%s/thing/sub/register_reply", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->topo_change, "/sys/%s/%s/thing/topo/change", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->topo_get, "/sys/%s/%s/thing/topo/get", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->topo_get_reply, "/sys/%s/%s/thing/topo/get_reply", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->topo_add, "/sys/%s/%s/thing/topo/add", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->topo_add_reply, "/sys/%s/%s/thing/topo/add_reply", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->topo_delete, "/sys/%s/%s/thing/topo/delete", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->topo_delete_reply, "/sys/%s/%s/thing/topo/delete_reply", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->login, "/ext/session/%s/%s/combine/login", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->login_reply, "/ext/session/%s/%s/combine/login_reply", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->logout, "/ext/session/%s/%s/combine/logout", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                sprintf(ali->logout_reply, "/ext/session/%s/%s/combine/logout_reply", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                //sprintf(ct[i].pa.mqtt_s.batch_login, "/ext/session/%s/%s/combine/batch_login", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
                //sprintf(ct[i].pa.mqtt_s.batch_login_reply, "/ext/session/%s/%s/combine/batch_login_reply", nvram_safe_get(ali_product_key), nvram_safe_get(ali_device_name));
            }
        }
#endif
#ifdef HAVE_FF2220220408RFBP
		else if(ct[i].proto==TRNS_PROTO_TXY)
		{
			char dynreg[64]="";
			char ali_product_ID[64]="";
			char ali_device_name[64]="";
			char ali_report_cycle[64]="";
			char connect_type[128] = "";
			char ali_device_secret[128]="";
			char mqtt_enc[128] = "";
			char devicekey[64] = "";

			sprintf(dynreg,"dynreg%d", i+1);
			sprintf(ali_product_ID,"ali_product_key%d", i+1);
			sprintf(ali_device_name,"ali_device_name%d", i+1);
			sprintf(mqtt_keepalive,"mqtt_keepalive%d", i+1);
			sprintf(connect_type, "connect_type%d", i+1);
			sprintf(ali_device_secret,"ali_device_secret%d", i+1);
			sprintf(mqtt_enc, "ali_encytype%d", i+1);
			sprintf(devicekey, "txy_devicekey%d", i+1);

			ct[i].pa.mqtt_s.ali = (ct_ali_iot_t *)malloc(sizeof(ct_ali_iot_t));
			if(!ct[i].pa.mqtt_s.ali)
			{
				DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "malloc fail, exit");
				exit(0);
			}
			ct_ali_iot_t *ali = ct[i].pa.mqtt_s.ali;
			if(nvram_match(ali_device_name, ""))
			{
				uint8_t serialnum[128] = "";
				sprintf(serialnum, nvram_safe_get("SN"));
				nvram_set(ali_device_name, serialnum);
			}
			if(nvram_match(dynreg, "1"))
			{
				char ali_product_secret[64]="";
				sprintf(ali_product_secret, "ali_product_secret%d", i+1);
				while(1)
				{
					if(0 == Tengxunyun_http_post(0, &ct[i], 
						atoi(nvram_safe_get(mqtt_enc)), 
						nvram_safe_get(ali_product_ID), 
						nvram_safe_get(ali_device_name), 
						nvram_safe_get(ali_product_secret),
						nvram_safe_get(ali_device_secret)))
					{
						break;
					}
					sleep(5);
				}
			}
			ct[i].pa.mqtt_s.mqtt_keepalive=atoi(nvram_safe_get(mqtt_keepalive));
			if(strlen(ct[i].ip) == 0 || !strcasestr(ct[i].ip, ".com"))
			{
				memset(ct[i].ip, 0, sizeof(ct[i].ip));
				sprintf(ct[i].ip, "%s.iotcloud.tencentdevices.com", nvram_safe_get(ali_product_ID));
				nvram_set(ipstr, ct[i].ip);
			}
			memset(ct[i].pa.mqtt_s.mqtt_username, 0, sizeof(ct[i].pa.mqtt_s.mqtt_username));
			char tengxunyun_year[64]="";
			sprintf(tengxunyun_year, "tengxunyun_year%d", i+1);
			char tengxunyun_mon[64]="";
			sprintf(tengxunyun_mon, "tengxunyun_mon%d", i+1);
			char tengxunyun_day[64]="";
			sprintf(tengxunyun_day, "tengxunyun_day%d", i+1);
			char tengxunyun_hour[64]="";
			sprintf(tengxunyun_hour, "tengxunyun_hour%d", i+1);
			char tengxunyun_min[64]="";
			sprintf(tengxunyun_min, "tengxunyun_min%d", i+1);
			char tengxunyun_sec[64]="";
			sprintf(tengxunyun_sec, "tengxunyun_sec%d", i+1);
			int tengxunyun_closetime = Tengxunyun_Iot_Mktime(atoi(nvram_safe_get(tengxunyun_year)), 
				atoi(nvram_safe_get(tengxunyun_mon)), 
				atoi(nvram_safe_get(tengxunyun_day)), 
				atoi(nvram_safe_get(tengxunyun_hour)), 
				atoi(nvram_safe_get(tengxunyun_min)), 
				atoi(nvram_safe_get(tengxunyun_sec)));	
			sprintf(ct[i].pa.mqtt_s.mqtt_username, "%s%s;12010126;%d;%d", nvram_safe_get(ali_product_ID), nvram_safe_get(ali_device_name), rand(), tengxunyun_closetime);
			uint8_t token[256] = "";
			int ret = Tengxunyun_Get_Token(i+1, atoi(nvram_safe_get(mqtt_enc)), ct[i].pa.mqtt_s.mqtt_username, nvram_safe_get(ali_device_secret), token);
			memset(ct[i].pa.mqtt_s.mqtt_pswd, 0, sizeof(ct[i].pa.mqtt_s.mqtt_pswd));
			if(atoi(nvram_safe_get(mqtt_enc)) == 1)
			{
				sprintf(ct[i].pa.mqtt_s.mqtt_pswd, "%s;%s", token, "hmacsha1");
			}
			else if(atoi(nvram_safe_get(mqtt_enc)) == 2)
			{
				sprintf(ct[i].pa.mqtt_s.mqtt_pswd, "%s;%s", token, "hmacsha256");
			}
			sprintf(ct[i].pa.mqtt_s.devicekey, nvram_safe_get(devicekey));
			memset(ct[i].pa.mqtt_s.clientid, 0, sizeof(ct[i].pa.mqtt_s.clientid));
			sprintf(ct[i].pa.mqtt_s.clientid, "%s%s", nvram_safe_get(ali_product_ID), nvram_safe_get(ali_device_name));
			sprintf(ali->property_post, "$thing/up/property/%s/%s", nvram_safe_get(ali_product_ID), nvram_safe_get(ali_device_name));
			sprintf(ali->property_set, "$thing/down/property/%s/%s", nvram_safe_get(ali_product_ID), nvram_safe_get(ali_device_name));
			sprintf(ct[i].pa.mqtt_s.pubtopic, "$thing/up/property/%s/%s", nvram_safe_get(ali_product_ID), nvram_safe_get(ali_device_name));
			ali->ali_custom_topic = 0;
			
			if(nvram_match(connect_type, "1"))
			{
				sprintf(ali->property_pack_post, "/sys/%s/%s/thing/event/property/pack/post", nvram_safe_get(ali_product_ID), nvram_safe_get(ali_device_name));
				sprintf(ali->property_pack_post_reply, "/sys/%s/%s/thing/event/property/pack/post_reply", nvram_safe_get(ali_product_ID), nvram_safe_get(ali_device_name));
				sprintf(ali->operation, "$gateway/operation/%s/%s", nvram_safe_get(ali_product_ID), nvram_safe_get(ali_device_name));
				sprintf(ali->operation_reply, "$gateway/operation/result/%s/%s", nvram_safe_get(ali_product_ID), nvram_safe_get(ali_device_name));
			}
		}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
		else if(ct[i].proto==TRNS_PROTO_JETLINKS)
		{
			char productId[64]="";
			char secureId[64]="";
			char secureKey[64]="";
			char mqtt_keepalive[64]="";
			char connect_type[128] = "";

			sprintf(productId,"productId%d", i+1);
			sprintf(secureId,"secureId%d", i+1);
			sprintf(secureKey,"secureKey%d", i+1);
			sprintf(mqtt_keepalive,"mqtt_keepalive%d", i+1);
			sprintf(connect_type, "connect_type%d", i+1);

			ct[i].pa.mqtt_s.ali = (ct_ali_iot_t *)malloc(sizeof(ct_ali_iot_t));
			if(!ct[i].pa.mqtt_s.ali)
			{
				DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "malloc fail, exit");
				exit(0);
			}
			ct_ali_iot_t *ali = ct[i].pa.mqtt_s.ali;
			ct[i].pa.mqtt_s.mqtt_keepalive=atoi(nvram_safe_get(mqtt_keepalive));
			memset(ct[i].pa.mqtt_s.mqtt_username, 0, sizeof(ct[i].pa.mqtt_s.mqtt_username));
			int nowtime = time(0)-28800;
			uint8_t now_time[32] = "";
			sprintf(now_time, "%d000", nowtime);
			sprintf(ct[i].pa.mqtt_s.mqtt_username, "%s|%s", nvram_safe_get(secureId), now_time);
			memset(ct[i].pa.mqtt_s.mqtt_pswd, 0, sizeof(ct[i].pa.mqtt_s.mqtt_pswd));
			uint8_t token[256] = "";
			FF62532000562275_JETLINK_get_token(nvram_safe_get(secureId), now_time, nvram_safe_get(secureKey), token);
			sprintf(ct[i].pa.mqtt_s.mqtt_pswd, "%s", token);
			sprintf(ct[i].pa.mqtt_s.productId, "%s", nvram_safe_get(productId));
			sprintf(ct[i].pa.mqtt_s.secureId, "%s", nvram_safe_get(secureId));
			sprintf(ct[i].pa.mqtt_s.read_topic, "/%s/%s/properties/read", ct[i].pa.mqtt_s.productId, ct[i].pa.mqtt_s.clientid);
			sprintf(ct[i].pa.mqtt_s.write_topic, "/%s/%s/properties/write", ct[i].pa.mqtt_s.productId, ct[i].pa.mqtt_s.clientid);
			sprintf(ct[i].pa.mqtt_s.invoke_topic, "/%s/%s/function/invoke", ct[i].pa.mqtt_s.productId, ct[i].pa.mqtt_s.clientid);
			sprintf(ct[i].pa.mqtt_s.firmware_topic, "/%s/%s/firmware/upgrade", ct[i].pa.mqtt_s.productId, ct[i].pa.mqtt_s.clientid);
		}
#endif

#ifdef HAVE_FF6253300011388E
        else if(ct[i].proto==TRNS_PROTO_UNILINK)
        {
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------\n");
            ct[i].pa.mqtt_s.ali = (ct_ali_iot_t *)malloc(sizeof(ct_ali_iot_t));
            if(!ct[i].pa.mqtt_s.ali)
            {
                DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "malloc fail, exit");
                exit(0);
            }
            ct_ali_iot_t *ali = ct[i].pa.mqtt_s.ali;
            int ret = Unilink_Get_Token(&ct[i]);
        }
#endif
#ifdef HAVE_FF8520230417O8CI
		else if ( trnspro == TRNS_PROTO_YSD_MQTT )
		{
			sprintf(ct[i].pa.mqtt_s.moinitor, "mqtt/moinitor/%s", ct[i].pa.mqtt_s.clientid);
		}
#endif
#ifdef HAVE_YFGW
		else if(ct[i].proto==TRNS_PROTO_YFGW)
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------\n");
			int ret = FYGW_Get_Token(&ct[i]);
		}
#endif
#ifdef HAVE_MQTT_ONENET
		else if(ct[i].proto==TRNS_PROTO_ONENET)
		{
			char onenet_productid[64]="";
			sprintf(onenet_productid,"onenet_productid%d", i+1);
			memset(ct[i].pa.mqtt_s.mqtt_username, 0, sizeof(ct[i].pa.mqtt_s.mqtt_username));
			strcpy(ct[i].pa.mqtt_s.mqtt_username, nvram_safe_get(onenet_productid));

			char onenet_deviceid[64]="";
			sprintf(onenet_deviceid,"onenet_deviceid%d", i+1);
			memset(ct[i].pa.mqtt_s.clientid, 0, sizeof(ct[i].pa.mqtt_s.clientid));
			strcpy(ct[i].pa.mqtt_s.clientid,  nvram_safe_get(onenet_deviceid));
			char onenet_authinfo[256]="";
			sprintf(onenet_authinfo,"onenet_authinfo%d", i+1);
			memset(ct[i].pa.mqtt_s.mqtt_pswd, 0, sizeof(ct[i].pa.mqtt_s.mqtt_pswd));
			strcpy(ct[i].pa.mqtt_s.mqtt_pswd, nvram_safe_get(onenet_authinfo));

			memset(ct[i].pa.mqtt_s.pubtopic, 0, sizeof(ct[i].pa.mqtt_s.pubtopic));
			sprintf(ct[i].pa.mqtt_s.pubtopic, "$dp");

			memset(ct[i].pa.mqtt_s.subtopic, 0, sizeof(ct[i].pa.mqtt_s.subtopic));
			sprintf(ct[i].pa.mqtt_s.subtopic, "/creq/cmduuid");

			char reporttype[256]="";
			sprintf(reporttype,"reporttype%d", i+1);
			ct[i].pa.mqtt_s.onenet_reporttype = atoi(nvram_safe_get(reporttype));
		}
		else if(ct[i].proto==TRNS_PROTO_ONENET_IOT
            ||ct[i].proto==TRNS_PROTO_ONENET_STUDIO)
		{
			char onenet_productid[64]="";
			sprintf(onenet_productid,"onenet_productid%d", i+1);
			memset(ct[i].pa.mqtt_s.mqtt_username, 0, sizeof(ct[i].pa.mqtt_s.mqtt_username));
			strcpy(ct[i].pa.mqtt_s.mqtt_username, nvram_safe_get(onenet_productid));

			char onenet_deviceid[64]="";
			sprintf(onenet_deviceid,"onenet_deviceid%d", i+1);
			memset(ct[i].pa.mqtt_s.clientid, 0, sizeof(ct[i].pa.mqtt_s.clientid));
			if(ct[i].proto==TRNS_PROTO_ONENET_STUDIO)
			{
				char registtype[64]="";
				sprintf(registtype,"registtype%d", i+1);
				if(nvram_match(registtype, "1"))
				{
					if(strlen(nvram_safe_get("imei")) >= 15)
					{
						strcpy(ct[i].pa.mqtt_s.clientid,  nvram_safe_get("imei"));
					}
				}
				else
				{
					char productname[128]="";
					sprintf(productname,"productname%d", i+1);
					strcpy(ct[i].pa.mqtt_s.clientid,  nvram_safe_get(productname));
				}
                char connect_type[128] = "";
                sprintf(connect_type, "connect_type%d", i+1);
                if(nvram_match(connect_type, "1"))
                {
                    ct[i].pa.mqtt_s.ali = (ct_ali_iot_t *)malloc(sizeof(ct_ali_iot_t));
                    if(!ct[i].pa.mqtt_s.ali)
                    {
                        DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "malloc fail, exit");
                        exit(0);
                    }
                    ct_ali_iot_t *ali = ct[i].pa.mqtt_s.ali;
                    sprintf(ali->property_pack_post, "$sys/%s/%s/thing/pack/post", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->property_pack_post_reply, "$sys/%s/%s/thing/pack/post/reply", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    //sprintf(ali->topo_change, "$sys/%s/%s/thing/sub/topo/change", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    //sprintf(ali->topo_change_reply, "$sys/%s/%s/thing/sub/topo/change/reply", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->topo_get, "$sys/%s/%s/thing/sub/topo/get", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->topo_get_reply, "$sys/%s/%s/thing/sub/topo/get/reply", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->topo_add, "$sys/%s/%s/thing/sub/topo/add", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->topo_add_reply, "$sys/%s/%s/thing/sub/topo/add/reply", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->topo_delete, "$sys/%s/%s/thing/sub/topo/delete", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->topo_delete_reply, "$sys/%s/%s/thing/sub/topo/delete/reply", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->login, "$sys/%s/%s/thing/sub/login", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->login_reply, "$sys/%s/%s/thing/sub/login/reply", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->logout, "$sys/%s/%s/thing/sub/logout", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->logout_reply, "$sys/%s/%s/thing/sub/logout/reply", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->property_get, "$sys/%s/%s/thing/sub/property/get", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->property_get_reply, "$sys/%s/%s/thing/sub/property/get_reply", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->property_set, "$sys/%s/%s/thing/sub/property/set", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                    sprintf(ali->property_set_reply, "$sys/%s/%s/thing/sub/property/set_reply", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
                }
			}
			else
			{
				strcpy(ct[i].pa.mqtt_s.clientid,  nvram_safe_get(onenet_deviceid));
			}
			if(strlen(ct[i].pa.mqtt_s.clientid) > 1)
			{
				memset(ct[i].pa.mqtt_s.pubtopic, 0, sizeof(ct[i].pa.mqtt_s.pubtopic));
				sprintf(ct[i].pa.mqtt_s.pubtopic, "$sys/%s/%s/thing/property/post", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
				memset(ct[i].pa.mqtt_s.subtopic, 0, sizeof(ct[i].pa.mqtt_s.subtopic));
				sprintf(ct[i].pa.mqtt_s.subtopic, "$sys/%s/%s/thing/property/post/reply", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
				memset(ct[i].pa.mqtt_s.settopic, 0, sizeof(ct[i].pa.mqtt_s.settopic));
				sprintf(ct[i].pa.mqtt_s.settopic, "$sys/%s/%s/thing/property/set", ct[i].pa.mqtt_s.mqtt_username, ct[i].pa.mqtt_s.clientid);
				unsigned char token[256] = "";
				Onenet_Iot_Get_Token(i+1, ct[i].proto);
				sprintf(token, "%s", nvram_safe_get("onenet_token"));
				memset(ct[i].pa.mqtt_s.mqtt_pswd, 0, sizeof(ct[i].pa.mqtt_s.mqtt_pswd));
				strcpy(ct[i].pa.mqtt_s.mqtt_pswd, token);
			}
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------\n");
		}
#endif
#ifdef HAVE_FF62536000162198
		else if(ct[i].proto==TRNS_PROTO_ZHENG_BANG)
		{
			char box_name[256]="", hrt_data[256]="", hrt_hex[8]="";
			sprintf(box_name,"boxname%d", i+1);
			sprintf(hrt_data,"hrt%d", i+1);
			sprintf(hrt_hex,"hrt_hex%d", i+1);
			ct[i].pa.mqtt_s.hrt_hex_able = nvram_default_get(hrt_hex, "0");

			sprintf(ct[i].pa.mqtt_s.box_name, "%s", nvram_safe_get(box_name));
			if(nvram_match(hrt_hex, "1"))
				ct[i].pa.mqtt_s.hrt_hex_len= mult_StringToHexGroup(ct[i].pa.mqtt_s.hrt_data, nvram_safe_get(hrt_data), strlen(nvram_safe_get(hrt_data)));
			else
				sprintf(ct[i].pa.mqtt_s.hrt_data, "%s", nvram_safe_get(hrt_data));

			memset(ct[i].pa.mqtt_s.pubtopic, 0, 64);
			sprintf(ct[i].pa.mqtt_s.pubtopic, "dev/client/data/%s", nvram_safe_get(box_name));
		}
#endif
#ifdef HAVE_FF8520200404P0LL_2
		else if(ct[i].proto==TRNS_PROTO_SANYUN)
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------\n");
            extern void *Public_Sanyun_Get_FPing_Ms();
			pthread_t Task_fms;
			int ret = pthread_create(&Task_fms, NULL, Public_Sanyun_Get_FPing_Ms, NULL);
			if (ret != 0)
			{
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"create Public_Sanyun_Get_FPing_Ms fail.\n");
			}
            extern void *Public_Sanyun_Get_Ping_Ms();
			pthread_t Task_ms;
			ret = pthread_create(&Task_ms, NULL, Public_Sanyun_Get_Ping_Ms, NULL);
			if (ret != 0)
			{
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"create Public_Sanyun_Get_Ping_Ms fail.\n");
			}
            extern void *Public_Get_Ifstat_MBps();
			pthread_t Task_mbps;
			ret = pthread_create(&Task_mbps, NULL, Public_Get_Ifstat_MBps, NULL);
			if (ret != 0)
			{
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"create Public_Get_Ifstat_MBps fail.\n");
			}
			extern void *iftop_get_Bps();
			pthread_t Task_iftop;
			ret = pthread_create(&Task_iftop, NULL, iftop_get_Bps, NULL);
			if (ret != 0)
			{
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"create iftop_get_Bps fail.\n");
			}
			char sanyun_mqtt_num_pre[128]="",devid[256] = "";
			sprintf(sanyun_mqtt_num_pre,"sanyun_mqtt_num_pre%d", i+1);
			sprintf(devid, "%s%s", nvram_default_get(sanyun_mqtt_num_pre, "CP800_"), nvram_default_get("SN", "8888888"));
			memset(ct[i].pa.mqtt_s.clientid, 0, sizeof(ct[i].pa.mqtt_s.clientid));
			strcpy(ct[i].pa.mqtt_s.clientid, devid);
			sprintf(ct[i].pa.mqtt_s.devinfo_rsqt_subtopic, "v1/camera/info/cloud2device/%s", devid);
			sprintf(ct[i].pa.mqtt_s.devinfo_resp_pubtopic, "v1/camera/info/device2cloud");
			sprintf(ct[i].pa.mqtt_s.ver_send_subtopic, "v1/camera/soft/cloud2device/%s", devid);
			sprintf(ct[i].pa.mqtt_s.progress_send_pubtopic, "v1/camera/soft/device2cloud");
			sprintf(ct[i].pa.mqtt_s.log_rqst_subtopic, "v1/camera/log/cloud2device/%s", devid);
			sprintf(ct[i].pa.mqtt_s.log_resp_pubtopic, "v1/camera/log/device2cloud");
			sprintf(ct[i].pa.mqtt_s.arlarm_rqst_subtopic, "v1/camera/alarm/cloud2device/%s", devid);
			sprintf(ct[i].pa.mqtt_s.arlarm_rpt_pubtopic, "v1/camera/alarm/device2cloud");
            sprintf(ct[i].pa.mqtt_s.config_rqst_subtopic, "v1/camera/config/cloud2device/%s", devid);
			sprintf(ct[i].pa.mqtt_s.config_rpt_pubtopic, "v1/camera/config/device2cloud");
		}
#endif
#ifdef HAVE_GENYUN
		else if(ct[i].proto==TRNS_PROTO_GENYUN)
		{
			char gwid[256]="", slidcode[256]="";
			sprintf(slidcode,"EquipCode%d", i+1);
			//strcpy(ct[i].pa.mqtt_s.gwid, ct[i].pa.mqtt_s.clientid);
			strcpy(ct[i].pa.mqtt_s.slidcode, nvram_safe_get(slidcode));
		}
#endif
#ifdef HAVE_FF62536000162198_2
		else if(ct[i].proto==TRNS_PROTO_ZHENG_BANG_YUN)
		{
			char box_name[256]="";
			sprintf(box_name,"boxname%d", i+1);
			sprintf(ct[i].pa.mqtt_s.box_name, "%s", nvram_safe_get(box_name));
		}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
		else if(ct[i].proto==TRNS_PROTO_ROMA)
        {
            memset(ct->pa.mqtt_s.pubtopic, 0, 64);
            sprintf(ct->pa.mqtt_s.pubtopic, "/v1/devices/%s/datas",nvram_get("SN"));
            //sprintf(ct->pa.mqtt_s.pubtopic, "v1/devices/%s/datas",nvram_get("SN")); //for mqtt test
        }
#endif	
#ifdef HAVE_FF6251100081521B
		else if(ct[i].proto==TRNS_PROTO_XASN)
		{
			char mqtt_pkey[80]="";
			sprintf(mqtt_pkey,"mqtt_pkey%d", i+1);
			strcpy(ct[i].pa.mqtt_s.mqtt_pkey, nvram_safe_get(mqtt_pkey));
		}
#endif
#ifdef HAVE_MQTT_DAZK
		else if(ct[i].proto==TRNS_PROTO_DAZK)
		{
			char msgId[64]="";
			char ProductKey[64]="";
			char deviceName[64]="";
			sprintf(msgId, "msgId%d", i+1);
			sprintf(ProductKey, "ProductKey%d", i+1);
			sprintf(deviceName, "deviceName%d", i+1);
			sprintf(ct[i].pa.mqtt_s.msgId, "%s", nvram_safe_get(msgId));
			sprintf(ct[i].pa.mqtt_s.ProductKey, "%s", nvram_safe_get(ProductKey));
			sprintf(ct[i].pa.mqtt_s.deviceName, "%s", nvram_safe_get(deviceName));
		}
#endif
#ifdef HAVE_FF7980000009287F
        else if(ct[i].proto==TRNS_PROTO_ITALY_MQTT||ct[i].proto==TRNS_PROTO_FF_MQTT_NEW)
        {
            char mqtt_owner[48]="";
			sprintf(mqtt_owner,"mqtt_owner%d", i+1);
			strcpy(ct[i].pa.mqtt_s.mqtt_owner, nvram_default_get(mqtt_owner, "intelli"));
            char mqtt_qos[16]="";
			sprintf(mqtt_qos,"mqtt_qos%d", i+1);
			strcpy(ct[i].pa.mqtt_s.mqtt_qos, nvram_safe_get(mqtt_qos));
            char mqtt_heatbeattime[32]="";
			sprintf(mqtt_heatbeattime,"mqtt_heatbeattime%d", i+1);
			strcpy(ct[i].pa.mqtt_s.mqtt_heatbeattime, nvram_safe_get(mqtt_heatbeattime));
        }
#endif
#ifdef HAVE_FF3420220524CD19
        else if(ct[i].proto==TRNS_PROTO_RUBAN_IOT)
        {
            char reporttype[32]="";
            sprintf(reporttype,"reporttype%d", i+1);
            strcpy(ct[i].pa.mqtt_s.reporttype, nvram_safe_get(reporttype));
            char mqtt_heatbeattime[32]="";
            sprintf(mqtt_heatbeattime,"mqtt_heatbeattime%d", i+1);
            strcpy(ct[i].pa.mqtt_s.mqtt_heatbeattime, nvram_safe_get(mqtt_heatbeattime));
        }
#endif
#ifdef HAVE_FF625350005989AD_G100
        else if(ct[i].proto==TRNS_PROTO_QZDX)
        {
            sprintf(ct[i].pa.mqtt_s.login_subtopic, "/DL/%s/login", nvram_safe_get("SN"));
            sprintf(ct[i].pa.mqtt_s.reboot_subtopic, "/DL/%s/reboot", nvram_safe_get("SN"));
            sprintf(ct[i].pa.mqtt_s.info_subtopic, "/DL/%s/info", nvram_safe_get("SN"));
            sprintf(ct[i].pa.mqtt_s.limit_subtopic, "/DL/%s/limit", nvram_safe_get("SN"));
            sprintf(ct[i].pa.mqtt_s.limit_write_subtopic, "/DL/%s/limit/write", nvram_safe_get("SN"));
            sprintf(ct[i].pa.mqtt_s.binding_subtopic, "/DL/%s/binding", nvram_safe_get("SN"));
            sprintf(ct[i].pa.mqtt_s.binding_write_subtopic, "/DL/%s/binding/write", nvram_safe_get("SN"));
            sprintf(ct[i].pa.mqtt_s.apn_subtopic, "/DL/%s/apn", nvram_safe_get("SN"));
            sprintf(ct[i].pa.mqtt_s.apn_write_subtopic, "/DL/%s/apn/write", nvram_safe_get("SN"));
            sprintf(ct[i].pa.mqtt_s.wifi_subtopic, "/DL/%s/wifi", nvram_safe_get("SN"));
            sprintf(ct[i].pa.mqtt_s.wifi_write_subtopic, "/DL/%s/wifi/write", nvram_safe_get("SN"));
        }
#endif
#ifdef HAVE_FF625310015053EB
		else if(ct[i].proto==TRNS_PROTO_CTWING)
		{
			nvram_unset("vnstat_onceflow_br0");
			nvram_unset("vnstat_onceflow_ath0");
			nvram_unset("vnstat_onceflow_ath1");
			nvram_unset("vnstat_onceflow_eth0");
			nvram_unset("vnstat_onceflow_usb0");
			extern void *Public_Get_Flow_From_Interface();
			pthread_t ffi;
			int pret = pthread_create(&ffi, NULL, Public_Get_Flow_From_Interface, NULL);
			if (pret != 0)
			{
				DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,   "create Public_Get_Flow_From_Interface fail.\n");
				exit(1);
			}
    	}
#endif
#ifdef HAVE_MQTT_CGY2
		else if(ct[i].proto==TRNS_PROTO_CGY)
		{
			sprintf(ct->pa.mqtt_s.report, "nr/%s/property/report_ack", nvram_safe_get("SN"));
			sprintf(ct->pa.mqtt_s.event, "nr/%s/property/event_ack", nvram_safe_get("SN"));
			sprintf(ct->pa.mqtt_s.set, "nr/%s/property/set", nvram_safe_get("SN"));
			sprintf(ct->pa.mqtt_s.update, "nr/%s/property/update", nvram_safe_get("SN"));
			sprintf(ct->pa.mqtt_s.reboot, "nr/%s/property/reboot", nvram_safe_get("SN"));
			char mqtt_heatbeattime[32]="";
			sprintf(mqtt_heatbeattime,"mqtt_heatbeattime%d", i+1);
			strcpy(ct[i].pa.mqtt_s.mqtt_heatbeattime, nvram_safe_get(mqtt_heatbeattime));
		}
#endif	
#ifdef HAVE_FF62531000190319_MQTT
		else if(ct[i].proto==TRNS_PROTO_PANDA_MQTT)
		{
			uint8_t projectName[32]="";
			sprintf(projectName,"projectName%d", i+1);
			uint8_t deviceName[32]="";
			sprintf(deviceName,"deviceName%d", i+1);
			uint8_t devSN[32]="";
			sprintf(devSN,"devSN%d", i+1);
			sprintf(ct[i].pa.mqtt_s.projectName, nvram_default_get(projectName, "panda"));
			sprintf(ct[i].pa.mqtt_s.deviceName, nvram_default_get(deviceName, "F3x26TB"));
			sprintf(ct[i].pa.mqtt_s.devSN, nvram_default_get(devSN, "1c3c6c00_508e_4763_9f93_f769a164dcc1"));
			if(strlen(ct[i].pa.mqtt_s.clientid) <= 0)
			{
				sprintf(ct[i].pa.mqtt_s.clientid, "GW_DZ");
			}
			sprintf(ct[i].pa.mqtt_s.pubtopic, "getdata/pandaiot/gw_panda/%s/%s" , ct[i].pa.mqtt_s.clientid, nvram_safe_get(deviceName));
			sprintf(ct[i].pa.mqtt_s.subtopic, "setdata/pandaiot/gw_panda/%s", ct[i].pa.mqtt_s.clientid);
		}
#endif	
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
		else if (ct[i].proto == TRNS_IOT_PLATFORM_ACCESS_PROTOCOL)
		{
			iot_gw_dev_init(&ct[i]);
		}
#endif

    }
}

void multi_center_misc_env()
{
	time_t timenow;
	time(&timenow);
	common_multct_data_store_check(timenow);
	int num =atoi(nvram_safe_get("centercnt"));
	int i = 0;
	
	for(i=0;i<num;i++) {
#ifdef HAVE_ALI_IOT_MDBS_NEW
		if(ct[i].proto==TRNS_PROTO_ALI_YUN) 
		{
			char connect_type[128] = "";
			sprintf(connect_type, "connect_type%d", i+1);
			if(nvram_match(connect_type, "1"))
			{
				extern void Ali_Iot_Check_Subdev_Register_Proc(ct_t *ct);
				Ali_Iot_Check_Subdev_Register_Proc(&ct[i]);
			}
		}
#else
		if(ct[i].proto==TRNS_PROTO_ALI_YUN) 
		{
			extern int ali_yun_proc_v25(int svrchn, ct_t *ct);
			ali_yun_proc_v25(i+1, &ct[i]);
		}
#endif
#ifdef HAVE_FF6253300011388E
		if(ct[i].proto==TRNS_PROTO_UNILINK)
		{
			char connect_type[128] = "";
			sprintf(connect_type, "connect_type%d", i+1);
			if(nvram_match(connect_type, "1"))
			{
				extern void Unilink_Check_Subdev_Register_Proc(ct_t *ct);
				Unilink_Check_Subdev_Register_Proc(&ct[i]);
			}
		}
#endif
#ifdef HAVE_MQTT_ONENET
        if(ct[i].proto==TRNS_PROTO_ONENET_STUDIO) 
        {
            char connect_type[128] = "";
            sprintf(connect_type, "connect_type%d", i+1);
            if(nvram_match(connect_type, "1"))
            {
                extern void Onenet_Check_Subdev_Topo_Proc(ct_t *ct);
                Onenet_Check_Subdev_Topo_Proc(&ct[i]);
            }
        }
#endif
#ifdef HAVE_ONENET_HY
        if(ct[i].proto==TRNS_PROTO_ONENET_HY)
        {
            extern int hy_onenet_rdwr_proc_v25(int svrchn, ct_t *ct);
            hy_onenet_rdwr_proc_v25(i+1, &ct[i]);
        }
#endif
#ifdef HAVE_FF2220220408RFBP
		if(ct[i].proto==TRNS_PROTO_TXY) 
		{
			char connect_type[128] = "";
			sprintf(connect_type, "connect_type%d", i+1);
			if(nvram_match(connect_type, "1"))
			{
				extern void Tengxunyun_Check_Subdev_Topo_Proc(ct_t *ct);
				Tengxunyun_Check_Subdev_Topo_Proc(&ct[i]);
			}
		}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
		if(ct[i].proto==TRNS_PROTO_JETLINKS)
		{
			char connect_type[128] = "";
			sprintf(connect_type, "connect_type%d", i+1);
			if(nvram_match(connect_type, "1"))
			{
				extern void FF62532000562275_JETLINK_check_topo(ct_t *ct);
				FF62532000562275_JETLINK_check_topo(&ct[i]);
			}
		}
#endif
	}
}

int multi_trans_center_match(int i)
{
	int proto = ct[i].proto;

	if (proto == TRNS_PROTO_CUSTOM || proto == TRNS_PROTO_PORT || proto == TRNS_PROTO_DCTCP || proto == TRNS_PROTO_DCUDP
#ifdef HAVE_FF5920210715SR9K_FG100
		|| proto == TRNS_PROTO_PURETCP || proto == TRNS_PROTO_PUREUDP
#endif
	) {
		return 1;
	}

	return 0;
}

int multi_mdbs_center_match(int i)
{
	int proto = ct[i].proto;
	if(proto==TRNS_PROTO_MDBS_TCP
        ||proto==TRNS_PROTO_DLT645_MDBS_TCP||proto==TRNS_PROTO_MDBS_RTU){
		return 1;
	}

	return 0;
}

int multi_rtu2tcp_match(int i)
{
	int proto = ct[i].proto;
	
	if(proto==TRNS_PROTO_MRTU_MTCP
	||proto==TRNS_PROTO_TCPSVR) {
		ct_tcp_trans_t * p = &ct[i].pa.tcp_trns;
		multi_tcpsvr_center_init(i);

		if((p->wkmode==1)&&(proto==TRNS_PROTO_MRTU_MTCP)) 
		{
			return 0;
		}
		else 
		{
			return 1;
		}
	} 
	return 0;
}

int multi_trns_center_hander_match(int i)
{
	int proto = ct[i].proto;
	
	if(proto==TRNS_PROTO_MRTU_MTCP
	||proto==TRNS_PROTO_TCPSVR) {
		ct_tcp_trans_t * p = &ct[i].pa.tcp_trns;
		multi_tcpsvr_center_init(i);

		if((p->wkmode==1)&&(proto==TRNS_PROTO_MRTU_MTCP)) 
		{
			return 1;
		}
		else 
		{
			return 0;
		}
	} 

	return 0;
}

int multi_104_center_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_IEC104;
}

int multi_101_center_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_IEC101;
}

int multi_dnp3_center_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_DNP3;
}

int multi_http_center_match(int i)
{
	int proto = ct[i].proto;
	return proto == TRNS_PROTO_HTTP;
}

int multi_https_center_match(int i)
{
	int proto = ct[i].proto;
	return proto == TRNS_PROTO_HTTPS;
}

int multi_hj212_center_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_HJ212;
}

int multi_opcua_center_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_OPC_UA;
}

int multi_gizwits_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_MQTT_GIZWITS;
}

int multi_azure_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_AZURE;
}

#ifdef HAVE_FF70202304116500
int multi_vito_center_match(int i)
{
	int proto = ct[i].proto;
	return proto == TRNS_PROTO_VITO;
}
#endif

#ifdef HAVE_SW
int multi_sw_center_match(int i)
{
	int proto = ct[i].proto;
	sleep(ct[i].idx+1);
	return proto==TRNS_PROTO_SL651;
}
#endif

#if defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
int multi_http_srv_match(int i)
{
	int proto = ct[i].proto;
	#ifdef HAVE_FF625320005038CF
	return proto==TRNS_PROTO_HTTP_SERVER;
	#else
	return proto == TRNS_PROTO_SL651;
	#endif
}
#endif

#ifdef HAVE_BACNET
int multi_bacnet_center_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_BACNET_BIP;
}
#endif
#ifdef HAVE_RESTFUL
int multi_restful_center_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_RESTFUL;
}
#endif
#ifdef HAVE_ZHENGBANG
int multi_zhengbang_center_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_ZHENGBANG;
}
#endif
#ifdef HAVE_ONENET_HY
int multi_onenet_hy_match(int i)
{
	int proto = ct[i].proto;
	return proto==TRNS_PROTO_ONENET_HY;
}

int multi_onenet_hy_init(int i)
{
	ct_ali_yun_t *p = &ct[i].pa.ali_s;
	p->aliskfd = -1;
	char hy_report_cycle[64]="";
	sprintf(hy_report_cycle,"mqtt_keepalive%d", i+1);
	char hy_datachange[64]="";
	sprintf(hy_datachange,"datachange%d", i+1);

	p->ali_report_cycle = atoi(nvram_safe_get(hy_report_cycle));
	p->ali_datachange = atoi(nvram_safe_get(hy_datachange));

	char hy_onenet[48]="";
	sprintf(hy_onenet, "hy_onenet%d", i+1);
}

#endif
#if defined(HAVE_FG310) || defined(HAVE_FF1120221107APSU)
int multi_tcpcli_match(int i)
{
	int proto = ct[i].proto;
	if(proto==TRNS_PROTO_TCPCLI 
#ifdef HAVE_FF1120221107APSU
	||proto==TRNS_PROTO_TCP_RZHCIOT
#endif 
	){
		return 1;
	}
	return 0;
}
#endif
void multi_mdbs_center_init(int i)
{
	int proto = ct[i].proto;
	
	if(proto==TRNS_PROTO_MDBS_TCP
        ||proto==TRNS_PROTO_DLT645_MDBS_TCP){
		multi_mdbstcp_center_init(i);
	}
	else {
		multi_mdbsrtu_center_init(i);
	}
}

void multi_dnp3_center_init(int i)
{
	dnp3_slave_init(&ct[i]);
}

void multi_gizwits_init(int i)
{
	char gizwits_cmd[32]="";
	sprintf(gizwits_cmd, "killall gizwits%d;startservice gizwits%d", i+1, i+1);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,  "run %s", gizwits_cmd);
	system(gizwits_cmd);
}

void multi_azure_init(int i)
{
	char azure_connect_string[64]="";
	sprintf(azure_connect_string,"azure_connect_string%d", i+1);
	nvram_set("azure_connect_string", nvram_safe_get(azure_connect_string));
	nvram_set("azure_iot_enable", "1");
	system("startservice azure_iot");
}

void  multi_proto_start(int i)
{    
	typedef struct center_s {
		int (*multi_center_proto_match)(int i);
		void (*multi_center_proto_init)(int i);
		void  (*multi_center_proto_hander)(int i);
	}center_t;

	extern void *mqtt_thread_hander_v25(void *arg);
	extern void *mdbs_slave_hander(void *arg);
	extern void *mult_mdbs_rtu2tcp_hander(void *arg);
	extern void *iec104_slave_hander(void *arg);
	extern void *iec101_slave_hander(void *arg);
	extern void *dnp3_slave_hander(void *arg);
#ifdef HAVE_CURL
	extern void *http_thread_hander_v25(void *arg);
#endif
	extern void *hj212_hander(void *arg);
	extern void *opc_ua_svr_hander(void *arg);
#ifdef HAVE_BACNET
	extern void *bacnet_slv_hander(void *arg);
#endif
#ifdef HAVE_SW
	extern void *sw_hander(void *arg);
#endif
#if defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
	extern void *Http_Server_Thread_Hander(void *arg);
#endif
#ifdef HAVE_RESTFUL
	#ifdef HAVE_FF62511000824C6D
        void (*ping_ms_hander)(void *arg);
        extern void *Public_Get_Ping_Ms(void *arg);
        ping_ms_hander = Public_Get_Ping_Ms;
        extern void *ResetFul_Flow_Thread_Hander(void *arg);
	#else
	extern void *ResetFul_Thread_Hander(void *arg);
	#endif
#endif
#ifdef HAVE_ZHENGBANG
	extern void *zhengbang_center_hander(void *arg);
#endif

	center_t center[] = {
		{multi_trans_center_match, multi_trans_center_init, mult_trns_center_hander},
		{multi_mqtt_proto_match, multi_mqtt_center_init, mqtt_thread_hander_v25},
		{multi_mdbs_center_match, multi_mdbs_center_init, mdbs_slave_hander},
		{multi_rtu2tcp_match, NULL, mult_mdbs_rtu2tcp_hander},
		{multi_trns_center_hander_match, NULL, mult_trns_center_hander},
		{multi_104_center_match, multi_104_center_init, iec104_slave_hander},
		{multi_101_center_match, multi_101_center_init, iec101_slave_hander},
		{multi_dnp3_center_match, multi_dnp3_center_init, dnp3_slave_hander},
#ifdef HAVE_CURL
		{multi_http_center_match, multi_http_center_init, http_thread_hander_v25},
#endif
		{multi_hj212_center_match, NULL, hj212_hander},
		{multi_opcua_center_match, NULL, opc_ua_svr_hander},
		{multi_gizwits_match, multi_gizwits_init, NULL},
		{multi_azure_match, multi_azure_init, NULL},
#if defined(HAVE_FF3720200421ESEJ)||defined(HAVE_FF00202408085TVK)
		{multi_https_center_match, multi_http_center_init, http_thread_hander_v25},
#endif
#ifdef HAVE_FF70202304116500
		{multi_vito_center_match, multi_http_center_init, http_thread_hander_v25},
#endif
#ifdef HAVE_SW
		{multi_sw_center_match, NULL, sw_hander},
#endif
#if defined(HAVE_FF4720211029RAQJ) || defined(HAVE_FF625320005038CF)
		{multi_http_srv_match, multi_http_srv_center_init, Http_Server_Thread_Hander},
#endif
#ifdef HAVE_ZHENGBANG
		{multi_zhengbang_center_match, NULL, zhengbang_center_hander},
#endif
#if defined(HAVE_FG310) || defined(HAVE_FF1120221107APSU)
		{multi_tcpcli_match, muli_fg300_tcpcli_init, mult_tcpcli_trns_center_hander},
#endif
#ifdef HAVE_ONENET_HY
		{multi_onenet_hy_match, multi_onenet_hy_init, NULL},
#endif
#ifdef HAVE_BACNET
		{multi_bacnet_center_match, NULL, bacnet_slv_hander},
#endif
#ifdef HAVE_RESTFUL
		#ifdef HAVE_FF62511000824C6D
		{multi_restful_center_match, multi_restful_center_init, ResetFul_Flow_Thread_Hander},
		#else
		{multi_restful_center_match, multi_restful_center_init, ResetFul_Thread_Hander},
		#endif
#endif
	};

	int index;
	int cnt = TAB_SIZE(center);
	for(index=0;index<cnt;index++) {
		center_t *c = &center[index];
		if(c->multi_center_proto_match&&c->multi_center_proto_match(i)) {
			if(c->multi_center_proto_init) {
				c->multi_center_proto_init(i);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "Center %d Init OK!", i+1);
			}
			ct[i].state = 1;
			if(c->multi_center_proto_hander) {
				pthread_attr_t att;
				pthread_attr_init(&att);
				pthread_attr_setdetachstate(&att, PTHREAD_CREATE_DETACHED);
				int result = pthread_create(&ct[i].TaskId, &att, c->multi_center_proto_hander, (void *)&ct[i]);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "Center %d pthread create OK!", i+1);
			}
		}
	}

	return;

}


void *mult_center_start_v25()
{
	int i=0;
	int num =atoi(nvram_safe_get("centercnt"));
#ifdef HAVE_FF6620231109EUWD
	get_report_period_array();

#endif
#ifdef HAVE_ONENET_HY
	hy_onenet_init_list_v25(num);
#endif
	for(i=0;i<num;i++) 
	{
		char svren[24]="";
		sprintf(svren, "svr_en%d", i+1);
		ct[i].en= atoi(nvram_default_get(svren, "1"));
		
		char trnspro[24]="";
		sprintf(trnspro, "trnspro%d", i+1);
		ct[i].proto = atoi(nvram_safe_get(trnspro));

		char ipstr[128]="";
		char portstr[24]="";
			
		sprintf(ipstr, "ser_remoteip%d", i+1);
		sprintf(portstr, "ser_remoteport%d", i+1);
#ifdef HAVE_FF625610001202D2_FNR200
		struct hostent *gethost;
		char *ptr = NULL;
		char ip[64] = "";
		struct sockaddr_in host;
		char iptmp[64] = "";
		strcpy(iptmp, nvram_safe_get(ipstr));
		if (inet_aton(iptmp, &host.sin_addr))
		{
			APP_TRACE("%s,%d,remote ip:%s", __func__, __LINE__, iptmp);
		}
		else
		{
			gethost = gethostbyname(iptmp);
			if (NULL != gethost)
			{
				ptr = inet_ntop(gethost->h_addrtype, gethost->h_addr_list[0], ip, sizeof(ip));
				memset(iptmp, 0, sizeof(iptmp));
				memcpy(iptmp, ptr, strlen(ptr));
				APP_TRACE("%s,%d,gethostbyname addr:%s", __func__, __LINE__, iptmp);
			}
			else
			{
				APP_TRACE("%s,%d,gethostbyname error", __func__, __LINE__);
				return;
			}
		}
		strcpy(ct[i].ip, iptmp);
		ct[i].port = atoi(nvram_safe_get(portstr));
#else
		strcpy(ct[i].ip, nvram_safe_get(ipstr));
		ct[i].port = atoi(nvram_safe_get(portstr));
#endif
#ifdef HAVE_FF13202108201D1M
		char switchportstr[24]="";
		sprintf(switchportstr, "ser_switch_port%d", i+1);
		ct[i].switch_port= atoi(nvram_safe_get(switchportstr));
#endif
		ct[i].idx = i;

		if(!ct[i].en) continue;
#ifdef HAVE_SQLITE_HISTORY_DATA
		char history_store_mode[64]="";
		sprintf(history_store_mode,"store_mode%d", i+1);
		char history_datastore[64]="";
		sprintf(history_datastore,"datastore%d", i+1);
		if(nvram_match(history_datastore, "1"))
		{
			if(nvram_match(history_store_mode, "3"))
			{
				int res = smtgw_create_history_data_sqlite(&ct[i]);
			}
		}
#endif
		multi_proto_start(i);
		
	}
#ifdef HAVE_FF62533000172974
	FF62533000172974_Set_server_Init(1);
#endif
	while(1) 
	{
		sleep(1);
		multi_center_misc_env();
	}
}


void multi_center_start()
{
	sleep(10);
	pthread_t taskId;
	int ret = pthread_create(&taskId, NULL, mult_center_start_v25,NULL);
	if (ret != 0) {
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "create mult_center_start_v25 fail.\n");
	}
	else
	{
		prctl(PR_SET_NAME, "mult_center");
	}
}

