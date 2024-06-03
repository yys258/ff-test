#include <stdio.h>
#include <stdlib.h>
#include <string.h>  
#include <unistd.h>  
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include "mosquitto.h"
#include "common.h"
#include <math.h>
#include <sys/vfs.h>
#include "log.h"


void history_replace(char *oldstr, char *newstr, char *oldsubstr, char *newsubstr)
{
	int i, j;
	int nLen = strlen(oldstr);
	int nLenSub = strlen(oldsubstr);
	for(i=0, j=0; i<nLen;)
	{
		if(0 == strncmp(oldstr+i, oldsubstr, nLenSub))
		{
			strcat(newstr+j, newsubstr);
			j += strlen(newsubstr);
			i += nLenSub;
		}
		else
		{
			newstr[j++] = oldstr[i++];
		}
	}
}

int smtgw_create_history_data_sqlite(void *arg)
{
	ct_t *ct  = (ct_t *)arg;
	int chn = ct->idx+1;
	char * errorMessage = NULL;
	unsigned char sqlite_name[64] = "";
	sprintf(sqlite_name, "/tmp/sda1/MQTT_HISTORY_DATA%d.db", chn);
	int iResult = sqlite3_open(sqlite_name, &ct->db);
	if (SQLITE_OK != iResult)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "can't open database: %s\n", sqlite3_errmsg(ct->db));
		sqlite3_close(ct->db);
		return -1;
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "create MQTT_HISTORY_DATA%d.db success.\n", chn);
		return 0;
	}
}

int smtgw_create_history_data_table(ct_t *ct)
{
	/* 创建表 */
	char * errorMessage = NULL;

	char sql[256] = "";
	unsigned char filename[128] = "";
	struct tm *p, pp;
	time_t timep;
	time(&timep);

	localtime_r(&timep, &pp);
	p = &pp;
	
	int year = p->tm_year + 1900;
	unsigned char mon = p->tm_mon + 1;
	unsigned char day = p->tm_mday;
	unsigned char hour = p->tm_hour;
	sprintf(filename, "FF_BKDATA_C%d_%04d%02d%02d", ct->idx+1, year, mon, day);
	sprintf(sql, "CREATE TABLE %s(\
			ID INTEGER PRIMARY KEY AUTOINCREMENT,\
			HISTORY_FLAG INTEGER,\
			SAVE_ABSOLUTETIME  INTEGER,\
			SAVE_RELATIVETIME        CHAR(64),\
			HISTORY_DATA        CHAR(1024));", filename);
	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "~~~~~~~~~~~~sql = %s\n", sql);
	int iResult = sqlite3_exec(ct->db, sql, 0, 0, &errorMessage);
	if (iResult != SQLITE_OK ) 
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "SQL error: %s\n", errorMessage);
        sqlite3_free(errorMessage);        
    } 
	else 
    {    
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Table XasnHistoryData created successfully\n");
    }
}
int smtgw_write_history_data_table(ct_t *ct, char *msg, int mode)
{
	char * errorMessage = NULL;
	char sql1[HISTORY_BUF_LEN] = "";
	unsigned char filename[128] = "";
	struct tm *p, pp;
	time_t timep;
	time(&timep);
	unsigned char msg_new[HISTORY_BUF_LEN] = "";
	int now_time = time(0) - 28800;
	localtime_r(&timep, &pp);
	p = &pp;
	history_replace(msg, msg_new, "\"", "+");
	int year = p->tm_year + 1900;
	unsigned char mon = p->tm_mon + 1;
	unsigned char day = p->tm_mday;
	unsigned char hour = p->tm_hour;
	unsigned char min = p->tm_min;
	unsigned char sec = p->tm_sec;
	sprintf(filename, "FF_BKDATA_C%d_%04d%02d%02d", ct->idx+1, year, mon, day);
	sprintf(sql1, "INSERT INTO '%s' VALUES(NULL,%d,%ld,\"%04d-%02d-%02d %02d:%02d:%02d\",\"%s\");", 
		filename, 
		mode, 
		now_time,
		year, 
		mon, 
		day, 
		hour, 
		min, 
		sec, 
		msg_new);
	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "~~~~~~~~~~~~sql1 = %s\n", sql1);
	int result = sqlite3_exec(ct->db, sql1, NULL, NULL, &errorMessage);
	if( result != SQLITE_OK )
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "SQL error: %s\n", errorMessage);
		sqlite3_free(errorMessage);
	}
}
int smtgw_read_history_data_table(ct_t *ct)
{
	ct_mqtt_t *mp = &ct->pa.mqtt_s;
	char * errorMessage = NULL;
	char sql[128] = "";
	int nrow = 0, ncolumn = 0, i = 0;
	int row = 0, column = 0, j = 0;
	char **azResult=NULL;
	char **Result=NULL;
	int result = sqlite3_get_table(ct->db,"SELECT name FROM sqlite_master WHERE type='table' ORDER BY name",
		&azResult,
		&nrow,
		&ncolumn,
		&errorMessage);
	if( result == SQLITE_OK )
	{
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "nrow=%d ncolumn=%d\n",nrow,ncolumn);
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "the result is:\n");
		for(i=0; i<(nrow+1)*ncolumn; i++)
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "azResult[%d]=%s\n",i,azResult[i]);
			memset(sql, 0, sizeof(sql));
			sprintf(sql, "select *from %s where HISTORY_FLAG = 1", azResult[i]);
			unsigned char sql_time[128] = "";
			int ID = 0;
			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "~~~~~~~~~~~sql = %s\n", sql);
			sqlite3_get_table(ct->db, sql , &Result , &row , &column , &errorMessage );
			for(j=0; j<(row+1)*column; j++)
			{
				if(strlen(Result[j]) > 0)
				{
					//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "~~~~~~~~~~~Result[%d] = %s\n", j, Result[j]);
					if(j > 4)
					{
						//ID
						if(j%5 == 0)
						{
							ID = atoi(Result[j]);
							//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "ID = %d\n", ID);
						}
						//HISTORY_FLAG
						if(j%5 == 1)
						{
							//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "HISTORY_FLAG = %s\n", Result[j]);
							memset(sql, 0, sizeof(sql));
							sprintf(sql, "UPDATE %s SET HISTORY_FLAG = 0 WHERE ID = %d", azResult[i], ID);
							result = sqlite3_exec(ct->db, sql, 0, 0, &errorMessage);
							if (result != SQLITE_OK ) 
							{
								DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "SQL error: %s\n", errorMessage);
						        sqlite3_free(errorMessage);        
						    } 
							else 
						    {    
								//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Table %s update successfully\n", azResult[i]);
						    }
						}
						//SAVE_ABSOLUTETIME
						if(j%5 == 2)
						{
							//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "SAVE_ABSOLUTETIME = %s\n", Result[j]);
							sprintf(sql_time, Result[j]);
						}
						//SAVE_RELATIVETIME
						if(j%5 == 3)
						{
							//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "SAVE_RELATIVETIME = %s\n", Result[j]);
						}
						//HISTORY_DATA
						if(j%5 == 4)
						{
							unsigned char msg_new[HISTORY_BUF_LEN] = "";
							history_replace(Result[j], msg_new, "+", "\"");
							cJSON* root = cJSON_Parse(msg_new);
							if(root == NULL)
							{
								DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Error before: [%s]\n", cJSON_GetErrorPtr());
							}
							else
							{
								memset(msg_new, 0, sizeof(msg_new));
								extract_mqtt_data(root, sql_time, NULL, 0, msg_new);
								smtgw_set_mqtt_time();

								mosquitto_publish(mp->mosq, NULL, "history_reply", strlen(msg_new), msg_new, 1, false);
								memset(sql_time, 0, sizeof(sql_time));
								usleep(10*1000);
							}
							cJSON_Delete(root);
						}
					}
				}
			}
		}
	    //dbResult就是查询结果，row和col分别是返回结果集的行数（包含表头）和列数
	    sqlite3_free_table(azResult);
		sqlite3_free_table(Result);
	}
	else
	{
	    //szError是错误描述信息
	    sqlite3_free(errorMessage);
	}
}
void extract_mqtt_data(cJSON * root, char *timestamp, unsigned char data[1024][128], int num, unsigned char *msg)
{
	cJSON * rootObj =  cJSON_CreateObject();
	cJSON_AddItemToObject(rootObj, "did", cJSON_CreateString(nvram_safe_get("SN")));
	cJSON_AddItemToObject(rootObj, "timestamp", cJSON_CreateString(timestamp));
	
	cJSON* content = cJSON_GetObjectItem(root, "content");
	if(content != NULL)
	{
		int i = 0, j = 0;
		for(i = 0; i < cJSON_GetArraySize(content); i++)
		{
			cJSON * dataObj =  cJSON_GetArrayItem(content, i);
			if(dataObj != NULL)
			{
				cJSON* addr = cJSON_GetObjectItem(dataObj, "addr");
				cJSON* addrv = cJSON_GetObjectItem(dataObj, "addrv");
				if(addr != NULL && addrv != NULL)
				{
					//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "addr: %s\n", addr->valuestring);
					//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "addrv: %s\n", addrv->valuestring);
					if(data == NULL)
					{
						cJSON_AddItemToObject(rootObj, addr->valuestring, cJSON_CreateString(addrv->valuestring));
					}
					else
					{
						for(j = 0; j < num; j++)
						{
							if(!strcmp(addr->valuestring, data[j]))
							{
								cJSON_AddItemToObject(rootObj, addr->valuestring, cJSON_CreateString(addrv->valuestring));
								break;
							}
						}
					}
				}
			}
		}	
	}
	sprintf(msg, cJSON_Print(rootObj));
	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "msg: [%s]\n", msg);
	cJSON_Delete(rootObj);
}
int smtgw_read_history_data_table_where_timestamp(ct_t *ct, char *timestamp, unsigned char data[1024][128], int num)
{
	int ret = 0;
	ct_mqtt_t *mp = &ct->pa.mqtt_s;
	char * errorMessage = NULL;
	char sql[128] = "";
	int nrow = 0, ncolumn = 0, i = 0;
	int row = 0, column = 0, j = 0;
	char **azResult=NULL;
	char **Result=NULL;
	int result = sqlite3_get_table(ct->db,"SELECT name FROM sqlite_master WHERE type='table' ORDER BY name",
		&azResult,
		&nrow,
		&ncolumn,
		&errorMessage);
	if( result == SQLITE_OK )
	{
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "nrow=%d ncolumn=%d\n",nrow,ncolumn);
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "the result is:\n");
		for(i=0; i<(nrow+1)*ncolumn; i++)
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "azResult[%d]=%s\n",i,azResult[i]);
			memset(sql, 0, sizeof(sql));
			sprintf(sql, "select *from %s where HISTORY_FLAG = 0", azResult[i]);
			unsigned char sql_time[128] = "";
			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "~~~~~~~~~~~sql = %s\n", sql);
			sqlite3_get_table(ct->db, sql , &Result , &row , &column , &errorMessage );
			for(j=0; j<(row+1)*column; j++)
			{
				if(strlen(Result[j]) > 0)
				{
					//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "~~~~~~~~~~~Result[%d] = %s\n", j, Result[j]);
					if(j > 4)
					{
						//ID
						if(j%5 == 0)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "ID = %s\n", Result[j]);
						}
						//HISTORY_FLAG
						if(j%5 == 1)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "HISTORY_FLAG = %s\n", Result[j]);
						}
						//SAVE_ABSOLUTETIME
						if(j%5 == 2)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "SAVE_ABSOLUTETIME = %s\n", Result[j]);
							sprintf(sql_time, Result[j]);
						}
						//SAVE_RELATIVETIME
						if(j%5 == 3)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "SAVE_RELATIVETIME = %s\n", Result[j]);
						}
						//HISTORY_DATA
						if(j%5 == 4)
						{
							if(!strcmp(sql_time, timestamp))
							{
								unsigned char msg_new[HISTORY_BUF_LEN] = "";
								history_replace(Result[j], msg_new, "+", "\"");
								cJSON* root = cJSON_Parse(msg_new);
								if(root == NULL)
								{
									DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Error before: [%s]\n", cJSON_GetErrorPtr());
								}
								else
								{
									memset(msg_new, 0, sizeof(msg_new));
									extract_mqtt_data(root, sql_time, data, num, msg_new);
									smtgw_set_mqtt_time();

									mosquitto_publish(mp->mosq, NULL, "history_reply", strlen(msg_new), msg_new, 1, false);
									memset(sql_time, 0, sizeof(sql_time));
									usleep(10*1000);
									ret = 1;
								}
								cJSON_Delete(root);
							}
						}
					}
				}
			}
		}
	    //dbResult就是查询结果，row和col分别是返回结果集的行数（包含表头）和列数
	    sqlite3_free_table(azResult);
		sqlite3_free_table(Result);
	}
	else
	{
	    //szError是错误描述信息
	    sqlite3_free(errorMessage);
	}
	return ret;
}


int smtgw_read_history_data_table_where_timeslot(ct_t *ct, char *begni, char *end, unsigned char data[1024][128], int num)
{
	int ret = 0;
	ct_mqtt_t *mp = &ct->pa.mqtt_s;
	char * errorMessage = NULL;
	char sql[128] = "";
	int nrow = 0, ncolumn = 0, i = 0;
	int row = 0, column = 0, j = 0;
	char **azResult=NULL;
	char **Result=NULL;
	int result = sqlite3_get_table(ct->db,"SELECT name FROM sqlite_master WHERE type='table' ORDER BY name",
		&azResult,
		&nrow,
		&ncolumn,
		&errorMessage);
	if( result == SQLITE_OK )
	{
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "nrow=%d ncolumn=%d\n",nrow,ncolumn);
		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "the result is:\n");
		for(i=0; i<(nrow+1)*ncolumn; i++)
		{
			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "azResult[%d]=%s\n",i,azResult[i]);
			memset(sql, 0, sizeof(sql));
			sprintf(sql, "select *from %s where HISTORY_FLAG = 0", azResult[i]);
			unsigned char sql_time[128] = "";
			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "~~~~~~~~~~~sql = %s\n", sql);
			sqlite3_get_table(ct->db, sql , &Result , &row , &column , &errorMessage );
			for(j=0; j<(row+1)*column; j++)
			{
				if(strlen(Result[j]) > 0)
				{
					//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "~~~~~~~~~~~Result[%d] = %s\n", j, Result[j]);
					if(j > 4)
					{
						//ID
						if(j%5 == 0)
						{
							//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "ID = %s\n", Result[j]);
						}
						//HISTORY_FLAG
						if(j%5 == 1)
						{
							//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "HISTORY_FLAG = %s\n", Result[j]);
						}
						//SAVE_ABSOLUTETIME
						if(j%5 == 2)
						{
							//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "SAVE_ABSOLUTETIME = %s\n", Result[j]);
							sprintf(sql_time, Result[j]);
						}
						//SAVE_RELATIVETIME
						if(j%5 == 3)
						{
							//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "SAVE_RELATIVETIME = %s\n", Result[j]);
						}
						//HISTORY_DATA
						if(j%5 == 4)
						{
							if(atoi(sql_time) >= atoi(begni) && atoi(sql_time) <= atoi(end))
							{
								unsigned char msg_new[HISTORY_BUF_LEN] = "";
								history_replace(Result[j], msg_new, "+", "\"");
                                //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "msg_new = %s\n", msg_new);
								cJSON* root = cJSON_Parse(msg_new);
								if(root == NULL)
								{
									DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Error before: [%s]\n", cJSON_GetErrorPtr());
								}
								else
								{
#ifdef HAVE_FF6251100081521B
#else
									extract_mqtt_data(root, sql_time, data, num, msg_new);
#endif
									smtgw_set_mqtt_time();

									/*while(mp->history_data.datalen)
									{
										usleep(100*1000);
										//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "wait restore_packlen = 0");
									}
									/*mp->history_data.datalen= strlen(msg_new);
									memcpy(mp->history_data.data, msg_new, mp->history_data.datalen);
									mp->history_data.send_flag = 1;*/
#ifdef HAVE_FF6251100081521B
                                    mosquitto_publish(mp->mosq, NULL, mp->history, strlen(msg_new), msg_new, 1, false);
#else
									mosquitto_publish(mp->mosq, NULL, "history_reply", strlen(msg_new), msg_new, 1, false);
#endif
                                    memset(msg_new, 0, sizeof(msg_new));
									memset(sql_time, 0, sizeof(sql_time));
									usleep(10*1000);
									ret = 1;
								}
								cJSON_Delete(root);
							}
						}
					}
				}
			}
		}
	    //dbResult就是查询结果，row和col分别是返回结果集的行数（包含表头）和列数
	    sqlite3_free_table(azResult);
		sqlite3_free_table(Result);
	}
	else
	{
	    //szError是错误描述信息
	    sqlite3_free(errorMessage);
	}
	return ret;
}
void history_cack(ct_t *ct, int sn, unsigned char *did, int method, int code)
{
	int ret = 0, result = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	cJSON * root =  cJSON_CreateObject();
	cJSON_AddItemToObject(root, "sn", cJSON_CreateNumber(sn));
	cJSON_AddItemToObject(root, "did", cJSON_CreateString(did));
	cJSON_AddItemToObject(root, "method", cJSON_CreateNumber(method));
	cJSON_AddItemToObject(root, "code", cJSON_CreateNumber(code));
	char *msg = cJSON_Print(root);
	ret = strlen(msg);
	PRINT_APP_TRACE(msg, ret);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", ret, "history_cack");
	result = mosquitto_publish(p->mosq, NULL, "history_cack", ret, msg, 1, false);
	free(msg);
	cJSON_Delete(root);
}
void parse_ff_json_data(ct_t *ct, const struct mosquitto_message *message)
{
	int ret = 0;
	PRINT_APP_TRACE(message->payload, 1024);
	cJSON* root = cJSON_Parse(message->payload);
	if(root == NULL)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Error before: [%s]\n", cJSON_GetErrorPtr());
	}
	else
	{
		cJSON* did = cJSON_GetObjectItem(root, "did");
		if(did != NULL)
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "did: [%s]\n", did->valuestring);
			cJSON* sn = cJSON_GetObjectItem(root, "sn");
			if(sn != NULL)
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "sn: [%d]\n", sn->valueint);
				cJSON* method = cJSON_GetObjectItem(root, "method");
				if(method != NULL)
				{
					DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "method: [%d]\n", method->valueint);
					if(method->valueint == 1)
					{
						cJSON* timestamp = cJSON_GetObjectItem(root, "timestamp");
						if(timestamp != NULL)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "timestamp: [%s]\n", timestamp->valuestring);
							ret = smtgw_read_history_data_table_where_timestamp(ct, timestamp->valuestring, NULL, 0);
							if(ret == 1)
							{
								history_cack(ct, sn->valueint, did->valuestring, method->valueint, 0);
							}
							else
							{
								history_cack(ct, sn->valueint, did->valuestring, method->valueint, 3);
							}
						}
						else
						{
							history_cack(ct, sn->valueint, did->valuestring, method->valueint, 2);
						}
					}
					else if(method->valueint == 2)
					{
						cJSON* begin = cJSON_GetObjectItem(root, "begin");
						if(begin != NULL)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "begin: [%s]\n", begin->valuestring);
							cJSON* end = cJSON_GetObjectItem(root, "end");
							if(end != NULL)
							{
								DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "end: [%s]\n", end->valuestring);
								ret = smtgw_read_history_data_table_where_timeslot(ct, begin->valuestring, end->valuestring, NULL, 0);
								if(ret == 1)
								{
									history_cack(ct, sn->valueint, did->valuestring, method->valueint, 0);
								}
								else
								{
									history_cack(ct, sn->valueint, did->valuestring, method->valueint, 3);
								}
							}
							else
							{
								history_cack(ct, sn->valueint, did->valuestring, method->valueint, 2);
							}
						}
						else
						{
							history_cack(ct, sn->valueint, did->valuestring, method->valueint, 2);
						}
					}
					else if(method->valueint == 3)
					{
						cJSON* timestamp = cJSON_GetObjectItem(root, "timestamp");
						if(timestamp != NULL)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "timestamp: [%s]\n", timestamp->valuestring);
							cJSON* datapoint = cJSON_GetObjectItem(root, "datapoint");
							if(datapoint != NULL)
							{
								int i = 0;
								unsigned char data[1024][128] = {0};
								for(i = 0; i < cJSON_GetArraySize(datapoint); i++)
								{
									cJSON * dataObj =  cJSON_GetArrayItem(datapoint, i);
									DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "dataObj: [%s]\n", dataObj->valuestring);
									sprintf(data[i], dataObj->valuestring);
								}	
								ret = smtgw_read_history_data_table_where_timestamp(ct, timestamp->valuestring, data, i);
								if(ret == 1)
								{
									history_cack(ct, sn->valueint, did->valuestring, method->valueint, 0);
								}
								else
								{
									history_cack(ct, sn->valueint, did->valuestring, method->valueint, 3);
								}
							}
						}
						else
						{
							history_cack(ct, sn->valueint, did->valuestring, method->valueint, 2);
						}
					}
					else if(method->valueint == 4)
					{
						cJSON* begin = cJSON_GetObjectItem(root, "begin");
						if(begin != NULL)
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "begin: [%s]\n", begin->valuestring);
							cJSON* end = cJSON_GetObjectItem(root, "end");
							if(end != NULL)
							{
								DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "end: [%s]\n", end->valuestring);
								cJSON* datapoint = cJSON_GetObjectItem(root, "datapoint");
								if(datapoint != NULL)
								{
									int i = 0;
									unsigned char data[1024][128] = {0};
									for(i = 0; i < cJSON_GetArraySize(datapoint); i++)
									{
										cJSON * dataObj =  cJSON_GetArrayItem(datapoint, i);
										DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "dataObj: [%s]\n", dataObj->valuestring);
										sprintf(data[i], dataObj->valuestring);
									}	
									ret = smtgw_read_history_data_table_where_timeslot(ct, begin->valuestring, end->valuestring, data, i);
									if(ret == 1)
									{
										history_cack(ct, sn->valueint, did->valuestring, method->valueint, 0);
									}
									else
									{
										history_cack(ct, sn->valueint, did->valuestring, method->valueint, 3);
									}
								}
							}
							else
							{
								history_cack(ct, sn->valueint, did->valuestring, method->valueint, 2);
							}
						}
						else
						{
							history_cack(ct, sn->valueint, did->valuestring, method->valueint, 2);
						}
					}
				}
			}
		}
	}
	cJSON_Delete(root);
}
static int get_cmd_rslt(char*cmd, char *rslt)
{
	char buf[512]={0};
	
	FILE *fp = popen(cmd, "rb");
	if(fp)
	{
		fscanf(fp, "%s", buf);
		pclose(fp);
		if(strlen(buf)>=1)
		{
			memcpy(rslt,buf,strlen(buf));
			return 1;
		}
	}
	
	return 0;
}

int sqlite_check_tf_full(ct_t *ct)
{
	int ret = 0;
	char tmpbuf[32]="";
	get_cmd_rslt("df -h | grep \"/tmp/sda1\" | awk -F [\" \"]+ '{print $5}'", tmpbuf);
	char temp[32] = "";
	sprintf(temp, "store_size%d", ct->idx+1);
	int storesize = atoi(nvram_default_get(temp, "80"));
	if(atoi(tmpbuf) >= storesize)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "TF card utilization has reached %d percentage.\n", storesize);
		ret = 1;
	}

	return ret;
}
void sqlite_clear_early_data(ct_t *ct)
{
	DIR * dir;
	struct dirent * ptr;
	dir = opendir("/tmp/sda1/");
	if(!dir) 
	{
		DBGDUMP(LOG_LEVEL_ERR, LOG_LEVEL_ERR, "open dir fail!!!\n");
		return;
	}
	ct_mqtt_t *mp = &ct->pa.mqtt_s;
	char * errorMessage = NULL;
	char sql[128] = "";
	int nrow = 0, ncolumn = 0, i = 0;
	int row = 0, column = 0, j = 0;
	char **azResult=NULL;
	char **Result=NULL;
	int result = sqlite3_get_table(ct->db,"SELECT name FROM sqlite_master WHERE type='table' ORDER BY name",
		&azResult,
		&nrow,
		&ncolumn,
		&errorMessage);
	if( result == SQLITE_OK )
	{
		char oldfile[64]="";
		unsigned int min = 0xffffffff;
		for(i=0; i<(nrow+1)*ncolumn; i++)
		{
			unsigned char file_head[64] = "";
			sprintf(file_head, "FF_BKDATA_C%d_", ct->idx+1);
			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "azResult[%d]=%s\n",i,azResult[i]);
			char *p;
			if(p=strstr(azResult[i], file_head))
			{
				int len = strlen(file_head);
				int curnum = atoi(&azResult[i][len]);
				if(min > curnum)
				{
					min = curnum;
					memset(oldfile, 0, sizeof(oldfile));
					strcpy(oldfile, azResult[i]);
				}
			}
		}
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "clean early file:%s\n", oldfile);
		memset(sql, 0, sizeof(sql));
		//从数据库删除整张表并且释放内存
		sprintf(sql, "DROP TABLE %s;VACUUM;", oldfile);
		result = sqlite3_exec(ct->db, sql, 0, 0, &errorMessage);
		if (result != SQLITE_OK ) 
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "SQL error: %s\n", errorMessage);
	        sqlite3_free(errorMessage);        
	    } 
		else 
	    {    
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Table %s drop successfully\n", oldfile);
	    }
	}
}

void sqlite_early_data_check(ct_t *ct)
{
	if(sqlite_check_tf_full(ct)) 
	{
		sqlite_clear_early_data(ct);
	}
}

