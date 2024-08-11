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
#include "libs101.h"
#include "libs104.h"
#include "log.h"
#include "history.h"

#ifdef HAVE_IEC101_FF625110001890E0
typedef struct last_node_s {
	int num;
	unsigned char dataid[10000][128];
	int val[10000];
}
last_node_t;
last_node_t last_data;
#endif

extern struct list_head plc_list;
int p101_mutation_msg_pack(iec101_t *obj, unsigned char typ, node_t *elm);

static int SendData_callback(void *portObj, void *pData, int len)
{
	int ret = 0;
	if(portObj!=NULL) {
		int *fd_prt = (int *)portObj;
		int fd = *fd_prt;
		if(fd>0) {
			ret = write(fd, pData, len);
			SMTGW_LOG(LOG_LEVEL_NORMAL,"TX==>");
			SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_NORMAL, len, pData);
		}
	}
	return ret;
}

static int RecvData_callback(void *portObj, void *pData, int len)
{
	int ret = 0;
	
	int *fd_prt = (int *)portObj;
	int fd = *fd_prt;
	if(fd>0) {
		ret = read(fd, pData, len);
	}
	
	return ret;
}

void p101_infaddr_switch(unsigned char *infoaddr, int len, unsigned char *out)
{
	SMTGW_APP_DUMP_BUFFER(4, infoaddr);
	if(len==2) {
		out[0]=infoaddr[3];
		out[1]=infoaddr[2];
	}else if(len==3){
		out[0]=infoaddr[3];
		out[1]=infoaddr[2];
		out[2]=infoaddr[1];
	}
	
}

static int RecvTcpData_callback(void *portObj, void *pData, int len)
{
	int ret = 0;
	
	int *fd_prt = (int *)portObj;
	int fd = *fd_prt;
	if(fd>0) {
		ret = recv(fd, pData, len, 0);
	}
	
	return ret;
}

static int p101_cli_connect_check(int svridx, char *ip, unsigned short port, int *clisockfd)
{
	
	SMTGW_LOG(LOG_LEVEL_NORMAL,"p101_cli_connect_check");
	if(*clisockfd<0) {
		common_set_svr_conn_stat(svridx,0);
		*clisockfd = connect_server(ip,  port);
		if(*clisockfd>0) {
			common_set_svr_conn_stat(svridx,1);
			return 1;
		}
	}
	else
	{
		common_set_svr_conn_stat(svridx,1);
	}
	return 0;
		
}

int p101_online_check( ct_t *c)
{
	ct_101_t *p = &c->pa.p_101_s;
	s101_loop_t *s = &p->s101;
	
	int i = 0;
	int online = 0;
	for(i=0;i<S101_MAXCLI;i++) {
		iec101_t *obj = p101_get_obj(s,0);
		if(obj->fd>0) {
			online = 1;
		}
	}
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)online:%d\n", __func__, __LINE__, online);
	return online;
}

int p101_get_timestamp(unsigned char *buf)
{
	int idx = 0;
	st_time_t get_local;

	get_local_time(&get_local);
	buf[idx++] = get_local.millisec_l;
	buf[idx++] = get_local.millisec_h;
	buf[idx++] = get_local.min;
	buf[idx++] = get_local.hour;
	int day = get_local.date;
	day += get_local.tm_wday*32;
	buf[idx++] = day;
	buf[idx++] =get_local.month;
	buf[idx++] =get_local.year-2000;
	return 7;
}

int p101_history_store(plc_t *plcchn, ct_t *ct, plc_data_node_t *p_elm, node_t *elm)
{
	
	if(!p101_online_check(ct)&&p_elm->change_report) {
		SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)101 Master Offline  store\n", __func__, __LINE__);
		iec_history_node_t h;
		unsigned char timebuf[8]="";
		p101_get_timestamp(timebuf);
		
		history_101_data_pack(ct, &h, elm, timebuf);
		if(h.datalen>0)
			history_data_insert(plcchn, ct, (void * )&h);
     }
}

#ifdef HAVE_COEF_FF62535000873EBE
static void add_data_node(ct_t *c, unsigned char *dataid, unsigned char datatype, unsigned int infoaddr, unsigned char *coef)
#else
static node_t *add_data_node(ct_t *c,unsigned char *dataid, unsigned char datatype, unsigned int infoaddr, int count)
#endif
{

	node_t *elm;

	elm = (node_t *)malloc(sizeof(node_t));
	memset(elm, 0, sizeof(node_t));
	elm->iv = 1;
	elm->nodeidx= count;
	strcpy(elm->dataid, dataid);
	elm->datatype = datatype;
	elm->infoaddr = infoaddr;
#ifdef HAVE_COEF_FF62535000873EBE
	strcpy(elm->coef, coef);
#endif
	ct_101_t *p = &c->pa.p_101_s;

	elm->numcmp=NULL;
	plc_data_node_t * dn = plc_mgmt_get_elm_2(dataid);
	numcmp_t *np = get_numcmp(dn);
	if(dn&&np) {
		elm->numcmp = np;
	}
	
	list_add_tail(&elm->data_node, &p->node_list);
#ifdef	HAVE_IEC101_FF625110001890E0
	nvram_set("list_ok", "1");
#endif
	return elm;
}

void p101_pack_di_change_report(ct_t *c, node_t *elm)
{
	ct_101_t *p = &c->pa.p_101_s;
	s101_loop_t *s = &p->s101;
	
	int j = 0;
	if(c->proto==TRNS_PROTO_IEC104) {
		for(j=0;j<MAXCLI;j++) {
			cliskfds_t *obj = p101_get_obj(s,j);
			if(obj->skfd>0) {
				//p104_mutation_msg_pack(obj, 0x01, elm);
			}
		}
	}
	else if(c->proto==TRNS_PROTO_IEC101) {
		for(j=0;j<S101_MAXCLI;j++) {
			iec101_t *obj = p101_get_obj(s,j);
			if(obj->fd>0)
				p101_mutation_msg_pack(obj, 0x01, elm);
		}
	}
}

void p101_di_check_status(int ctidx)
{	
	node_t *elm;
	struct list_head *list;
	struct list_head *q;

	struct list_head *node_list;
	ct_t *c = get_mult_center(ctidx);
	if(!nvram_match("chn_en6","1")) return;
	if(c->state!=1) return;

	if(c->proto==TRNS_PROTO_IEC104) {
		ct_104_t *p = &c->pa.p_104_s;
		node_list = &p->node_list;
	}
	else if(c->proto==TRNS_PROTO_IEC101) {
		ct_101_t *p = &c->pa.p_101_s;
		node_list = &p->node_list;
	}
	else {
		return;
	}
	
	list_for_each_safe(list, q, node_list) {
		elm = list_entry(list, node_t, data_node);
		if(!strcmp(elm->dataid, nvram_safe_get("io_in1_id"))) {
			if((c->iov1>=0x80)&&(nvram_match("io_in1", "1"))) {
				elm->databuf[0]=c->iov1-0x80;
				elm->datalen = 1;
				SMTGW_LOG(LOG_LEVEL_NORMAL,"iov1 val=%d#####", elm->databuf[0]);
				p101_pack_di_change_report(c, elm);
				c->iov1 = 0x00;
				elm->iv = 0;
			}
			
		}

		if(!strcmp(elm->dataid, nvram_safe_get("io_in2_id"))) {
			if((c->iov2>=0x80)&&(nvram_match("io_in2", "1"))) {
				elm->databuf[0]=c->iov2-0x80;
				elm->datalen = 1;
				SMTGW_LOG(LOG_LEVEL_NORMAL,"iov2 val=%d#####", elm->databuf[0]);
				p101_pack_di_change_report(c, elm);
				c->iov2=0x00;
				elm->iv = 0;
			}
			
		}
		
	}


}

#if 1

node_t *p101_find_node_elm(ct_t *c, char *dataname)
{
	node_t *elm;
	struct list_head *list;
	struct list_head *q;

	ct_101_t *p = &c->pa.p_101_s;

	list_for_each_safe(list, q, &p->node_list) {
		elm = list_entry(list, node_t, data_node);
		if(!strcmp(elm->dataid, dataname)) {
			return elm;
		}
	}

	return NULL;
}

void iec101_set_data_invalid(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, node_t *elm)
{
	ct_101_t *p = &c->pa.p_101_s;
	s101_loop_t *s = &p->s101;

	unsigned char datatype = p104_type_switch(elm->datatype);

	DLOG(LOG_LEVEL_DEBUG,"set datatype=%d, ioaddr:%d invalid", datatype,elm->infoaddr);
	p101_value_set_invalid(s, datatype,elm->infoaddr);
	
}

void iec101_set_change_data(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, node_t *elm)
{
	ct_101_t *p = &c->pa.p_101_s;
	s101_loop_t *s = &p->s101;

	unsigned char datatype = p104_type_switch(elm->datatype);

	DLOG(LOG_LEVEL_DEBUG,"set datatype=%d, ioaddr:%d", datatype,elm->infoaddr);

	p101_value_set(s, datatype, elm->databuf, elm->datalen, elm->infoaddr);
	
}

void iec101_set_bit_data_node(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, node_t *elm, unsigned char *dataval, int idx)
{
        if(!dataval) {
		iec101_set_data_invalid(plcchn, c,  p_elm, elm);
		return;
	}
		
	unsigned char ch = get_bit(dataval, idx);
	if(ch!=elm->databuf[0]) {
		if(elm->datatype==MSG_DOUBLE_YX_CHANGE) {
			if(elm->pre_node==NULL) {
				if((elm->databuf[0]==0)&&(ch==0x01)) {
					elm->databuf[0] = 0x01;
				}
				if((elm->databuf[0]==1)&&(ch==0x02)) {
					elm->databuf[0] = 0x02;
				}
			}
			else {
				node_t *pre_node = (node_t *)elm->pre_node;
				elm->databuf[0] = iec104_set_double_point_switch(pre_node->databuf[0], elm->databuf[0]);
			}
		 }
		else {
			elm->databuf[0]=ch;
		}
		//p104_history_store(plcchn, c, p_elm,  elm);
		elm->datalen = 1;
		iec101_set_change_data(plcchn, c, p_elm, elm);
	}
}

void iec101_set_analog_data(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, node_t *elm, char *dataval, int rpt_oper_data)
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
	iec101_set_change_data(plcchn, c, p_elm, elm);
}

void iec101_set_analog_data_node(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, node_t *elm, unsigned char *dataval, int idx)
{	
       if(!dataval) {
		iec101_set_data_invalid(plcchn, c,  p_elm, elm);
		return;
	}

	int nodelen = LibGetLenByAddressType(p_elm->datatype);

	if(!memcmp(elm->databuf, dataval+idx, nodelen)) return;
	

	int report_enable = 1;
	memcpy(elm->databuf, dataval+idx, nodelen);
	elm->datalen = nodelen;

	//p104_history_store(plcchn, c, p_elm,  elm);

	numcmp_t *np = elm->numcmp;
	int rpt_org_data = 0;
	int rpt_oper_data =0;
	mqtt_get_report_attribute(np, &rpt_org_data, &rpt_oper_data);
	char dataname[DATA_ID_LEN]={0};
	char datavalue[256]={0};
	common_get_node_value(idx,  p_elm, dataname, datavalue, 0);

	if(rpt_oper_data) {
		char dataid[64]={0};
		char oprval[32]={0};
		DLOG(LOG_LEVEL_NORMAL,"xxx");
		plc_mgmt_plc_val_compt(p_elm, datavalue, oprval);
		iec101_set_analog_data(plcchn,  c,  p_elm, elm, oprval, rpt_oper_data);
	}
	else {
		DLOG(LOG_LEVEL_NORMAL,"xxx");
		iec101_set_analog_data(plcchn,  c,  p_elm, elm, datavalue, rpt_oper_data);
	}
}


void p101_set_data_node(plc_t *plcchn, ct_t *c,plc_data_node_t *p_elm, unsigned char *dataval)
{	
	node_t *elm;
	struct list_head *list;
	struct list_head *q;
	ct_101_t *p = &c->pa.p_101_s;
	s101_loop_t *s = &p->s101;
	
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
		node_t *elm =NULL;

		elm = p101_find_node_elm(c, dataname);

		if(!elm) continue;

		if(p_elm->datatype==DATA_BIT) {
			iec101_set_bit_data_node(plcchn, c, p_elm, elm, dataval, idx);
		}
		else {
			iec101_set_analog_data_node(plcchn, c, p_elm, elm, dataval,  idx);
		}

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
void p101_set_data_node(plc_t *plcchn, ct_t *c, plc_data_node_t *p_elm, unsigned char *dataval)
{	
	
	node_t *elm;
	struct list_head *list;
	struct list_head *q;
	int datacnt = p_elm->cnt;
	int datatype = p_elm->datatype;

	ct_101_t *p = &c->pa.p_101_s;

				
	int i = 0, idx=0;
	int nodelen = LibGetLenByAddressType(datatype);
	for(i=0;i<datacnt;i++) 
	{
		char dataname[64]="";
		if(datacnt==1)
		{
			sprintf(dataname,"%s", p_elm->portid);
		}
		else
		{
			sprintf(dataname,"%s%d", p_elm->portid, i+1);
		}
		list_for_each_safe(list, q, &p->node_list)
		{
			elm = list_entry(list, node_t, data_node);
			if(!strcmp(elm->dataid, dataname)) 
			{
				
				iec101_t *obj = p101_get_obj(0);
				if(datatype==DATA_BIT) 
				{
					unsigned char ch = get_bit(dataval, i);
					
					SMTGW_LOG(LOG_LEVEL_NORMAL,"[%d]ch=%d#####", i,ch);
					
					if(ch!=elm->databuf[0]) 
					{
						elm->databuf[0]=ch;
						elm->datalen = nodelen;
						elm->data_type = datatype;
						elm->iv=0;
						//idx+=nodelen;
						int i;
						SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s]bit change", __func__);
						if(p_elm->change_report) {
						 	p101_history_store(plcchn, c,  p_elm,  elm);
						}
						for(i=0;i<S101_MAXCLI;i++) {
							obj = p101_get_obj(i);
#ifdef HAVE_IEC101_FF625110001890E0
							if(elm->datatype == MSG_YC)
							{
								p101_mutation_msg_pack(obj, 9, elm);
							}
							else if(elm->datatype == MSG_YX)
							{
								p101_mutation_msg_pack(obj, 2, elm);
								p101_mutation_msg_pack(obj, 1, elm);
							}
							else if(elm->datatype == MSG_FLOAT)
							{
								p101_mutation_msg_pack(obj, 13, elm);
							}
#else
							if(p_elm->change_report) {
								//SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s]%d,elm->datatype:%d", __func__, __LINE__, elm->datatype);
								if(elm->datatype == MSG_YX) {
									p101_mutation_msg_pack(obj, 1, elm);
								}
								else if(elm->datatype == MSG_DOUBLE_YX) {
									p101_mutation_msg_pack(obj, 3, elm);
								}
							}
#endif
						}

					}
				}
				else
				{
					if(memcmp(elm->databuf, dataval+idx, nodelen))
					{
						
						memcpy(elm->databuf, dataval+idx, nodelen);
						elm->datalen = nodelen;
						elm->data_type = datatype;
						elm->iv=0;
						//idx+=nodelen;
						int i;
						
						 p101_history_store(plcchn, c, p_elm,  elm);
						
						for(i=0;i<S101_MAXCLI;i++) {
							obj = p101_get_obj(i);
#ifdef HAVE_IEC101_FF625110001890E0
							if(elm->datatype == MSG_YC)
							{
								p101_mutation_msg_pack(obj, 9, elm);
							}
							else if(elm->datatype == MSG_YX)
							{
								p101_mutation_msg_pack(obj, 2, elm);
								p101_mutation_msg_pack(obj, 1, elm);
							}
							
							else if(elm->datatype == MSG_FLOAT)
							{
								p101_mutation_msg_pack(obj, 13, elm);
							}
#else
							if(p_elm->change_report) {
								unsigned  char  typ =  13;
								if(nodelen==2) {
									if(elm->datatype==MSG_YC)  typ = 9;
								}
								p101_mutation_msg_pack(obj, typ, elm);
							}
#endif
						}

					}
					SMTGW_LOG(LOG_LEVEL_DEBUG, "[%s](%d)idx:%d", __func__, __LINE__, idx);
					SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, 2, dataval);
					memcpy(elm->databuf, dataval+idx, nodelen);
					SMTGW_LOG(LOG_LEVEL_DEBUG, "[%s](%d)nodebuf:", __func__, __LINE__);
					SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, nodelen, elm->databuf);
				}
				elm->datalen = nodelen;
				elm->data_type= datatype;
				elm->iv=0;
				idx+=nodelen;
				break;
			}
			
		}
	}
}

#endif

void p101_data_node_init(ct_t *c)
{
	char word[256]="";
	char *next, *wordlist;
	char cmdlist[40000] = "";
	char iec104points[32]="";
	sprintf(iec104points,"iec104points%d", c->idx+1);
	char iec104pointscnt[32]="";
	sprintf(iec104pointscnt,"iec104pointscnt%d", c->idx+1);
	strcpy(cmdlist,nvram_safe_get(iec104points));

	int realcount = atoi(nvram_safe_get(iec104pointscnt));
	int count = 0;
	wordlist = cmdlist;

	ct_101_t *p = &c->pa.p_101_s;
	s101_loop_t *s = &p->s101;

	foreach(word, wordlist, next) 
	{
		char *port = word;
#ifdef HAVE_MDBS101
		char devaddr[20]="";
		char dataname[64]="";
		char rgstaddr[32]="";
		char infoaddr_mdbs[24]="";
		char infoaddr[24]="";
		char datatype[10]="";

		strcpy(devaddr, strsep(&port, ","));
		strcpy(dataname, strsep(&port, ","));
		strcpy(rgstaddr, strsep(&port, ","));
		strcpy(infoaddr_mdbs, strsep(&port, ","));
		strcpy(infoaddr, strsep(&port, ","));
		strcpy(datatype, strsep(&port, ","));
		if(!strcmp(infoaddr, "-")) continue;
		add_data_node(c,dataname, atoi(datatype), atoi(infoaddr));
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
		add_data_node(c, dataname, atoi(datatype), atoi(infoaddr), coef);
#else
		
		node_t * n = add_data_node(c, dataname, atoi(datatype), atoi(infoaddr), count);
#endif
#endif	
		int dp = atoi(datatype);
		int ioaddr =  atoi(infoaddr);
		
		unsigned char type = p104_type_switch(dp);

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

int p101_find_dataid(int addr, char *name)
{
	static char word[256];
	char *next, *wordlist;
	char setdatalist[40000]="";
	strcpy(setdatalist, nvram_safe_get("iec104_set_points"));
	wordlist = setdatalist;
	foreach(word, wordlist, next) {
		char *port = word;
		if (!strlen(port)) break;
		char dataname[64]="";
		char infoaddr[32]="";
		
		strcpy(dataname,strsep(&port,","));
		strcpy(infoaddr,strsep(&port,","));
		//APP_TRACE("addr=%d, atoi(dataaddr)=%d,type=%d, atoi(colltype)=%d", addr, atoi(dataaddr), type, atoi(colltype));
		if(addr==atoi(infoaddr)) {
			strcpy(name, dataname);
			return 1;
		}
	}

	return 0;
	
}


static void p101_init_obj_v25(ct_t *c)
{
	iec101_t *obj;

	ct_101_t *p = &c->pa.p_101_s;
	s101_loop_t *s = &p->s101;

	int trnsmode =p->trnsmode;
	
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);
	if(trnsmode==TRNS_MODE_SERIAL||trnsmode==TRNS_MODE_TCPCLI) {
		obj = p101_get_obj(s,0);
		memset(obj, 0, sizeof(iec101_t));
		obj->fd = -1;
		obj->ctidx = c->idx;
		obj->SendData = SendData_callback;
		if(trnsmode==TRNS_MODE_SERIAL) {
			obj->RecvData =RecvData_callback;
		}else {
			obj->RecvData =RecvTcpData_callback;
		}
		obj->link_addr = p->linkaddr;
		obj->comm_app_addr = p->pubaddr;
		obj->link_addr_length = p->linklen;
		obj->comm_addr_length= p->commlen;
		obj->reason_length= p->resnlen;
		obj->info_addr_length= p->infolen;
		obj->is_balance = p->banlance;
		obj->trnsmode = p->trnsmode;
		obj->per_cyc = atoi(nvram_default_get("s101_rpt","0"));

		SMTGW_LOG(LOG_LEVEL_NORMAL,"link_addr:%d", obj->link_addr);
		SMTGW_LOG(LOG_LEVEL_NORMAL,"pubaddr:%d", obj->comm_app_addr);
		SMTGW_LOG(LOG_LEVEL_NORMAL,"linklen:%d", obj->link_addr_length);
		SMTGW_LOG(LOG_LEVEL_NORMAL,"commlen:%d", obj->comm_addr_length);
		SMTGW_LOG(LOG_LEVEL_NORMAL,"resnlen:%d", obj->reason_length);
		SMTGW_LOG(LOG_LEVEL_NORMAL,"infoaddrlen:%d", obj->info_addr_length);
		SMTGW_LOG(LOG_LEVEL_NORMAL,"is_balance Mode:%d", obj->is_balance);
	}

	else if(trnsmode==TRNS_MODE_TCPSVR){
		int i = 0;
		SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);
		for(;i<S101_MAXCLI;i++) {
			obj = p101_get_obj(s,i);
			memset(obj, 0, sizeof(iec101_t));
			obj->ctidx = c->idx;
			obj->SendData = SendData_callback;
			obj->RecvData =RecvTcpData_callback;
			obj->link_addr = p->linkaddr;
			obj->comm_app_addr = p->pubaddr;
			obj->link_addr_length = p->linklen;
			obj->comm_addr_length= p->commlen;
			obj->reason_length= p->resnlen;
			obj->info_addr_length= p->infolen;
			obj->is_balance = p->banlance;
			obj->trnsmode = p->trnsmode;
			obj->fd = -1;
			obj->per_cyc = atoi(nvram_default_get("s101_rpt","0"));
			
		}
	}
	
}


static void p101_per_cyc_timeout(void *pargu)
{
	iec101_t *obj = (iec101_t *)pargu;
	obj->per_cyc = 1;
}

void p101_add_per_cyc_timer(iec101_t *obj)
{
	struct timeval tv;
	
	tv.tv_sec =atoi(nvram_default_get("per_cyc","60"));
	tv.tv_usec=0;
	obj->per_cyc = 0;
	untimeout(p101_per_cyc_timeout,&obj->per_cyc);
	timeout(p101_per_cyc_timeout,&obj->per_cyc,tv);
}


#ifdef HAVE_SMTGW_GPS
static int p101_add_gps_info(unsigned char type, unsigned char rptp, unsigned char *buf, int infoaddlen)
{
	int ret = 0;

	if((type==13)&&(rptp==MSG_FLOAT)) {
		unsigned int jd_addr = atoi(nvram_safe_get("jd_addr"));
		unsigned int wd_addr = atoi(nvram_safe_get("wd_addr"));

		memcpy(buf+ret, &jd_addr, infoaddlen);ret+=infoaddlen;
		char jd[64]="";
		strcpy(jd, nvram_safe_get("jingdu"));
		jd[strlen(jd)-1]='\0';

		char str[64]="";
#ifdef HAVE_COEF_FF62535000873EBE
		sprintf(str, "%f", atof(jd)/1000000);
#else
		sprintf(str, "%f", atof(jd)/100);
#endif
		float f_jd = atoi(str)+(atof(str)-atoi(str))*100/60;
		SMTGW_LOG(LOG_LEVEL_NORMAL,"jingdu rst:%f\n", f_jd);
		
		memcpy(buf+ret, &f_jd, 4);ret+=4;
		buf[ret++] = 0x00;

		memcpy(buf+ret, &wd_addr, infoaddlen);ret+=infoaddlen;
		char wd[64]="";
		strcpy(wd, nvram_safe_get("weidu"));
		wd[strlen(wd)-1]='\0';
		//float f_wd = atof(wd)/100.0;
		char str1[64]="";
#ifdef HAVE_COEF_FF62535000873EBE
		sprintf(str1, "%f", atof(wd)/1000000);
#else
		sprintf(str1, "%f", atof(wd)/100);
#endif
		float f_wd = atoi(str1)+(atof(str1)-atoi(str1))*100/60;
		SMTGW_LOG(LOG_LEVEL_NORMAL,"weidu rst:%f\n", f_wd);
		
		memcpy(buf+ret, &f_wd, 4);ret+=4;
		buf[ret++] = 0x00;

		SMTGW_LOG(LOG_LEVEL_NORMAL,"jingdu addr:%s, %f", nvram_safe_get("jd_addr"), f_jd);
		SMTGW_LOG(LOG_LEVEL_NORMAL,"weidu addr:%s, %f", nvram_safe_get("wd_addr"), f_wd);
		
		
	}

	return ret;
}
#endif
#ifdef HAVE_COEF_FF62535000873EBE
float p101_ByteToFloat(unsigned char* byteArry)
{
	return *((float*)byteArry);
}
#endif

node_t *p101_find_double_point(node_t *cur_elm, struct list_head *node_list)
{
	node_t *elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, node_list) {
		elm = list_entry(list, node_t, data_node);
		if((elm->datatype==cur_elm->datatype)&&(elm->infoaddr==cur_elm->infoaddr)&&(elm->nodeidx!=cur_elm->nodeidx)) {
			SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d)double point %s match", __func__, __LINE__, elm->dataid);
			return elm;
			
		}
	}

	return NULL;
}

int p101_pack_elm(iec101_t *obj, node_t *elm, unsigned char typ, char *buf, int *cnt, double_point_t *dbp)
{
	int infolen = obj->info_addr_length;
	int idx = 0;
	int count=0;
#ifdef HAVE_QCA9531
	p101_infaddr_switch(&elm->infoaddr, infolen, buf+idx);idx+=infolen;
#else
#ifdef HAVE_IEC101_FF625110001890E0
	if(typ != 9)
	{
		memcpy(buf+idx, &elm->infoaddr, infolen);
		idx+=infolen;
	}
#else
	memcpy(buf+idx, &elm->infoaddr, infolen);
	idx+=infolen;
#endif
#endif
	
	switch (typ)
	{
		case 1:case 2:case 30:
		{
			if(elm->datatype == MSG_YX)
			{
				buf[idx++] = elm->databuf[0];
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
						
						SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)MSG_DOUBLE_YX 0", __func__, __LINE__);
						idx-=infolen;
						return idx;
					}
					else if(dbp->index==1) {
						if(dbp->addr == elm->infoaddr) {
							dbp->val[1]=elm->databuf[0];
							buf[idx++] = common_double_point_switch(dbp);
							count++;
							dbp->index=0;
							SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)MSG_DOUBLE_YX 1", __func__, __LINE__);
						}
					}
				}
				else {
					SMTGW_LOG(LOG_LEVEL_DEBUG, "[%s](%dMSG_DOUBLE_YX", __func__, __LINE__);
					ct_t *c = get_mult_center(obj->ctidx);
					if(!c) break;
					ct_101_t *p = &c->pa.p_101_s;
					node_t *t = p101_find_double_point(elm, &p->node_list);
					if(!t) break;

					double_point_t dbp;
					common_double_point_bzero(&dbp);
					dbp.addr = elm->infoaddr;
					SMTGW_LOG(LOG_LEVEL_DEBUG, "[%s](%d)elm->databuf[0]:%d, t->databuf[0]:%d", __func__, __LINE__, elm->databuf[0], t->databuf[0]);
					if(elm->nodeidx<t->nodeidx) {
						dbp.val[0] = elm->databuf[0];
						dbp.val[1] = t->databuf[0];
					}
					else {
						dbp.val[0] = t->databuf[0];
						dbp.val[1] = elm->databuf[0];
					}
					buf[idx++] = common_double_point_switch(&dbp);
					
					count++;
				}
			}
			break;
		}
		case 9:
		{
#ifdef HAVE_IEC101_FF625110001890E0
			unsigned char out[8]="";
			data_Multiplicative(typ, elm, "1.00", out);
			if(!dbp) {
				int data = out[1] *256 + out[0];
				unsigned char dataid[128] = "";
				sprintf(dataid, "Data_%s_T", elm->dataid);
				int i = 0;
				for(i; i < last_data.num; i++)
				{
					if(strstr(last_data.dataid[i], dataid))
					{
						if(last_data.val[i] != data)
						{
							last_data.val[i] = data;
							break;
						}
						else
						{
							return 0;
						}
					}
				}
				if(i == last_data.num)
				{
					sprintf(last_data.dataid[last_data.num], "Data_%s_T", elm->dataid);
					last_data.val[last_data.num] = data;
					last_data.num++;
				}
				
			}
			memcpy(buf+idx, out, 2);
			idx+=2;
			count++;
			count |= 0x80;
			buf[idx++] = elm->iv?0x80:0x00;
#else
			buf[idx++]=elm->databuf[1];
			buf[idx++]=elm->databuf[0];
			buf[idx++]=0x00;
			count++;
#endif
			break;
		}
		case 13:case 36:
		{

			int bufidx = idx;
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
				val = p101_ByteToFloat(tem);
				val *= atof(elm->coef);
				unsigned char *temp = (unsigned char*)&val;
				buf[idx++]=temp[0];
				buf[idx++]=temp[1];
				buf[idx++]=temp[2];
				buf[idx++]=temp[3];
#else
				buf[idx++]=elm->databuf[3];
				buf[idx++]=elm->databuf[2];
				buf[idx++]=elm->databuf[1];
				buf[idx++]=elm->databuf[0];
				
#endif
			}
			else 
			{
				unsigned char out[8]="";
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
				memcpy(buf+idx, out, 4);idx+=4;
			}
			DLOG(LOG_LEVEL_DEBUG,"xxx");
			p104_numcmp(elm, typ, buf, bufidx);
			buf[idx++] = elm->iv?0x80:0x00;					
			count++;

			break;
		}
	}
	
	*cnt  += count;
	SMTGW_APP_DUMP_BUFFER(idx, buf);
	return idx;
}

 int p101_msg_pack(ct_t *c, iec101_t *obj, unsigned char typ, unsigned char cot, unsigned char reporttype)
{
	unsigned char buf[512]="";
	int idx = 0,count=0, idx_tmp;
	//unsigned char typ = 0;
	int vsqidx = 7;
	int addr_num = 0;
	int ctrlidx = 0;
	node_t *elm;
	struct list_head *list;
	struct list_head *q;

	ct_101_t *p = &c->pa.p_101_s;
	
	buf[idx++] = 0x68;
	buf[idx++] = 0x00;
	buf[idx++] = 0x00;
	buf[idx++] = 0x68;

	if(obj->is_balance) {
		ctrlidx = idx;
		buf[idx++] = s101_get_ctrl(obj);
	}else {
		buf[idx++] = 0x28;
	}

	buf[idx++] = obj->link_addr;
	if(obj->link_addr_length==2) {
		buf[idx++] = obj->link_addr/256;
		vsqidx=8;
	}

	DLOG(LOG_LEVEL_DEBUG, "typ:%d", typ);
	buf[idx++] = typ;
	
	buf[idx++] = count;
	buf[idx] = cot;
	if(obj->reason_length == 1) {
		idx++;
	}
	else if(obj->reason_length == 2) {
		idx+=2;
	}
	else {
		idx+=3;
	}

	buf[idx] = obj->comm_app_addr;
	if(obj->comm_addr_length== 1) {
		idx++;
	}
	else if(obj->comm_addr_length == 2) {
		buf[idx+1] = obj->comm_app_addr/256;
		idx+=2;
	}
	else {
		buf[idx+1] = obj->comm_app_addr/256;
		buf[idx+2] = obj->comm_app_addr/65536;
		idx+=3;
	}

	idx_tmp = idx;
	int f = 0;

	double_point_t dbp;
	common_double_point_bzero(&dbp);
	
	list_for_each_safe(list, q, &p->node_list) {
		elm = list_entry(list, node_t, data_node);
		if(elm->datatype!=reporttype) continue;

		int elm_len = p101_pack_elm(obj, elm, typ, buf+idx, &count, &dbp);
		DLOG(LOG_LEVEL_DEBUG,"elm_len:%d", elm_len);
		if(!elm_len) continue;
		idx+=elm_len;
		idx+=p104_add_timestamp(typ, buf, idx);
		if(idx>=230)
		{
			SMTGW_LOG(LOG_LEVEL_NORMAL,"data len more than 230");
			buf[vsqidx] = count;
			unsigned char sum = sum_verify(buf+4, idx-4);
			buf[idx++] = sum;
			buf[idx++] = 0x16;
			buf[1] = buf[2] = idx-6;

			obj->SendData(&obj->fd, buf, idx);

			idx = idx_tmp;
			count = 0;
			usleep(500000);
			obj->msg_send_f = 1;
			obj->fcb = !obj->fcb;
		}
	}
#ifdef HAVE_SMTGW_GPS
	int ret = p101_add_gps_info(typ, reporttype, buf+idx, obj->info_addr_length);
	if(ret>0)
	{
		idx+=ret;
		count+=2;
	}
#endif
	if(!count) {
		s101_get_ctrl(obj);
		return 0;
	}
	buf[vsqidx] = count;
	buf[idx++] = sum_verify(buf+4, idx-4);
	buf[idx++] = 0x16;
	buf[1] = buf[2] = idx-6;
	obj->msg_send_f = 1;

	return obj->SendData(&obj->fd, buf, idx);
	
}


int p101_mutation_msg_pack(iec101_t *obj, unsigned char typ, node_t *elm)
{
	unsigned char buf[512]="";
	int idx = 0,count=0, idx_tmp;

	int vsqidx = 7;
	
	if(obj->stat_type!=TYPE_B_CALL_END) return 0;
	struct list_head *list;
	struct list_head *q;
	
	buf[idx++] = 0x68;
	buf[idx++] = 0x00;
	buf[idx++] = 0x00;
	buf[idx++] = 0x68;

	if(obj->is_balance) {
		buf[idx++] = s101_get_ctrl(obj);
	}else {
		buf[idx++] = 0x28;
	}

	buf[idx++] = obj->link_addr;
	if(obj->link_addr_length==2) {
		buf[idx++] = obj->link_addr/256;
		vsqidx = 8;
	}

	buf[idx++] = typ;
	
	buf[idx++] = count;
	buf[idx] = 0x03;
	if(obj->reason_length == 1) {
		idx++;
	}
	else if(obj->reason_length == 2) {
		idx+=2;
	}
	else {
		idx+=3;
	}

	buf[idx] = obj->comm_app_addr;
	if(obj->comm_addr_length== 1) {
		idx++;
	}
	else if(obj->comm_addr_length == 2) {
		idx++;
		buf[idx++] = obj->comm_app_addr/256;
		
	}
	else {
		idx++;
		buf[idx++] = obj->comm_app_addr/256;
		buf[idx++] = obj->comm_app_addr/65536;
	}

	idx_tmp = idx;
	int f = 0;
	
	idx+=p101_pack_elm(obj, elm, typ, buf+idx, &count, NULL);
	idx+=p104_add_timestamp(typ, buf, idx);

	if(!count) return 0;
	buf[vsqidx] = count;
	buf[idx++] = sum_verify(buf+4, idx-4);
	buf[idx++] = 0x16;
	buf[1] = buf[2] = idx-6;
	obj->msg_send_f = 1;

	return obj->SendData(&obj->fd, buf, idx);
	
}

int p101_history_node_pack(int ioaddr_size, iec_history_node_t *h, unsigned char *buf, unsigned char typ)
{
	int ret = 0;

	if(ioaddr_size==2) {
		buf[ret++] = h->addr;
		buf[ret++] = h->addr/256;
	}
	else if(ioaddr_size==3) {
		buf[ret++] = h->addr;
		buf[ret++] = h->addr/256;
		buf[ret++] = h->addr/65536;
	}
	
	if((typ==0x1e)&&(h->rptype==MSG_YX)) {
		buf[ret++] = h->databuf[0];
	}
	else if((typ==0x1f)&&(h->rptype==MSG_DOUBLE_YX)) {
		buf[ret++] = h->databuf[0];
	}
	else if((typ==0x22)&&(h->rptype==MSG_YC)) {
		buf[ret++] = h->databuf[1];
		buf[ret++] = h->databuf[0];
		buf[ret++] = 0x00;
	}
	else if((typ==0x24)&&(h->rptype==MSG_FLOAT)) {
		buf[ret++] = h->databuf[3];
		buf[ret++] = h->databuf[2];
		buf[ret++] = h->databuf[1];
		buf[ret++] = h->databuf[0];
		buf[ret++] = 0x00;
	}
	else {
		return 0;
	}

	memcpy(buf+ret, h->timebuf, 7);ret+=7;
	
	return ret;
}

int p101_history_report(ct_t * ct, iec101_t *obj, unsigned char typ)
{
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;
	
	struct list_head *list;
	struct list_head *q;
	history_node_t *h;
	int ret = 0;

	unsigned char buf[512]="";
	int idx = 0,count=0, idx_tmp;
	//unsigned char typ = 0;
	int vsqidx = 7;
	int addr_num = 0;
	int ctrlidx = 0;
	
	ct_101_t *p = &ct->pa.p_101_s;
	
	buf[idx++] = 0x68;
	buf[idx++] = 0x00;
	buf[idx++] = 0x00;
	buf[idx++] = 0x68;

	if(obj->is_balance) {
		ctrlidx = idx;
		buf[idx++] = s101_get_ctrl(obj);
	}else {
		buf[idx++] = 0x28;
	}

	buf[idx++] = obj->link_addr;
	if(obj->link_addr_length==2) {
		buf[idx++]=obj->link_addr/256;
		vsqidx=8;
	}

	buf[idx++] = typ;
	
	buf[idx++] = count;
	buf[idx] = 0x03;
	if(obj->reason_length == 1) {
		idx++;
	}
	else if(obj->reason_length == 2) {
		idx+=2;
	}
	else {
		idx+=3;
	}

	buf[idx] = obj->comm_app_addr;
	if(obj->comm_addr_length== 1) {
		idx++;
	}
	else if(obj->comm_addr_length == 2) {
		idx++;
		buf[idx++] = obj->comm_app_addr/256;
	}
	else {
		idx++;
		buf[idx++] = obj->comm_app_addr/256;
		buf[idx++] = obj->comm_app_addr/65536;
	}

	idx_tmp = idx;
	int f = 0;
	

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
				
				int r = p101_history_node_pack(obj->info_addr_length, iec, buf+idx, typ);
				if(r>0) {
					idx+=r;
					count++;
				
				}
				
				if(idx>=230) {
					SMTGW_LOG(LOG_LEVEL_NORMAL,"data len more than 230");
					buf[vsqidx] = count;
					unsigned char sum = sum_verify(buf+4, idx-4);
					buf[idx++] = sum;
					buf[idx++] = 0x16;
					buf[1] = buf[2] = idx-6;
					
					obj->SendData(&obj->fd, buf, idx);

					idx = idx_tmp;
					count = 0;
					usleep(500000);
					obj->msg_send_f = 1;
					obj->fcb = !obj->fcb;
				}
				
				
		 	}
		}
	}
	if(!count) {
		s101_get_ctrl(obj);
		return 0;
	}
	buf[vsqidx] = count;
	unsigned char sum = sum_verify(buf+4, idx-4);
	buf[idx++] = sum;
	buf[idx++] = 0x16;
	buf[1] = buf[2] = idx-6;
	obj->msg_send_f = 1;

	obj->SendData(&obj->fd, buf, idx);
	SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, ret, buf);
	
	return ret;
}

static int p101_set_remote_do(iec101_t *obj)
{
	unsigned char buf[512]="";
	int idx = 0;
	int datalen = obj->datalen;
	memcpy(buf, obj->databuf, datalen);

	if(obj->is_balance) {
		buf[4] = s101_get_ctrl(obj);
	}else {
		buf[4] = 0x28;
	}

	unsigned char docmd = buf[datalen-3];
	unsigned char cmdaddr[4]="";
	
	int trns_reason_idx;
	if(obj->link_addr_length==1) {
		trns_reason_idx = 8;
	}else if(obj->link_addr_length==2) {
		trns_reason_idx = 9;
	}

	if(obj->info_addr_length==2) {
		cmdaddr[0] = buf[datalen-5];
		cmdaddr[1] = buf[datalen-4];
	}else {
		cmdaddr[0] = buf[datalen-6];
		cmdaddr[1] = buf[datalen-5];
		cmdaddr[2] = buf[datalen-4];
	}

	int infoaddr=cmdaddr[2]*65536;
	infoaddr+=cmdaddr[1]*256;
	infoaddr+=cmdaddr[0];

	SMTGW_LOG(LOG_LEVEL_NORMAL,"set infoaddr:%d\n", infoaddr);

	
	if((docmd&0x80)==0x80) {
		//select
		buf[trns_reason_idx] = buf[trns_reason_idx]+1;
	}else if((docmd&0x00)==0x00) {
		
		buf[trns_reason_idx] = buf[trns_reason_idx]+1;
		if(docmd==0x01) {
			if(buf[trns_reason_idx]-1==0x08) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"########cancel set close");
			}else {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"########set close");
			}
		}else {
			if(buf[trns_reason_idx]-1==0x08) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"########cancel set open");
			}else {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"########set open");
			}
		}
		obj->isneedack_end = 1;
	}
	char val[10]="";
	if((docmd&0x01)==0x01) {
		strcpy(val,"1");
	}else if((docmd&0x02)==0x02){
		strcpy(val,"0");
	}
	char name[32]="";
	if(p101_find_dataid(infoaddr, name)) {
		SMTGW_LOG(LOG_LEVEL_NORMAL,"dataid:%s match", name);
		int f = 0;
#ifndef HAVE_SMTGW_V26
		common_do_set(name, val);
#endif
		if(!f) {
			if(!writelist_insert(name, val)) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)mqtt set data fail", __func__, __LINE__);
			}else {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"yk set:%s", val);
				nvram_set("batch_setup", "1");
			}
		}
	}

	buf[datalen-2] = sum_verify(buf+4, datalen-6);

	obj->msg_send_f = 1;

	return obj->SendData(&obj->fd, buf, datalen);
}

static int p101_set_remote_ao(iec101_t *obj)
{
	unsigned char buf[512]="";
	int idx = 0;
	int datalen = obj->datalen;
	memcpy(buf, obj->databuf, datalen);

	if(obj->is_balance) {
		buf[4] = s101_get_ctrl(obj);
	}else {
		buf[4] = 0x28;
	}

	unsigned char cmdaddr[3]="";
	
	int trns_reason_idx;
	if(obj->link_addr_length==1) {
		trns_reason_idx = 8;
	}else if(obj->link_addr_length==2) {
		trns_reason_idx = 9;
	}

	buf[trns_reason_idx] = buf[trns_reason_idx]+1;
	
	unsigned char setdata[5]="";
	unsigned char setdatalen;
	char val[20]="";

	int index = 0;
	if(obj->link_addr_length==2) {
		index++;
	}
	unsigned char type = buf[6+index];
	
	if(type==0x32) {
		//float
		setdata[0] = buf[datalen-7];
		setdata[1] = buf[datalen-6];
		setdata[2] = buf[datalen-5];
		setdata[3] = buf[datalen-4];
		SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s]set:%02x %02x %02x %02x", __func__, setdata[0], setdata[1], setdata[2], setdata[3]);
		if(obj->info_addr_length==2) {
			cmdaddr[0] = buf[datalen-9];
			cmdaddr[1] = buf[datalen-8];
		}else {
			cmdaddr[0] = buf[datalen-10];
			cmdaddr[1] = buf[datalen-9];
			cmdaddr[2] = buf[datalen-8];
		}
		setdatalen = 4;

		unsigned int yc;

		memcpy(&yc, setdata, 4);
#ifdef HAVE_QCA9531
		yc = switch_dword_data(yc);
#endif
		//yc = htonl(yc);
		float *f = &yc;
		SMTGW_LOG(LOG_LEVEL_NORMAL,"get flt data:%f", *f);
		sprintf(val,"%f", *f);
		
	}else if(type==0x31||type==0x30) {
		setdata[0] = buf[datalen-5];
		setdata[1] = buf[datalen-4];
		SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s]set:%02x %02x", __func__, setdata[0], setdata[1]);
		if(obj->info_addr_length==2) {
			cmdaddr[0] = buf[datalen-7];
			cmdaddr[1] = buf[datalen-6];
		}else {
			cmdaddr[0] = buf[datalen-8];
			cmdaddr[1] = buf[datalen-7];
			cmdaddr[2] = buf[datalen-6];
		}
		setdatalen = 2;
		unsigned short yc;

		yc=setdata[1]*256;
		yc+=setdata[0];
		SMTGW_LOG(LOG_LEVEL_NORMAL,"get yc data:%d", yc);
		sprintf(val,"%d", yc);
	}

	int infoaddr=cmdaddr[2]*65536;
	infoaddr+=cmdaddr[1]*256;
	infoaddr+=cmdaddr[0];

	SMTGW_LOG(LOG_LEVEL_NORMAL,"set infoaddr:%d\n", infoaddr);
	char name[32]="";
	if(p101_find_dataid(infoaddr, name)) {
		SMTGW_LOG(LOG_LEVEL_NORMAL,"dataid:%s match", name);
		
		if(!writelist_insert(name, val)) {
			SMTGW_LOG(LOG_LEVEL_ERR,"[%s](%d)mqtt set data fail", __func__, __LINE__);
		}else {
			SMTGW_LOG(LOG_LEVEL_NORMAL,"yc set:%s", val);
			nvram_set("batch_setup", "1");
		}
	}

	buf[datalen-2] = sum_verify(buf+4, datalen-6);

	obj->msg_send_f = 1;
	obj->fcb = !obj->fcb;
	
	return obj->SendData(&obj->fd, buf, datalen);
}

void iec101_slave_init_v25(ct_t *c)
{
	ct_101_t *p = &c->pa.p_101_s;
	
	INIT_LIST_HEAD(&p->node_list);
	p->s101.ctx= iec_ctx_new(c->idx);
	p101_data_node_init(c);
	p101_init_obj_v25(c);
#ifdef HAVE_IEC101_FF625110001890E0
	nvram_set("list_ok", "1");
#endif

}

void p101_data_report_hander(iec101_t *obj, unsigned char reason)
{
	ct_t *c = get_mult_center(obj->ctidx);
	if(!c) return;
	p101_msg_pack(c, obj, 1, reason, MSG_YX);
	usleep(100000);
	p101_msg_pack(c, obj, 3, reason, MSG_DOUBLE_YX);
	usleep(100000);
	p101_msg_pack(c, obj, 9, reason, MSG_YC);
	usleep(100000);
	p101_msg_pack(c, obj, 13, reason, MSG_FLOAT);
	usleep(100000);
}

void p101_data_set_hander(iec101_t *obj, unsigned char type)
{
	if(type==0x2e||type==0x2d) {
		p101_set_remote_do(obj);
	}
	else {
		p101_set_remote_ao(obj);
	}
}

void p101_history_report_hander(iec101_t *obj)
{
	ct_t *c = get_mult_center(obj->ctidx);
	if(!c) return;
	p101_history_report(c, obj, 30);
	usleep(100000);
	p101_history_report(c, obj, 31);
	usleep(100000);
	p101_history_report(c, obj, 34);
	usleep(100000);
	p101_history_report(c, obj, 36);
	usleep(100000);
	history_data_clear(c);
}

void iec101_slave_proc_v25(ct_t *c)
{
	int fdmax = -1;
	int listener = -1;

	ct_101_t *p = &c->pa.p_101_s;
	s101_loop_t *s = &p->s101;
	
	int trnsmode = p->trnsmode;
	if(trnsmode==TRNS_MODE_SERIAL) {
		iec101_t *obj = p101_get_obj(s,0);
		obj->fd = smtgw_init_svr_rs485_232(c->idx+1, p->comidx);
	}else if(trnsmode == TRNS_MODE_TCPSVR) {
		listener = smtgw_server_listen(p->listen_101port, MAXCLI);
		sysprintf("iptables -D INPUT  -p tcp --dport %d -j ACCEPT", p->listen_101port);
		sysprintf("iptables -I INPUT  -p tcp --dport %d -j ACCEPT", p->listen_101port);
	}else {
		char svrip[48]="";
		strcpy(svrip, c->ip);
		int port = c->port;

		iec101_t *obj = p101_get_obj(s,0);
		obj->fd = connect_server(svrip,  port);
		
	}

	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	
	s->idx = c->idx;
	s->trnsmode = trnsmode;
	if(trnsmode==TRNS_MODE_TCPSVR) {
		s->fd = listener;
	}
	else if(trnsmode==TRNS_MODE_TCPCLI) {
		strcpy(s->ip, c->ip);
		s->port = c->port;
		s->fd = -1;
	}
	else {
		s->fd = -1;
	}

	//s->s101_data_report = p101_data_report_hander;
	s->s101_data_report = NULL;
	//s.s101_history_report= p101_history_report_hander;
	s->s101_history_report= NULL;
	s->s101_data_set = p101_data_set_hander;
	s->s101_connect_check=p101_cli_connect_check;
	s->s101_di_change_check=p101_di_check_status;
	s->liblog = liblog_callback;
	s->data_dump = libdata_dump_callback;
	
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	p101_slave_loop(s);
	
}

void *iec101_slave_hander(void *arg)
{
	ct_t *ct  = (ct_t *)arg;
	int chn = ct->idx+1;
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s]chn%d enable", __func__, chn);
	
	while (1) {
		iec101_slave_proc_v25(ct);
		sleep(3);
	}
}

