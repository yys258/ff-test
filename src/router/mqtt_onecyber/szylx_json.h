#ifndef _SZYLX_JSON_
#define _SZYLX_JSON_


#define log APP_TRACE

//监控单元
char* get_monitor_unit_json();

//设备库
char* get_elements_json();

//采集值
char* get_monitor_unit_acq_value_json(int value,int cov,int state,char *channelId);//,int errflag

//监控单元运行状态
//flag 0,not send timestamp, 1 send
char* get_monitor_unit_state_json(int value,int cov,int state,char* unitId, char *channelId,int flag);



char* get_time_stamp(int t);
//just for test
char * make_test_Json();
void parse_test_Json(char * pMsg);


#endif
