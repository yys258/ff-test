#include <sys/types.h>
#include <sys/socket.h>
#include <sys/epoll.h>

#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>

#include <openssl/md5.h>
#include <getopt.h>
#include "common.h"
#include "mosquitto.h"
#include "mosquitto_internal.h"
#include <sys/time.h>
#include "log.h"

extern struct list_head plc_list;
extern struct mosquitto *mosq_g;
static int messageId = 0;
int FF62532000562275_JETLINK_register(ct_t *ct, uint8_t *productId, uint8_t *deviceName, uint8_t *deviceId);
int FF62532000562275_JETLINK_unregister(ct_t *ct, uint8_t *productId, uint8_t *deviceName, uint8_t *deviceId);
void FF62532000562275_JETLINK_check_topo(ct_t *ct);
void FF62532000562275_JETLINK_Publish_Message_Proc(ct_t *ct, cJSON* root, const struct mosquitto_message *message);
int FF62532000562275_JETLINK_online(ct_t *ct, uint8_t *deviceId);
int FF62532000562275_JETLINK_offline(ct_t *ct, uint8_t *deviceId);

plc_data_node_t *FF62532000562275_JETLINK_plc_mgmt_get_elm(uint8_t *dataname, uint8_t *devaddr, uint8_t *set_name)
{
	plc_t *plc_elm;
	struct list_head *p_list;
	struct list_head *plc_q;
	list_for_each_safe(p_list, plc_q, &plc_list)
	{
		plc_elm = list_entry(p_list, plc_t, chn_node);

		plc_data_node_t *elm;
		struct list_head *list;
		struct list_head *q;

		list_for_each_safe(list, q, &plc_elm->plc_data_list)
		{
			elm = list_entry(list, plc_data_node_t, node);
			if(!strcmp(elm->devaddr_str, devaddr))
			{
				uint8_t name[300] = "";
				int i;
				for (i = 0; i < elm->cnt; i++)
				{
					if (elm->datatype == DATA_STRING || elm->cnt == 1)
					{
						sprintf(name, "%s", elm->portid);
					}
					else
					{
						sprintf(name, "%s%d", elm->portid, i + 1);
					}
					if (!strcmp(name, dataname))
					{
						sprintf(set_name, elm->devaddr_str);
						return elm;
					}
				}
			}
		}
	}
	return NULL;
}

/*子设备注册*/
int FF62532000562275_JETLINK_register(ct_t *ct, uint8_t *productId, uint8_t *deviceName, uint8_t *deviceId)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	uint8_t  connstat[48]="";
	sprintf(connstat, "connstat%d", ct->idx+1);
    if(nvram_match(connstat,"1"))
    {
		struct timeval tv;
		struct timezone tz;
		gettimeofday(&tv, &tz);
		uint8_t now_time[32] = "";
		int nowtime = time(0) - 28800;
		uint8_t messageId_s[32] = "";
		sprintf(messageId_s, "%d", rand());
		cJSON * root =  cJSON_CreateObject();
		sprintf(now_time, "%d%03d", nowtime, (tv.tv_usec/1000));
		cJSON_AddNstringToObject(root, "timestamp", now_time);
		cJSON_AddStringToObject(root, "messageId", messageId_s);
		cJSON_AddStringToObject(root, "deviceId", deviceId);
		cJSON * headers =  cJSON_CreateObject();
		cJSON_AddItemToObject(root, "headers", headers);
		cJSON_AddStringToObject(headers, "productId", productId);
		cJSON_AddStringToObject(headers, "deviceName", deviceName);
		cJSON * configuration =  cJSON_CreateObject();
		cJSON_AddItemToObject(headers, "configuration", configuration);
		cJSON_AddFalseToObject(configuration, "selfManageState");
		uint8_t *msg = NULL;
		msg = cJSON_Print(root);
		ret = strlen(msg);
		uint8_t totail_topic[256] = "";
		sprintf(totail_topic, "/%s/%s/child/%s/register", p->productId, p->clientid, deviceId);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
		PRINT_APP_TRACE(cJSON_Print(root), ret);
		result = mosquitto_publish(p->mosq, NULL, totail_topic, ret, msg, 1, false);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "result = %d\n", result);
		free(msg);
		cJSON_Delete(root);
		#if 0
		uint8_t check_topic[256] = "";
		sprintf(check_topic, "/%s/%s/child/%s/state-check", p->productId, p->clientid, deviceId);
		mosquitto_subscribe(p->mosq, NULL, check_topic, 1);
		#endif
    }
	else
	{
		result = -1;
	}
	usleep(MESSAGE_TRANS_DELAY);
	return result;
}
/*子设备注销*/
int FF62532000562275_JETLINK_unregister(ct_t *ct, uint8_t *productId, uint8_t *deviceName, uint8_t *deviceId)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	uint8_t  connstat[48]="";
	sprintf(connstat, "connstat%d", ct->idx+1);
    if(nvram_match(connstat,"1"))
    {
		struct timeval tv;
		struct timezone tz;
		gettimeofday(&tv, &tz);
		uint8_t now_time[32] = "";
		int nowtime = time(0) - 28800;
		uint8_t messageId_s[32] = "";
		sprintf(messageId_s, "%d", rand());
		cJSON * root =  cJSON_CreateObject();
		sprintf(now_time, "%d%03d", nowtime, (tv.tv_usec/1000));
		cJSON_AddNstringToObject(root, "timestamp", now_time);
		cJSON_AddStringToObject(root, "messageId", messageId_s);
		cJSON_AddStringToObject(root, "deviceId", deviceId);
		uint8_t *msg = NULL;
		msg = cJSON_Print(root);
		ret = strlen(msg);
		uint8_t totail_topic[256] = "";
		sprintf(totail_topic, "/%s/%s/child/%s/unregister", p->productId, p->clientid, deviceId);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
		PRINT_APP_TRACE(cJSON_Print(root), ret);
		result = mosquitto_publish(p->mosq, NULL, totail_topic, ret, msg, 1, false);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "result = %d\n", result);
		free(msg);
		cJSON_Delete(root);
    }
	else
	{
		result = -1;
	}
	usleep(MESSAGE_TRANS_DELAY);
	return result;
}
/*子设备上线*/
int FF62532000562275_JETLINK_online(ct_t *ct, uint8_t *deviceId)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "===\n");
	struct timeval tv;
	struct timezone tz;
	gettimeofday(&tv, &tz);
	uint8_t now_time[32] = "";
	int nowtime = time(0) - 28800;
	uint8_t messageId_s[32] = "";
	sprintf(messageId_s, "%d", rand());
	cJSON * root =  cJSON_CreateObject();
	sprintf(now_time, "%d%03d", nowtime, (tv.tv_usec/1000));
	cJSON_AddNstringToObject(root, "timestamp", now_time);
	cJSON_AddStringToObject(root, "messageId", messageId_s);
	cJSON_AddStringToObject(root, "deviceId", deviceId);
	uint8_t *msg = NULL;
	msg = cJSON_Print(root);
	ret = strlen(msg);
	uint8_t totail_topic[256] = "";
	sprintf(totail_topic, "/%s/%s/child/%s/online", p->productId, p->clientid, deviceId);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
	PRINT_APP_TRACE(cJSON_Print(root), ret);
	result = mosquitto_publish(p->mosq, NULL, totail_topic, ret, msg, 1, false);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "result = %d\n", result);
	free(msg);
	cJSON_Delete(root);
	usleep(MESSAGE_TRANS_DELAY);
	return result;
}
/*子设备离线*/
int FF62532000562275_JETLINK_offline(ct_t *ct, uint8_t *deviceId)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "===\n");
	struct timeval tv;
	struct timezone tz;
	gettimeofday(&tv, &tz);
	uint8_t now_time[32] = "";
	int nowtime = time(0) - 28800;
	uint8_t messageId_s[32] = "";
	sprintf(messageId_s, "%d", rand());
	cJSON * root =  cJSON_CreateObject();
	sprintf(now_time, "%d%03d", nowtime, (tv.tv_usec/1000));
	cJSON_AddNstringToObject(root, "timestamp", now_time);
	cJSON_AddStringToObject(root, "messageId", messageId_s);
	uint8_t *msg = NULL;
	msg = cJSON_Print(root);
	ret = strlen(msg);
	uint8_t totail_topic[256] = "";
	sprintf(totail_topic, "/%s/%s/child/%s/offline", p->productId, p->clientid, deviceId);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
	PRINT_APP_TRACE(cJSON_Print(root), ret);
	result = mosquitto_publish(p->mosq, NULL, totail_topic, ret, msg, 1, false);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "result = %d\n", result);
	free(msg);
	cJSON_Delete(root);
	usleep(MESSAGE_TRANS_DELAY);
	return result;
}

void FF62532000562275_JETLINK_check_topo(ct_t *ct)
{
	int ret = 0;
	ct_ali_iot_t *jet = ct->pa.mqtt_s.ali;
	int check_time = 0;
	char ali_subdev_check_cycle[64] = "";
	sprintf(ali_subdev_check_cycle, "ali_subdev_check_cycle%d", ct->idx+1);
	check_time = atoi(nvram_default_get(ali_subdev_check_cycle, "60")) - 3;
	sleep(3);
	time_t time_now;
    uint8_t connstat[48]="";
	sprintf(connstat, "connstat%d", ct->idx+1);
    if(nvram_match(connstat,"1"))
    {
        time(&time_now);
		time_now -= 28800;
    	if(time_now-jet->last_time_subcheck >= check_time)
    	{
    		jet->last_time_subcheck = time_now;
            plc_t *p_elm;
        	struct list_head *p_list;
        	struct list_head *p_q;
            int i = 0;
            list_for_each_safe(p_list, p_q, &plc_list) 
            {
        		p_elm = list_entry(p_list, plc_t, chn_node);
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "[p_elm->chn : %d]p_elm->toponode = %d\n", p_elm->chn, p_elm->toponode);
                for(i = 0; i < p_elm->toponode; i++)
                {
                	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "devaddr = %s\n", p_elm->subdev[i].devaddr);
                	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "productId = %s\n", p_elm->subdev[i].productKey);
		        	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "deviceName = %s\n", p_elm->subdev[i].deviceName);
					DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "deviceId = %s\n", p_elm->subdev[i].deviceSecret);
                    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "topodev[%d].enable = %d\n", i, jet->topodev[i].enable);
                    if(!jet->topodev[i].enable)
                    {
                        ret = FF62532000562275_JETLINK_register(ct, p_elm->subdev[i].productKey, p_elm->subdev[i].deviceName, p_elm->subdev[i].deviceSecret);
						if(ret >= 0)
						{
							jet->topodev[i].enable = 1;
							sprintf(jet->topodev[i].devaddr, "%s", p_elm->subdev[i].devaddr);
					        sprintf(jet->topodev[i].productKey, "%s", p_elm->subdev[i].productKey);
					    	sprintf(jet->topodev[i].deviceSecret, "%s", p_elm->subdev[i].deviceSecret);
					    	sprintf(jet->topodev[i].deviceName, "%s", p_elm->subdev[i].deviceName);
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "jet->topodev[%d].devaddr = %s\n", i, jet->topodev[i].devaddr);
							jet->toponode++;
						}
					}
					if(jet->topodev[i].enable)
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "productId = %s\n", p_elm->subdev[i].productKey);
						plc_data_node_t *elm;
			    		struct list_head *list;
			    		struct list_head *q;
						list_for_each_safe(list, q, &p_elm->plc_data_list)
			    		{
			    			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "time_now = %d\n", time_now);
			    			elm = list_entry(list, plc_data_node_t, node);
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "elm->acq_time = %d\n", elm->acq_time);
							if(time_now - elm->acq_time >= atoi(nvram_default_get("acq_byond_time", "300")))
			    			{
								if(jet->topodev[i].online)
								{
									DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "offline.\n");
									FF62532000562275_JETLINK_offline(ct, p_elm->subdev[i].deviceSecret);
									jet->topodev[i].online = 0;
								}
			    			}
			    			else
			    			{
								if(!jet->topodev[i].online)
								{
									DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "online.\n");
									FF62532000562275_JETLINK_online(ct, p_elm->subdev[i].deviceSecret);
									jet->topodev[i].online = 1;
								}
			    			}
						}
					}
                }
            }
    	}
	}
}
void FF62532000562275_JETLINK_GW_Periodic_Reporting(ct_t *ct)
{
    int i = 0, num = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
    ct_ali_iot_t *jet = ct->pa.mqtt_s.ali;
	plc_t *plc_elm;
	struct list_head *p_list;
	struct list_head *plc_q;

	list_for_each_safe(p_list, plc_q, &plc_list) 
	{
		plc_elm = list_entry(p_list, plc_t, chn_node);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "plc_elm->toponode = %d\n", plc_elm->toponode);
		for(num = 0; num < plc_elm->toponode; num++)
		{
			plc_data_node_t *elm;
			struct list_head *list;
			struct list_head *q;

			int result = 0, ret = 0;
			cJSON * root =  cJSON_CreateObject();
			cJSON * properties =  cJSON_CreateObject();
			cJSON_AddStringToObject(root, "deviceId", plc_elm->subdev[num].deviceSecret);
			cJSON_AddItemToObject(root, "properties", properties);
			
			list_for_each_safe(list, q, &plc_elm->plc_data_list) 
			{
				elm = list_entry(list, plc_data_node_t, node);
				/*DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "elm->devaddr_str = %s\n", elm->devaddr_str);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "jet->topodev[%d].devaddr = %s\n", num, jet->topodev[num].devaddr);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "elm->portid = %s\n", elm->portid);*/
				if(!strcmp(elm->devaddr_str, plc_elm->subdev[num].devaddr))
	    		{
					if(elm->rdwr == 2) continue;
					switch(elm->datatype)
					{
						case DATA_BIT:
						{
							if(1 == elm->cnt) 
							{	
								uint8_t ch = elm->databuf[0];
								uint8_t addr_num[DATA_ID_LEN+8]="";
								sprintf(addr_num,"%s", elm->portid);
								FF62532000562275_JETLINK_Calculation_Data(0, properties, elm->datatype, addr_num, ch, "");
							}
							else
							{
								int bitidx = get_regst_address(elm->startaddr, 0);
								for(i = bitidx; i < elm->cnt+bitidx; i++) 
								{
									uint8_t ch = get_bit(elm->databuf, i);
									uint8_t addr_num[DATA_ID_LEN+8]="";
									sprintf(addr_num ,"%s%d", elm->portid, i+1);
									FF62532000562275_JETLINK_Calculation_Data(0, properties, elm->datatype, addr_num, ch, "");
								}	
							}
							break;
						}
						case DATA_UINT8:
						{
							for(i = 0; i < elm->cnt; i++) 
							{
								uint8_t ch = elm->databuf[i];
								uint8_t addr_num[DATA_ID_LEN+8]="";
								if(1 == elm->cnt) 
								{
									sprintf(addr_num ,"%s", elm->portid);
								}
								else 
								{
									sprintf(addr_num ,"%s%d", elm->portid, i+1);
								}
								FF62532000562275_JETLINK_Calculation_Data(0, properties, elm->datatype, addr_num, ch, "");
							}
							break;
						}
						case DATA_INT16:
						case DATA_UINT16:
						{
							int offset = 0;
							for(i = 0; i < elm->cnt; i++) 
							{
								uint8_t addr_num[DATA_ID_LEN+8]="";
								if(1 == elm->cnt) 
								{
									sprintf(addr_num ,"%s", elm->portid);
								}
								else 
								{
									sprintf(addr_num ,"%s%d", elm->portid, i+1);
								}
								numcmp_t *numcmp = NULL;
								numcmp =  elm->numcmp;
								if(numcmp)
								{
									char outval[32]="";
									char dataval[256]="";
									char dataname[DATA_ID_LEN]="";
									common_get_node_value(i,  elm, dataname, dataval, 0);
									plc_mgmt_plc_val_compt(elm, dataval, outval);
									FF62532000562275_JETLINK_Calculation_Data(1, properties, DATA_STRING, addr_num, 0, outval);
								}
								else
								{
									if(DATA_INT16 == elm->datatype)
									{
										short int16 = 0;
										memcpy(&int16, &elm->databuf[offset], 2);
										offset+=2;
										int16 = htons(int16);	
										FF62532000562275_JETLINK_Calculation_Data(0, properties, elm->datatype, addr_num, int16, "");
									}
									else if(DATA_UINT16 == elm->datatype)
									{
										unsigned short uint16 = 0;
										memcpy(&uint16, &elm->databuf[offset], 2);
										offset+=2;
										uint16 = htons(uint16);	
										FF62532000562275_JETLINK_Calculation_Data(0, properties, elm->datatype, addr_num, uint16, "");
									}
								}
							}
							break;
						}
						case DATA_INT32:
						case DATA_UINT32:
						{
							int offset = 0;
							for(i = 0; i < elm->cnt; i++) 
							{
								uint8_t addr_num[DATA_ID_LEN+8]="";
								if(1 == elm->cnt) 
								{
									sprintf(addr_num ,"%s", elm->portid);
								}
								else 
								{
									sprintf(addr_num ,"%s%d", elm->portid, i+1);
								}
								numcmp_t *numcmp = NULL;
								numcmp =  elm->numcmp;
								if(numcmp)
								{
									char outval[32]="";
									char dataval[256]="";
									char dataname[DATA_ID_LEN]="";
									common_get_node_value(i,  elm, dataname, dataval, 0);
									plc_mgmt_plc_val_compt(elm, dataval, outval);
									FF62532000562275_JETLINK_Calculation_Data(1, properties, DATA_STRING, addr_num, 0, outval);
								}
								else
								{
									if(DATA_INT32 == elm->datatype)
									{
										int int32 = 0;
										memcpy(&int32, &elm->databuf[offset], 4);
										offset+=4;
										int32 = htonl(int32);	
										FF62532000562275_JETLINK_Calculation_Data(0, properties, elm->datatype, addr_num, int32, "");
									}
									else if(DATA_UINT32 == elm->datatype)
									{
										unsigned int uint32 = 0;
										memcpy(&uint32, &elm->databuf[offset], 4);
										offset+=4;
										uint32 = htonl(uint32);	
										FF62532000562275_JETLINK_Calculation_Data(0, properties, elm->datatype, addr_num, uint32, "");
									}
								}
							}
							break;
						}
						case DATA_FLOAT:
						{
							int offset = 0;
							for(i = 0; i < elm->cnt; i++) 
							{
								uint8_t addr_num[DATA_ID_LEN+8]="";
								if(1 == elm->cnt) 
								{
									sprintf(addr_num ,"%s", elm->portid);
								}
								else 
								{
									sprintf(addr_num ,"%s%d", elm->portid, i+1);
								}
								numcmp_t *numcmp = NULL;
								numcmp =  elm->numcmp;
								if(numcmp)
								{
									char outval[32]="";
									char dataval[256]="";
									char dataname[DATA_ID_LEN]="";
									common_get_node_value(i,  elm, dataname, dataval, 0);
									plc_mgmt_plc_val_compt(elm, dataval, outval);
									FF62532000562275_JETLINK_Calculation_Data(1, properties, DATA_STRING, addr_num, 0, outval);
								}
								else
								{
									long int flt32 = 0;
									memcpy(&flt32, &elm->databuf[offset], 4);
									offset+=4;
									flt32 = htonl(flt32);
									FF62532000562275_JETLINK_Calculation_Data(0, properties, elm->datatype, addr_num, flt32, "");
								}
							}
							break;
						}
						case DATA_FLOAT_64:
						{
							int offset = 0;
							for(i = 0; i < elm->cnt; i++) 
							{
								uint8_t addr_num[DATA_ID_LEN+8]="";
								if(1 == elm->cnt) 
								{
									sprintf(addr_num ,"%s", elm->portid);
								}
								else 
								{
									sprintf(addr_num ,"%s%d", elm->portid, i+1);
								}
								double flt64 = 0;
								memcpy(&flt64, &elm->databuf[offset], 8);
								offset+=8;
								numcmp_t *numcmp = NULL;
								numcmp =  elm->numcmp;
								if(numcmp)
								{
									char outval[32]="";
									char dataval[256]="";
									char dataname[DATA_ID_LEN]="";
									common_get_node_value(i,  elm, dataname, dataval, 0);
									plc_mgmt_plc_val_compt(elm, dataval, outval);
									FF62532000562275_JETLINK_Calculation_Data(1, properties, DATA_STRING, addr_num, 0, outval);
								}
								else
								{
									uint8_t value[64] = "";
									sprintf(value, "%llf", flt64);
									FF62532000562275_JETLINK_Calculation_Data(0, properties, elm->datatype, addr_num, 0, value);
								}
							}
							break;
						}
						case DATA_STRING:
						case DATA_BCD16:
						case DATA_BCD32:
						case DATA_HEX_16:
						case DATA_HEX_32:
						case DATA_BINARY_16:
						case DATA_BINARY_32:
						{
							int offset = 0;
							uint8_t addr_num[DATA_ID_LEN+8]="", value[1024] = "";
							sprintf(addr_num ,"%s", elm->portid);
							numcmp_t *numcmp = NULL;
							numcmp =  elm->numcmp;
							if(numcmp)
							{
								char outval[32]="";
								char dataval[256]="";
								char dataname[DATA_ID_LEN]="";
								common_get_node_value(i,  elm, dataname, dataval, 0);
								plc_mgmt_plc_val_compt(elm, dataval, outval);
								FF62532000562275_JETLINK_Calculation_Data(1, properties, DATA_STRING, addr_num, 0, outval);
							}
							else
							{
								memcpy(value, &elm->databuf[offset], elm->datalen);
								APP_DUMP_BUFFER(elm->datalen, value);
								FF62532000562275_JETLINK_Calculation_Data(0, properties, elm->datatype, addr_num, 0, value);
							}
						}
					}
				}
			}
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
				int z = 0, flag = 0;
				for(z; z < jet->toponode; z++)
				{
			 		if(!strcmp(jet->topodev[z].devaddr, plc_elm->subdev[num].devaddr)
						&& !strcmp(jet->topodev[z].productKey, plc_elm->subdev[num].productKey)
						&& !strcmp(jet->topodev[z].deviceName, plc_elm->subdev[num].deviceName)
						&& !strcmp(jet->topodev[z].deviceSecret, plc_elm->subdev[num].deviceSecret))
		 			{
		 				if(jet->topodev[num].enable == 1 && jet->topodev[num].online == 1)
	 					{
	 						flag = 1;
							break;
	 					}
		 			}
				}
				if(flag)
				{
					uint8_t *msg = NULL;
					msg = cJSON_Print(root);
					ret = strlen(msg);
					uint8_t totail_topic[256] = "";
					sprintf(totail_topic, "/%s/%s/child/%s/properties/report", p->productId, p->clientid, plc_elm->subdev[num].deviceSecret);
					DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
					PRINT_APP_TRACE(cJSON_Print(root), ret);
					result = mosquitto_publish(p->mosq, NULL, totail_topic, ret, msg, 1, false);
					DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "result = %d\n", result);
					free(msg);
				}
				else
				{
					if(1 == p->datastore) 
					{
						uint8_t *msg = cJSON_PrintUnformatted(root);
						common_history_msg_store(ct, msg);
						free(msg);
					}
				}
			}
			cJSON_Delete(root);
		}
	}
}
/*平台下发断开子设备连接*/
int FF62532000562275_JETLINK_disconnect(ct_t *ct, cJSON* root, uint8_t *productId_s, uint8_t *deviceName_s, uint8_t *deviceId_s)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* headers = cJSON_GetObjectItem(root, "headers");
	if(headers == NULL || headers->type != cJSON_Object)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "headers parse error!\n");
		return;
	}
	else
	{
		cJSON* deviceName = cJSON_GetObjectItem(headers, "deviceName");
		if(deviceName == NULL || deviceName->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "deviceName parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceName - %s\n", deviceName->valuestring);
		}
		cJSON* productId = cJSON_GetObjectItem(headers, "productId");
		if(productId == NULL || productId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "productId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nproductId - %s\n", productId->valuestring);
		}
		cJSON* messageId = cJSON_GetObjectItem(root, "messageId");
		if(messageId == NULL || messageId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "messageId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmessageId - %s\n", messageId->valuestring);
		}
		cJSON* deviceId = cJSON_GetObjectItem(root, "deviceId");
		if(deviceId == NULL || deviceId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "deviceId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceId - %s\n", deviceId->valuestring);
		}
		cJSON* messageType = cJSON_GetObjectItem(root, "messageType");
		if(messageType == NULL || messageType->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "messageType parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmessageType - %s\n", messageType->valuestring);
		}
		if(!strcmp(messageType->valuestring, "DISCONNECT"))
		{
			if(!strcmp(productId->valuestring, productId_s)
				&& !strcmp(deviceName->valuestring, deviceName_s)
				&& !strcmp(deviceId->valuestring, deviceId_s))
			{
				struct timeval tv;
				struct timezone tz;
				gettimeofday(&tv, &tz);
				uint8_t now_time[32] = "";
				int nowtime = time(0) - 28800;
				cJSON * reply =  cJSON_CreateObject();
				sprintf(now_time, "%d%03d", nowtime, (tv.tv_usec/1000));
				cJSON_AddStringToObject(reply, "deviceId", deviceId_s);
				cJSON_AddStringToObject(reply, "messageId", messageId->valuestring);
				cJSON_AddNstringToObject(reply, "timestamp", now_time);
				uint8_t *msg = NULL;
				msg = cJSON_Print(root);
				ret = strlen(msg);
				uint8_t totail_topic[256] = "";
				sprintf(totail_topic, "/%s/%s/child/%s/disconnect/reply", p->productId, p->clientid, deviceId_s);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
				PRINT_APP_TRACE(cJSON_Print(reply), ret);
				result = mosquitto_publish(p->mosq, NULL, totail_topic, ret, msg, 1, false);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "result = %d\n", result);
				free(msg);
				cJSON_Delete(reply);
				FF62532000562275_JETLINK_offline(ct, deviceId_s);
				result = 1;
			}
		}
	}
	return result;
}
/*平台下发状态检查*/
int FF62532000562275_JETLINK_state_check(ct_t *ct, cJSON* root, uint8_t *productId_s, uint8_t *deviceName_s, uint8_t *deviceId_s, int online)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* headers = cJSON_GetObjectItem(root, "headers");
	if(headers == NULL || headers->type != cJSON_Object)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "headers parse error!\n");
		return;
	}
	else
	{
		cJSON* deviceName = cJSON_GetObjectItem(headers, "deviceName");
		if(deviceName == NULL || deviceName->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "deviceName parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceName - %s\n", deviceName->valuestring);
		}
		cJSON* productId = cJSON_GetObjectItem(headers, "productId");
		if(productId == NULL || productId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "productId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nproductId - %s\n", productId->valuestring);
		}
		cJSON* messageId = cJSON_GetObjectItem(root, "messageId");
		if(messageId == NULL || messageId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "messageId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmessageId - %s\n", messageId->valuestring);
		}
		cJSON* deviceId = cJSON_GetObjectItem(root, "deviceId");
		if(deviceId == NULL || deviceId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "deviceId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceId - %s\n", deviceId->valuestring);
		}
		cJSON* messageType = cJSON_GetObjectItem(root, "messageType");
		if(messageType == NULL || messageType->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "messageType parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmessageType - %s\n", messageType->valuestring);
		}
		if(!strcmp(messageType->valuestring, "STATE_CHECK"))
		{
			if(!strcmp(productId->valuestring, productId_s)
				&& !strcmp(deviceName->valuestring, deviceName_s)
				&& !strcmp(deviceId->valuestring, deviceId_s))
			{
				struct timeval tv;
				struct timezone tz;
				gettimeofday(&tv, &tz);
				uint8_t now_time[32] = "";
				int nowtime = time(0) - 28800;
				cJSON * reply =  cJSON_CreateObject();
				sprintf(now_time, "%d%03d", nowtime, (tv.tv_usec/1000));
				cJSON_AddStringToObject(reply, "deviceId", deviceId_s);
				cJSON_AddStringToObject(reply, "messageId", messageId->valuestring);
				cJSON_AddNstringToObject(reply, "timestamp", now_time);
				if(online)
				{
					cJSON_AddNumberToObject(reply, "state", 1);
				}
				else
				{
					cJSON_AddNumberToObject(reply, "state", -1);
				}
				uint8_t *msg = NULL;
				msg = cJSON_Print(root);
				ret = strlen(msg);
				uint8_t totail_topic[256] = "";
				sprintf(totail_topic, "/%s/%s/child/%s/state-check/reply", p->productId, p->clientid, deviceId_s);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
				PRINT_APP_TRACE(cJSON_Print(reply), ret);
				result = mosquitto_publish(p->mosq, NULL, totail_topic, ret, msg, 1, false);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "result = %d\n", result);
				free(msg);
				cJSON_Delete(reply);
			}
		}
	}
	return result;
}
/*读取子设备属性*/
int FF62532000562275_JETLINK_subdev_read(ct_t *ct, cJSON* root, uint8_t *productId_s, uint8_t *deviceName_s, uint8_t *deviceId_s, uint8_t *devaddr_s)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* headers = cJSON_GetObjectItem(root, "headers");
	if(headers == NULL || headers->type != cJSON_Object)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "headers parse error!\n");
		return;
	}
	else
	{
		cJSON* deviceName = cJSON_GetObjectItem(headers, "deviceName");
		if(deviceName == NULL || deviceName->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "deviceName parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceName - %s\n", deviceName->valuestring);
		}
		cJSON* productId = cJSON_GetObjectItem(headers, "productId");
		if(productId == NULL || productId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "productId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nproductId - %s\n", productId->valuestring);
		}
		cJSON* messageId = cJSON_GetObjectItem(root, "messageId");
		if(messageId == NULL || messageId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "messageId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmessageId - %s\n", messageId->valuestring);
		}
		cJSON* deviceId = cJSON_GetObjectItem(root, "deviceId");
		if(deviceId == NULL || deviceId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "deviceId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceId - %s\n", deviceId->valuestring);
		}
		cJSON* messageType = cJSON_GetObjectItem(root, "messageType");
		if(messageType == NULL || messageType->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "messageType parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmessageType - %s\n", messageType->valuestring);
		}
		if(!strcmp(messageType->valuestring, "READ_PROPERTY"))
		{
			if(!strcmp(productId->valuestring, productId_s)
				&& !strcmp(deviceName->valuestring, deviceName_s)
				&& !strcmp(deviceId->valuestring, deviceId_s))
			{
				int flag = 1;
				cJSON * properties_rep =  cJSON_CreateObject();
				cJSON* properties = cJSON_GetObjectItem(root, "properties");
				if(properties == NULL || properties->type != cJSON_Array) 
				{
					DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "properties error, exit!!!\n");
				}
				else
				{
					for(int i = 0; i < cJSON_GetArraySize(properties); i++)
					{
					    cJSON *item = cJSON_GetArrayItem(properties, i);   
						if(cJSON_String == item->type)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "item->valuestring = %s\n", item->valuestring);
							uint8_t set_name[128] = "";
							plc_data_node_t *elm = FF62532000562275_JETLINK_plc_mgmt_get_elm(item->valuestring, devaddr_s, set_name);
							switch(elm->datatype)
							{
								case DATA_BIT:
								case DATA_UINT8:
								{
									uint8_t ch = elm->databuf[0];
									uint8_t outval[32]="";
									sprintf(outval, "%d", ch);
									cJSON_AddNstringToObject(properties_rep, item->valuestring, outval);
									flag = 0;
									break;
								}
								case DATA_INT16:
								case DATA_UINT16:
								{
									numcmp_t *numcmp = NULL;
									numcmp =  elm->numcmp;
									uint8_t outval[32]="";
									if(numcmp)
									{
										uint8_t dataval[256]="";
										uint8_t dataname[DATA_ID_LEN]="";
										common_get_node_value(0,  elm, dataname, dataval, 0);
										plc_mgmt_plc_val_compt(elm, dataval, outval);
									}
									else
									{
										if(DATA_INT16 == elm->datatype)
										{
											short int16 = 0;
											memcpy(&int16, &elm->databuf[0], 2);
											int16 = htons(int16);	
											sprintf(outval, "%d", int16);
										}
										else if(DATA_UINT16 == elm->datatype)
										{
											unsigned short uint16 = 0;
											memcpy(&uint16, &elm->databuf[0], 2);
											uint16 = htons(uint16);	
											sprintf(outval, "%d", uint16);
										}
									}
									cJSON_AddNstringToObject(properties_rep, item->valuestring, outval);
									flag = 0;
									break;
								}
								case DATA_INT32:
								case DATA_UINT32:
								{
									numcmp_t *numcmp = NULL;
									numcmp =  elm->numcmp;
									uint8_t outval[32]="";
									if(numcmp)
									{
										uint8_t dataval[256]="";
										uint8_t dataname[DATA_ID_LEN]="";
										common_get_node_value(i,  elm, dataname, dataval, 0);
										plc_mgmt_plc_val_compt(elm, dataval, outval);
									}
									else
									{
										if(DATA_INT32 == elm->datatype)
										{
											int int32 = 0;
											memcpy(&int32, &elm->databuf[0], 4);
											int32 = htonl(int32);	
											sprintf(outval, "%d", int32);
										}
										else if(DATA_UINT32 == elm->datatype)
										{
											unsigned int uint32 = 0;
											memcpy(&uint32, &elm->databuf[0], 4);
											uint32 = htonl(uint32);	
											sprintf(outval, "%d", uint32);
										}
									}
									cJSON_AddNstringToObject(properties_rep, item->valuestring, outval);
									flag = 0;
									break;
								}
								case DATA_FLOAT:
								{
									numcmp_t *numcmp = NULL;
									numcmp =  elm->numcmp;
									uint8_t outval[32]="";
									if(numcmp)
									{
										uint8_t dataval[256]="";
										uint8_t dataname[DATA_ID_LEN]="";
										common_get_node_value(i,  elm, dataname, dataval, 0);
										plc_mgmt_plc_val_compt(elm, dataval, outval);
									}
									else
									{
										long int flt32 = 0;
										memcpy(&flt32, &elm->databuf[0], 4);
										flt32 = htonl(flt32);
										unsigned int a = flt32;
										float *f = &a;
										sprintf(outval, "%f", *f);
									}
									cJSON_AddNstringToObject(properties_rep, item->valuestring, outval);
									flag = 0;
									break;
								}
								case DATA_FLOAT_64:
								{
									double flt64 = 0;
									memcpy(&flt64, &elm->databuf[0], 8);
									numcmp_t *numcmp = NULL;
									numcmp =  elm->numcmp;
									uint8_t outval[64]="";
									if(numcmp)
									{
										uint8_t dataval[256]="";
										uint8_t dataname[DATA_ID_LEN]="";
										common_get_node_value(i,  elm, dataname, dataval, 0);
										plc_mgmt_plc_val_compt(elm, dataval, outval);
									}
									else
									{
										sprintf(outval, "%llf", flt64);
									}
									cJSON_AddNstringToObject(properties_rep, item->valuestring, outval);
									flag = 0;
									break;
								}
								case DATA_STRING:
								case DATA_BCD16:
								case DATA_BCD32:
								case DATA_HEX_16:
								case DATA_HEX_32:
								case DATA_BINARY_16:
								case DATA_BINARY_32:
								{
									numcmp_t *numcmp = NULL;
									numcmp =  elm->numcmp;
									uint8_t outval[64]="";
									if(numcmp)
									{
										uint8_t dataval[256]="";
										uint8_t dataname[DATA_ID_LEN]="";
										common_get_node_value(i,  elm, dataname, dataval, 0);
										plc_mgmt_plc_val_compt(elm, dataval, outval);
									}
									else
									{
										memcpy(outval, &elm->databuf[0], elm->datalen);
									}
									cJSON_AddStringToObject(properties_rep, item->valuestring, outval);
									flag = 0;
									break;
								}
							}
						}
					}
				}
				struct timeval tv;
				struct timezone tz;
				gettimeofday(&tv, &tz);
				uint8_t now_time[32] = "";
				int nowtime = time(0) - 28800;
				cJSON * reply =  cJSON_CreateObject();
				sprintf(now_time, "%d%03d", nowtime, (tv.tv_usec/1000));
				cJSON_AddNstringToObject(reply, "timestamp", now_time);
				cJSON_AddStringToObject(reply, "messageId", messageId->valuestring);
				cJSON_AddItemToObject(reply, "properties", properties_rep);
				cJSON_AddStringToObject(reply, "deviceId", deviceId_s);
				if(flag)
				{
					cJSON_AddFalseToObject(reply, "success");
					cJSON_AddStringToObject(reply, "code", "-1");
					cJSON_AddStringToObject(reply, "message", "read param error");
				}
				else
				{
					cJSON_AddTrueToObject(reply, "success");
				}
				uint8_t *msg = NULL;
				msg = cJSON_Print(reply);
				ret = strlen(msg);
				uint8_t totail_topic[256] = "";
				sprintf(totail_topic, "/%s/%s/child/%s/properties/read/reply", p->productId, p->clientid, deviceId_s);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
				PRINT_APP_TRACE(cJSON_Print(reply), ret);
				result = mosquitto_publish(p->mosq, NULL, totail_topic, ret, msg, 1, false);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "result = %d\n", result);
				free(msg);
				cJSON_Delete(reply);
			}
		}
	}
	return result;
}

/*修改子设备属性*/
int FF62532000562275_JETLINK_subdev_write(ct_t *ct, cJSON* root, uint8_t *productId_s, uint8_t *deviceName_s, uint8_t *deviceId_s, uint8_t *devaddr_s)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* headers = cJSON_GetObjectItem(root, "headers");
	if(headers == NULL || headers->type != cJSON_Object)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "headers parse error!\n");
		return;
	}
	else
	{
		cJSON* deviceName = cJSON_GetObjectItem(headers, "deviceName");
		if(deviceName == NULL || deviceName->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "deviceName parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceName - %s\n", deviceName->valuestring);
		}
		cJSON* productId = cJSON_GetObjectItem(headers, "productId");
		if(productId == NULL || productId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "productId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nproductId - %s\n", productId->valuestring);
		}
		cJSON* messageId = cJSON_GetObjectItem(root, "messageId");
		if(messageId == NULL || messageId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "messageId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmessageId - %s\n", messageId->valuestring);
		}
		cJSON* deviceId = cJSON_GetObjectItem(root, "deviceId");
		if(deviceId == NULL || deviceId->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "deviceId parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceId - %s\n", deviceId->valuestring);
		}
		cJSON* messageType = cJSON_GetObjectItem(root, "messageType");
		if(messageType == NULL || messageType->type != cJSON_String)
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "messageType parse error!\n");
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmessageType - %s\n", messageType->valuestring);
		}
		if(!strcmp(messageType->valuestring, "WRITE_PROPERTY"))
		{
			if(!strcmp(productId->valuestring, productId_s)
				&& !strcmp(deviceName->valuestring, deviceName_s)
				&& !strcmp(deviceId->valuestring, deviceId_s))
			{
				int flag = 0;
				cJSON * properties_rep =  cJSON_CreateObject();
				cJSON* properties = cJSON_GetObjectItem(root, "properties");
				if(properties == NULL || properties->type != cJSON_Object) 
				{
					DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "properties error, exit!!!\n");
				}
				else
				{
					for(int i = 0; i < cJSON_GetArraySize(properties); i++) 
				    {
				        cJSON *item = cJSON_GetArrayItem(properties, i);   
						if(cJSON_Number == item->type)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%f\n", item->valueint);
							uint8_t set_val[64] = "";
							sprintf(set_val, "%ld", item->valueint);
							uint8_t set_name[128] = "";
							FF62532000562275_JETLINK_plc_mgmt_get_elm(item->string, devaddr_s, set_name);
							if(strlen(set_name) > 0)
							{
								DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "item->string = %s, set_name = %s\n", item->string, set_name);
				                if(!ali_iot_writelist_insert(set_name, item->string, set_val)) 
								{
									DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_DEBUG, "mqtt set %s fail\n", item->string);
									flag = 1;
								}
							}
							else
							{
								flag = 1;
							}
							cJSON_AddNstringToObject(properties_rep, item->string, set_val);
						}
						else if(cJSON_Double == item->type)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%f\n", item->valuedouble);
							uint8_t set_val[64] = "";
							sprintf(set_val, "%f", item->valuedouble);
							uint8_t set_name[128] = "";
							FF62532000562275_JETLINK_plc_mgmt_get_elm(item->string, devaddr_s, set_name);
							if(strlen(set_name) > 0)
							{
								DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "item->string = %s, set_name = %s\n", item->string, set_name);
								if(!ali_iot_writelist_insert(set_name, item->string, set_val))
								{
									DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_DEBUG, "mqtt set %s fail\n", item->string);
									flag = 1;
								}
							}
							else
							{
								flag = 1;
							}
							cJSON_AddNstringToObject(properties_rep, item->string, set_val);
						}
				    }
				}
				struct timeval tv;
				struct timezone tz;
				gettimeofday(&tv, &tz);
				uint8_t now_time[32] = "";
				int nowtime = time(0) - 28800;
				cJSON * reply =  cJSON_CreateObject();
				sprintf(now_time, "%d%03d", nowtime, (tv.tv_usec/1000));
				cJSON_AddStringToObject(reply, "deviceId", deviceId_s);
				cJSON_AddStringToObject(reply, "messageId", messageId->valuestring);
				cJSON_AddNstringToObject(reply, "timestamp", now_time);
				cJSON_AddItemToObject(reply, "properties", properties_rep);
				if(flag)
				{
					cJSON_AddFalseToObject(reply, "success");
				}
				else
				{
					cJSON_AddTrueToObject(reply, "success");
				}
				uint8_t *msg = NULL;
				msg = cJSON_Print(root);
				ret = strlen(msg);
				uint8_t totail_topic[256] = "";
				sprintf(totail_topic, "/%s/%s/child/%s/properties/write/reply", p->productId, p->clientid, deviceId_s);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
				PRINT_APP_TRACE(cJSON_Print(reply), ret);
				result = mosquitto_publish(p->mosq, NULL, totail_topic, ret, msg, 1, false);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "result = %d\n", result);
				free(msg);
				cJSON_Delete(reply);
			}
		}
	}
	return result;
}

void FF62532000562275_JETLINK_Publish_Message_Proc(ct_t *ct, cJSON* root, const struct mosquitto_message *message)
{
    int i = 0, num = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
    ct_ali_iot_t *jet = ct->pa.mqtt_s.ali;
	DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "root = %s\n", cJSON_Print(root));
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "jet->toponode = %d\n", jet->toponode);

	for(num = 0; num < jet->toponode; num++)
    {
	    if(jet->topodev[num].enable == 1 && jet->topodev[num].online == 1)
    	{
    		uint8_t disconnect_topic[256] = "";
			sprintf(disconnect_topic, "/%s/%s/child/%s/disconnect", p->productId, p->clientid, jet->topodev[num].deviceSecret);
			if(!strcmp(message->topic, disconnect_topic))
			{
				int ret = FF62532000562275_JETLINK_disconnect(ct, root, jet->topodev[num].productKey, jet->topodev[num].deviceName, jet->topodev[num].deviceSecret);
				if(ret)
				{
					jet->topodev[num].online = 0;
				}
			}
	    }
		uint8_t state_check_topic[256] = "";
		sprintf(state_check_topic, "/%s/%s/child/%s/state-check", p->productId, p->clientid, jet->topodev[num].deviceSecret);
		if(!strcmp(message->topic, state_check_topic))
		{
			FF62532000562275_JETLINK_state_check(ct, root, jet->topodev[num].productKey, jet->topodev[num].deviceName, jet->topodev[num].deviceSecret, jet->topodev[num].online);
		}
		if(!list_empty(&plc_list)) 
		{
			uint8_t read_topic[256] = "";
			sprintf(read_topic, "/%s/%s/child/%s/properties/read", p->productId, p->clientid, jet->topodev[num].deviceSecret);
			if(!strcmp(message->topic, read_topic))
			{
				FF62532000562275_JETLINK_subdev_read(ct, root, jet->topodev[num].productKey, jet->topodev[num].deviceName, jet->topodev[num].deviceSecret, jet->topodev[num].devaddr);
			}
			uint8_t write_topic[256] = "";
			sprintf(write_topic, "/%s/%s/child/%s/properties/write", p->productId, p->clientid, jet->topodev[num].deviceSecret);
			if(!strcmp(message->topic, write_topic))
			{
				FF62532000562275_JETLINK_subdev_write(ct, root, jet->topodev[num].productKey, jet->topodev[num].deviceName, jet->topodev[num].deviceSecret, jet->topodev[num].devaddr);
			}
		}
	}
}

int FF62532000562275_JETLINK_history_data_send(ct_t *ct)
{
	int i = 0, num = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	uint8_t connect_type[128] = "";
    sprintf(connect_type, "connect_type%d", ct->idx+1);
    if(nvram_match(connect_type, "1"))
    {
    	cJSON* root = cJSON_Parse(p->history_data.data);
		if(root == NULL)
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Error before: [%s]\n", cJSON_GetErrorPtr());
		}
		else
		{
	    	cJSON* deviceId = cJSON_GetObjectItem(root, "deviceId");
			if(deviceId == NULL || deviceId->type != cJSON_String)
			{
				DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "deviceId parse error!\n");
				return;
			}
			else
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "deviceId->valuestring = %s\n", deviceId->valuestring);
				uint8_t subdev_topic[256] = "";
				sprintf(subdev_topic, "/%s/%s/child/%s/properties/report", p->productId, p->clientid, deviceId->valuestring);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "subdev_topic = %s\n", subdev_topic);
				mosquitto_publish(p->mosq, NULL, subdev_topic, p->history_data.datalen, p->history_data.data, 1, false);
			}
		}
		cJSON_Delete(root);
    }
	else
	{
		uint8_t totail_topic[256] = "";
		sprintf(totail_topic, "/%s/%s/properties/report", p->productId, p->clientid);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "totail_topic = %s\n", totail_topic);
		mosquitto_publish(p->mosq, NULL, totail_topic, p->history_data.datalen, p->history_data.data, 1, false);
	}
}

