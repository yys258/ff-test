#include "cJSON.h"
#include "szylx_json.h"
#include <time.h>
#include <string.h>
#include <stdio.h>

//#include <ctime.h>

//监控单元运行状态,跟采集值的value类型不一样,监控的采集ID,通道ID也不一样
//sample-values/mu-test/_/_state
/*
	{
		"monitoringUnitId": "mu-test",        //监控单元ID 
		"sampleUnitId": "_",            //采集单元ID 
		"channelId": "_state",            //采集通道ID 
		"value":    0,                //采集值，正常：0，异常：-1 
		"timestamp": "2017-10-01T12:00:00Z",    //采集时间（UTC） 
		"cov": true,              //变化数据 
		"state": 0               //采集状态，异常： -1，正常： 0，告警： >0 
	}
	*/
//get_monitor_unit_state_json(0,1,1,"_","_stat");//启动检查ok再发,
//get_monitor_unit_state_json(-1,1,-1,"_","_stat");//will topic
char* get_monitor_unit_state_json(int value,int cov,int state,char* unitId,char *channelId,int flag)
{
	cJSON * pJsonRoot = NULL;

    if( NULL == (pJsonRoot = cJSON_CreateObject()) )
    {
        //error happend here
        return NULL;
    }
	
	cJSON_AddStringToObject(pJsonRoot, "monitoringUnitId", nvram_safe_get("monitorid"));

	if(unitId)
		cJSON_AddStringToObject(pJsonRoot, "sampleUnitId", unitId);
	else
		cJSON_AddStringToObject(pJsonRoot, "sampleUnitId", nvram_safe_get("acqid"));

	cJSON_AddStringToObject(pJsonRoot, "channelId", channelId);
    cJSON_AddNumberToObject(pJsonRoot, "value", value);

	if(flag)
		cJSON_AddStringToObject(pJsonRoot, "timestamp", get_time_stamp(1));

	cJSON_AddBoolToObject(pJsonRoot, "cov", cov);
	cJSON_AddNumberToObject(pJsonRoot, "state", state);

	char * p = cJSON_Print(pJsonRoot);
	
    cJSON_Delete(pJsonRoot);

    return p;//need to free outside
}

//采集值
//sample-values/u-wei/rack-1/u-1
/*
	{
		"monitoringUnitId": "u-wei",      //监控单元 ID 
		"sampleUnitId": "rack-1",        //采集单元 ID 
		"channelId": "u-1",          //采集通道 ID 
		"value": "1234567890",        //采集值，资产标签 
		"timestamp": "2014-10-01T12:00:00Z", //采集时间（UTC） 
		"cov": true,            //变化数据 
		"state": 0             //采集状态 
	} 
*/
char* get_monitor_unit_acq_value_json(int value,int cov,int state,char *channelId)//,int errflag
{
	cJSON * pJsonRoot = NULL;
	char buf[20]={0};
	
    if( NULL == (pJsonRoot = cJSON_CreateObject()) )
    {
        //error happend here
        return NULL;
    }
	
	cJSON_AddStringToObject(pJsonRoot, "monitoringUnitId", nvram_safe_get("monitorid"));
	cJSON_AddStringToObject(pJsonRoot, "sampleUnitId", nvram_safe_get("acqid"));
	cJSON_AddStringToObject(pJsonRoot, "channelId", channelId);
    //if(!errflag)
	//{
		sprintf(buf,"%d",(short)value);
		cJSON_AddStringToObject(pJsonRoot, "value", buf);
	//}

	cJSON_AddStringToObject(pJsonRoot, "timestamp", get_time_stamp(1));
	cJSON_AddBoolToObject(pJsonRoot, "cov", cov);
	cJSON_AddNumberToObject(pJsonRoot, "state", state);

	
	char * p = cJSON_Print(pJsonRoot);
	
    cJSON_Delete(pJsonRoot);

    return p;//need to free outside

}

//==============================================================

//监控单元
//monitoring-units/u-wei
/*
	{ 
	  "id": "u-wei",      		 //监控单元ID 
	  "sample-units": { 
	    "rack-1": "u-wei-rack",  //采集单元：设备库 
	    "rack-2": "u-wei-rack", 
	    "rack-3": "u-wei-rack", 
	   ...
	   }
	}
*/
char* get_monitor_unit_json()
{
	cJSON * pJsonRoot = NULL;

    if( NULL == (pJsonRoot = cJSON_CreateObject()) )
    {
        //error happend here
        return NULL;
    }
	
	cJSON_AddStringToObject(pJsonRoot, "id", nvram_safe_get("monitorid"));
	

	cJSON * pSubJson = NULL;

    if( NULL == (pSubJson = cJSON_CreateObject()) )
    {
        // create object faild, exit
        cJSON_Delete(pJsonRoot);
        return NULL;
    }
	
    cJSON_AddStringToObject(pSubJson, "rack-1", "u-wei-rack1");
	cJSON_AddStringToObject(pSubJson, "rack-2", "u-wei-rack2");
	
    cJSON_AddItemToObject(pJsonRoot, "sample-units", pSubJson);

    char * p = cJSON_Print(pJsonRoot);
    
    cJSON_Delete(pJsonRoot);

    return p;//need to free outside

}

//设备库
//elements/u-wei-rack
/*
	{ 
		"id": "u-wei-rack",     //监控单元ID 
		"channels": 
		{ 
			"u-1": 1, 
			"u-2": 2, 
			"u-3": 3, 
			… 
		} 
	}
*/	
char* get_elements_json()
{
	cJSON * pJsonRoot = NULL;

    if( NULL == (pJsonRoot = cJSON_CreateObject()) )
    {
        //error happend here
        return NULL;
    }
	
	cJSON_AddStringToObject(pJsonRoot, "id", nvram_safe_get("monitorid"));
	

	cJSON * pSubJson = NULL;

    if( NULL == (pSubJson = cJSON_CreateObject()) )
    {
        // create object faild, exit
        cJSON_Delete(pJsonRoot);
        return NULL;
    }
	
    cJSON_AddNumberToObject(pSubJson, "u-1", 1);
	cJSON_AddNumberToObject(pSubJson, "u-2", 2);
	
    cJSON_AddItemToObject(pJsonRoot, "channels", pSubJson);

    char * p = cJSON_Print(pJsonRoot);
    
    cJSON_Delete(pJsonRoot);

    return p;//need to free outside
}



char* get_time_stamp(int f)
{
	static char strTime[50];
	time_t t;
	
	time(&t);

	memset(strTime,0,sizeof(strTime));
	
    struct tm t_m = *localtime(&t);

	if(f)
	    strftime(strTime, sizeof(strTime) - 1, "%Y-%m-%dT%H:%M:%SZ", &t_m);
	else
		strftime(strTime, sizeof(strTime) - 1, "%Y-%m-%d %H:%M:%S", &t_m);

	return strTime;
} 


//just for test ==============================================
/*
{
        "hello":        "hello world",
        "number":       10010,
        "bool": true,
        "subobj":       {
                "subjsonobj":   "a sub json string"
        }
}
*/
char *make_test_Json()
{
    cJSON * pJsonRoot = NULL;

    if( NULL == (pJsonRoot = cJSON_CreateObject()) )
    {
        //error happend here
        return NULL;
    }
	
    cJSON_AddStringToObject(pJsonRoot, "hello", "hello world");
    cJSON_AddNumberToObject(pJsonRoot, "number", 10010);
    cJSON_AddBoolToObject(pJsonRoot, "bool", 1);
	
    cJSON * pSubJson = NULL;

    if( NULL == (pSubJson = cJSON_CreateObject()) )
    {
        // create object faild, exit
        cJSON_Delete(pJsonRoot);
        return NULL;
    }
	
    cJSON_AddStringToObject(pSubJson, "subjsonobj", "a sub json string");
    cJSON_AddItemToObject(pJsonRoot, "subobj", pSubJson);

    char * p = cJSON_Print(pJsonRoot);
    
    cJSON_Delete(pJsonRoot);

    return p;//need to free outside
}

void parse_test_Json(char * pMsg)
{
    if(NULL == pMsg)
        return;

    cJSON * pJson = cJSON_Parse(pMsg);
    if(NULL == pJson)                                                                                         
    {
        // parse faild, return
      return ;
    }

    // get string from json
    cJSON * pSub = cJSON_GetObjectItem(pJson, "hello");
    if(NULL == pSub)
    {
        //get object named "hello" faild
    }
	
    log("obj_1 : %s\n", pSub->valuestring);

    // get number from json
    pSub = cJSON_GetObjectItem(pJson, "number");
    if(NULL == pSub)
    {
        //get number from json faild
    }
    log("obj_2 : %d\n", pSub->valueint);

    // get bool from json
    pSub = cJSON_GetObjectItem(pJson, "bool");
    if(NULL == pSub)
    {
        // get bool from json faild
    }                                                                                                         
    log("obj_3 : %d\n", pSub->valueint);

 // get sub object
    pSub = cJSON_GetObjectItem(pJson, "subobj");
    if(NULL == pSub)
    {
        // get sub object faild
    }
    cJSON * pSubSub = cJSON_GetObjectItem(pSub, "subjsonobj");
    if(NULL == pSubSub)
    {
        // get object from subject object faild
    }
    log("sub_obj_1 : %s\n", pSubSub->valuestring);

    cJSON_Delete(pJson);
}



