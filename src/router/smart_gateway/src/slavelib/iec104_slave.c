#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <time.h>
#include <stdarg.h>
#include <syslog.h>
#include <dirent.h>
#include <sys/vfs.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/tcp.h>
#include <sys/ipc.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include "moduletype.h"

#include "common.h"
#include "timeout.h"
#include "list.h"
#include "libs104.h"
#include "log.h"
#include "history.h"
#include "libiec.h"

extern struct list_head plc_list;

//int p104_mutation_msg_pack(cliskfds_t *obj, unsigned char typ, node_t *elm);
void p101_di_check_status(int ctidx);

#ifdef HAVE_FF2520200418F3V2
extern fds_t fds[5];
static unsigned char reset_datapack_send[13]={0x01,0x10,0x01,0x88,0x00,0x02,0x04,0x00,0x6F,0x00,0x55,0x07,0xDB}; //Ô¶³Ì¸´¹é
static unsigned char reboot_datapack_send[13]={0x01,0x10,0x01,0x80,0x00,0x02,0x04,0x00,0x6F,0x00,0x55,0x06,0x7D};//Ô¶³ÌÖØÆô
#endif


int SendData_callback(void *portObj, void *pData, int len)
{
	DLOG(LOG_LEVEL_NORMAL,"xxx");
	if(portObj!=NULL) {
		int fd = *(int *)portObj;
		int r = 0;
		if(fd>0) {
			r = send(fd, pData, len, 0);
			SMTGW_LOG(LOG_LEVEL_DEBUG,"[SendData]%d bytes", r);
			SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, len, pData);
			#ifdef HAVE_FG100_FF2120210617X1RW
			FF2120210617X1RW_Msg_Print("master<-", pData, len);
			#endif
		}
	}
	return 0;
}

void init_cliskfds(ct_t *c)
{
	int i;
	ct_104_t *p = &c->pa.p_104_s;
	s104_loop_t *s = &p->s104;

	time_t timenow;
	time(&timenow);
	
	for(i=0;i<P104_MAXCLI;i++) {
		cliskfds_t *obj = p104_get_obj(s, i);
		obj->skfd= -1;
		obj->recv_sn= 0;
		obj->send_sn= 0;
		memset(obj->databuf,0, sizeof(obj->databuf));
		obj->datalen = 0;
		obj->linkreset = 0;
		obj->LinkTesttimeout = 30;
#ifdef HAVE_FG100_FF78500000043BF6
		obj->per_cyc = 0;
#else
		char per_cyc[32]="";
		sprintf(per_cyc, "per_cyc%d", c->idx+1);
		obj->per_cyc = atoi(nvram_default_get(per_cyc,"30"));
#endif
		obj->ctidx = c->idx;
		obj->reason_length = p->resnlen;
		obj->comm_addr_length = p->commlen;
		obj->info_length = p->infolen;
		obj->comm_app_addr = p->linkaddr;
		DLOG(LOG_LEVEL_DEBUG,"obj->comm_app_addr=%d\n", obj->comm_app_addr);
		obj->LinkTestcycle = atoi(nvram_default_get("p104rpt","15"));
		
		obj->T0_last_time = timenow;
		obj->T0_intv_time=atoi(nvram_default_get("p104s_T0","30"));
		obj->T1_last_time = timenow;
		obj->T1_intv_time=atoi(nvram_default_get("p104s_T1","15"));
		obj->T2_last_time = timenow;
		obj->T2_intv_time=atoi(nvram_default_get("p104s_T2","20"));
		obj->T3_last_time = timenow;
		obj->T3_intv_time=atoi(nvram_default_get("p104s_T3","20"));
		
		obj->direxe = 1;

		obj->SendData = SendData_callback;
	}
	DLOG(LOG_LEVEL_DEBUG,"xxx");
}

int p104_online_check(ct_t *c)
{
	ct_104_t *p = &c->pa.p_104_s;
	s104_loop_t *s = &p->s104;
	
	int i = 0;
	int online = 0;
	for(i=0;i<P104_MAXCLI;i++) {
		cliskfds_t *obj = p104_get_obj(s,i);
		if(obj->skfd>0) {
			online = 1;
		}
	}
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)online:%d\n", __func__, __LINE__, online);
	return online;
}


int p104_history_store(plc_t *plcchn, ct_t *ct, plc_data_node_t *p_elm, node_t *elm)
{
	
	if(!p104_online_check(ct)&&p_elm->change_report) {
		SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)101 Master Offline  store\n", __func__, __LINE__);
		iec_history_node_t h;
		unsigned char timebuf[8]="";
		p101_get_timestamp(timebuf);
		
		history_101_data_pack(ct, &h, elm, timebuf);
		if(h.datalen>0)
			history_data_insert(plcchn, ct, (void * )&h);
     }
}

int  data_Multiplicative(int typ, node_t *elm,  char *coef, char *out)
{
	int r = -1;
	char *in = elm->databuf;
	int len = elm->datalen;
	unsigned char datatype = elm->data_type;
	
	DLOG(LOG_LEVEL_DEBUG,"coef:%s", coef);
	SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, len, in);
	DLOG(LOG_LEVEL_DEBUG,"datatype:%d",datatype);
	if(strlen(coef)>0) {
		if(!strcmp(coef, "1")) r = 0;
		if(!strcmp(coef, "1.0")) r = 0;
		if(!strcmp(coef, "0.0")) r = 0;
		if(!strcmp(coef, "0")) r = 0;

		if(r==0) {
			if(len==2) {
				out[0]=in[1];
				out[1]=in[0];
				
			}else if(len == 4){
				out[0]=in[3];
				out[1]=in[2];
				out[2]=in[1];
				out[3]=in[0];
			}
			return len;
		}
		DLOG(LOG_LEVEL_NORMAL,"data_mut:typ=%d", typ);
		if((typ==13)||(typ==14)||(typ==36)) {
			if(len==2) {
				short int16;
				memcpy(&int16, in, len);
				int16 = htons(int16);
				int int32 = 0;
				if((int16&0x8000)&&(datatype==DATA_INT16)) {
					int32 = 0-(~int16+1);
					DLOG(LOG_LEVEL_NORMAL,"int16:%d", int32);
				}
				else {
					int32 = (unsigned short)int16;
				}
				DLOG(LOG_LEVEL_NORMAL,"int32:%d", int32);
				float coef_f = atof(coef);
				float f = int32*coef_f;
				unsigned int *int0 = &f;
				memcpy(out,int0,4);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"result2 float:%f", f);
				
			}
			if(len == 4) {
				unsigned  int int0,*int1;
				memcpy(&int0, in, len);
				int0 = htonl(int0);
				float *flot,flot1,flot2;
				flot1 = atof(coef);
				
				flot2 = flot1*int0;
				SMTGW_LOG(LOG_LEVEL_NORMAL,"result4 float:%f", flot2);
				int1 = &flot2;
				memcpy(out,int1,4);
			}
		}
		if((typ==9)||(typ==10)||(typ==11)||(typ==12)) 
		{
			if(len==2) 
			{
				short inte;
				memcpy(&inte, in, len);
				inte = htons(inte);
				float coef_f = atof(coef);
				
				float f = inte*coef_f;
				
				int r = (int)f;
				SMTGW_LOG(LOG_LEVEL_NORMAL,"result float:%f,int:%d", f,r);
				//r = htonl(r);
				short ret = (short)r;
				memcpy(out,&ret,2);
			}
#ifdef HAVE_IEC101_FF625110001890E0
			else if(len==1) 
			{
				memcpy(out, in ,2);
			}
			else if(len==4) 
			{
				long int f_dataval = 0;
				memcpy(&f_dataval, in, 4);
				f_dataval= htonl(f_dataval);
				unsigned int a = f_dataval;
				float *f = &a;
				SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)f = %f", __func__, __LINE__,*f);
				int r = (int)(*f * 10);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)int1 = %d", __func__, __LINE__,r);
				memcpy(out, &r, 2);
			}
#endif
		}
		if((typ==15)||(typ==16)||(typ==37)) {
			if(len==2) {
				short inte;
			
				memcpy(&inte, in, len);
				inte = htons(inte);
				float coef_f = atof(coef);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"inte=%d,coef_f=%f", inte, coef_f);
				float f = inte*coef_f;
				int int0 = (int)f;
				memcpy(out,&int0,4);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"result float:%f", f);
			}
			if(len == 4) {
				long int int0,int1;
				memcpy(&int0, in, len);
				int0 = htonl(int0);
				float flot1,flot2;
				flot1 = atof(coef);
				flot2 = flot1*int0;
				SMTGW_LOG(LOG_LEVEL_NORMAL,"result float:%f", flot2);
				int1 = (int)flot2;
				memcpy(out,&int1,4);
			}
		}
		
		SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, 4, out);
		return len;
	}
	else {
		if(len==2) {
			out[0]=in[1];
			out[1]=in[0];
		}else if(len == 4){
			out[0]=in[3];
			out[1]=in[2];
			out[2]=in[1];
			out[3]=in[0];
		}
		return len;
	}
}

#ifdef HAVE_EDGE_CALC
void add_data_node(unsigned char *dataid, unsigned char datatype, unsigned int infoaddr, unsigned char *id, 
	unsigned char *coef, unsigned char *offset)
{

	node_t *elm;

	elm = (node_t *)malloc(sizeof(node_t));
	memset(elm, 0, sizeof(node_t));
	elm->iv = 1;
	strcpy(elm->dataid, dataid);
	elm->datatype = datatype;
	elm->infoaddr = infoaddr;
	strcpy(elm->id, id);
	strcpy(elm->coef, coef);
	strcpy(elm->offset, offset);

	list_add_tail(&elm->data_node, &node_list);
	
}

int iec104_get_data_by_id(char *portid, char *val)
{	
	node_t *elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &node_list) {
		elm = list_entry(list, node_t, data_node);

		if(!strcmp(elm->id, portid)) {
			if(elm->datatype==MSG_YX) {
				sprintf(val, "%d", elm->databuf[0]);
				return 1;
			}else {
				unsigned int dataval = 0;
				SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG,4, elm->databuf);
				memcpy(&dataval, elm->databuf, 4);

				float *f = &dataval;
				sprintf(val, "%f",  *f);
				return 1;
			}
		}
		
	}

	return 0;
}

void p104_pack_edge(cliskfds_t *obj, unsigned char typ, unsigned char cot, unsigned char reporttype)
{
	int p104_add_timestamp(unsigned char typ, unsigned char *sendbuf, int len);
	char word[256]="";
	char *next, *wordlist;
	char cmdlist[240000] = "";
	strcpy(cmdlist,nvram_safe_get("calcpts"));

	wordlist = cmdlist;

	unsigned char sendbuf[512]="";
	int sendlen = 0;

	if(obj->skfd <0) return 0;

	int fragment_size = atoi(nvram_default_get("flgmtsz", "210"));

	int idxtmp = 0;

	int synidx, count=0;
	unsigned short snd_sn = obj->send_sn*2;
	unsigned short rev_sn = obj->recv_sn*2;

	sendbuf[sendlen++] = 0x68;
	sendbuf[sendlen++] = 0x00;//asdu length
	memcpy(&sendbuf[sendlen], &snd_sn,2);synidx = sendlen;sendlen+=2;
	memcpy(&sendbuf[sendlen], &rev_sn,2);sendlen+=2;
	
	sendbuf[sendlen++] = typ;
	sendbuf[sendlen++] = 0x00;//vsq
	sendbuf[sendlen++] = cot;//cot
	sendbuf[sendlen] = 0x00;//cot
	
	if(obj->reason_length == 1) {
		;
	}
	else if(obj->reason_length == 2) {
		sendlen+=1;
	}
	else {
		sendlen+=2;
	}

	if(obj->comm_addr_length == 2) {
		memcpy(&sendbuf[sendlen], &obj->comm_app_addr,2);sendlen+=2;
	}else if(obj->comm_addr_length == 1) {
		sendbuf[sendlen]= obj->comm_app_addr;sendlen+=1;
	}
	else if(obj->comm_addr_length == 3) {
		memcpy(&sendbuf[sendlen], &obj->comm_app_addr,3);sendlen+=3;
	}

	idxtmp = sendlen;
	unsigned char infolen = obj->info_length;

	foreach(word, wordlist, next) {
		char *port = word;
		char calcstr[128]="";
		char infoaddrstr[24]="";
		
		strcpy(calcstr, strsep(&port, ","));
		strcpy(infoaddrstr, strsep(&port, ","));
		unsigned int infoaddr = atoi(infoaddrstr);
		switch (typ) {
			case 1:case 2:case 3:
			case 4:case 30:case 31:
			{
				
				break;
			}
			case 13:case 36:
			{
				memcpy(sendbuf+sendlen, &infoaddr, infolen);sendlen+=infolen;
				
				unsigned char out[8]="";
				edge_calculation(calcstr, out);
				memcpy(sendbuf+sendlen, out, 4);sendlen+=4;
				
				sendbuf[sendlen++] = 0x00;
				count++;
				
				break;
			}
		}
		
		sendbuf[7] = count;
		sendlen+=p104_add_timestamp(typ, sendbuf, sendlen);
		if((sendlen>=fragment_size)||(count>=29)) {
			count = 0;
			
			sendbuf[1] = sendlen -2;
			snd_sn = obj->send_sn*2;
			memcpy(sendbuf+synidx, &snd_sn, 2);
			SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG,sendlen, sendbuf);
			obj->SendData(&obj->skfd, sendbuf, sendlen);

			obj->send_sn++;

			sendlen =idxtmp;
			
			usleep(500000);
			SMTGW_LOG(LOG_LEVEL_NORMAL,"syn:%d", obj->send_sn);
		}
		
	}
	snd_sn = obj->send_sn*2;
	if(count==0) {
		return;
	}else {
		obj->send_sn++;
	}

	sendbuf[1] = sendlen -2;
	memcpy(sendbuf+synidx, &snd_sn, 2);
	
	return obj->SendData(&obj->skfd, sendbuf, sendlen);
}
#elif HAVE_COEF_FF62535000873EBE
void add_data_node(unsigned char *dataid, unsigned char datatype, unsigned int infoaddr, unsigned char *coef)
{

	node_t *elm;

	elm = (node_t *)malloc(sizeof(node_t));
	memset(elm, 0, sizeof(node_t));
	elm->iv = 1;
	strcpy(elm->dataid, dataid);
	elm->datatype = datatype;
	elm->infoaddr = infoaddr;
	strcpy(elm->coef, coef);
	
	list_add_tail(&elm->data_node, &node_list);
	
}

#else
node_t * add_data_node(ct_t *c, unsigned char *dataid, unsigned char datatype, unsigned int infoaddr, int count)
{

	node_t *elm;
	ct_104_t *p = &c->pa.p_104_s;
	elm = (node_t *)common_malloc(sizeof(node_t));
	memset(elm, 0, sizeof(node_t));
	elm->iv = 1;
	elm->nodeidx = count;
	strcpy(elm->dataid, dataid);
	elm->datatype = datatype;
	elm->infoaddr = infoaddr;
	DLOG(LOG_LEVEL_DEBUG,"xxx");
	elm->numcmp=NULL;
	plc_data_node_t * dn = plc_mgmt_get_elm_2(dataid);
	if(dn) {
		numcmp_t *np = get_numcmp(dn);
		if(np) {
			elm->numcmp = np;
		}
	}

	list_add_tail(&elm->data_node, &p->node_list);
	return elm;
	
}
#endif

#if 1

int p104_type_switch(int type_in)
{
	int datatype = 13;
	
	if(type_in==MSG_YX) datatype=1;
	if(type_in==MSG_YC) datatype=9;
	if(type_in==MSG_FLOAT) datatype=13;
	if(type_in==MSG_DOUBLE_YX) datatype=3;
	if(type_in==MSG_DOUBLE_YX_CHANGE) datatype=3;

	return datatype;
}

int p104_switch_data_order(node_t *elm, unsigned char datatype, unsigned char *out)
{
	
	int datalen = LibGetLenByAddressType(datatype);
	if(datalen==2) {
		if(elm->datalen==2) {
			out[0]=elm->databuf[1];
			out[1]=elm->databuf[0];
		}
		else {
			out[0]=elm->databuf[3];
			out[1]=elm->databuf[2];
			out[2]=elm->databuf[1];
			out[3]=elm->databuf[0];
		}
		return 1;
	}
	else if(datalen==4) {
		out[0]=elm->databuf[3];
		out[1]=elm->databuf[2];
		out[2]=elm->databuf[1];
		out[3]=elm->databuf[0];
		return 1;
	}
	return 0;
}

node_t *p104_find_node_elm(ct_t *c, char *dataname)
{
	node_t *elm;
	struct list_head *list;
	struct list_head *q;

	ct_104_t *p = &c->pa.p_104_s;

	list_for_each_safe(list, q, &p->node_list) {
		elm = list_entry(list, node_t, data_node);
		if(!strcmp(elm->dataid, dataname)) {
			return elm;
		}
	}

	return NULL;
}

void iec104_set_change_data(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, node_t *elm)
{
	ct_104_t *p = &c->pa.p_104_s;
	s104_loop_t *s = &p->s104;

	unsigned char datatype=elm->datatype;

#ifndef HAVE_FF77300000086E5A_RELAY
	datatype = p104_type_switch(elm->datatype);
#endif

	DLOG(LOG_LEVEL_DEBUG,"set datatype=%d, ioaddr:%d", datatype,elm->infoaddr);
	unsigned char *pd = elm->databuf;
	SMTGW_APP_DUMP_BUFFER(elm->datalen, pd);
#ifdef HAVE_QCA9531
	unsigned char tmpbuf[16]="";
	if(p104_switch_data_order(elm, p_elm->datatype, tmpbuf)) {
		pd=tmpbuf;
	}
#endif
	p104_value_set(s, datatype, pd, elm->datalen, elm->infoaddr);
	
}

void iec104_set_data_invalid(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, node_t *elm)
{
	ct_104_t *p = &c->pa.p_104_s;
	s104_loop_t *s = &p->s104;

	unsigned char datatype=elm->datatype;

#ifndef HAVE_FF77300000086E5A_RELAY
	datatype = p104_type_switch(elm->datatype);
#endif

	memset(elm->databuf,0,sizeof(elm->databuf));
	elm->iv = 1;
	DLOG(LOG_LEVEL_DEBUG,"set datatype=%d, ioaddr:%d invalid", datatype,elm->infoaddr);
	p104_value_set_invalid(s, datatype,elm->infoaddr);
	
	
}

void iec104_set_elm_data_report_disable(ct_t *c, node_t *elm)
{
	ct_104_t *p = &c->pa.p_104_s;
	s104_loop_t *s = &p->s104;

	unsigned char datatype=elm->datatype;

	DLOG(LOG_LEVEL_DEBUG,"elm->datatype:%d", elm->datatype);
#ifndef HAVE_FF77300000086E5A_RELAY
	datatype = p104_type_switch(elm->datatype);
#endif

	DLOG(LOG_LEVEL_DEBUG,"set datatype=%d, ioaddr:%d report disabled", datatype,elm->infoaddr);
	p104_value_set_report_disable(s, datatype,elm->infoaddr);
	
}

node_t *iec104_set_data_report_disable(ct_t *c, char *devaddr)
{
	node_t *elm;
	struct list_head *list;
	struct list_head *q;

	ct_104_t *p = &c->pa.p_104_s;
	DLOG(LOG_LEVEL_DEBUG,"xxx");

	list_for_each_safe(list, q, &p->node_list) {
		elm = list_entry(list, node_t, data_node);
		DLOG(LOG_LEVEL_DEBUG,"elm->devaddr_str:%s, devaddr:%s", elm->devaddr_str, devaddr);
		if(atoi(elm->devaddr_str)==atoi(devaddr)) {
			DLOG(LOG_LEVEL_DEBUG,"xxx");
			iec104_set_elm_data_report_disable(c, elm);
		}
	}

	return NULL;
}

unsigned char iec104_set_double_point_switch(unsigned char p1,  unsigned  char p2)
{
	unsigned char ch = 0x01;
#ifdef HAVE_FG100_FF78500000043BF6
	if((p1==0x00)&&(p2==0x00))
		ch = 0x00;
	else if((p1==0x00)&&(p2==0x01))
		ch = 0x01;
	else if((p1==0x01)&&(p2==0x00))
		ch = 0x02;
	else if((p1==0x01)&&(p2==0x01))
		ch = 0x03;
	
#else
	if((p1==0x00)&&(p2==0x01))
		ch = 0x01;
	if((p1==0x01)&&(p2==0x00))
		ch = 0x02;
#endif
	
	
	DLOG(LOG_LEVEL_DEBUG,"val1:%d, val2:%d, ch:%d", p1, p2, ch);
	return ch;
}

void iec104_set_bit_data_node(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, node_t *elm, unsigned char *dataval, int idx)
{
        if(!dataval) {
		iec104_set_data_invalid(plcchn, c,  p_elm, elm);
		return;
	}
#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_set_bit_data_node(plcchn,  c, p_elm,  elm, dataval,  idx);
	return;
#endif
	unsigned char ch = get_bit(dataval, idx);
	
	//if((ch!=elm->databuf[0])||elm->iv) {
	if(1) {
		DLOG(LOG_LEVEL_DEBUG,"xxx");
		if(elm->datatype==MSG_DOUBLE_YX) {
			if(elm->next_node!=NULL) {
				DLOG(LOG_LEVEL_DEBUG,"xxx");
				elm->databuf[0] = ch;
				elm->datalen = 1;
				return;
			}
			else if(elm->pre_node!=NULL) {
				DLOG(LOG_LEVEL_DEBUG,"xxx");
				node_t *pre_node = (node_t *)elm->pre_node;
				elm->databuf[0] = iec104_set_double_point_switch(pre_node->databuf[0], ch);
			}
			else {
				if(plcchn->devtyp==PLC_IEC_101_MASTER) {
				elm->databuf[0]=dataval[0];
				DLOG(LOG_LEVEL_DEBUG,"PLC_IEC_101_MASTER set %s value:%d", p_elm->portid, ch);
				}
				else {
					if(ch>0) elm->databuf[0]=0x02;
				}
			}
		 }
		/*
		else if(elm->datatype==MSG_DOUBLE_YX) {
			if(plcchn->devtyp==PLC_IEC_101_MASTER) {
				elm->databuf[0]=dataval[0];
				DLOG(LOG_LEVEL_DEBUG,"PLC_IEC_101_MASTER set %s value:%d", p_elm->portid, ch);
			}
			else {
				if(ch>0) elm->databuf[0]=0x02;
			}
		}
		*/
		else {
			elm->databuf[0]=ch;
		}
		p104_history_store(plcchn, c, p_elm,  elm);
		elm->datalen = 1;
		iec104_set_change_data(plcchn, c, p_elm, elm);
		
	}
}

void iec104_set_analog_data(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, node_t *elm, char *dataval, int rpt_oper_data)
{
	DLOG(LOG_LEVEL_NORMAL,"xxx");
	if(elm->datatype==MSG_YC) {
		int a = atoi(dataval);
		if(rpt_oper_data) {
			elm->databuf[0] = a/256;
			elm->databuf[1] = a%256;
			elm->datalen = 2;
		}
	}
	else {
		float a = atof(dataval);
		char tmpbuf[8]="";
		memcpy(tmpbuf, &a, sizeof(a));
		elm->databuf[0] = tmpbuf[3];
		elm->databuf[1] = tmpbuf[2];
		elm->databuf[2] = tmpbuf[1];
		elm->databuf[3] = tmpbuf[0];
		elm->datalen = 4;
	}
	SMTGW_APP_DUMP_BUFFER(elm->datalen, elm->databuf);
	iec104_set_change_data(plcchn, c, p_elm, elm);
}

void iec104_set_analog_data_node(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, node_t *elm, unsigned char *dataval, int idx)
{	
       if(!dataval) {
		iec104_set_data_invalid(plcchn, c,  p_elm, elm);
		return;
	}
#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_set_analog_data_node(plcchn,  c,  p_elm, elm,  dataval,  idx);
	return;
#endif
	int nodelen = LibGetLenByAddressType(p_elm->datatype);

	if(!memcmp(elm->databuf, dataval+idx, nodelen)) {
		if(!elm->iv) return;
	}
	

	int report_enable = 1;
#ifdef HAVE_FG100_FF78500000043BF6
	report_enable = FF78500000043BF6_AI_Dead_Band(elm, dataval+idx);
	if(report_enable) {
		memcpy(elm->databuf, dataval+idx, nodelen);
	}
#else
	DLOG(LOG_LEVEL_NORMAL,"xxx");
	SMTGW_APP_DUMP_BUFFER(nodelen,dataval+idx);
	memcpy(elm->databuf, dataval+idx, nodelen);
#endif
	elm->datalen = nodelen;

	p104_history_store(plcchn, c, p_elm,  elm);

	numcmp_t *np = elm->numcmp;
	int rpt_org_data = 0;
	int rpt_oper_data =0;
	mqtt_get_report_attribute(np, &rpt_org_data, &rpt_oper_data);
	char dataname[DATA_ID_LEN]={0};
	char datavalue[256]={0};

	common_get_node_value_2( 0, p_elm, dataval+idx, datavalue);
	//common_get_node_value(idx,  p_elm, dataname, datavalue, 0);
	DLOG(LOG_LEVEL_NORMAL,"idx=%d, datavalue=%s", idx, datavalue);

	if(rpt_oper_data) {
		char dataid[64]={0};
		char oprval[32]={0};
		DLOG(LOG_LEVEL_NORMAL,"xxx");
		plc_mgmt_plc_val_compt(p_elm, datavalue, oprval);
		iec104_set_analog_data(plcchn,  c,  p_elm, elm, oprval, rpt_oper_data);
	}
	else {
		DLOG(LOG_LEVEL_NORMAL,"xxx");
		iec104_set_analog_data(plcchn,  c,  p_elm, elm, datavalue, rpt_oper_data);
	}
}


void iec104_set_data_node(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, unsigned char *dataval)
{	
	node_t *elm;
	struct list_head *list;
	struct list_head *q;
	ct_104_t *p = &c->pa.p_104_s;
	s104_loop_t *s = &p->s104;
	
	int i = 0, idx=0;
	unsigned char datatype = p_elm->datatype;
	int nodelen = LibGetLenByAddressType(datatype);

	unsigned char datacnt = p_elm->cnt;
#ifdef HAVE_FF77300000086E5A_RELAY
	datacnt = 1;
#endif
	for(i=0;i<datacnt;i++) {
		char dataname[64]="";
		if(datacnt==1)
			sprintf(dataname,"%s", p_elm->portid);
		else
			sprintf(dataname,"%s%d", p_elm->portid, i+1);
		node_t *elm =NULL;
#ifdef HAVE_FF77300000086E5A_RELAY		
		elm = FF77300000086E5A_find_node_elm(c, plcchn->chn, p_elm->deviceName, p_elm->devaddr_str, dataname);
#else
		elm = p104_find_node_elm(c, dataname);
#endif
		if(!elm) continue;

		if(p_elm->datatype==DATA_BIT) {
			iec104_set_bit_data_node(plcchn, c, p_elm, elm, dataval, idx);
		}
		else {
			iec104_set_analog_data_node(plcchn, c, p_elm, elm, dataval,  idx);
		}

		strcpy(elm->devaddr_str, p_elm->devaddr_str);
		elm->datalen = nodelen;
		elm->data_type = datatype;
		if(dataval)
			elm->iv=0;
		else
			elm->iv=1;
		idx+=nodelen;

	}
}

#else
void iec104_set_data_node(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, unsigned char *dataval)
{	
	node_t *elm;
	struct list_head *list;
	struct list_head *q;
	ct_104_t *p = &c->pa.p_104_s;
	s104_loop_t *s = &p->s104;
#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_set_data_node(plcchn, c,p_elm, dataval);
	return;
#endif
	
	int i = 0, idx=0;
	unsigned char datatype = p_elm->datatype;
	int nodelen = LibGetLenByAddressType(datatype);
	unsigned char datacnt = p_elm->cnt;
	
	for(i=0;i<datacnt;i++) {
		char dataname[64]="";
		if(datacnt==1)
			sprintf(dataname,"%s", p_elm->portid);
		else
			sprintf(dataname,"%s%d", p_elm->portid, i+1);
		
		list_for_each_safe(list, q, &p->node_list) {
			elm = list_entry(list, node_t, data_node);
			
			if(!strcmp(elm->dataid, dataname)) {
				strcpy(elm->devaddr_str, p_elm->devaddr_str);
				if(dataval==NULL) {
					elm->iv=1;
					memset(elm->databuf, 0, 4);
					continue;
				}
				if(datatype==0) {
					unsigned char ch = get_bit(dataval, i);
#ifdef HAVE_FG100_FF78500000043BF6
					ch = dataval[0];
#endif
					SMTGW_LOG(LOG_LEVEL_NORMAL,"ch=%d#####", ch);
					if(ch!=elm->databuf[0]) {
#ifdef HAVE_FG100_FF78500000043BF6
						if(elm->datatype==MSG_DOUBLE_YX_CHANGE) {
							if((elm->databuf[0]==0)&&(ch==0x01)) {
								elm->databuf[0] = 0x01;
							}
							if((elm->databuf[0]==1)&&(ch==0x02)) {
								elm->databuf[0] = 0x02;
							}
						 }
						else {
							elm->databuf[0]=ch;
						}
#else
						elm->databuf[0]=ch;
#endif
						int j = 0;
						p104_history_store(plcchn, c, p_elm,  elm);
						if(p_elm->change_report) {
							for(j=0;j<P104_MAXCLI;j++) {
								cliskfds_t *obj = p104_get_obj(s, j);
								if(obj->skfd>0) {
									if(elm->datatype==MSG_YX) {
										p104_mutation_msg_pack(obj, 0x01, elm);
									}
#ifdef HAVE_FG100_FF78500000043BF6
									else if(elm->datatype==MSG_DOUBLE_YX_CHANGE){
										p104_mutation_msg_pack(obj, 0x03, elm);
									}
#else
									else if(elm->datatype==MSG_DOUBLE_YX){
										p104_mutation_msg_pack(obj, 0x03, elm);
									}
#endif
								}
							}
						}
					}
					
				}else {
					if(memcmp(elm->databuf, dataval+idx, nodelen)) {
						int report_enable = 1;
#ifdef HAVE_FG100_FF78500000043BF6
						report_enable = FF78500000043BF6_AI_Dead_Band(elm, dataval+idx);
						if(report_enable) {
							memcpy(elm->databuf, dataval+idx, nodelen);
						}
#else
						memcpy(elm->databuf, dataval+idx, nodelen);
#endif
						p104_history_store(plcchn, c, p_elm,  elm);
						if(p_elm->change_report&&report_enable) {
							int j = 0;
							for(j=0;j<P104_MAXCLI;j++) {
								cliskfds_t *obj = p104_get_obj(s,j);
								if(obj->skfd>0) {
									int len = LibGetLenByAddressType(datatype);
									if(len==2) {
										p104_mutation_msg_pack(obj, 13, elm);
									}
									else
										p104_mutation_msg_pack(obj, 13, elm);
								}
							}
						}
					}
					
				}
				elm->datalen = nodelen;
				elm->data_type = datatype;
				elm->iv=0;
				idx+=nodelen;
				break;
			}
			
		}
	}
}
#endif

#ifdef HAVE_EDGE_CALC

void show_node_val(int i, FILE *fp)
{
	node_t *elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &node_list) {
		elm = list_entry(list, node_t, data_node);
		if(elm->datatype==MSG_YX) {
			fprintf(fp, "%d,%s,%s,%d,%d\r\n", i+1, elm->devaddr_str, elm->dataid, elm->data_type, elm->databuf[0]);
		}else {
			unsigned int dataval = 0;
			SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG,4, elm->databuf);
			memcpy(&dataval, elm->databuf, 4);
			//dataval = htonl(dataval);
			float *f = &dataval;
			fprintf(fp, "%d,%s,%s,%d,%f\r\n", i+1, elm->devaddr_str, elm->dataid, elm->data_type, *f);
		}
		
	}
}
	
#endif


void data_node_init(ct_t *c)
{
	char word[256]="";
	char *next, *wordlist;
	char cmdlist[240000] = "";

	char iec104points[32]="";
	sprintf(iec104points,"iec104points%d", c->idx+1);
	char iec104pointscnt[32]="";
	sprintf(iec104pointscnt,"iec104pointscnt%d", c->idx+1);
	
	strcpy(cmdlist,nvram_safe_get(iec104points));

	int realcount = atoi(nvram_safe_get(iec104pointscnt));
	int count = 0;
	wordlist = cmdlist;

	ct_104_t *p = &c->pa.p_104_s;
	s104_loop_t *s = &p->s104;

	double_point_t dbp;
	memset(&dbp, 0,sizeof(dbp));
	
	foreach(word, wordlist, next) {
		char *port = word;
#ifdef HAVE_EDGE_CALC
		char dataname[48]="";
		char dataid[48]="";
		char infoaddr[32]="";
		char datatype[24]="";
		char coef[24]="";
		char offset[24]="";

		strcpy(dataname, strsep(&port, ","));
		strcpy(dataid, strsep(&port, ","));
		strcpy(infoaddr, strsep(&port, ","));
		strcpy(datatype, strsep(&port, ","));
		strcpy(coef, strsep(&port, ","));
		strcpy(offset, strsep(&port, ","));
		if(strlen(coef)==0)
			strcpy(coef,"1.0");
		if(strlen(offset)==0)
			strcpy(offset,"0.0");
		

		add_data_node(dataname, atoi(datatype), atoi(infoaddr), dataid, coef, offset);
#else
		char dataname[64]="";
		char infoaddr[24]="";
		char datatype[10]="";
		
		strcpy(dataname, strsep(&port, ","));
		strcpy(infoaddr, strsep(&port, ","));
		strcpy(datatype, strsep(&port, ","));

		count++;
#ifdef HAVE_COEF_FF62535000873EBE
		char coef[24]="";
		strcpy(coef, strsep(&port, ","));
		add_data_node(dataname, atoi(datatype), atoi(infoaddr), coef);
#else
		DLOG(LOG_LEVEL_DEBUG,"xxx");
		node_t * n = add_data_node(c,dataname, atoi(datatype), atoi(infoaddr), count);
#endif
#endif
		int dp = atoi(datatype);
		int ioaddr =  atoi(infoaddr);
		
		unsigned char type = p104_type_switch(dp);

		if(dp==MSG_DOUBLE_YX) {
			if(dbp.index==0) {
				dbp.addr = ioaddr;
				dbp.arg = n;
				dbp.index++;
				DLOG(LOG_LEVEL_DEBUG,"xxx");
			}
			else if(dbp.index==1) {
				if(dbp.addr==ioaddr) {
					n->pre_node = dbp.arg;
					node_t * nd = dbp.arg;
					nd->next_node = n;
					DLOG(LOG_LEVEL_DEBUG,"xxx");
				}
				memset(&dbp, 0,sizeof(dbp));
			}
		}

		iec_node_list_t iec_node;
		
		iec_node.ioaddr = ioaddr;
		iec_node.timelast = time(NULL);
		iec_node.rpt_intv=0;
#ifdef HAVE_SENVI
		iec_node.rpt_disable=1;
#endif
		DLOG(LOG_LEVEL_DEBUG,"xxx");
		iec_node_add(s->ctx,&iec_node, type);
	}
	
}


#ifdef HAVE_COEF_FF62535000873EBE
float p104_ByteToFloat(unsigned char* byteArry)
{
	return *((float*)byteArry);
}
#endif

int p104_numcmp(node_t *elm, unsigned char msgtype, unsigned char *sendbuf, int bufidx)
{
	int ret = 0;
	unsigned char outbuf[8]="";
	
	if(elm->numcmp) {
		numcmp_t *p = elm->numcmp;
#ifdef HAVE_FG100_FF78500000043BF6
		if(!p->en) return 0;
#endif

		char value[64]="";
		char outval[64]="";
		unsigned  char datatype;
		
		plc_data_node_t node;
		memset(&node, 0, sizeof(node));
		node.numcmp = elm->numcmp;
			
		unsigned char orgbuf[4]="";
		if(msgtype==0x0d||msgtype==0x24) {
			orgbuf[0] = sendbuf[bufidx+3];
			orgbuf[1] = sendbuf[bufidx+2];
			orgbuf[2] = sendbuf[bufidx+1];
			orgbuf[3] = sendbuf[bufidx];
			//node_calculation_v2(orgbuf, DATA_FLOAT, p->upper_limit, p->lower_limit, outbuf);
			datatype = DATA_FLOAT;
			
		}
		else if(msgtype==0x09||msgtype==0x0a) {
			orgbuf[0] = sendbuf[bufidx+1];
			orgbuf[1] = sendbuf[bufidx];
			//node_calculation_v2(orgbuf, elm->data_type, p->upper_limit, p->lower_limit, outbuf);
			datatype = elm->data_type;
		}

		node.datatype = datatype;
		common_get_node_value_2(0, &node, orgbuf, value);
		plc_mgmt_plc_val_compt(&node, value, outval);
		float r = atof(outval);
		memcpy(outbuf, &r, sizeof(float));
		DLOG(LOG_LEVEL_DEBUG,"%s report val:%f", elm->dataid, r);

			
#ifdef HAVE_QCA9531
		sendbuf[bufidx++]=outbuf[3];
		sendbuf[bufidx++]=outbuf[2];
		sendbuf[bufidx++]=outbuf[1];
		sendbuf[bufidx++]=outbuf[0];
#else
		memcpy(sendbuf+bufidx, outbuf, 4);
#endif
		return 4;
	}
	return 0;
}

#if 0
int p104_elm_pack(cliskfds_t *obj, node_t *elm, unsigned char typ, char *sendbuf, int *cnt, double_point_t *dbp)
{
#ifdef HAVE_FF77300000086E5A_RELAY
	return FF77300000086E5A_104_elm_pack(obj, elm, typ,sendbuf, cnt, dbp);
#endif

#ifdef HAVE_FF2220230517GAO3
	if(elm->iv) {
		return 0;
	}
#endif

	int sendlen = 0;
	unsigned char infolen = obj->info_length;
	int count = 0;
	
	DLOG(LOG_LEVEL_DEBUG,"io addr:%lu", elm->infoaddr);
	sendbuf[sendlen++]=elm->infoaddr;
	sendbuf[sendlen++]=elm->infoaddr/256;
	sendbuf[sendlen++]=elm->infoaddr/65536;

	switch (typ) {
			case 1:case 2:case 30:
			{
				if(elm->datatype == MSG_YX) {
					DLOG(LOG_LEVEL_DEBUG,"elm->databuf[0]:%d", elm->databuf[0]);
					sendbuf[sendlen++] = (elm->iv?0x80:0x00)+elm->databuf[0];
					count++;
				}
				break;
			}
			case 3:case 4:case 31:
			{
				if(elm->datatype == MSG_DOUBLE_YX) {
					if(dbp) {
						if(dbp->index==0) {
							dbp->addr = elm->infoaddr;
							dbp->index++;
							dbp->val[0]=elm->databuf[0];
							
							DLOG(LOG_LEVEL_DEBUG,"MSG_DOUBLE_YX 0");
							sendlen-=infolen;
							return sendlen;
						}
						else if(dbp->index==1) {
							if(dbp->addr == elm->infoaddr) {
								dbp->val[1]=elm->databuf[0];
								sendbuf[sendlen++] = common_double_point_switch(dbp);
								count++;
								dbp->index=0;
								DLOG(LOG_LEVEL_DEBUG,"MSG_DOUBLE_YX 1");
							}
						}
					}
					else {
						DLOG(LOG_LEVEL_DEBUG, "MSG_DOUBLE_YX");
						ct_t *c = get_mult_center(obj->ctidx);
						if(!c) break;
						ct_104_t *p = &c->pa.p_104_s;
						node_t *t = p101_find_double_point(elm, &p->node_list);
						if(!t) break;

						double_point_t dbp;
						common_double_point_bzero(&dbp);
						dbp.addr = elm->infoaddr;
						DLOG(LOG_LEVEL_DEBUG, "elm->databuf[0]:%d, t->databuf[0]:%d",  elm->databuf[0], t->databuf[0]);
						if(elm->nodeidx<t->nodeidx) {
							dbp.val[0] = elm->databuf[0];
							dbp.val[1] = t->databuf[0];
						}
						else {
							dbp.val[0] = t->databuf[0];
							dbp.val[1] = elm->databuf[0];
						}
						sendbuf[sendlen++]= common_double_point_switch(&dbp);
						
						count++;
					}
				}

#ifdef HAVE_FG100_FF78500000043BF6
				if(elm->datatype == MSG_DOUBLE_YX_CHANGE){
					sendbuf[sendlen++] = elm->databuf[0];
					count++;
				}
#endif
				break;
			}
			case 9:
			{
				sendbuf[sendlen++]=elm->databuf[1];
				sendbuf[sendlen++]=elm->databuf[0];
				
				sendbuf[sendlen++]=0x00;
				count++;
				break;
			}
			case 13:case 36:
			{
				int bufidx = sendlen;
				DLOG(LOG_LEVEL_NORMAL,"xxx");
				if(elm->datatype == MSG_YC)
				{
					if(elm->data_type == DATA_FLOAT) 
					{
#ifdef HAVE_COEF_FF62535000873EBE
						float val = 0;
						unsigned char tem[4] = "";
						char f_val[46] = "";
						tem[0]=elm->databuf[3];
						tem[1]=elm->databuf[2];
						tem[2]=elm->databuf[1];
						tem[3]=elm->databuf[0];
						val = p104_ByteToFloat(tem);
						val *= atof(elm->coef);
						unsigned char *temp = (unsigned char*)&val;
						sendbuf[sendlen++]=temp[0];
						sendbuf[sendlen++]=temp[1];
						sendbuf[sendlen++]=temp[2];
						sendbuf[sendlen++]=temp[3];
#else
#ifdef HAVE_QCA9531
						memcpy(sendbuf+sendlen, elm->databuf, 4);sendlen+=4;
#else
						sendbuf[sendlen++]=elm->databuf[3];
						sendbuf[sendlen++]=elm->databuf[2];
						sendbuf[sendlen++]=elm->databuf[1];
						sendbuf[sendlen++]=elm->databuf[0];
#endif
						//memcpy(sendbuf+sendlen, elm->databuf, 4);sendlen+=4;
#endif
						
					}
					else {

						DLOG(LOG_LEVEL_NORMAL,"xxx");
						unsigned char out[8]="";
		
						memcpy(out, elm->databuf, 4);
#ifdef HAVE_COEF_FF62535000873EBE
						if(!strcmp(elm->coef, "1") || !strcmp(elm->coef, ""))
						{
							data_Multiplicative(typ, elm, "1.00", out);
						}
						else
						{
							data_Multiplicative(typ, elm, elm->coef, out);
						}
#else
						data_Multiplicative(typ, elm, "1.00", out);
#endif
				
#ifdef HAVE_QCA9531
						sendbuf[sendlen++]=out[3];
						sendbuf[sendlen++]=out[2];
						sendbuf[sendlen++]=out[1];
						sendbuf[sendlen++]=out[0];
#else
						memcpy(sendbuf+sendlen, out, 4);sendlen+=4;
#endif
					}
				}
				else if(elm->datatype == MSG_FLOAT) {
					DLOG(LOG_LEVEL_NORMAL,"xxx");
					unsigned char out[8]="";
					if(elm->data_type==DATA_UINT32||elm->data_type==DATA_INT32) {
						unsigned int dataval = 0;
						memcpy(&dataval, &elm->databuf[0], 4);
						dataval= htonl(dataval);
						char value[32]="";
						if(elm->data_type==DATA_UINT32) {
							sprintf(value, "%lu.0", dataval);
						}
						else {
							sprintf(value, "%d.0", dataval);
						}
						float flt = atof(value);
						unsigned char tmp[4]="";
						memcpy(tmp, &flt, 4);
						out[0] = tmp[3];
						out[1] = tmp[2];
						out[2] = tmp[1];
						out[3] = tmp[0];
						
					}
					else if(elm->data_type==DATA_UINT16||elm->data_type==DATA_INT16) {
						unsigned short dataval = 0;
						dataval = elm->databuf[0];
						dataval = dataval*256+elm->databuf[1];
						
						SMTGW_LOG(LOG_LEVEL_DEBUG, "[%s](%d)uint16 %d", __func__, __LINE__, dataval);
						char value[32]="";
						if(elm->data_type==DATA_UINT16) {
							sprintf(value, "%lu.0", dataval);
						}
						else {
							sprintf(value, "%d.0", dataval);
						}
						float flt = atof(value);
						unsigned char tmp[4]="";
						SMTGW_LOG(LOG_LEVEL_DEBUG, "[%s](%d)float %f", __func__, __LINE__, flt);
						memcpy(tmp, &flt, 4);
						out[0] = tmp[0];
						out[1] = tmp[1];
						out[2] = tmp[2];
						out[3] = tmp[3];
					}
					else {
						out[0]=elm->databuf[3];
						out[1]=elm->databuf[2];
						out[2]=elm->databuf[1];
						out[3]=elm->databuf[0];
					}
					memcpy(sendbuf+sendlen, out, 4);sendlen+=4;
					
				}
				DLOG(LOG_LEVEL_NORMAL,"xxx");
				p104_numcmp(elm, typ, sendbuf, bufidx);
				
				sendbuf[sendlen++] = elm->iv?0x80:0x00;
				count++;
				break;
			}
	}

	*cnt  += count;
	return sendlen;
}

int p104_msg_pack(cliskfds_t *obj, unsigned char typ, unsigned char cot, unsigned char reporttype)
{
	node_t *elm;
	struct list_head *list;
	struct list_head *q;

	unsigned char sendbuf[512]="";
	int sendlen = 0;

	DLOG(LOG_LEVEL_DEBUG,"xxx");
	if(obj->skfd <0) return 0;

	int fragment_size = atoi(nvram_default_get("flgmtsz", "210"));

	int idxtmp = 0;

	int synidx, count=0;
	unsigned short snd_sn = obj->send_sn*2;
	unsigned short rev_sn = obj->recv_sn*2;

	sendbuf[sendlen++] = 0x68;
	sendbuf[sendlen++] = 0x00;//asdu length
#ifdef HAVE_QCA9531
	snd_sn = switch_word_data(snd_sn);
	rev_sn = switch_word_data(rev_sn);
#endif
	memcpy(&sendbuf[sendlen], &snd_sn,2);synidx = sendlen;sendlen+=2;
	memcpy(&sendbuf[sendlen], &rev_sn,2);sendlen+=2;
	
	sendbuf[sendlen++] = typ;
	sendbuf[sendlen++] = 0x00;//vsq
	sendbuf[sendlen] = cot;//cot

	int reasonlen = p104_get_reason_len(obj);
	sendlen+=reasonlen;
	int comaddrlen = p104_set_common_addr(obj, &sendbuf[sendlen]);
	sendlen+=comaddrlen;
	idxtmp = sendlen;
	unsigned char infolen = obj->info_length;

	ct_t *c = get_mult_center(obj->ctidx);
	if(!c) return 0;
	ct_104_t *p = &c->pa.p_104_s;

	double_point_t dbp;
	memset(&dbp, 0, sizeof(dbp));
	
	list_for_each_safe(list, q, &p->node_list) {
		elm = list_entry(list, node_t, data_node);
		if(elm->datatype!=reporttype) continue;

		int elm_len =  p104_elm_pack(obj, elm, typ, sendbuf+sendlen, &count, &dbp);
		DLOG(LOG_LEVEL_DEBUG,"elm_len:%d", elm_len);
		if(!elm_len) continue;
		sendlen+=elm_len;
		sendbuf[7] = count;
		sendlen+=p104_add_timestamp(typ, sendbuf, sendlen);
		if((sendlen>=fragment_size)||(count>=29)) {
			count = 0;
			
			sendbuf[1] = sendlen -2;
			snd_sn = obj->send_sn*2;
#ifdef HAVE_QCA9531
			snd_sn = switch_word_data(snd_sn);
#endif
			memcpy(sendbuf+synidx, &snd_sn, 2);
			SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG,sendlen, sendbuf);
			obj->SendData(&obj->skfd, sendbuf, sendlen);
			obj->send_sn++;
			sendlen =idxtmp;
			usleep(500000);
			SMTGW_LOG(LOG_LEVEL_NORMAL,"syn:%d", obj->send_sn);
		}
		
	}
	snd_sn = obj->send_sn*2;
	if(count==0) {
		return;
	}else {
		obj->send_sn++;
	}
	sendbuf[1] = sendlen -2;
#ifdef HAVE_QCA9531
	snd_sn = switch_word_data(snd_sn);
#endif
	memcpy(sendbuf+synidx, &snd_sn, 2);
	return obj->SendData(&obj->skfd, sendbuf, sendlen);
	
}


int p104_mutation_msg_pack(cliskfds_t *obj, unsigned char typ, node_t *elm)
{
	unsigned char sendbuf[512]="";
	int sendlen = 0;

	if(obj->skfd <0) return 0;

	int fragment_size = atoi(nvram_default_get("flgmtsz", "210"));

	int idxtmp = 0;

	int synidx, count=0;
	unsigned short snd_sn = obj->send_sn*2;
	unsigned short rev_sn = obj->recv_sn*2;

	sendbuf[sendlen++] = 0x68;
	sendbuf[sendlen++] = 0x00;//asdu length
#ifdef HAVE_QCA9531
	snd_sn = switch_word_data(snd_sn);
	rev_sn = switch_word_data(rev_sn);
#endif
	memcpy(&sendbuf[sendlen], &snd_sn,2);synidx = sendlen;sendlen+=2;
	memcpy(&sendbuf[sendlen], &rev_sn,2);sendlen+=2;
	
	sendbuf[sendlen++] = typ;
	sendbuf[sendlen++] = 0x00;//vsq
	sendbuf[sendlen] = 0x03;
	
	int reasonlen = p104_get_reason_len(obj);
	sendlen+=reasonlen;
	int comaddrlen = p104_set_common_addr(obj, &sendbuf[sendlen]);
	sendlen+=comaddrlen;
	
	idxtmp = sendlen;
	sendlen+=p104_elm_pack(obj, elm, typ, sendbuf+sendlen, &count, NULL);
	sendbuf[7] = count;
	sendlen+=p104_add_timestamp(typ, sendbuf, sendlen);
	if((sendlen>=fragment_size)||(count>=29)) {
		count = 0;
		sendbuf[1] = sendlen -2;
		snd_sn = obj->send_sn*2;
		memcpy(sendbuf+synidx, &snd_sn, 2);
		SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG,sendlen, sendbuf);
		obj->SendData(&obj->skfd, sendbuf, sendlen);
		obj->send_sn++;
		sendlen =idxtmp;
		usleep(500000);
		SMTGW_LOG(LOG_LEVEL_NORMAL,"syn:%d", obj->send_sn);
	}
	
	snd_sn = obj->send_sn*2;
	if(count==0) {
		return;
	}else {
		obj->send_sn++;
	}

	sendbuf[1] = sendlen -2;
#ifdef HAVE_QCA9531
	snd_sn = switch_word_data(snd_sn);
#endif
	memcpy(sendbuf+synidx, &snd_sn, 2);
	
	return obj->SendData(&obj->skfd, sendbuf, sendlen);
	
}
#endif

int p104_history_report(ct_t * ct, cliskfds_t *obj, unsigned char typ)
{
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;
	
	struct list_head *list;
	struct list_head *q;
	history_node_t *h;
	int ret = 0;

	unsigned char sendbuf[512]="";
	int sendlen = 0;

	if(obj->skfd <0) return 0;

	int fragment_size = atoi(nvram_default_get("flgmtsz", "210"));

	int idxtmp = 0;

	int synidx, count=0;
	unsigned short snd_sn = obj->send_sn*2;
	unsigned short rev_sn = obj->recv_sn*2;

	sendbuf[sendlen++] = 0x68;
	sendbuf[sendlen++] = 0x00;//asdu length
#ifdef HAVE_QCA9531
	snd_sn = switch_word_data(snd_sn);
	rev_sn = switch_word_data(rev_sn);
#endif
	memcpy(&sendbuf[sendlen], &snd_sn,2);synidx = sendlen;sendlen+=2;
	memcpy(&sendbuf[sendlen], &rev_sn,2);sendlen+=2;
	
	sendbuf[sendlen++] = typ;
	sendbuf[sendlen++] = 0x00;//vsq
	sendbuf[sendlen] = 0x03;//cot

	int reasonlen = p104_get_reason_len(obj);sendlen+=reasonlen;
	int comaddrlen = p104_set_common_addr(obj, &sendbuf[sendlen]);sendlen+=comaddrlen;
	idxtmp = sendlen;
	unsigned char infolen = obj->info_length;

	ct_t *c = get_mult_center(obj->ctidx);
	if(!c) return 0;
	ct_104_t *p = &c->pa.p_104_s;

	list_for_each_safe(p_list, p_q, &plc_list) {
		p_elm = list_entry(p_list, plc_t, chn_node);
		
		if(p_elm->bindcenter==ct->idx+1||p_elm->bindcenter==0) {
			list_for_each_safe(list, q, &p_elm->history_node_list[ct->idx]) {
				h = list_entry(list, history_node_t, node);
				iec_history_node_t *iec = (iec_history_node_t *)h->ptr;
				if(!iec) continue;
				if(iec->datalen==0) {
					SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)skip apdulen 0", __func__, __LINE__);
				}
				
				int r = p101_history_node_pack(infolen, iec, sendbuf+sendlen, typ);
				if(r>0) {
					sendlen+=r;
					count++;
				
				}
				
				if((sendlen>=fragment_size)||(count>=29)) {
					
					sendbuf[7] = count;
					sendbuf[1] = sendlen -2;
					snd_sn = obj->send_sn*2;
#ifdef HAVE_QCA9531
					snd_sn = switch_word_data(snd_sn);
#endif
					memcpy(sendbuf+synidx, &snd_sn, 2);
					SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG,sendlen, sendbuf);
					obj->SendData(&obj->skfd, sendbuf, sendlen);

					obj->send_sn++;

					sendlen =idxtmp;
					count = 0;
					usleep(500000);
					SMTGW_LOG(LOG_LEVEL_NORMAL,"syn:%d", obj->send_sn);
				}

		 	}
		}
	}
	snd_sn = obj->send_sn*2;
	if(count==0) {
		return;
	}else {
		obj->send_sn++;
	}

	sendbuf[7] = count;
	sendbuf[1] = sendlen -2;
#ifdef HAVE_QCA9531
	snd_sn = switch_word_data(snd_sn);
#endif
	memcpy(sendbuf+synidx, &snd_sn, 2);
	
	obj->SendData(&obj->skfd, sendbuf, sendlen);
	
	return sendlen;
}

void p104_time_syn_hander()
{	
#ifdef HAVE_FG100_FF78500000043BF6
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	FF78500000043BF6_Reset_Time();
	smtgw_set_time();
#endif
}

#if 0
void p104_data_report_hander(cliskfds_t *obj, unsigned char reason)
{
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	usleep(30000);
#ifdef HAVE_FF79200000017A15
        if(nvram_match("time_stamp_en","1")){
        //      APP_TRACE("[%s] [%s] [%d] 11111111111111111",__FILE__,__func__,__LINE__);
                p104_msg_pack(obj, 30, reason, MSG_YX);
                usleep(30000);
                p104_msg_pack(obj, 31, reason, MSG_DOUBLE_YX);
        }else{
        //      APP_TRACE("[%s] [%s] [%d] 22222222222222222",__FILE__,__func__,__LINE__);
                p104_msg_pack(obj, 0x01, reason, MSG_YX);
                usleep(30000);
                p104_msg_pack(obj, 0x03, reason, MSG_DOUBLE_YX);
        }
#else
	p104_msg_pack(obj, 0x01, reason, MSG_YX);
	usleep(30000);
	p104_msg_pack(obj, 0x03, reason, MSG_DOUBLE_YX);
#endif
	usleep(30000);
	p104_msg_pack(obj, 0x0d, reason, MSG_YC);

	usleep(30000);
	p104_msg_pack(obj, 0x0d, reason, MSG_FLOAT);
	usleep(30000);
#ifdef HAVE_EDGE_CALC
	p104_pack_edge(obj, 13, 0x14, MSG_FLOAT);
#endif
#ifdef HAVE_FG100_FF2120210617X1RW
	FF2120210617X1RW_p104_msg_pack(obj, 0x03, reason, MSG_DOUBLE_YX);
#endif
	usleep(30000);
}
#endif

void p104_history_report_hander(cliskfds_t *obj)
{
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	
	ct_t *c = get_mult_center(obj->ctidx);
	usleep(30000);
	p104_history_report(c, obj, 30);
	usleep(30000);
	p104_history_report(c, obj, 31);
	usleep(30000);
	p104_history_report(c, obj, 34);
	usleep(30000);
	p104_history_report(c, obj, 36);
	usleep(30000);
	history_data_clear(c);
}


static int p104_cli_connect_check(int svridx, char *ip, unsigned short port, int *clisockfd)
{
	
	SMTGW_LOG(LOG_LEVEL_NORMAL,"p104_cli_connect_check");
	if(*clisockfd<0) {
		common_set_svr_conn_stat(svridx,0);
		*clisockfd = connect_server(ip,  port);
		if(*clisockfd>0) {
			common_set_svr_conn_stat(svridx,1);
			return 1;
		}
	}
	return 0;
		
}

int p104_remote_control_set_do(cliskfds_t *obj, unsigned char typ, unsigned char *buf, int len)
{
	unsigned char sndbuf[256]="";
	int idx = 0;
	sndbuf[idx] = 0x68;idx++;
	sndbuf[idx] = 0x0e;idx++;

	obj->recv_sn++;
	unsigned short snd_sn = obj->send_sn*2;
	unsigned short rev_sn = obj->recv_sn*2;
#ifdef HAVE_QCA9531
	snd_sn = switch_word_data(snd_sn);
	rev_sn = switch_word_data(rev_sn);
#endif
	memcpy(&sndbuf[idx], &snd_sn,2);idx+=2;
	memcpy(&sndbuf[idx], &rev_sn,2);idx+=2;
	sndbuf[idx] = typ;idx++;
	
	sndbuf[idx] = 0x01;idx++;//vsq

	int write_ready = 0;
	int cot_idx = idx;
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	
 	if((typ == 0x2d)||(typ == 0x2e)||(typ == 0x3a)||(typ == 0x3b)||(typ == 0x3f)) {
#ifdef HAVE_IEC1012104
		if(iec1012104_check()) {
			iec1012104_set_write_msg(typ, buf);
			SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
			return 0;
		}
#endif
		if (buf[8]==0x06) {
			if(buf[15]==0x80) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"select off...");
				
				sndbuf[idx] = 0x07;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				obj->direxe = 1;
				//p104_add_direxe_timer(obj);
			}else if(buf[15]==0x00) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"execute off...");
				sndbuf[idx] = 0x0a;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				if(!nvram_match("telecontrol", "1")) {
					SMTGW_LOG(LOG_LEVEL_NORMAL,"direct execute off...");
					write_ready = 1;
				} else {
					if(obj->direxe) {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"select execute off...");
					       write_ready = 1;
						obj->direxe = 0;
					} else {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"pls select first");
					}
				}
			}
			else if(buf[15]==0x05) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)exe off...", __func__, __LINE__);
				
				sndbuf[idx] = 0x07;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				obj->direxe = 1;
				
			}else if(buf[15]==0x06) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)exe on...", __func__, __LINE__);
				
				sndbuf[idx] = 0x07;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				obj->direxe = 1;
				
			}
			else if(buf[15]==0x85) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)select off...", __func__, __LINE__);
				
				sndbuf[idx] = 0x07;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				obj->direxe = 1;
				//p104_add_direxe_timer(obj);
			}else if(buf[15]==0x86) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)select on...", __func__, __LINE__);
				
				sndbuf[idx] = 0x07;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				obj->direxe = 1;
				//p104_add_direxe_timer(obj);
			}
			if(buf[15]==0x81) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"select on...");
				sndbuf[idx] = 0x07;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				obj->direxe = 1;
			}else if(buf[15]==0x01) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"execute on...");
				sndbuf[idx] = 0x0a;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;

				if(!nvram_match("telecontrol", "1")) {
					if(typ == 0x2e) {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"direct execute open,set 1,0 or 0");
						write_ready = 1;
						
					} else {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"direct execute on...");
						write_ready = 1;
					}
				} else {
					if(obj->direxe) {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"select execute on...");
						write_ready = 1;
						obj->direxe = 0;
					}else {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"pls select first");
					}
				}
			}
			else if(buf[15]==0x10) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"execute off...");
				sndbuf[idx] = 0x0a;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				if(!nvram_match("telecontrol", "1")) {
					SMTGW_LOG(LOG_LEVEL_NORMAL,"direct execute off...");
					write_ready = 1;
				} else {
					if(obj->direxe) {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"select execute off...");
					       write_ready = 1;
						obj->direxe = 0;

					} else {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"pls select first");
					}
				}
			}

			if(buf[15]==0x82) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"select on...");
				sndbuf[idx] = 0x07;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				obj->direxe = 1;
				
			}else if(buf[15]==0x02) {
				
				sndbuf[idx] = 0x0a;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				if(!nvram_match("telecontrol", "1")) {
					SMTGW_LOG(LOG_LEVEL_NORMAL,"direct execute off...");
					nvram_set("mdbs_write","1");
					if((typ==0x2e)||(typ == 0x3b)){
						nvram_set("mdbs_val", "1");
						SMTGW_LOG(LOG_LEVEL_NORMAL,"direct execute close,set 0,1 or 1");

					}
					else {
						write_ready = 1;

					}
				}else {
					if(obj->direxe) {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"select execute off...");
						write_ready = 1;
						obj->direxe = 0;
						
					}else {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"pls select first");
					}
				}
			}
			else if(buf[15]==0xd2) {
				
				sndbuf[idx] = 0x0a;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
				if(!nvram_match("telecontrol", "1")) {
					SMTGW_LOG(LOG_LEVEL_DEBUG,"direct execute off...");
					
					if((typ==0x2e)||(typ == 0x3b)){
						
						SMTGW_LOG(LOG_LEVEL_NORMAL,"direct execute off,set 1");
					}
					
					write_ready = 1;
				}else {
					if(obj->direxe) {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"select execute off...");					
						write_ready = 1;
						obj->direxe = 0;
					}else {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"pls select first");
					}
				}
			}
			else if(buf[15]==0xd1) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"execute on...");
				sndbuf[idx] = 0x0a;
				int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;

				if(!nvram_match("telecontrol", "1")) {
					if((typ==0x2e)||(typ == 0x3b)) {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"direct execute on...");
						SMTGW_LOG(LOG_LEVEL_NORMAL,"direct execute off,set 0");
					} else {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"direct execute on...");
						write_ready = 1;
					}
				} else {
					if(obj->direxe) {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"select execute on...");
						write_ready = 1;
						obj->direxe = 0;
					}else {
						SMTGW_LOG(LOG_LEVEL_NORMAL,"pls select first");
					}
				}
			}
		}
		else if(buf[8]==0x08) {
			SMTGW_LOG(LOG_LEVEL_NORMAL,"cancel...");
			obj->direxe = 0;
			sndbuf[idx] = 0x09;//idx++;//
			int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;
		}
 	}

	sndbuf[idx] = buf[10];idx++;//addr
	sndbuf[idx] = buf[11];idx++;//addr

	int addr;
	char addr_s[4]="";
	addr_s[0]=sndbuf[idx] = buf[12];idx++;//addr
	addr_s[1]=sndbuf[idx] = buf[13];idx++;//addr
	addr_s[2]=sndbuf[idx] = buf[14];idx++;//addr
	memcpy(&addr, addr_s, 4);
#ifdef HAVE_QCA9531
	addr = buf[14]*65536;
	addr += buf[13]*256;
	addr += buf[12];
#endif
	char val[10]="";
	if((buf[15]&0x01)==0x01) {
		strcpy(val,"1");
	}else if((buf[15]&0x02)==0x02){
		strcpy(val,"0");
	}

	if((typ==0x2e)||(typ == 0x3b)) {
		//double point
		if((buf[15]&0x0f)==0x01) {
			strcpy(val,"0");
		}else if((buf[15]&0x0f)==0x02){
			strcpy(val,"1");
		}
		 DLOG(LOG_LEVEL_NORMAL,"set val:%s", val);
	}
	
	char name[32]="";
    #ifdef HAVE_FF2520200418F3V2
    if(24593 == addr){
        int i;
        for(i=0;i<5;i++) {
            smtgw_rs485_send(fds[i].rs485fd, reset_datapack_send, 13);
        }
        SMTGW_LOG(LOG_LEVEL_NORMAL,"add 24593 execute ...");
        return 0;
    } else if(24583 == addr ){
        int i;
        for(i=0;i<5;i++) {
            smtgw_rs485_send(fds[i].rs485fd, reset_datapack_send, 13);
        }
        SMTGW_LOG(LOG_LEVEL_NORMAL,"add 24583 execute ...");
        return 0;
    }
    #endif
	if(p101_find_dataid(addr, name)) {
		SMTGW_LOG(LOG_LEVEL_DEBUG,"dataid:%s match", name);
		
		int f = 0;
#ifndef HAVE_SMTGW_V26
		f = common_do_set(name, val);
#endif
		if(!f) {
			if(!writelist_insert(name, val)) {
				SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d) set data fail", __func__, __LINE__);
			}else {
				SMTGW_LOG(LOG_LEVEL_DEBUG,"yk set:%s", val);
				nvram_set("batch_setup", "1");
			}
		}
	}

	sndbuf[idx] = buf[15];idx++;
	
	idx+=p104_add_timestamp(typ, sndbuf, idx);
	sndbuf[1] = idx -2;
	obj->send_sn++;
	sndbuf[cot_idx] = 0x07;
#if 1
	obj->SendData(&obj->skfd, sndbuf, idx);


	if(!(buf[15]&0x80)) {
		usleep(200000);

		sndbuf[cot_idx] = 0x0a;
		snd_sn = obj->send_sn*2;
		rev_sn = obj->recv_sn*2;
#ifdef HAVE_QCA9531
		snd_sn = switch_word_data(snd_sn);
		rev_sn = switch_word_data(rev_sn);
#endif
		memcpy(&sndbuf[2], &snd_sn,2);
		memcpy(&sndbuf[4], &rev_sn,2);
		obj->send_sn++;
#endif
		DLOG(LOG_LEVEL_DEBUG,"execute ACK");
		return obj->SendData(&obj->skfd, sndbuf, idx);
	}
	
}


int p104_remote_control_set_ao(cliskfds_t *obj, unsigned char typ, unsigned char *buf, int len)
{
	unsigned char sndbuf[256]="";
	unsigned char yc_data[10] = "";
	int idx = 0;
	sndbuf[idx] = 0x68;idx++;
	sndbuf[idx] = 0x12;idx++;

	obj->recv_sn++;
	unsigned short snd_sn = obj->send_sn*2;obj->send_sn++;
	unsigned short rev_sn = obj->recv_sn*2;
#ifdef HAVE_QCA9531
	snd_sn = switch_word_data(snd_sn);
	rev_sn = switch_word_data(rev_sn);
#endif
	memcpy(&sndbuf[idx], &snd_sn,2);idx+=2;
	memcpy(&sndbuf[idx], &rev_sn,2);idx+=2;
	
	sndbuf[idx] = buf[6];idx++;//typ
	sndbuf[idx] = 0x01;idx++;//vsq

	sndbuf[idx] = 0x07;//idx++;//
	

	int reasonlen = p104_get_reason_len(obj);idx+=reasonlen;

	sndbuf[idx] = buf[10];idx++;//addr
	sndbuf[idx] = buf[11];idx++;//addr

	memcpy(&sndbuf[idx], &buf[12], 3);idx+=3;//info addr

	int addr;
	char addr_s[4]="";
	addr_s[0]=sndbuf[idx] = buf[12];//addr
	addr_s[1]=sndbuf[idx] = buf[13];//addr
	addr_s[2]=sndbuf[idx] = buf[14];//addr

	
	memcpy(&addr, addr_s, 4);
#ifdef HAVE_QCA9531
	addr = buf[14]*65536;
	addr += buf[13]*256;
	addr += buf[12];
#endif
	char name[32]="";
	unsigned char val[32]="";

	if((buf[6]==0x30)||(buf[6]==0x31)||(buf[6]==0x3e)||(buf[6]==0x3d)) {
		memcpy(&sndbuf[idx], &buf[15], 2);idx+=2;
		//memcpy(yc_data, &buf[15], 2);
		yc_data[0] = buf[16];
		yc_data[1] = buf[15];
		unsigned short yc;
		memcpy(&yc, yc_data, 2);
		yc = htons(yc);
		SMTGW_LOG(LOG_LEVEL_DEBUG,"get yc data:%d", yc);
		sprintf(val,"%d", yc);
		
	}
	else if((buf[6]==0x32)||(buf[6] == 0x3f)) {
		memcpy(&sndbuf[idx], &buf[15], 4);idx+=4;
		//memcpy(yc_data, &buf[15], 4);
		yc_data[0] = buf[18];
		yc_data[1] = buf[17];
		yc_data[2] = buf[16];
		yc_data[3] = buf[15];
		unsigned int yc;
		memcpy(&yc, yc_data, 4);
		yc = htonl(yc);
		float *f = &yc;
		SMTGW_LOG(LOG_LEVEL_DEBUG,"get flt data:%f", *f);
		sprintf(val,"%f", *f);
		
		SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG,4, yc_data);
	}
	
	if(p101_find_dataid(addr, name)) {
		SMTGW_LOG(LOG_LEVEL_NORMAL,"dataid:%s match", name);
		if(!writelist_insert(name, val)) {
			SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)mqtt set data fail", __func__, __LINE__);
		}else {
			SMTGW_LOG(LOG_LEVEL_DEBUG,"yc set:%s", val);
			nvram_set("batch_setup", "1");
		}
	}

	sndbuf[idx] = 0x00;idx++;
	
	idx+=p104_add_timestamp(typ, sndbuf, idx);
	
	sndbuf[1] = idx -2;
	SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG,idx, sndbuf);
	obj->SendData(&obj->skfd, sndbuf, idx);
	
}

void p104_data_set_hander(cliskfds_t *obj, unsigned char type)
{
	unsigned char *buf = obj->databuf;
	int len = obj->datalen;
	
	if(type==0x2e||type==0x2d) {
		p104_remote_control_set_do(obj, type, buf, len);
	}
	else {
		p104_remote_control_set_ao(obj, type, buf, len);
	}
}


void iec104_slave_init(ct_t *c)
{
	
	ct_104_t *p = &c->pa.p_104_s;
	INIT_LIST_HEAD(&p->node_list);
	p->s104.ctx= iec_ctx_new(c->idx);
	
	init_cliskfds(c);
	
#ifdef HAVE_FF77300000086E5A_RELAY
	FF77300000086E5A_104_data_node_init(c);
#else
	data_node_init(c);
#endif

#ifdef HAVE_FG100_FF2120210617X1RW
	FF2120210617X1RW_double_point_init(c);
#endif
	DLOG(LOG_LEVEL_DEBUG,"xxx");
	
}

void iec104_slave_proc_v25(ct_t *c)
{
	ct_104_t *p = &c->pa.p_104_s;
	int listener = -1;
	int cliskfd = -1;
	int iec_mode = p->wkmode;
	int port=5001;
	char svrip[48]="";
	strcpy(svrip, c->ip);
	port = c->port;

	struct timeval tv, timeo;

	fd_set master;
	fd_set read_fds;

	FD_ZERO(&master);
	FD_ZERO(&read_fds);

	int fdmax = -1;
	int i = 0, j=0;
	DLOG(LOG_LEVEL_DEBUG,"xxx");

	s104_loop_t *s = &p->s104;

 	if(iec_mode == SERVER) {
		listener = smtgw_server_listen(p->listen_port, P104_MAXCLI);
	}else {
		cliskfds_t *obj = p104_get_obj(s, 0);
		obj->skfd = connect_server(svrip,  port);
		if(cliskfd>0) {
			common_set_svr_conn_stat(c->idx+1, 1);
		}
		
	}

	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	
	s->idx = c->idx;
	s->trnsmode = iec_mode;
	s->rpt_disable = 0;
	if(iec_mode==SERVER) {
		s->fd = listener;
	}
	else if(iec_mode==CLIENT) {
		strcpy(s->ip, c->ip);
		s->port = c->port;
		s->fd = -1;
	}
#ifdef HAVE_FF7220210819X5ML
	void FF7220210819X5ML_p104_data_report_hander(cliskfds_t *obj, unsigned char reason);
	s->s104_data_report = FF7220210819X5ML_p104_data_report_hander;
#elif HAVE_FF77300000086E5A_RELAY
	//void FF77300000086E5A_data_report_hander(cliskfds_t *obj, unsigned char reason);
	s->s104_data_report = NULL;
#else
	//s->s104_data_report = p104_data_report_hander;
	s->s104_data_report = NULL;
#endif
	s->s104_history_report=p104_history_report_hander;
#ifdef HAVE_FF77300000086E5A_RELAY
	extern int FF77300000086E5A_iec_pack_node(pack_node_t *n, unsigned char *buf);
	extern void FF77300000086E5A_104_data_set_hander(cliskfds_t *obj, unsigned char type);
	s->s104_data_set = FF77300000086E5A_104_data_set_hander;
	//s->iec_pack_node= FF77300000086E5A_iec_pack_node;
	s->iec_pack_node= NULL;
	
#else
	s->s104_data_set = p104_data_set_hander;
#endif
	s->s104_connect_check=p104_cli_connect_check;
	s->s104_di_change_check=p101_di_check_status;
	s->s104_time_sync = p104_time_syn_hander;
	s->liblog = liblog_callback;
	s->data_dump = libdata_dump_callback;
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);

	s->soe_disable = 1;

	p104_slave_loop(s);

}


void *iec104_slave_hander(void *arg)
{
	ct_t *ct  = (ct_t *)arg;
	int chn = ct->idx+1;
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s]chn%d enable", __func__, chn);
	while (1) {
		iec104_slave_proc_v25(ct);
		sleep(3);
	}
}

