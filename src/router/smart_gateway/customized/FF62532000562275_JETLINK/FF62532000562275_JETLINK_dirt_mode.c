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

FF62532000562275_JETLINK_get_token(uint8_t *secureId, uint8_t *now_time, uint8_t *secureKey, uint8_t *token)
{
	uint8_t lpbuf[1024] = "";
	sprintf(lpbuf, "%s|%s|%s", secureId, now_time, secureKey);
	uint8_t hmacsharesult[100] = "";
	uint8_t digest[256];
	MD5_CTX ctx;
	MD5_Init(&ctx);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "lpbuf = %s,%d\n", lpbuf,strlen(lpbuf));
	MD5_Update(&ctx, lpbuf, strlen(lpbuf));
	MD5_Final(digest, &ctx);
	for(int i = 0; i < strlen(digest); i+=2)
	{
		sprintf(token+i*2, "%02x%02x", digest[i]&0xFF,digest[i+1]&0xFF);
	}
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "token = %s\n", token);
}

int FF62532000562275_JETLINK_Data_Message_Send(ct_t *ct, cJSON * root)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	ct_ali_iot_t *ali = ct->pa.mqtt_s.ali;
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
		uint8_t *msg = cJSON_Print(root);
		ret = strlen(msg);
		PRINT_APP_TRACE(msg, ret);
		uint8_t totail_topic[256] = "";
		sprintf(totail_topic, "/%s/%s/properties/report", p->productId, p->clientid);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
		result = mosquitto_publish(p->mosq, NULL, totail_topic, ret, msg, 1, false);
		free(msg);
		usleep(MESSAGE_TRANS_DELAY);
	}
	return result;
}
void FF62532000562275_JETLINK_Calculation_Data(int mode, cJSON *root, uint8_t type, uint8_t *dataname, int dataval, uint8_t *datastr)
{
	if(mode)
	{
		cJSON_AddNstringToObject(root, dataname, datastr);
	}
	else
	{
		if(type == DATA_BIT || type == DATA_UINT8 || type == DATA_INT16 || type == DATA_UINT16 || type == DATA_INT32 || type == DATA_UINT32) 
		{
			if(type == DATA_INT16) 
			{
				unsigned short datv = dataval;
				if(datv&0x8000) 
				{
					datv = ~datv+1;
					cJSON_AddNumberToObject(root, dataname, -datv);
				}
				else 
				{
					cJSON_AddNumberToObject(root, dataname, dataval);
				}
			}
			else if(type == DATA_BIT) 
			{
				if(dataval == 0x81) 
				{
					cJSON_AddNumberToObject(root, dataname, 1);
				}
				else if(dataval == 0x80) 
				{
					cJSON_AddNumberToObject(root, dataname, 0);
				}
				else if(dataval > 0x00) 
				{
					cJSON_AddNumberToObject(root, dataname, 1);
				}
				else 
				{
					cJSON_AddNumberToObject(root, dataname, 0);
				}
			}
			else 
			{
				cJSON_AddNumberToObject(root, dataname, dataval);
			}
		}
		else if(type == DATA_FLOAT)
		{
			unsigned int a = dataval;
			float *f = &a;
			cJSON_AddNumberToObject(root, dataname, *f);
		}
		else if(type == DATA_FLOAT_64)
		{
			cJSON_AddNstringToObject(root, dataname, datastr);
		}
		else if(type == DATA_STRING)
		{
			cJSON_AddStringToObject(root, dataname, datastr);
		}
		else if(type == DATA_BCD16 || type == DATA_BCD32)
		{
			int len = 2;
			uint8_t tmpbuf[128]="";
			uint8_t *pRet = tmpbuf;
			uint8_t databuf[5] = "";
			if(type == DATA_BCD32) 
			{
				memcpy(databuf, datastr, 4);
				len = 4;
			}
			else 
			{
				len = 2;
				databuf[0] = datastr[1];
				databuf[1] = datastr[0];
			}
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "datastr:");
			SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, len, datastr);
			int r = 0, i = 0;
			for(i = 0; i < len; i++) 
			{
				r += sprintf(pRet+r, "%X%X", databuf[len-1-i]>>4, databuf[len-1-i]&0x0F);
			}
			cJSON_AddStringToObject(root, dataname, pRet);
		}
		else if(type == DATA_HEX_16 || type == DATA_HEX_32) 
		{
			int len = 2;
			uint8_t tmpbuf[128]="";
			uint8_t *pRet = tmpbuf;
			uint8_t databuf[5] = "";
			if(type == DATA_HEX_32) 
			{
				memcpy(databuf, datastr, 4);
				len = 4;
			}
			else 
			{
				len = 2;
				databuf[0] = datastr[1];
				databuf[1] = datastr[0];
			}
			int r = 0, i = 0;
			for(i = 0; i < len; i++) 
			{
				r += sprintf(pRet+r, "%02X", databuf[i]);
			}
			cJSON_AddStringToObject(root, dataname, pRet);
		}
		else if(type == DATA_BINARY_16 || type == DATA_BINARY_32) 
		{
			int len = 2;
			uint8_t tmpbuf[128] = "";
			uint8_t *pRet = tmpbuf;
			uint8_t databuf[5] = "";
			if(type == DATA_BINARY_32)
			{
				memcpy(databuf, datastr, 4);
				len = 4;
			}
			else 
			{
				len = 2;
				databuf[0]=datastr[1];
				databuf[1]=datastr[0];
			}
			int idx = 0, i = 0;
			for(i = 0; i < len; i++)
			{
				int j = 0;
				for(j = 0; j < 8; j++)
				{
					uint8_t ch;
					ch = get_bit(&databuf[i], 7-j);
					if(ch == 1) 
					{
						pRet[idx++] = '1';
					}
					else 
					{
					 	pRet[idx++] = '0';
					}
				}
			}
			cJSON_AddStringToObject(root, dataname, pRet);
		}
	}
}

int FF62532000562275_JETLINK_Device_Data_Message_Reply(ct_t *ct, cJSON * root)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	int i = 0, ret = 0, node_num = 0;
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;
	char maxnode_str[48]="";
	sprintf(maxnode_str, "maxnode%d", ct->idx+1);
	int maxnode = atoi(nvram_default_get(maxnode_str, "200"));
	cJSON * properties =  cJSON_CreateObject();
	cJSON_AddStringToObject(root, "deviceId", p->secureId);
	cJSON_AddItemToObject(root, "properties", properties);	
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
						uint8_t *msg = cJSON_Print(root);
						ret = strlen(msg);
						if(node_num >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							FF62532000562275_JETLINK_Data_Message_Send(ct, root);
							ret = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							properties =  cJSON_CreateObject();
							cJSON_AddStringToObject(root, "deviceId", p->secureId);
							cJSON_AddItemToObject(root, "properties", properties);	
							node_num = 0;
						}
						node_num++;
						free(msg);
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
							uint8_t *msg = cJSON_Print(root);
							ret = strlen(msg);
							if(node_num >= maxnode || ret >= MESSAGE_MAXLEN) 
							{
								FF62532000562275_JETLINK_Data_Message_Send(ct, root);
								ret = 0;
								cJSON_Delete(root);
								root =  cJSON_CreateObject();
								properties =  cJSON_CreateObject();
								cJSON_AddStringToObject(root, "deviceId", p->secureId);
								cJSON_AddItemToObject(root, "properties", properties);	
								node_num = 0;
							}
							node_num++;
							free(msg);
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
						uint8_t *msg = cJSON_Print(root);
						ret = strlen(msg);
						if(node_num >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							FF62532000562275_JETLINK_Data_Message_Send(ct, root);
							ret = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							properties =  cJSON_CreateObject();
							cJSON_AddStringToObject(root, "deviceId", p->secureId);
							cJSON_AddItemToObject(root, "properties", properties);	
							node_num = 0;
						}
						node_num++;
						free(msg);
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
						uint8_t *msg = cJSON_Print(root);
						ret = strlen(msg);
						if(node_num >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							FF62532000562275_JETLINK_Data_Message_Send(ct, root);
							ret = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							properties =  cJSON_CreateObject();
							cJSON_AddStringToObject(root, "deviceId", p->secureId);
							cJSON_AddItemToObject(root, "properties", properties);	
							node_num = 0;
						}
						node_num++;
						free(msg);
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
						uint8_t *msg = cJSON_Print(root);
						ret = strlen(msg);
						if(node_num >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							FF62532000562275_JETLINK_Data_Message_Send(ct, root);
							ret = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							properties =  cJSON_CreateObject();
							cJSON_AddStringToObject(root, "deviceId", p->secureId);
							cJSON_AddItemToObject(root, "properties", properties);	
							node_num = 0;
						}
						node_num++;
						free(msg);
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
						uint8_t *msg = cJSON_Print(root);
						ret = strlen(msg);
						if(node_num >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							FF62532000562275_JETLINK_Data_Message_Send(ct, root);
							ret = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							properties =  cJSON_CreateObject();
							cJSON_AddStringToObject(root, "deviceId", p->secureId);
							cJSON_AddItemToObject(root, "properties", properties);	
							node_num = 0;
						}
						node_num++;
						free(msg);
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
						uint8_t *msg = cJSON_Print(root);
						ret = strlen(msg);
						if(node_num >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							FF62532000562275_JETLINK_Data_Message_Send(ct, root);
							ret = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							properties =  cJSON_CreateObject();
							cJSON_AddStringToObject(root, "deviceId", p->secureId);
							cJSON_AddItemToObject(root, "properties", properties);	
							node_num = 0;
						}
						node_num++;
						free(msg);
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
					uint8_t *msg = cJSON_Print(root);
					ret = strlen(msg);
					if(node_num >= maxnode || ret >= MESSAGE_MAXLEN) 
					{
						FF62532000562275_JETLINK_Data_Message_Send(ct, root);
						ret = 0;
						cJSON_Delete(root);
						root =  cJSON_CreateObject();
						properties =  cJSON_CreateObject();
						cJSON_AddStringToObject(root, "deviceId", p->secureId);
						cJSON_AddItemToObject(root, "properties", properties);	
						node_num = 0;
					}
					node_num++;
					free(msg);
					break;
				}
			}
		}
	}
	return node_num;
}
void FF62532000562275_JETLINK_Change_thing_event_property_post(int mode, uint8_t *buf, ct_t *ct, uint8_t type, uint8_t *portid, int dataval, int devaddr, uint8_t *outval)
{
	int flag = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	ct_ali_iot_t *jet = ct->pa.mqtt_s.ali;
	uint8_t connect_type[128] = "";
    sprintf(connect_type, "connect_type%d", ct->idx+1);
	int ret = 0;
	cJSON * root =  cJSON_CreateObject();
	cJSON * properties =  cJSON_CreateObject();
	cJSON_AddItemToObject(root, "properties", properties);	
    if(nvram_match(connect_type, "1"))
    {
    	int num = 0;
    	for(num = 0; num < jet->toponode; num++)
    	{
    		if(atoi(jet->topodev[num].devaddr) == devaddr)
    		{
	    		if(jet->topodev[num].enable == 1 && jet->topodev[num].online == 1)
	        	{
	        		cJSON_AddStringToObject(root, "deviceId", jet->topodev[num].deviceSecret);
					memset(jet->property_pack_post, 0, sizeof(jet->property_pack_post));
					sprintf(jet->property_pack_post, "/%s/%s/child/%s/properties/report", p->productId, p->clientid, jet->topodev[num].deviceSecret);
					flag = 1;
	    		}
    		}
    	}
    }
	else
	{
		flag = 1;
		cJSON_AddStringToObject(root, "deviceId", p->secureId);
	}
	if(flag == 1)
	{
		FF62532000562275_JETLINK_Calculation_Data(mode, properties, type, portid, dataval, outval);
		uint8_t *msg = cJSON_Print(root);
		if(msg != NULL)
		{
			ret = strlen(msg);
			PRINT_APP_TRACE(msg, ret);
			sprintf(buf, "%s", msg);
		}
		cJSON_Delete(root);
		free(msg);
	}
}
void FF62532000562275_JETLINK_Periodic_Reporting(ct_t *ct)
{
	uint8_t connect_type[128] = "";
    sprintf(connect_type, "connect_type%d", ct->idx+1);
    if(nvram_match(connect_type, "1"))
    {
    	FF62532000562275_JETLINK_GW_Periodic_Reporting(ct);
    }
	else
	{
		cJSON * root =  cJSON_CreateObject();
		int num = FF62532000562275_JETLINK_Device_Data_Message_Reply(ct, root);
		if(num > 0)
		{
			FF62532000562275_JETLINK_Data_Message_Send(ct, root);
		}
		cJSON_Delete(root);
	}
}
void FF62532000562275_JETLINK_read_value(ct_t *ct, cJSON* root)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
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
				plc_data_node_t *elm = plc_mgmt_get_elm_2(item->valuestring);
				switch(elm->datatype)
				{
					case DATA_BIT:
					case DATA_UINT8:
					{
						uint8_t ch = elm->databuf[0];
						uint8_t outval[32]="";
						sprintf(outval, "%d", ch);
						cJSON_AddNstringToObject(properties_rep, item->valuestring, outval);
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
						break;
					}
				}
			}
	    }
	}
	cJSON * reply =  cJSON_CreateObject();
	cJSON* messageId = cJSON_GetObjectItem(root, "messageId");
	cJSON_AddStringToObject(reply, "messageId", messageId->valuestring);
	cJSON_AddStringToObject(reply, "deviceId", p->clientid);
	cJSON_AddItemToObject(reply, "properties", properties_rep);
	int ret = strlen(cJSON_Print(reply));
	uint8_t totail_topic[256] = "";
	sprintf(totail_topic, "/%s/%s/properties/read/reply", p->productId, p->clientid);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
	mosquitto_publish(p->mosq, NULL, totail_topic, ret, cJSON_Print(reply), 1, false);
	cJSON_Delete(reply);
}
void FF62532000562275_JETLINK_write_value(ct_t *ct, cJSON* root)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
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
				plc_data_node_t *e = plc_mgmt_get_elm_2(item->string);
                if(!ali_iot_writelist_insert(e->devaddr_str, item->string, set_val)) 
				{
					DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_DEBUG, "mqtt set %s fail\n", item->string);
				}
				cJSON_AddNstringToObject(properties_rep, item->string, set_val);
			}
			else if(cJSON_Double == item->type)
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%f\n", item->valuedouble);
				uint8_t set_val[64] = "";
				sprintf(set_val, "%f", item->valuedouble);
				plc_data_node_t *e = plc_mgmt_get_elm_2(item->string);
				if(!ali_iot_writelist_insert(e->devaddr_str, item->string, set_val))
				{
					DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_DEBUG, "mqtt set %s fail\n", item->string);
				}
				cJSON_AddNstringToObject(properties_rep, item->string, set_val);
			}
	    }
	}
	cJSON * reply =  cJSON_CreateObject();
	cJSON* messageId = cJSON_GetObjectItem(root, "messageId");
	cJSON_AddStringToObject(reply, "messageId", messageId->valuestring);
	cJSON_AddStringToObject(reply, "deviceId", p->clientid);
	cJSON_AddItemToObject(reply, "properties", properties_rep);
	int ret = strlen(cJSON_Print(reply));
	uint8_t totail_topic[256] = "";
	sprintf(totail_topic, "/%s/%s/properties/write/reply", p->productId, p->clientid);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "==>len:%d, topic:%s\n", ret, totail_topic);
	mosquitto_publish(p->mosq, NULL, totail_topic, ret, cJSON_Print(reply), 1, false);
	cJSON_Delete(reply);
}
void FF62532000562275_JETLINK_firmware_upgrade(ct_t *ct, cJSON* root)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* url = cJSON_GetObjectItem(root, "url");
	if(url == NULL || url->type != cJSON_String)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "url parse error!\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nurl - %s\n", url->valuestring);
	}
	cJSON* version = cJSON_GetObjectItem(root, "version");
	if(version == NULL || version->type != cJSON_String)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "version parse error!\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nversion - %s\n", version->valuestring);
	}
	cJSON* sign = cJSON_GetObjectItem(root, "sign");
	if(sign == NULL || sign->type != cJSON_String)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "sign parse error!\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nsign - %s\n", sign->valuestring);
	}
	cJSON* signMethod = cJSON_GetObjectItem(root, "signMethod");
	if(signMethod == NULL || signMethod->type != cJSON_String)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "signMethod parse error!\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nsignMethod - %s\n", signMethod->valuestring);
	}
	cJSON* firmwareId = cJSON_GetObjectItem(root, "firmwareId");
	if(firmwareId == NULL || firmwareId->type != cJSON_String)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "firmwareId parse error!\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nfirmwareId - %s\n", firmwareId->valuestring);
	}
	cJSON* size = cJSON_GetObjectItem(root, "size");
	if(size == NULL || size->type != cJSON_Number)
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "size parse error!\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nsize - %s\n", size->valueint);
	}
	
}
void FF62532000562275_JETLINK_Publish_Message_Hander(ct_t *ct, cJSON* root, const struct mosquitto_message *message)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "root = %s\n", cJSON_Print(root));
	if(strstr(message->topic, "firmware/upgrade"))
	{
		FF62532000562275_JETLINK_firmware_upgrade(ct, root);
	}
	else
	{
		cJSON* deviceId = cJSON_GetObjectItem(root, "deviceId");
		cJSON* messageType = cJSON_GetObjectItem(root, "messageType");
		if((deviceId == NULL || deviceId->type != cJSON_String) 
			|| (messageType == NULL || messageType->type != cJSON_String))
		{
			DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "json error, exit!!!\n");
		}
		else
		{
			if(!strcmp(deviceId->valuestring, p->clientid))
			{
				if(!strcmp(messageType->valuestring, "READ_PROPERTY"))
				{
					if(!list_empty(&plc_list)) 
					{
						FF62532000562275_JETLINK_read_value(ct, root);
					}
					else
					{
						DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "The variable point table configuration is empty and this function cannot be called!\n");
					}
				}
				else if(!strcmp(messageType->valuestring, "WRITE_PROPERTY"))
				{
					if(!list_empty(&plc_list)) 
					{
						FF62532000562275_JETLINK_write_value(ct, root);
					}
					else
					{
						DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "The variable point table configuration is empty and this function cannot be called!\n");
					}
				}
			}
		}
	}
}

