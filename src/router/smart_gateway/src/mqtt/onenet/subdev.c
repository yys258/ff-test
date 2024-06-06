#ifdef WIN32
#error Not support Windows now.
#endif // WIN32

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

#include <getopt.h>
#include "common.h"
#include "mqtt_ont.h"
#include "mosquitto.h"
#include "mosquitto_internal.h"
#include <sys/time.h>
#include "log.h"

#define COUNTDOWN_MAX 15
extern struct list_head plc_list;
extern struct mosquitto *mosq_g;

typedef struct get_point_s{
	uint8_t params[128];
	uint8_t value[32];
}get_point_t;

void Onenet_subdev_reply(ct_t  *ct, cJSON * root);
int Onenet_topo_add(ct_t  *ct, uint8_t *productID, uint8_t *deviceName, uint8_t *deviceSecret);
int Onenet_topo_delete(ct_t  *ct, uint8_t *productID, uint8_t *deviceName, uint8_t *deviceSecret);
int Onenet_topo_get(ct_t  *ct);
void Onenet_topo_get_reply(ct_t  *ct, cJSON * root);
void Onenet_topo_change_reply(ct_t  *ct, cJSON * root);
void Onenet_property_get_reply(ct_t  *ct, cJSON * root);
void Onenet_property_set_reply(ct_t  *ct, cJSON * root);
int Onenet_subdev_login(ct_t  *ct, uint8_t *productID, uint8_t *deviceName);
int Onenet_subdev_logout(ct_t  *ct, uint8_t *productID, uint8_t *deviceName);
void Onenet_Head_Message(cJSON* root);
void Onenet_Calculation_Data(cJSON *root, uint8_t type, uint8_t *dataname, int dataval, uint8_t *datastr);
cJSON *Onenet_Check_DataObj(cJSON * params, uint8_t *devicename);
int Onenet_property_pack_post(ct_t *ct, cJSON * root);
void Onenet_Check_Subdev_Connect_Proc(ct_t  *ct, uint8_t *devaddr, uint8_t onoff);
void Onenet_Check_Topodev_Update(ct_t *ct, uint8_t *productID, uint8_t *deviceName);
int Pack_Onenet_Suvdev_Json_Node_L(ct_t *ct, uint8_t *buf);
int Onenet_Data_Message_Send(int mode, ct_t *ct, cJSON * root, uint8_t * method, uint8_t *buf);
void Onenet_Check_AcqTimeout(ct_t *ct);
void Onenet_Check_Subdev_Topo_Proc(ct_t  *ct);
void Onenet_Publish_Message_Hander(ct_t *ct, struct mosquitto *mosq, const struct mosquitto_message *message);
void Onenet_Periodic_Reporting(ct_t *ct);

plc_data_node_t * Onenet_plc_mgmt_get_elm(uint8_t *dataname, uint8_t* devaddr)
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
			if(elm->rdwr == 2) continue;
			uint8_t name[300]="";
			int i;
			for(i=0;i<elm->cnt;i++) 
            {
				if(elm->cnt==1) 
                {
					sprintf(name, "%s", elm->portid);
				}
				else 
                {
					sprintf(name, "%s%d", elm->portid, i+1);
				}
				if(!strcmp(name, dataname)
                    && !strcmp(elm->devaddr_str, devaddr)) return elm;
			}
        }
	}
	return NULL;
}

uint8_t* Onenet_Subdev_Get_Token(ct_t *ct, uint8_t *productID, uint8_t *deviceName, uint8_t *deviceSecret, uint8_t *token)
{
	uint8_t *version = "";
	uint8_t *method = "sha1";
	uint8_t res[50] = {0};
	uint8_t *base64decodekey = NULL;
	int et = 1609344000;
	uint8_t onenet_encytype[64]="";
	sprintf(onenet_encytype,"onenet_encytype%d", ct->idx+1);
    version= "2018-10-31";
	uint8_t onenet_year[64]="";
	sprintf(onenet_year, "onenet_year%d", ct->idx+1);
	uint8_t onenet_mon[64]="";
	sprintf(onenet_mon, "onenet_mon%d", ct->idx+1);
	uint8_t onenet_day[64]="";
	sprintf(onenet_day, "onenet_day%d", ct->idx+1);
	uint8_t onenet_hour[64]="";
	sprintf(onenet_hour, "onenet_hour%d", ct->idx+1);
	uint8_t onenet_min[64]="";
	sprintf(onenet_min, "onenet_min%d", ct->idx+1);
	uint8_t onenet_sec[64]="";
	sprintf(onenet_sec, "onenet_sec%d", ct->idx+1);
	et = Onenet_Iot_Mktime(atoi(nvram_safe_get(onenet_year)), 
		atoi(nvram_safe_get(onenet_mon)), 
		atoi(nvram_safe_get(onenet_day)), 
		atoi(nvram_safe_get(onenet_hour)), 
		atoi(nvram_safe_get(onenet_min)), 
		atoi(nvram_safe_get(onenet_sec)));	
	uint8_t onenet_productid[64]="";
	sprintf(onenet_productid,"onenet_productid%d", ct->idx+1);
	uint8_t onenet_authinfo[256]="";
	sprintf(onenet_authinfo,"onenet_authinfo%d", ct->idx+1);
	uint8_t productname[128]="";
	sprintf(productname, "productname%d", ct->idx+1);
	sprintf(res,"products/%s/devices/%s", productID, deviceName);
	base64decodekey = base64_decode(deviceSecret);
	
    uint8_t StringForSignature[200] = {0};
	uint8_t hmacsharesult[100] = { 0 };
	uint8_t *base64encodebuf = NULL;
	if(atoi(nvram_safe_get(onenet_encytype)) == 1)
	{
		method = "md5";
        snprintf(StringForSignature, sizeof(StringForSignature), "%d\n%s\n%s\n%s", et, method, res, version);
		utils_hmac_md5(TRNS_PROTO_ONENET_STUDIO, StringForSignature, strlen(StringForSignature), hmacsharesult, base64decodekey, strlen(base64decodekey));
		base64encodebuf = base64_encode(hmacsharesult, 16);
	}
	else if(atoi(nvram_safe_get(onenet_encytype)) == 2)
	{
		method = "sha1";
        snprintf(StringForSignature, sizeof(StringForSignature), "%d\n%s\n%s\n%s", et, method, res, version);
		utils_hmac_sha1(TRNS_PROTO_ONENET_STUDIO, StringForSignature, strlen(StringForSignature), hmacsharesult, base64decodekey, strlen(base64decodekey));
		base64encodebuf = base64_encode(hmacsharesult, 20);
	}
	else if(atoi(nvram_safe_get(onenet_encytype)) == 3)
	{
		method = "sha256";
        snprintf(StringForSignature, sizeof(StringForSignature), "%d\n%s\n%s\n%s", et, method, res, version);
		utils_hmac_sha256(TRNS_PROTO_ONENET_STUDIO, StringForSignature, strlen(StringForSignature), hmacsharesult, base64decodekey, strlen(base64decodekey));
		base64encodebuf = base64_encode(hmacsharesult, 32);
	}
	if(base64encodebuf == NULL)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "error:base64encodebuf == NULL\r\n");
	}
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "sign:%s\r\n",base64encodebuf);

	free(base64decodekey);
	
	//uint8_t token[200] = {0};
	uint8_t urlcodebuf[200] = {0};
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
void Onenet_subdev_reply(ct_t  *ct, cJSON * root)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* code = cJSON_GetObjectItem(root, "code");
	if(code == NULL || code->type != cJSON_Number)
	{
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ncode - %s\n", cJSON_Print(code));
	}
	if(code->valueint == 200)
	{
		cJSON* msg = cJSON_GetObjectItem(root, "msg");
		if(msg == NULL || msg->type != cJSON_String)
		{
			return;
		}
		else
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg - %s\n", cJSON_Print(msg));
		}
	}
}

int Onenet_topo_add(ct_t  *ct, uint8_t *productID, uint8_t *deviceName, uint8_t *deviceSecret)
{
    int ret = 0;
	if(ct->topo_add_flag)return -1;
	cJSON * root =  cJSON_CreateObject();
	cJSON * params =  cJSON_CreateObject();
    Onenet_Head_Message(root);
    uint8_t sasToken[256] = "";
	Onenet_Subdev_Get_Token(ct, productID, deviceName, deviceSecret, sasToken);
    cJSON_AddStringToObject(params, "deviceName", deviceName);
    cJSON_AddStringToObject(params, "productID", productID);
    cJSON_AddStringToObject(params, "sasToken", sasToken);
    cJSON_AddItemToObject(root, "params", params);
	uint8_t *msg = cJSON_Print(root);
	if(msg != NULL)
	{
		memset(ct->curr_msg, 0, sizeof(ct->curr_msg));
		memset(ct->curr_method, 0, sizeof(ct->curr_method));
		sprintf(ct->curr_msg, "%s", msg);
		sprintf(ct->curr_method, "%s", "thing/sub/topo/add");
		ct->topo_add_flag = 1;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "msg ==>\n");
		PRINT_APP_TRACE(ct->curr_msg, ret);
	}
	cJSON_Delete(root);	
	free(msg);
    return ret;
}	


int Onenet_topo_delete(ct_t  *ct, uint8_t *productID, uint8_t *deviceName, uint8_t *deviceSecret)
{
    int ret = 0;
	if(ct->topo_delete_flag)return -1;
	cJSON * root =  cJSON_CreateObject();
	cJSON * params =  cJSON_CreateObject();
    Onenet_Head_Message(root);
    uint8_t sasToken[256] = "";
	Onenet_Subdev_Get_Token(ct, productID, deviceName, deviceSecret, sasToken);

    cJSON_AddStringToObject(params, "deviceName", deviceName);
    cJSON_AddStringToObject(params, "productID", productID);
    cJSON_AddStringToObject(params, "sasToken", sasToken);
    cJSON_AddItemToObject(root, "params", params);
	uint8_t *msg = cJSON_Print(root);
	if(msg != NULL)
	{
		memset(ct->curr_msg, 0, sizeof(ct->curr_msg));
		memset(ct->curr_method, 0, sizeof(ct->curr_method));
		sprintf(ct->curr_msg, "%s", msg);
		sprintf(ct->curr_method, "%s", "thing/sub/topo/delete");
		ct->topo_delete_flag = 1;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "msg ==>\n");
		PRINT_APP_TRACE(ct->curr_msg, ret);
	}
	cJSON_Delete(root);	
	free(msg);
    return ret;
}	


int Onenet_topo_get(ct_t  *ct)
{
    int ret = 0;
	if(ct->topo_get_flag)return -1;
	cJSON * root =  cJSON_CreateObject();
    Onenet_Head_Message(root);
	uint8_t *msg = cJSON_Print(root);
	if(msg != NULL)
	{
		ret = strlen(msg);
		memset(ct->curr_msg, 0, sizeof(ct->curr_msg));
		memset(ct->curr_method, 0, sizeof(ct->curr_method));
		sprintf(ct->curr_msg, "%s", msg);
		sprintf(ct->curr_method, "%s", "thing/sub/topo/get");
		ct->topo_get_flag = 1;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "msg ==>\n");
		PRINT_APP_TRACE(ct->curr_msg, ret);
	}
	cJSON_Delete(root);
	free(msg);
    return ret;
}	


void Onenet_topo_get_reply(ct_t  *ct, cJSON * root)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* code = cJSON_GetObjectItem(root, "code");
	if(code == NULL || code->type != cJSON_Number)
	{
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ncode - %s\n", cJSON_Print(code));
	}
	if(code->valueint == 200)
	{
		cJSON* data = cJSON_GetObjectItem(root, "data");
		if(data == NULL || data->type != cJSON_Array)
		{
			return;
		}
		else
		{
			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndata - %s\n", cJSON_Print(data));
			ct_ali_iot_t *plm = ct->pa.mqtt_s.ali;
			int toponode = cJSON_GetArraySize(data);
			if(toponode > 0)
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "toponode = %d\n", toponode);
				for(int i = 0; i < toponode; i++)
				{
					cJSON* msg = cJSON_GetArrayItem(data, i);
					//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg - %s\n", cJSON_Print(msg));
					cJSON* deviceName = cJSON_GetObjectItem(msg, "deviceName");
					if(deviceName == NULL || deviceName->type != cJSON_String)
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "this node deviceName is NULL!\n");
					}
					else
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceName - %s\n", deviceName->valuestring);
					}
					cJSON* productID = cJSON_GetObjectItem(msg, "productID");
					if(productID == NULL || productID->type != cJSON_String)
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "this node productID is NULL!\n");
					}
					else
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nproductID - %s\n", productID->valuestring);
					}
					Onenet_Check_Topodev_Update(ct, productID->valuestring, deviceName->valuestring);
				}
			}
		}
	}
}
void Onenet_topo_change_reply(ct_t  *ct, cJSON * root)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* code = cJSON_GetObjectItem(root, "code");
	if(code == NULL || code->type != cJSON_Number)
	{
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ncode - %s\n", cJSON_Print(code));
	}
	if(code->valueint == 200)
	{
		cJSON* data = cJSON_GetObjectItem(root, "data");
		if(data == NULL || data->type != cJSON_Array)
		{
			return;
		}
		else
		{
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "root: [%s]\n", cJSON_Print(root));
			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndata - %s\n", cJSON_Print(data));
			ct_ali_iot_t *plm = ct->pa.mqtt_s.ali;
			int toponode = cJSON_GetArraySize(data);
			if(toponode > 0)
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "toponode = %d\n", toponode);
				for(int i = 0; i < toponode; i++)
				{
					cJSON* msg = cJSON_GetArrayItem(data, i);
					//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg - %s\n", cJSON_Print(msg));
					cJSON* deviceName = cJSON_GetObjectItem(msg, "deviceName");
					if(deviceName == NULL || deviceName->type != cJSON_String)
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "this node deviceName is NULL!\n");
					}
					else
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceName - %s\n", deviceName->valuestring);
					}
					cJSON* productID = cJSON_GetObjectItem(msg, "productID");
					if(productID == NULL || productID->type != cJSON_String)
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "this node productID is NULL!\n");
					}
					else
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nproductID - %s\n", productID->valuestring);
					}
					Onenet_Check_Topodev_Update(ct, productID->valuestring, deviceName->valuestring);
				}
			}
		}
	}
}

void Onenet_property_get_reply(ct_t  *ct, cJSON * root)
{
    int i = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* id = cJSON_GetObjectItem(root, "id");
	if(id == NULL || id->type != cJSON_String)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nid - NULL\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nid - %s\n", id->valuestring);
	}
	cJSON* params = cJSON_GetObjectItem(root, "params");
	if(params == NULL || params->type != cJSON_Object)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nparams - NULL\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nparams - %s\n", cJSON_Print(params));
	}
    cJSON* deviceName = cJSON_GetObjectItem(params, "deviceName");
	if(deviceName == NULL || deviceName->type != cJSON_String)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceName - NULL\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceName - %s\n", deviceName->valuestring);
	}
    cJSON* productID = cJSON_GetObjectItem(params, "productID");
	if(productID == NULL || productID->type != cJSON_String)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nproductID - NULL\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nproductID - %s\n", productID->valuestring);
	}
    cJSON* paramsObj = cJSON_GetObjectItem(params, "params");
	if(paramsObj == NULL || paramsObj->type != cJSON_Array)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nparamsObj - NULL\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nparamsObj - %s\n", cJSON_Print(paramsObj));
	}
    cJSON_DeleteItemFromObject(root, "version");
    get_point_t get_point[50];
    int arraysize = cJSON_GetArraySize(paramsObj);
    if(arraysize > 50)
    {
        cJSON_DeleteItemFromObject(root, "params");
        cJSON_AddNumberToObject(root, "code", 313);
        cJSON_AddStringToObject(root, "msg", "get more than 50 parameters");
    }
    else
    {
        for(i = 0; i < arraysize; i++)
        {
            cJSON *item = cJSON_GetArrayItem(paramsObj, i);  
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nitem->type - %d\n", item->type);
            uint8_t devaddr[32] = "";
            if(cJSON_String == item->type)    
            {
                plc_t *p_elm;
            	struct list_head *p_list;
            	struct list_head *p_q;
                int j = 0;
                list_for_each_safe(p_list, p_q, &plc_list) 
                {
            		p_elm = list_entry(p_list, plc_t, chn_node);
                    for(j = 0; j < p_elm->toponode; j++)
                    {
                        if(!strcmp(p_elm->subdev[j].productKey, productID->valuestring)
                            && !strcmp(p_elm->subdev[j].deviceName, deviceName->valuestring))
                        {
                            sprintf(devaddr, p_elm->subdev[j].devaddr);
                            break;
                        }
                    }
                }
                plc_data_node_t *d= Onenet_plc_mgmt_get_elm(item->valuestring, devaddr);
            	if(!d) 
                {
            		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "name %s no exsit", item->valuestring);
                    uint8_t err_msg[256] = "";
                    sprintf(err_msg ,"dataname %s no exsit", item->valuestring);
                    cJSON_DeleteItemFromObject(root, "params");
                    cJSON_AddNumberToObject(root, "code", 313);
                    cJSON_AddStringToObject(root, "msg", err_msg);
                    uint8_t *msg = cJSON_Print(root);
					if(msg != NULL)
					{
						while(ct->curr_flag)
				    	{
				    		usleep(MESSAGE_TRANS_DELAY);
				    	}
						int ret = strlen(msg);
						PRINT_APP_TRACE(msg, ret);
						memset(ct->curr_msg, 0, sizeof(ct->curr_msg));
						memset(ct->curr_method, 0, sizeof(ct->curr_method));
						sprintf(ct->curr_msg, "%s", msg);
						sprintf(ct->curr_method, "%s", "thing/sub/property/get_reply");
						ct->curr_flag = 1;
					}
					free(msg);
                    return;
            	}
                else
                {
    				uint8_t dataval[32]="";
    				common_get_node_value_2(0, d, d->databuf, dataval);
                    sprintf(get_point[i].params, item->valuestring);
                    if(d->datatype == DATA_BIT)
                    {
                        if(atoi(dataval))
                        {
                            sprintf(get_point[i].value, "true");
                        }
                        else
                        {
                            sprintf(get_point[i].value, "false");
                        }
                    }
                    else
                    {
                        sprintf(get_point[i].value, dataval);
                    }
                    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nget_point[%d].params - %s\n", i, get_point[i].params);
                    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nget_point[%d].value - %s\n", i, get_point[i].value);
                }
            }
        }
        cJSON_DeleteItemFromObject(root, "params");
        cJSON_AddNumberToObject(root, "code", 200);
        cJSON_AddStringToObject(root, "msg", "success");
        cJSON * data =  cJSON_CreateObject();
        for(i =0 ; i < arraysize; i++)
        {
            cJSON_AddNstringToObject(data, get_point[i].params, get_point[i].value);
        }
        cJSON_AddItemToObject(root, "data", data);
    }
    uint8_t *msg = cJSON_Print(root);
	if(msg != NULL)
	{
		while(ct->curr_flag)
    	{
    		usleep(MESSAGE_TRANS_DELAY);
    	}
		int ret = strlen(msg);
		PRINT_APP_TRACE(msg, ret);
		memset(ct->curr_msg, 0, sizeof(ct->curr_msg));
		memset(ct->curr_method, 0, sizeof(ct->curr_method));
		sprintf(ct->curr_msg, "%s", msg);
		sprintf(ct->curr_method, "%s", "thing/sub/property/get_reply");
		ct->curr_flag = 1;
	}
	free(msg);
}
void Onenet_property_set_reply(ct_t  *ct, cJSON * root)
{
    int i = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON* id = cJSON_GetObjectItem(root, "id");
	if(id == NULL || id->type != cJSON_String)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nid - NULL\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nid - %s\n", id->valuestring);
	}
	cJSON* params = cJSON_GetObjectItem(root, "params");
	if(params == NULL || params->type != cJSON_Object)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nparams - NULL\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nparams - %s\n", cJSON_Print(params));
	}
    cJSON* deviceName = cJSON_GetObjectItem(params, "deviceName");
	if(deviceName == NULL || deviceName->type != cJSON_String)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceName - NULL\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\ndeviceName - %s\n", deviceName->valuestring);
	}
    cJSON* productID = cJSON_GetObjectItem(params, "productID");
	if(productID == NULL || productID->type != cJSON_String)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nproductID - NULL\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nproductID - %s\n", productID->valuestring);
	}
    cJSON* paramsObj = cJSON_GetObjectItem(params, "params");
	if(paramsObj == NULL || paramsObj->type != cJSON_Object)
	{
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nparamsObj - NULL\n");
		return;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nparamsObj - %s\n", cJSON_Print(paramsObj));
	}
    cJSON_DeleteItemFromObject(root, "version");
    get_point_t get_point[50];
    int arraysize = cJSON_GetArraySize(paramsObj);
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\narraysize - %d\n", arraysize);
    if(arraysize > 50)
    {
        cJSON_DeleteItemFromObject(root, "params");
        cJSON_AddNumberToObject(root, "code", 313);
        cJSON_AddStringToObject(root, "msg", "get more than 50 parameters");
    }
    else
    {
        for(i = 0; i < arraysize; i++)
        {
            cJSON *item = cJSON_GetArrayItem(paramsObj, i);  
            DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nitem->type - %d\n", item->type);
            uint8_t devaddr[32] = "";
            if(7 == item->type
                || cJSON_False == item->type
                || cJSON_True == item->type
                || cJSON_Number == item->type)    
            {
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nitem->string - %s\n", item->string);
                plc_t *p_elm;
            	struct list_head *p_list;
            	struct list_head *p_q;
                int j = 0;
                list_for_each_safe(p_list, p_q, &plc_list) 
                {
            		p_elm = list_entry(p_list, plc_t, chn_node);
                    for(j = 0; j < p_elm->toponode; j++)
                    {
                        if(!strcmp(p_elm->subdev[j].productKey, productID->valuestring)
                            && !strcmp(p_elm->subdev[j].deviceName, deviceName->valuestring))
                        {
                            sprintf(devaddr, p_elm->subdev[j].devaddr);
                            break;
                        }
                    }
                }
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "devaddr = %s\n", devaddr);
                plc_data_node_t *d= Onenet_plc_mgmt_get_elm(item->string, devaddr);
            	if(!d) 
                {
            		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "name %s no exsit", item->string);
                    uint8_t err_msg[256] = "";
                    sprintf(err_msg ,"dataname %s no exsit", item->string);
                    cJSON_DeleteItemFromObject(root, "params");
                    cJSON_AddNumberToObject(root, "code", 313);
                    cJSON_AddStringToObject(root, "msg", err_msg);
                    uint8_t *msg = cJSON_Print(root);
					if(msg != NULL)
					{
						while(ct->curr_flag)
				    	{
				    		usleep(MESSAGE_TRANS_DELAY);
				    	}
						int ret = strlen(msg);
						PRINT_APP_TRACE(msg, ret);
						memset(ct->curr_msg, 0, sizeof(ct->curr_msg));
						memset(ct->curr_method, 0, sizeof(ct->curr_method));
						sprintf(ct->curr_msg, "%s", msg);
						sprintf(ct->curr_method, "%s", "thing/sub/property/set_reply");
						ct->curr_flag = 1;
					}
					free(msg);
                    return;
            	}
                else
                {
                    if(cJSON_False == item->type)
                    {
                        if(!ali_iot_writelist_insert(devaddr, item->string, "0")) 
        				{
        					DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "mqtt set %s fail\n", item->string);
        				}
                    }
                    else if(cJSON_True == item->type)
                    {
                        if(!ali_iot_writelist_insert(devaddr, item->string, "1")) 
        				{
        					DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "mqtt set %s fail\n", item->string);
        				}
                    }
                    else
                    {
                        if(!ali_iot_writelist_insert(devaddr, item->string, cJSON_Print(item))) 
        				{
        					DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "mqtt set %s fail\n", item->string);
        				}
                    }
                }
            }
        }
        cJSON_DeleteItemFromObject(root, "params");
        cJSON_AddNumberToObject(root, "code", 200);
        cJSON_AddStringToObject(root, "msg", "success");
    }
    uint8_t *msg = cJSON_Print(root);
	if(msg != NULL)
	{
		while(ct->curr_flag)
    	{
    		usleep(MESSAGE_TRANS_DELAY);
    	}
		int ret = strlen(msg);
		PRINT_APP_TRACE(msg, ret);
		memset(ct->curr_msg, 0, sizeof(ct->curr_msg));
		memset(ct->curr_method, 0, sizeof(ct->curr_method));
		sprintf(ct->curr_msg, "%s", msg);
		sprintf(ct->curr_method, "%s", "thing/sub/property/set_reply");
		ct->curr_flag = 1;
	}
	free(msg);
}

int Onenet_subdev_login(ct_t  *ct, uint8_t *productID, uint8_t *deviceName)
{
    int ret = 0;
	if(ct->topo_login_flag)return -1;
	cJSON * root =  cJSON_CreateObject();
	cJSON * params =  cJSON_CreateObject();
    Onenet_Head_Message(root);

    cJSON_AddStringToObject(params, "deviceName", deviceName);
    cJSON_AddStringToObject(params, "productID", productID);
    cJSON_AddItemToObject(root, "params", params);
    uint8_t *msg = cJSON_Print(root);
	if(msg != NULL)
	{
		memset(ct->curr_msg, 0, sizeof(ct->curr_msg));
		memset(ct->curr_method, 0, sizeof(ct->curr_method));
		sprintf(ct->curr_msg, "%s", msg);
		sprintf(ct->curr_method, "%s", "thing/sub/topo/login");
		ct->topo_login_flag = 1;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "msg ==>\n");
		PRINT_APP_TRACE(ct->curr_msg, ret);
	}
	cJSON_Delete(root);	
	free(msg);
    return ret;
}

int Onenet_subdev_logout(ct_t  *ct, uint8_t *productID, uint8_t *deviceName)
{
    int ret = 0;
	if(ct->topo_logout_flag)return -1;
	cJSON * root =  cJSON_CreateObject();
	cJSON * params =  cJSON_CreateObject();
    Onenet_Head_Message(root);

    cJSON_AddStringToObject(params, "deviceName", deviceName);
    cJSON_AddStringToObject(params, "productID", productID);
    cJSON_AddItemToObject(root, "params", params);
    uint8_t *msg = cJSON_Print(root);
	if(msg != NULL)
	{
		memset(ct->curr_msg, 0, sizeof(ct->curr_msg));
		memset(ct->curr_method, 0, sizeof(ct->curr_method));
		sprintf(ct->curr_msg, "%s", msg);
		sprintf(ct->curr_method, "%s", "thing/sub/topo/logout");
		ct->topo_logout_flag = 1;
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "msg ==>\n");
		PRINT_APP_TRACE(ct->curr_msg, ret);
	}
	cJSON_Delete(root);	
	free(msg);
    return ret;
}

void Onenet_Head_Message(cJSON* root)
{
	uint8_t msg_id[16] = "";
	int now_time = time(0) - 28800 - 300;
	struct timeval    tv; 
	struct timezone tz; 
	gettimeofday(&tv, &tz); 
    sprintf(msg_id, "%ld%03d", now_time, (tv.tv_usec/1000));
	cJSON_AddStringToObject(root, "id", msg_id);	
    cJSON_AddStringToObject(root, "version", "1.0");
}
void Onenet_Calculation_Data(cJSON *root, uint8_t type, uint8_t *dataname, int dataval, uint8_t *datastr)
{
    cJSON* dataObj = cJSON_CreateObject();
	cJSON_AddItemToObject(root, dataname, dataObj);
	struct timeval sendtime;
	gettimeofday(&sendtime, NULL);
    uint8_t time_s[32] = "";
	long long now_time = (long long)(sendtime.tv_sec - 28800 - 300) * 1000 + (long long)sendtime.tv_usec / 1000;
	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "now_time = %lld\n", now_time);
    sprintf(time_s, "%lld", now_time);
	if(type == DATA_BIT || type == DATA_UINT8 || type == DATA_INT16 || type == DATA_UINT16 || type == DATA_INT32 || type == DATA_UINT32) 
	{
		if(type == DATA_INT16) 
		{
			unsigned short datv = dataval;
			if(datv&0x8000) 
			{
				datv = ~datv+1;
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateNumber(-datv));
			}
			else 
			{
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateNumber(dataval));
			}
		}
		else if(type == DATA_BIT) 
		{
			if(dataval == 0x81) 
			{
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateTrue());
			}
			else if(dataval == 0x80) 
			{
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateFalse());
			}
			else if(dataval > 0x00) 
			{
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateTrue());
			}
			else 
			{
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateFalse());
			}
		}
		else 
		{
			cJSON_AddItemToObject(dataObj, "value", cJSON_CreateNumber(dataval));
		}
	}
	else if(type == DATA_FLOAT)
	{
		uint32_t a = dataval;
		float *f = &a;
		cJSON_AddItemToObject(dataObj, "value", cJSON_CreateNumber(*f));
	}
	else if(type == DATA_STRING)
	{
		cJSON_AddItemToObject(dataObj, "value", cJSON_CreateString(datastr));
	}
	else if(type == DATA_BCD16 || type == DATA_BCD32)
	{
		
	}
	else if(type == DATA_HEX_16 || type == DATA_HEX_32) 
	{
		
	}
	else if(type == DATA_BINARY_16 || type == DATA_BINARY_32) 
	{
		
	}
    cJSON_AddNstringToObject(dataObj, "time", time_s);
}

cJSON *Onenet_Check_DataObj(cJSON * params, uint8_t *devicename)
{
    for(int i = 0; i < cJSON_GetArraySize(params); i++) 
    {
        cJSON *item = cJSON_GetArrayItem(params, i);    
        if(item != NULL && item->type == cJSON_Object)    
        {
           	cJSON * identity = cJSON_GetObjectItem(item, "identity");
			if(identity != NULL && identity->type == cJSON_Object)    
        	{
        		cJSON * deviceName = cJSON_GetObjectItem(identity, "deviceName");
				if(deviceName != NULL && deviceName->type == cJSON_String)    
        		{
        			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%s -->\n", deviceName->string);
					//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%s\n", deviceName->valuestring);
					//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "devicename = %s\n", devicename);
        			if(!strcmp(deviceName->valuestring, devicename))
        			{
						cJSON * properties = cJSON_GetObjectItem(item, "properties");
						return properties;
        			}
				}
			}
        }
    }
	return NULL;
}

int Onenet_property_pack_post(ct_t *ct, cJSON * root)
{
	int i = 0, ret = 0, packnum = 0, totil_node = 0, totil_dev = 0;
	ct_mqtt_t *pt = &ct->pa.mqtt_s;
	ct_ali_iot_t *p = ct->pa.mqtt_s.ali;
	uint8_t connstat[48]="";
	sprintf(connstat, "connstat%d", ct->idx+1);
	char maxnode_str[48]="";
	sprintf(maxnode_str, "maxnode%d", ct->idx+1);
	int maxnode = atoi(nvram_default_get(maxnode_str, "200"));
	Onenet_Head_Message(root);
	cJSON * params =  cJSON_CreateArray();
    cJSON * dataObj =  cJSON_CreateObject();
	cJSON_AddItemToObject(root, "params", params);	
	cJSON * identity =  cJSON_CreateObject();
	cJSON * properties =  cJSON_CreateObject();
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "========================\n");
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
			//if(elm->iv) continue;
			//if(elm->rdwr == 2) continue;
			int is_report = 1;
            //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "========================p->toponode = %d\n", p->toponode);
			for(i = 0; i < p->toponode; i++)
			{
                //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "========================p->topodev[%d].devaddr = %s\n", i, p->topodev[i].devaddr);
                //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "========================elm->devaddr_str = %s\n", elm->devaddr_str);
                //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "========================p->topodev[%d].online = %d\n", i, p->topodev[i].online);
				if(!strcmp(elm->devaddr_str, p->topodev[i].devaddr) && p->topodev[i].online == 1)
				{
					is_report = 0;
					memset(p->topodev[i].devaddr, 0, sizeof(p->topodev[i].devaddr));
					sprintf(p->topodev[i].devaddr, "%s", elm->devaddr_str);
					totil_dev = cJSON_GetArraySize(params);
					/* A packet of data is sent by more than 10 devices. */
					if(totil_dev == 10)
					{
						Onenet_Data_Message_Send(0, ct, root, "thing/pack/post", "");
						totil_node = 0;
						totil_dev = 0;
						cJSON_Delete(root);
						root =  cJSON_CreateObject();
						Onenet_Head_Message(root);
						params =  cJSON_CreateArray();
						cJSON_AddItemToObject(root, "params", params);	
					}
					properties = Onenet_Check_DataObj(params, p->topodev[i].deviceName);
					if(properties == NULL)
					{
						dataObj =  cJSON_CreateObject();
						identity =  cJSON_CreateObject();
                        cJSON_AddItemToObject(identity, "productID", cJSON_CreateString(p->topodev[i].productKey));
						cJSON_AddItemToObject(identity, "deviceName", cJSON_CreateString(p->topodev[i].deviceName));
						cJSON_AddItemToObject(dataObj, "identity", identity);
						properties = cJSON_CreateObject();
						cJSON_AddItemToObject(dataObj, "properties", properties);	
						cJSON_AddItemToArray(params, dataObj);
					}
					break;
				}
				else
				{
					is_report = 1;
				}
			}
			if(is_report == 1) continue;
			switch(elm->datatype)
			{
				case DATA_BIT:
				{
					if(1 == elm->cnt) 
					{	
						uint8_t ch = elm->databuf[0];
						uint8_t addr_num[DATA_ID_LEN+8]="";
						sprintf(addr_num,"%s", elm->portid);
						Onenet_Calculation_Data(properties, elm->datatype, addr_num, ch, "");
						uint8_t *msg = cJSON_Print(root);
						totil_node++;
						ret = strlen(msg);
						/* A packet of data with more than 100 attributes is sent by subcontracting */
						if(totil_node >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							Onenet_Data_Message_Send(0, ct, root, "thing/pack/post", "");
							ret = 0;
							totil_node = 0;
							totil_dev = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							Onenet_Head_Message(root);
							params =  cJSON_CreateArray();
							cJSON_AddItemToObject(root, "params", params);	
						}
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
							Onenet_Calculation_Data(properties, elm->datatype, addr_num, ch, "");
							uint8_t *msg = cJSON_Print(root);
							totil_node++;
							ret = strlen(msg);
							/* A packet of data with more than 100 attributes is sent by subcontracting */
							if(totil_node >= maxnode || ret >= MESSAGE_MAXLEN) 
							{
								Onenet_Data_Message_Send(0, ct, root, "thing/pack/post", "");
    							ret = 0;
    							totil_node = 0;
    							totil_dev = 0;
    							cJSON_Delete(root);
    							root =  cJSON_CreateObject();
    							Onenet_Head_Message(root);
    							params =  cJSON_CreateArray();
    							cJSON_AddItemToObject(root, "params", params);	
							}		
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
						Onenet_Calculation_Data(properties, elm->datatype, addr_num, ch, "");
						uint8_t *msg = cJSON_Print(root);
						totil_node++;
						ret = strlen(msg);
						/* A packet of data with more than 100 attributes is sent by subcontracting */
						if(totil_node >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							Onenet_Data_Message_Send(0, ct, root, "thing/pack/post", "");
							ret = 0;
							totil_node = 0;
							totil_dev = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							Onenet_Head_Message(root);
							params =  cJSON_CreateArray();
							cJSON_AddItemToObject(root, "params", params);		
						}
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
						if(DATA_INT16 == elm->datatype)
						{
							short int16 = 0;
							memcpy(&int16, &elm->databuf[offset], 2);
							offset+=2;
							int16 = htons(int16);	
							Onenet_Calculation_Data(properties, elm->datatype, addr_num, int16, "");
						}
						else if(DATA_UINT16 == elm->datatype)
						{
							unsigned short uint32 = 0;
							memcpy(&uint32, &elm->databuf[offset], 2);
							offset+=2;
							uint32 = htons(uint32);	
							Onenet_Calculation_Data(properties, elm->datatype, addr_num, uint32, "");
						}
						uint8_t *msg = cJSON_Print(root);
						totil_node++;
						ret = strlen(msg);
						/* A packet of data with more than 100 attributes is sent by subcontracting */
						if(totil_node >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							Onenet_Data_Message_Send(0, ct, root, "thing/pack/post", "");
							ret = 0;
							totil_node = 0;
							totil_dev = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							Onenet_Head_Message(root);
							params =  cJSON_CreateArray();
							cJSON_AddItemToObject(root, "params", params);	
						}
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
						if(DATA_INT32 == elm->datatype)
						{
							int int32 = 0;
							memcpy(&int32, &elm->databuf[offset], 4);
							offset+=4;
							int32 = htonl(int32);	
							Onenet_Calculation_Data(properties, elm->datatype, addr_num, int32, "");
						}
						else if(DATA_UINT32 == elm->datatype)
						{
							uint32_t uint32 = 0;
							memcpy(&uint32, &elm->databuf[offset], 4);
							offset+=4;
							uint32 = htonl(uint32);	
							Onenet_Calculation_Data(properties, elm->datatype, addr_num, uint32, "");
						}
						uint8_t *msg = cJSON_Print(root);
						totil_node++;
						ret = strlen(msg);
						/* A packet of data with more than 100 attributes is sent by subcontracting */
						if(totil_node >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							Onenet_Data_Message_Send(0, ct, root, "thing/pack/post", "");
							ret = 0;
							totil_node = 0;
							totil_dev = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							Onenet_Head_Message(root);
							params =  cJSON_CreateArray();
							cJSON_AddItemToObject(root, "params", params);		
						}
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
						long int flt32 = 0;
						memcpy(&flt32, &elm->databuf[offset], 4);
						offset+=4;
						flt32 = htonl(flt32);
						Onenet_Calculation_Data(properties, elm->datatype, addr_num, flt32, "");
						uint8_t *msg = cJSON_Print(root);
						totil_node++;
						ret = strlen(msg);
						/* A packet of data with more than 100 attributes is sent by subcontracting */
						if(totil_node >= maxnode || ret >= MESSAGE_MAXLEN) 
						{
							Onenet_Data_Message_Send(0, ct, root, "thing/pack/post", "");
							ret = 0;
							totil_node = 0;
							totil_dev = 0;
							cJSON_Delete(root);
							root =  cJSON_CreateObject();
							Onenet_Head_Message(root);
							params =  cJSON_CreateArray();
							cJSON_AddItemToObject(root, "params", params);	
						}
						free(msg);
					}
					break;
				}
				case DATA_STRING:
				{
					int offset = 0;
					uint8_t addr_num[DATA_ID_LEN+8]="", value[1024] = "";
					sprintf(addr_num ,"%s", elm->portid);
					memcpy(value, &elm->databuf[offset], elm->datalen);
					APP_DUMP_BUFFER(elm->datalen, value);
					Onenet_Calculation_Data(properties, elm->datatype, addr_num, 0, value);
					uint8_t *msg = cJSON_Print(root);
					totil_node++;
					ret = strlen(msg);
					if(totil_node >= maxnode || ret >= MESSAGE_MAXLEN) 
					{
						Onenet_Data_Message_Send(0, ct, root, "thing/pack/post", "");
						ret = 0;
						totil_node = 0;
						totil_dev = 0;
						cJSON_Delete(root);
						root =  cJSON_CreateObject();
						Onenet_Head_Message(root);
						params =  cJSON_CreateArray();
						cJSON_AddItemToObject(root, "params", params);	
					}
					free(msg);
					break;
				}
			}
		}
	}
	return totil_node;
}

void Onenet_Check_Subdev_Connect_Proc(ct_t  *ct, uint8_t *devaddr, uint8_t onoff)
{
	ct_ali_iot_t *p = ct->pa.mqtt_s.ali;
	int i = 0, ret = 0;
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->toponode = %d\n", p->toponode);
    APP_TRACE("[%s][%s][%d]====================\n",__FILE__,__FUNCTION__,__LINE__);
	for(i = 0; i < p->toponode; i++)
	{
		if(!strcmp(devaddr, p->topodev[i].devaddr))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->topodev[%d].online = %d\n", i, p->topodev[i].online);
			if(p->topodev[i].online != 1)
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "onoff = %d\n", onoff);
				if(!onoff)
				{
                    if(p->topodev[i].enable)
                    {
                    	int countdown = COUNTDOWN_MAX;
                    	while(countdown--)
                    	{
                    		if(ct->topo_get_flag == 0 
								&& ct->topo_add_flag == 0
								&& ct->topo_delete_flag == 0
								&& ct->topo_login_flag == 0
								&& ct->topo_logout_flag == 0
								&& ct->pack_post_flag == 0
								)
							{
								APP_TRACE("[%s][%s][%d]====================\n",__FILE__,__FUNCTION__,__LINE__);
		                		ret = Onenet_subdev_login(ct, p->topodev[i].productKey, p->topodev[i].deviceName);
		                        p->topodev[i].online = 1;
								break;
                    		}
							usleep(MESSAGE_TRANS_DELAY);
                    	}
                    }
				}
			}
			else
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "onoff = %d\n", onoff);
				if(onoff)
				{
                    if(p->topodev[i].enable)
                    {
                    	int countdown = COUNTDOWN_MAX;
                    	while(countdown--)
                    	{
                    		if(ct->topo_get_flag == 0 
								&& ct->topo_add_flag == 0
								&& ct->topo_delete_flag == 0
								&& ct->topo_login_flag == 0
								&& ct->topo_logout_flag == 0
								&& ct->pack_post_flag == 0
								)
							{
                				ret = Onenet_subdev_logout(ct, p->topodev[i].productKey, p->topodev[i].deviceName);
	                   		 	p->topodev[i].online = 0;
								break;
                    		}
							usleep(MESSAGE_TRANS_DELAY);
                    	}
                    }
				}
			}
            ret = 0;
			break;
		}
	}
}

void Onenet_Check_Topodev_Update(ct_t *ct, uint8_t *productID, uint8_t *deviceName)
{
	ct_ali_iot_t *p = ct->pa.mqtt_s.ali;
	int i = 0, is_add_topo = 1;
    uint8_t addr[32] = "";
    uint8_t deviceSecret[128] = "";
    plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;
    
    list_for_each_safe(p_list, p_q, &plc_list) 
    {
		p_elm = list_entry(p_list, plc_t, chn_node);
        for(i = 0; i < p_elm->toponode; i++)
        {
            if(!strcmp(p_elm->subdev[i].productKey, productID)
                && !strcmp(p_elm->subdev[i].deviceName, deviceName))
            {
                sprintf(addr, p_elm->subdev[i].devaddr);
                sprintf(deviceSecret, p_elm->subdev[i].deviceSecret);
                break;
            }
        }
    }
    if(strlen(addr) <= 0)
    {
        return;
    }
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "addr = %s\n", addr);
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->toponode = %d\n", p->toponode);
    for(i = 0; i < p->toponode; i++)
	{
		if(!strcmp(p->topodev[i].devaddr, addr)
            && !strcmp(p->topodev[i].productKey, productID) 
            && !strcmp(p->topodev[i].deviceName, deviceName)
            && !strcmp(p->topodev[i].deviceSecret, deviceSecret)
            )
		{
            is_add_topo = 0;
			break;
		}		
	}
    if(is_add_topo)
    {
        sprintf(p->topodev[i].devaddr, "%s", addr);
        sprintf(p->topodev[i].productKey, "%s", productID);
    	sprintf(p->topodev[i].deviceSecret, "%s", deviceSecret);
    	sprintf(p->topodev[i].deviceName, "%s", deviceName);
    	p->topodev[i].enable = 1;
    	p->topodev[i].online = 0;
    	p->toponode++;
    }
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->toponode = %d\n", p->toponode);
    #if 0
    for(i = 0; i < p->toponode; i++)
    {
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->topodev[%d].devaddr = %s\n", i, p->topodev[i].devaddr);
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->topodev[%d].productKey = %s\n", i, p->topodev[i].productKey);
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->topodev[%d].deviceSecret = %s\n", i, p->topodev[i].deviceSecret);
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->topodev[%d].deviceName = %s\n", i, p->topodev[i].deviceName);
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->topodev[%d].enable = %d\n", i, p->topodev[i].enable);
        DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->topodev[%d].online = %d\n", i, p->topodev[i].online);
    }
    #endif
}
int Pack_Onenet_Suvdev_Json_Node_L(ct_t *ct, uint8_t *buf)
{
    int i= 0, is_online = 0;
    ct_ali_iot_t *ali = ct->pa.mqtt_s.ali;
	int ret = 0;
	uint8_t temp[33*1000] = "";
	int now_time = time(0) - 28800 - 300;
	struct timeval    tv; 
	struct timezone tz; 
	gettimeofday(&tv, &tz); 
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;
    uint8_t productKey[128] = "";
    uint8_t deviceName[128] = "";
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
			if(elm->iv) continue;
			if(elm->rdwr == 2) continue;
			if(strstr(buf, elm->portid) != NULL)
			{
                for(i = 0; i < ali->toponode; i++)
	            {
                    if(!strcmp(elm->devaddr_str, ali->topodev[i].devaddr))
                    {
                        if(ali->topodev[i].online)
                        {
                            sprintf(productKey, ali->topodev[i].productKey);
                            sprintf(deviceName, ali->topodev[i].deviceName);
                            is_online = 1;
                        }
                        else
                        {
                            is_online = 0;
                        }
                        break;
                    }
                }
			}
		}
	}
    if(is_online)
    {
        uint8_t msgbuf[256] = "";
        memcpy(msgbuf, buf, strlen(buf)-1);
    	sprintf(temp, "{\"id\":\"%ld%03d\",\"version\":\"1.0\",\"params\":[{\"identity\":{\"productID\":\"%s\",\"deviceName\":\"%s\"},\"properties\":{%s}}]}", 
            now_time, (tv.tv_usec/1000), productKey, deviceName, msgbuf);
    	memset(buf, 0, sizeof(buf));
    	sprintf(buf, "%s", temp);
	    ret = strlen(buf);
    }
    else
    {
        ret = 0;
    }
	return ret;
}

int Onenet_Data_Message_Send(int mode, ct_t *ct, cJSON * root, uint8_t * method, uint8_t *buf)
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
			if(!strcmp(method, "thing/pack/post"))
			{		
				uint8_t *msg = cJSON_PrintUnformatted(root);
				common_history_msg_store(ct, msg);
				free(msg);
			}
		}
	}
	else 
	{
		sleep(1);
		uint8_t *msg;
		if(mode == 1)
		{
			msg = buf;
		}
		else
		{
			msg = cJSON_Print(root);
		}
		ret = strlen(msg);
		PRINT_APP_TRACE(msg, ret);
		if(!strcmp(method, "thing/sub/topo/get"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, ali->topo_get);
			result = mosquitto_publish(p->mosq, NULL, ali->topo_get, ret, msg, 1, false);
		}
        else if(!strcmp(method, "thing/sub/topo/add"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, ali->topo_add);
			result = mosquitto_publish(p->mosq, NULL, ali->topo_add, ret, msg, 1, false);
		}
        else if(!strcmp(method, "thing/sub/topo/delete"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, ali->topo_delete);
			result = mosquitto_publish(p->mosq, NULL, ali->topo_delete, ret, msg, 1, false);
		}
        else if(!strcmp(method, "thing/sub/topo/change/reply"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, ali->topo_change_reply);
			result = mosquitto_publish(p->mosq, NULL, ali->topo_change_reply, ret, msg, 1, false);
		}
        else if(!strcmp(method, "thing/sub/topo/login"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, ali->login);
			result = mosquitto_publish(p->mosq, NULL, ali->login, ret, msg, 1, false);
		}
        else if(!strcmp(method, "thing/sub/topo/logout"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, ali->logout);
			result = mosquitto_publish(p->mosq, NULL, ali->logout, ret, msg, 1, false);
		}
        else if(!strcmp(method, "thing/pack/post"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, ali->property_pack_post);
			result = mosquitto_publish(p->mosq, NULL, ali->property_pack_post, ret, msg, 1, false);
		}
        else if(!strcmp(method, "thing/sub/property/get_reply"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, ali->property_get_reply);
			result = mosquitto_publish(p->mosq, NULL, ali->property_get_reply, ret, msg, 1, false);
		}
        else if(!strcmp(method, "thing/sub/property/set_reply"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, ali->property_set_reply);
			result = mosquitto_publish(p->mosq, NULL, ali->property_set_reply, ret, msg, 1, false);
		}
		free(msg);
	}
	return result;
}

void Onenet_Check_AcqTimeout(ct_t *ct)
{
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;
	int now_time = time(0) - 28800;
    int i = 0;
    ct_ali_iot_t *p = ct->pa.mqtt_s.ali;
    //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->toponode = %d\n", p->toponode);
    APP_TRACE("[%s][%s][%d]====================p->toponode = %d\n",__FILE__,__FUNCTION__,__LINE__, p->toponode);
	for(i = 0; i < p->toponode; i++)
	{
        list_for_each_safe(p_list, p_q, &plc_list) 
    	{
    		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->toponode = %d\n", p->toponode);
    		p_elm = list_entry(p_list, plc_t, chn_node);
    		plc_data_node_t *elm;
    		struct list_head *list;
    		struct list_head *q;
    		if(!(p_elm->bindcenter==0||p_elm->bindcenter==(ct->idx+1))) continue;
    		list_for_each_safe(list, q, &p_elm->plc_data_list)
    		{
    			elm = list_entry(list, plc_data_node_t, node);
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "elm->devaddr_str = %s, p->topodev[%d].devaddr = %s\n", elm->devaddr_str, i, p->topodev[i].devaddr);
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "now_time = %d\n", now_time);
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "elm->acq_time = %d\n", elm->acq_time);
    			if(now_time - elm->acq_time >= atoi(nvram_default_get("acq_byond_time", "300")))
    			{
    				APP_TRACE("[%s][%s][%d]====================\n",__FILE__,__FUNCTION__,__LINE__);
    				elm->slave_off = 1;
    			}
    			else
    			{
    				APP_TRACE("[%s][%s][%d]====================elm->devaddr_str = %s\n",__FILE__,__FUNCTION__,__LINE__, elm->devaddr_str);
					APP_TRACE("[%s][%s][%d]====================p->topodev[%d].devaddr = %s\n",__FILE__,__FUNCTION__,__LINE__, i, p->topodev[i].devaddr);
    				elm->slave_off = 0;
    			}
                if(!strcmp(elm->devaddr_str, p->topodev[i].devaddr))  
                {
                	APP_TRACE("[%s][%s][%d]====================elm->slave_off = %d\n",__FILE__,__FUNCTION__,__LINE__, elm->slave_off);
                    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "elm->slave_off = %d\n", elm->slave_off);
        			Onenet_Check_Subdev_Connect_Proc(ct, elm->devaddr_str, elm->slave_off);
                    break;
                }
    		}
    	}
	}
}
void Onenet_Check_Subdev_Topo_Proc(ct_t  *ct)
{
	int check_time = 0;
    int ret = 0;
	uint8_t ali_subdev_check_cycle[64] = "";
	ct_ali_iot_t *p = ct->pa.mqtt_s.ali;
	sprintf(ali_subdev_check_cycle, "ali_subdev_check_cycle%d", ct->idx+1);
	check_time = atoi(nvram_default_get(ali_subdev_check_cycle, "60"));
	time_t time_now;
	time(&time_now);
    uint8_t connstat[48]="";
	sprintf(connstat, "connstat%d", ct->idx+1);
    p->last_time_subcheck = time_now;
	APP_TRACE("[%s][%s][%d]====================\n",__FILE__,__FUNCTION__,__LINE__);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "check_time = %d\n", check_time);
	while(1)
	{
        if(nvram_match(connstat,"1"))
        {
            time(&time_now);
        	if(time_now-p->last_time_subcheck >= check_time)
        	{
        		p->last_time_subcheck = time_now;
				APP_TRACE("[%s][%s][%d]====================\n",__FILE__,__FUNCTION__,__LINE__);
				int countdown = COUNTDOWN_MAX;
				/*while(countdown--)
				{
					if(ct->topo_get_flag == 0 
						&& ct->topo_add_flag == 0
						&& ct->topo_delete_flag == 0
						&& ct->topo_login_flag == 0
						&& ct->topo_logout_flag == 0
						&& ct->pack_post_flag == 0
						)
					{
	        			Onenet_topo_get(ct);
						break;
					}
					usleep(MESSAGE_TRANS_DELAY);
				}*/
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "countdown = %d\n", countdown);
				APP_TRACE("[%s][%s][%d]====================ct->topo_get_flag = %d\n",__FILE__,__FUNCTION__,__LINE__, ct->topo_get_flag);
				APP_TRACE("[%s][%s][%d]====================ct->topo_add_flag = %d\n",__FILE__,__FUNCTION__,__LINE__, ct->topo_add_flag);
				APP_TRACE("[%s][%s][%d]====================ct->topo_delete_flag = %d\n",__FILE__,__FUNCTION__,__LINE__, ct->topo_delete_flag);
				APP_TRACE("[%s][%s][%d]====================ct->topo_login_flag = %d\n",__FILE__,__FUNCTION__,__LINE__, ct->topo_login_flag);
				APP_TRACE("[%s][%s][%d]====================ct->topo_logout_flag = %d\n",__FILE__,__FUNCTION__,__LINE__, ct->topo_logout_flag);
				APP_TRACE("[%s][%s][%d]====================ct->pack_post_flag = %d\n",__FILE__,__FUNCTION__,__LINE__, ct->pack_post_flag);
				while(1)
				{
					if(ct->topo_get_flag == 0 
						&& ct->topo_add_flag == 0
						&& ct->topo_delete_flag == 0
						&& ct->topo_login_flag == 0
						&& ct->topo_logout_flag == 0
						&& ct->pack_post_flag == 0
						)
					{
						APP_TRACE("[%s][%s][%d]====================check_time = %d\n",__FILE__,__FUNCTION__,__LINE__, check_time);
		                plc_t *p_elm;
		            	struct list_head *p_list;
		            	struct list_head *p_q;
		                int i = 0;
		                list_for_each_safe(p_list, p_q, &plc_list) 
		                {
		            		p_elm = list_entry(p_list, plc_t, chn_node);
		                    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "[p_elm->chn : %d]p_elm->toponode = %d\n", p_elm->chn, p_elm->toponode);
							APP_TRACE("[%s][%s][%d][p_elm->chn : %d]p_elm->toponode = %d\n",__FILE__,__FUNCTION__,__LINE__, p_elm->chn, p_elm->toponode);
		                    for(i = 0; i < p_elm->toponode; i++)
		                    {
		                    	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p_elm->subdev[%d].productKey = %s\n", i, p_elm->subdev[i].productKey);
		                    	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p_elm->subdev[%d].deviceName = %s\n", i, p_elm->subdev[i].deviceName);
								DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p_elm->subdev[%d].deviceSecret = %s\n", i, p_elm->subdev[i].deviceSecret);
								DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "topodev[%d].enable = %d\n", i, p->topodev[i].enable);
								APP_TRACE("[%s][%s][%d]p_elm->subdev[%d].productKey = %s\n",__FILE__,__FUNCTION__,__LINE__, i, p_elm->subdev[i].productKey);
								APP_TRACE("[%s][%s][%d]p_elm->subdev[%d].deviceName = %s\n",__FILE__,__FUNCTION__,__LINE__, i, p_elm->subdev[i].deviceName);
								APP_TRACE("[%s][%s][%d]p_elm->subdev[%d].deviceSecret = %s\n",__FILE__,__FUNCTION__,__LINE__, i, p_elm->subdev[i].deviceSecret);
								APP_TRACE("[%s][%s][%d]topodev[%d].enable = %d\n",__FILE__,__FUNCTION__,__LINE__, i, p->topodev[i].enable);
								if(!p->topodev[i].enable)
		                        {
		                        	int countdown_2 = 5;
		                        	while(countdown_2--)
									{
			                        	if(ct->topo_get_flag == 0 
											&& ct->topo_add_flag == 0
											&& ct->topo_delete_flag == 0
											&& ct->topo_login_flag == 0
											&& ct->topo_logout_flag == 0
											&& ct->pack_post_flag == 0
											)
										{
			                            	Onenet_topo_add(ct, p_elm->subdev[i].productKey, p_elm->subdev[i].deviceName, p_elm->subdev[i].deviceSecret);
											p->topodev[i].enable = 1;
											Onenet_Check_Topodev_Update(ct, p_elm->subdev[i].productKey, p_elm->subdev[i].deviceName);
											break;
										}
										usleep(MESSAGE_TRANS_DELAY);
		                        	}
		                        }
		                    }
		                }
						break;
					}
					usleep(MESSAGE_TRANS_DELAY);
					time(&time_now);
					if(time_now-p->last_time_subcheck >= (check_time-2))
					{
						break;
					}
				}
				Onenet_Check_AcqTimeout(ct);
        	}
        }
        usleep(MESSAGE_TRANS_DELAY);
	}
}

void Onenet_Publish_Message_Hander(ct_t *ct, struct mosquitto *mosq, const struct mosquitto_message *message)
{
    cJSON* root = cJSON_Parse(message->payload);
	if(root == NULL)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Error before: [%s]\n", cJSON_GetErrorPtr());
        return;
	}
	ct_ali_iot_t *p = ct->pa.mqtt_s.ali;
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "message->topic = %s\n", message->topic);
	if(strcasestr(message->topic, "thing/sub/topo/get/reply") != NULL)
	{
        Onenet_topo_get_reply(ct, root);
		ct->topo_get_flag = 0;
	}
	else if(strcasestr(message->topic, "thing/sub/topo/add/reply") != NULL)
	{
        Onenet_subdev_reply(ct, root);
		ct->topo_add_flag = 0;
	}
	else if(strcasestr(message->topic, "thing/sub/topo/delete/reply") != NULL)
	{
        Onenet_subdev_reply(ct, root);
		ct->topo_delete_flag = 0;
	}
	else if(strcasestr(message->topic, "thing/sub/login/reply") != NULL)
	{
        Onenet_subdev_reply(ct, root);
		ct->topo_login_flag = 0;
	}
	else if(strcasestr(message->topic, "thing/sub/logout/reply") != NULL)
	{
        Onenet_subdev_reply(ct, root);
		ct->topo_logout_flag = 0;
	}
    else if(strcasestr(message->topic, "thing/sub/topo/change") != NULL)
	{
		ct->curr_flag = 1;
        Onenet_topo_change_reply(ct, root);
		ct->curr_flag = 0;
	}
    else if(strcasestr(message->topic, "thing/sub/property/get") != NULL)
	{
        Onenet_property_get_reply(ct, root);
	}
    else if(strcasestr(message->topic, "thing/sub/property/set") != NULL)
	{
        Onenet_property_set_reply(ct, root);
	}
    else if(strcasestr(message->topic, "thing/pack/post/reply") != NULL
        )
	{
		Onenet_subdev_reply(ct, root);
		ct->pack_post_flag = 0;
	}
    cJSON_Delete(root);	
}
void Onenet_Periodic_Reporting(ct_t *ct)
{
	int totil_node = 0;
	int ret = 0;
	uint8_t connect_type[128] = "";
	sprintf(connect_type, "connect_type%d", ct->idx+1);
	ct_mqtt_t *pt = &ct->pa.mqtt_s;
	cJSON * root =  cJSON_CreateObject();
	if(nvram_match(connect_type, "1"))
	{
		totil_node = Onenet_property_pack_post(ct, root);
	}
	else
	{
        uint8_t temp[1024*100]="";
        ret = 0;//Report_Onenet_Studio_InfoMsg_v25(ct, temp);	
		/*if(ret > 0)
		{
			Onenet_Iot_Mqtt_Send_v25(ct, temp,  ret);
		}	
		sleep(2);
        ret = 0;
        memset(temp, 0, sizeof(temp));*/
		ret = Report_Onenet_Studio_Msg_v25(ct, temp);
		if(ret > 0)
		{
			uint8_t temp_bak[1024*100]="";
			memcpy(temp_bak, temp, ret-1);
			Onenet_Iot_Mqtt_Send_v25(ct, temp_bak,  ret-1);
		}
        return;
	}
	if(totil_node > 0)
	{
		if(nvram_match(connect_type, "1"))
		{
		    //Onenet_Data_Message_Send(0, ct, root, "thing/pack/post", "");
			uint8_t connstat[48]="";
			sprintf(connstat, "connstat%d", ct->idx+1);
			if(0 == atoi(nvram_safe_get(connstat))) 
			{
				if(1 == pt->datastore) 
				{
					Onenet_Data_Message_Send(0, ct, root, "thing/pack/post", "");
				}
			}
			else
			{
				memset(ct->curr_msg, 0, sizeof(ct->curr_msg));
				memset(ct->curr_method, 0, sizeof(ct->curr_method));
				strcpy(ct->curr_msg, cJSON_Print(root));
				sprintf(ct->curr_method, "%s", "thing/pack/post");
				ct->pack_post_flag = 1;
				//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "ct->curr_msg = \n");
				//PRINT_APP_TRACE(ct->curr_msg, strlen(ct->curr_msg));
			}
		}
	}
	cJSON_Delete(root);
}

void Onenet_Curr_Send(ct_t *ct)
{
	if(ct->topo_get_flag == 1)
	{
		if(strcasestr(ct->curr_method, "thing/sub/topo/get"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "========\n");
			int countdown = COUNTDOWN_MAX;
            while(countdown--)
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "ct->pack_post_flag = %d\n", ct->pack_post_flag);
				if(ct->topo_add_flag == 0
					&& ct->topo_delete_flag == 0
					&& ct->topo_login_flag == 0
					&& ct->topo_logout_flag == 0
					&& ct->pack_post_flag == 0
					)
				{
					Onenet_Data_Message_Send(1, ct, NULL, ct->curr_method, ct->curr_msg);
					ct->topo_get_flag = 2;
					break;
				}
				else
				{
					ct->topo_get_flag = 0;
				}
				usleep(MESSAGE_TRANS_DELAY);
			}
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "========\n");
		}
	}
	else if(ct->topo_add_flag == 1)
	{
		if(strcasestr(ct->curr_method, "thing/sub/topo/add"))
		{
			int countdown = COUNTDOWN_MAX;
            while(countdown--)
			{
				if(ct->topo_get_flag == 0 
					&& ct->topo_delete_flag == 0
					&& ct->topo_login_flag == 0
					&& ct->topo_logout_flag == 0
					&& ct->pack_post_flag == 0
					)
				{
					Onenet_Data_Message_Send(1, ct, NULL, ct->curr_method, ct->curr_msg);
					ct->topo_add_flag = 2;
					break;
				}
				else
				{
					ct->topo_add_flag = 0;
				}
				usleep(MESSAGE_TRANS_DELAY);
			}
		}
	}
	else if(ct->topo_delete_flag == 1)
	{
		if(strcasestr(ct->curr_method, "thing/sub/topo/delete"))
		{
			int countdown = COUNTDOWN_MAX;
            while(countdown--)
			{
				if(ct->topo_get_flag == 0 
					&& ct->topo_add_flag == 0
					&& ct->topo_login_flag == 0
					&& ct->topo_logout_flag == 0
					&& ct->pack_post_flag == 0
					)
				{
					Onenet_Data_Message_Send(1, ct, NULL, ct->curr_method, ct->curr_msg);
					ct->topo_delete_flag = 2;
					break;
				}
				else
				{
					ct->topo_delete_flag = 0;
				}
				usleep(MESSAGE_TRANS_DELAY);
			}
		}
	}
	else if(ct->topo_login_flag == 1)
	{
		if(strcasestr(ct->curr_method, "thing/sub/topo/login"))
		{
			int countdown = COUNTDOWN_MAX;
            while(countdown--)
			{
				if(ct->topo_get_flag == 0 
					&& ct->topo_add_flag == 0
					&& ct->topo_delete_flag == 0
					&& ct->topo_logout_flag == 0
					&& ct->pack_post_flag == 0
					)
				{
					Onenet_Data_Message_Send(1, ct, NULL, ct->curr_method, ct->curr_msg);
					ct->topo_login_flag = 2;
					break;
				}
				else
				{
					ct->topo_login_flag = 0;
				}
				usleep(MESSAGE_TRANS_DELAY);
			}
		}
	}
	else if(ct->topo_logout_flag == 1)
	{
		if(strcasestr(ct->curr_method, "thing/sub/topo/logout"))
		{
			int countdown = COUNTDOWN_MAX;
            while(countdown--)
			{
				if(ct->topo_get_flag == 0 
					&& ct->topo_add_flag == 0
					&& ct->topo_delete_flag == 0
					&& ct->topo_login_flag == 0
					&& ct->pack_post_flag == 0
					)
				{
					Onenet_Data_Message_Send(1, ct, NULL, ct->curr_method, ct->curr_msg);
					ct->topo_logout_flag = 2;
					break;
				}
				else
				{
					ct->topo_logout_flag = 0;
				}
				usleep(MESSAGE_TRANS_DELAY);
			}
		}
	}
	else if(ct->pack_post_flag == 1)
	{
		if(strcasestr(ct->curr_method, "thing/pack/post"))
		{
			int countdown = COUNTDOWN_MAX;
            while(countdown--)
			{
				if(ct->topo_get_flag == 0 
					&& ct->topo_add_flag == 0
					&& ct->topo_delete_flag == 0
					&& ct->topo_login_flag == 0
					&& ct->topo_logout_flag == 0
					)
				{
					Onenet_Data_Message_Send(1, ct, NULL, ct->curr_method, ct->curr_msg);
					ct->pack_post_flag = 2;
					break;
				}
				else
				{
					ct->pack_post_flag = 0;
				}
				usleep(MESSAGE_TRANS_DELAY);
			}
		}
	}
	else if(ct->curr_flag == 1)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "=========================ct->curr_method = %s\n", ct->curr_method);
		if(strcasestr(ct->curr_method, "thing/sub/topo/change/reply")
			|| strcasestr(ct->curr_method, "thing/sub/property/get_reply")
			|| strcasestr(ct->curr_method, "thing/sub/property/set_reply")
			)
		{
			Onenet_Data_Message_Send(1, ct, NULL, ct->curr_method, ct->curr_msg);
		}
		ct->curr_flag = 0;
	}
}

void report_onenet(ct_t *ct, int trnspro, int svrchn, time_t timenow)
{
    if(trnspro==TRNS_PROTO_ONENET_STUDIO)
    {
    	/*uint8_t connect_type[128] = "";
        uint8_t onenet_subdev_check_cycle[128] = "";
        sprintf(connect_type, "connect_type%d", svrchn);
        sprintf(onenet_subdev_check_cycle, "ali_subdev_check_cycle%d", svrchn);
        int subdev_check_cycle = atoi(nvram_default_get(onenet_subdev_check_cycle, "10"));
		if(nvram_match(connect_type, "1"))
        {
        	ct_ali_iot_t *ali = ct->pa.mqtt_s.ali;
            if(timenow-ali->last_time_acqcheck>=subdev_check_cycle)
            {
            	ali->last_time_acqcheck = timenow;
				Onenet_Check_AcqTimeout(ct);
            }
		}*/
    }
}

