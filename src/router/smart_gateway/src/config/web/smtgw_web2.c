#ifdef WEBS
#include <webs.h>
#include <uemf.h>
#include <ej.h>
#else /* !WEBS */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <httpd.h>
#include <errno.h>
#endif /* WEBS */
#include <proto/ethernet.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>
#include <sys/klog.h>
#include <sys/wait.h>
#include <cyutils.h>
#include <support.h>
#include <cy_conf.h>
// #ifdef EZC_SUPPORT
#include <ezc.h>
// #endif
#include <broadcom.h>
#include <wlutils.h>
#include <netdb.h>
#include <utils.h>
#include <stdarg.h>
#include <sha1.h>

#include <dirent.h>

#include "smtgw.h"
#include "../../plctype.h"
#include "../../center_pro.h"
#include "../../datatype.h"
#include "point_tab.h"

#define MQTT_PUB_TOPIC "MqttPubtopic"

static int mqtt_topic_get_num()
{
	return atoi(nvram_safe_get_val_by_chn("topicnum_pub"));
}

void mqtt_topic_add(webs_t wp)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	
	int topicnum=mqtt_topic_get_num();
	if(topicnum<=0) {
		topicnum=1;
	}
	topicnum++;
	char str[24]="";
	char topicnum_str[24]="";
	sprintf(str,"%d", topicnum);
	sprintf(topicnum_str,"topicnum_pub%s", nvram_safe_get("datasvrchn"));
	
	nvram_set(topicnum_str, str);
}

void mqtt_topic_del(webs_t wp)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);

	char mqtt_topic_list[256*10]="";
	strcpy(mqtt_topic_list, nvram_safe_get_val_by_chn(MQTT_PUB_TOPIC));

	char new_topiclist[256*10]="";
	int len = 0;

	char *port = mqtt_topic_list;
	char *p;

	int idx = 0;
	int cnt = 0;
	char *val = websGetVar(wp, "del_value", NULL);
	
	while(p=strsep(&port, ",")) {
		APP_TRACE("[%s](%d)proc topic:%s", __func__, __LINE__, p);
		if(atoi(val)!=idx) {
			if(cnt==0) {
				len+=sprintf(new_topiclist+len, "%s", p);
			}
			else {
				len+=sprintf(new_topiclist+len, ",%s", p);
			}
			cnt++;
		}
		idx++;
	}


	char topic_str[48]="";
	sprintf(topic_str,"%s%s", MQTT_PUB_TOPIC, nvram_safe_get("datasvrchn"));
	nvram_set(topic_str, new_topiclist);

	char valstr[24]="";
	char topicnum_str[24]="";
	sprintf(valstr,"%d", cnt);
	sprintf(topicnum_str,"topicnum_pub%s", nvram_safe_get("datasvrchn"));
	
	nvram_set(topicnum_str, valstr);
	nvram_commit();
}

void mqtt_mult_topic_save(webs_t wp)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	int topicnum=mqtt_topic_get_num();
	if(topicnum<=0) {
		topicnum=1;
	}

	int i;

	char topiclist[256*100]="";
	int len = 0;
	int cnt = 0;

	for(i=0;i<topicnum;i++) {
		char topic[64]="";
		if(i==0) {
			strcpy(topic, MQTT_PUB_TOPIC);
		}
		else {
			sprintf(topic, "%s%d",MQTT_PUB_TOPIC, i+1);
		}

		char *tp = websGetVar(wp, topic, NULL);
		if(cnt==0) {
			len+=sprintf(topiclist+len, "%s", tp);
		}
		else {
			len+=sprintf(topiclist+len, ",%s", tp);
		}
		cnt++;
	}

	char topic_str[64]="";
	sprintf(topic_str,"%s%s", MQTT_PUB_TOPIC, nvram_safe_get("datasvrchn"));
	nvram_set(topic_str, topiclist);
	APP_TRACE("[%s](%d)set %s=%s", __func__, __LINE__, topic_str, topiclist);
	nvram_set_param_chn(wp, "mqtt_subtopic", nvram_safe_get("datasvrchn"));
	
}

void find_rule(webs_t wp)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	nvram_set("find_rule","1");
	
	char *port_type = websGetVar(wp, "port_type", NULL);
	char *ruleid = websGetVar(wp, "ruleid", NULL);
	char *port_select = websGetVar(wp, "port_select", NULL);
	char *rule_type = websGetVar(wp, "rule_type", NULL);
	nvram_set("port_type", port_type);
	nvram_set("port_select", port_select);
	nvram_set("rule_type", rule_type);
	nvram_set("rule_find_str",ruleid);
	
}

void del_rule(webs_t wp)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	char *del_value = websGetVar(wp, "del_value", NULL);
	int delidx=atoi(del_value);
	APP_TRACE("[%s](%d)delidx:%d", __func__, __LINE__, delidx);

	char word[256]="";
	char *next;
	char rulelist[MAXLEN] = "";
	char new_rulelist[MAXLEN] = "";
	int count=0;
	strcpy(rulelist,nvram_safe_get("rulelist"));
	
	foreach(word, rulelist, next) {
		count++;
		if(count!=delidx) {
			strcat(new_rulelist, word);
			strcat(new_rulelist, " ");
		}
	}
	nvram_set("rulelist", new_rulelist);
	nvram_commit();
}

void porttype_change(webs_t wp)
{
	char *edit_type = websGetVar(wp, "edit_type", NULL);
	APP_TRACE("[%s](%d)edit_type:%s", __func__, __LINE__, edit_type);
	nvram_set("edit_type", edit_type);
	char *porttype = websGetVar(wp, "porttype", NULL);
	nvram_set("porttype", porttype);
	if(porttype[0]=='1') {
		nvram_set("portselect","1");
	}
	else if(porttype[0]=='2') {
		nvram_set("portselect","6");
	}
	else if(porttype[0]=='3') {
		nvram_set("portselect","7");
	}
}

void find_porttype_change(webs_t wp)
{
	char *porttype = websGetVar(wp, "port_type", NULL);
	APP_TRACE("[%s](%d)port_type:%s", __func__, __LINE__, porttype);
	nvram_set("port_type", porttype);
	if(porttype[0]=='1') {
		nvram_set("port_select","1");
	}
	else if(porttype[0]=='2') {
		nvram_set("port_select","6");
	}
	else if(porttype[0]=='3') {
		nvram_set("port_select","7");
	}
}

void portselect_change(webs_t wp)
{
	char *edit_type = websGetVar(wp, "edit_type", NULL);
	APP_TRACE("[%s](%d)edit_type:%s", __func__, __LINE__, edit_type);
	nvram_set("edit_type", edit_type);
	char *portselect = websGetVar(wp, "portselect", NULL);
	nvram_set("portselect", portselect);
	char *porttype = websGetVar(wp, "porttype", NULL);
	nvram_set("porttype", porttype);
}

void rule_edit_save(webs_t wp)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	char *edit_type = websGetVar(wp, "edit_type", NULL);
	APP_TRACE("[%s](%d)edit_type:%s", __func__, __LINE__, edit_type);
	time_t timenow = time(NULL);
	nvram_set("edit_type", edit_type);

	char *porttype = websGetVar(wp, "porttype", NULL);
	char *ruletype = websGetVar(wp, "ruletype", NULL);
	char *portselect = websGetVar(wp, "portselect", NULL);
	char *variable_select = websGetVar(wp, "variable_select", NULL);
	char *variableuni = websGetVar(wp, "variableuni", NULL);
	char *variableval = websGetVar(wp, "variableval", NULL);
	char *variableval_up = websGetVar(wp, "variableval_up", NULL);
	char *variableval_down = websGetVar(wp, "variableval_down", NULL);

	nvram_set("porttype", porttype);
	nvram_set("ruletype", ruletype);
	nvram_set("portselect", portselect);
	nvram_set("variable_select", variable_select);
	nvram_set("variableuni", variableuni);
	nvram_set("variableval", variableval);
	nvram_set("variableval_up", variableval_up);
	nvram_set("variableval_down", variableval_down);

	char tmpnode[512]="";
	int ret = 0;
	char ruledesc[64]="";
	if(ruletype[0]=='1') {
		sprintf(ruledesc, "%s,%s,%s",variableval_down, variableval_up,variableuni);
	}
	else {
		sprintf(ruledesc, "%s,%s",variableval, variableuni);
	}
	int ifadd_node = 0;
	if(!strcmp(edit_type, "none")) {		
		ret+=sprintf(tmpnode, "%d,%s,%s,%s,%s,%s,%s", timenow,porttype, portselect, variable_select,"",ruletype, ruledesc);
		ifadd_node = 1;
	}
	else {
		ret+=sprintf(tmpnode, "%s,%s,%s,%s,%s,%s", porttype, portselect, variable_select,"",ruletype, ruledesc);
	}
APP_TRACE("[%s](%d)", __func__, __LINE__);
	char word[256]="";
	char *next;
	char rulelist[MAXLEN] = "";
	char new_rulelist[MAXLEN] = "";
	int count=0;
	strcpy(rulelist,nvram_safe_get("rulelist"));

	if(ifadd_node) {
		sprintf(new_rulelist, "%s %s", rulelist, tmpnode);
	}
	else {
		int index = atoi(edit_type);
		foreach(word, rulelist, next) {
			count++;
			if(index==count) {
				char tmp[512]="";
				char *port = word;
				char *p = strsep(&port, ",");
				if(p) {
					sprintf(tmp, "%s,%s", p,tmpnode);
				}
				else {
					sprintf(tmp, "%d,%s",timenow,tmpnode);
				}
				strcat(new_rulelist, tmp);
			}
			else {
				strcat(new_rulelist, word);
			}
			strcat(new_rulelist, " ");
		}
	}
APP_TRACE("[%s](%d)", __func__, __LINE__);
	nvram_set("rulelist", new_rulelist);
	nvram_commit();
	
}

void datacenter_change(webs_t wp)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	char *datacenter = websGetVar(wp, "datacenter", NULL);
	nvram_set("datacenter", datacenter);
}

void save_rule_push_setting(webs_t wp)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);

	char *datacenter = websGetVar(wp, "datacenter", NULL);
	nvram_set("datacenter", datacenter);
	char *topic_select = websGetVar(wp, "topic_select", NULL);
	char topicselect[48]="";
	sprintf(topicselect, "topic_select%s", datacenter);
	nvram_set(topicselect, topic_select);
	nvram_commit();
}

