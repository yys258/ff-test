/*******************************************************************************
 * Copyright (c) 2014 IBM Corp.
 *
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Eclipse Public License v1.0
 * and Eclipse Distribution License v1.0 which accompany this distribution.
 *
 * The Eclipse Public License is available at
 *    http://www.eclipse.org/legal/epl-v10.html
 * and the Eclipse Distribution License is available at
 *   http://www.eclipse.org/org/documents/edl-v10.php.
 *
 * Contributors:
 *    Ian Craggs - initial API and implementation and/or initial documentation
 *    Sergio R. Caprile - clarifications and/or documentation extension
 *******************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include <signal.h>

#include <errno.h>
#include <time.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
	   
#include "MQTTPacket.h"
#include "transport.h"
#include "szylx_json.h"
#include "comm.h"

#include "modbus.h"
#include "misc.h"
#include "cJSON.h"


#include<time.h>
#include <unistd.h>
#include <stdlib.h>

#define thread_ret_type void*
typedef thread_ret_type (*thread_fun)(void*);
pthread_t thread_start( thread_fun fn, void* parameter );
static void* reboot_thread(void *arg);
static void* reset_factory_thread(void *arg);
extern struct list_head plc_list;
extern struct list_head plc_once_list;

#undef  log
#define log APP_TRACE
//#define mqtt_test 1
int mqtt_sock = -1;

//#define QOS_LEVEL 0
static int QOS_LEVEL;
#define USE_QOS_LEVEL1 1
/* This is in order to get an asynchronous signal to stop the sample,
as the code loops waiting for msgs on the subscribed topic.
Your actual code will depend on your hw and approach*/

#define EXE_NAME "/var/run/mqtt_onecyber.pid"
#define deviceModel "R10"
#define factory "cmiot"

int check_reply_queue_flag = 0;
int runSingleInstance();

void cfinish(int sig);
void stop_init(void);

void init_mqtt_conn_data(MQTTPacket_connectData *data);
int init_mqtt_sock(char *host,int port);
int mqtt_send_subscribe(int sock,char *topic);
int mqtt_connect(int sock,MQTTPacket_connectData *data);
int mqtt_send_publish(int sock,char* topic,char* payload,int len);

int toStop = 0;

#define MQTT_KEEP_ALIVE 60 //1min
int get_cmd_rslt( char*cmd, char *rslt, int len )
{
	if ( len > 2048 )
	{
		return(-1);
	}
	char buf[1024] = { 0 };

	FILE *fp = popen( cmd, "rb" );
	if ( fp )
	{
		while ( 1 )
		{
			if ( fscanf( fp, "%s", buf ) != EOF )

			{
				if ( strlen( buf ) >= 1 )
				{
					strcat( rslt, buf );
					strcat( rslt, " " );
				}
			}else {
				pclose( fp );
				return(1);
			}
		}
	}
	return(0);
}

void remove_blank( char *ch )
{
	char *c;
	while ( *ch != ' ' )
	{
		if ( *ch == '\0' )
		{
			return;
		}
		ch++;
	}

	c = ch + 1;
	while ( c == ' ' )
	{
		c++;
	}
	while ( *c != '\0' )
	{
		if ( *c != ' ' )
		{
			*ch	= *c;
			*c	= ' ';
			ch++;
		}
		c++;
	}
	*ch = '\0';
	return;
}

static void* reboot_thread(void *arg)
{
	(void)arg;
	
	sleep(3);

	system("reboot");

	return NULL;
}

pthread_t thread_start( thread_fun fn, void* parameter )
{
	pthread_t	thread = 0;
	pthread_attr_t	attr;

	pthread_attr_init( &attr );
	pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED );
	if ( pthread_create( &thread, &attr, fn, parameter ) != 0 )
		thread = 0;
	pthread_attr_destroy( &attr );

	return(thread);
}

void test()
{
	long l;
	struct timeval tv;
	gettimeofday(&tv,NULL);
	log("===============\nsecond:%lu\n",tv.tv_sec);  //Ãë    
	log("millisecond:%lu\n",tv.tv_sec*1000 + tv.tv_usec/1000);  //ºÁÃë    
	log("microsecond:%lu\n",tv.tv_sec*1000000 + tv.tv_usec);  //Î¢Ãë    
	sleep(3); // Îª·½±ã¹Û¿´£¬ÈÃ³ÌÐòË¯ÈýÃëºó¶Ô±È    
	log("3s later:\n");
	gettimeofday(&tv,NULL);    
	log("second:%lu\n",tv.tv_sec);  //Ãë    
	log("millisecond:%lu\n",tv.tv_sec*1000 + tv.tv_usec/1000);  //ºÁÃë    
	log("microsecond:%lu\n",tv.tv_sec*1000000 + tv.tv_usec);  //Î¢Ãë    

	l = tv.tv_sec*1000000 + tv.tv_usec;

	log("l:%lu\n",l);
	//return 0;

}

int get_ser_data_and_publish(char* topicStr,int sock,int *serfd,int *t_heatbeat, int t,int flag)
{
	struct timeval tv;
	tv.tv_sec = 1;
	tv.tv_usec = 0;

	int ret = 0;

	unsigned char ser_buf[1024]={0};
	
	fd_set rd;
	FD_ZERO(&rd);
	FD_SET(*serfd,&rd);
	
	int retval = select(*serfd + 1, &rd, NULL, NULL, &tv);
	
	if( retval < 0 )
	{
		log("*** select error\n");
		sleep(3);
		close(*serfd);
		*serfd = init_serial();
	}
	else
	{  
		if( retval && FD_ISSET(*serfd, &rd) )
		{
			int datalen = get_ser_data(*serfd, ser_buf,sizeof(ser_buf),50);

			if(datalen > 0)
			{
				if(flag)
				{
					log("<<==modbus recv len:%d",datalen);
					loghex("", ser_buf, datalen);
				}
				else		
					log("recv data :len:%d, %s, pub to topic:%s\n",datalen,ser_buf,topicStr);

				if(	!strcmp(ser_buf, "reboot") || !strcmp(ser_buf, "reboot\r") || !strcmp(ser_buf, "reboot\n") ||
					!strcmp(ser_buf, "reboot\r\n") || !strcmp(ser_buf, "reboot\n\r"))
				{
					log("===========> mqtt_unicom recv reboot cmd, reboot now!\n");
					write_ser_data(*serfd,"OK\r\n",strlen("OK\r\n"),500);
					usleep(10000);

					char tmpbuf[20] ={0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01};
					write_ser_data(*serfd,tmpbuf,20,500);
					
					usleep(500000);
				    system("reboot");
					while(1);
				}
				
				#if 1
				//log("topic=========:%s\n",topicStr);
				ret = mqtt_send_publish(sock,topicStr,ser_buf,datalen);

				if( ret < 0 )
				{
					nvram_set("mqtt_unicom_status","0");
					
					log("*** publish fail ret:%d================",ret);
					transport_close(sock);
					sleep(5);
					//goto restart;
					return -2;//socker error
				}
				else
				{
					*t_heatbeat = t;
				}
				#endif
			}
			else if(datalen < 0)
			{
				log("*** in main com error datalen < 0");
				sleep(3);
				close(*serfd);
				*serfd = init_serial();
			}
		}
	}

	return 0;
}

int get_ser_data_check_reboot(int *serfd)
{
	struct timeval tv;
	tv.tv_sec = 1;
	tv.tv_usec = 0;

	int ret = 0;

	unsigned char ser_buf[1024]={0};
	
	fd_set rd;
	FD_ZERO(&rd);
	FD_SET(*serfd,&rd);
	
	int retval = select(*serfd + 1, &rd, NULL, NULL, &tv);
	
	if( retval < 0 )
	{
		log("*** select error\n");
		sleep(3);
		close(*serfd);
		*serfd = init_serial();
	}
	else
	{  
		if( retval && FD_ISSET(*serfd, &rd) )
		{
			int datalen = get_ser_data(*serfd, ser_buf,sizeof(ser_buf),50);

			if(datalen > 0)
			{
						
				log("recv data :len:%d, %s\n",datalen,ser_buf);

				if(	!strcmp(ser_buf, "reboot") || !strcmp(ser_buf, "reboot\r") || !strcmp(ser_buf, "reboot\n") ||
					!strcmp(ser_buf, "reboot\r\n") || !strcmp(ser_buf, "reboot\n\r"))
				{
					log("***** mqtt_unicom recv reboot cmd, reboot now!\n");
					write_ser_data(*serfd,"OK\r\n",strlen("OK\r\n"),500);

					usleep(100000);
					
					char tmpbuf[20] ={0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01};
					write_ser_data(*serfd,tmpbuf,20,500);
					
					usleep(500000);
				    system("reboot");
					while(1);
				}
			}
			else if(datalen < 0)
			{
				log("*** in main com error datalen < 0");
				sleep(3);
				close(*serfd);
				*serfd = init_serial();
			}
		}
	}

	return 0;
}

int process_modbus(char* topic,int sock,int *serfd,int *t_heatbeat, int t)
{
	
	char wordlist[4096]={0};
	char mdbs_cmd[64]={0};
	char word[256]={0};
	char *next;

	int datalen = 0;

	int ret = 0;

	sprintf(mdbs_cmd, "mdbs_cmd");
	strcpy(wordlist, nvram_safe_get(mdbs_cmd));
	foreach(word, wordlist, next)
	{
		unsigned char devaddr[64]={0}, funcode[10]={0}, startaddr[10]={0};
		unsigned char rgstnum[20]={0}, status[2]={0};
		
		char *port = word;
		strcpy(devaddr, strsep(&port, ","));
		strcpy(funcode, strsep(&port, ","));
		strcpy(startaddr, strsep(&port, ","));
		strcpy(rgstnum, strsep(&port, ","));
		strcpy(status, strsep(&port, ","));

		if(status[0] == '1')
		{
			char szCmdBuf[512]={0};

			unsigned char addr = atoi(devaddr);
			unsigned char func = atoi(funcode);
			unsigned short start_addr =(unsigned short) atoi(startaddr);
			start_addr = htons(start_addr);
			unsigned short cnt =(unsigned short) atoi(rgstnum);
			cnt = htons(cnt);


			datalen = modbus_master_data_pack(addr, func, start_addr, cnt, szCmdBuf);

			loghex("-->modbus send", szCmdBuf, datalen);

			if(modbus_master_send(*serfd,szCmdBuf, datalen,500) < 0)
			{
				sleep(3);
				close(*serfd);
				*serfd = init_serial();
			}
			
			ret = get_ser_data_and_publish( topic,sock, serfd,t_heatbeat, t,1);
		}
	}

	return ret;
}


int publish_to_platform(int sock,int *t_heatbeat, char* topic, char* payload, int len, int t)
{
	int ret = mqtt_send_publish(sock, topic, payload,len);
	
	if( ret < 0 )
	{
		nvram_set("mqtt_onesyber_status","0");
		APP_TRACE("[%s][%s][%d]*** publish fail ret:%d ================\n",__FILE__,__FUNCTION__,__LINE__, ret);
		transport_close(sock);
		sleep(1);
		return -2;//socker error
	}
	else
	{
		*t_heatbeat = t;
	}

	return 0;
}


int publish_reg_info(int sock,int *t_heatbeat,char *top_prefix,int t)
{
	char topic[100]={0};

	char manufacturer[20]={0};
	char model[50]={0};
	char fw_version[50]={0};

	char buf[512]={0};
	int buflen=sizeof(buf);

	int ret = 0;
	
	get_reg_info(model,manufacturer,fw_version);
	
//	{token}/{imei}/device/{instance}
	sprintf(topic,"%s/device/%s/manufacturer",top_prefix,get_instance());
	ret = publish_to_platform(sock, t_heatbeat, topic, manufacturer, strlen(manufacturer),t);
	log("publish to topic: %s\npayload:\n%s\n",topic,manufacturer);

	if(ret<0)
	{
		log("*** publish manufacturer fail\n");
		return ret;
	}

#if USE_QOS_LEVEL1
	int i = 3;
	while(i--)
	{
		ret = MQTTPacket_read(buf, buflen, transport_getdata);
		//log("*** ret:%d\n",ret);
		if(ret==PUBACK)
			break;
	}

	if(ret != PUBACK)
	{
		log("*** ret != PUBACK\n");
		return -1;
	}
#endif

	//log("now sleep 10s --------------------------------");
	//sleep(5);
	usleep(300000);
	sprintf(topic,"%s/device/%s/model",top_prefix,get_instance());
	ret = publish_to_platform(sock, t_heatbeat, topic, model, strlen(model),t);
	log("publish to topic: %s\npayload:\n%s\n",topic,model);

	if(ret < 0)
	{
		log("*** publish model fail\n");
		return ret;
	}
#if USE_QOS_LEVEL1
	i = 3;
	while(i--)
	{
		ret = MQTTPacket_read(buf, buflen, transport_getdata);
		//log("*** ret:%d\n",ret);
		if(ret==PUBACK)
			break;
	}

	if(ret != PUBACK)
	{
		log("*** ret != PUBACK\n");
		return -1;
	}
#endif

	usleep(300000);
	sprintf(topic,"%s/device/%s/firmwareVersion",top_prefix,get_instance());
	ret = publish_to_platform(sock, t_heatbeat, topic, fw_version, strlen(fw_version),t);
	log("publish to topic: %s\npayload:\n%s\n",topic,fw_version);

	if(ret<0)
	{
		log("*** publish firmwareVersion fail\n");
		return ret;
	}

#if USE_QOS_LEVEL1
	i = 3;
	while(i--)
	{
		ret = MQTTPacket_read(buf, buflen, transport_getdata);
		if(ret==PUBACK)
			break;
	}

	if(ret != PUBACK)
	{
		log("*** ret != PUBACK\n");
		return -1;
	}
#endif

	return 0;
}


int publish_router_info(int sock,int *t_heatbeat,char *top_prefix,int t)
{
	char topic[100]={0};
	int ret = 0;

	char buf[512]={0};
	int buflen=sizeof(buf);
	
	//token/serialNumber/uplinkMsg/0/data
	sprintf(topic,"%s/uplinkMsg/%s/data",top_prefix,get_instance());

	char *p = get_router_info();

	log("publish to topic: %s\npayload:\n%s\n",topic,p);

	ret = publish_to_platform(sock, t_heatbeat, topic, p, strlen(p),t);

	free(p);

	if(ret<0)
	{
		log("*** publish router info fail\n");
		return ret;
	}

#if 0
	ret = MQTTPacket_read(buf, buflen, transport_getdata);

	log("*** ret:%d\n",ret);
#endif

	return 0;
}
int publish_onenet_info(int sock, void *ptr, int *t_heatbeat, char *topic, int t)
{
	int ret = 0;

	char buf[512]={0};
	int buflen=sizeof(buf);
	
	char *p = ptr;
	APP_TRACE("[%s][%s][%d]publish to topic: %s\npayload:\n%s\n\n",__FILE__,__FUNCTION__,__LINE__, topic, p);
	ret = publish_to_platform(sock, t_heatbeat, topic, p, strlen(p), t);
	free(p);
	return 0;
}

int g_param_change = 0;

void process_payload(char* topic,char* payload)
{
	cJSON * pJson = cJSON_Parse(payload);
    if(NULL == pJson)
    {
		APP_TRACE("[%s][%s][%d]payload is not json format:%s",__FILE__,__FUNCTION__,__LINE__, payload);
		return;
    }
	if(strstr(topic, "/thing/property/post/reply"))
	{
		cJSON * code = cJSON_GetObjectItem(pJson, "code");
		if(NULL == code)
	    {
			APP_TRACE("[%s][%s][%d]code is not exist!",__FILE__,__FUNCTION__,__LINE__);
			return;
	    }
		cJSON * msg = cJSON_GetObjectItem(pJson, "msg");
		if(NULL == msg)
	    {
			APP_TRACE("[%s][%s][%d]msg is not exist!",__FILE__,__FUNCTION__,__LINE__);
			return;
	    }
		APP_TRACE("[%s][%s][%d]code = %d\n",__FILE__,__FUNCTION__,__LINE__, code->valueint);
		APP_TRACE("[%s][%s][%d]msg = %s\n",__FILE__,__FUNCTION__,__LINE__, msg->valuestring);
	}
	else
	{
		cJSON * id = cJSON_GetObjectItem(pJson, "id");
		if(NULL == id)
	    {
			APP_TRACE("[%s][%s][%d]id is not exist!",__FILE__,__FUNCTION__,__LINE__);
			return;
	    }
		cJSON * params = cJSON_GetObjectItem(pJson, "params");
		if(NULL == params)
	    {
			APP_TRACE("[%s][%s][%d]params is not exist!",__FILE__,__FUNCTION__,__LINE__);
			return;
	    }
		cJSON * pItem = NULL;
		if( NULL != (pItem = cJSON_GetObjectItem(params, "pingInfo")))
	    {
			//APP_TRACE("[%s][%s][%d]pingInfo: %s\n",__FILE__,__FUNCTION__,__LINE__, cJSON_Print(pItem));
			/*cJSON * value = cJSON_GetObjectItem(pItem, "value");
			if(NULL == value)
		    {
				APP_TRACE("[%s][%s][%d]value is not exist!",__FILE__,__FUNCTION__,__LINE__);
				return;
		    }*/
			//nvram_set("start_ping_status", "0");
			char *msg = set_reply(id->valuestring);
			int ret = strlen(msg);
			char set_reply_topic[1024] = "";
			sprintf(set_reply_topic,"$sys/%s/%s/thing/property/set_reply", nvram_safe_get("mqtt_onecyber_username"), nvram_safe_get("mqtt_onecyber_clientid"));
			APP_TRACE("[%s][%s][%d]==>len:%d, topic:%s\n",__FILE__,__FUNCTION__,__LINE__, ret, set_reply_topic);
			mqtt_send_publish(mqtt_sock, set_reply_topic, msg, ret);
			free(msg);
			int i = 0;
			for(; i < cJSON_GetArraySize(pItem); i++) 
		    {
		        cJSON *item = cJSON_GetArrayItem(pItem, i);    
		        if(item != NULL && item->type == cJSON_Object)    
		        {
		        	APP_TRACE("[%s][%s][%d]item :%s\n",__FILE__,__FUNCTION__,__LINE__, cJSON_Print(item));
					cJSON * enable = cJSON_GetObjectItem(item, "enable");
					cJSON * linkID = cJSON_GetObjectItem(item, "linkID");
					cJSON * serv = cJSON_GetObjectItem(item, "serv");
					cJSON * dev = cJSON_GetObjectItem(item, "dev");
					cJSON * period = cJSON_GetObjectItem(item, "period");
					cJSON * count = cJSON_GetObjectItem(item, "count");
					cJSON * timeOut = cJSON_GetObjectItem(item, "timeOut");
					if((enable != NULL) 
						&& (linkID != NULL && linkID->type == cJSON_String)
						&& (serv != NULL && serv->type == cJSON_String)
						&& (dev != NULL && dev->type == cJSON_String)
						&& (period != NULL && period->type == cJSON_Number)
						&& (count != NULL && count->type == cJSON_Number)
						&& (timeOut != NULL && timeOut->type == cJSON_Number)
						) 
					{
						if(count->valueint <= 0)
						{
							count->valueint = 5;
						}
						if(timeOut->valueint <= 0)
						{
							timeOut->valueint = 1;
						}
						APP_TRACE("[%s][%s][%d]enable->type :%d\n",__FILE__,__FUNCTION__,__LINE__, enable->type);
						int linkID_is_exist = 0;
						/* å•æ¬¡æµ‹è¯• */
						if(period->valueint == 0)
						{
							ping_once_test_t *p_elm;
							struct list_head *p_list;
							struct list_head *p_q;
							list_for_each_safe(p_list, p_q, &plc_once_list) 
							{
								p_elm = list_entry(p_list, ping_once_test_t, p_node);
								/* è¿™æ¡æµ‹è¯•å·²ç»å­˜åœ¨çš„æƒ…å†µ */
								if(!strcmp(p_elm->linkID, linkID->valuestring))
								{
									int cmd_len = 0;
									memset(p_elm->ping_cmd, 0, sizeof(p_elm->ping_cmd));
									if(strlen(serv->valuestring) > 0)
									{
										p_elm->serv_exist = 1;
										cmd_len += sprintf(p_elm->ping_cmd, "ping -c %d -W %d %s >> /tmp/ping_serv_once_%s.txt && echo \"ping transmitted\" >> /tmp/ping_serv_once_%s.txt", 
											count->valueint, timeOut->valueint, serv->valuestring, linkID->valuestring, linkID->valuestring);
									}
									else
									{
										p_elm->serv_exist = 0;
									}
									if(strlen(dev->valuestring) > 0)
									{
										p_elm->dev_exist = 1;
										if(strlen(p_elm->ping_cmd) > 0)
										{
											strcat(p_elm->ping_cmd, ";");
											cmd_len++;
										}
										cmd_len += sprintf(p_elm->ping_cmd+cmd_len, "ping -c %d -W %d %s >> /tmp/ping_dev_once_%s.txt && echo \"ping transmitted\" >> /tmp/ping_dev_once_%s.txt", 
											count->valueint, timeOut->valueint, dev->valuestring, linkID->valuestring, linkID->valuestring);
									}
									else
									{
										p_elm->dev_exist = 0;
									}
									if(strlen(p_elm->ping_cmd) > 0)
									{
										strcat(p_elm->ping_cmd, "&");
										cmd_len++;
									}
									linkID_is_exist = 1;	
									break;
								}
							}
							if(linkID_is_exist != 1)
							{
								p_elm = (ping_once_test_t *)malloc(sizeof(ping_once_test_t));
								if(!p_elm) 
								{
									APP_TRACE("[%s][%s][%d]malloc fail, exit\n",__FILE__,__FUNCTION__,__LINE__);
									exit(0);
								}
								memset(p_elm, 0, sizeof(ping_once_test_t));
								sprintf(p_elm->linkID, linkID->valuestring);
								int cmd_len = 0;
								if(strlen(serv->valuestring) > 0)
								{
									p_elm->serv_exist = 1;
									cmd_len += sprintf(p_elm->ping_cmd, "ping -c %d -W %d %s >> /tmp/ping_serv_once_%s.txt && echo \"ping transmitted\" >> /tmp/ping_serv_once_%s.txt", 
										count->valueint, timeOut->valueint, serv->valuestring, linkID->valuestring, linkID->valuestring);
								}
								else
								{
									p_elm->serv_exist = 0;
								}
								if(strlen(dev->valuestring) > 0)
								{
									p_elm->dev_exist = 1;
									if(strlen(p_elm->ping_cmd) > 0)
									{
										strcat(p_elm->ping_cmd, ";");
										cmd_len++;
									}
									cmd_len += sprintf(p_elm->ping_cmd+cmd_len, "ping -c %d -W %d %s >> /tmp/ping_dev_once_%s.txt && echo \"ping transmitted\" >> /tmp/ping_dev_once_%s.txt", 
										count->valueint, timeOut->valueint, dev->valuestring, linkID->valuestring, linkID->valuestring);
								}
								else
								{
									p_elm->dev_exist = 0;
								}
								if(strlen(p_elm->ping_cmd) > 0)
								{
									strcat(p_elm->ping_cmd, "&");
									cmd_len++;
								}
								list_add_tail(&p_elm->p_node, &plc_once_list);
							}
						}
						else
						{
							ping_test_t *p_elm;
							struct list_head *p_list;
							struct list_head *p_q;
							list_for_each_safe(p_list, p_q, &plc_list) 
							{
								p_elm = list_entry(p_list, ping_test_t, p_node);
								/* è¿™æ¡æµ‹è¯•å·²ç»å­˜åœ¨çš„æƒ…å†µæ›´æ”¹å·²æœ‰çš„å†…å®¹ */
								if(!strcmp(p_elm->linkID, linkID->valuestring))
								{
									linkID_is_exist = 1;
									if(enable->valueint == cJSON_True)
									{
										p_elm->ping_period = period->valueint;
										int cmd_len = 0;
										memset(p_elm->ping_cmd, 0, sizeof(p_elm->ping_cmd));
										if(strlen(serv->valuestring) > 0)
										{
											p_elm->serv_exist = 1;
											cmd_len += sprintf(p_elm->ping_cmd, "ping -c %d -W %d %s >> /tmp/ping_serv_%s.txt && echo \"ping transmitted\" >> /tmp/ping_serv_%s.txt", 
												count->valueint, timeOut->valueint, serv->valuestring, linkID->valuestring, linkID->valuestring);
										}
										else
										{
											p_elm->serv_exist = 0;
										}
										if(strlen(dev->valuestring) > 0)
										{
											p_elm->dev_exist = 1;
											if(strlen(p_elm->ping_cmd) > 0)
											{
												strcat(p_elm->ping_cmd, ";");
												cmd_len++;
											}
											cmd_len += sprintf(p_elm->ping_cmd+cmd_len, "ping -c %d -W %d %s >> /tmp/ping_dev_%s.txt && echo \"ping transmitted\" >> /tmp/ping_dev_%s.txt", 
												count->valueint, timeOut->valueint, dev->valuestring, linkID->valuestring, linkID->valuestring);
										}
										else
										{
											p_elm->dev_exist = 0;
										}
										if(strlen(p_elm->ping_cmd) > 0)
										{
											strcat(p_elm->ping_cmd, "&");
											cmd_len++;
										}
									}
									else if(enable->valueint == cJSON_False)
									{
										list_del(&p_elm->p_node);
										free(p_elm);
									}
									break;
								}
							}
							if(linkID_is_exist != 1)
							{
								if(enable->valueint == cJSON_True)
								{
									p_elm = (ping_test_t *)malloc(sizeof(ping_test_t));
									if(!p_elm) 
									{
										APP_TRACE("[%s][%s][%d]malloc fail, exit\n",__FILE__,__FUNCTION__,__LINE__);
										exit(0);
									}
									memset(p_elm, 0, sizeof(ping_test_t));
									p_elm->ping_period = period->valueint;
									sprintf(p_elm->linkID, linkID->valuestring);
									int cmd_len = 0;
									memset(p_elm->ping_cmd, 0, sizeof(p_elm->ping_cmd));
									if(strlen(serv->valuestring) > 0)
									{
										p_elm->serv_exist = 1;
										cmd_len += sprintf(p_elm->ping_cmd, "ping -c %d -W %d %s >> /tmp/ping_serv_%s.txt && echo \"ping transmitted\" >> /tmp/ping_serv_%s.txt", 
											count->valueint, timeOut->valueint, serv->valuestring, linkID->valuestring, linkID->valuestring);
									}
									else
									{
										p_elm->serv_exist = 0;
									}
									if(strlen(dev->valuestring) > 0)
									{
										p_elm->dev_exist = 1;
										if(strlen(p_elm->ping_cmd) > 0)
										{
											strcat(p_elm->ping_cmd, ";");
											cmd_len++;
										}
										cmd_len += sprintf(p_elm->ping_cmd+cmd_len, "ping -c %d -W %d %s >> /tmp/ping_dev_%s.txt && echo \"ping transmitted\" >> /tmp/ping_dev_%s.txt", 
											count->valueint, timeOut->valueint, dev->valuestring, linkID->valuestring, linkID->valuestring);
									}
									else
									{
										p_elm->dev_exist = 0;
									}
									if(strlen(p_elm->ping_cmd) > 0)
									{
										strcat(p_elm->ping_cmd, "&");
										cmd_len++;
									}
									list_add_tail(&p_elm->p_node, &plc_list);
								}
							}
						}
					}
		        }
			}
			#if 0
			ping_test_t *p_elm;
			struct list_head *p_list;
			struct list_head *p_q;
			list_for_each_safe(p_list, p_q, &plc_list) 
			{
				p_elm = list_entry(p_list, ping_test_t, p_node);
				APP_TRACE("[%s][%s][%d]p_elm->linkID = %s\n",__FILE__,__FUNCTION__,__LINE__, p_elm->linkID);
				APP_TRACE("[%s][%s][%d]p_elm->ping_cmd = %s\n",__FILE__,__FUNCTION__,__LINE__, p_elm->ping_cmd);
			}
			#endif
			nvram_set("start_ping_status", "1");
	    }
		else if( NULL != (pItem = cJSON_GetObjectItem(params, "controlReboot")))
	    {
	    	APP_TRACE("[%s][%s][%d]pItem->valuestring = %s\n",__FILE__,__FUNCTION__,__LINE__, pItem->valuestring);
			char *msg = set_reply(id->valuestring);
			int ret = strlen(msg);
			char set_reply_topic[1024] = "";
			sprintf(set_reply_topic,"$sys/%s/%s/thing/property/set_reply", nvram_safe_get("mqtt_onecyber_username"), nvram_safe_get("mqtt_onecyber_clientid"));
			APP_TRACE("[%s][%s][%d]==>len:%d, topic:%s\n",__FILE__,__FUNCTION__,__LINE__, ret, set_reply_topic);
			mqtt_send_publish(mqtt_sock, set_reply_topic, msg, ret);
			free(msg);
			sleep(2);
			if(strcasestr(pItem->valuestring, "true"))
			{
				APP_TRACE("[%s][%s][%d]start reboot...\n",__FILE__,__FUNCTION__,__LINE__);
				system("reboot");
			}
		}
	}
	cJSON_Delete(pJson);
}
unsigned char *base64_encode(unsigned char *str,int length)
{
	long len;
	long str_len;
	unsigned char *res;
	int i, j;
	unsigned char *base64_table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

	str_len = length;
	if (str_len % 3 == 0)
		len = str_len / 3 * 4;
	else
		len = (str_len / 3 + 1) * 4;

	res = malloc(sizeof(unsigned char)*len + 1);
	res[len] = '\0';

	for (i = 0, j = 0; i < len - 2; j += 3, i += 4)
	{
		res[i] = base64_table[str[j] >> 2];  
		res[i + 1] = base64_table[(str[j] & 0x3) << 4 | (str[j + 1] >> 4)]; 
		res[i + 2] = base64_table[(str[j + 1] & 0xf) << 2 | (str[j + 2] >> 6)]; 
		res[i + 3] = base64_table[str[j + 2] & 0x3f]; 
	}

	switch (str_len % 3)
	{
	case 1:
		res[i - 2] = '=';
		res[i - 1] = '=';
		break;
	case 2:
		res[i - 1] = '=';
		break;
	}

	return res;
}

unsigned char *base64_decode(unsigned char *code)
{
	int table[] = { 0,0,0,0,0,0,0,0,0,0,0,0,
			 0,0,0,0,0,0,0,0,0,0,0,0,
			 0,0,0,0,0,0,0,0,0,0,0,0,
			 0,0,0,0,0,0,0,62,0,0,0,
			 63,52,53,54,55,56,57,58,
			 59,60,61,0,0,0,0,0,0,0,0,
			 1,2,3,4,5,6,7,8,9,10,11,12,
			 13,14,15,16,17,18,19,20,21,
			 22,23,24,25,0,0,0,0,0,0,26,
			 27,28,29,30,31,32,33,34,35,
			 36,37,38,39,40,41,42,43,44,
			 45,46,47,48,49,50,51
	};
	long len;
	long str_len;
	unsigned char *res;
	int i, j;

	len = strlen(code);
	if (strstr(code, "=="))
		str_len = len / 4 * 3 - 2;
	else if (strstr(code, "="))
		str_len = len / 4 * 3 - 1;
	else
		str_len = len / 4 * 3;

	res = malloc(sizeof(unsigned char)*str_len + 1);
	res[str_len] = '\0';

	for (i = 0, j = 0; i < len - 2; j += 3, i += 4)
	{
		res[j] = ((unsigned char)table[code[i]]) << 2 | (((unsigned char)table[code[i + 1]]) >> 4); //È¡³öµÚÒ»¸ö×Ö·û¶ÔÓ¦base64±íµÄÊ®½øÖÆÊýµÄÇ°6Î»ÓëµÚ¶þ¸ö×Ö·û¶ÔÓ¦base64±íµÄÊ®½øÖÆÊýµÄºó2Î»½øÐÐ×éºÏ  
		res[j + 1] = (((unsigned char)table[code[i + 1]]) << 4) | (((unsigned char)table[code[i + 2]]) >> 2); //È¡³öµÚ¶þ¸ö×Ö·û¶ÔÓ¦base64±íµÄÊ®½øÖÆÊýµÄºó4Î»ÓëµÚÈý¸ö×Ö·û¶ÔÓ¦bas464±íµÄÊ®½øÖÆÊýµÄºó4Î»½øÐÐ×éºÏ  
		res[j + 2] = (((unsigned char)table[code[i + 2]]) << 6) | ((unsigned char)table[code[i + 3]]); //È¡³öµÚÈý¸ö×Ö·û¶ÔÓ¦base64±íµÄÊ®½øÖÆÊýµÄºó2Î»ÓëµÚ4¸ö×Ö·û½øÐÐ×éºÏ  
	}

	return res;

}
char dec2hex(short int c)
{
    if (0 <= c && c <= 9) 
    {
        return c + '0';
    } 
    else if (10 <= c && c <= 15) 
    {
        return c + 'A' - 10;
    } 
    else 
    {
        return -1;
    }
}

void urlencode(char url[])
{
    int i = 0;
    int len = strlen(url);
    int res_len = 0;
    char res[2048];
    for (i = 0; i < len; ++i) 
    {
        char c = url[i];

        if (    ('0' <= c && c <= '9') ||
                ('a' <= c && c <= 'z') ||
                ('A' <= c && c <= 'Z') || 
                 c == '.') 
        {
            res[res_len++] = c;
        } 
        else 
        {
            int j = (short int)c;
            if (j < 0)
                j += 256;
            int i1, i0;
            i1 = j / 16;
            i0 = j - i1 * 16;
            res[res_len++] = '%';

            res[res_len++] = dec2hex(i1);
            res[res_len++] = dec2hex(i0);
        }
    }
    res[res_len] = '\0';
    strcpy(url, res);
}

char* Get_Token(int encytype, int productID, int deviceName, char *deviceSecret, char *token)
{
	/*deviceName = 10009650;
	productID = 100650;
	memset(deviceSecret, 0, sizeof(deviceSecret));
	sprintf(deviceSecret, "Z1Q5NWVjO2JbMzVjOT3hNjkwZGl=");*/
	char *version = "2018-10-31";
	char *method = "sha1";
	char res[256] = {0};
	char *base64decodekey = NULL;
	int et = 2009344000;
	sprintf(res,"products/%d/devices/%d", productID, deviceName);
	base64decodekey = base64_decode(deviceSecret);
    char StringForSignature[200] = {0};
	char hmacsharesult[100] = { 0 };
	char *base64encodebuf = NULL;
	if(encytype == 1)
	{
		method = "md5";
        snprintf(StringForSignature, sizeof(StringForSignature), "%d\n%s\n%s\n%s", et, method, res, version);
		utils_hmac_md5(43, StringForSignature, strlen(StringForSignature), hmacsharesult, base64decodekey, strlen(base64decodekey));
		base64encodebuf = base64_encode(hmacsharesult, 16);
	}
	else if(encytype == 2)
	{
		method = "sha1";
        snprintf(StringForSignature, sizeof(StringForSignature), "%d\n%s\n%s\n%s", et, method, res, version);
		utils_hmac_sha1(43, StringForSignature, strlen(StringForSignature), hmacsharesult, base64decodekey, strlen(base64decodekey));
		base64encodebuf = base64_encode(hmacsharesult, 20);
	}
	else if(encytype == 3)
	{
		method = "sha256";
        snprintf(StringForSignature, sizeof(StringForSignature), "%d\n%s\n%s\n%s", et, method, res, version);
		utils_hmac_sha256(43, StringForSignature, strlen(StringForSignature), hmacsharesult, base64decodekey, strlen(base64decodekey));
		base64encodebuf = base64_encode(hmacsharesult, 32);
	}
	if(base64encodebuf == NULL)
	{
		APP_TRACE("[%s][%s][%d]error:base64encodebuf == NULL\r\n\n",__FILE__,__FUNCTION__,__LINE__);
	}
	APP_TRACE("[%s][%s][%d]sign:%s\r\n",__FILE__,__FUNCTION__,__LINE__, base64encodebuf);
	free(base64decodekey);
	char urlcodebuf[200] = {0};
	strcat(token,"version=");
	strcpy(urlcodebuf,version);
	strcat(token,urlcodebuf);
	memset(urlcodebuf,0,sizeof(urlcodebuf));
	strcat(token,"&res=");
	strcpy(urlcodebuf,res);
	urlencode(urlcodebuf);
	strcat(token,urlcodebuf);
	memset(urlcodebuf,0,sizeof(urlcodebuf));

	strcat(token,"&et=");
	sprintf(urlcodebuf,"%d",et);
	strcat(token,urlcodebuf);
	memset(urlcodebuf,0,sizeof(urlcodebuf));
	strcat(token,"&method=");
	strcpy(urlcodebuf,method);
	urlencode(urlcodebuf);
	strcat(token,urlcodebuf);
	memset(urlcodebuf,0,sizeof(urlcodebuf));

	strcat(token,"&sign=");
	strcpy(urlcodebuf,base64encodebuf);
	urlencode(urlcodebuf);
	strcat(token,urlcodebuf);
	memset(urlcodebuf,0,sizeof(urlcodebuf));
	free(base64encodebuf);
	return token;
}
pthread_t ping_task;//, trace_task;
pthread_t ping_once_task;//, trace_task;

extern void *ping_task_proc();
extern void *ping_once_task_proc();

//extern void *trace_task_proc();
lin_mq_t *check_reply_queue = NULL;
int init_link_mq()
{
	check_reply_queue = lin_mq_create();
	if ( check_reply_queue == NULL )
	{
		return(-1);
	}
	return(0);
}

int main(int argc, char *argv[])
{
	int rc = 0;
	int sock = -1;
	int len = 0;
	int sub_flag=0;
	int ret = 0;
	
	MQTTPacket_connectData data = MQTTPacket_connectData_initializer;
	stop_init();

	int retry_times = 0;

	char server_port[10]={0};
	char server_addr[100]={0};

	char username[256]={0};
	char password[256]={0};
	char clientid[256]={0};
	char token[256]={0};

	char up_topic[256]={0};
	char rsp_topic[256]={0};
	nvram_set("start_ping_status", "0");
	//nvram_set("start_trace_status", "0");
	APP_TRACE("[%s][%s][%d]mqtt_onecyber start!\n",__FILE__,__FUNCTION__,__LINE__);
	INIT_LIST_HEAD(&plc_list);
	INIT_LIST_HEAD(&plc_once_list);
	if(init_link_mq() == -1)
	{
		return;
	}
	if(ping_task > 0)
	{
		void* 	retv = NULL;
		pthread_cancel(ping_task);
		pthread_join(ping_task, &retv);
		ping_task = 0;
	}
	if(ping_once_task > 0)
	{
		void* 	retv = NULL;
		pthread_cancel(ping_once_task);
		pthread_join(ping_once_task, &retv);
		ping_once_task = 0;
	}
	#if 0
	if(trace_task > 0)
	{
		void* 	retv = NULL;
		pthread_cancel(trace_task);
		pthread_join(trace_task, &retv);
		trace_task = 0;
	}
	#endif
	int result = pthread_create(&ping_task, NULL, ping_task_proc, NULL);
	if (result != 0)
	{		
		APP_TRACE("[%s][%s][%d]create ping_task_proc fail.\n",__FILE__,__FUNCTION__,__LINE__);
	}
	result = pthread_create(&ping_once_task, NULL, ping_once_task_proc, NULL);
	if (result != 0)
	{		
		APP_TRACE("[%s][%s][%d]create ping_once_task_proc fail.\n",__FILE__,__FUNCTION__,__LINE__);
	}
	#if 0
	result = pthread_create(&trace_task, NULL, trace_task_proc, NULL);
	if (result != 0)
	{		
		APP_TRACE("[%s][%s][%d]create trace_task_proc fail.\n",__FILE__,__FUNCTION__,__LINE__);
	}
	#endif
	char curl_cmd[1024] = "", curl_res[1024] = "";
	char factory_deviceModel[1024] = "";
	char key_cmd[1024] = "", key[32] = "";
	sprintf(factory_deviceModel, "%s.%s", factory, deviceModel);
	sprintf(key_cmd, "echo -n \"%s\" | md5sum | cut -d\" \" -f1  | cut -c17-32", factory_deviceModel);
	get_cmd_rslt(key_cmd, key, 1024);
	remove_blank(key);
	//APP_TRACE("[%s][%s][%d]key_cmd = %s\n",__FILE__,__FUNCTION__,__LINE__, key_cmd);
	//APP_TRACE("[%s][%s][%d]key = %s\n",__FILE__,__FUNCTION__,__LINE__, key);
	char sign_cmd[1024] = "", sign[1024] = "";
	sprintf(sign_cmd, "echo -n \"%s.%s\" | md5sum | cut -d\" \" -f1", key, nvram_default_get("imei", "865697040130780"));
	get_cmd_rslt(sign_cmd, sign, 1024);
	remove_blank(sign);
	//APP_TRACE("[%s][%s][%d]sign_cmd = %s\n",__FILE__,__FUNCTION__,__LINE__, sign_cmd);
	APP_TRACE("[%s][%s][%d]sign = %s\n",__FILE__,__FUNCTION__,__LINE__, sign);
	#ifdef mqtt_test
	sprintf(curl_cmd, "curl -s --location --request GET 'http://%s/cpe?imei=%s'", 
		"192.168.100.9:9001",
		nvram_safe_get("imei"));
	#else
	sprintf(curl_cmd, "curl -s --location --request GET 'http://%s/cpe?imei=%s'",  
		nvram_default_get("OneBox_register_addr", "www.onecyber.cn:31080"),
		nvram_safe_get("imei"));
	#endif
	APP_TRACE("[%s][%s][%d]curl_cmd = %s\n",__FILE__,__FUNCTION__,__LINE__, curl_cmd);
	get_cmd_rslt(curl_cmd, curl_res, 1024);
	APP_TRACE("[%s][%s][%d]curl_res = %s\n",__FILE__,__FUNCTION__,__LINE__, curl_res);
	if(strlen(curl_res) > 0)
	{
		cJSON* root = cJSON_Parse(curl_res);
		if(root != NULL)
		{
			cJSON* code = cJSON_GetObjectItem(root, "code");
			if(code != NULL && code->type == cJSON_Number)
			{
				APP_TRACE("[%s][%s][%d]code = %d\n",__FILE__,__FUNCTION__,__LINE__, code->valueint);
			}
			cJSON* message = cJSON_GetObjectItem(root, "message");
			if(message != NULL && message->type == cJSON_String)
			{
				APP_TRACE("[%s][%s][%d]message = %s\n",__FILE__,__FUNCTION__,__LINE__, message->valuestring);
			}
			cJSON* data = cJSON_GetObjectItem(root, "data");
			if(data != NULL && data->type == cJSON_Object)
			{
				//APP_TRACE("[%s][%s][%d]data = %s\n",__FILE__,__FUNCTION__,__LINE__, cJSON_Print(data));
				cJSON* deviceId = cJSON_GetObjectItem(data, "deviceId");
				if(deviceId != NULL && deviceId->type == cJSON_Number)
				{
					APP_TRACE("[%s][%s][%d]deviceId = %d\n",__FILE__,__FUNCTION__,__LINE__, deviceId->valueint);
					#ifdef mqtt_test
					sprintf(clientid, "%d", 8888);
					nvram_set("mqtt_onecyber_clientid", "8888");
					#else
					sprintf(clientid, "%d", deviceId->valueint);
					nvram_set("mqtt_onecyber_clientid", clientid);
					#endif
				}
				cJSON* deviceSecret = cJSON_GetObjectItem(data, "deviceSecret");
				if(deviceSecret != NULL && deviceSecret->type == cJSON_String)
				{
					APP_TRACE("[%s][%s][%d]deviceSecret = %s\n",__FILE__,__FUNCTION__,__LINE__, deviceSecret->valuestring);
				}
				cJSON* productId = cJSON_GetObjectItem(data, "productId");
				if(productId != NULL && productId->type == cJSON_Number)
				{
					APP_TRACE("[%s][%s][%d]productId = %d\n",__FILE__,__FUNCTION__,__LINE__, productId->valueint);
					#ifdef mqtt_test
					sprintf(username, "admin");
					nvram_set("mqtt_onecyber_username", "admin");
					#else
					sprintf(username, "%d", productId->valueint);
					nvram_set("mqtt_onecyber_username", username);
					#endif
				}
				Get_Token(2, productId->valueint, deviceId->valueint, deviceSecret->valuestring, token);
				#ifdef mqtt_test
				sprintf(password, "%s", "admin");
				nvram_set("mqtt_onecyber_password", "admin");
				#else
				sprintf(password, "%s", token);
				nvram_set("mqtt_onecyber_password", token);
				#endif
			}
		}
		cJSON_Delete(root);
	}
	char access_addr[1024] = "";
	sprintf(access_addr, nvram_default_get("OneBox_access_addr", "www.onecyber.cn:31080"));
	//APP_TRACE("[%s][%s][%d]access_addr = %s\n",__FILE__,__FUNCTION__,__LINE__, access_addr);
	char *p = strchr(access_addr, ':');
	if(p != NULL)
	{
		sprintf(server_port, "%s", p+1);
		APP_TRACE("[%s][%s][%d]server_port = %s\n",__FILE__,__FUNCTION__,__LINE__, server_port);
		int len1 = strlen(access_addr);
		int len2 = strlen(server_port);
		memcpy(server_addr, access_addr, (len1-len2-1));
		APP_TRACE("[%s][%s][%d]server_addr = %s\n",__FILE__,__FUNCTION__,__LINE__, server_addr);
	}
	#ifdef mqtt_test
	memset(server_addr, 0, sizeof(server_addr));
	sprintf(server_addr, "192.168.100.9");
	memset(server_port, 0, sizeof(server_port));
	sprintf(server_port, "1883");
	#endif
	if( strlen(server_addr)<= 0 || strlen(server_port) <= 0 || strlen(clientid) <= 0
		|| strlen(username)<=0 || strlen(password)<=0 )
	{
		APP_TRACE("[%s][%s][%d]mqtt config not correct, now app quit!\n",__FILE__,__FUNCTION__,__LINE__);
		return -1;
	}

	char post_topic[1024] = "";
	sprintf(post_topic,"$sys/%s/%s/thing/property/post", username, clientid);
	char post_reply_topic[1024] = "";
	sprintf(post_reply_topic,"$sys/%s/%s/thing/property/post/reply", username, clientid);
	char set_topic[1024] = "";
	sprintf(set_topic,"$sys/%s/%s/thing/property/set", username, clientid);
	char set_reply_topic[1024] = "";
	sprintf(set_reply_topic,"$sys/%s/%s/thing/property/set_reply", username, clientid);
	
restart:

	if(toStop)
		return 0;
	
	nvram_set("mqtt_onecyber_status","0");
	
	retry_times ++;

	APP_TRACE("[%s][%s][%d]start to init_mqtt_sock, serv:%s port:%d\n",__FILE__,__FUNCTION__,__LINE__,server_addr,atoi(server_port));
	
	if( (sock = init_mqtt_sock(server_addr, atoi(server_port))) < 0 ) //"192.168.9.61";//"m2m.eclipse.org";
	{
		APP_TRACE("[%s][%s][%d]init_mqtt_sock error,ret:%d,errno:%d\n",__FILE__,__FUNCTION__,__LINE__, sock,errno);
		if(retry_times>=4)
		{
			nvram_set("mqtt_onecyber_status","0");
			APP_TRACE("[%s][%s][%d]retry too many times quit now!\n",__FILE__,__FUNCTION__,__LINE__);
			exit(0);
		}
		else
		{
			sleep(3);
			goto restart;
		}
	}

	APP_TRACE("[%s][%s][%d]start to connect\n",__FILE__,__FUNCTION__,__LINE__);
		
	if( mqtt_connect(sock, &data) < 0)
	{
		APP_TRACE("[%s][%s][%d]mqtt_connect fail***********\n\n",__FILE__,__FUNCTION__,__LINE__);
		transport_close(sock);
		mqtt_sock = -1;
		if(retry_times>=4)
		{
			nvram_set("mqtt_onecyber_status","0");
			APP_TRACE("[%s][%s][%d]retry too many times quit now!\n",__FILE__,__FUNCTION__,__LINE__);
			exit(0);
		}
		else
		{
			sleep(3);
			goto restart;
		}
	}

	retry_times = 0;

	nvram_set("mqtt_onecyber_status","1");

	APP_TRACE("[%s][%s][%d]connect to server ok: %s, %d---------------\n",__FILE__,__FUNCTION__,__LINE__,server_addr,atoi(server_port));
	mqtt_sock = sock;
	unsigned char buf[2048];
	int buflen = sizeof(buf);

	time_t t,t_heatbeat,t_period = 0,t_mdbs,t_mqtt;
	time(&t);
	t_heatbeat = t;
	//t_period = t;
	t_mdbs = t;
	t_mqtt = t;

	int retval=0;

	if( mqtt_send_subscribe(sock, post_reply_topic) < 0 )
	{
		APP_TRACE("[%s][%s][%d]*** fail to subcribe topic:%s\n",__FILE__,__FUNCTION__,__LINE__, post_reply_topic);
	}
	else
	{
		APP_TRACE("[%s][%s][%d]subcribe topic: %s\n",__FILE__,__FUNCTION__,__LINE__, post_reply_topic);
	}
	if( mqtt_send_subscribe(sock, set_topic) < 0 )
	{
		APP_TRACE("[%s][%s][%d]*** fail to subcribe topic:%s\n",__FILE__,__FUNCTION__,__LINE__, set_topic);
	}
	else
	{
		APP_TRACE("[%s][%s][%d]subcribe topic: %s\n",__FILE__,__FUNCTION__,__LINE__, set_topic);
	}
	QOS_LEVEL = 1;
	//ret = publish_reg_info(sock,&t_heatbeat, post_topic, t);
	QOS_LEVEL = 0;
	int interval = atoi(nvram_default_get("OneBox_report_cycle", "5"))*60;

	if(interval <= 0)
		interval = 5;
	
	while (!toStop)// loop getting msgs on subscribed topic 
	{
		int ret = MQTTPacket_read(buf, buflen, transport_getdata);
		if(ret == -2)//sockt is closed by server
		{
			APP_TRACE("[%s][%s][%d]*** sockt is closed by server",__FILE__,__FUNCTION__,__LINE__);
			transport_close(sock);
			sleep(5);
			goto restart;
		}
		else if ( ret == PUBLISH )
		{
			unsigned char dup;
			int qos;
			unsigned char retained;
			unsigned short msgid;
			int payloadlen_in;
			unsigned char* payload_in;
			char recv_topic[100]={0};

			MQTTString receivedTopic;

			rc = MQTTDeserialize_publish(&dup, &qos, &retained, &msgid, &receivedTopic,
					&payload_in, &payloadlen_in, buf, buflen);

			strncpy(recv_topic,receivedTopic.lenstring.data,receivedTopic.lenstring.len);
			
			APP_TRACE("[%s][%s][%d]rc:%d, message arrived, topic:%s,  payload:\n%.*s\n",__FILE__,__FUNCTION__,__LINE__, rc, recv_topic, payloadlen_in, payload_in);
			process_payload(recv_topic, payload_in);
		}
		else if( (ret != -1) && (ret != PINGRESP) )
		{
			APP_TRACE("[%s][%s][%d]-------------------------> MQTTPacket_read ret:%d",__FILE__,__FUNCTION__,__LINE__,ret);
		}

		time(&t);
		//APP_TRACE("[%s][%s][%d]t = %d\n",__FILE__,__FUNCTION__,__LINE__, t);
		//APP_TRACE("[%s][%s][%d]t_period = %d\n",__FILE__,__FUNCTION__,__LINE__, t_period);
		if((t - t_period) >= interval)
		{
			t_period = t;
			ret = publish_onenet_info(sock, OneBox_Info01(),&t_heatbeat, post_topic, t);
			if(rc < 0)
			{
				APP_TRACE("[%s][%s][%d]publish OneBox_Info01 fail!\n",__FILE__,__FUNCTION__,__LINE__);
				transport_close(sock);
				sleep(3);
				goto restart;
			}
			else
			{
				APP_TRACE("[%s][%s][%d]publish OneBox_Info01 succ.\n",__FILE__,__FUNCTION__,__LINE__);
			}
			ret = publish_onenet_info(sock, OneBox_Info02(),&t_heatbeat, post_topic, t);
			if(rc < 0)
			{
				APP_TRACE("[%s][%s][%d]publish OneBox_Info02 fail!\n",__FILE__,__FUNCTION__,__LINE__);
				transport_close(sock);
				sleep(3);
				goto restart;
			}
			else
			{
				APP_TRACE("[%s][%s][%d]publish OneBox_Info02 succ.\n",__FILE__,__FUNCTION__,__LINE__);
			}
			ret = publish_onenet_info(sock, OneBox_Status(),&t_heatbeat, post_topic, t);
			if(rc < 0)
			{
				APP_TRACE("[%s][%s][%d]publish OneBox_Status fail!\n",__FILE__,__FUNCTION__,__LINE__);
				transport_close(sock);
				sleep(3);
				goto restart;
			}
			else
			{
				APP_TRACE("[%s][%s][%d]publish OneBox_Status succ.\n",__FILE__,__FUNCTION__,__LINE__);
			}
			ret = publish_onenet_info(sock, OneBox_NetInfo01(),&t_heatbeat, post_topic, t);
			if(rc < 0)
			{
				APP_TRACE("[%s][%s][%d]publish OneBox_NetInfo01 fail!\n",__FILE__,__FUNCTION__,__LINE__);
				transport_close(sock);
				sleep(3);
				goto restart;
			}
			else
			{
				APP_TRACE("[%s][%s][%d]publish OneBox_NetInfo01 succ.\n",__FILE__,__FUNCTION__,__LINE__);
			}
			ret = publish_onenet_info(sock, OneBox_NetInfo02(),&t_heatbeat, post_topic, t);
			if(rc < 0)
			{
				APP_TRACE("[%s][%s][%d]publish OneBox_NetInfo02 fail!\n",__FILE__,__FUNCTION__,__LINE__);
				transport_close(sock);
				sleep(3);
				goto restart;
			}
			else
			{
				APP_TRACE("[%s][%s][%d]publish OneBox_NetInfo02 succ.\n",__FILE__,__FUNCTION__,__LINE__);
			}
			ret = publish_onenet_info(sock, downlinkRSRP(),&t_heatbeat, post_topic, t);
			if(rc < 0)
			{
				APP_TRACE("[%s][%s][%d]publish downlinkRSRP fail!\n",__FILE__,__FUNCTION__,__LINE__);
				transport_close(sock);
				sleep(3);
				goto restart;
			}
			else
			{
				APP_TRACE("[%s][%s][%d]publish downlinkRSRP succ.\n",__FILE__,__FUNCTION__,__LINE__);
			}
			ret = publish_onenet_info(sock, downlinkRSSI(),&t_heatbeat, post_topic, t);
			if(rc < 0)
			{
				APP_TRACE("[%s][%s][%d]publish downlinkRSSI fail!\n",__FILE__,__FUNCTION__,__LINE__);
				transport_close(sock);
				sleep(3);
				goto restart;
			}
			else
			{
				APP_TRACE("[%s][%s][%d]publish downlinkRSSI succ.\n",__FILE__,__FUNCTION__,__LINE__);
			}
		}

		if(check_reply_queue_flag == 1)
		{
			char		buf[100*1024] = { 0 };
			if ( lin_mq_get_msg( check_reply_queue, buf, sizeof(buf) ) == LIN_MSGQ_EOK)
			{
				int	len	= strlen( buf );
				APP_TRACE("[%s][%s][%d]pingResp buf = %s\n",__FILE__,__FUNCTION__,__LINE__, buf);
				rc = mqtt_send_publish(sock, post_topic, buf, len);
				if(rc < 0)
				{
					APP_TRACE("[%s][%s][%d]publish check_reply fail!\n",__FILE__,__FUNCTION__,__LINE__);
					transport_close(sock);
					sleep(3);
					goto restart;
				}
				else
				{
					APP_TRACE("[%s][%s][%d]publish check_reply succ.\n",__FILE__,__FUNCTION__,__LINE__);
				}
			}
			check_reply_queue_flag = 0;
		}
		if((t - t_heatbeat) >= (MQTT_KEEP_ALIVE - 5))
		{
			t_heatbeat = t;
			memset(buf,0,buflen);
			len = MQTTSerialize_pingreq(buf,buflen);
			rc = transport_sendPacketBuffer(sock, buf, len);
			APP_TRACE("[%s][%s][%d]send ping\n",__FILE__,__FUNCTION__,__LINE__);
			if(rc < 0)
			{
				APP_TRACE("[%s][%s][%d]***send ping error",__FILE__,__FUNCTION__,__LINE__);
				nvram_set("mqtt_onecyber_status","0");
				transport_close(sock);
				goto restart;
			}
		}
	}

	APP_TRACE("[%s][%s][%d]transport_close********\n",__FILE__,__FUNCTION__,__LINE__);
	transport_close(sock);
	nvram_set("mqtt_onecyber_status","0");
	return 0;
}

void cfinish(int sig)
{
	signal(SIGINT, NULL);
	toStop = 1;
	APP_TRACE("[%s][%s][%d]cfinish=========== %d\n",__FILE__,__FUNCTION__,__LINE__, sig);
}

void stop_init(void)
{
	signal(SIGINT, cfinish);
	signal(SIGTERM, cfinish);
	signal(SIGPIPE, SIG_IGN);
}

int init_mqtt_sock(char *host,int port)
{
	return transport_open(host, port);
}


char g_user_name[64] = "";
char g_password[1024] = "";;
char g_cid[50] = "";
	
void init_mqtt_conn_data(MQTTPacket_connectData *data)
{
	char mac[30]={0},tmpbuf[50]={0},willtop_msg[1024]={0};
	
	sprintf(g_cid, nvram_safe_get("mqtt_onecyber_clientid"));
	sprintf(g_user_name, nvram_safe_get("mqtt_onecyber_username"));
	sprintf(g_password, nvram_safe_get("mqtt_onecyber_password"));

	data->clientID.cstring = g_cid;
	data->keepAliveInterval = MQTT_KEEP_ALIVE;
	data->cleansession = 1;
	
	APP_TRACE("[%s][%s][%d]mqtt connect, cid:%s, user:%s, password:%s\n",__FILE__,__FUNCTION__,__LINE__, data->clientID.cstring, g_user_name, nvram_safe_get("mqtt_onecyber_password"));

	if(strlen(g_user_name) > 0)
		data->username.cstring = g_user_name;
	else
		data->username.cstring = NULL;//"testuser";

	if(strlen(g_password) > 0)
	{
		data->password.cstring = nvram_safe_get("mqtt_onecyber_password");
		APP_TRACE("[%s][%s][%d]data->password.cstring = %s\n",__FILE__,__FUNCTION__,__LINE__, data->password.cstring);
	}
	else
		data->password.cstring = NULL;//"testpassword";

	data->willFlag = 0;
	//data->will.qos = 0;
	
	if(0)
	{
		data->willFlag = 1;
		//sprintf(willtop,"ff_willtopic/%s",tmpbuf);
	#if DISABLE_JSON
		strcpy(willtop_msg,"-1");
		char *p = willtop_msg;
	#else
		char *p = get_monitor_unit_state_json(-1,1,-1,"_","_stat",0);
		strcpy(willtop_msg,p);
	#endif
		//sample-values/mu-test/_/_state
		char topicStr[256]={0};
		sprintf(topicStr,"%s/%s/_/_state",
				SAMPLE_VAL,nvram_safe_get("monitorid"));

		APP_TRACE("[%s][%s][%d]\ntopicStr:%s\n%s\n\n",__FILE__,__FUNCTION__,__LINE__, topicStr, p);
		data->will.topicName.cstring = topicStr;
		data->will.message.cstring = willtop_msg;
		data->will.qos = 0;
	#if !(DISABLE_JSON)
		free(p);
	#endif
	}
}

int mqtt_connect(int sock,MQTTPacket_connectData *data)
{
	unsigned char buf[2048];
	int buflen = sizeof(buf);
	int len,rc;
	int ret = -1;

	init_mqtt_conn_data(data);
	
	len = MQTTSerialize_connect(buf, buflen, data);

	rc = transport_sendPacketBuffer(sock, buf, len);

	/* wait for connack */
	ret = MQTTPacket_read(buf, buflen, transport_getdata);
	if (ret == CONNACK)
	{
		unsigned char sessionPresent, connack_rc;

		if (MQTTDeserialize_connack(&sessionPresent, &connack_rc, buf, buflen) != 1 || connack_rc != 0)
		{
			log("*** Unable to connect, return code %d\n", connack_rc);
			switch(connack_rc)
			{
				case 1:
					log("Not support protocol version\n");
					break;
				case 2:
					log("Invalid clientID\n");
					break;
				case 3:
					log("Server not available\n");
					break;
				case 4:
					log("Invalid username or password\n");
					break;
				case 5:
					log("Unauthorized\n");
					break;
			}
			return -1;// 4
		}
	}
	else
	{
		log("*** MQTTPacket_read ret:%d",ret);
		return ret;
	}
	
	return 1;
}

int mqtt_send_subscribe(int sock,char *topic)
{
	unsigned char buf[200];
	int buflen = sizeof(buf);
	int msgid = 1,len,rc;
	int ret = -1;
	int req_qos = 0;
	
	/* subscribe */
	MQTTString topicString = MQTTString_initializer;
	topicString.cstring = topic;//"ff_test/test_topic1";
	
	len = MQTTSerialize_subscribe(buf, buflen, 0, msgid, 1, &topicString, &req_qos);

	
	rc = transport_sendPacketBuffer(sock, buf, len);
	
	log("%d,rc:%d\n",__LINE__,rc);
	if (MQTTPacket_read(buf, buflen, transport_getdata) == SUBACK) 	/* wait for suback */
	{
		unsigned short submsgid;
		int subcount;
		int granted_qos;

		//log("before MQTTDeserialize_suback");
		rc = MQTTDeserialize_suback(&submsgid, 1, &subcount, &granted_qos, buf, buflen);

		//log("after MQTTDeserialize_suback");

		
		log("%d,rc:%d\n",__LINE__,rc);
		
		if (granted_qos != 0)
		{
			log("granted qos != 0, %d\n", granted_qos);
			return ret;
		}
	}
	else
	{
		log("%d,MQTTPacket_read not SUBACK\n",__LINE__);
		return ret;
	}
	
	return 1;
}

int mqtt_send_publish(int sock,char* topic,char* payload,int dlen)
{
	unsigned char buf[4096]={0};
	int buflen = sizeof(buf);
	int len,rc;
	
	//char* payload = "pub msg...";

	MQTTString topicString = MQTTString_initializer;
	topicString.cstring = topic;//"ff_test/test_topic2";
	
	unsigned char retained = 0;//

	len = MQTTSerialize_publish(buf, buflen, 0, QOS_LEVEL, retained, 0, topicString, (unsigned char*)payload, dlen);
	rc = transport_sendPacketBuffer(sock, buf, len);
	//log("sock:%d,rc:%d\n",sock,rc);

	return rc;
}


