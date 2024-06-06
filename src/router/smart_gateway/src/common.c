#include <stdio.h>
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
#include <sys/wait.h>
#include <semaphore.h>

#include "timeout.h"
#include "common.h"
#include "list.h"
#include "log.h"
#include "mosquitto_internal.h"
#include "libiec.h"

#include "../config/web/point_tab.h"

#ifdef HAVE_FF3920230828PADJ
extern struct list_head plc_list;
#endif

#ifdef HAVE_ICONV
#include "iconv.h"
#endif

#ifdef  HAVE_LIBPREALLOC
#include "../libprealloc/libprealloc_if.h"
#endif

#ifdef HAVE_MQTT_ONENET
struct MqttSampleContext *ctx_bak;
#endif

fds_t fds[5];
pack_chg_msg_t pack_chg[CHNNUM+1];
#ifdef HAVE_MQTT_ONENET
int onenetskfd = -1;
#endif
#ifdef HAVE_FF62533000369DBD
int telitskfd = -1;
#endif
extern char devlist[128];
extern ct_t ct[MAXCENTERNUM];
#ifdef HAVE_MQTT_ONENET
void onenet_set_timer_time()
{
	time_t time_now=0;
	time(&time_now);

	char szTimeNow[16]= {0};
	sprintf(szTimeNow, "%lu", time_now);
	nvram_set("onenet_timer_time", szTimeNow);
	nvram_set("onenet_timer_thread_start", "1");
}
#endif

int common_get_table_string(char *cmd, unsigned int devtyp)
{
	
	int ret = 0;
	if (devtyp == PLC_MITSUBSHI_MELSEC_ETHBIN || devtyp == PLC_MITSUBSHI_MELSEC_ETHASCII || devtyp == PLC_FX1S || devtyp == PLC_FX3U_3G || devtyp == PLC_MITSUBISHI_Q02 || devtyp == PLC_FX5U || devtyp == PLC_FX3U_ETH || devtyp == PLC_MITSUBISHI_Q02U || devtyp == PLC_MITSUBISHI_MELSEC4C_QL)
	{
		sprintf(cmd, "fx1s_cmd");
		ret = 1;
	}
	else if(devtyp==PLC_MDBS_RTU||devtyp==PLC_MDBS_TCP||devtyp==PLC_MDBS_ASCII) {
		sprintf(cmd, "mdbscmd_list");
		ret = 1;
	}
	else if(devtyp==PLC_DLT645_1997||devtyp==PLC_DLT645_2007) {
		sprintf(cmd, "dlt645_cmd");
		ret = 1;
	}
	else if(devtyp==PLC_LS_XGB_CNET||devtyp==PLC_LS_XGB_CNET_TCP) {
		sprintf(cmd, "ls_cmd");
		ret = 1;
	}
	else if(devtyp==PLC_S7_200_PPI) {
		sprintf(cmd, "s7_200_cmd");
		ret = 1;
	}
	else if(devtyp==PLC_OPC_UA) {
		sprintf(cmd, "opcua_cmd");
		ret = 1;
	}
	else if(devtyp==PLC_M_BUS) {
		sprintf(cmd, "mbus_cmd");
		ret = 1;
	}
	else if (devtyp == PLC_S7_300_MPI || devtyp == PLC_S7_300_TCP || devtyp == PLC_S7_SMT200 || devtyp == PLC_S7_SMT200_TCP || devtyp == PLC_S7_1200 || devtyp == PLC_PROFINET)
	{
		sprintf(cmd, "s7_300_cmd");
		ret = 1;
	}
	else {
		sprintf(cmd, "tm200_cmd");
		ret = 1;
	}
	return ret;
}

void common_get_point_table(plc_t *p, char *datalist, int maxlen)
{
	char table[64]="";
	char str[64]="";
	common_get_table_string(str, p->devtyp);
	sprintf(table,"%s%d", str, p->chn);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "get tabel:%s", table);
	data_get(table, datalist, maxlen);
}


int common_get_rand_data(char *buf, int len)
{
	unsigned long long new_tick=0;
	unsigned  char ret = 0;
	
	int i;
	
	for(i=0;i<len;i++) {
		new_tick= GetNowTickCountMs();
		srand(new_tick);
		usleep(20000);
		ret+=sprintf(buf+ret,"%02x", rand()%16);
	}

	return ret;
}

char  *common_get_nvram_param(char *ori, int chnid)
{
	char tmp[64]="";
	sprintf(tmp, "%s%d", ori,chnid);
	return nvram_safe_get(tmp);
}

int common_get_wan_type()
{
	if (nvram_match("wan_proto", "dhcp"))
	{
		return 2;
	}
	if (nvram_match("wan_proto", "static"))
	{
		return 3;
	}
	if (nvram_match("wan_proto", "disabled"))
	{
		return 1;
	}
	if (nvram_match("wan_proto", "4gdhcp"))
	{
		return 9;
	}
	if (nvram_match("wan_proto", "3g"))
	{
		return 7;
	}
	if (nvram_match("wan_proto", "3glink1"))
	{
		return 8;
	}
	return 1;
}

void common_int_ca_file_mul(int datasvrchn)
{
	char filename1[64] = "";
	char nvca1[64] = "";
	char filename2[64] = "";
	char nvca2[64] = "";
	char filename3[64] = "";
	char nvca3[64] = "";

	sprintf(filename1, "/tmp/ca%d.pem", datasvrchn+1);
	sprintf(nvca1, "ca_pem%d", datasvrchn+1);

	sprintf(filename2, "/tmp/client%d.pem", datasvrchn+1);
	sprintf(nvca2, "client_pem%d", datasvrchn+1);

	sprintf(filename3, "/tmp/clientKey%d.pem", datasvrchn+1);
	sprintf(nvca3, "client_key_pem%d", datasvrchn+1);

	FILE *fp = fopen(filename1, "w");
	if (fp)
	{
		fprintf(fp, "%s", nvram_safe_get(nvca1));
		fclose(fp);
	}
	FILE *fp2 = fopen(filename2, "w");
	if (fp2)
	{
		fprintf(fp2, "%s", nvram_safe_get(nvca2));
		fclose(fp2);
	}
	FILE *fp3 = fopen(filename3, "w");
	if (fp3)
	{
		fprintf(fp3, "%s", nvram_safe_get(nvca3));
		fclose(fp3);
	}
}

void common_int_ca_file()
{
	char filename1[64]="";
	char nvca1[64]="";
	char filename2[64]="";
	char nvca2[64]="";
	char filename3[64]="";
	char nvca3[64]="";
	
	sprintf(filename1, "/tmp/ca.pem");
	sprintf(nvca1, "ca_pem");

	sprintf(filename2, "/tmp/client.pem");
	sprintf(nvca2, "client_pem");

	sprintf(filename3, "/tmp/clientKey.pem");
	sprintf(nvca3, "client_key_pem");

	FILE *fp = fopen(filename1, "w");
	if(fp) {
		fprintf(fp, "%s", nvram_safe_get(nvca1));
		fclose(fp);
	}
	FILE *fp2 = fopen(filename2, "w");
	if(fp2) {
		fprintf(fp2, "%s", nvram_safe_get(nvca2));
		fclose(fp2);
	}
	FILE *fp3 = fopen(filename3, "w");
	if(fp3) {
		fprintf(fp3, "%s", nvram_safe_get(nvca3));
		fclose(fp3);
	}
	
}

void common_set_svr_conn_stat(int svridx, int f)
{
	char connstat[48]="";
	sprintf(connstat, "connstat%d", svridx);
	if(f == 1) {
		nvram_set(connstat, "1");
	}else {
		nvram_set(connstat, "0");
	}
	
}

void common_set_acq_delay(int chn)
{
	char acqdelay[32]="";
	sprintf(acqdelay,"cmd_acqdelay%d", chn);
	int delay = 0;
	delay = 1000*atoi(nvram_default_get(acqdelay,"20"));
	if(delay!=0) 
		usleep(delay);
		
}



 int common_find_app_by_name( char* ProcName, int* foundpid)  
{  

	char cmd[128]="";
	sprintf(cmd, "pidof %s > /tmp/root/%s.pid", ProcName, ProcName);
	
	system(cmd);

	char file[48]="";

	sprintf(file, "/tmp/root/%s.pid", ProcName);
	
	int fd = open(file, O_RDONLY);
	if(fd>0) {
		unsigned char pid[32]="";
		int r = read(fd, pid, sizeof(pid));
		
		if(r>0) {
			foundpid[0] = atoi(pid);
			
		}
		
		close(fd);
	}
        return  0;  
  
}  

#ifdef HAVE_MQTT_ONENET
int find_hy_onenet_by_name(int svrchn, char* ProcName, int* foundpid)
{

	char cmd[128]="";
	sprintf(cmd, "pidof %s > /tmp/root/hy_onenet%d.pid", ProcName, svrchn);
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cmd:%s", cmd);
	system(cmd);

	char file[48]="";

	sprintf(file, "/tmp/root/hy_onenet%d.pid", svrchn);
	int fd = open(file, O_RDONLY);
	if(fd>0)
	{
		unsigned char pid[32]="";
		int r = read(fd, pid, sizeof(pid));
		if(r>0)
		{
			foundpid[0] = atoi(pid);
			int i = 0,j = 0;
			for(i = 0; i<r; i++)
			{
				if((pid[i] == 0x0A) || (pid[i] == 0x20))
				{
					foundpid[++j] = atoi(pid+i);
				}
			}
		}
		close(fd);
	}
	return  0;
}
#endif
int common_system_call(char *cmdline)
{
    char command[512];
    int rc = 0;
    FILE *fp;

    sprintf(command,"%s", cmdline);
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "CMD:%s",cmdline);
    fp = popen(command, "r");
    if (NULL == fp) {
       DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "popen err");
        //exit(1); 
    }

    rc = pclose(fp);
    if (-1 == rc) {
        DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "close file failure");
        //exit(1); 
    }

    return rc;
}

void *common_malloc(int size)
{
	void *p = malloc(size);
	if(!p) {
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "malloc fail, exit");
		exit(0);
	}
	memset(p,0,size);
	return p;
}

void common_free(void* ptr) {
    if (ptr) {
        free(ptr);
    }
}

int common_get_timestamp(char * timedate, int proto)
{
	time_t timep;
	struct timeval tv_tm, tv_now;

	struct tm *p, pp;
	time(&timep);
	//p=localtime(&timep);
#ifdef HAVE_FF7980000009287F
	int offset = atoi(nvram_safe_get("time_zone"));
	if(nvram_match("daylight_time", "2")) {
		//offset++;
	}
	timep-=offset*3600;
#elif HAVE_FF62536000187BD4
	timep-=8*3600;
#endif
#ifdef HAVE_FF80202210317W0A
	timep-=8*3600;
#endif
	localtime_r(&timep, &pp);
	p = &pp;

	memset(timedate,0,24);

	gettimeofday(&tv_now,NULL);
	if(proto == TRNS_PROTO_MQTT_PUAOYUN) {
		return sprintf(timedate, "%04d-%02d-%02dT%02d:%02d:%02d.%03d+08:00",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec, tv_now.tv_usec/1000);
	}else if(proto == 0x99) {
		return sprintf(timedate, "%04d-%02d-%02d %02d:%02d:%02d.%03d",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec, tv_now.tv_usec/1000);
	}else if(proto == 0x97) {
		return sprintf(timedate, "%04d-%02d-%02d %02d:%02d:%02d",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec);
	}
	else if(proto==0x98) {
		return sprintf(timedate, "%10lu", timep-3600*8);
	}
	else if(proto==0x96) {
		return sprintf(timedate, "%04d-%02d-%02dT%02d:%02d:%02d+%04d",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec, tv_now.tv_usec/100);
	}
	else if(proto==0x95) {
		return sprintf(timedate, "%lu%03lu", timep-3600*8, tv_now.tv_usec/1000);
	}
	else if(proto==0x94) {
#ifdef HAVE_FF2620220721BP5V || HAVE_FF77202203077N74
		return sprintf(timedate, "%04d%02d%02d%02d%02d%02d%03ld", p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec, tv_now.tv_usec / 1000);
#else
		return sprintf(timedate, "%04d%02d%02d%02d%02d%02d", p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec);
#endif
	}
	else if(proto==0x93) {
		return sprintf(timedate, "%04d-%02d-%02dT%02d:%02d:%02d.",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec);
	}
	else if(proto==0x92) {
		return sprintf(timedate, "%04d-%02d-%02dT%02d:%02d:%02dZ",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec);
	}
	else if(proto==0x91) {
		return sprintf(timedate, "%04d-%02d-%02d %02d-%02d-%02d",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec);
	}
	else if(proto==0x90) {
		return sprintf(timedate, "%04d-%02d-%02dT%02d-%02d-%02d+08:00",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec);
	}
	else if(proto==0x8f) {
		return sprintf(timedate, "%04d-%02d-%02dT%02d:%02d:%02d+08:00",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec);
	}
	else if(proto==0x8e) {
		return sprintf(timedate, "%04d%02d%02dT%02d%02d%02dZ",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec);
	}
#if defined(HAVE_FF772000000629B4)
	else if (proto == TRNS_PROTO_HTTP)
	{
		return sprintf(timedate, "%04d-%02d-%02dT%02d:%02d:%02d.%03d", p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec, tv_now.tv_usec / 1000);
	}
#endif
#ifdef HAVE_FF3420220524CD19
    else if(proto==TRNS_PROTO_RUBAN_IOT)
	{
		return sprintf(timedate, "%04d-%02d-%02dT%02d:%02d:%02d.%03dZ",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec, tv_now.tv_usec/1000);
	}
#endif
	else {
		return sprintf(timedate, "%04d/%02d/%02d %02d:%02d:%02d",p->tm_year + 1900, p->tm_mon + 1, p->tm_mday, p->tm_hour, p->tm_min, p->tm_sec);
	}

	
}


void common_gpio_status_check_v25()
{
	//return 0;
	if (nvram_match("chn_en6", "1") && nvram_match("ioaplpro", "0") && nvram_match("iochange", "1"))
	{
		static int d1, d2;
#if defined(HAVE_SMTGW_V26)
		plc_data_node_t *dp0 = plc_mgmt_get_elm_by_portid(nvram_safe_get("io_in1_id"), "IO");
		plc_data_node_t *dp1 = plc_mgmt_get_elm_by_portid(nvram_safe_get("io_in2_id"), "IO");
		int iov1 = dp0->databuf[0];
		int iov2 = dp1->databuf[0];
#elif HAVE_FGD100_V1_1
		static int d3, d4;
		int iov1 = atoi(nvram_safe_get("DI1"));
		int iov2 = atoi(nvram_safe_get("DI2"));
		int iov3 = atoi(nvram_safe_get("DI3"));
		int iov4 = atoi(nvram_safe_get("DI4"));

#else		
		int iov1 = get_gpio(17);
		int iov2 = get_gpio(29);
#endif

		if (nvram_match("iotest", "1"))
		{
			iov1 = iov2 = atoi(nvram_safe_get("iov"));
		}
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "iov1:%d, iov2:%d", iov1, iov2);

		int centcnt = atoi(nvram_safe_get("centercnt"));
		int i = 0;
		
		for(;i<centcnt;i++) 
		{
			ct_t *c = &ct[i];
			if(iov1!=d1) 
			{
				c->iov1 = 0x80+iov1;
			}

			if(iov2!=d2) 
			{
				c->iov2 = 0x80+iov2;
			}
			#ifdef HAVE_FGD100_V1_1
			if(iov3!=d3) {
				c->iov3 = 0x80+iov3;
			}

			if(iov4!=d4) {
				c->iov4 = 0x80+iov4;
			}
			#endif
		}

		d1 = iov1;
		d2 = iov2;
		#ifdef HAVE_FGD100_V1_1
		d3 = iov3;
		d4 = iov4;
		#endif
	}
}

void common_get_json_value(unsigned char *buf, unsigned char *name, unsigned char type, unsigned char *val)
{
	//"mtype": "ctl",

	char *p = NULL;
	char tmpbuf[1024 * 5] = "";

	if (type == 0)
	{
		// SMTGW_LOG(LOG_LEVEL_DEBUG,"buf:%s,name:%s", buf, name);
		char *p_start = strstr(buf, name);
		if (!p_start)
			return;
			// SMTGW_LOG(LOG_LEVEL_DEBUG,"start:%s", p_start);
#ifdef HAVE_FF7980000009287F
		char *p_end = strstr(p_start, "}");
#else
		char *p_end = strstr(p_start, ":");
		p_end++;
		p_end = strstr(p_end, "\"");
		p_end++;
		p_end = strstr(p_end, "\"");
		p_end++;
		
#endif
		if (!p_end)
			return;

		// SMTGW_LOG(LOG_LEVEL_DEBUG,"end:%s", p_end);

		strncpy(tmpbuf, p_start, p_end - p_start);
		SMTGW_LOG(LOG_LEVEL_DEBUG,"tmpbuf:%s", tmpbuf);
		p = strstr(tmpbuf, name);
	}
	else
	{
		p = strstr(buf, name);
	}

	if (!p)
		return;

	char *p0;

	DLOG(LOG_LEVEL_DEBUG, "name str=============================>%s\n", name);
	while (*p != ':')
		p++;
	p++;

	// DLOG(LOG_LEVEL_DEBUG,"p->%s\n", p);
	if (type == 0)
	{
#if 0
		if(strstr(p,"\"\"")) {
			p++;
			p0 = p;
			p++;

			DLOG(LOG_LEVEL_DEBUG,"p=%s\n", p);
			if(p=strstr(p,"\"\"")) {
				p+=2;
				strncpy(val, p0, p-p0-1);
				DLOG(LOG_LEVEL_DEBUG,"val=%s\n", val);
			}
		}
		else
#endif
		{
			// DLOG(LOG_LEVEL_DEBUG,"p=%s\n", p);
			while (*p != '"')
				p++;
			p++;
			p0 = p;
			while (*p != '"')
				p++;
			strncpy(val, p0, p - p0);
			// DLOG(LOG_LEVEL_DEBUG,"val=%s\n", val);
		}
		DLOG(LOG_LEVEL_DEBUG, "name:%s, value:%s\n", name, val);
	}
	else if (type == 1)
	{
		p0 = p;
		while ((*p != ',') && (*p != '}'))
			p++;
		strncpy(val, p0, p - p0);
		DLOG(LOG_LEVEL_DEBUG, "name:%s, value:%s\n", name, val);
	}
}

int common_check_tmp_full(char *dir)
{
	int ret = 0;
	
	system("df -h > /tmp/root/df");
	FILE *fp = fopen("/tmp/root/df","r");
	if(!fp) {
		return;
	}
	char tmpbuf[512] = "";
	while (fgets(tmpbuf, sizeof(tmpbuf), fp))
	{
		if (strstr(tmpbuf, dir))
		{
			DLOG(LOG_LEVEL_NORMAL, "%s\n", tmpbuf);
			char *p1 = strstr(tmpbuf, "%");
			char percent[64] = "";
			strncpy(percent, p1 - 3, 3);
			int clrper;
			clrper= atoi(nvram_default_get("clrper","80"));
			if(atoi(percent)>=clrper) {
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "tmp dir used:%d\n", atoi(percent));
				ret = 1;
			}
			break;
		}
	}
	fclose(fp);

	return ret;
}

void common_clear_early_data(char *filedir)
{
	DIR * dir;
	struct dirent * ptr;
	int i;
	//dir = opendir("/tmp/root/");
	dir = opendir(filedir);
	if (!dir)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "open dir fail!!!\n");
		return;
	}
	unsigned int min = 0xffffffff;
	char oldfile[64]="";
#define FILESTR "FF_BKDATA_"
	while((ptr = readdir(dir)) != NULL){
		char *p;
#ifdef HAVE_FF59202101221IBC
		if (strstr(ptr->d_name, FILESTR) || strstr(ptr->d_name, "HTTP_BKDATA_C"))
#else
		if (p = strstr(ptr->d_name, FILESTR))
#endif

		{
			int len = strlen(FILESTR);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "d_name:%s, date:%s\n", ptr->d_name,&ptr->d_name[len]);
			int curnum = atoi(&ptr->d_name[len]);
			if(min>curnum) {
				min = curnum;
				strcpy(oldfile, ptr->d_name);
			}
		}
		
	}
	closedir(dir);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "clean early file:%s\n", oldfile);
	char tmpfile[64]="";
	sprintf(tmpfile, "%s/%s", filedir,oldfile);
	unlink(tmpfile);
	
}

void common_early_data_check()
{
	if (common_check_tmp_full("/tmp/sda1"))
	{
		common_clear_early_data("/tmp/sda1");
	}
	if (common_check_tmp_full("/tmp"))
	{
		common_clear_early_data("/tmp");
#ifdef HAVE_FF59202101221IBC
		common_clear_early_data("/tmp/root/http_bkdata");
#endif
	}
}

int common_history_msg_store(ct_t *ct, char *msg)
{
	ct_mqtt_t *mp = &ct->pa.mqtt_s;
	int mode = mp->store_mode;

	if(!mp->datastore) return 0;
	
	struct tm *p, pp;
	time_t timep;
	time(&timep);
	//p=localtime(&timep);

	localtime_r(&timep, &pp);
	p = &pp;
	char file[128]="";

	int year = p->tm_year + 1900;
	unsigned char mon = p->tm_mon + 1;
	unsigned char day = p->tm_mday;
	unsigned char hour = p->tm_hour;

	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "localtime_r:%d,%d,%d,%d", year, mon, day, hour);

	if (mode == STORE_MEM)
	{
		sprintf(file, "/tmp/root/FF_BKDATA_C%d_%04d%02d%02d%02d%02d", ct->idx + 1, year, mon, day, hour);
	}
	else if (mode == STORE_EMMC)
	{
		sprintf(file, "/tmp/sda1/FF_BKDATA_C%d_%04d%02d%02d%02d", ct->idx + 1, year, mon, day, hour);
	}
	else if(mode==STORE_TF) {
		sprintf(file, "/tmp/root/FF_BKDATA_C%d_%04d%02d%02d", ct->idx+1, year, mon, day);
		if(nvram_match("clear_ff_data","1")) {
			unlink(file);
			nvram_unset("clear_ff_data");
		}
	}
	#ifdef HAVE_FF3920230828PADJ
	else if(mode==STORE_JFFS) {
		sprintf(file, "/tmp/root/FF_BKDATA_C%d", ct->idx+1);
		if(nvram_match("clear_ff_data","1")) {
			unlink(file);
			nvram_unset("clear_ff_data");
		}
	}
	#endif
#ifdef HAVE_SQLITE_HISTORY_DATA
	else if(mode==STORE_SQLITE)
	{
		smtgw_create_history_data_table(ct);
		char connstat[32]="";
		sprintf(connstat, "connstat%d", ct->idx+1);
		if(0==atoi(nvram_safe_get(connstat)))
		{
			smtgw_write_history_data_table(ct, msg, 1);
		}
		else
		{
			smtgw_write_history_data_table(ct, msg, 0);
		}
	}
	if (mode == STORE_MEM || mode == STORE_TF||mode == STORE_EMMC)
#endif
	{
		FILE *fp = fopen(file, "ab+");

		if(!fp)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "open %s fail", file);
			return 0;
			//exit(0);
		}

		fprintf(fp, "%s\r\n", msg);

		fclose(fp);
	}
#ifdef HAVE_FF62533000172974
	nvram_set("history_store", "1");
#endif
}


void common_history_msg_restore(ct_t *ct)
{
	ct_mqtt_t *mp = &ct->pa.mqtt_s;
	int mode = mp->store_mode;
	if(!mp->datastore) return 0;
#ifdef HAVE_FF8520230417O8CI
	if(!mp->record_send_flag) return 0;
#endif
	DIR             *dir;
       struct dirent   *d;

	char dirc[32]="";

	char filestr[64]="";
	sprintf(filestr,"FF_BKDATA_C%d_", ct->idx+1);

	if(mode==STORE_MEM)
	{
		strcpy(dirc,"/tmp/root");
	}
	else if(mode == STORE_EMMC) {
		strcpy(dirc, "/tmp/sda1");
	}
#ifdef HAVE_SQLITE_HISTORY_DATA
	else if(mode==STORE_SQLITE)
	{
	}
#endif
	else
	{
#ifdef HAVE_LIBPREALLOC
		int i = 0;
		char *argv[32];
		argv[i++]="ff_export";
		sprintf(mp->ff_data,"ff_data%d", ct->idx+1);
		argv[i++]=mp->ff_data;
		argv[i++]="/tmp";
		ff_export(i, argv);
		sprintf(dirc,"%s%d",TF_DIR, ct->idx+1);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "==========>ff_export %s /tmp", mp->ff_data);
#endif
	}

#ifdef HAVE_SQLITE_HISTORY_DATA
	if(mode==STORE_SQLITE)
	{
		smtgw_read_history_data_table(ct);
	}
	else
#endif
	{
	#ifdef HAVE_FF3920230828PADJ
	if(mode==STORE_JFFS)
	{
		strcpy(dirc,"/jffs/tmp");
		memset(filestr,0,sizeof(filestr));
		//sprintf(filestr,"FF_BKDATA_C");
		sprintf(filestr,"FF_BKDATA_C%d", ct->idx+1);
	}
	#endif
	dir = opendir(dirc);
        if (!dir)
        {
                DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "cannot open dir %s", dirc);
                return -1;
        }

		while ((d = readdir(dir)) != NULL)
		{
			if(strstr(d->d_name, filestr))
			{
				common_history_msg_restore_file(d->d_name, ct, mode);
			}
		}
		closedir(dir);

		if(mode==STORE_TF)
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==========>clean tmp");
			memset(dir,0,sizeof(dir));
			strcpy(dirc,"/tmp/root");
			dir = opendir(dirc);
			if (!dir)
			{
				DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "cannot open dir %s", dirc);
				return -1;
			}
			while ((d = readdir(dir)) != NULL)
			{
				if(strstr(d->d_name, filestr))
				{
					common_history_msg_restore_file(d->d_name, ct, STORE_MEM);
				}
				usleep(atoi(nvram_default_get("restore_delay","20000")));
			}
			closedir(dir);
		}
		#ifdef HAVE_FF3920230828PADJ
		if(mode==STORE_JFFS)
		{
			SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)==========>clean tmp", __func__, __LINE__);
			memset(dir,0,sizeof(dir));
			strcpy(dirc,"/tmp/root");
			dir = opendir(dirc);
			if (!dir)
			{
				SMTGW_LOG(LOG_LEVEL_ERR,"cannot open dir %s", dirc);
				return -1;
			}
			while ((d = readdir(dir)) != NULL)
			{
				if(strstr(d->d_name, filestr))
				{
					common_history_msg_restore_file(d->d_name, ct, STORE_JFFS);
				}
				usleep(atoi(nvram_default_get("restore_delay","20000")));
			}
			closedir(dir);
		}
		#endif
	}
#ifdef HAVE_FF8520230417O8CI
	mp->record_send_flag = 0;
#endif
}


int common_history_msg_restore_mqtt(ct_t *ct,  char *file)
{
	int trns= ct->proto;
	int ret = 0;
#ifdef HAVE_SMTGW_ITERATION
	if(trns==TRNS_PROTO_MQTT_FF) {
		return ret;
	}
#endif
#if defined(HAVE_FF62544000359005) || defined(HAVE_FF3620220217P3WK) || defined(HAVE_FF2220220408RFBP)
	if(trns==TRNS_PROTO_MQTT_FF)
	{
		ret = 0;
	}
	else if(trns==TRNS_PROTO_FF_MQTT_NEW) 
	{
		history_ff_mqtt_data_restore(ct, file);
		ret = 1;
	}	
#else
	if(trns==TRNS_PROTO_MQTT_FF||trns==TRNS_PROTO_FF_MQTT_NEW
#ifdef HAVE_FF9920230928Z1M9
		||trns==TRNS_PROTO_MQTT_ZF
#endif
#ifdef HAVE_FF6253300015819B_MQTT
		||trns==TRNS_PROTO_IOT_MQTT
#endif
		) {
		history_ff_mqtt_data_restore(ct, file);
		ret = 1;
	}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
	if(trns==TRNS_PROTO_JETLINKS)
	{
		ret = 0;
	}
#endif
#ifdef HAVE_FF6253300015819B_AES
	if(trns==TRNS_PROTO_AES_MQTT)
	{
		ret = 0;
	}
#endif
	return ret;
}
void common_history_msg_restore_other(ct_mqtt_t *mp, char *file)
{
	FILE *fp = fopen(file, "r");
	
	if(!fp)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "open %s fail", file);
		return 0;
	}

	char buf[HISTORY_BUF_LEN]="";
#ifdef HAVE_FF8520230417O8CI
	cJSON * root =  cJSON_CreateObject();
	YSD_Record_Head_Message(root);
	cJSON * info =  cJSON_CreateObject();
	cJSON_AddItemToObject(root, "info", info);
	int recordNum = YSD_get_recordNum(file);
	cJSON_AddNumberToObject(info, "recordNum", recordNum);
	cJSON * record =  cJSON_CreateArray();
	cJSON_AddItemToObject(info, "record", record);
#endif
	while(fgets(buf, sizeof(buf), fp)) 
	{
		extern struct mosquitto *mosq_g;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "=======%s==========", file);
		extern unsigned char mqtt_pubtopic[64];
		smtgw_set_mqtt_time();
#ifdef HAVE_LK
		usleep(10*1000);
		lk_update_UT(buf);
#endif
		pthread_mutex_lock(&mp->history_data.mutex);
		while (mp->history_data.datalen)
		{
			usleep(100*1000);
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "wait restore_packlen = 0");
		}
#ifdef HAVE_FF3620220217P3WK
		int num = 0;
		uint8_t history_data[HISTORY_BUF_LEN] = "";
		num = sscanf(buf, "%[^|]|%[^|]", &mp->pubtopic, &history_data);
		if(num == 2)
		{
			mp->history_data.datalen= strlen(history_data);
			memcpy(mp->history_data.data,history_data,mp->history_data.datalen);
		}
#elif HAVE_FF2220220408RFBP
		int num = sscanf(buf, "%[^'@']@%[^'@']", mp->history_data.data, mp->pubtopic);
		if(num == 2)
		{
			mp->history_data.datalen = strlen(mp->history_data.data);
		}
#elif HAVE_FF8520230417O8CI
		YSD_history_pack(record, mp, buf);
#elif HAVE_FF62532000562275_JETLINK
		mp->history_data.datalen= strlen(buf)-1;
		if(mp->history_data.datalen < 0)
		{
			mp->history_data.datalen = 0;
		}
		memcpy(mp->history_data.data,buf,mp->history_data.datalen);
#else
		mp->history_data.datalen= strlen(buf)-2;
		if(mp->history_data.datalen < 0)
		{
			mp->history_data.datalen = 0;
		}
		memcpy(mp->history_data.data,buf,mp->history_data.datalen);
#endif
		mp->history_data.send_flag = 1;
		pthread_mutex_unlock(&mp->history_data.mutex);
		
		usleep(10 * 1000);
		
	}
	fclose(fp);
#ifdef HAVE_FF8520230417O8CI
	mp->history_data.datalen= strlen(buf)-2;
	memcpy(mp->history_data.data,buf,mp->history_data.datalen);
	uint8_t *msg = cJSON_PrintUnformatted(root);
	if(msg != NULL)
	{
		mp->history_data.datalen = strlen(msg);
		memcpy(mp->history_data.data,msg,mp->history_data.datalen);
		PRINT_APP_TRACE(mp->history_data.data, mp->history_data.datalen);
		mp->history_data.send_flag = 1;
	}
	cJSON_Delete(root);
	free(msg);
#endif
}

int common_history_msg_restore_file(char *dirfile, ct_t *ct, int mode)
{
	ct_mqtt_t *mp = &ct->pa.mqtt_s;
	//int mode = mp->store_mode;
	char file[128]="";
	if(mode==STORE_MEM) 
	{
		sprintf(file, "/tmp/root/%s", dirfile);
	}
	else if (mode == STORE_EMMC)
	{
		sprintf(file, "/tmp/sda1/%s", dirfile);
	}
	else if(mode==STORE_TF)
	{
		sprintf(file, "%s%d/%s", TF_DIR, ct->idx + 1, dirfile);
	}
	#ifdef HAVE_FF3920230828PADJ
	else if(mode==STORE_JFFS) {
		sprintf(file,"FF_BKDATA_C%d", ct->idx+1);
	}
	
	
	#endif

	if(!common_history_msg_restore_mqtt(ct, file)) 
	{
		common_history_msg_restore_other(mp, file);
	}
#ifdef HAVE_LIBPREALLOC

	if(mode==STORE_TF)
	{
		if(mp->clear_data) 
		{
			unlink(file);
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "clear %s", mp->ff_data);
			del_file_by_name(mp->ff_data,dirfile,1);
			
		}

	}
#elif HAVE_FF3920230828PADJ
	if(mode==STORE_JFFS) 
	{
		if(mp->clear_data) {
			unlink(file);
			SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)clear %s", __func__, __LINE__, mp->ff_data);
			if(ct->idx+1==1){
				system("rm -rf /jffs/tmp/FF_BKDATA_C1");
				nvram_set("jffs_store_line1","0");
			}
			else if(ct->idx+1==2){
				system("rm -rf /jffs/tmp/FF_BKDATA_C2");
				nvram_set("jffs_store_line2","0");
			}
			else if(ct->idx+1==3){
				system("rm -rf /jffs/tmp/FF_BKDATA_C3");
				nvram_set("jffs_store_line3","0");
			}
			else if(ct->idx+1==4){
				system("rm -rf /jffs/tmp/FF_BKDATA_C4");
				nvram_set("jffs_store_line4","0");
			}
			else if(ct->idx+1==5){
				system("rm -rf /jffs/tmp/FF_BKDATA_C5");
				nvram_set("jffs_store_line5","0");
			}
			
		}else {
			;
		}
	}
	else 
	{
		unlink(file);
	}
#endif
	if(mode == STORE_EMMC) {
		if(mp->clear_data) {
			unlink(file);
		}
	}
	else if(mode == STORE_MEM) {
		unlink(file);
	}
}

#ifdef HAVE_FF6251100081521B
int is_xasn_mqtt_disuptime = 0;
#endif

int common_trnspro_data_store_match(int trnspro)
{
	int ret = 0;

	if(trnspro==TRNS_PROTO_MQTT_FF||trnspro==TRNS_PROTO_BAIDU_IOT
			||trnspro==TRNS_PROTO_FF_MQTT_NEW
#ifdef HAVE_MQTT_ONENET
			||trnspro==TRNS_PROTO_ONENET
			||trnspro==TRNS_PROTO_ONENET_IOT
			||trnspro==TRNS_PROTO_ONENET_STUDIO
#endif
#ifdef HAVE_FF625420001837F4_YK
			||trnspro==TRNS_PROTO_YK_MQTT
#endif
			||trnspro==TRNS_PROTO_KANEDA||trnspro==TRNS_PROTO_MIXIOT
#ifdef HAVE_ROMA_FF62537000140D17
			||trnspro==TRNS_PROTO_ROMA
#endif
#ifdef HAVE_FF62542000125940
			||trnspro==TRNS_PROTO_QLS_MQTT
#endif
#ifdef HAVE_FF6251100081521B
            ||trnspro==TRNS_PROTO_XASN
#endif
#ifdef HAVE_FF7220200404H394_F3X26Q_GW
			||trnspro==TRNS_SP_MQTT
#endif
#ifdef HAVE_FF3720200421ESEJ
			||trnspro==TRNS_PROTO_HTTP
#endif
#ifdef HAVE_FF1220210121KN7Q
			||trnspro==TRNS_PROTO_MQTT_HM
#endif
#ifdef HAVE_FF9920230928Z1M9
			||trnspro==TRNS_PROTO_MQTT_ZF
#endif
#ifdef HAVE_FF2220220408RFBP
		    ||trnspro==TRNS_PROTO_TXY
#endif
#ifdef HAVE_FF62535000239393_FG100
			||trnspro==TRNS_PROTO_YD_MQTT
#endif
#ifdef HAVE_FF62531000190319_MQTT
			||trnspro==TRNS_PROTO_PANDA_MQTT
#endif
#ifdef HAVE_FF8520230417O8CI
			||trnspro==TRNS_PROTO_YSD_MQTT
#endif
#ifdef HAVE_FF625310004168A1_AKS
			||trnspro==TRNS_PROTO_AKS_MQTT
#endif
#ifdef HAVE_FF62532000562275_JETLINK
			||trnspro==TRNS_PROTO_JETLINKS
#endif
#ifdef HAVE_FF6253300015819B_MQTT
			||trnspro==TRNS_PROTO_IOT_MQTT
#endif
#ifdef HAVE_FF6253300015819B_AES
			||trnspro==TRNS_PROTO_AES_MQTT
#endif
#ifdef HAVE_HUAWEI_IOTDA
			||trnspro==TRNS_PROTO_HUAWEI_IOTDA
#endif
		 ) {
		 ret = 1;
	}

	return ret;
}

#ifdef HAVE_FF3920230828PADJ

int data_change_check_common_FF3920230828PADJ(int trnspro,int svrchn, ct_t *ct)
{
	plc_t *elm;
	struct list_head *list;
	struct list_head *q;
	int check_change_flag=0;

	ct_mqtt_t *p = &ct->pa.mqtt_s;


	list_for_each_safe(list, q, &plc_list) {
		elm = list_entry(list, plc_t, chn_node);
		pthread_mutex_lock(&elm->data_change[svrchn-1].mutex);
		if(elm->data_change_flag==1)
		{
			elm->data_change_flag=0;
			check_change_flag=1;
			
			
		}
		pthread_mutex_unlock(&elm->data_change[svrchn-1].mutex);
	}

	if(check_change_flag==1){
		return 1;
	}
	else
		return 0;
}


#endif

void common_trnspro_data_store(ct_t *c, time_t timenow)
{
	ct_mqtt_t *p = &c->pa.mqtt_s;
	int trnspro = c->proto;
	int i = c->idx;

	if(trnspro!=TRNS_PROTO_XASN)
	{
		p->last_time_report = timenow;
	}

#ifdef HAVE_FF62533000172974
	if(p->svrchken) 
	{
		if(!(FF62533000172974_Get_server_Init()&&FF62533000172974_Svr_Offline())) 
		{
			return;
		}
	}
#endif
#ifdef HAVE_SQLITE_HISTORY_DATA
				if(p->datastore==1 && p->store_mode==3 && p->clear_data==1)
				{
					sqlite_early_data_check(&ct[i]);
				}
#endif
				//if(!nvram_match(connstat,"1")&&p->datastore) {
					if(trnspro==TRNS_PROTO_BAIDU_IOT) 
					{
						Baidu_Iot_Periodic_Reporting(&ct[i]);
					}
					else if(trnspro==TRNS_PROTO_FF_MQTT_NEW) {
#ifdef HAVE_FF62533000172974
						FF62533000172974_Pack_Report_Data_V25(&ct[i]);
#else
						FF_MQTT_Pack_Report_Data_V25(&ct[i]);
#endif
					}
					#ifdef HAVE_FF62536000162198
					else if(trnspro==TRNS_PROTO_ZHENG_BANG){
						report_ff_msg_all_v25_Bang(&ct[i]);
					}
					#endif
#ifdef HAVE_FF62533000243162
					else if(trnspro==TRNS_PROTO_KANEDA)
					{
						kaneda_report_all_v25(&ct[i]);
					}
#endif
#ifdef HAVE_FF625410001196A0
					else if(trnspro==TRNS_PROTO_MIXIOT)
					{
						MIXIOT_Periodic_Reporting(&ct[i]);
					}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
					else if(trnspro==TRNS_PROTO_ROMA)
					{
						Roma_Periodic_Reporting(&ct[i]);
					}
#endif
#ifdef HAVE_FF625420001837F4_YK
					else if(trnspro==TRNS_PROTO_YK_MQTT)
					{
						yk_msg_report(&ct[i]);
					}
#endif
#ifdef HAVE_FF62542000125940
					else if(trnspro==TRNS_PROTO_QLS_MQTT)
					{
						FF62542000125940_Pack_Report_Data(&ct[i]);
					}
#endif
#ifdef  HAVE_FF62564000194A7B
					else if(trnspro==TRNS_PROTO_KC) {
						FF62564000194A7B_Report(&ct[i]);
					}
#endif
#ifdef HAVE_FF7220200404H394_F3X26Q_GW
					else if(trnspro==TRNS_SP_MQTT){
						sp_mqtt_report_all_v25(&ct[i]);
					}
#endif
#ifdef HAVE_FF3720200421ESEJ
	else if(trnspro==TRNS_PROTO_MQTT_FF)
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"##################MQTT store\n");
		FF3720200421ESEJ_Pack_Report_Data(&ct[i]);
	}
	else if(trnspro==TRNS_PROTO_HTTP)
	{
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"##################HTTP store\n");
	//FF3720200421ESEJ_Device_Data_Message_Reply_2(&ct[i]);
	}
#endif
#ifdef HAVE_FF1220210121KN7Q
	else if(trnspro==TRNS_PROTO_MQTT_HM){
		FF1220210121KN7Q_report(&ct[i]);
	}
#endif
#ifdef HAVE_FF2220220408RFBP
				 	else if(trnspro==TRNS_PROTO_TXY){
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---");
						Tengxunyun_Periodic_Reporting(&ct[i]);
					}
#endif
#ifdef HAVE_FF62531000190319_MQTT
					else if(trnspro==TRNS_PROTO_PANDA_MQTT)
					{
						FF62531000190319_Periodic_Reporting(&ct[i]);
					}
#endif
#ifdef HAVE_FF1220210121KN7Q
	else if(trnspro==TRNS_PROTO_MQTT_HM){
		FF1220210121KN7Q_report(&ct[i]);
	}
#endif
#ifdef HAVE_MQTT_ONENET
					else if(trnspro==TRNS_PROTO_ONENET_STUDIO)
					{
						Onenet_Report_All_v25(TRNS_PROTO_ONENET_STUDIO, &ct[i]);
					}
#endif
#ifdef HAVE_FF9920230928Z1M9
	else if(trnspro==TRNS_PROTO_MQTT_ZF){
		FF9920230928Z1M9_report_all(&ct[i]);
	}
#endif
	else if(trnspro == TRNS_PROTO_HUAWEI_IOTDA) {
		huawei_iotdata_properties_report(&ct[i]);
	}
#ifdef HAVE_FF8520230417O8CI
					else if(trnspro==TRNS_PROTO_YSD_MQTT)
					{
						YSD_Periodic_Reporting(&ct[i]);
					}
#endif
#ifdef HAVE_FF625310004168A1_AKS
					else if(trnspro==TRNS_PROTO_AKS_MQTT)
					{
						AKS_Periodic_Reporting(&ct[i]);
					}
#endif
					else {
#ifdef HAVE_FF6253100070470A
						report_FF6253100070470A_all(&ct[i]);
#elif HAVE_LK
						lk_report_msg(&ct[i]);
#elif HAVE_FF0420211209DXGL
						FF0420211209DXGL_Report(&ct[i]);
#elif HAVE_FF5620211129SI74
		FF5620211129SI74_Report(&ct[i]);
#elif HAVE_FF27202111292Y68
						FF27202111292Y68_report_mqtt_msg(&ct[i], 0, NULL);
#elif HAVE_FF62561000158A92
						FF62561000158A92_Periodic_Reporting(&ct[i]);
#elif HAVE_FF6252100019923C_THINGSBOARD
						THINGSBOARD_Periodic_Reporting(&ct[i]);
#elif HAVE_FF6251100081521B
                        if(is_xasn_mqtt_disuptime != 0)
                        {
                            xasn_report_all_v25(&ct[i]);
                            p->last_time_report = timenow;
                        }
#elif HAVE_FF62544000359005
						FF62544000359005_Periodic_Reporting(&ct[i]);
#elif HAVE_FF3620220217P3WK
						FF3620220217P3WK_Periodic_Reporting(&ct[i]);
#else
#ifdef HAVE_FF3920230828PADJ
	int svrchn_i,change_flag=0;

	for(svrchn_i=1;svrchn_i<6;svrchn_i++){
		change_flag=data_change_check_common_FF3920230828PADJ(trnspro,svrchn_i, &ct[i]);
		if(change_flag==1){
			report_ff_msg_all_v25(&ct[i]);
		}
	}
#else
		report_ff_msg_all_v25(&ct[i]);
#endif
#endif
	}
						
}

void common_trnspro_data_restore(ct_t *c)
{
	ct_mqtt_t *p = &c->pa.mqtt_s;
	p->restoremsgflag = 0;
	int trnspro=c->proto;
	int i = c->idx;

	char connstat[48]="";
	sprintf(connstat, "connstat%d", i+1);

	int f = 0;
			
#ifdef HAVE_FF6251100081521B
	if(trnspro==TRNS_PROTO_XASN)
	{
		xasn_history_msg_restore(&ct[i], 0);
		f = 1;
	}		
#elif HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	if(trnspro == TRNS_IOT_PLATFORM_ACCESS_PROTOCOL) {
		iot_dev_history_data_restore(c);
		f=1;
	}
#elif defined(HAVE_FF3720200421ESEJ)
	if(trnspro==TRNS_PROTO_MQTT_FF)
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"##################MQTT restore\n");
		FF3720200421ESEJ_MQTT_history_msg_restore(&ct[i]);
		f=1;
	}
	else if(trnspro==TRNS_PROTO_HTTP)
	{
		char datastore[64]="";
		sprintf(datastore,"datastore%d", i+1);
		if(nvram_match(connstat,"1") && nvram_match("http_reconn_flag", "1") && nvram_match(datastore, "1"))
		{
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"##################HTTP restore\n");
			nvram_unset("http_reconn_flag");
			FF3720200421ESEJ_HTTP_history_msg_restore(&ct[i]);
		}
		f = 1;
	}
#endif
#ifdef HAVE_FF59202101221IBC
	if (trnspro == TRNS_PROTO_HTTP)
	{
		char datastore[64] = "";
		sprintf(datastore, "datastore%d", i + 1);
		if (nvram_match(connstat, "1") && nvram_match(datastore, "1"))
		{
			APP_TRACE("##################HTTP restore\n");
			FF59202101221IBC_HTTP_history_msg_restore(&ct[i]);
		}
		f = 1;
	}
#endif
         if(!f) 
		 {
			common_history_msg_restore(&ct[i]);
         }
#ifdef HAVE_FF62533000172974
	if(p->svrchken) 
    		{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "history_msg_restore done, exit");
		nvram_unset("history_store");
		exit(0);
	}
#endif
			
}

void common_multct_data_store_check(time_t timenow)
{
	int i;
	int centcnt = atoi(nvram_safe_get("centercnt"));
	int f = 0;
	for(i=0;i<centcnt;i++) 
	{
		int trnspro = ct[i].proto;
		if(common_trnspro_data_store_match(trnspro)) 
		{
			ct_mqtt_t *p = &ct[i].pa.mqtt_s;
			char connstat[48]="";
			sprintf(connstat, "connstat%d", i+1);
#ifdef HAVE_FF6251100081521B
			time_t timep;
			struct tm *px, pp;
			time(&timep);
			localtime_r(&timep, &pp);
			px = &pp;
			if(is_xasn_mqtt_disuptime != 1)
			{
			    if(trnspro==TRNS_PROTO_XASN)
			    {
			        if((px->tm_sec > 40 && px->tm_sec <= 50))
			        {
			            is_xasn_mqtt_disuptime = 1;
			        }
			    }
			}
#endif	
			if((timenow-p->last_time_report)>=p->mqtt_keepalive)
			{
				if(!nvram_match(connstat,"1")&&p->datastore) 
				{
					common_trnspro_data_store(&ct[i], timenow);
					f = 1;
				}
			}
			if(nvram_match(connstat,"1")&&p->datastore&&p->restoremsgflag) 
			{
				common_trnspro_data_restore(&ct[i]);
			}
		}
#ifdef HAVE_FF4020230313O48U
		else if(trnspro==TRNS_PROTO_HJ212)
		{
			char connstat[48]="";
			sprintf(connstat, "connstat%d", i+1);
			hj212_t *p = &ct->pa.hj212;
			
			if(nvram_match(connstat,"1")&&p->datastore&&p->restoremsgflag)
			{
				p->restoremsgflag = 0;
				HJ212_history_msg_restore(&ct[i]);
			}
		}
#endif
#ifdef HAVE_FF1220210311EDSU
		else if(trnspro==TRNS_PROTO_HTTP)
		{
			ct_mqtt_t *p = &ct[i].pa.mqtt_s;
			if((timenow-p->last_time_report)>=p->mqtt_keepalive)
			{
				p->last_time_report = timenow;
				towencrane_msg_restore(&ct[i]);
			}
		}
#endif

	}
	if(f)
	{
		common_early_data_check();
	}
}

void common_byte_order_switch_bystr(unsigned char *in, unsigned char *out, int len, char *sw)
{
	int i = 0;
	
	for(i=0;i<len;i++) {
		out[i] = in[sw[i]-'A'];
	}
}

void common_byte_order_switch_unit(unsigned char *in, unsigned char *out, int len, int mode)
{
	int i = 0;

	char sw16[][16] = {
		"AB",
		"BA",
	};
	char sw32[][16] = {
		"ABCD",
		"DCBA",
		"CDAB",
		"BADC",
	};
	char sw64[][16] = {
		"ABCDEFGH",
		"HGFEDCBA",
		"GHEFCDAB",
		"BADCFEHG",
	};
	
	char (*p)[16] = sw32;

	if(len<=2) {
		p = sw16;
		len = 2;
	}
	else if(len==8) {
		p= sw64;
	}
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "%s", p[mode]);
	for(i=0;i<len;i++) {
		out[i] = in[p[mode][i]-'A'];
	}
}

int common_get_byte_order(plc_t *p,int diremode,  int datatype)
{
	int byteoder = 0;
	if(diremode==DIRE_DOWN) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "$$$$$wirte");
	}
	
	if(datatype==DATA_UINT8||datatype==DATA_INT16||datatype==DATA_UINT16||datatype==DATA_BCD16||
		datatype==DATA_HEX_16||datatype==DATA_BINARY_16) {
		if(diremode==DIRE_UPPER) {
			byteoder = p->bit16_order_switch;
		}else {
			byteoder = p->bit16_order_switch_d;
		}
		
	}else if(datatype==DATA_UINT32||datatype==DATA_INT32||datatype==DATA_BCD32||
		datatype==DATA_HEX_32||datatype==DATA_BINARY_32){
		if(diremode==DIRE_UPPER) {
			byteoder = p->bit32_order_switch;
		}else {
			byteoder = p->bit32_order_switch_d;
		}
		
	}else if(datatype==DATA_FLOAT){
		if(diremode==DIRE_UPPER) {
			byteoder = p->flt32_order_switch;
		}else {
			byteoder = p->flt32_order_switch_d;
		}
		
	}
#if defined(HAVE_FF772000000629B4)
	else if (datatype == DATA_FLOAT_INVERT)
	{
		// if(diremode==DIRE_UPPER) {
		//	byteoder = p->flt32_order_switch;
		// }else {
		byteoder = p->flt32_order_switch_d;
		//}
	}
#endif
	else if(datatype==DATA_INT_64){
		if(diremode==DIRE_UPPER) {
			byteoder = p->bit64_order_switch;
		}else {
			byteoder = p->bit64_order_switch_d;
		}
		
	}
	else if(datatype==DATA_FLOAT_64){
		if(diremode==DIRE_UPPER) {
			byteoder = p->flt64_order_switch;
		}else {
			byteoder = p->flt64_order_switch_d;
		}
		
	}
	else if(datatype==DATA_STRING){
		if(diremode==DIRE_UPPER) {
			byteoder = p->str_order_switch;

		}else {
			byteoder = p->str_order_switch_d;
		}
		
	}
	else {
		return -1;
	}

	return byteoder;
}

void common_byte_order_switch(int diremode, unsigned char *in, int len, plc_t *p, int datatype)
{

	int steplen = LibGetLenByAddressType(datatype);

	if(datatype==DATA_BIT) return;
	if((steplen==1)&&(len==1)) return;
	if((steplen==DATA_UINT8)&&(len>1)) return;
	
	int byteoder = 0;

	unsigned char *tmp = malloc(len);
	byteoder = common_get_byte_order(p,  diremode,  datatype);
#ifdef HAVE_FF62544000694C6D
	if(datatype==DATA_CURVE){
		byteoder = p->curve_order_switch;
		steplen = 2;
	}
#endif
	if(byteoder<0) return;
	
	int i = 0, j = 0;
	while(i<len) {
#ifdef HAVE_FF62544000694C6D
		if(datatype==DATA_CURVE && i < 96){
			tmp[j]=in[i];
			i+=1;
			j+=1;
			continue;
		}
#endif
		common_byte_order_switch_unit(in+i, tmp+i, steplen, byteoder);
		i+=steplen;
	}

	memcpy(in, tmp, len);
	free(tmp);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "sw:");
	SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, len, in);
}

int common_get_change_node_value(plc_data_node_t *elm, unsigned char *value, unsigned char *databuf)
{

	int ret = 0;
	unsigned char datatype = elm->datatype;

	int nodelen = LibGetLenByAddressType(datatype);
	
	switch(datatype)
	{
		case DATA_BIT:
		{
			if(elm->cnt==1) {
				unsigned char ch = databuf[0];
				if(elm->databuf[0]>=0x80) {
					ch = elm->databuf[0]-0x80;
				}
				sprintf(value, "%d", ch);
			}else {
				int bitidx = get_regst_address(elm->startaddr, 0);
				unsigned char ch= get_bit(databuf, bitidx);
				sprintf(value, "%d", ch);
			}
			
			break;
		}
		case DATA_UINT8:
		{
			sprintf(value, "%lu", databuf[0]);
			break;
		}
		case DATA_INT16:
		case DATA_UINT16:
		{
			unsigned short dataval = 0;
			memcpy(&dataval, databuf, nodelen);
			dataval= htons(dataval);
			if(datatype==DATA_UINT16) {
				sprintf(value, "%lu", dataval);
			}
			else {
				sprintf(value, "%d", dataval);
			}
			break;
		}
		case DATA_INT32:
		case DATA_UINT32:
		{
			unsigned int dataval = 0;
			memcpy(&dataval, databuf, nodelen);
			dataval= htonl(dataval);
		if (datatype == DATA_UINT32)
#if defined(HAVE_FF772000000629B4)
		case DATA_FLOAT_INVERT:
#endif
		{
				sprintf(value, "%lu", dataval);
			}
			else {
				sprintf(value, "%d", dataval);
			}
			break;
		}
		case DATA_FLOAT:
		{
			long int dataval = 0;
			
			memcpy(&dataval, databuf, 4);
			dataval= htonl(dataval);

			float *tmpf = &dataval;
			float tmpf1 = *tmpf;
		#ifdef HAVE_SMTGW_FLOAT_TWO
		sprintf(value, "%.2f", tmpf1);
		#else
		sprintf(value, "%f", tmpf1);
		#endif
			break;
		}
		case DATA_STRING:
		{
			sprintf(value, "%s", databuf);
			break;
		}
		case DATA_BCD16:
		case DATA_BCD32:
		{

			int ii;
			int len = 2;
			
			unsigned char data[5]="";
			if(elm->datatype==DATA_BCD32) {
				memcpy(data, databuf, nodelen);
				len = 4;
			}else {
				len = 2;
				data[0]=databuf[1];
				data[1]=databuf[0];
			}
			int r = 0;
			for(ii=0;ii<len;ii++) {
				r += sprintf(value+r, "%X%X", data[len-1-ii]>>4, data[len-1-ii]&0x0F);
				
			}
			
			break;
		}
		case DATA_HEX_16:
		case DATA_HEX_32:
		{
			unsigned char pRet[128] = "";
			int ii;
			int len = 2;
			int r = 0;
		
			unsigned char data[4]="";
			if(elm->datatype==DATA_HEX_32) {
				memcpy(databuf, databuf, 4);
				len = 4;
			}else {
				len = 2;
				data[0]=databuf[1];
				data[1]=databuf[0];
			}
			for(ii=0;ii<len;ii++) {
				r += sprintf(value+r, "%02X", data[ii]);
			}

			break;
		}

		case DATA_BINARY_16:
		case DATA_BINARY_32:
		{
			int len = 2;
			char tmp[64]="";
			char  *pRet = tmp;
			int offset = 0;
			
			unsigned char data[5]="";
			if(elm->datatype==DATA_BINARY_32) {
				memcpy(databuf, databuf[offset], 4);
				len = 4;
			}else {
				len = 2;
				data[0]=databuf[offset+1];
				data[1]=databuf[offset];
			}
			
			int idx = 0, ii=0;
			for(ii=0; ii<len; ii++){
				int j=0;
				for(j=0; j<8; j++){
					unsigned char ch;
					ch = get_bit(&data[ii], 7-j);
					//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"ch===%d", ch);
					if(ch==1) {
						value[idx++]='1';
					}else {
					 	value[idx++]='0';
					}
				}
			}	
			break;
		}
		case DATA_FLOAT_64:
		{
			int offset = 0;

		double tmpf1;
		char plcval[64] = "";
		memcpy(&tmpf1, databuf[offset], 8);
		offset += 8;
		#ifdef HAVE_SMTGW_FLOAT_TWO
		sprintf(value, "%.2f", tmpf1);
		#else
		sprintf(value, "%f", tmpf1);
		#endif

			break;
						
		}
	}

	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%s=%s", dataname, value);
	return strlen(value);
}


int common_get_node_value(int idx, plc_data_node_t *elm, char *dataname, unsigned char *value, unsigned char mode)
{

	int ret = 0;
	unsigned char datatype = elm->datatype;
	
	char *portid = elm->portid;
	
	if(elm->cnt==1) 
	{
#ifdef HAVE_FF62511000835C60
		int *data_type = datatype;
		ret = FF62511000835C60_get_dataname(elm, dataname, &data_type, 1);
		datatype = data_type;
#else
		sprintf(dataname, "%s", elm->portid);
#endif
	}
	else 
	{
		if(datatype==DATA_STRING||datatype==DATA_STRING_CHAR) 
		{
#ifdef HAVE_FF62511000835C60
			int *data_type = datatype;
			ret = FF62511000835C60_get_dataname(elm, dataname, &data_type, idx);
			datatype = data_type;
#else
			sprintf(dataname, "%s", elm->portid);
#endif
		}
		else 
		{
#ifdef HAVE_FF62511000835C60	
			int *data_type = datatype;
			ret = FF62511000835C60_get_dataname(elm, dataname, &data_type, idx);
			datatype = data_type;
#else
			sprintf(dataname, "%s%d", elm->portid, idx+1);
#endif

		}
	}

	if(elm->iv) 
	{
		return 0;
	}

	int nodelen = LibGetLenByAddressType(datatype);
	
	switch(datatype)
	{
		case DATA_BIT:
		{
			if(elm->cnt==1) 
			{
				unsigned char ch = elm->databuf[0];
				if(elm->databuf[0]>=0x80) 
				{
					ch = elm->databuf[0]-0x80;
				}
				sprintf(value, "%d", ch);
			}
			else 
			{
				int bitidx = get_regst_address(elm->startaddr, 0);
				unsigned char ch= get_bit(elm->databuf, bitidx+idx);
				sprintf(value, "%d", ch);
			}
			
			break;
		}
		case DATA_UINT8:
		{
			sprintf(value, "%lu", elm->databuf[idx]);
			break;
		}
		case DATA_INT16:
		case DATA_UINT16:
		{
			int offset = nodelen*idx;
			short dataval = 0;
			memcpy(&dataval, &elm->databuf[offset], nodelen);
			dataval= htons(dataval);
			if(datatype==DATA_UINT16) 
			{
				sprintf(value, "%lu", dataval&0xffff);
			}
			else 
			{
				sprintf(value, "%d", dataval);
			}
			break;
		}
		case DATA_INT32:
		case DATA_UINT32:
		{
			int offset = nodelen*idx;
#ifdef HAVE_FF62511000835C60
			if(ret > 0)
			{
				offset = ret;
			}
#endif
			int dataval = 0;
			memcpy(&dataval, &elm->databuf[offset], nodelen);
			dataval= htonl(dataval);
		if (datatype == DATA_UINT32)
#if defined(HAVE_FF772000000629B4)
		case DATA_FLOAT_INVERT:
#endif
		{
				sprintf(value, "%lu", dataval);
			}
			else {
				sprintf(value, "%d", dataval);
			}
			break;
		}
		case DATA_FLOAT:
		{
			long int dataval = 0;
			int offset = nodelen*idx;
			memcpy(&dataval, &elm->databuf[offset], 4);
			dataval= htonl(dataval);

			float *tmpf = &dataval;
			float tmpf1 = *tmpf;
		#ifdef HAVE_SMTGW_FLOAT_TWO
		sprintf(value, "%.2f", tmpf1);
		#else
		sprintf(value, "%f", tmpf1);
		#endif
			break;
		}
		case DATA_STRING:
		case DATA_STRING_CHAR:
		{
			sprintf(value, "%s", elm->databuf);
			break;
		}
		case DATA_BCD16:
		case DATA_BCD32:
		{

			int ii;
			int len = 2;
			int offset = nodelen*idx;
			unsigned char databuf[5]="";
			if(elm->datatype==DATA_BCD32) {
				memcpy(databuf, &elm->databuf[offset], nodelen);
				len = 4;
			}else {
				len = 2;
				databuf[0]=elm->databuf[offset+1];
				databuf[1]=elm->databuf[offset+0];
			}
			int r = 0;
			for(ii=0;ii<len;ii++) {
				r += sprintf(value+r, "%X%X", databuf[len-1-ii]>>4, databuf[len-1-ii]&0x0F);
				
			}
			
			break;
		}
		case DATA_HEX_16:
		case DATA_HEX_32:
		{
			unsigned char pRet[128] = "";
			int ii;
			int len = 2;
			int r = 0;
			int offset = nodelen*idx;
			unsigned char databuf[4]="";
			if(elm->datatype==DATA_HEX_32) {
				memcpy(databuf, &elm->databuf[offset], 4);
				len = 4;
			}else {
				len = 2;
				databuf[0]=elm->databuf[offset+1];
				databuf[1]=elm->databuf[offset+0];
			}
			for(ii=0;ii<len;ii++) {
				r += sprintf(value+r, "%02X", databuf[ii]);
			}

			break;
		}

#ifdef HAVE_FF62544000694C6D
		case DATA_CURVE:
		{
			 sprintf(value, "%s", elm->datalen>0?"Running":"Empty");
			 break;
		}
		case DATA_CUSTOM:
		{
			sprintf(value, "%s", elm->datalen>0?"Running":"Empty");
			break;
		}
#endif
		case DATA_BINARY_16:
		case DATA_BINARY_32:
		{
			int len = 2;
			char tmp[64]="";
			char  *pRet = tmp;
			int offset = nodelen*idx;
			
			unsigned char databuf[5]="";
			if(elm->datatype==DATA_BINARY_32) {
				memcpy(databuf, &elm->databuf[offset], 4);
				len = 4;
			}else {
				len = 2;
				databuf[0]=elm->databuf[offset+1];
				databuf[1]=elm->databuf[offset];
			}
			
			int idx = 0, ii=0;
			for(ii=0; ii<len; ii++){
				int j=0;
				for(j=0; j<8; j++){
					unsigned char ch;
					ch = get_bit(&databuf[ii], 7-j);
					//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"ch===%d", ch);
					if(ch==1) {
						value[idx++]='1';
					}else {
					 	value[idx++]='0';
					}
				}
			}	
			break;
		}
		case DATA_FLOAT_64:
		{
			int offset = idx*nodelen;

		double tmpf1;
		char plcval[64] = "";
		memcpy(&tmpf1, &elm->databuf[offset], 8);
		offset += 8;

		#ifdef HAVE_SMTGW_FLOAT_TWO
		sprintf(value, "%.2f", tmpf1);
		#else
		sprintf(value, "%f", tmpf1);
		#endif

			break;
						
		}
		case DATA_INT_64:
		{
			int offset = idx*nodelen;

			long long l=0;
			unsigned char tmp[8]="";
			memcpy(tmp, &elm->databuf[offset], 8);offset+=8;
			l = tmp[0];
			l=l*256+tmp[1];
			l=l*256+tmp[2];
			l=l*256+tmp[3];
			l=l*256+tmp[4];
			l=l*256+tmp[5];
			l=l*256+tmp[6];
			l=l*256+tmp[7];
			
			//char plcval[64]="";
			//memcpy(&tmpf1, &elm->databuf[offset], 8);offset+=8;
			sprintf(value, "%lld", l);

			break;
						
		}
	}

	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%s=%s", dataname, value);
	return strlen(value);
}

int common_get_node_value_2(int idx, plc_data_node_t *elm, char *newbuf, unsigned char *value)
{

	int ret = 0;
	unsigned char datatype = elm->datatype;

	int nodelen = LibGetLenByAddressType(datatype);
	
	switch(datatype)
	{
		case DATA_BIT:
		{
			if(elm->cnt==1) {
				unsigned char ch = newbuf[0];
				if(newbuf[0]>=0x80) {
					ch =newbuf[0]-0x80;
				}
				sprintf(value, "%d", ch);
			}else {
				int bitidx = get_regst_address(elm->startaddr, 0);
				unsigned char ch= get_bit(newbuf, bitidx+idx);
				sprintf(value, "%d", ch);
			}
			
			break;
		}
		case DATA_UINT8:
		{
			sprintf(value, "%lu", newbuf[idx]);
			break;
		}
		case DATA_INT16:
		case DATA_UINT16:
		{
			int offset = nodelen*idx;
			short dataval = 0;
			memcpy(&dataval, &newbuf[offset], nodelen);
			dataval= htons(dataval);
			if(datatype==DATA_UINT16) {
				sprintf(value, "%lu", dataval&0xffff);
			}
			else {
				sprintf(value, "%d", dataval);
			}
			break;
		}
		case DATA_INT32:
		case DATA_UINT32:
		{
			int offset = nodelen*idx;
			int dataval = 0;
			memcpy(&dataval, &newbuf[offset], nodelen);
			dataval= htonl(dataval);
		if (datatype == DATA_UINT32)
#if defined(HAVE_FF772000000629B4)
		case DATA_FLOAT_INVERT:
#endif
		{
				sprintf(value, "%lu", dataval);
			}
			else {
				sprintf(value, "%d", dataval);
			}
			break;
		}
		case DATA_FLOAT:
		{
			long int dataval = 0;
			int offset = nodelen*idx;
			memcpy(&dataval, &newbuf[offset], 4);
			dataval= htonl(dataval);

			float *tmpf = &dataval;
			float tmpf1 = *tmpf;
		#ifdef HAVE_SMTGW_FLOAT_TWO
		sprintf(value, "%.2f", tmpf1);
		#else
		sprintf(value, "%f", tmpf1);
		#endif
		break;
		}
		case DATA_STRING:
		{
			sprintf(value, "%s", newbuf);
			break;
		}
		case DATA_BCD16:
		case DATA_BCD32:
		{

			int ii;
			int len = 2;
			int offset = nodelen*idx;
			unsigned char databuf[5]="";
			if(elm->datatype==DATA_BCD32) {
				memcpy(databuf, &newbuf[offset], nodelen);
				len = 4;
			}else {
				len = 2;
				databuf[0]=newbuf[offset+1];
				databuf[1]=newbuf[offset+0];
			}
			int r = 0;
			for(ii=0;ii<len;ii++) {
				r += sprintf(value+r, "%X%X", databuf[len-1-ii]>>4, databuf[len-1-ii]&0x0F);
				
			}
			
			break;
		}
		case DATA_HEX_16:
		case DATA_HEX_32:
		{
			unsigned char pRet[128] = "";
			int ii;
			int len = 2;
			int r = 0;
			int offset = nodelen*idx;
			unsigned char databuf[4]="";
			if(elm->datatype==DATA_HEX_32) {
				memcpy(databuf, &newbuf[offset], 4);
				len = 4;
			}else {
				len = 2;
				databuf[0]=newbuf[offset+1];
				databuf[1]=newbuf[offset+0];
			}
			for(ii=0;ii<len;ii++) {
				r += sprintf(value+r, "%02X", databuf[ii]);
			}

			break;
		}

#ifdef HAVE_FF62544000694C6D
		case DATA_CURVE:
		{
			 sprintf(value, "%s", elm->datalen>0?"Running":"Empty");
			 break;
		}
		case DATA_CUSTOM:
		{
			sprintf(value, "%s", elm->datalen>0?"Running":"Empty");
			break;
		}
#endif
		case DATA_BINARY_16:
		case DATA_BINARY_32:
		{
			int len = 2;
			char tmp[64]="";
			char  *pRet = tmp;
			int offset = nodelen*idx;
			
			unsigned char databuf[5]="";
			if(elm->datatype==DATA_BINARY_32) {
				memcpy(databuf, &newbuf[offset], 4);
				len = 4;
			}else {
				len = 2;
				databuf[0]=newbuf[offset+1];
				databuf[1]=newbuf[offset];
			}
			
			int idx = 0, ii=0;
			for(ii=0; ii<len; ii++){
				int j=0;
				for(j=0; j<8; j++){
					unsigned char ch;
					ch = get_bit(&databuf[ii], 7-j);
					//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"ch===%d", ch);
					if(ch==1) {
						value[idx++]='1';
					}else {
					 	value[idx++]='0';
					}
				}
			}	
			break;
		}
		case DATA_FLOAT_64:
		{
			int offset = idx*nodelen;

			double tmpf1; 
			char plcval[64]="";
		memcpy(&tmpf1, &newbuf[offset], 8);
		offset += 8;
		#ifdef HAVE_SMTGW_FLOAT_TWO
		sprintf(value, "%.2f", tmpf1);
		#else
		sprintf(value, "%f", tmpf1);
		#endif

		break;
						
		}
		case DATA_INT_64:
		{
			int offset = idx*nodelen;

			long long l=0;
			unsigned char tmp[8]="";
			memcpy(tmp, &newbuf[offset], 8);offset+=8;
			l = tmp[0];
			l=l*256+tmp[1];
			l=l*256+tmp[2];
			l=l*256+tmp[3];
			l=l*256+tmp[4];
			l=l*256+tmp[5];
			l=l*256+tmp[6];
			l=l*256+tmp[7];
			sprintf(value, "%lld", l);

			break;
						
		}
	}

	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%s=%s", dataname, value);
	return strlen(value);
}


void common_acq_process_v25(plc_t *p)
{
	int centcnt = atoi(nvram_safe_get("centercnt"));
	int i;

	for(i=0;i<centcnt;i++) {
		p->data_change[i].send_flag = 1;
		
	}
}

unsigned char common_double_point_switch(double_point_t *dbp)
{
	unsigned char ch = 0;
#ifdef HAVE_FG100_FF78500000043BF6
	if((dbp->val[0]==0x00)&&(dbp->val[1]==0x00))
		ch = 0x00;
	else if((dbp->val[0]==0x00)&&(dbp->val[1]==0x01))
		ch = 0x01;
	else if((dbp->val[0]==0x01)&&(dbp->val[1]==0x00))
		ch = 0x02;
	else if((dbp->val[0]==0x01)&&(dbp->val[1]==0x01))
		ch = 0x03;
	
#else
	if(dbp->val[0]) {
		ch = ch|0x01;
	}
	if(dbp->val[1]) {
		ch = ch|0x02;
	}
#endif
	
	
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "val1:%d, val2:%d, ch:%d", dbp->val[0], dbp->val[1], ch);
	return ch;
}

unsigned char common_dnp3_double_point_switch(double_point_t *dbp)
{
	unsigned char ch = 0x41;
	
	if(dbp->val[1]) {
		ch = 0x81;
	}
	
	
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "val1:%d, val2:%d, ch:%d", dbp->val[0], dbp->val[1], ch);
	return ch;
}

void common_double_point_bzero(double_point_t *dbp)
{
	dbp->index = 0;
	dbp->val[0] = 0;
	dbp->val[1] = 0;
	dbp->addr = 0;
}

#ifndef HAVE_SMTGW_V26
int common_do_set(char *name, char *val)
{
	int ret = 0;
	if(nvram_match("io_out3_id",name)) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d ,vlaue:%d",  DO0_GE1_TXD1_OUTPUT0, atoi(val));
		if(nvram_match("io_out3", "1")) {
			set_gpio(DO0_GE1_TXD1_OUTPUT0, atoi(val));
#ifdef HAVE_FG100_FF78500000043BF6
			FF78500000043BF6_Relay_Pulse_check(DO0_GE1_TXD1_OUTPUT0, atoi(val));
#endif
		}else {
			SMTGW_LOG(LOG_LEVEL_WARN,"gpio set %d not allow!!!", DO0_GE1_TXD1_OUTPUT0);
		}
		ret =1;
	}
	if(nvram_match("relay_id",name)) {
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d ,vlaue:%d",  21, atoi(val));
		if(nvram_match("io_out4", "1")) {
			set_gpio(21, atoi(val));
#ifdef HAVE_FG100_FF78500000043BF6
			FF78500000043BF6_Relay_Pulse_check(21, atoi(val));
#endif
		}else {
			SMTGW_LOG(LOG_LEVEL_WARN,"gpio set 21 not allow!!!");
		}
		ret =1;
	}
	return ret;
	
}
#endif

void smtgw_pid_check(void)
{
	int i = 0, pid_t[10]= {0};
	find_app_by_name("smtgw", pid_t);

	for(i=0; pid_t[i] != 0; i++)
		if (i > 1)
		{
			exit(1);
		}
}

int have_chinese(unsigned char *in, int len)
{
	int i = 0;

	while(i<len) {
		if(in[i]>=0x80) return 1;
		i++;
	}

	return 0;
}

#ifdef HAVE_ICONV
//iInLen的长度不包括\0，应该用strlen。返回值是处理后的sOut长度     
int Gb2312ToUtf8(char *sOut, int iMaxOutLen, const char *sIn, int iInLen)     
{     
    char *pIn = (char *)sIn;     
    char *pOut = sOut;     
    size_t ret;     
    size_t iLeftLen=iMaxOutLen;     
    iconv_t cd;     
  
    cd = iconv_open("utf-8", "gbk");     
    if (cd == (iconv_t) - 1)     
    {     
        return -1;     
    }     
    size_t iSrcLen=iInLen;     
    ret = iconv(cd, &pIn,&iSrcLen, &pOut,&iLeftLen);     
    if (ret == (size_t) - 1)     
    {     
        iconv_close(cd);     
        return -1;     
    }     
  
    iconv_close(cd);     
  
    return (iMaxOutLen - iLeftLen);     
}    

//iInLen的长度不包括\0，应该用strlen。返回值是处理后的sOut长度     
int Utf16ToUtf8(char *sOut, int iMaxOutLen, const char *sIn, int iInLen)     
{     
    char *pIn = (char *)sIn;     
    char *pOut = sOut;     
    size_t ret;     
    size_t iLeftLen=iMaxOutLen;     
    iconv_t cd;     

    char *utf="utf-8";
    cd = iconv_open(utf, "utf-16");  
    if (cd == (iconv_t) - 1)     
    {     
        return -1;     
    }     
    size_t iSrcLen=iInLen;     
    ret = iconv(cd, &pIn,&iSrcLen, &pOut,&iLeftLen);     
    if (ret == (size_t) - 1)     
    {     
        iconv_close(cd);     
        return -1;     
    }     
  
    iconv_close(cd);     
  
    return (iMaxOutLen - iLeftLen);     
}    

#endif

int get_data_val_by_dataid(char *dataid, char *val)
{
	plc_data_node_t *dn = plc_mgmt_get_elm_2(dataid);
	if(!dn) return 0;

	int j = 0;

	for(j=0;j<dn->cnt;j++) {
		char dataname[DATA_ID_LEN]="";
		char dataval[256]="";
		common_get_node_value(j,  dn, dataname, dataval, 0);
		if(!strcmp(dataname, dataid)) {
			strcpy(val, dataval);
			return 1;
		}
	}

	return 0;
}

void switch_num_str(char *in, char *out)
{
	int len = strlen(in);
	int i = 0;
	int outlen = 0;
	int k = 0;
	char tmp[64]="";
	for(i;i<len;i++) {
		if(iscalcflag(in[i])) {
			
			if(k>0) {
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "str:%s\n", tmp);
				if(isnumstr(tmp)) {
					memcpy(out+outlen, tmp, k);outlen+=k;
				}else {
					char val[64]="";
					int r = 0;
#ifdef HAVE_EDGE_CALC
					 r = iec104_get_data_by_id(tmp, val);
#else
					 r = get_data_val_by_dataid(tmp, val);
#endif
					
					if(r) {
						memcpy(out+outlen, val, strlen(val));outlen+=strlen(val);
					}else {
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "portid:%s no found", tmp);
						return;
					}
				}
				memset(tmp, 0, sizeof(tmp));
				k=0;
			}
			out[outlen++]=in[i];
		}else {
			tmp[k++] = in[i];
		}
		
	}
	if(k>0) {
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "last str:%s\n", tmp);
		if(isnumstr(tmp)) {
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "out:%s, k=%d\n", out, k);
			memcpy(out+outlen, tmp, k);outlen+=k;
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "out:%s\n", out);
		}else {
			char val[64]="";
			int r = 0;
#ifdef HAVE_EDGE_CALC
			r = iec104_get_data_by_id(tmp, val);
#else
			r = get_data_val_by_dataid(tmp, val);
#endif
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "out:%s\n", out);
			memcpy(out+outlen, val, strlen(val));outlen+=strlen(val);
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "out:%s\n", out);
		}
	}

	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "out:%s\n", out);
	
}

float edge_calculation(char *calc, unsigned char *retout)
{
	//char calc[64]="(((A2-886)*A1*(A2+3)+A3)*90)/A2";
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "calcstr:%s", calc);
	if(strlen(calc)==0) {
		return 0;
	}
	char out[256]="";
	eatspace(calc, ' ');
	switch_num_str(calc, out);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "calcstr out:%s", out);
	float f = 0;
	if(strlen(out)>0) {
		f =  getcalcret_v25(out, retout);          
    	}
	//memcpy(retout, &f, 4);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "calcstr out f :%s", retout);
	return f;
}

double edge_calculation_genyun4(char *calc, unsigned char *retout)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "calcstr:%s", calc);
	if(strlen(calc)==0) {
		return 0;
	}
	char out[64]="";
	eatspace(calc, ' ');
	switch_num_str(calc, out);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "calcstr out:%s", out);
	double f = 0;
	if(strlen(out)>0) {
        f = getcalcret_genyun(out);               
    }
    sprintf(retout,"%f",f);
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "calcstr out f :%s", retout);
    return f;    
}

numcmp_t * get_numcmp(plc_data_node_t *elm)
{
#ifdef HAVE_SMTGW_V26
	numcmp_t *p = elm->edgecalc.numcmp;
#else
	numcmp_t *p = elm->numcmp;
#endif
	return p;
}

