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

#include "widget.h"

void smtgw_show_input_widget(webs_t wp, s_input_t * s)
{

	char nvname[128]="";
	if(s->index>=0) {
		sprintf(nvname, "%s%d", s->nvname, s->index);
	}
	else {
		sprintf(nvname, "%s", s->nvname);
	}

	char *curval = s->nv_get(nvname);
	if(s->curval) curval = s->curval;

	if(s->label) {
		websWrite(wp, "<div  id=\"id_%s\">\n", s->nvname);
		websWrite(wp,"<div class=\"setting\">");
		if(strstr(s->label,".")) {
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(%s)</script></div>", s->label);
		}
		else  {
			websWrite(wp,"<div class=\"label\">%s</div>", s->label);
			
		}
	}

	if(s->type==1) {
		websWrite(wp,"<input name=\"%s\" type=\"password\"  id=\"%s\" value=\"%s\" size=\"%d\" maxlength=\"%d\"  />", 
			s->nvname,s->nvname, curval, s->size, s->maxlen);
	}
	else {
		websWrite(wp,"<input name=\"%s\" id=\"%s\" value=\"%s\" size=\"%d\" maxlength=\"%d\"  />", 
			s->nvname,s->nvname, curval, s->size, s->maxlen);
	}
	if(s->label) {
		websWrite(wp,"</div>");
		websWrite(wp,"</div>");
	}
	
}

void smtgw_show_checkbox_widget(webs_t wp, s_spaceradio_t *s)
{

	websWrite(wp, "<div class= \"setting\" >");
	if(strstr(s->label,".")) {
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(%s)</script></div>", s->label);
	}
	else {
		websWrite(wp, "<div class = \"label\">%s</div>", s->label);
	}
	if(s->onclick) {
  		websWrite(wp, "<input type=\"checkbox\" value=\"1\" name=\"%s\" onclick=\"%s(this.form)\"", s->nvname, s->onclick);
	}
	else {
		websWrite(wp, "<input type=\"checkbox\" value=\"1\" name=\"%s\" ", s->nvname);
	}
        if(s->nv_match(s->nvname, "1")) {
                websWrite(wp, "checked=\"checked\"");
        }
        websWrite(wp,"/>\n");
	websWrite(wp, "</div>");
}

void smtgw_show_spaceradio_widget(webs_t wp, s_spaceradio_t *s)
{

	websWrite(wp,"<div class=\"setting\">");
	if(strstr(s->label,".")) {
		websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(%s)</script></div>", s->label);
	}
	else {
		websWrite(wp, "<div class = \"label\">%s</div>", s->label);
	}
	if(s->onclick) {
		websWrite(wp,
	                      "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"%s\"  onclick=\"%s(this, true)\" %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
	                       s->nvname,s->onclick, s->nv_match(s->nvname, "1") ?"checked=\"checked\"" : "");
	        websWrite(wp,
	                      "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"%s\" onclick=\"%s(this, false)\" %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
	                      s->nvname, s->onclick,s->nv_match(s->nvname,"0") ?"checked=\"checked\"" : "");
	}
	else {
		websWrite(wp,
	                      "<input class=\"spaceradio\" type=\"radio\" value=\"1\"  name=\"%s\"   %s><script type=\"text/javascript\">Capture(share.enable)</script></input>&nbsp;\n",
	                       s->nvname, s->nv_match(s->nvname, "1") ?"checked=\"checked\"" : "");
	        websWrite(wp,
	                      "<input class=\"spaceradio\" type=\"radio\" value=\"0\"  name=\"%s\"  %s><script type=\"text/javascript\">Capture(share.disable)</script></input>\n",
	                      s->nvname, s->nv_match(s->nvname,"0") ?"checked=\"checked\"" : "");
	}
	websWrite(wp,"</div>");
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"show_spaceradio_widget..");

}

void smtgw_show_select_widget(webs_t wp, s_select_t *s)
{
	char options_val[512]="";
	char options_lab[512]="";

	memcpy(options_val, s->options_val, sizeof(s->options_val));
	memcpy(options_lab, s->options_lab, sizeof(s->options_lab));

	char nvname[128]="";
	if(s->index>0) {
		sprintf(nvname, "%s%d", s->nvname, s->index);
	}
	else {
		sprintf(nvname, "%s", s->nvname);
	}

	if(s->label) {
		websWrite(wp, "<div  id=\"id_%s\">\n", nvname);
		websWrite(wp, "<div class=\"setting\" >");
		
		if(strstr(s->label,".")) {
			websWrite(wp,"<div class=\"label\"><script type=\"text/javascript\">Capture(%s)</script></div>", s->label);
		}
		else {
			websWrite(wp, "<div class = \"label\">%s</div>", s->label);
		}
	}
	else {
		websWrite(wp, "<td>");
	}

	if(s->on_change) {
		websWrite(wp, "<select name=\"%s\"  id=\"%s\" onchange=\"%s(this.form.%s.selectedIndex, this.form)\">\n", nvname, nvname, s->on_change, nvname);
	}
	else {
		websWrite(wp, "<select name=\"%s\"  id=\"%s\" >\n", nvname, nvname);
	}
	websWrite(wp, "<script type=\"text/javascript\">\n");
	websWrite(wp, "//<![CDATA[\n");

	char *p_val = options_val;
	char *p0_val;
	char *p_lab = options_lab;
	char *p0_lab;

	if(strstr(p_val,"-")) {
		int pl_start = atoi(strsep(&p_val, "-"));
		int pl_end = atoi(strsep(&p_val, "-"));
		int p_start=pl_start;

		while(p_start<=pl_end) {
			char index[48]="";
			sprintf(index, "%d", p_start);
			websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", index);
			if(s->curval) {
				if(strlen(s->curval)&&!strcmp(s->curval, index))
					websWrite(wp, " selected=\\\"selected\\\"");
			}
			else if (s->nv_match(nvname, index))
			{
				websWrite(wp, " selected=\\\"selected\\\"");
			}
			if(strstr(p_lab,"-")) {
				websWrite(wp, ">\"  + \"%s\" + \"</option>\");\n", index);
			}
			else {
				char label[512]="";
				sprintf(label, "%s%d", p_lab, p_start);
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"label=%s", label);
				websWrite(wp, ">\"  + %s+ \"</option>\");\n", label);
			}
			p_start++;
		}
		
	}
	else if(strstr(p_val,"NULL"))
	{
		;
	}
	else {
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
		while((p0_val=strsep(&p_val, ","))&&(p0_lab=strsep(&p_lab, ","))) {
			//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"s->nvname:%s, p0_val=%s, p0_lab=%s", s->nvname, p0_val, p0_lab);
			websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", p0_val);
			
			if(s->curval) {
				if(strlen(s->curval)&&!strcmp(s->curval, p0_val))
					websWrite(wp, " selected=\\\"selected\\\"");
			}
			else if (s->nv_match(nvname, p0_val))
			{
				websWrite(wp, " selected=\\\"selected\\\"");
			}

			if(strstr(p0_lab,"."))
				websWrite(wp, ">\"  + %s+ \"</option>\");\n", p0_lab);
			else
				websWrite(wp, ">\"  + \"%s\" + \"</option>\");\n", p0_lab);
			
		}
		
	}

	websWrite(wp, "//]]>\n");
	websWrite(wp, "</script>\n");
	websWrite(wp, "</select>\n");
	if(s->label) {
		websWrite(wp, "</div>\n");
		websWrite(wp, "</div>\n");
	}
	else {
		websWrite(wp, "</td>");
	}
}

void smtgw_show_select_option(webs_t wp, s_select_option_t *s)
{
	websWrite(wp, "document.write(\"<option value=\\\"%s\\\"", s->option_val);
	
	if (!strcmp(s->curval, s->option_val)) {
		websWrite(wp, " selected=\\\"selected\\\"");
	}
	
	if(strstr(s->option_lab,".")) {
		websWrite(wp, ">\" + %s + \"</option>\");\n", s->option_lab);
	}
	else  {
		websWrite(wp, ">\" + \"%s\" + \"</option>\");\n", s->option_lab);
	}
}
