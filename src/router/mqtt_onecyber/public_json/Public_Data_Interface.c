#include <stdio.h>
#include <stdlib.h>
#include <string.h>  
#include <sys/time.h>
#include <unistd.h>  
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include <sys/vfs.h>
#include "mosquitto.h"
#include "common.h"
#include <errno.h>
#include <sys/epoll.h>
#include <openssl/hmac.h>
#include <openssl/pem.h>
#include <openssl/bio.h>
#include <openssl/evp.h>
#include <moduletype.h>
#include "log.h"

#define MAX_INFOR_LENGTH 256
int getIndexOfSigns(char ch)
{
    if(ch >= '0' && ch <= '9')
    {
        return ch - '0';
    }
    if(ch >= 'A' && ch <='F') 
    {
        return ch - 'A' + 10;
    }
    if(ch >= 'a' && ch <= 'f')
    {
        return ch - 'a' + 10;
    }
    return -1;
}

int hexToDec(char *source)
{
    int sum = 0;
    int t = 1;
    int i, len;
 
    len = strlen(source);
    for(i=len-1; i>=0; i--)
    {
        sum += t * getIndexOfSigns(*(source + i));
        t *= 16;
    }  
 
    return sum;
}

int file_exists(char *filename) 
{
    return (access(filename, 0) == 0);
}

int file_cul_size(char* filename)
{
    struct stat statbuf;
    stat(filename, &statbuf);
    int size=statbuf.st_size;
	
  	return size;
}

void Print_Thread_Id(const char *file, const char *fun, const int line, const char *format,...)
{
	pid_t		pid;
	pthread_t	tid;
	pid = getpid();
	tid = pthread_self();
	if(strlen(format)>2000) return;
	va_list argptr;
       char buffer[2048];
	va_start(argptr,format);
       vsprintf(buffer,format,argptr);
       va_end(argptr);

	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "pid %lu tid %lu (0x%lx) %s\n",file, fun, line, (unsigned long)pid, (unsigned long)tid, (unsigned long)tid, buffer);
}
char * stristr (const char * str1, const char * str2)
{
    char *cp = (char *) str1;
    char *s1, *s2;
    
    if ( !*str2 )
        return((char *)str1);
    
    while (*cp)
    {
        s1 = cp;
        s2 = (char *) str2;
        
        while ( *s1 && *s2 && (!(*s1-*s2) || !(*s1-*s2-32) || !(*s1-*s2+32)) )
		{
            s1++, s2++;
        }
        
        if (!*s2)
            return(cp);
        
        cp++;
    }
    
    return(NULL);
    
}
#if	defined(HAVE_FF3620220217P3WK)
int group_init(int chn, mqtt_group_s grouplist[])
{
    int i = 0;
    char word[256]="";
	char *next, *wordlist;
	char devlist[CMDMAXLEN]="";
    char group_list[48]="";
	sprintf(group_list, "group_list%d", chn);
    char group_cnt[48]="";
	sprintf(group_cnt, "group_cnt%d", chn);
	strcpy(devlist, nvram_safe_get(group_list));
    struct list_head tmplist;
	INIT_LIST_HEAD(&tmplist);
    foreach(word, devlist, next) 
    {
		char *port = word;
        strcpy(grouplist[i].groupID, strsep(&port, ","));
        strcpy(grouplist[i].threshold, strsep(&port, ","));
		strcpy(grouplist[i].threshold_condition, strsep(&port, ","));
        strcpy(grouplist[i].reporttopic, strsep(&port, ","));
        i++;
    }
    return i;
}
#endif
#if	defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET) || defined(HAVE_FF2220220408RFBP)
int subdev_init(int chn, mqtt_subdev_s subdevlist[])
{
    int i = 0;
    char word[256]="";
	char *next, *wordlist;
	char devlist[CMDMAXLEN]="";
    char aliyun_subdev_list[48]="";
	sprintf(aliyun_subdev_list, "aliyun_subdev_list%d", chn);
    char aliyun_subdev_cnt[48]="";
	sprintf(aliyun_subdev_cnt, "aliyun_subdev_cnt%d", chn);
	strcpy(devlist, nvram_safe_get(aliyun_subdev_list));
    struct list_head tmplist;
	INIT_LIST_HEAD(&tmplist);
    foreach(word, devlist, next) 
    {
		char *port = word;
#ifdef HAVE_FF1620210517M635
        strcpy(subdevlist[i].groupID, strsep(&port, ","));
#else
        strcpy(subdevlist[i].devaddr, strsep(&port, ","));
#endif
		strcpy(subdevlist[i].productKey, strsep(&port, ","));
        strcpy(subdevlist[i].deviceName, strsep(&port, ","));
        strcpy(subdevlist[i].deviceSecret, strsep(&port, ","));
        i++;
    }
    return i;
}
#endif

void Public_Mqtt_Publish_Message_Hander(ct_t *ct, struct mosquitto *mosq, const struct mosquitto_message *message)
{
	unsigned char messageId[64]="", success[32]="", code[32] = "", errmsg[256]="";
	int ret = 0;
	int i = 0;
	char *p;
	int num = 1;
	int datalen = 0;
	PRINT_APP_TRACE(message->payload, 1024);
	cJSON* root = cJSON_Parse(message->payload);
	if(root == NULL)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Error before: [%s]\n", cJSON_GetErrorPtr());
	}
	else
	{
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\n%s\n", cJSON_Print(root));
		if(ct->proto == TRNS_PROTO_BAIDU_IOT)
		{
		}
#ifdef HAVE_ALI_IOT_MDBS_NEW
		else if(ct->proto == TRNS_PROTO_ALI_YUN)
		{
			Ali_Iot_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF2220220408RFBP
		else if(ct->proto == TRNS_PROTO_TXY)
		{
			Tengxunyun_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF625310004168A1_AKS
		else if(ct->proto == TRNS_PROTO_AKS_MQTT)
		{
			AKS_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF6253300011388E
		else if(ct->proto == TRNS_PROTO_UNILINK)
		{
			Unilink_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF6251100081521B
		else if(ct->proto == TRNS_PROTO_XASN)
		{
			Xasn_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF625410001196A0
		else if(ct->proto == TRNS_PROTO_MIXIOT)
		{
			MIXIOT_Publish_Message_Hander(ct, root);
		}
#endif
#ifdef HAVE_FF62533000233ACD
		else if(ct->proto == TRNS_PROTO_YUNKE_HAIRONG)
		{
			Hairong_Publish_Message_Hander(ct, root);
		}
#endif
#ifdef HAVE_FF62536000162198_2
		else if(ct->proto == TRNS_PROTO_ZHENG_BANG_YUN)
		{
			Zhengbangyun_Publish_Message_Hander(ct, root);
		}
#endif
#ifdef HAVE_YFGW
		else if(ct->proto == TRNS_PROTO_YFGW)
		{
			FYGW_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF625310015053EB
		else if(ct->proto == TRNS_PROTO_CTWING)
		{
			Ctwing_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF3420220524CD19
        else if(ct->proto == TRNS_PROTO_RUBAN_IOT)
        {
            RUBAN_Publish_Message_Hander(ct, root, message);
        }
#endif
#ifdef HAVE_FF625350005989AD_G100
        else if(ct->proto == TRNS_PROTO_QZDX)
        {
            FF625350005989AD_Publish_Message_Hander(ct, root, message);
        }
#endif
#ifdef HAVE_FF62536000139F7C
		else if(ct->proto == TRNS_PROTO_LKPT)
		{
			FF62536000139F7C_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_MQTT_CGY
		else if(ct->proto == TRNS_PROTO_CGY)
		{
			cgy_publish_message_hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF9020230208426O
		else if(ct->proto == TRNS_PROTO_MQTT_FF)
		{
			FF9020230208426O_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF3620220217P3WK
		else if(ct->proto == TRNS_PROTO_MQTT_FF)
		{
			FF3620220217P3WK_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF62561000158A92
		else if(ct->proto == TRNS_PROTO_MQTT_FF)
		{
			FF62561000158A92_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF6252100019923C_THINGSBOARD
		else if(ct->proto == TRNS_PROTO_MQTT_FF)
		{
			THINGSBOARD_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF62544000359005
		else if(ct->proto == TRNS_PROTO_MQTT_FF)
		{
			FF62544000359005_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF62531000190319_MQTT
		else if(ct->proto == TRNS_PROTO_PANDA_MQTT)
		{
			FF62531000190319_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF8520230417O8CI
		else if(ct->proto == TRNS_PROTO_YSD_MQTT)
		{
			YSD_Publish_Message_Hander(ct, root, message);
		}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
		else if(ct->proto == TRNS_PROTO_JETLINKS)
		{
			uint8_t connect_type[128] = "";
	        sprintf(connect_type, "connect_type%d", ct->idx+1);
			if(nvram_match(connect_type, "1"))
        	{
				FF62532000562275_JETLINK_Publish_Message_Proc(ct, root, message);
			}
			else
			{
				FF62532000562275_JETLINK_Publish_Message_Hander(ct, root, message);
			}
		}
#endif
#ifdef HAVE_FF6253300015819B_MQTT
		else if(ct->proto == TRNS_PROTO_IOT_MQTT)
		{
			FF6253300015819B_Publish_Message_Hander(ct, root, message);
		}
#endif
	}
	cJSON_Delete(root);
}

void Public_Curl_Publish_Message_Hander(ct_t *ct, const unsigned char *message)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "message: [%s]\n", message);
	cJSON* root = cJSON_Parse(message);
	if(root == NULL)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Error before: [%s]\n", cJSON_GetErrorPtr());
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\n%s\n", cJSON_Print(root));
		if(ct->proto == TRNS_PROTO_BAIDU_IOT)
		{
		}
#ifdef HAVE_RESTFUL
		else if(ct->proto == TRNS_PROTO_RESTFUL)
		{
			RestFul_Publish_Message_Hander(ct, root);
		}
#endif
	}
	cJSON_Delete(root);
}

void Public_Parse_Meminfo(unsigned char *meminfo)
{
	unsigned char MemTotal[32] = "", MemFree[32] = "", Buffers[32] = "", Cached[32] = "", Active[32] = "", Inactive[32] = "";
	int num = sscanf(meminfo, "%[^','],%[^','],%[^','],%[^','],%*[^','],%[^','],%[^',']",
		MemTotal, MemFree, Buffers, Cached, Active, Inactive);
	if(num == 6)
	{
		nvram_set("memory_total_available", MemTotal);
		nvram_set("memory_free", MemFree);
		nvram_set("memory_buffers", Buffers);
		nvram_set("memory_cached", Cached);
		nvram_set("memory_active", Active);
		nvram_set("memory_inactive", Inactive);
	}
}
void Public_Extract_Meminfo()
{
	FILE *fmem = fopen("/proc/meminfo", "r");
	unsigned char meminfo[2048] = "";
	int n = 0;
	char buf[128] = "";
	if (fmem == NULL) 
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "open /proc/meminfo fail\n");
		return;
	}
      rept:;
	if (n == EOF) 
	{
		fclose(fmem);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "meminfo = %s\n", meminfo);
		Public_Parse_Meminfo(meminfo);
		return;
	}
	if (n)
	{
		if(!strchr(buf, ':') && !strchr(buf, 'k'))
		{
			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "buf = %s\n", buf);
			strcat(meminfo, buf);
			strcat(meminfo, ",");
		}

	}
	n = fscanf(fmem, "%s", buf);
	if (n != EOF)
	{
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%s\n", "&&");
	}
	goto rept;
}
void Public_Get_Timestamp_Ms(unsigned char *result)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------tv.tv_sec = %d\n", tv.tv_sec);
	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------tv.tv_usec = %d\n", tv.tv_usec);
	sprintf(result, "%d%d", tv.tv_sec-28800, tv.tv_usec/1000);
	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------result = %s\n", result);
}

#if defined(HAVE_RESTFUL) || defined(HAVE_FF625310015053EB) || defined(HAVE_MQTT_CGY)
int Public_Get_Day_Commflow()
{
	int commflowY = 0;
	int i = 1;
	char *next;
	char traffic_name[24] = "";
	char traffic_mon[256] = "";
	char *p,*q;
	char common_mon[64] = "";
	struct tm *t;
	time_t tt;
	char var[80];
	time(&tt);
	t = localtime(&tt);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%4d-%02d-%02d  %02d:%02d:%02d\n", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec);
	sprintf(traffic_name, "traff-%02d-%4d", t->tm_mon + 1, (t->tm_year + 1900));
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------traffic_name = %s\n",traffic_name);
	char *tdata = nvram_safe_get(traffic_name);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------tdata = %s\n",tdata);
	unsigned long rcvd[31] =
	{
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0,
		0,
		0, 0, 0, 0, 0, 0, 0
	};
	unsigned long sent[31] =
	{
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0,
		0,
		0, 0, 0, 0, 0, 0, 0
	};
	if (tdata != NULL && strlen(tdata))
	{
		foreach(var, tdata, next)
		{
			if (i == t->tm_mday)
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------var = %s\n",var);
				int ret = sscanf(var, "%lu:%lu", &rcvd[i], &sent[i]);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------rcvd[%d] = %lu\n",i,rcvd[i]);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------sent[%d] = %lu\n",i,sent[i]);
				unsigned char day_traffic_up[32] = "";
				unsigned char day_traffic_down[32] = "";
				sprintf(day_traffic_up, "%lu", sent[i]);
				sprintf(day_traffic_down, "%lu", rcvd[i]);
				nvram_set("day_traffic_up", day_traffic_up);
				nvram_set("day_traffic_down", day_traffic_down);
				if (ret != 2)
					break;
			}
			i++;
		}
	}
	
	return commflowY;
}

int Public_Get_Commflow()
{
	int commflowY_up = 0, commflowY_down = 0;
	int i = 0;
	char traffic_name[24] = "";
	char traffic_mon[256] = "";
	char *p,*q, *o;
	char common_mon_down[64] = "";
	char common_mon_up[64] = "";
	struct tm *t;
	time_t tt;
	time(&tt);
	t = localtime(&tt);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%4d-%02d-%02d  %02d:%02d:%02d\n", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec);
	
	for(i = 1;i < 13; i++)
	{
		sprintf(traffic_name, "traff-%02d-%4d", i, (t->tm_year + 1900));
		sprintf(traffic_mon, "%s", nvram_safe_get(traffic_name));
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------traffic_name = %s\n",traffic_name);
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------traffic_mon = %s\n",traffic_mon);
		if(strlen(traffic_mon) == 0)
		{
			strcpy(common_mon_up, "0");
			strcpy(common_mon_down, "0");
		}
		else
		{
			//char test[256] = "0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 0:0 74:66 0:0 0:0 0:0 0:0 [74:66]";
			p = strchr(traffic_mon, '[');
			if(p != NULL)
			{	
				q = strchr(p, ':');
				if(q != NULL)
				{
					memcpy(common_mon_down, p+1, q-p-1);
					o = strchr(q, ']');
					if(o != NULL)
					{
						memcpy(common_mon_up, q+1, o-q-1);
					}
				}
				else
				{
					strcpy(common_mon_up, "0");
					strcpy(common_mon_down, "0");
				}
			}
			else
			{
				strcpy(common_mon_up, "0");
				strcpy(common_mon_down, "0");
			}
		}
		if(i == (t->tm_mon + 1))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------common_mon_up = %s MB\n",common_mon_up);
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------common_mon_down = %s MB\n",common_mon_down);
			nvram_set("mon_traffic_up", common_mon_up);
			nvram_set("mon_traffic_down", common_mon_down);
		}
		commflowY_up += atoi(common_mon_up);
		memset(common_mon_up, 0 ,sizeof(common_mon_up));
		commflowY_down += atoi(common_mon_down);
		memset(common_mon_down, 0 ,sizeof(common_mon_down));
	}
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------commflowY_up = %d MB\n",commflowY_up);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------commflowY_down = %d MB\n",commflowY_down);
	return (commflowY_up+commflowY_down);
}
#endif
time_t last_flow_time;
time_t last_ping_time;
void my_system(const char *cmd, char *res)
{
    char result[10240] = {0};
	char buf[2048] = {0};
    FILE *fp = NULL;
    if( (fp = popen(cmd, "r")) == NULL )
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "popen error!error = %s\n", strerror(errno));
        return;
    }
    while (fgets(buf, sizeof(buf), fp))
	{
        strcat(result, buf);
    }
    pclose(fp);
    //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------result: %s\n", result);
	strcpy(res, result);
}
#ifdef HAVE_FF8520200404P0LL_2
time_t last_pingaddr_time;
time_t last_ifstat_time;
time_t last_iftop_time;
void serach_single_ipaddr_data(char *ifname, char *ipaddr, char *UpLinkRate, char *DownLinkRate)
{
	char filename[64] = "", cmd[256] = "", str[256] = "", ipaddr_s[64] = "";
	int i = 0;
	FILE *fp;
	char *ptr;
	sprintf(filename, "/tmp/root/.iftop-%s", ifname);
	sprintf(ipaddr_s, "%s ", ipaddr);
	fp = fopen(filename, "r");
	char temp[256] = "";
	if(fp)
	{
		while(fgets(str, 256, fp) != NULL) 
		{
			if(strcasestr(str, ipaddr_s))
			{
				if(strlen(temp) > 0)
				{
					ptr = strtok(temp, " ");
					while(ptr != NULL)
					{
						i++;
						if(i == 5)
						{
							sprintf(DownLinkRate, ptr);
							break;
						}
						ptr = strtok(NULL, " ");
					}
				}
				i = 0;
				ptr = strtok(str, " ");
				while(ptr != NULL)
				{
					i++;
					if(i == 4)
					{
						sprintf(UpLinkRate, ptr);
						break;
					}
					ptr = strtok(NULL, " ");
				}
			}
			else
			{
				sprintf(temp, str);
			}
		}
	}
	fclose(fp);
}

void *iftop_get_Bps()
{
    while(1)
	{
        time_t timenow;
		time(&timenow);
		if(timenow-last_iftop_time >= 60) 
		{
            int i = 0;
			last_iftop_time = timenow;
            system("iftop -nNBb -i br0 -t -s 10 > /tmp/root/.iftop-br0&");
			system("iftop -nNBb -i usb0 -t -s 10 > /tmp/root/.iftop-usb0&");
		}
        usleep(200);
    }
}

int Sanyun_file_size(char* filename)
{
    struct stat statbuf;
    stat(filename, &statbuf);
    int size=statbuf.st_size;
	
  	return size;
}

void *Public_Sanyun_Get_FPing_Ms()
{
    unsigned char cmd[128] = "";
	unsigned char res[1024] = "";
	unsigned char times[32] = "";
    
    while(1)
    {
        time_t timenow;
		time(&timenow);
        usleep(200);
        if(nvram_match("function_radio", "1")) 
        {
            int i = 0, nor_count = 0, err_count = 0;
            int f_ping_count = 0;
            float f_timeout_threshold = 0;
            float avg = 0;
            char cmd[128] = "";
            int ping_count = atoi(nvram_safe_get("ping_count"));
            int ping_interval = atoi(nvram_safe_get("ping_interval"));
            float timeout_threshold = atof(nvram_safe_get("timeout_threshold"));
            if(ping_interval < 100)
            {
                ping_interval = 100;
            }
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "ping_count = [%d]\n", ping_count);
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "ping_interval = [%d]\n", ping_interval);
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "timeout_threshold = [%.3f]\n", timeout_threshold);
            sprintf(cmd, "fping -c %d -p %d %s > /tmp/root/fping_result", ping_count, ping_interval, nvram_safe_get("ping_addr"));
            system(cmd);	
            if(access("/tmp/root/fping_result", 0) == 0)
            {
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "tmp/root/fping_result file is exit!\n");
            }
            else
            {
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "tmp/root/fping_result file not exit!\n");
            }
            unsigned char serch[256] = "";
            unsigned char res[1024] = "";
            //sprintf(serch, "ls -l fping_result | awk -F \" \" '{print $5}'");
            //my_system(serch, res);	
            //if(atoi(res) > 0)
            f_ping_count = atoi(nvram_safe_get("ping_count"));
            f_timeout_threshold = atof(nvram_safe_get("timeout_threshold"));
            nor_count = 0;
            err_count = 0;
            if(Sanyun_file_size("/tmp/root/fping_result") > 0)
            {
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "f_ping_count = [%d], timeout_threshold = [%.3f]\n", f_ping_count, f_timeout_threshold);
                for(i = 0; i < f_ping_count; i++)
                {
                    memset(serch, 0, sizeof(serch));
                    memset(res, 0, sizeof(res));
                    sprintf(serch, "cat /tmp/root/fping_result | grep \"ms\" | grep \"byte\" | awk -F \" \" '{print $6}' | sed -n '%dp'", i+1);
                    my_system(serch, res);	
                    if(strlen(res) > 0)
                    {
                        DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,  "[i : %d]res = [%s]\n", i, res);
                        float temp = atof(res);
                        //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "temp = [%.3f]\n", temp);
                        if(temp <= f_timeout_threshold)
                        {
                            avg+=temp;
                            nor_count++;
                            DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,  "[i : %d]%f ms <= %.3f\n", i, temp, f_timeout_threshold);
                        }
                        else
                        {
                            err_count++;
                            DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,  "[i : %d]%f ms > %.3f\n", i,temp ,f_timeout_threshold);
                        }
                    }
                    else
                    {
                        err_count++;
                        DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,  "[i : %d]no serach result.\n", i);
                    }
                }
            }
            else
            {
                err_count = f_ping_count;
                DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,  "all no serach result.\n");
            }
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "timeout_threshold = [%.3f]\n", f_timeout_threshold);
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "nor_count = [%d]\n", nor_count);
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "err_count = [%d]\n", err_count);
            if(nor_count > 0)
            {
                avg = (avg/nor_count);
            }
            char avg_str[16] = "";
            sprintf(avg_str, "%.3f", avg);
            char temp_s[32] = "";
            sprintf(temp_s, "%d", nor_count);
            nvram_set("ping_normal_count", temp_s);
            memset(temp_s, 0, sizeof(temp_s));
            sprintf(temp_s, "%d", err_count);
            nvram_set("ping_timeout_count", temp_s);
            nvram_set("normal_average_delay", avg_str);
            if(nor_count == 0 && err_count == 0)
            {
                nvram_set("function_radio", "0");
            }
            else
            {
                nvram_set("function_radio", "2");
            }
        }
    }
}
void *Public_Sanyun_Get_Ping_Ms()
{
    unsigned char cmd[128] = "";
	unsigned char res[1024] = "";
	unsigned char times[32] = "";
    
    while(1)
    {
        time_t timenow;
		time(&timenow);
        usleep(200);
		if(timenow-last_pingaddr_time >= 10) 
		{
            last_pingaddr_time = timenow;
            int i = 0, count = 0;
            float avg = 0;
            memset(cmd, 0, sizeof(cmd));
            sprintf(cmd, "ping -c 3 %s > /tmp/root/ping1_result", nvram_safe_get("ping_addr1"));
            system(cmd);
            unsigned char serch[256] = "";
            unsigned char res[1024] = "";
            sprintf(serch, "cat /tmp/root/ping1_result | grep \"ms\" | grep \"byte\" | awk -F \" \" '{print $7}' | awk -F \"=\" '{print $2}'");
            my_system(serch, res);	
            if(strlen(res) > 0)
            {
                for(i; i < 3; i++)
                {
                    memset(serch, 0, sizeof(serch));
                    memset(res, 0, sizeof(res));
                    sprintf(serch, "cat /tmp/root/ping1_result | grep \"ms\" | grep \"byte\" | awk -F \" \" '{print $7}' | awk -F \"=\" '{print $2}' | sed -n '%dp'", i+1);
                    my_system(serch, res);	
                    if(strlen(res) > 0)
                    {
                        avg+=atof(res);
                        count++;
                    }
                }
            }
            if(count != 3)
            {
                nvram_set("ping1_avg", "0");
            }
            else
            {
                avg = (avg/count);
                char avg_str[16] = "";
                if(count == 0)
                {
                    avg = 0;
                }
                sprintf(avg_str, "%.3f", avg);
                nvram_set("ping1_avg", avg_str);
            }
            i = 0 ;
            count = 0;
            avg = 0;
            memset(cmd, 0, sizeof(cmd));
            sprintf(cmd, "ping -c 3 %s > /tmp/root/ping2_result", nvram_safe_get("ping_addr2"));
            system(cmd);	
            sprintf(serch, "cat /tmp/root/ping2_result | grep \"ms\" | grep \"byte\" | awk -F \" \" '{print $7}' | awk -F \"=\" '{print $2}'");
            my_system(serch, res);	
            if(strlen(res) > 0)
            {
                for(i; i < 3; i++)
                {
                    memset(serch, 0, sizeof(serch));
                    memset(res, 0, sizeof(res));
                    sprintf(serch, "cat /tmp/root/ping2_result | grep \"ms\" | grep \"byte\" | awk -F \" \" '{print $7}' | awk -F \"=\" '{print $2}' | sed -n '%dp'", i+1);
                    my_system(serch, res);	
                    if(strlen(res) > 0)
                    {
                        avg+=atof(res);
                        count++;
                    }
                }
            }
            if(count != 3)
            {
                nvram_set("ping2_avg", "0");
            }
            else
            {
                avg = (avg/count);
                char avg_str[16] = "";
                if(count == 0)
                {
                    avg = 0;
                }
                sprintf(avg_str, "%.3f", avg);
                nvram_set("ping2_avg", avg_str);
            }
		}
    }
}

void *Public_Get_Ifstat_MBps()
{
    while(1)
	{
        time_t timenow;
		time(&timenow);
		if(timenow-last_ifstat_time >= 15) 
		{
            int i = 0;
            system("killall ifstat");
			last_ifstat_time = timenow;
            memset(&ifstat_inf, 0, sizeof(ifstat_inf));
            for(i; i < 10; i++)
            {
                char cmd[128] = "";
                char RX[64] = "", TX[64] = "";
                sprintf(cmd, "cat /tmp/root/ifstat.txt | awk -F ' ' '{print $1}' | sed -n '%dp'", i+3);
                //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------cmd = %s\n", cmd);
                my_system(cmd, RX);
                if(strlen(RX) > 0)
                {
                    double f_rx = atof(RX);
                    f_rx = f_rx / 128;
                    sprintf(ifstat_inf.e_rx[i], "%.5f MBps", f_rx);
                    //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "ifstat_inf.e_rx[%d]: [%s]\n", i, ifstat_inf.e_rx[i]);
                }
                else
                {
                    sprintf(ifstat_inf.e_rx[i], "0.00000 MBps");
                }
                memset(cmd, 0, sizeof(cmd));
                sprintf(cmd, "cat /tmp/root/ifstat.txt | awk -F ' ' '{print $2}' | sed -n '%dp'", i+3);
                //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------cmd = %s\n", cmd);
                my_system(cmd, TX);
                if(strlen(TX) > 0)
                {
                    double f_tx = atof(TX);
                    f_tx = f_tx / 128;
                    sprintf(ifstat_inf.e_tx[i], "%.5f MBps", f_tx);
                    //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "ifstat_inf.e_tx[%d]: [%s]\n", i, ifstat_inf.e_tx[i]);
                }
                else
                {
                    sprintf(ifstat_inf.e_tx[i], "0.00000 MBps");
                }
            }
            unlink("/tmp/root/ifstat.txt");
            if(nvram_match("current_module_name","MH5000-32") || nvram_match("current_module_name","MH5000"))
            {
                system("ifstat -ni eth2 >> /tmp/root/ifstat.txt&");
            }
            else
            {
                //system("ifstat -ni usb0 | sed -n '3,$p' >> /tmp/root/ifstat.txt&");
                system("ifstat -ni usb0 >> /tmp/root/ifstat.txt&");
            }
		}
        usleep(200);
    }
}
#endif
#ifdef HAVE_FF7820200404VCM9
int xls_check_tmp_full()
{
    if(!nvram_match("usb_storage_en", "1"))
    {
        return;
    }
	int ret = 0, tf_size = 30444544;

	system("du -s /tmp/sda1 > /tmp/sda1/du");
	FILE *fp = fopen("/tmp/sda1/du","r");
	if(!fp)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "cannot open /tmp/sda1,errno = %s", strerror(errno));
		return;
	}
	char tmpbuf[512]="";
    char res[32] = "";
    my_system("df /tmp/sda1/ | grep \"/tmp/sda1\" | awk -F \" \" '{printf $2}'", res);
    if(strlen(res) > 0)
    {
        tf_size = atoi(res);
    }
	while(fgets(tmpbuf,sizeof(tmpbuf),fp))
	{
		if(strstr(tmpbuf,"/tmp/sda1"))
		{
			int len = 0;
        	char percent[64]="";
        	char *p1 = strstr(tmpbuf,"/tmp/sda1");
        	len = strlen(tmpbuf) - strlen(p1);
        	memcpy(percent, tmpbuf, len);
			float clrper = 0;
			clrper = atof(nvram_default_get("clrper","95"));
            float limit = (clrper * tf_size) / 100;
			if(atof(percent)>=limit)
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "/tmp/sda1 dir used:%.3f\n", atof(percent));
				ret = 1;
			}
			break;
		}
	}
	fclose(fp);
	return ret;
}
void xls_clear_early_data()
{
    if(!nvram_match("usb_storage_en", "1"))
    {
        return;
    }
	DIR * dir;
	struct dirent * ptr;
	int i;
	dir = opendir("/tmp/sda1");
	if(!dir)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "cannot open /tmp/sda1,errno = %s", strerror(errno));
		return;
	}
	unsigned int min = 0xffffffff;
	char oldfile[64]="";
#define FILESTR "-log.xls"
	while((ptr = readdir(dir)) != NULL)
	{
		char *p;
		if(p=strstr(ptr->d_name,FILESTR))
		{
			int len = strlen(nvram_safe_get("SN"))+4;
			int curnum = atoi(&ptr->d_name[len]);
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "d_name:%s, date:%s, curnum = %d\n", ptr->d_name,&ptr->d_name[len], curnum);
			if(min>curnum)
			{
				min = curnum;
				strcpy(oldfile, ptr->d_name);
			}
		}
	}
	closedir(dir);
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "clean early file:%s", oldfile);
	char tmpfile[64]="";
	sprintf(tmpfile, "/tmp/sda1/%s", oldfile);
	unlink(tmpfile);
}

void xls_early_data_check()
{
	if(xls_check_tmp_full())
	{
		xls_clear_early_data();
	}
}

int xls_history_log_store(int devtyp, char *devaddr_str, char *buf)
{
    if(!nvram_match("log_save_en", "1") && !nvram_match("smtgw_en", "1"))
    {
        return;
    }
    int idx = 0;
    int centercnt = atoi(nvram_safe_get("centercnt"));
    for(idx = 0; idx < centercnt; idx++)
    {
        ct_t *c = get_mult_center(idx);
    	struct tm *p, pp;
    	time_t timep;
    	time(&timep);

    	localtime_r(&timep, &pp);
    	p = &pp;
        int msgId = 0;
    	char file[128]="";
        sleep(1);
        //int now_time = time(0) - 28800;
        char now_time[128] = "";

    	int year = p->tm_year + 1900;
    	unsigned char mon = p->tm_mon + 1;
    	unsigned char day = p->tm_mday;
    	unsigned char hour = p->tm_hour;
        unsigned char min = p->tm_min;
        unsigned char sec = p->tm_sec;
        xls_early_data_check();
        sprintf(now_time, "%04d/%02d/%02d %02d:%02d:%02d", year, mon, day, hour, min, sec);
    	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "localtime_r:%d,%d,%d,%d", year, mon, day, hour);
        sprintf(file, "/tmp/root/%s_S%d_%04d%02d%02d-log.xls", nvram_safe_get("SN"), c->idx+1, year, mon, day);
        char cmd[128] = "", result[64] = "";
        sprintf(cmd, "grep -nr ID %s", file);
        my_system(cmd, result);
    	FILE *fp = fopen(file, "ab+");
    	if(!fp)
    	{
    		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "open %s fail, error = %s\n", file, strerror(errno));
    		return 0;
    	}
        if(strlen(result) == 0)
        {
            fprintf(fp, "时间\tID\t数据\t\n");
        }
        char value[64] = "";
        switch(devtyp)
		{
			case DATA_BIT:
			{
                sprintf(value, "%d", buf[0]);
                break;
			}
            case DATA_UINT8:
			{
                sprintf(value, "%d", buf[0]);
                break;
            }
            case DATA_INT16:
            {
                short int16 = 0;
				memcpy(&int16, &buf[0], 2);
                int16 = htons(int16);	
                sprintf(value, "%d", int16);
                break;
            }
            case DATA_UINT16:
            {
                unsigned short int16 = 0;
				memcpy(&int16, &buf[0], 2);
                int16 = htons(int16);	
                sprintf(value, "%d", int16);
                break;
            }
            case DATA_INT32:
            {
                short int32 = 0;
				memcpy(&int32, &buf[0], 4);
                int32 = htons(int32);	
                sprintf(value, "%d", int32);
                break;
            }
            case DATA_UINT32:
            {
                unsigned short int32 = 0;
				memcpy(&int32, &buf[0], 4);
                int32 = htons(int32);	
                sprintf(value, "%d", int32);
                break;
            }
            case DATA_FLOAT:
		    {
				long int flt32 = 0;
				memcpy(&flt32, &buf[0], 4);
                flt32 = htonl(flt32);
                unsigned int a = flt32;
        		float *f = &a;
                sprintf(value, "%f", *f);
            }
        }
        if(strlen(value) > 0)
        {
            fprintf(fp, "%s\t%s\t%s\t\n", now_time, devaddr_str, value);
        }
        else
        {
            fprintf(fp, "%s\t%s\tnull\t\n", now_time, devaddr_str);
        }
    	fclose(fp);
    }
}
void FF7820200404VCM9_parse(int len, char *buf)
{
    int mdbstype = mult_check_modbus_type(buf, len);
    if(!mdbstype) return 0;
    unsigned char *str = &buf[6];
	if(mdbstype==1) str = &buf[0];
	unsigned char code = 0xff&str[1];
	unsigned char errcode = 0;
    unsigned char temp[8] = "";
	int size = 0xff&str[2];
    char devaddr[4] = "";
    sprintf(devaddr, "%d", str[0]);
	APP_DUMP_BUFFER(len, str);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "function code:%d", code);
    switch (code) 
    {
		case 0x01:
        case 0x02:
		{
			memcpy(temp, str+3, size);
            xls_history_log_store(DATA_BIT, devaddr, temp);
			break;
		}
        case 0x03:
        case 0x04:
        {
            memcpy(temp, str+3, size);
            if(size == 2)
            {
                xls_history_log_store(DATA_UINT16, devaddr, temp);
            }
            else if(size == 4)
            {
                xls_history_log_store(DATA_UINT32, devaddr, temp);
            }
            break;
        }
		default:
		{
			break;
		}
	}
}
#endif
void *Public_Get_Ping_Ms()
{
	unsigned char cmd[128] = "";
	unsigned char res[1024] = "";
	char *out;
	unsigned char times[32] = "";
#ifdef HAVE_FF62544000357BAC_2
    sprintf(cmd, "ping -c 1 -W 3 %s | grep seq=0 | awk -F \'=\' \'{printf $4}\' | awk -F \' \' \'{printf $1}\'", nvram_default_get("ser_remoteip1", "114.114.114.114"));
#else
    sprintf(cmd, "ping -c 1 -W 3 %s | grep seq=0 | awk -F \'=\' \'{printf $4}\' | awk -F \' \' \'{printf $1}\'", nvram_default_get("KpOnlineIcmpDest", "114.114.114.114"));
#endif

    while(1)
    {
        time_t timenow;
		time(&timenow);
        usleep(200);
		if(timenow-last_ping_time >= 5) 
		{
            last_ping_time = timenow;
            my_system(cmd, res);	
            nvram_set("ping_time0", res);
            memset(res, 0, sizeof(res));
            my_system(cmd, res);	
            nvram_set("ping_time1", res);
            memset(res, 0, sizeof(res));
            my_system(cmd, res);	
            nvram_set("ping_time2", res);
            memset(res, 0, sizeof(res));
            my_system(cmd, res);	
            nvram_set("ping_time3", res);
            memset(res, 0, sizeof(res));
#ifdef HAVE_FF62544000357BAC_2
            my_system(cmd, res);	
            nvram_set("ping_time4", res);
            memset(res, 0, sizeof(res));
#endif
		}
    }
}

extern struct list_head plc_list;
unsigned char getval_by_portid_v25(ct_t *ct, unsigned char *portid, unsigned char *value)
{
	devlist_node_t *elm;
	struct list_head *list;
	struct list_head *q;
	int ret = 0, idx = 0;

	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;

	list_for_each_safe(p_list, p_q, &plc_list) 
	{
		p_elm = list_entry(p_list, plc_t, chn_node);

		plc_data_node_t *elm;
		struct list_head *list;
		struct list_head *q;
		if(!(p_elm->bindcenter==0||p_elm->bindcenter==(ct->idx+1))) continue;
		list_for_each_safe(list, q, &p_elm->plc_data_list) 
		{
			elm = list_entry(list, plc_data_node_t, node);
			if(elm->rdwr == 2) continue;
			
			if(!strcmp(elm->portid, portid))
			{
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"get porid:%s", portid);
				if(elm->datatype == 0||elm->datatype == 1)
				{
					memcpy(value, elm->databuf, 1);
					ret =1;
				}
				else if(elm->datatype == 2||elm->datatype == 3||elm->datatype==8||elm->datatype==10||elm->datatype==12)
				{
					memcpy(value, elm->databuf, 2);
					ret =2;
				}
				else if(elm->datatype == 4||elm->datatype == 5||elm->datatype == 6||elm->datatype==7||elm->datatype==9||elm->datatype==11)
				{
					memcpy(value, elm->databuf, 4);
					ret =4;
				}
				APP_DUMP_BUFFER(4, elm->databuf);

				break;
			}
		}
	}
	return ret;

}
int HmacEncode(const char * input, unsigned int inlen, const char * key,  unsigned int keylen, unsigned char * output, unsigned int* outlen,const char * algo)
{
    unsigned char mdstr[MAX_INFOR_LENGTH+1] = {0};
    unsigned int mdlen = MAX_INFOR_LENGTH+1, tmplen;
    EVP_MD * engine = NULL;
    HMAC_CTX *ctx;
    if(strcasecmp("sha512", algo) == 0) 
	{
        engine = EVP_sha512();
    }
    else if(strcasecmp("sha256", algo) == 0) 
	{
        engine = EVP_sha256();
    }
    else if(strcasecmp("sha1", algo) == 0) 
	{
        engine = EVP_sha1();
    }
    else if(strcasecmp("md5", algo) == 0) 
	{
        engine = EVP_md5();
    }
    else if(strcasecmp("sha224", algo) == 0)
	{
        engine = EVP_sha224();
    }
    else if(strcasecmp("sha384", algo) == 0) 
	{
        engine = EVP_sha384();
    }
    else if(strcasecmp("sha", algo) == 0) 
	{
        //engine = EVP_sha();
    }
    else if(strcasecmp("md2", algo) == 0) 
	{
        //engine = EVP_md2();
    }
    else 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "Algorithm %s is not supported by this program!", algo);
        return -1;
    }
    //HMAC_CTX_init(&ctx);
    ctx = HMAC_CTX_new();
    HMAC_Init_ex(ctx, (char *)key, keylen, engine, NULL);
    HMAC_Update(ctx, (unsigned char*)input, inlen);
    HMAC_Final(ctx, mdstr, &mdlen);
	APP_DUMP_BUFFER(mdlen, mdstr);
	char strhex[256]="";
	hex2str(mdstr, mdlen, strhex);
    memset(output, 0 ,sizeof(output));
	strcpy(output, strhex);
	outlen = strlen(output);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------output = %s,outlen = %d\n",output,outlen);
    //HMAC_CTX_cleanup(&ctx);
	HMAC_CTX_free(ctx);

    return 0;
}

#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_MQTT_ONENET)
#define WRMAXNUM 100

extern datawrite_list_t writelist[WRMAXNUM];
extern datawrite_ack_list_t writelist_ack[WRMAXNUM];
extern int writeack_count;
#ifdef HAVE_FF625310004168A1_AKS
int deviceID_writelist_insert(char *deviceID, char *name, char *val)
{
	int i;
	for(i=0;i<WRMAXNUM;i++) 
    {
		if(writelist[i].wf==0) 
        {
			writelist[i].dataname = (char *)malloc(DATA_ID_LEN);
			if(!writelist[i].dataname) 
            {
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "malloc fail,exit");
				exit(0);
			}
			writelist[i].value = (char *)malloc(256);
			if(!writelist[i].value) 
            {
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "malloc fail,exit");
				exit(0);
			}
            char setname[128] = "";
            sprintf(setname, "PLC%s*%s", deviceID, name);
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "setname = %s\n", setname);
			strcpy(writelist[i].dataname, setname);
			strcpy(writelist[i].value, val);
			writelist[i].wf= 1;
			nvram_set("batch_setup", "1");
			writelist_ack_intsert(name);
			return 1;
		}
	}

	return 0;
}
#endif
int ali_iot_writelist_insert(char *devaddr, char *name, char *val)
{
	int i;
	for(i=0;i<WRMAXNUM;i++) 
    {
		if(writelist[i].wf==0) 
        {
			writelist[i].dataname = (char *)malloc(DATA_ID_LEN);
			if(!writelist[i].dataname) 
            {
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "malloc fail,exit");
				exit(0);
			}
			writelist[i].value = (char *)malloc(256);
			if(!writelist[i].value) 
            {
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "malloc fail,exit");
				exit(0);
			}
            char setname[128] = "";
            sprintf(setname, "PLC%s*%s", devaddr, name);
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "setname = %s\n", setname);
			strcpy(writelist[i].dataname, setname);
			strcpy(writelist[i].value, val);
			writelist[i].wf= 1;
			nvram_set("batch_setup", "1");
			writelist_ack_intsert(name);
			return 1;
		}
	}
	return 0;
}

int ali_iot_writelist_find_strstr(char *deviceID, char *devaddr, char *name, char *val, int cnt, int *index)
{
	int i;
	int is_write = 0;
	for(i=0;i<WRMAXNUM;i++) 
	{
		if(writelist[i].wf==1) 
		{
			if(cnt>1) 
			{
				if(strstr(writelist[i].dataname, "PLC"))
				{
					char PLCID[32] = "";
					char DATAID[128] = "";
					char *p,*q;
					p = strstr(writelist[i].dataname, "PLC");
					q = strchr(writelist[i].dataname, '*');
					memcpy(PLCID, p+3, q-p-3);
					sprintf(DATAID, "%s", q+1);
					if((strlen(deviceID) > 0 && !strcmp(deviceID, PLCID)) || !strcmp(devaddr, PLCID))
					{
						char *o;
						if(o=strstr(DATAID, name)) 
						{
							char idx[10]="";
							int len = strlen(DATAID);
							strncpy(idx, o+strlen(name), len-strlen(name));
							int isnum = is_numbers(idx);
							DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"index:%s, isnum:%d\n", idx, isnum);
							if(isnum&&(atoi(idx)<=cnt)) 
							{
								*index = atoi(idx);
								if(*index==0)
									*index = -1;
								is_write = 1;
								break;
							}
						}
					}
				}
				else
				{
					char *p;
					if(p=strstr(writelist[i].dataname, name)) 
					{
						p+=strlen(name);
						char idx[10]="";
						int len = strlen(writelist[i].dataname);
						strncpy(idx, p+strlen(name), len-strlen(name));
						int isnum = is_numbers(idx);
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"index:%s, isnum:%d\n", idx, isnum);
						if(isnum&&(atoi(idx)<=cnt)) 
						{
							*index = atoi(idx);
							if(*index==0)
								*index = -1;
							is_write = 1;
							break;
						}
					}	
				}
			}
			else 
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "writelist[i].dataname:%s, name:%s\n", writelist[i].dataname, name);
				if(strstr(writelist[i].dataname, "PLC"))
				{
					char PLCID[32] = "";
					char DATAID[128] = "";
					char *p,*q;
					p = strstr(writelist[i].dataname, "PLC");
					q = strchr(writelist[i].dataname, '*');
					memcpy(PLCID, p+3, q-p-3);
					sprintf(DATAID, "%s", q+1);
					if((strlen(deviceID) > 0 && !strcmp(deviceID, PLCID)) || !strcmp(devaddr, PLCID))
					{
						if(!strcmp(DATAID, name)) 
						{
							is_write = 1;
							break;
						}
					}
				}
				else
				{
					if(!strcmp(writelist[i].dataname, name)) 
					{
						is_write = 1;
						break;
					}
				}
			}
		}
	}
	if(is_write)
	{
		strcpy(val,writelist[i].value);
		writelist[i].wf= 0;
		writelist_free(i);
		nvram_set("mqtt_wf", "1");
		
		return 1;
	}
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	return 0;
}
#endif

#if defined(HAVE_DISPLAY_SUBDEV)
int show_suvdev_status_v25()
{
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;

	if(list_empty(&plc_list)) 
    {
		return 0;
	}
    int ret = 0, idx = 0;
    int i = 0, j = 0;
    int centercnt = atoi(nvram_safe_get("centercnt"));
    for(idx = 0; idx < centercnt; idx++)
    {
        ct_t *c = get_mult_center(idx);
        ct_ali_iot_t *p = c->pa.mqtt_s.ali;
        if(!(c->proto==TRNS_PROTO_ALI_YUN
            || c->proto==TRNS_PROTO_ONENET_STUDIO
            || c->proto==TRNS_PROTO_UNILINK))
        {
            return 0;
        }
        char connect_type[128] = "";
        sprintf(connect_type, "connect_type%d", c->idx+1);
        if(!nvram_match(connect_type, "1"))
        {
            return 0;
        }
        char filename[128] = "";
        sprintf(filename, "/tmp/root/suvdev_status%d.txt", idx+1);
        FILE *fp = fopen(filename, "w");

        if(!fp) 
        {
            DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "open %s fail!!!", filename);
            fclose(fp);
            return 1;
        }
        int datacnt = 0;
    	list_for_each_safe(p_list, p_q, &plc_list) 
    	{
    		p_elm = list_entry(p_list, plc_t, chn_node);
    		plc_data_node_t *elm;
    		struct list_head *list;
    		struct list_head *q;
    		if(!(p_elm->bindcenter==0||p_elm->bindcenter==(idx+1))) continue;
            for(i = 0; i < p_elm->toponode; i++)
            {
                for(j = 0; j < p->toponode; j++)
                {
#ifdef HAVE_FF1620210517M635
                    if(!strcmp(p->topodev[j].groupID, p_elm->subdev[i].groupID)
#else
                    if(!strcmp(p->topodev[j].devaddr, p_elm->subdev[i].devaddr)
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
                        && !strcmp(p->topodev[j].productKey, p_elm->subdev[i].productKey) 
#endif
                        && !strcmp(p->topodev[j].deviceName, p_elm->subdev[i].deviceName))
                    {
                        char buf[128]="";
                        if(p->topodev[j].enable)
                        {
                            if(p->topodev[j].online)
                            {
#ifdef HAVE_ALI_IOT_MDBS_NEW
#ifdef HAVE_FF1620210517M635
                                sprintf(buf, "%d,%s,%s,%s,Joined,Connected\r\n", p_elm->chn, p_elm->subdev[i].groupID, p_elm->subdev[i].productKey, p_elm->subdev[i].deviceName);
#else
                                sprintf(buf, "%d,%s,%s,%s,Joined,Connected\r\n", p_elm->chn, p_elm->subdev[i].devaddr, p_elm->subdev[i].productKey, p_elm->subdev[i].deviceName);
#endif
#endif
                                fprintf(fp, "%s", buf);
                            }
                            else
                            {
#ifdef HAVE_ALI_IOT_MDBS_NEW
#ifdef HAVE_FF1620210517M635
                                sprintf(buf, "%d,%s,%s,%s,Joined,Connecting\r\n", p_elm->chn, p_elm->subdev[i].groupID, p_elm->subdev[i].productKey, p_elm->subdev[i].deviceName);
#else

                                sprintf(buf, "%d,%s,%s,%s,Joined,Connecting\r\n", p_elm->chn, p_elm->subdev[i].devaddr, p_elm->subdev[i].productKey, p_elm->subdev[i].deviceName);
#endif
#endif
                                fprintf(fp, "%s", buf);
                            }
                        }
                        else
                        {
#ifdef HAVE_ALI_IOT_MDBS_NEW
#ifdef HAVE_FF1620210517M635
                            sprintf(buf, "%d,%s,%s,%s,Joining,Connecting\r\n", p_elm->chn, p_elm->subdev[i].groupID, p_elm->subdev[i].productKey, p_elm->subdev[i].deviceName);
#else
                            sprintf(buf, "%d,%s,%s,%s,Joining,Connecting\r\n", p_elm->chn, p_elm->subdev[i].devaddr, p_elm->subdev[i].productKey, p_elm->subdev[i].deviceName);
#endif
#endif                      fprintf(fp, "%s", buf);
                        }
                    }
                }
            }
    	}
        fclose(fp);
    }
}

#endif

#ifdef HAVE_FF3320220516WJ5Q
void *fun_ifname_hander()
{
	while(1)
	{
		char BID[128] ="", com[4], msg[256] = "";
		sprintf(BID, nvram_safe_get("ifnameBID"));
		sprintf(com, nvram_safe_get("ifnamecom"));
		sprintf(msg, nvram_safe_get("ifnamemsg"));
		if(strlen(BID) > 0 && strlen(com) > 0 && strlen(msg) > 0)
		{	
			char en[32]="";
			sprintf(en, "chn_en%s", com);
			if(nvram_match(en, "1"))
			{	
				int num = atoi(com)-1;
				char OutHexBuffer[256] = "";
				int size = StrToHex(OutHexBuffer, msg, strlen(msg));
				SMTGW_APP_DUMP_BUFFER(size, OutHexBuffer);
				extern fds_t fds[5];
				int iRet = write(fds[num].rs485fd, OutHexBuffer, size);
				APP_DUMP_BUFFER(size, OutHexBuffer);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "iRet = %d,fd = %d\n", iRet, fds[num].rs485fd);
			}
			nvram_unset("ifnameBID");
			nvram_unset("ifnamecom");
			nvram_unset("ifnamemsg");
		}
		usleep(200);
		sleep(3);
	}
}
void smtp_alarm_json(char *portid, char *dataval, int mode)
{
	cJSON* root = NULL;
	char smtp_json[MESSAGE_MAXLEN] = "";
	sprintf(smtp_json, nvram_safe_get("smtp_json"));
	if(strlen(smtp_json) == 0)
	{
		root = cJSON_CreateObject();
		nvram_set("smtp_json", cJSON_Print(root));
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "root->type = %d\n",root->type);
	}
	else
	{
		root = cJSON_Parse(smtp_json);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "root->type = %d\n",root->type);
	}
	if(root->type != cJSON_Object)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Error before: [%s]\n", cJSON_GetErrorPtr());
		root = cJSON_CreateObject();
		nvram_set("smtp_json", cJSON_Print(root));
	}
	else
	{
		cJSON * dataObj = cJSON_GetObjectItem(root, portid);
		if(dataObj == NULL)
		{
			char temp[256] = "";
			if(mode == 1)
			{
				sprintf(temp, "Value %s exceeds the upper limit.", dataval);
			}
			else if(mode == 2)
			{
				sprintf(temp, "Value %s exceeds the lower limit.", dataval);
			}
			cJSON_AddItemToObject(root, portid, cJSON_CreateString(temp));
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "msg = %s\n",cJSON_Print(root));
			nvram_set("smtp_json", cJSON_Print(root));
		}
	}
	cJSON_Delete(root);
}
#endif
#ifdef HAVE_FF8820220827WNJJ
void FF8820220827WNJJ_device_status_reply(ct_t *ct)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* root = cJSON_CreateObject();
	cJSON_AddStringToObject(root, "Client ID", p->clientid);
	cJSON_AddStringToObject(root, "ICCID", nvram_safe_get("iccid"));
	cJSON_AddStringToObject(root, "IMEI", nvram_safe_get("imei"));
	if(nvram_match("wan_proto", "4gdhcp") || nvram_match("wan_proto", "3g"))
	{
		cJSON_AddStringToObject(root, "Network Mode", "4G");
	}
	else if(nvram_match("wan_proto", "static") || nvram_match("wan_proto", "dhcp") || nvram_match("wan_proto", "pppoe"))
	{
		cJSON_AddStringToObject(root, "Network Mode", "Wired");
	}
	else
	{
		cJSON_AddStringToObject(root, "Network Mode", "WiFi");
	}
	int dbm = 0;
	int i = atoi(nvram_default_get("dbm", "99"));
	if( i >= 0 && i <= 31)
		dbm = 51 + (31 - i) * 2;
	else if(i < 99)
		dbm = 51;
	else if(i == 99)
		dbm = 113;
	else if(i >= 100 && i <= 191)
	{
		dbm= 116 - i + 100;
	}
	else 
	{
		dbm = 116;
	}
	char dbm_str[32] = "";
	sprintf(dbm_str, "%d dbm", dbm);
	cJSON_AddStringToObject(root, "Signal Intensity", dbm_str);
	cJSON_AddStringToObject(root, "Wan Ip", nvram_safe_get("wan_ipaddr"));
	int ret = strlen(cJSON_Print(root));
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, p->pubtopic);
	mosquitto_publish(p->mosq, NULL, p->pubtopic, ret, cJSON_Print(root), 1, false);
	cJSON_Delete(root);
}
#endif

#if defined(HAVE_IPQ4019)
static int dbm = 255;
static int bkup_dbm = 255;
#else
static int dbm = 113;
static int bkup_dbm = 113;
#endif
static void signal_dbm_string_5G_dbm(char *out, int is_bkup)
{
	char *ptmp;
	int dbm_tmp = 255;
	int tmpval=0;
	int moduletype=0;

	char module_name_nv[20]={0};
	if(is_bkup)
	{
		dbm_tmp = atoi(nvram_default_get("bkup_5g_rsrp", "255"));
		moduletype = atoi(nvram_safe_get("bkup3gmodule"));
		strcpy(module_name_nv,"bkupmodulename");
	}
	else
	{
		dbm_tmp = atoi(nvram_default_get("5g_rsrp", "255"));
		moduletype = atoi(nvram_safe_get("3gmodule"));
		strcpy(module_name_nv,"modulename");
	}

	tmpval = dbm_tmp;
	
	char *pcol1,*pcol2,*pcol3,*pcol4,*pcol5;
	#define SIGNAL_BAR_GRAY      "F5F5F5"
	#define SIGNAL_BAR_GREEN     "00FF00"
	pcol1=pcol2=pcol3=pcol4=pcol5=SIGNAL_BAR_GRAY;
	
	if(nvram_match(module_name_nv,"FM150") || nvram_match(module_name_nv,"FM650"))
	{
		if(dbm_tmp>0 && dbm_tmp<=126)
			dbm_tmp -= 157;
	}
	else if(moduletype == MODULE_HUAWEI_MH5000 || moduletype == MODULE_HUAWEI_MH5000_32)
	{
		if(dbm_tmp>0 && dbm_tmp<=97)
			dbm_tmp -= 141;
	}
	else if( moduletype == MODULE_SLM730 )
	{
		if(dbm_tmp>0 && dbm_tmp<=97)
			dbm_tmp -= 141;
	}
	else if(nvram_match(module_name_nv,"N510M"))
	{
		if(dbm_tmp<0)
			dbm_tmp = dbm_tmp/10;
	}


	if(dbm_tmp > -44 || dbm_tmp < -140 )
		;
	else if(dbm_tmp >= -85)
		pcol1=pcol2=pcol3=pcol4=pcol5=SIGNAL_BAR_GREEN;//very good
	else if(dbm_tmp >= -95)
		pcol1=pcol2=pcol3=pcol4=SIGNAL_BAR_GREEN;//good
	else if(dbm_tmp >= -105)
		pcol1=pcol2=pcol3=SIGNAL_BAR_GREEN;//normal
	else if(dbm_tmp >= -115)
		pcol1=pcol2=SIGNAL_BAR_GREEN;//bad
	else if(dbm_tmp >= -140 )//19
		pcol1=SIGNAL_BAR_GREEN;//too bad
	else;
	sprintf(out, "%d", dbm_tmp);
	return 0;
}
static void bkup_signal_dbm_string(char *out)
{
	char *ptmp;
	int i = 99;
	int bkup_dbm_tmp = 113;
	bkup_dbm = 113;
	if(strlen(nvram_safe_get("bkup_dbm")))
		i = atoi(nvram_safe_get("bkup_dbm"));
	if(i>=0 && i<=31)
		bkup_dbm=51+(31-i)*2;
	else if(i<99)
		bkup_dbm=51;
	else if(i==99)
		bkup_dbm=113;
	else if(i>=100 && i<=191)
	{
		bkup_dbm=116-i+100;
	}
	else 
		bkup_dbm=116;
	bkup_dbm_tmp = bkup_dbm;
	switch(atoi(nvram_safe_get("bkup3gmodule")))
	{
		case MODULE_ZTE_MC8630:
		case MODULE_ZTE_MC8630C:
        	case MODULE_YUGE_CEM630:
		case MODULE_ZTE_MC8630L:
		case MODULE_HUAWEI_EM660:
	//	case MODULE_HUAWEI_MC509:
		case MODULE_ANYDATA_DTL818:
		{
			if(i>=0 && i<=31)
				bkup_dbm=125-i*50/31;
			else if(i<99)
				bkup_dbm=75;
			else if(i==99)
				bkup_dbm=125;
			bkup_dbm_tmp = bkup_dbm - 20;
		}
			break;
		default:
			break;
	}
		//signal bar
	{
		char *pcol1,*pcol2,*pcol3,*pcol4,*pcol5;
	#define SIGNAL_BAR_GRAY      "F5F5F5"
	#define SIGNAL_BAR_GREEN     "00FF00"
		pcol1=pcol2=pcol3=pcol4=pcol5=SIGNAL_BAR_GRAY;
		if(i>=100)
		{

			if(bkup_dbm>=116)
			{
				;
			}
			else if(bkup_dbm_tmp>=97 && bkup_dbm_tmp<116)
			{
				//1 col
				pcol1=SIGNAL_BAR_GREEN;
			}
			else if(bkup_dbm_tmp>=79 && bkup_dbm_tmp<=97)
			{
				//2 col
				pcol1=pcol2=SIGNAL_BAR_GREEN;
			}
			else if(bkup_dbm_tmp>=61 && bkup_dbm_tmp<=79)
			{
				//3 col
				pcol1=pcol2=pcol3=SIGNAL_BAR_GREEN;
			}
			else if(bkup_dbm_tmp>=43 && bkup_dbm_tmp<=61)
			{
				//4 col
				pcol1=pcol2=pcol3=pcol4=SIGNAL_BAR_GREEN;
			}
			else if(bkup_dbm_tmp>=25 && bkup_dbm_tmp<=43)
			{
				//5 col
				pcol1=pcol2=pcol3=pcol4=pcol5=SIGNAL_BAR_GREEN;
			}
			else;
		}
		else
		{
			if(bkup_dbm>=113)
			{
				;
			}
			else if(bkup_dbm_tmp>=103 && bkup_dbm_tmp<113)
			{
				//1 col
				pcol1=SIGNAL_BAR_GREEN;
			}
			else if(bkup_dbm_tmp>=91 && bkup_dbm_tmp<=102)
			{
				//2 col
				pcol1=pcol2=SIGNAL_BAR_GREEN;
			}
			else if(bkup_dbm_tmp>=79 && bkup_dbm_tmp<=90)
			{
				//3 col
				pcol1=pcol2=pcol3=SIGNAL_BAR_GREEN;
			}
			else if(bkup_dbm_tmp>=67 && bkup_dbm_tmp<=78)
			{
				//4 col
				pcol1=pcol2=pcol3=pcol4=SIGNAL_BAR_GREEN;
			}
			else if(bkup_dbm_tmp>=51 && bkup_dbm_tmp<=66)
			{
				//5 col
				pcol1=pcol2=pcol3=pcol4=pcol5=SIGNAL_BAR_GREEN;
			}
			else;
		}

	}
		//signal bar end
		sprintf(out, "%d", bkup_dbm_tmp);
		  return 0;
}

static void bkup_signal_dbm_string_lte(char *out)
{
	char *ptmp;
	int tmpval=0;

	bkup_dbm = 255;
	
	int dbm_tmp = atoi(nvram_default_get("bkup_lte_rsrp", "255"));
	int moduletype = atoi(nvram_safe_get("bkup3gmodule"));
	
	tmpval = dbm_tmp;

	if(moduletype == MODULE_HUAWEI_MH5000 || moduletype == MODULE_HUAWEI_MH5000_32)
	{
		if(dbm_tmp==255)
		{
			dbm_tmp = atoi(nvram_default_get("bkup_wcdma_rssi", "255"));
			
			if(dbm_tmp>0 && dbm_tmp<=96)
			{
				dbm_tmp -= 121;
				bkup_dbm = dbm_tmp;
			}
		}
		
		if(dbm_tmp>0 && dbm_tmp<=97)
		{
			dbm_tmp -= 141;
			bkup_dbm = dbm_tmp;
		}
	}
	else if(nvram_match("bkupmodulename","FM150") || nvram_match("bkupmodulename","FM650") )
	{
		if(dbm_tmp>0 && dbm_tmp<=126)
		{
			dbm_tmp -= 141;
			bkup_dbm = dbm_tmp;
		}
	}
	#if defined(HAVE_IPQ4019)
	else if(nvram_match("bkupmodulename","N510M"))
	{
		if(dbm_tmp<0)
		{
			dbm_tmp = dbm_tmp/10;
			bkup_dbm = dbm_tmp;
		}
	}
	#endif
	else
	{
		bkup_dbm = dbm_tmp;
	}

	char *pcol1,*pcol2,*pcol3,*pcol4,*pcol5;
	#define SIGNAL_BAR_GRAY      "F5F5F5"
	#define SIGNAL_BAR_GREEN     "00FF00"
	pcol1=pcol2=pcol3=pcol4=pcol5=SIGNAL_BAR_GRAY;


	if(dbm_tmp > -44 || dbm_tmp < -140 )
		;
	else if(dbm_tmp >= -85)
		pcol1=pcol2=pcol3=pcol4=pcol5=SIGNAL_BAR_GREEN;//very good
	else if(dbm_tmp >= -95)
		pcol1=pcol2=pcol3=pcol4=SIGNAL_BAR_GREEN;//good
	else if(dbm_tmp >= -105)
		pcol1=pcol2=pcol3=SIGNAL_BAR_GREEN;//normal
	else if(dbm_tmp >= -115)
		pcol1=pcol2=SIGNAL_BAR_GREEN;//bad
	else if(dbm_tmp>= -140 )//19
		pcol1=SIGNAL_BAR_GREEN;//too bad
	else;
	
	sprintf(out, "%d", dbm_tmp);
	return 0;
}

int signal_dbm_string(uint8_t *out)
{
	int i = 99;
	int dbm= 113;
	if(strlen(nvram_safe_get("dbm")))
		i = atoi(nvram_safe_get("dbm"));
	if(i>=0 && i<=31)
		dbm=51+(31-i)*2;
	else if(i<99)
		dbm=51;
	else if(i==99)
		dbm=113;
	else if(i>=100 && i<=191)
	{
		dbm=116-i+100;
	}
	else 
		dbm=116;
	sprintf(out, "%d", dbm);
	return dbm;
}
static void signal_dbm_string_lte(uint8_t *out)
{
	char *ptmp;
	int tmpval=0;

	dbm = 255;
	
	int dbm_tmp = atoi(nvram_default_get("lte_rsrp", "255"));

	tmpval = dbm_tmp;

	if(nvram_match("current_module_name","MH5000")|| nvram_match("current_module_name","MH5000-32"))
	{
		if(dbm_tmp==255)
		{
			dbm_tmp = atoi(nvram_default_get("wcdma_rssi", "255"));
			
			if(dbm_tmp>0 && dbm_tmp<=96)
			{
				dbm_tmp -= 121;
				dbm = dbm_tmp;
			}
		}
		
		if(dbm_tmp>0 && dbm_tmp<=97)
		{
			dbm_tmp -= 141;
			dbm = dbm_tmp;
		}
	}
	else if(nvram_match("current_module_name","FM150") || nvram_match("current_module_name","FM650") )
	{
		if(dbm_tmp>0 && dbm_tmp<=126)
		{
			dbm_tmp -= 141;
			dbm = dbm_tmp;
		}
	}
	#if defined(HAVE_IPQ4019)
	else if(nvram_match("current_module_name","N510M"))
	{
		if(dbm_tmp<0)
		{
			dbm_tmp = dbm_tmp/10;
			dbm = dbm_tmp;
		}
	}
	#endif
	else// if(nvram_match("current_module_name","N510M"))
	{
		dbm = dbm_tmp;
	}
	sprintf(out, "%d", dbm);
	char *pcol1,*pcol2,*pcol3,*pcol4,*pcol5;
	#define SIGNAL_BAR_GRAY      "F5F5F5"
	#define SIGNAL_BAR_GREEN     "00FF00"
	pcol1=pcol2=pcol3=pcol4=pcol5=SIGNAL_BAR_GRAY;


	if(dbm_tmp > -44 || dbm_tmp < -140 )
		;
	else if(dbm_tmp >= -85)
		pcol1=pcol2=pcol3=pcol4=pcol5=SIGNAL_BAR_GREEN;//very good
	else if(dbm_tmp >= -95)
		pcol1=pcol2=pcol3=pcol4=SIGNAL_BAR_GREEN;//good
	else if(dbm_tmp >= -105)
		pcol1=pcol2=pcol3=SIGNAL_BAR_GREEN;//normal
	else if(dbm_tmp >= -115)
		pcol1=pcol2=SIGNAL_BAR_GREEN;//bad
	else if(dbm_tmp>= -140 )//19
		pcol1=SIGNAL_BAR_GREEN;//too bad
	else;

	return 0;
}

void nvram_status_get(uint8_t * param, uint8_t * out)
{
	uint8_t *wan_ipaddr, *wan_netmask, *wan_gateway;
	uint8_t *status1 = "", *status2 = "", *hidden1, *hidden2, *button1 = "";
	uint8_t *wan_proto = nvram_safe_get("wan_proto");
	int wan_link = check_wan_link(0);
	int trans = 0;
	int module_type = atoi(nvram_safe_get("3gmodule")); 
	if (!strcmp(wan_proto, "pptp")) 
	{
		wan_ipaddr = wan_link ? nvram_safe_get("pptp_get_ip") : nvram_safe_get("wan_ipaddr");
		wan_netmask = wan_link ? nvram_safe_get("wan_netmask") : nvram_safe_get("wan_netmask");
		wan_gateway = wan_link ? nvram_safe_get("wan_gateway") : nvram_safe_get("pptp_server_ip");
	} 
	else if (!strcmp(wan_proto, "pppoe")
#ifdef HAVE_PPPOATM
	|| !strcmp(wan_proto, "pppoa")
#endif
#ifdef HAVE_3G
	|| !strcmp(wan_proto, "3g")
#ifdef HAVE_DUALSIM
	|| !strcmp(wan_proto, "3glink")
#endif
#endif	
	) 
	{
		wan_ipaddr = wan_link ? nvram_safe_get("wan_ipaddr") : "0.0.0.0";
		wan_netmask = wan_link ? nvram_safe_get("wan_netmask") : "0.0.0.0";
		wan_gateway = wan_link ? nvram_safe_get("wan_gateway") : "0.0.0.0";
	} 
#ifdef HAVE_L2TP
	else if (!strcmp(wan_proto, "l2tp")) 
	{
		wan_ipaddr = wan_link ? nvram_safe_get("l2tp_get_ip") : nvram_safe_get("wan_ipaddr");
		wan_netmask = wan_link ? nvram_safe_get("wan_netmask") : nvram_safe_get("wan_netmask");
		wan_gateway = wan_link ? nvram_safe_get("wan_gateway") : nvram_safe_get("wan_gateway");
	} 
#endif
	else 
	{
		wan_ipaddr = nvram_safe_get("wan_ipaddr");
		wan_gateway = nvram_safe_get("wan_gateway");
		wan_netmask = nvram_safe_get("wan_netmask");
	}
	if ((!strcmp(param, "wan_3g_signal"))&&(!strcmp(wan_proto, "3g")
#ifdef HAVE_DUALSIM
			|| !strcmp(wan_proto, "3glink")
#endif
			|| !strcmp(wan_proto, "dhcp") || !strcmp(wan_proto, "dhcp1") || !strcmp(wan_proto, "4gdhcp") || !strcmp(wan_proto, "4gdhcp1")
	))
	{
		if(nvram_match("modulename","MH5000")|| nvram_match("modulename","MH5000-32") 
			|| nvram_match("modulename","FM150")
			|| nvram_match("modulename","FM650")
			|| (atoi(nvram_safe_get("3gmodule")) == MODULE_QUECT_RM500Q)
		    || (atoi(nvram_safe_get("3gmodule")) == MODULE_QUECT_RM500U)
		    || (atoi(nvram_safe_get("3gmodule")) == MODULE_SIMCOM_8200EA)
			|| nvram_match("modulename","N510M")
			)
		{
			signal_dbm_string_lte(out);
		}
		else
			signal_dbm_string(out);
	}
	else if ((!strcmp(param, "wan_3g_signal_str"))&&(!strcmp(wan_proto, "3g")
#ifdef HAVE_DUALSIM
			|| !strcmp(wan_proto, "3glink")
#endif
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
				|| !strcmp(wan_proto, "dhcp") || !strcmp(wan_proto, "dhcp1") || !strcmp(wan_proto, "4gdhcp") || !strcmp(wan_proto, "4gdhcp1")
#endif
		))
		{
#ifdef HAVE_SINGAGPRE_POWER
			unsigned int dbm_cen = 0;
			switch(atoi(nvram_safe_get("3gmodule")))
			{
				case MODULE_ZTE_MC8630:
				case MODULE_ZTE_MC8630C:
					case MODULE_YUGE_CEM630:
				case MODULE_ZTE_MC8630L:
				case MODULE_HUAWEI_EM660:
			//	case MODULE_HUAWEI_MC509:
				case MODULE_ANYDATA_DTL818:
				{
					dbm_cen = 250 - 2 * dbm;
				}
				break;
				default:
					dbm_cen = 100 - 50 * ( dbm - 51 ) / 31;
				break;
			}
			if (dbm > 0)
				sprintf(out, "-%d", dbm);
			else
				sprintf(out, "%d", dbm);
			
#elif HAVE_SZZJ
			sprintf(out, "-%d", dbm);
#else
			if(atoi(nvram_safe_get("3gmodule"))==MODULE_CX630x){
				int idBm = atoi(nvram_safe_get("dbm"));
				if(idBm>=200 && idBm<=297)
					sprintf(out, "%d", idBm-341);
				else
					sprintf(out, "0");
			}else{
				if(dbm>0)
				{
					if(dbm==255)
						sprintf(out, "0");
					else
						sprintf(out, "-%d", dbm);
				}
				else
					sprintf(out, "%d", dbm);
			}
#endif
		}

	else if((!strcmp(param, "wan_3g_net"))
	&&(!strcmp(wan_proto, "3g")
#ifdef HAVE_DUALSIM
	|| !strcmp(wan_proto, "3glink")
#endif
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
	|| !strcmp(wan_proto, "dhcp") 
	|| !strcmp(wan_proto, "dhcp1") 
	|| !strcmp(wan_proto, "4gdhcp") 
	|| !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
		if(strlen(nvram_safe_get("network")))
		{
#if defined(HAVE_MAXON) && defined(HAVE_MTK7621)
			int8_t *pNetwork = nvram_safe_get("network");
			if(strstr(pNetwork, "LTE"))
				sprintf(out, "4G %s", nvram_safe_get("network"));
			else if(strstr(pNetwork, "PA") || strstr(pNetwork, "UMTS") || strstr(pNetwork, "EDGE"))
				sprintf(out, "3G %s", nvram_safe_get("network"));
			else if(strstr(pNetwork, "GSM") || strstr(pNetwork, "GPRS"))
				sprintf(out, "2G %s", nvram_safe_get("network"));
			else
#endif
				sprintf(out, "%s", nvram_safe_get("network"));
			
		}
#else
		if(strlen(nvram_safe_get("network")) && module_type != MODULE_UNKNOWN)
		{
			sprintf(out, nvram_safe_get("network"));
		}
#endif
		else
		{
			sprintf(out,  "N-NONE");
		}
	}
#if defined(HAVE_ELEKTRO)||defined(HAVE_OneCommerce)
	else if((!strcmp(param, "cellid"))
		&&(!strcmp(wan_proto, "3g") 
		|| !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") 
		|| !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("cellid")) && module_type != MODULE_UNKNOWN)
		{
#ifdef HAVE_OneCommerce
			int8_t szCellID[12]={0};
			strcpy(szCellID, (int8_t *)nvram_safe_get("cellid"));
			if(strlen(szCellID)>2)
			{
				int8_t szBuf1[4]={0}, szBuf2[8]={0}, szCellID1[4]={0}, szCellID2[8]={0};
				strncpy(szBuf1, szCellID+strlen(szCellID)-2, 2);
				strncpy(szBuf2, szCellID, strlen(szCellID)-2);
				hexToDec(szBuf1);
				sprintf(out, "%07u-%03u", hexToDec(szBuf2), hexToDec(szBuf1));
			}
			else
				sprintf(out, "");
#else
			sprintf(out, (int8_t *)nvram_safe_get("cellid"));
#endif
		}
		else
			sprintf(out, "UNKNOWN");
	}
	else if((!strcmp(param, "cellid1"))
		&&(!strcmp(wan_proto, "3g") 
		|| !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") 
		|| !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("cellid")) && module_type != MODULE_UNKNOWN)
		{
			sprintf(out, "%u", hexToDec(nvram_safe_get("cellid")));
		}
		else
			sprintf(out, "UNKNOWN");
	}
	else if((!strcmp(param, "pci"))
		&&(!strcmp(wan_proto, "3g") 
		|| !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") 
		|| !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("pci")) && module_type != MODULE_UNKNOWN)
		{
#ifdef HAVE_DUALSIM
			sprintf(out, nvram_safe_get("pci"));
#else
			sprintf(out, "%u", hexToDec(nvram_safe_get("pci")));
#endif
		}
		else
			sprintf(out, "UNKNOWN");
	}
	else if((!strcmp(param, "earfcn"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("earfcn")) && module_type != MODULE_UNKNOWN)
#ifdef HAVE_DUALSIM
			sprintf(out, nvram_safe_get("earfcn"));
#else
			sprintf(out, "%u", hexToDec(nvram_safe_get("earfcn")));
#endif
		else
			sprintf(out, "UNKNOWN");
	}
	else if((!strcmp(param, "imsi"))
		&&(!strcmp(wan_proto, "3g") 
		|| !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") 
		|| !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("imsi")) && module_type != MODULE_UNKNOWN)
			sprintf(out, (int8_t *)nvram_safe_get("imsi"));
		else
			sprintf(out, "UNKNOWN");
	}
#endif
	else if((!strcmp(param, "iccid"))
		&&(!strcmp(wan_proto, "3g") 
		|| !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") 
		|| !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("iccid")) && module_type != MODULE_UNKNOWN)
			sprintf(out, (int8_t *)nvram_safe_get("iccid"));
		else
			sprintf(out, "UNKNOWN");
	}
#ifdef HAVE_DNN_FM150
	else if(!strcmp(param, "wan_ipaddr2") && (!strcmp(wan_proto, "4gdhcp") || !strcmp(wan_proto, "4gdhcp1")))
	{
		if(access("/tmp/.wanuptime", R_OK) == 0)
		{
			sprintf(out, (int8_t *)nvram_safe_get("wan_ipaddr2"));
		}
		else
		{
			sprintf(out, "0.0.0.0");
		}
	}
	else if(!strcmp(param, "wan_netmask2") && (!strcmp(wan_proto, "4gdhcp") || !strcmp(wan_proto, "4gdhcp1")))
	{
		if(access("/tmp/.wanuptime", R_OK) == 0)
		{
			sprintf(out, (int8_t *)nvram_safe_get("wan_netmask2"));
		}
		else
		{
			sprintf(out, "0.0.0.0");
		}
	}
	else if(!strcmp(param, "wan_gateway2") && (!strcmp(wan_proto, "4gdhcp") || !strcmp(wan_proto, "4gdhcp1")))
	{
		if(access("/tmp/.wanuptime", R_OK) == 0)
		{
			sprintf(out, (int8_t *)nvram_safe_get("wan_gateway2"));
		}
		else
		{
			sprintf(out, "0.0.0.0");
		}
	}
#endif
#if defined(HAVE_3GADVANCED)
	||defined(HAVE_MEXICO_ONLINE_SERVICE)
	||defined(HAVE_OPER)
	||defined(HAVE_WICO)
	||defined(HAVE_JEAPtyLtd)
	||defined(HAVE_FF79200000039975_Indonesia)
	||defined(HAVE_FF625330001182D4)
	||defined(HAVE_FF62535000286645)
	||defined(HAVE_FF62544000381E6D)
	||defined(HAVE_FF9320200420GJKR)
	||defined(HAVE_FF80200000065C6F)
	||defined(HAVE_FF9020220309EMC7)
	else if((!strcmp(param, "wan_3g_Provider"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("networkprovider")) && module_type != MODULE_UNKNOWN)
#if defined(HAVE_JEAPtyLtd)||defined(HAVE_FF625330001182D4)||defined(HAVE_FF62535000286645)||defined(HAVE_FF9320200420GJKR)
			sprintf(out, nvram_safe_get("networkprovider"));
#else
			//get_provider_info(wp, (int8_t *)nvram_safe_get("networkprovider"));
#endif
		else
			sprintf(out, "UNKNOWN");
	}
	else if((!strcmp(param, "wan_lte_scell"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("maxon_ltescell")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("maxon_ltescell"));
		else
			sprintf(out, "UNKNOWN");
	}
	else if((!strcmp(param, "wan_ltebw"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("maxon_ltebw")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("maxon_ltebw"));
		else
			sprintf(out, "UNKNOWN");
	}
	else if((!strcmp(param, "wan_lteSband"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("maxon_lteSband")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("maxon_lteSband"));
		else
			sprintf(out, "UNKNOWN");
	}
	else if((!strcmp(param, "wan_lte_ca"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("maxon_lteca")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("maxon_lteca"));
		else
			sprintf(out, "UNKNOWN");
	}
	else if((!strcmp(param, "wan_lte_band"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("band")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("band"));
		else
			sprintf(out, "UNKNOWN");
	}
	else if((!strcmp(param, "wan_3g_band"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("bandstr")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("bandstr"));
		else
			sprintf(out, "UNKNOWN");
	}
#elif defined(HAVE_WICO)
	else if(!strcmp(param, "networkprovider"))
	{
		if(strlen(nvram_safe_get("networkprovider")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("networkprovider"));
		else
			sprintf(out, "");
	}
#elif defined(HAVE_ELEKTRO)||defined(HAVE_FF6254400031867D)||defined(HAVE_FF625330001098BF)
	else if((!strcmp(param, "wan_3g_Provider"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("networkprovider")) && module_type != MODULE_UNKNOWN)
			sprintf(out,  (char *)nvram_safe_get("networkprovider"));
		else
			sprintf(out, "UNKNOWN");
	}
#endif
#if defined(HAVE_FF625330001098BF)
	else if((!strcmp(param, "dbm1"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")))
	{
		sprintf(out, "%s dBm", nvram_safe_get("dbm1"));		
	}
	else if((!strcmp(param, "dbm2"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")))
	{
		sprintf(out, "%s dBm", nvram_safe_get("dbm2"));
	}
	else if((!strcmp(param, "dbm3"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")))
	{
		sprintf(out, "%s dBm", nvram_safe_get("dbm3"));
	}
#endif
#if defined(HAVE_JEAPtyLtd)||defined(HAVE_FF62535000286645)||defined(HAVE_FF79100000097691)||defined(HAVE_FF02202109286)
	else if((!strcmp(param, "wan_simStatus"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		sprintf(out,  nvram_match("sim_card", "simok")?"Ok":"not inserted");
	}
	else if((!strcmp(param, "wan_netStatus"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		int8_t szNetwork[64]="", szStatName[64]="";
		strcpy(szNetwork, nvram_safe_get("network"));
		if(strstr(szNetwork, "5G") || strstr(szNetwork, "NR"))
			strcpy(szStatName, "cregStat_5G");
		else
			strcpy(szStatName, "cregStat");
		if(nvram_match(szStatName, "0") || nvram_match(szStatName, "2"))
		{
			sprintf(out, "not registered");
		}
		else if(nvram_match(szStatName, "1"))
		{
			sprintf(out, "registered, home network");
		}
		else if(nvram_match(szStatName, "3"))
		{
			sprintf(out, "registration denied");
		}
		else if(nvram_match(szStatName, "5"))
		{
			sprintf(out, "registered, roaming");
#ifdef HAVE_FF02202109286
		}
		else if(nvram_match(szStatName, "4"))
		{
			sprintf(out, "unknow");
#endif
		}
		else
		{
			sprintf(out, "not registered");
		}
	}
	
	else if((!strcmp(param, "wan_apn"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		sprintf(out,  nvram_safe_get("wan_apn"));
	}
	else if((!strcmp(param, "wan_3gmodule"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink") || !strcmp(wan_proto, "4gdhcp1")
#endif
	))
	{
		sprintf(out,  nvram_safe_get("wan_model"));
	}
#endif
#if defined(HAVE_NORBULK)||defined(HAVE_NEXTSYS)||defined(HAVE_FEIXIN_L2TP_NEW)||defined(HAVE_FF79100000097691)
	else if((!strcmp(param, "wan_3g_imsi"))&&(!strcmp(wan_proto, "3g") || !strcmp(wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(wan_proto, "3glink")
#endif
	))
	{
		if(strlen(nvram_safe_get("check_wan_imsi")) && module_type != MODULE_UNKNOWN)
			sprintf(out,  (int8_t *)nvram_safe_get("check_wan_imsi"));
		if(strlen(nvram_safe_get("imsi")) && module_type != MODULE_UNKNOWN)
			sprintf(out,  (int8_t *)nvram_safe_get("imsi"));
		else
			sprintf(out, "UNKNOWN,PLS WAIT... ...");
	}
#endif
#ifdef HAVE_PORTIT
	if(!strcmp(param, "dualstate"))
	{
		if(nvram_match("3gonly", "1"))
			sprintf(out, "3G Only");
		else if(nvram_match("wanonly", "1"))
			sprintf(out, "WAN/ SAT Only");
		else
			sprintf(out, "Automatic");
	}
#endif
	else if(!strcmp(param, "Pacific_arfcn"))
	{
		if(strlen(nvram_safe_get("Pacific_arfcn")) && module_type != MODULE_UNKNOWN)
		{
			sprintf(out, nvram_safe_get("Pacific_arfcn"));
		}
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_MonscTAC"))
	{
		if(strlen(nvram_safe_get("Pacific_MonscTAC")) && module_type != MODULE_UNKNOWN)
		{
			sprintf(out, nvram_safe_get("Pacific_MonscTAC"));
		}
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_MonscPCI"))
	{
		if(strlen(nvram_safe_get("Pacific_MonscPCI")) && module_type != MODULE_UNKNOWN){
			sprintf(out, nvram_safe_get("Pacific_MonscPCI"));
		}
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_bs_num"))
	{
		int8_t szCellID[32]="";
		strcpy(szCellID, nvram_safe_get("Pacific_cell_id"));
		char *pNetwork = nvram_safe_get("network");
		
		if((atoi(nvram_safe_get("3gmodule")) == MODULE_HUAWEI_MH5000||atoi(nvram_safe_get("3gmodule")) == MODULE_HUAWEI_MH5000_32
			||atoi(nvram_safe_get("3gmodule")) == MODULE_LONGSUNG_LM9165 || atoi(nvram_safe_get("3gmodule")) == MODULE_LONGSUNG_U8300)
			&& (pNetwork && strstr(pNetwork, "NR")!=NULL || strstr(pNetwork, "5G")!=NULL || strstr(pNetwork, "SA")!=NULL) && (strlen(szCellID)==9))
		{
			int8_t szTempID[16]="";
			strncpy(szTempID, szCellID, 6);
			sprintf(out, "%u", hexToDec(szTempID));
		}
		else
		{
			sprintf(out, "");
		}
	}
	else if(!strcmp(param, "Pacific_cell_id"))
	{
		if(nvram_safe_get("Pacific_cell_id") && module_type != MODULE_UNKNOWN)
		{
			sprintf(out, nvram_safe_get("Pacific_cell_id"));
		}
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "band"))
	{
		if(strlen(nvram_safe_get("band")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("band"));
		else
			sprintf(out, "");
	}
#if defined(HAVE_Pacific_Online)||defined(HAVE_BeiJingHuaTai) ||defined(HAVE_FF62511000823060)||defined(HAVE_FF9920200616IXVV)||defined(HAVE_FF02202109286)
	else if(!strcmp(param, "Pacific_gps_coordinates"))
	{
		if(strlen(nvram_safe_get("Pacific_gps_coordinates")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("Pacific_gps_coordinates"));
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_rsrp")||!strcmp(param, "rsrp"))
	{
		if(strlen(nvram_safe_get("rsrp")) && module_type != MODULE_UNKNOWN)
		{
			int8_t szBuf[32]={0};
#if defined(HAVE_FF62511000823060)||defined(HAVE_FF02202109286)
			strcpy(szBuf, nvram_safe_get("rsrp"));
#else
			if(atoi(nvram_safe_get("3gmodule")) == MODULE_SIMCOM_7100)
			{
				sprintf(szBuf, "%d", atoi(nvram_safe_get("rsrp"))/10);
			}
			else
			{
				sprintf(szBuf, "%s", nvram_safe_get("rsrp"));
			}
#endif
			sprintf(out,  szBuf);
		}
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_rsrq")||!strcmp(param, "rsrq"))
	{
		if(nvram_safe_get("Pacific_rsrq") && module_type != MODULE_UNKNOWN)
		{
			int8_t szBuf[32]={0};
#if defined(HAVE_FF02202109286)
			strcpy(szBuf, nvram_safe_get("Pacific_rsrq"));
#else
			if(module_type == MODULE_SIMCOM_7100)
				sprintf(szBuf, "%s", nvram_safe_get("rsrq"));
			else
			{
				int i = atoi(nvram_safe_get("Pacific_rsrq"));
				Rsrq_dbm2Buf(i, szBuf);
			}
#endif
			sprintf(out, szBuf);
		}
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_sinr")||!strcmp(param, "sinr"))
	{
		if(nvram_safe_get("Pacific_sinr") && module_type != MODULE_UNKNOWN)
		{
			int8_t szBuf[32]={0};
#if defined(HAVE_FF62511000823060)||defined(HAVE_FF02202109286)
			strcpy(szBuf, nvram_safe_get("Pacific_sinr"));
#else
			if(module_type == MODULE_SIMCOM_7100)
				sprintf(szBuf, "%s", nvram_safe_get("sinr"));
			else
			{
				int i = atoi(nvram_safe_get("Pacific_sinr"));
				Sinr_dbm2Buf(i, szBuf);
			}
#endif
			sprintf(out,  szBuf);			
		}
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_ecio"))
	{
		if(strlen(nvram_safe_get("Pacific_ecio")) && module_type != MODULE_UNKNOWN)
		{
			int8_t szBuf[32]={0};
			int i = atoi(nvram_safe_get("Pacific_ecio"));
			Ecio_dbm2Buf(i, szBuf);
			sprintf(out,  szBuf);
		}
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_tx_power"))
	{
		if(strlen(nvram_safe_get("Pacific_tx_power")) && module_type != MODULE_UNKNOWN)
		{
			sprintf(out, nvram_safe_get("Pacific_tx_power"));
		}
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_lac"))
	{
		if(strlen(nvram_safe_get("Pacific_lac")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("Pacific_lac"));
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacifif_MONSC"))
	{
		if(strlen(nvram_safe_get("Pacifif_MONSC")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("Pacifif_MONSC"));
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacifif_MONNC"))
	{
		if(strlen(nvram_safe_get("Pacifif_MONNC")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("Pacifif_MONNC"));
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_rssi") || !strcmp(param, "rssi"))
	{
		if(strlen(nvram_safe_get("Pacific_rssi")) && module_type != MODULE_UNKNOWN)
		{
			int8_t szBuf[32]={0};
#if defined(HAVE_FF62511000823060)||defined(HAVE_FF02202109286)
			strcpy(szBuf, nvram_safe_get("Pacific_rssi"));
#else
			int i = atoi(nvram_safe_get("Pacific_rssi"));
			Rssi_Rsrp_dbm2Buf(i, szBuf);
#endif
			sprintf(out,  szBuf);
		}
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_tac"))
	{
		if(strlen(nvram_safe_get("imei")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("imei"));
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_mnc"))
	{
		if(strlen(nvram_safe_get("Pacific_mnc")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("Pacific_mnc"));
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_mcc"))
	{
		if(strlen(nvram_safe_get("Pacific_mcc")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("Pacific_mcc"));
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "iccid"))
	{
		if(strlen(nvram_safe_get("iccid")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("iccid"));
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "operator_name"))
	{
		if(strlen(nvram_safe_get("networkprovider")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("networkprovider"));
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_CGMM"))
	{
		if(strlen(nvram_safe_get("Pacific_CGMM")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("Pacific_CGMM"));
		else
			sprintf(out, "");
	}
	else if(!strcmp(param, "Pacific_imsi"))
	{
		if(strlen(nvram_safe_get("imsi")) && module_type != MODULE_UNKNOWN)
			sprintf(out, nvram_safe_get("imsi"));
		else
			sprintf(out, "");
	}
	#endif
#if defined(HAVE_IPQ4019)
	else if (!strcmp(param, "wan_5g_signal")&&(!strcmp(wan_proto, "4gdhcp") || !strcmp(wan_proto, "4gdhcp1")))
	{
		signal_dbm_string_5G_dbm(out, 0);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"wan_5g_signal = %s\n", out);
	}
	else if(!strcmp(param, "wan_3g_5grsrp")
		&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000  || 
		module_type == MODULE_ZTE_ZM9000 || 
		module_type == MODULE_LONGSUNG_U8300 || 
		nvram_match("modulename","F03X") ||
		module_type == MODULE_HUAWEI_MH5000_32 ||
		nvram_match("modulename","N510M") ||
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q ||
		module_type == MODULE_QUECT_RM500U ||
		module_type == MODULE_FORGE_SLM630)
		&& (nvram_match("wan_proto", "4gdhcp")||
		nvram_match("wan_proto", "4gdhcp1")))
	{
		int8_t *pNetwork = nvram_safe_get("network");

		if(module_type == MODULE_QUECT_RM500Q 
			|| nvram_match("modulename","F03X") 
			||module_type == MODULE_ZTE_ZM9000
			||nvram_match("modulename","N510M")
			||module_type == MODULE_QUECT_RM500U 
			|| module_type == MODULE_SIMCOM_8200EA )
		{
			int i = atoi(nvram_default_get("5g_rsrp","-145"));
			if(nvram_match("modulename","N510M"))
			{
				i = i/10;
			}
			sprintf(out, "%d", i);
		}
		else
		{	
			uint32_t i = atoi(nvram_default_get("5g_rsrp", "255"));
			if((i>0) && (i<255))
			{
				if(!strcmp(nvram_safe_get("modulename"),"FM150") || 
					!strcmp(nvram_safe_get("modulename"),"FM650"))
					sprintf(out, "%d", -157+i);
				else
					sprintf(out, "%d", -141+i);
			}
			else
				sprintf(out, "N-NONE");
		}
	}
#ifdef HAVE_HUAWEI_AUTH
	else if(!strcmp(param, "imei"))
	{
		if( (nvram_match("wan_proto", "4gdhcp")||nvram_match("wan_proto", "4gdhcp1")) && module_type != MODULE_UNKNOWN)
			sprintf(out,  nvram_safe_get("imei"));
	}
	else if(!strcmp(param, "imsi"))
	{
		if((nvram_match("wan_proto", "4gdhcp")||nvram_match("wan_proto", "4gdhcp1")) && module_type != MODULE_UNKNOWN)
			sprintf(out,  nvram_safe_get("imsi"));
	}
	else if(!strcmp(param, "rsrq")&&(
		module_type == MODULE_HUAWEI_ME909 || 
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_NWY_720 || 
		nvram_match("modulename","N510M") ||
		module_type == MODULE_LONGSUNG_LM9165 || 
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("wan_proto", "4gdhcp")||
		nvram_match("wan_proto", "4gdhcp1")))
	{
		if(atoi(nvram_safe_get("3gmodule")) == MODULE_NWY_720)
		{
			int8_t *ptmpVal = nvram_safe_get("rsrq");

			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f dB", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			int8_t *ptmpVal = nvram_safe_get("rsrq");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f dB", -19.5+((float)atoi(ptmpVal)-1)*0.5);
		}
		else if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_SIMCOM_8200EA
			|| module_type == MODULE_HUAWEI_ME909 || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_HUAWEI_MH5000_32)
		{
			int8_t *ptmpVal = nvram_safe_get("rsrq");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%s dB", ptmpVal);
		}
		else if(nvram_match("modulename","N510M"))
		{
			int8_t *ptmpVal = nvram_safe_get("rsrq");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out, "%.1f dB", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iRsrq = atoi(nvram_default_get("rsrq", "255"));
			if(module_type == MODULE_QUECT_RM500U)
			{
				if((iRsrq>=-43) && (iRsrq<=20))
					sprintf(out, "%d dB", iRsrq);
			}
			else if(module_type == MODULE_HUAWEI_MH5000_32)
			{
				if((iRsrq>=0) && (iRsrq<=34))
					sprintf(out, "%.1f dB", -19.5+((float)iRsrq-1)*0.5);
			}			
			else if((iRsrq>=0) && (iRsrq<=34)){
				sprintf(out, "%.1f dB", -20+((float)iRsrq)/2);
			}
		}
	}
	else if(!strcmp(param, "rsrp")&&(
		module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA || 
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_NWY_720  || 
		nvram_match("modulename","N510M") || 
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("wan_proto", "4gdhcp")||
		nvram_match("wan_proto", "4gdhcp1")))
	{
		if(module_type == MODULE_NWY_720)
		{
			int8_t *ptmpVal = nvram_safe_get("rsrp");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f dBm", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			int8_t *ptmpVal = nvram_safe_get("rsrp");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%d dBm", atoi(ptmpVal) - 141);
		}
		else if(module_type == MODULE_QUECT_RM500Q 
			|| module_type == MODULE_HUAWEI_ME909 
			|| module_type == MODULE_SIMCOM_8200EA 
			|| module_type == MODULE_HUAWEI_MH5000 
			|| module_type == MODULE_QUECT_RM500U 
			|| module_type == MODULE_HUAWEI_MH5000_32)
		{
			int8_t *ptmpVal = nvram_safe_get("rsrp");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%s dBm", ptmpVal);
		}
		else if(nvram_match("modulename","N510M"))
		{
			int8_t *ptmpVal = nvram_safe_get("rsrp");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out, "%.1f dBm", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iRsrp = atoi(nvram_default_get("rsrp", "255"));
			if((iRsrp>=0) && (iRsrp<=126))
			{
				sprintf(out, "%d dBm", -141+iRsrp);
			}
		}
	}
	else if(!strcmp(param, "rssi")&&(
		module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_LONGSUNG_LM9165  || 
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("wan_proto", "4gdhcp")||
		nvram_match("wan_proto", "4gdhcp1")))
	{
		if(module_type == MODULE_QUECT_RM500Q 
			|| module_type == MODULE_QUECT_RM500U
			|| module_type == MODULE_SIMCOM_8200EA )
		{
			int8_t *ptmpVal = nvram_safe_get("rssi");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%s dBm", ptmpVal);
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			int8_t *ptmpVal = nvram_safe_get("rssi");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%d dBm", atoi(ptmpVal) - 141 );
		}
		else
		{
			int iRssi = atoi(nvram_default_get("rssi", "255"));
			if(!strcmp(nvram_safe_get("modulename"),"FM150") || 
				!strcmp(nvram_safe_get("modulename"),"FM650"))
			{
				if((iRssi>=0) && (iRssi<=126))
				{
					if(strstr(nvram_safe_get("network"),"CDMA") || strstr(nvram_safe_get("network"),"cdma"))
					{
						sprintf(out, "%d", -121+iRssi);
					}
					else
					{
						sprintf(out, "%d", -141+iRssi);//LTE
					}
				}
			}
			else if((iRssi>=0) && (iRssi<=96))
			{
				sprintf(out, "%d dBm", -121+iRssi);
			}
		}
	}
	else if(!strcmp(param, "5grssi")&&(
		module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		nvram_match("modulename","SIM8200") ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("wan_proto", "4gdhcp")||
		nvram_match("wan_proto", "4gdhcp1")))
	{
		if(module_type == MODULE_QUECT_RM500Q 
			|| module_type == MODULE_QUECT_RM500U
			|| nvram_match("modulename","SIM8200"))
		{
			int8_t *ptmpVal = nvram_safe_get("5grssi");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%s dBm", ptmpVal);
		}
		else
		{
			int iRssi = atoi(nvram_default_get("5grssi", "255"));
			if(!strcmp(nvram_safe_get("modulename"),"FM150") || 
					!strcmp(nvram_safe_get("modulename"),"FM650"))
			{
				if((iRssi>=0) && (iRssi<=126))
				{
					if(strstr(nvram_safe_get("network"),"CDMA") || strstr(nvram_safe_get("network"),"cdma"))
					{
						sprintf(out, "%d", -121+iRssi);
					}
					else
					{
						sprintf(out, "%d", -141+iRssi);//LTE
					}
				}
			}
			else if((iRssi>=0) && (iRssi<=96))
			{
				sprintf(out, "%d dBm", -121+iRssi);
			}
		}
	}
	else if(!strcmp(param, "sinr")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_NWY_720 ||
		nvram_match("modulename","N510M") ||
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("wan_proto", "4gdhcp")||nvram_match("wan_proto", "4gdhcp1"))){

		if(module_type == MODULE_NWY_720)
		{
			char *ptmpVal = nvram_safe_get("sinr");

			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f dB", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668,rssnr
		{
			char *ptmpVal = nvram_safe_get("sinr");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f dB", (float)atoi(ptmpVal)/2 );
		}
		else if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_QUECT_RM500U)
		{
			char *ptmpVal = nvram_safe_get("sinr");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%d dB", atoi(ptmpVal) * 2 - 20);
		}
		else if(module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_ME909
			|| module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32)
		{
			char *ptmpVal = nvram_safe_get("sinr");

			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f dB", (float)atof(ptmpVal));
		}
		else if(nvram_match("modulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("sinr");
			if(strlen(ptmpVal)>0)
			{
				sprintf(out, "%.1f dB", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iSinr = atoi(nvram_default_get("sinr", "255"));
			if((iSinr>=0) && (iSinr<=251))
			{
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out, "%.1f dB", iSinr*0.5);
				else
					sprintf(out, "%.1f dB", -20+(iSinr-1)*0.2);
			}
		}
	}
	else if(!strcmp(param, "5grsrq")&&(
		module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		nvram_match("modulename","N510M") ||
		module_type == MODULE_LONGSUNG_U8300)&& 
		(nvram_match("wan_proto", "4gdhcp")||
		nvram_match("wan_proto", "4gdhcp1")))
	{
		if(module_type == MODULE_QUECT_RM500Q || 
			module_type == MODULE_HUAWEI_ME909|| 
			module_type == MODULE_SIMCOM_8200EA || 
			module_type == MODULE_HUAWEI_MH5000|| 
			module_type == MODULE_HUAWEI_MH5000_32)
		{
			int8_t *ptmpVal = nvram_safe_get("5grsrq");
			if(strlen(ptmpVal)>0)
				sprintf(out, "%s", ptmpVal);
		}
		else if(nvram_match("modulename","N510M"))
		{
			int8_t *ptmpVal = nvram_safe_get("5grsrq");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iRsrq = atoi(nvram_default_get("5grsrq", "255"));
			if(module_type == MODULE_QUECT_RM500U)
			{
				if((iRsrq>=-43) && (iRsrq<=20))
					sprintf(out, "%d", iRsrq);
			}
			else if(module_type == MODULE_HUAWEI_MH5000_32)
			{
				if((iRsrq>=0) && (iRsrq<=34))
					sprintf(out, "%.1f", ((float)iRsrq-1)*0.5 - 19.5 );
			}
			else if((iRsrq>=0) && (iRsrq<=254))
			{
				if(atoi(nvram_safe_get("3gmodule")) == MODULE_LONGSUNG_U8300)
				{
					sprintf(out, "%.1f", -43+(iRsrq-1)*0.5);
				}
				else
				{
					sprintf(out, "%.1f", -20+((float)iRsrq)/2);
				}
			}
		}
	}
	else if( (!strcmp(param, "5grsrp") || !strcmp(param, "5g_rsrp"))&&(
		module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		nvram_match("modulename","N510M") ||
		module_type == MODULE_LONGSUNG_U8300) && (
		nvram_match("wan_proto", "4gdhcp")||
		nvram_match("wan_proto", "4gdhcp1"))){
		if(module_type == MODULE_QUECT_RM500Q || 
			module_type == MODULE_HUAWEI_ME909|| 
			module_type == MODULE_QUECT_RM500U || 
			module_type == MODULE_HUAWEI_MH5000|| 
			module_type == MODULE_SIMCOM_8200EA || 
			module_type == MODULE_HUAWEI_MH5000_32)
		{
			int8_t *ptmpVal = nvram_safe_get("5g_rsrp");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out, "%s", ptmpVal);
			}
		}
		else if(nvram_match("modulename","N510M"))
		{
			int8_t *ptmpVal = nvram_safe_get("5g_rsrp");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iRsrp = atoi(nvram_default_get("5g_rsrp", "255"));
			if((iRsrp>=0) && (iRsrp<=126))
			{
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out, "%d", -157+iRsrp);
				else
					sprintf(out, "%d", -141+iRsrp);
			}
		}
	}
	else if(!strcmp(param, "5gsinr") 
	&& (module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		nvram_match("modulename","N510M") ||
		module_type == MODULE_LONGSUNG_U8300)
	&& (nvram_match("wan_proto", "4gdhcp") ||
		nvram_match("wan_proto", "4gdhcp1")))
	{
		if(module_type == MODULE_QUECT_RM500Q 
			|| module_type == MODULE_HUAWEI_ME909 
			|| module_type == MODULE_SIMCOM_8200EA 
			|| module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_HUAWEI_MH5000_32)
		{
			int8_t *ptmpVal = nvram_safe_get("5gsinr");
			if(strlen(ptmpVal)>0)
				sprintf(out, "%s", ptmpVal);
		}
		else if(nvram_match("modulename","N510M"))
		{
			int8_t *ptmpVal = nvram_safe_get("5gsinr");
			if(strlen(ptmpVal)>0)
			{
				 sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iSinr = atoi(nvram_default_get("5gsinr", "255"));
			if(module_type == MODULE_QUECT_RM500U)
			{
				if(iSinr==0 && nvram_match("network","LTE"))
					sprintf(out, "0");
				else if((iSinr>=-23) && (iSinr<=40))
					sprintf(out, "%d", iSinr);
			}
			else if((iSinr>=0) && (iSinr<=251))
			{
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out, "%.1f", -23+(iSinr-1)*0.5);
				else
					sprintf(out, "%.1f", -20+(iSinr-1)*0.2);
			}
		}
	}
#endif
#endif

#if defined(HAVE_FF85600000047A82)||defined(HAVE_FF78500000043BF6_DPU100)
	else if(!strcmp(param, "DigitalIn1"))
	{
#ifdef HAVE_MTK7621
		sprintf(out,  get_io_status("di0")?"Low":"High");
#else
		sprintf(out, get_gpio(DI0_GE1_TXEN_INPUT0)?"Low":"High");
#endif
    }
	else if(!strcmp(param, "DigitalIn2"))
	{
#ifdef HAVE_MTK7621
		sprintf(out,  get_io_status("di1")?"Low":"High");
#else
		sprintf(out, get_gpio(DI1_GE1_TXCLK_INPUT1)?"Low":"High");
#endif
    }
	else if(!strcmp(param, "DigitalOut"))
	{
#ifdef HAVE_MTK7621
		sprintf(out,  get_io_status("do0")?"High":"Low");
#else
  		sprintf(out, get_gpio(DO0_GE1_TXD1_OUTPUT0)?"High":"Low");
#endif
    }
	else if(!strcmp(param, "RelayOut"))
    {
#ifdef HAVE_MTK7621
		sprintf(out, nvram_match("io_out4_state", "1")?"ON":"OFF");
#else
   		sprintf(out, get_gpio(GE1_RXD0_OUTPUT0)?"ON":"OFF");
#endif
    }
	#endif
#ifdef HAVE_FF625610001202D2
	else if (!strcmp(param, "ext_wan_ipaddr") && nvram_match("wan_proto", "4gdhcp")) 
	{
		sprintf(out, nvram_safe_get("externalIP"));
	}
#endif
	return;
}


void nvram_bkup_status_get(uint8_t * param, uint8_t * out)
{
	char *bkup_wan_ipaddr, *bkup_wan_netmask, *bkup_wan_gateway;
	char *bkup_status1 = "", *bkup_status2 = "", *hidden1, *hidden2, *bkup_button1 = "";
	char *bkup_wan_proto = nvram_safe_get("bkup_wan_proto");
	int bkup_wan_link = 0;
#ifdef HAVE_DUALSIM
	bkup_wan_link = check_bkup_wan_link(0);
#endif
	int trans = 0;
	int module_type = atoi(nvram_safe_get("bkup3gmodule")); 
	if (!strcmp(bkup_wan_proto, "pppoe")
#ifdef HAVE_3G
	|| !strcmp(bkup_wan_proto, "3g")
	|| !strcmp(bkup_wan_proto, "3glink")
#endif	
	) {
		bkup_wan_ipaddr = bkup_wan_link ? nvram_safe_get("bkup_wan_ipaddr") : "0.0.0.0";
		bkup_wan_netmask = bkup_wan_link ? nvram_safe_get("bkup_wan_netmask") : "0.0.0.0";
		bkup_wan_gateway = bkup_wan_link ? nvram_safe_get("bkup_wan_gateway") : "0.0.0.0";
	} 
	else 
	{
		bkup_wan_ipaddr = nvram_safe_get("bkup_wan_ipaddr");
		bkup_wan_gateway = nvram_safe_get("bkup_wan_gateway");
		bkup_wan_netmask = nvram_safe_get("bkup_wan_netmask");
	}
	if ((!strcmp(param, "bkup_wan_3g_signal"))&&((!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "3glink"))
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
			|| !strcmp(bkup_wan_proto, "dhcp") || !strcmp(bkup_wan_proto, "dhcp1") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
	{
		if(module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32
			|| nvram_match("bkupmodulename","FM150")
			|| nvram_match("bkupmodulename","FM650")
			|| module_type == MODULE_QUECT_RM500Q
		    || module_type == MODULE_QUECT_RM500U
		    || module_type == MODULE_F03X
		    || module_type == MODULE_MG_SRM821
		    || module_type == MODULE_MG_SRM810
		    || module_type == MODULE_LIERDA_NE16U
		    || module_type == MODULE_TDTE_MT5710
		    || module_type == MODULE_SIMCOM_8200EA
		#if defined(HAVE_IPQ4019)
			|| nvram_match("bkupmodulename","N510M")
		#endif
		)
		{
			bkup_signal_dbm_string_lte(out);
		}
		else
			bkup_signal_dbm_string(out);
		//websWrite(wp, "-40 DBm");
	}
	else if ((!strcmp(param, "bkup_wan_3g_signal_str"))&&((!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "3glink"))
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
			|| !strcmp(bkup_wan_proto, "dhcp") || !strcmp(bkup_wan_proto, "dhcp1") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
	{
#ifdef HAVE_SINGAGPRE_POWER
		unsigned int dbm_cen = 0;
		switch(atoi(nvram_safe_get("bkup3gmodule")))
		{
			case MODULE_ZTE_MC8630:
			case MODULE_ZTE_MC8630C:
			case MODULE_ZTE_MC8630L:
			case MODULE_HUAWEI_EM660:
			case MODULE_ANYDATA_DTL818:
			{
				dbm_cen = 250 - 2 * bkup_dbm;
			}
			break;
			default:
				dbm_cen = 100 - 50 * ( bkup_dbm - 51 ) / 31;
			break;
		}

		if(dbm>0)
			sprintf(out,  "-%d",bkup_dbm);
		else
			sprintf(out,  "%d",bkup_dbm);
#else
#if defined(HAVE_IPQ4019)
			if(bkup_dbm>0)
			{
				if(bkup_dbm==255)
				{
					sprintf(out,  "N-NONE");
				}
				else
				{
					sprintf(out,  "-%d", bkup_dbm);
				}
			}
			else
			{
				sprintf(out,  "%d", bkup_dbm);
			}
#else
			if(bkup_dbm>0)
				sprintf(out,  "-%d", bkup_dbm);
			else
				sprintf(out,  "%d", bkup_dbm);			
#endif
#endif
	}
	else if((!strcmp(param, "bkup_wan_3g_net"))&&((!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "3glink"))
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
			|| !strcmp(bkup_wan_proto, "dhcp") || !strcmp(bkup_wan_proto, "dhcp1") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
	{
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
		if(strlen(nvram_safe_get("bkup_network")))
			sprintf(out, "%s",nvram_safe_get("bkup_network"));
#else
		if(strlen(nvram_safe_get("bkup_network")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_network"));
#endif
		else
			sprintf(out, "%s","N-NONE");
	}
	else if((!strcmp(param, "bkup_imei"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("bkup_imei")) && module_type != MODULE_UNKNOWN)
			sprintf(out,  "%s", (char *)nvram_safe_get("bkup_imei"));
		else
			sprintf(out, "%s","UNKNOWN");
	}
	else if((!strcmp(param, "iccid"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("bkup_iccid")) && module_type != MODULE_UNKNOWN)
			sprintf(out,  "%s", (char *)nvram_safe_get("bkup_iccid"));
		else
			sprintf(out, "%s","UNKNOWN");
	}
#if defined(HAVE_3GADVANCED)||defined(HAVE_MEXICO_ONLINE_SERVICE)||defined(HAVE_WICO)||defined(HAVE_JEAPtyLtd)||defined(HAVE_FF79200000039975_Indonesia)|| \
	defined(HAVE_FF62535000286645)||defined(HAVE_OPER)||defined(HAVE_FF9320200420GJKR)
	else if((!strcmp(param, "bkup_wan_3g_Provider"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")))
	{
		if(strlen(nvram_safe_get("bkup_networkprovider")) && module_type != MODULE_UNKNOWN)
			#if defined(HAVE_JEAPtyLtd)||defined(HAVE_FF62535000286645)||defined(HAVE_FF9320200420GJKR)
			sprintf(out, "%s",nvram_safe_get("bkup_networkprovider"));
			#else
			get_provider_info(wp, (char *)nvram_safe_get("bkup_networkprovider"));
			#endif
		else
			sprintf(out, "%s","UNKNOWN");
	}
	else if((!strcmp(param, "bkup_wan_3g_band"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")))
	{
		if(strlen(nvram_safe_get("bandstr")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bandstr"));
		else
			sprintf(out, "%s","UNKNOWN");
	}
#elif defined(HAVE_WICO)
	else if(!strcmp(param, "bkup_networkprovider"))
	{
		if(strlen(nvram_safe_get("bkup_networkprovider")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_networkprovider"));
		else
			sprintf(out, "%s","");
	}
#endif
#ifdef HAVE_DNN_FM150
	else if(!strcmp(param, "bkup_wan_ipaddr2") && (!strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")))
	{
		if(access("/tmp/.bkupwanuptime", R_OK) == 0)
		{
			sprintf(out,  "%s", (char *)nvram_safe_get("bkup_wan_ipaddr2"));
		}
		else
		{
			sprintf(out,  "%s", "0.0.0.0");
		}
	}
	else if(!strcmp(param, "bkup_wan_netmask2") && (!strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")))
	{
		if(access("/tmp/.bkupwanuptime", R_OK) == 0){
			sprintf(out,  "%s", (char *)nvram_safe_get("bkup_wan_netmask2"));
		}else{
			sprintf(out,  "%s", "0.0.0.0");
		}
	}
	else if(!strcmp(param, "bkup_wan_gateway2") && (!strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")))
	{
		if(access("/tmp/.bkupwanuptime", R_OK) == 0){
			sprintf(out,  "%s", (char *)nvram_safe_get("bkup_wan_gateway2"));
		}else{
			sprintf(out,  "%s", "0.0.0.0");
		}
	}
	#endif
#if defined(HAVE_JEAPtyLtd)||defined(HAVE_FF62535000286645)||defined(HAVE_FF79100000097691)
		else if((!strcmp(param, "bkup_wan_simStatus"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
			|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
		{
			sprintf(out,  "%s", nvram_match("bkup_sim_card", "simok")?"Ok":"not inserted");
		}
		else if((!strcmp(param, "bkup_wan_netStatus"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
			|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
		{
			char szNetwork[64]="", szStatName[64]="";
			strcpy(szNetwork, nvram_safe_get("bkup_network"));
			if(strstr(szNetwork, "5G") || strstr(szNetwork, "NR"))
				strcpy(szStatName, "bkup_cregStat_5G");
			else
				strcpy(szStatName, "bkup_cregStat");
			if(nvram_match(szStatName, "0") || nvram_match(szStatName, "2"))
			{
				sprintf(out, "%s","not registered");
			}
			else if(nvram_match(szStatName, "1"))
			{
				sprintf(out, "%s","registered, home network");
			}
			else if(nvram_match(szStatName, "3"))
			{
				sprintf(out, "%s","registration denied");
			}
			else if(nvram_match(szStatName, "5"))
			{
				sprintf(out, "%s","registered, roaming");
			}
			else
			{
				sprintf(out, "%s","not registered");
			}
		}
		else if((!strcmp(param, "bkup_wan_apn"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
			|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
		{
			sprintf(out,  "%s", nvram_safe_get("bkup_wan_apn"));
		}
		else if((!strcmp(param, "bkup_wan_3gmodule"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
			|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
		{
			sprintf(out, "%s", nvram_safe_get("bkup_wan_model"));
		}
#endif
#if defined(HAVE_ELEKTRO)||defined(HAVE_OneCommerce)
	else if((!strcmp(param, "bkup_cellid"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
	))
	{
		if(strlen(nvram_safe_get("bkup_cellid")) && module_type != MODULE_UNKNOWN){
#ifdef HAVE_OneCommerce
			char szCellID[12]={0};
			strcpy(szCellID, (char *)nvram_safe_get("bkup_cellid"));
			if(strlen(szCellID)>2){
				char szBuf1[4]={0}, szBuf2[8]={0}, szCellID1[4]={0}, szCellID2[8]={0};
				strncpy(szBuf1, szCellID+strlen(szCellID)-2, 2);
				strncpy(szBuf2, szCellID, strlen(szCellID)-2);
				hexToDec(szBuf1);

				sprintf(out,  "%07u-%03u", hexToDec(szBuf2), hexToDec(szBuf1));
			}
			else
				sprintf(out,  "%s", "");
#else
			sprintf(out,  "%s", (char *)nvram_safe_get("bkup_cellid"));
#endif
		}
		else
			sprintf(out, "%s","UNKNOWN");
	}
#endif
#if defined(HAVE_NORBULK)||defined(HAVE_NEXTSYS)||defined(HAVE_FEIXIN_L2TP_NEW)
	else if((!strcmp(param, "bkup_wan_3g_imsi"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")))
	{
		if(strlen(nvram_safe_get("bkup_imsi")) && module_type != MODULE_UNKNOWN)
			sprintf(out,  "%s", (char *)nvram_safe_get("bkup_imsi"));
		else
			sprintf(out, "%s","UNKNOWN,PLS WAIT... ...");
	}
#endif

	else if(!strcmp(param, "bkup_Pacific_arfcn"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_arfcn")) && module_type != MODULE_UNKNOWN){
			sprintf(out, "%s",nvram_safe_get("bkup_Pacific_arfcn"));
		}
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_MonscTAC"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_MonscTAC")) && module_type != MODULE_UNKNOWN){
			sprintf(out, "%s",nvram_safe_get("bkup_Pacific_MonscTAC"));
		}else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_MonscPCI"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_MonscPCI")) && module_type != MODULE_UNKNOWN){
			sprintf(out, "%s",nvram_safe_get("bkup_Pacific_MonscPCI"));
		}
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_cell_id"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_cell_id")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_Pacific_cell_id"));
		else
			sprintf(out, "%s","");
	}
#if defined(HAVE_Pacific_Online)||defined(HAVE_BeiJingHuaTai)||defined(HAVE_FF9920200616IXVV)
	else if(!strcmp(param, "bkup_Pacific_gps_coordinates"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_gps_coordinates")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_Pacific_gps_coordinates"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_rsrp")||!strcmp(param, "bkup_rsrp"))
	{
		if(module_type != MODULE_UNKNOWN)
		{
			char szBuf[32]={0};
			if(atoi(nvram_safe_get("bkup3gmodule")) == MODULE_SIMCOM_7100)
			{
				sprintf(szBuf, "%d", atoi(nvram_safe_get("bkup_rsrp"))/10);
			}
			else
			{
				sprintf(szBuf, "%s", nvram_safe_get("bkup_rsrp"));
			}
			sprintf(out, "%s", szBuf);
		}
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_rsrq")||!strcmp(param, "bkup_rsrq"))
	{
		if(module_type != MODULE_UNKNOWN)
		{
			char szBuf[32]={0};
			if(atoi(nvram_safe_get("bkup3gmodule")) == MODULE_SIMCOM_7100)
			{
				sprintf(szBuf, "%s", nvram_safe_get("bkup_rsrq"));
			}
			else
			{
				int i = atoi(nvram_safe_get("bkup_Pacific_rsrq"));
				Rsrq_dbm2Buf(i, szBuf);
			}
			sprintf(out, "%s",szBuf);
		}
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_sinr")||!strcmp(param, "bkup_sinr"))
	{
		if(module_type != MODULE_UNKNOWN)
		{
			char szBuf[32]={0};
			if(atoi(nvram_safe_get("bkup3gmodule")) == MODULE_SIMCOM_7100)
				sprintf(szBuf, "%s", nvram_safe_get("bkup_sinr"));
			else
			{
				int i = atoi(nvram_safe_get("bkup_Pacific_sinr"));
				Sinr_dbm2Buf(i, szBuf);
			}
			sprintf(out, "%s", szBuf);
		}
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_ecio"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_ecio")) && module_type != MODULE_UNKNOWN)
		{
			char szBuf[32]={0};
			int i = atoi(nvram_safe_get("bkup_Pacific_ecio"));
			Ecio_dbm2Buf(i, szBuf);
			sprintf(out, "%s", szBuf);
		}
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_tx_power"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_tx_power")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_Pacific_tx_power"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_lac"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_lac")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_Pacific_lac"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacifif_MONSC"))
	{
		if(strlen(nvram_safe_get("bkup_Pacifif_MONSC")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_Pacifif_MONSC"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacifif_MONNC"))
	{
		if(strlen(nvram_safe_get("bkup_Pacifif_MONNC")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_Pacifif_MONNC"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_rssi"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_rssi")) && module_type != MODULE_UNKNOWN)
		{
			char szBuf[32]={0};
			int i = atoi(nvram_safe_get("bkup_Pacific_rssi"));
			Rssi_Rsrp_dbm2Buf(i, szBuf);
			sprintf(out, "%s", szBuf);
		}
		else
			sprintf(out, "%s", "");
	}
	else if(!strcmp(param, "bkup_Pacific_tac"))
	{
		if(strlen(nvram_safe_get("bkup_imei")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_imei"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_mnc"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_mnc")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_Pacific_mnc"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_mcc"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_mcc")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_Pacific_mcc"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_iccid"))
	{
		if(strlen(nvram_safe_get("bkup_iccid")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_iccid"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_operator_name"))
	{
		if(strlen(nvram_safe_get("bkup_networkprovider")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_networkprovider"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_CGMM"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_CGMM")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_Pacific_CGMM"));
		else
			sprintf(out, "%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_imsi"))
	{
		if(strlen(nvram_safe_get("bkup_imsi")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_imsi"));
		else
			sprintf(out, "%s","");
	}
#endif
#if defined(HAVE_IPQ4019)
	else if (!strcmp(param, "bkup_wan_5g_signal")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_ZTE_ZM9000 || 
		module_type == MODULE_LONGSUNG_U8300 || 
		nvram_match("modulename","F03X") || 
		module_type == MODULE_HUAWEI_MH5000_32 ||
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q||
		module_type == MODULE_QUECT_RM500U||
		nvram_match("modulename","N510M") ||
		module_type == MODULE_FORGE_SLM630)
		&& (!strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")))
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "================\n");
		signal_dbm_string_5G_dbm(out, 1);
	}
	else if(!strcmp(param, "bkup_wan_3g_5grsrp")&&(module_type == MODULE_HUAWEI_ME909 ||
		module_type == MODULE_HUAWEI_MH5000|| module_type == MODULE_ZTE_ZM9000 || 
		module_type == MODULE_LONGSUNG_U8300 || 
		nvram_match("modulename","F03X") || 
		module_type == MODULE_HUAWEI_MH5000_32 ||
		module_type == MODULE_QUECT_RM500Q ||
		nvram_match("modulename","N510M") ||
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500U)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1")))
	{
		char *pNetwork = nvram_safe_get("bkup_network");
		if(nvram_match("modulename","RM500Q") || nvram_match("modulename","F03X") 
			|| module_type == MODULE_ZTE_ZM9000 || module_type == MODULE_SIMCOM_8200EA 
			|| nvram_match("modulename","RM500U") || nvram_match("modulename","N510M") )
		{
			int i = atoi(nvram_default_get("bkup_5g_rsrp","-145"));
			if(nvram_match("modulename","N510M"))
				i = i/10;
				sprintf(out, "%d", i);
		}
		else
		{
			int iRsrp = atoi(nvram_default_get("bkup_5g_rsrp", "255"));
			
			if((iRsrp>=0) && (iRsrp<=126)){
				if(module_type == MODULE_LONGSUNG_U8300 || nvram_match("modulename","FM650") )
					sprintf(out, "%d", -157+iRsrp);
				else
					sprintf(out, "%d", -141+iRsrp);
			}else
				sprintf(out, "N-NONE");
		}
	}
#endif
#ifdef HAVE_HUAWEI_AUTH
	else if(!strcmp(param, "bkup_imei"))
	{
		if( (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s", nvram_safe_get("bkup_imei"));
	}
	else if(!strcmp(param, "bkup_imsi"))
	{
		if( (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s", nvram_safe_get("bkup_imsi"));
	}
	else if(!strcmp(param, "bkup_rsrq")&&(module_type == MODULE_HUAWEI_ME909 || 
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_NWY_720 ||
		nvram_match("modulename","N510M") ||
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(module_type == MODULE_NWY_720)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrq");

			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrq");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f", -19.5+((float)atoi(ptmpVal)-1)*0.5);
		}
		else  if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			|| module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_HUAWEI_MH5000_32)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrq");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%s", ptmpVal);
		}
		else if(nvram_match("modulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrq");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iRsrq = atoi(nvram_default_get("bkup_rsrq", "255"));
			if(module_type == MODULE_QUECT_RM500U)
			{
				if((iRsrq>=-43) && (iRsrq<=20))
					sprintf(out, "%d", iRsrq);
			}
			else if(module_type == MODULE_HUAWEI_MH5000_32)
			{
				if((iRsrq>=0) && (iRsrq<=34))
					sprintf(out, "%.1f", -19.5+((float)iRsrq-1)*0.5);
			}			
			else if((iRsrq>=0) && (iRsrq<=34)){
				sprintf(out, "%.1f", -20+((float)iRsrq)/2);
			}
		}
	}
	else if(!strcmp(param, "bkup_rsrp")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		nvram_match("modulename","N510M") ||
		module_type == MODULE_NWY_720 ||
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(module_type == MODULE_NWY_720)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");

			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%d", atoi(ptmpVal) - 141 );
		}
		else if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			|| nvram_match("modulename","SIM8200") || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_QUECT_RM500U || module_type == MODULE_HUAWEI_MH5000_32)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");

			if( strlen(ptmpVal)>0 )
				sprintf(out, "%s", ptmpVal);
		}
		else if(nvram_match("modulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iRsrp = atoi(nvram_default_get("bkup_rsrp", "255"));
			
			if((iRsrp>=0) && (iRsrp<=126))
			{
					sprintf(out, "%d", -141+iRsrp);
			}
		}
	}
	else if(!strcmp(param, "bkup_rssi")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(module_type == MODULE_QUECT_RM500Q 
			|| module_type == MODULE_QUECT_RM500U
			|| module_type == MODULE_SIMCOM_8200EA )
		{
			char *ptmpVal = nvram_safe_get("bkup_rssi");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%s", ptmpVal);
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			char *ptmpVal = nvram_safe_get("bkup_rssi");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%d", atoi(ptmpVal) - 141 );
		}
		else
		{
			int iRssi = atoi(nvram_default_get("bkup_rssi", "255"));

			if(!strcmp(nvram_safe_get("modulename"),"FM150") || 
					!strcmp(nvram_safe_get("modulename"),"FM650"))
			{
				if((iRssi>=0) && (iRssi<=126))
				{
					if(strstr(nvram_safe_get("bkup_network"),"CDMA") || strstr(nvram_safe_get("bkup_network"),"cdma"))
						sprintf(out, "%d", -121+iRssi);
					else
						sprintf(out, "%d", -141+iRssi);//LTE
				}
			}
			else if((iRssi>=0) && (iRssi<=96))
			{
				sprintf(out, "%d", -121+iRssi);
			}
		}
	}
	else if(!strcmp(param, "bkup_5grssi")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		nvram_match("modulename","SIM8200") ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(atoi(nvram_safe_get("bkup3gmodule")) == MODULE_QUECT_RM500Q 
			|| atoi(nvram_safe_get("bkup3gmodule")) == MODULE_QUECT_RM500U
			|| nvram_match("modulename","SIM8200") )
		{
			char *ptmpVal = nvram_safe_get("bkup_5grssi");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%s", ptmpVal);
		}
		else
		{
			int iRssi = atoi(nvram_default_get("bkup_5grssi", "255"));

			if(!strcmp(nvram_safe_get("modulename"),"FM150") || 
					!strcmp(nvram_safe_get("modulename"),"FM650"))
			{
				if((iRssi>=0) && (iRssi<=126))
				{
					if(strstr(nvram_safe_get("bkup_network"),"CDMA") || strstr(nvram_safe_get("bkup_network"),"cdma"))
						sprintf(out, "%d", -121+iRssi);
					else
						sprintf(out, "%d", -141+iRssi);//LTE
						// -157 NR
				}
			}
			else if((iRssi>=0) && (iRssi<=96))
			{
				sprintf(out, "%d", -121+iRssi);
			}
		}
	}
	else if(!strcmp(param, "bkup_sinr")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_NWY_720 ||
		nvram_match("modulename","N510M") ||
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(module_type == MODULE_NWY_720)
		{
			char *ptmpVal = nvram_safe_get("bkup_sinr");

			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)
		{
			char *ptmpVal = nvram_safe_get("bkup_sinr");

			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f", (float)atoi(ptmpVal)/2);
		}
		else if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_QUECT_RM500U)
		{
			char *ptmpVal = nvram_safe_get("bkup_sinr");
			if( strlen(ptmpVal)>0 )
				sprintf(out, "%d", atoi(ptmpVal) * 2 - 20);
		}
		else if(module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_ME909 
			|| module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32)
		{
			char *ptmpVal = nvram_safe_get("bkup_sinr");

			if( strlen(ptmpVal)>0 )
				sprintf(out, "%.1f", (float)atof(ptmpVal));
		}
		else if(nvram_match("modulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_sinr");
			if(strlen(ptmpVal)>0)
			{
				//if(atoi(ptmpVal)<0)
					sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iSinr = atoi(nvram_default_get("bkup_sinr", "255"));
			if((iSinr>=0) && (iSinr<=251))
			{
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out, "%.1f", iSinr*0.5);
				else
					sprintf(out, "%.1f", -20+(iSinr-1)*0.2);
			}
		}
	}
	else if(!strcmp(param, "bkup_5grsrq")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		nvram_match("modulename","N510M") ||
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){
		if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_SIMCOM_8200EA)
		{
			char *ptmpVal = nvram_safe_get("bkup_5grsrq");
			if(strlen(ptmpVal)>0)
				sprintf(out, "%s", ptmpVal);
		}
		else if(nvram_match("modulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_5grsrq");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else if(module_type == MODULE_HUAWEI_ME909 || module_type == MODULE_HUAWEI_MH5000 
			|| module_type == MODULE_HUAWEI_MH5000_32)
		{
			char *ptmpVal = nvram_safe_get("bkup_5grsrq");
			if(strlen(ptmpVal)>0)
				sprintf(out, "%.1f", (float)(atof(ptmpVal)));
		}
		else
		{
			int iRsrq = atoi(nvram_default_get("bkup_5grsrq", "255"));

			if(module_type == MODULE_QUECT_RM500U)
			{
				if((iRsrq>=-43) && (iRsrq<=20))
					sprintf(out, "%d", iRsrq);
			}
			else if(module_type == MODULE_HUAWEI_MH5000_32)
			{
				if((iRsrq>=0) && (iRsrq<=34))
					sprintf(out, "%.1f", ((float)iRsrq-1)*0.5 - 19.5 );
			}
			else if((iRsrq>=0) && (iRsrq<=254))
			{
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out, "%.1f", -43+(iRsrq-1)*0.5);
				else
					sprintf(out, "%.1f", -20+((float)iRsrq)/2);
			}
		}
	}
	else if( (!strcmp(param, "bkup_5grsrp") || !strcmp(param, "bkup_5g_rsrp"))&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		nvram_match("modulename","N510M") ||
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){
		if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			|| module_type == MODULE_QUECT_RM500U || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000_32)
		{
			char *ptmpVal = nvram_safe_get("bkup_5g_rsrp");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out, "%s", ptmpVal);
			}
		}
		else if(nvram_match("modulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_5g_rsrp");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iRsrp = atoi(nvram_default_get("bkup_5g_rsrp", "255"));
			
			if((iRsrp>=0) && (iRsrp<=126))
			{
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out, "%d", -157+iRsrp);
				else
					sprintf(out, "%d", -141+iRsrp);
			}
		}
	}
	else if(!strcmp(param, "bkup_5gsinr")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		nvram_match("modulename","N510M") ||
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){
		if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			|| module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_HUAWEI_MH5000_32)
		{
			char *ptmpVal = nvram_safe_get("bkup_5gsinr");
			if(strlen(ptmpVal)>0)
				sprintf(out, "%s", ptmpVal);
		}
		else if(nvram_match("modulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_5gsinr");
			if(strlen(ptmpVal)>0)
			{
				sprintf(out, "%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iSinr = atoi(nvram_default_get("bkup_5gsinr", "255"));

			if(module_type == MODULE_QUECT_RM500U)
			{
				if(iSinr==0 && nvram_match("network","LTE"))
					sprintf(out, "0");
				else if((iSinr>=-23) && (iSinr<=40))
					sprintf(out, "%d", iSinr);
			}
			else if((iSinr>=0) && (iSinr<=251))
			{
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out, "%.1f", -23+(iSinr-1)*0.5);
				else
					sprintf(out, "%.1f", -20+(iSinr-1)*0.2);
			}
		}
	}
	else if(!strcmp(param, "bkup_band"))
	{
		if(strlen(nvram_safe_get("bkup_band")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s",nvram_safe_get("bkup_band"));
		else
			sprintf(out, "%s","");
	}
#endif
	return;
}



#ifdef HAVE_FF625310015053EB
void update_vnstat_flow(uint8_t *interface)
{
	uint8_t cmd[128] = "";
	uint8_t msg[2048] = "";
	sprintf(cmd, "vnstat -d -i %s | sed -n 6p | awk '{ printf $8 }'", interface);
	my_system(cmd, msg);
	if(strlen(msg) > 0)
	{
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,   "msg = [%s]\n", msg);
		uint8_t vnstat_dayflow_i[32] = "";
		uint8_t vnstat_onceflow_i[32] = "";
		sprintf(vnstat_dayflow_i, "vnstat_dayflow_%s", interface);
		sprintf(vnstat_onceflow_i, "vnstat_onceflow_%s", interface);
		double vnstat_dayflow_v = atof(nvram_safe_get(vnstat_dayflow_i));
		double vnstat_onceflow_v = atof(nvram_safe_get(vnstat_onceflow_i));
		double vnstat_onceflow = atof(msg);
		if(vnstat_onceflow > 0 )
		{
			vnstat_onceflow -= vnstat_dayflow_v;
			vnstat_onceflow_v += vnstat_onceflow;
		}
		vnstat_dayflow_v += vnstat_onceflow;
		memset(msg, 0, sizeof(msg));
		sprintf(msg, "%.6lf", vnstat_dayflow_v);
		nvram_set(vnstat_dayflow_i, msg);
		memset(msg, 0, sizeof(msg));
		sprintf(msg, "%.6lf", vnstat_onceflow_v);
		nvram_set(vnstat_onceflow_i, msg);
	}
	memset(msg, 0, sizeof(msg));
	sprintf(cmd, "vnstat -m -i %s | sed -n 6p | awk '{ printf $8 }'", interface);
	my_system(cmd, msg);
	if(strlen(msg) > 0)
	{
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,   "msg = [%s]\n", msg);
		uint8_t vnstat_monflow_i[32] = "";
		sprintf(vnstat_monflow_i, "vnstat_monflow_%s", interface);
		double vnstat_monflow_v = atof(nvram_safe_get(vnstat_monflow_i));
		double vnstat_onceflow = atof(msg);
		if(vnstat_onceflow > 0 )
		{
			vnstat_onceflow -= vnstat_monflow_v;
		}
		vnstat_monflow_v += vnstat_onceflow;
		memset(msg, 0, sizeof(msg));
		sprintf(msg, "%.6lf", vnstat_monflow_v);
		nvram_set(vnstat_monflow_i, msg);
	}
}
#ifndef HAVE_FF6020200316HURR
void *Public_Get_Flow_From_Interface()
{
	time_t last_vnstat_time;
	time_t last_commit_time;
	system("mkdir /var/lib/vnstat; chmod 777 -R /var/lib/vnstat");
    while(1)
	{
        time_t timenow;
		time(&timenow);
		if(timenow-last_vnstat_time >= 10) 
		{
			last_vnstat_time = timenow;
			uint8_t res[1024] = "";
			if(!file_exists("/var/lib/vnstat/br0"))
			{
				DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,   "Error: Unable to read database \"/var/lib/vnstat/br0\": No such file or directory\n");
				system("vnstat --create -i br0");
			}
			else
			{
				system("vnstat -u -i br0");
				update_vnstat_flow("br0");
			}
			memset(res, 0, sizeof(res));
			my_system("ifconfig ath0", res);
			if(strlen(res) > 0)
			{
				if(!file_exists("/var/lib/vnstat/ath0"))
				{
					DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,   "Error: Unable to read database \"/var/lib/vnstat/ath0\": No such file or directory\n");
					system("vnstat --create -i ath0");
				}
				else
				{
					system("vnstat -u -i ath0");
					update_vnstat_flow("ath0");
				}
			}
			memset(res, 0, sizeof(res));
			my_system("ifconfig ath1", res);
			if(strlen(res) > 0)
			{
				if(!file_exists("/var/lib/vnstat/ath1"))
				{
					DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,   "Error: Unable to read database \"/var/lib/vnstat/ath0\": No such file or directory\n");
					system("vnstat --create -i ath1");				
				}
				else
				{
					system("vnstat -u -i ath1");
					update_vnstat_flow("ath1");
				}
			}
			memset(res, 0, sizeof(res));
			my_system("ifconfig eth0", res);
			if(strlen(res) > 0)
			{
				if(!file_exists("/var/lib/vnstat/eth0"))
				{
					DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,   "Error: Unable to read database \"/var/lib/vnstat/eth0\": No such file or directory\n");
					system("vnstat --create -i eth0");
				}
				else
				{
					system("vnstat -u -i eth0");
					update_vnstat_flow("eth0");
				}
			}
			memset(res, 0, sizeof(res));
			my_system("ifconfig usb0", res);
			if(strlen(res) > 0)
			{
				if(!file_exists("/var/lib/vnstat/usb0"))
				{
					DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,   "Error: Unable to read database \"/var/lib/vnstat/usb0\": No such file or directory\n");
					system("vnstat --create -i usb0");
				}
				else
				{
					system("vnstat -u -i usb0");
					update_vnstat_flow("usb0");
				}
			}
			memset(res, 0, sizeof(res));
			my_system("ifconfig eth2", res);
			if(strlen(res) > 0)
			{
				if(!file_exists("/var/lib/vnstat/eth2"))
				{
					DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR,   "Error: Unable to read database \"/var/lib/vnstat/eth2\": No such file or directory\n");
					system("vnstat --create -i eth2");
				}
				else
				{
					system("vnstat -u -i eth2");
					update_vnstat_flow("eth2");
				}
			}
			//nvram_commit();
		}
		if(timenow-last_commit_time >= 24*3600) 
		{
			last_commit_time = timenow;
			nvram_commit();
		}
		usleep(200000);
    }
}
#endif
#endif

#ifdef HAVE_FF8920211022V0OX
int MQTT_FF_Data_Message_Send(ct_t *ct, cJSON * root)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	uint8_t connstat[48]="";
	sprintf(connstat, "connstat%d", ct->idx+1);
	
	if(0 == atoi(nvram_safe_get(connstat))) 
	{
		if(1 == p->datastore) 
		{
			uint8_t *msg = cJSON_PrintUnformatted(root);
			common_history_msg_store(ct, msg);
			free(msg);
		}
	}
	else 
	{
		uint8_t *msg = NULL;
		msg = cJSON_Print(root);
		ret = strlen(msg);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,  "==>len:%d, topic:%s\n", ret, p->pubtopic);
		PRINT_APP_TRACE(msg, ret);
		result = mosquitto_publish(p->mosq, NULL, p->pubtopic, ret, msg, 1, false);
		free(msg);
		usleep(MESSAGE_TRANS_DELAY);
	}
	return result;
}
void ifstat_get_Bps(uint8_t *ifname, uint8_t *UpLinkRate, uint8_t *DownLinkRate)
{
	uint8_t cmd[256] = "", result[256] = "";
	sprintf(cmd, "ifstat -niS %s > /tmp/root/.ifstat-%s&", ifname, ifname);
	system(cmd);
	sleep(2);
	system("killall ifstat");
	FILE *fp = NULL;
	char filename[128] = "";
	sprintf(filename, "/tmp/root/.ifstat-%s", ifname);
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
		sprintf(DownLinkRate, "%.2f", f1);
		sprintf(UpLinkRate, "%.2f", f2);
	}
	fclose(fp);
}

void FF8920211022V0OX_send_device_status(ct_t *ct)
{
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "===\n");
	int ret = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON * root =  cJSON_CreateObject();
	uint8_t seqTime[64] = "";
	common_get_timestamp(seqTime, 0x94);
	cJSON_AddStringToObject(root, "id", nvram_safe_get("SN"));
	cJSON_AddStringToObject(root, "date", seqTime);
	uint8_t *pNetwork;
	uint8_t dbm[32] = "";
	uint8_t wan_ip[64] = "";
	uint8_t imei[64] = "";
	uint8_t imsi[64] = "";
    if(nvram_match("dobkupwan" ,"1"))
    {
        pNetwork = nvram_safe_get("bkup_network");
    }
    else
    {
        pNetwork = nvram_safe_get("network");
    }
	if(nvram_match("dobkupwan", "1"))
	{
		if((strcasestr(pNetwork, "NR") || strcasestr(pNetwork, "SA")))
		{
			nvram_bkup_status_get("bkup_wan_5g_signal", dbm);
		}
		else
		{
			nvram_bkup_status_get("bkup_wan_3g_signal", dbm);
		}
		sprintf(wan_ip, nvram_safe_get("bkup_wan_ipaddr"));
		sprintf(imei, nvram_safe_get("bkup_imei"));
		sprintf(imsi, nvram_safe_get("bkup_imsi"));
	}
	else
	{
		if((strcasestr(pNetwork, "NR") || strcasestr(pNetwork, "SA")))
		{
			nvram_status_get("wan_5g_signal", dbm);
		}
		else
		{
			nvram_status_get("wan_3g_signal", dbm);
		}
		sprintf(wan_ip, nvram_safe_get("wan_ipaddr"));
		sprintf(imei, nvram_safe_get("imei"));
		sprintf(imsi, nvram_safe_get("imsi"));
	}
	uint8_t UpLinkRate[32] = "", DownLinkRate[32] = "";
	if(nvram_match("modulename","MH5000-32") || nvram_match("modulename","MH5000"))
    {
        ifstat_get_Bps("eth2", UpLinkRate, DownLinkRate);
    }
    else
    {
		ifstat_get_Bps("usb0", UpLinkRate, DownLinkRate);
    }
	if(strlen(UpLinkRate) <= 0)
	{
		sprintf(UpLinkRate, "0.0");
	}
	if(strlen(DownLinkRate) <= 0)
	{
		sprintf(DownLinkRate, "0.0");
	}
	cJSON_AddStringToObject(root, "UpstreamRate", UpLinkRate);
	cJSON_AddStringToObject(root, "DownlinkRate", DownLinkRate);
	cJSON_AddStringToObject(root, "SignalValue", dbm);
	cJSON_AddStringToObject(root, "WANIP", wan_ip);
	cJSON_AddStringToObject(root, "IMEI", imei);
	cJSON_AddStringToObject(root, "IMSI", imsi);
	MQTT_FF_Data_Message_Send(ct, root);
	cJSON_Delete(root);
}
#endif
