#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <signal.h>
#include <time.h>

#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include <sys/sysinfo.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <broadcom.h>
#include <cymac.h>
#include <wlutils.h>
#include <bcmparams.h>
#include <dirent.h>
#include <netdb.h>
#include <utils.h>
#include <wlutils.h>
#include <bcmnvram.h>
#include <moduletype.h>

#include "smtgw.h"
#include "widget.h"
#include "../../plctype.h"
#include "../../center_pro.h"
#include "point_tab.h"

#define MQTT_PUB_TOPIC "MqttPubtopic"

int if_show_mqtt_topic = 0;

static int mqtt_topic_get_num()
{
	return atoi(nvram_safe_get_val_by_chn("topicnum_pub"));
}

void show_mqtt_elm_pubtopic(webs_t wp, char *mqtt_pubtopic_val, int idx)
{
	int index = idx+1;
	int topicnum=mqtt_topic_get_num();

	char mqtt_pubtopic[256]="";
	if(idx==0) {
		sprintf(mqtt_pubtopic,"%s", MQTT_PUB_TOPIC);
	}
	else {
		sprintf(mqtt_pubtopic,"%s%d",MQTT_PUB_TOPIC, index);
	}
	
	websWrite(wp, "<div class= \"setting\" id=\"id_%s\">", mqtt_pubtopic);
	if(idx==0) {
		websWrite(wp, "<div class = \"label\">Publish Topic</div>");
	}
	else {
		websWrite(wp, "<div class = \"label\">Publish Topic %d</div>", index);
	}
	websWrite(wp, "<input name=\"%s\" size=\"25\" maxlength=\"80\" value=\"%s\"/>%s",mqtt_pubtopic, mqtt_pubtopic_val, topicnum>1?"&nbsp;":"");
	if(topicnum>1) {
		websWrite(wp,
				  "<td><script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.delcmd + \"\\\" onclick=\\\"mqtt_topic_del_submit(this.form,%d)\\\" />\");\n//]]>\n</script></td></tr>\n",
				  idx);
	}
	
	websWrite(wp, "</div>");
}

void show_mqtt_pubtopic(webs_t wp)
{

	int topicnum=mqtt_topic_get_num();

	websWrite(wp,"<fieldset>");
	websWrite(wp,"<legend></legend>");

	char mqtt_topic[32]="";
	sprintf(mqtt_topic, "%s%s", MQTT_PUB_TOPIC, nvram_safe_get("datasvrchn"));

	char mqtt_topic_list[256*10]="";
	strcpy(mqtt_topic_list, nvram_safe_get(mqtt_topic));
	char *port = mqtt_topic_list;
	char *p;

	int idx = 0;
	while(p=strsep(&port, ",")) {
		APP_TRACE("proc topic:%s", p);
		show_mqtt_elm_pubtopic(wp,p,idx);
		idx++;
	}

	int index = idx;
	for(;index<topicnum;index++) {
		show_mqtt_elm_pubtopic(wp,"",index);
	}
	websWrite(wp,"<script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.addcmd + \"\\\" onclick=\\\"mqtt_topic_add_submit(this.form)\\\" />\");\n//]]>\n</script>\n");
	
	websWrite(wp,"</fieldset>");
}


void show_mqtt_mult_topic(webs_t wp)
{
	show_mqtt_pubtopic(wp);
}

void show_mqtt_topic_by_center(webs_t wp,char *pubtopic, int count, int ctxidx)
{
	char mqtt_topic_list[256*100]="";
	char topic_name[64]="";
	sprintf(topic_name, "%s%d", MQTT_PUB_TOPIC, ctxidx+1);
	strcpy(mqtt_topic_list, nvram_safe_get(topic_name));

	char *port = mqtt_topic_list;
	char *p;
	
	while(p=strsep(&port, ",")) {
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", p);
		if (!strcmp(pubtopic, p)) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", p);

	}
}

void show_mqtt_pubtopic_elm(webs_t wp, char *pubtopic, int count)
{

	APP_TRACE("[%s](%d)", __func__, __LINE__);
	websWrite(wp, "<td><select name=");
	websWrite(wp, "\"pubtopic%d\">\n", count);
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	char bindcenter_nv[64]="";
	sprintf(bindcenter_nv, "bindcenter%s", nvram_safe_get("chn"));
	int bindcenter = atoi(nvram_safe_get(bindcenter_nv));
	int centercnt = atoi(nvram_safe_get("centercnt"));

	int i=0;
	for(;i<centercnt;i++) {
		if(bindcenter==0||bindcenter==i+1) {
			char trnspro[32]="";
			sprintf(trnspro,"trnspro%d", i+1);
			if(nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF)) {
				show_mqtt_topic_by_center(wp,  pubtopic,  count, i);
			}
		}
	}
/*
	char mqtt_topic_list[256*10]="";
	strcpy(mqtt_topic_list, nvram_safe_get_val_by_chn("mqtt_pubtopic"));

	char *port = mqtt_topic_list;
	char *p;
	int idx = 0;
	while(p=strsep(&port, ",")) {
		idx++;
		char idx_str[32]="";
		sprintf(idx_str, "%d", idx);
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", idx_str);
		if (!strcmp(pubtopic, idx_str)) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", p);
		
	}
*/
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	websWrite(wp, "</td>");
}

int check_if_show_mqtt_pubtopic()
{
	
	char bindcenter_nv[64]="";
	sprintf(bindcenter_nv, "bindcenter%s", nvram_safe_get("chn"));
	int bindcenter = atoi(nvram_safe_get(bindcenter_nv));
	int centercnt = atoi(nvram_safe_get("centercnt"));

	if_show_mqtt_topic = 0;

	int i=0;
	for(;i<centercnt;i++) {
		if(bindcenter==0||bindcenter==i+1) {
			char trnspro[32]="";
			sprintf(trnspro,"trnspro%d", i+1);
			if(nvram_match_int(trnspro,TRNS_PROTO_MQTT_FF)) {
				if_show_mqtt_topic = 1;
				return 1;
			}
		}
	}

	return 0;
}

void show_mqtt_select_pubtopic(webs_t wp, char **port, int count, int f)
{
	APP_TRACE("[%s](%d)f:%d", __func__, __LINE__,f);
	if(if_show_mqtt_topic) {
		 char pubtopic[64]="";
	    	if(f) {
		    char *p = strsep(&(*port), ",");
		    if(p) strcpy(pubtopic, p);
	    	    
	    	}
		show_mqtt_pubtopic_elm(wp,  pubtopic, count);
	}
	websWrite(wp,"</tr>\n");
}

void show_portselect(webs_t wp, char *portselect)
{
	//websWrite(wp, "<td >");
	websWrite(wp, "<select name=");
	websWrite(wp, "\"%s\" id=\"id_portselect\"  onchange=\"portselect_change(this.form.%s.selectedIndex, this.form)\">\n", portselect, portselect);
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	char word[256]="";
	char *next;
	char chnlist[32]="";
	sprintf(chnlist, "chnlist");
	char cmdlist[MAXLEN] = "";

	int porttype = atoi(nvram_safe_get("porttype"));
	if(!strcmp(portselect, "port_select")) {
		porttype = atoi(nvram_default_get("port_type","1"));
	}
	
	strcpy(cmdlist,nvram_safe_get(chnlist));
	foreach(word, cmdlist, next) {
		char label[64]="";
		char chn_en[48]="";
		sprintf(chn_en, "chn_en%s", word);
		//if(!nvram_match(chn_en, "1")) continue;
		//if(!strcmp(label, "portselect")) {
			if(porttype==1) {
				if(word[0]>='6') continue;
			}
			else if(porttype==2){
				if(word[0]!='6') continue;
			}
			else if(porttype==3){
				if(word[0]<='6') continue;
			}
		//}
		
		if(word[0]<'6') {
			sprintf(label,"COM%s", word);
		}
		else if(word[0]=='6') {
			sprintf(label,"IO");
		}
		else {
			sprintf(label,"ETH%d", atoi(word)-6);
		}
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", word);
		if(nvram_match(portselect,word)) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", label);
	}

	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	
	//websWrite(wp, "</td >");
}

void show_find_rule(webs_t wp)
{
	s_select_t s[]={
		{NULL, "port_type", "1,2,3","smtgw.serialport,smtgw.ioport,smtgw.lanport", -1,"port_type_change", nvram_match, nvram_safe_get("port_type")},
		{NULL, "rule_type", "1,2","smtgw.threshold_detection,smtgw.status_detection", -1,NULL, nvram_match, nvram_safe_get("rule_type")},
	};
	
	
	websWrite(wp, "<table border=\"0\" align=\"center\">");
	websWrite(wp, "<tr>");
	websWrite(wp, "<td ><span><script type=\"text/javascript\">Capture(smtgw.porttype)</script></span></td>");
	smtgw_show_select_widget(wp, &s[0]);
	websWrite(wp, "<td ><span><script type=\"text/javascript\">Capture(smtgw.portselect)</script></span></td>");
	websWrite(wp, "<td >");show_portselect(wp, "port_select");websWrite(wp, "</td >");
	websWrite(wp, "<td ><span><script type=\"text/javascript\">Capture(smtgw.ruletype)</script></span></td>");
	smtgw_show_select_widget(wp, &s[1]);
	websWrite(wp, "<td>");
	websWrite(wp,"<input name=\"ruleid\" id=\"ruleid\" value=\"%s\" size=\"%d\" maxlength=\"%d\"  placeholder=\"%s\"/>", nvram_safe_get("ruleid"), 24, 64,live_translate("smtgw.ruleid"));
	websWrite(wp, "</td>");
	websWrite(wp, "<td>");
	websWrite(wp, "<input class=\"button\" type=\"button\" name=\"importca\" value=\"%s\"  onclick=\"on_find_rule(this.form)\" />", live_translate("smtgw.find_rule"));
	websWrite(wp, "</td>");
	websWrite(wp, "</tr>");
	websWrite(wp, "</table>");
}

void show_rules_table_head(webs_t wp)
{
	websWrite(wp, "<table border=\"0\" align=\"center\">");
	websWrite(wp, "<tr>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.sn)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.ruleID)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.porttype)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.server_port)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.Variable)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.Variablename)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.ruletype)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.ruledesc)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.edgeedit)</script></th>");
	websWrite(wp,"<th><script type=\"text/javascript\">Capture(smtgw.delcmd)</script></th>");
	websWrite(wp, "</tr>");
}
void show_rules_table_tail(webs_t wp)
{
	websWrite(wp, "</table>");
}

int show_rule_elm_check(char *porttype, char *devport, char *ruletype, char *rulenum, char *variable, char *variableid)
{
	if(nvram_match("find_rule", "1")) {
		if(nvram_match("port_type",porttype)) {
			;
		}
		else {
			return 0;
		}

		if(nvram_match("port_select",devport)) {
			;
		}
		else {
			return 0;
		}

		if(nvram_match("rule_type",ruletype)) {
			;
		}
		else {
			return 0;
		}
		
		if(!strlen(nvram_safe_get("rule_find_str"))) {
			;
		}
		else if(nvram_match("rule_find_str",rulenum)||nvram_match("rule_find_str",variable)||nvram_match("rule_find_str",variableid)) {
			;
		}
		else {
			return 0;
		}
	}

	return 1;
}

void show_rule_elm(webs_t wp, char *word, int count)
{
	char *p;
	char *port = word;

	char rulenum[32]="";
	char porttype[32]="";
	char devport[32]="";
	char variable[DATA_ID_LEN]="";
	char variableid[DATA_ID_LEN]="";
	char ruletype[DATA_ID_LEN]="";
	char variableval_down[DATA_ID_LEN]="";
	char variableval_up[DATA_ID_LEN]="";
	char variableval[DATA_ID_LEN]="";
	char variableuni[DATA_ID_LEN]="";
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	if(p=strsep(&port, ",")) strcpy(rulenum, p);
	if(p=strsep(&port, ",")) strcpy(porttype, p);
	if(p=strsep(&port, ",")) strcpy(devport, p);
	if(p=strsep(&port, ",")) strcpy(variable, p);
	if(p=strsep(&port, ",")) strcpy(variableid, p);
	if(p=strsep(&port, ",")) strcpy(ruletype, p);

	if(!show_rule_elm_check(porttype,  devport, ruletype,  rulenum,  variable, variableid)) return;
	
	if(ruletype[0]=='1') {
		if(p=strsep(&port, ",")) strcpy(variableval_down, p);
		if(p=strsep(&port, ",")) strcpy(variableval_up, p);
		if(p=strsep(&port, ",")) strcpy(variableuni, p);
	}
	else {
		if(p=strsep(&port, ",")) strcpy(variableval, p);
		if(p=strsep(&port, ",")) strcpy(variableuni, p);
	}
	APP_TRACE("[%s](%d)", __func__, __LINE__);

	show_index(wp, count);
	websWrite(wp, "<td>");websWrite(wp, "<span>%s</span>", rulenum);websWrite(wp, "</td>");
	
	websWrite(wp, "<td>");
	char porttype_label[32]="smtgw.serialport";
	if(porttype[0]=='2') {
		sprintf(porttype_label,"smtgw.ioport");
	}else if(porttype[0]=='3') {
		sprintf(porttype_label,"smtgw.lanport");
	}
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	websWrite(wp, "<span><script type=\"text/javascript\">Capture(%s)</script></span>", porttype_label);
	websWrite(wp, "</td>");

	websWrite(wp, "<td>");
	char devport_label[32]="";
	if(atoi(devport)<6) {
		sprintf(devport_label, "COM%s", devport);
	}
	else if(atoi(devport)==6) {
		sprintf(devport_label, "IO");
	}
	else {
		sprintf(devport_label, "ETH%d", atoi(devport)-6);
	}
	websWrite(wp, "<span>%s</span>", devport_label);
	websWrite(wp, "</td>");

	websWrite(wp, "<td>");
	websWrite(wp, "<span>%s</span>", variable);
	websWrite(wp, "</td>");

	websWrite(wp, "<td>");
	websWrite(wp, "<span>%s</span>", variableid);
	websWrite(wp, "</td>");

	websWrite(wp, "<td>");
	char ruletype_label[32]="smtgw.threshold_detection";
	if(ruletype[0]=='2') {
		sprintf(ruletype_label,"smtgw.status_detection");
	}
	
	websWrite(wp, "<span><script type=\"text/javascript\">Capture(%s)</script></span>", ruletype_label);
	websWrite(wp, "</td>");

	websWrite(wp, "<td>");
	if(ruletype[0]=='1') {
		websWrite(wp, "<span>%s%s&lt;%s&lt;%s%s</span>", variableval_down, variableuni, variable, variableval_up, variableuni);
	}
	else {
		websWrite(wp, "<span>%s=%s%s</span>", variable, variableval, variableuni);
	}
	websWrite(wp, "</td>");
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	websWrite(wp, "<td>");
	websWrite(wp, "<script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.edgeedit + \"\\\" onclick=\\\"window.location.href='/rule_edit.asp?index=%d'\\\" />\");\n//]]>\n</script>\n", count+1);
	websWrite(wp, "</td>");
	websWrite(wp, "<td>");
	websWrite(wp, "<script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.delcmd + \"\\\" onclick=\\\"del_rule_submit(this.form,%d)\\\" />\");\n//]]>\n</script>\n", count+1);
	websWrite(wp, "</td>");
	
	websWrite(wp, "</tr>");
	
}

void show_rules_table(webs_t wp)
{
	char word[256]="";
	char *next;
	char rulelist[MAXLEN] = "";
	int count=0;
	strcpy(rulelist,nvram_safe_get("rulelist"));
	
	show_rules_table_head(wp);
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	foreach(word, rulelist, next) {
		show_rule_elm(wp, word, count);
		count++;
	}
	show_rules_table_tail(wp);
	if(nvram_match("find_rule", "1")) {
		nvram_unset("port_type");
		nvram_unset("port_select");
		nvram_unset("rule_type");
		nvram_unset("rule_find_str");
		nvram_unset("find_rule");
	}
}

void ej_show_rule_engine(webs_t wp, int argc, char_t ** argv)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	show_find_rule(wp);
	websWrite(wp,"</br>");
	websWrite(wp, "<script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.addrules + \"\\\" onclick=\\\"window.location.href='/rule_edit.asp?index=none'\\\" />\");\n//]]>\n</script>\n");
	websWrite(wp, "<script type=\"text/javascript\">\n//<![CDATA[\n document.write(\"<input class=\\\"button\\\" type=\\\"button\\\" value=\\\"\" + smtgw.push_settings + \"\\\" onclick=\\\"window.location.href='/rule_push_setting.asp'\\\" />\");\n//]]>\n</script>\n");
	websWrite(wp,"</br>");
	show_rules_table(wp);
}

void show_io_variable(webs_t wp)
{

	char io[][32]= {"io_in1_id", "io_in2_id", };
	int cnt = TAB_SIZE(io);

	int i;
	for(i=0;i<cnt;i++) {
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", nvram_safe_get(io[i]));
		if(nvram_match("variable_select",nvram_safe_get(io[i]))) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", nvram_safe_get(io[i]));
	}
}

void show_variable(webs_t wp, char *chn)
{
	char chn_en[24]="";
	sprintf(chn_en, "chn_en%s", chn);
	char devtyp[24]="";
	sprintf(devtyp, "devtyp%s", chn);
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	if(!nvram_match(chn_en,"1")) return;

	APP_TRACE("[%s](%d)", __func__, __LINE__);
	char cmd[64]="";
	char tablelist[64]="";
	int skipcnt = get_table(cmd, atoi(nvram_safe_get(devtyp)))-1;
	sprintf(tablelist, "%s%s",  cmd, chn);
	APP_TRACE("[%s](%d)tablelist:%s", __func__, __LINE__, tablelist);

	char word[256]="";
	char *next;
	char cmdlist[MAXLEN] = "";
	
	strcpy(cmdlist,nvram_safe_get(tablelist));

	int f = 0;
	
	foreach(word, cmdlist, next) {
		char *p;
		char *port = word;
		int cnt =0;
		while(cnt++<skipcnt) strsep(&port, ",");
		p= strsep(&port, ",");
		cnt++;
		
		APP_TRACE("[%s](%d)skipcnt:%d, data:%s", __func__, __LINE__,skipcnt,p);
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", p);
		if(nvram_match("variable_select",p)) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", p);
		f =1;
		
	}

	
}

void show_variable_select(webs_t wp)
{
	websWrite(wp, "<select name=");
	websWrite(wp, "\"variable_select\" id=\"id_variable_select\"  >\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

/*
	char word[256]="";
	char *next;
	char chnlist[32]="";
	sprintf(chnlist, "chnlist");
	char cmdlist[MAXLEN] = "";
	
	strcpy(cmdlist,nvram_safe_get(chnlist));
	foreach(word, cmdlist, next) {
		APP_TRACE("[%s](%d)", __func__, __LINE__);
		show_variable(wp, word);
	}
*/
	if(nvram_match("portselect","6")) {
		show_io_variable(wp);
	}
	else {
		show_variable(wp, nvram_safe_get("portselect"));
	}
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	
	//websWrite(wp, "</td >");
}

void show_topic_select(webs_t wp)
{
	websWrite(wp, "<select name=");
	websWrite(wp, "\"topic_select\" id=\"id_topic_select\"  >\n");
	websWrite(wp, "<script type=\"text/javascript\">\n");
		
	websWrite(wp, "//<![CDATA[\n");

	char curtopic[48]="";
	sprintf(curtopic, "topic_select%s", nvram_safe_get("datacenter"));

	char curtopiclist[48]="";
	sprintf(curtopiclist, "%s%s", MQTT_PUB_TOPIC, nvram_safe_get("datacenter"));


	char word[256]="";
	char *next;
	char cmdlist[MAXLEN] = "";
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	strcpy(cmdlist,nvram_safe_get(curtopiclist));

	char *sp;
	char *port = cmdlist;

	while(sp=strsep(&port,",")) {
		websWrite(wp, "document.write(\"<option value=\\\"%s\\\"",sp);
		if(nvram_match(curtopic, sp)) {
			websWrite(wp, " selected=\\\"selected\\\"");
		}
		websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", sp);
	}
	
	websWrite(wp, " //]]>\n</script>\n");
	websWrite(wp, "</select>\n");
	
	//websWrite(wp, "</td >");
}

void ej_show_rule_edit(webs_t wp, int argc, char_t ** argv)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);

	if(nvram_match("edit_type","none")) {
		websWrite(wp, "<h2><script type=\"text/javascript\">Capture(smtgw.addrules)</script></h2>");
	}
	else {
		websWrite(wp, "<h2><script type=\"text/javascript\">Capture(smtgw.edgeedit)</script></h2>");
	}

	s_select_t s[]={
		{"smtgw.porttype", "porttype", "1,2,3","smtgw.serialport,smtgw.ioport,smtgw.lanport", -1,"porttype_change", nvram_match, nvram_safe_get("porttype")},
		{"smtgw.ruletype", "ruletype", "1,2","smtgw.threshold_detection,smtgw.status_detection", -1,"ruletype_change", nvram_match, nvram_safe_get("ruletype")},
	};

	s_input_t ipt[]={
		{"smtgw.Variableuni","variableuni", 12, 40, nvram_safe_get,-1},
		{"smtgw.Variableval","variableval", 12, 40, nvram_safe_get,-1},
		{NULL,"variableval_down", 8, 40, nvram_safe_get,-1},
		{NULL,"variableval_up", 8, 40, nvram_safe_get,-1},
	};

	smtgw_show_select_widget(wp, &s[0]);
	websWrite(wp, "<div class=\"setting\" >");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.portselect)</script></div>");
	show_portselect(wp,"portselect");
	websWrite(wp,"</div>");

	websWrite(wp, "<div class=\"setting\" >");
	websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(smtgw.Variablesel)</script></div>");
	show_variable_select(wp);
	websWrite(wp,"</div>");
	
	smtgw_show_select_widget(wp, &s[1]);

	websWrite(wp,"<div id=\"id_thrs_check\">");
	websWrite(wp, "<table border=\"0\" align=\"center\">");
	websWrite(wp, "<tr>");
	websWrite(wp, "<td ><span><script type=\"text/javascript\">Capture(smtgw.ruledesc)</script></span></td>");
	websWrite(wp, "<td >");smtgw_show_input_widget(wp, &ipt[2]);websWrite(wp, "</td >");
	websWrite(wp, "<td ><span><</span></td>");
	websWrite(wp, "<td ><span><script type=\"text/javascript\">Capture(smtgw.Variableval)</script></span></td>");
	websWrite(wp, "<td ><span><</span></td>");
	websWrite(wp, "<td >");smtgw_show_input_widget(wp, &ipt[3]);websWrite(wp, "</td >");
	websWrite(wp, "</tr>");
	websWrite(wp, "</table>");
	websWrite(wp,"</div>");

	websWrite(wp,"<div id=\"id_stat_check\">");
	smtgw_show_input_widget(wp, &ipt[1]);
	websWrite(wp,"</div>");
	
	
	smtgw_show_input_widget(wp, &ipt[0]);
	
}

void ej_show_rule_push_setting(webs_t wp, int argc, char_t ** argv)
{
	APP_TRACE("[%s](%d)", __func__, __LINE__);
	websWrite(wp, "<h2><script type=\"text/javascript\">Capture(smtgw.push_settings)</script></h2>");

	s_select_t s[]={
		{"smtgw.datacenter", "datacenter", "1,2,3,4,5","1,2,3,4,5", -1,"datacenter_change", nvram_match, nvram_safe_get("datacenter")},
	};
	smtgw_show_select_widget(wp, &s[0]);

	websWrite(wp, "<div class=\"setting\" >");
	websWrite(wp,"<div class=\"label\">Topic</div>");
	show_topic_select(wp);
	websWrite(wp,"</div>");
}

