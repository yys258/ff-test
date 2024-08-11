#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include<string.h>
#include<stdio.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include<pthread.h>
#include<errno.h>

#include "common.h"
#include "list.h"
#include "log.h"
#include "lib104.h"
#include "libmdbs.h"

extern struct list_head plc_list;
extern fds_t fds[5];
extern void get_local_time(st_time_t *timeTmp);
extern int connect_server(char *svr, int port);

typedef struct dev_node_s {
	struct list_head dev_node;
	p104_dev_node_t dev;
	
}dev_node_t;


int  p104_pkg_msg_read(int fd, unsigned char *szSndBuf, int iTmOuts, int istcp)
{
	int iRet;
	int lenidx = 0;
	
	if(fd<0) return 0;
	
	int step = 0;
	int bufidx = 0, readlen=1, datalen=0;

	usleep(20000);

	struct timeval tv_now;
	gettimeofday(&tv_now,NULL);
	while(!SysTimeoutMs(iTmOuts, tv_now)){
		if(istcp) {
			iRet=recv(fd,szSndBuf+bufidx,readlen, 0);
		}
		else {
			iRet=read(fd,szSndBuf+bufidx,readlen);
		}

		if(iRet>0) {
			bufidx+=iRet;
			DLOG(LOG_LEVEL_DEBUG,"%s read %d bytes", istcp?"TCP":"Serial", iRet);
			if(step==0) {
				if(szSndBuf[0]==0x68) {
					step++;
				}
			}
			else if(step==1) {
				datalen = szSndBuf[1];
				DLOG(LOG_LEVEL_DEBUG,"%s data length:%d", istcp?"TCP":"Serial", datalen);
				readlen=datalen;
				step++;
			}
			else if(step==2) {
				readlen=datalen-iRet;
				if(bufidx==datalen+2) {
					DLOG(LOG_LEVEL_DEBUG,"%s Receive complete packages!!!!", istcp?"TCP":"Serial");
					return bufidx;
				}
			}
			
		}
		else if(iRet==0) {
			if(istcp) {
				DLOG(LOG_LEVEL_DEBUG,"TCP Close!!!");
				return 0;
			}
		}
		else if(iRet<0) {
			if(istcp) {
				if(errno != EAGAIN) {
					DLOG(LOG_LEVEL_DEBUG,"sockfd recv err");
					return iRet;
				}
			}
		}
		
			
	}

	return bufidx;
}


int p104_tcp_send(int fd, unsigned char *buf, int len)
{
	if(fd>0) {
		SMTGW_LOG(LOG_LEVEL_DEBUG,"==>");
		SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, len, buf);
		return send(fd, buf, len, 0);
	}
}

int p104_tcp_recv(int fd, unsigned char *buf, int len)
{
	if(fd>0) {			
		//return recv(fd, buf, len, 0);
		return p104_pkg_msg_read( fd, buf, 1000, 1);
	}
}

void p104_dev_list_init(plc_t *plcchn)
{
	INIT_LIST_HEAD(&plcchn->p101_dev_list);
}

plc_t *p104_get_chn(p104_dev_node_t *elm)
{
	plc_t *plcelm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &plc_list) {
		plcelm = list_entry(list, plc_t, chn_node);
		if(plcelm->devtyp!=PLC_IEC_104_MASTER) continue;
		dev_node_t *dev_elm;
		struct list_head *dlist;
		struct list_head *dq;
		
		list_for_each_safe(dlist, dq, &plcelm->p101_dev_list) {
			dev_elm = list_entry(dlist, dev_node_t, dev_node); 
			p104_dev_node_t *dev = &dev_elm->dev;
			if(dev->devnum==elm->devnum) {
				return plcelm;
			}
		}
	}
	return NULL;
}

void p104_parse_data(p104_dev_node_t *elm, unsigned char sq, unsigned char infocnt, unsigned char type, unsigned char *databuf)
{
	int idx = 0, i=0;
	unsigned char *p= databuf;
	APP_DUMP_BUFFER(24,  p);
	int f = 0;
	int ret = 0;
	
	unsigned char buf[1024*100]="";
	unsigned int dataddr = 0;
	unsigned char addrstr[32]="";

	unsigned char s = sq;
	unsigned int ioaddress = 0;

	plc_t *plcchn = p104_get_chn(elm);
	if(!plcchn) {
		SMTGW_LOG(LOG_LEVEL_ERR,"plc no found!!!");
		return;
	}
	
	int chn = plcchn->chn;
	while(i<infocnt) {
		//APP_TRACE("#sq=%02x", s);
		if(s!=0x80) {
			//信息体地址不连续
			SMTGW_LOG(LOG_LEVEL_DEBUG,"#info addr:%02x %02x %02x", p[idx], p[idx+1], p[idx+2]);
			memcpy(&dataddr, p+idx, 3);
#ifdef HAVE_QCA9531
			unsigned int tmpaddr; 
			tmpaddr = switch_dword_data(dataddr);
			sprintf(addrstr, "%d", tmpaddr);
			ioaddress = tmpaddr;
#else
			sprintf(addrstr, "%d", dataddr);
			ioaddress =  dataddr;
#endif
			
			idx+=3;
		}else {
			//连续
			
			if(f==0) {
				SMTGW_LOG(LOG_LEVEL_DEBUG,"info addr:%02x %02x", p[idx], p[idx+1], p[idx+2]);
				memcpy(&dataddr, p+idx, 3);
				
				//sprintf(addrstr, "%d", dataddr);
				idx+=3;
				f = 1;
			}
			
			memset(addrstr, 0, sizeof(addrstr));
#ifdef HAVE_QCA9531
			unsigned int tmpaddr; 
			tmpaddr = switch_dword_data(dataddr);
			sprintf(addrstr, "%d", tmpaddr+i);
			ioaddress = tmpaddr+i;
			
#else
			sprintf(addrstr, "%d", dataddr+i);
			ioaddress = dataddr+i;
#endif
		}
		SMTGW_LOG(LOG_LEVEL_DEBUG,"ioaddress=%d", ioaddress);
		unsigned char devaddr = elm->devnum;
		switch(type){
			case 1:
			case 2:
			case 3:
			case 70:
			{
				unsigned char ch = p[idx++];
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SIQ:%02x", ch);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"type:%d, infoaddr:%d", type, ioaddress);
				//mdbs_list_setval(chn, devaddr, type, "", &ch, 1);
				plc_mgmt_iec_datanode_set(plcchn, devaddr, ioaddress, &ch, 1);
				break;
			}
			case 4:
			{	SMTGW_LOG(LOG_LEVEL_DEBUG,"SIQ:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				break;
			}
			case 5:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"VIT:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x", p[idx++]);
				break;
			}
			case 6:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"VIT:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				break;
			}
			case 7:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x",p[idx++]);
				break;
			}
			case 8:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x",p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				break;
			}
			case 9:
			case 10:
			{
				unsigned short data = 0;
				//idx+=i;
				memcpy(&data, p+idx, 2);
#ifdef HAVE_QCA9531
				unsigned short tmpdata = data;
				tmpdata = switch_word_data(tmpdata);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"type:%d, infoaddr:%d", type, ioaddress);
				plc_mgmt_iec_datanode_set(plcchn, devaddr, ioaddress, &tmpdata, 2);
#else
				data = htons(data);
				plc_mgmt_iec_datanode_set(plcchn, devaddr, ioaddress, &data, 2);
#endif
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x",p[idx++]);
				if(type==10) {
					SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
					SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
					SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				}

				break;
			}
			case 11:
			case 12:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x",p[idx++]);
				if(type==12) {
					SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
					SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
					SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				}
				break;
			}
			case 13:
			case 14:
			{
				unsigned char data[4] = {0};
				data[0] = p[idx+3];
				data[1] = p[idx+2];
				data[2] = p[idx+1];
				data[3] = p[idx];
				plc_mgmt_iec_datanode_set(plcchn, devaddr, ioaddress, data, 4);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x",p[idx++]);
				if(type==14) {
					SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
					SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
					SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				}
				break;
			}
			case 15:
			case 16:
			{
				unsigned char data[4] = {0};
				data[0] = p[idx+3];
				data[1] = p[idx+2];
				data[2] = p[idx+1];
				data[3] = p[idx];
				plc_mgmt_iec_datanode_set(plcchn, devaddr, ioaddress, data, 4);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BRC:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BRC:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BRC:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BRC:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BRC5:%02x",p[idx++]);
				if(type==16) {
					SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
					SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
					SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				}
				break;
			}
			case 17:
			case 18:
			case 19:
			{
				if(type==17) {
					SMTGW_LOG(LOG_LEVEL_DEBUG,"SPE:%02x", p[idx++]);
				}else if(type==18){
					SMTGW_LOG(LOG_LEVEL_DEBUG,"SPEQDP:%02x", p[idx++]);
					SMTGW_LOG(LOG_LEVEL_DEBUG,"SPEQDP:%02x", p[idx++]);
				}else if(type==19){
					SMTGW_LOG(LOG_LEVEL_DEBUG,"QCIQDC:%02x", p[idx++]);
					SMTGW_LOG(LOG_LEVEL_DEBUG,"QCIQDC:%02x", p[idx++]);
				}
				SMTGW_LOG(LOG_LEVEL_DEBUG,"ms:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"ms:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				break;
			}
			case 20:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SCQ:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SCQ:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SCQ:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SCQ:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x",p[idx++]);
				break;
			}
			case 21:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				
				break;
			}
			case 30:
			case 31:
			{
				unsigned char ch = p[idx++];
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SIQ:%02x", ch);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"type:%d, infoaddr:%d", type, ioaddress);
				//mdbs_list_setval(chn, devaddr, type, "", &ch, 1);
				plc_mgmt_iec_datanode_set(plcchn, devaddr, ioaddress, &ch, 1);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"ms:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"day:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"mon:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"year:%02x", p[idx++]);
				
				break;
			}
			case 32:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SIQ:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x", p[idx++]);
				
				SMTGW_LOG(LOG_LEVEL_DEBUG,"ms:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"day:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"mon:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"year:%02x", p[idx++]);
				
				break;
			}
			case 33:
			case 36:
			case 37:
			{
				unsigned char data[4] = {0};
				data[0] = p[idx+3];
				data[1] = p[idx+2];
				data[2] = p[idx+1];
				data[3] = p[idx];
				plc_mgmt_iec_datanode_set(plcchn, devaddr, ioaddress, data, 4);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"ms:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"day:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"mon:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"year:%02x", p[idx++]);
				
				break;
			}
			case 34:
			case 35:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"NVA:%02x", p[idx++]);
				
				SMTGW_LOG(LOG_LEVEL_DEBUG,"QDS:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"ms:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"day:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"mon:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"year:%02x", p[idx++]);
				
				break;
			}
			case 38:
			case 39:
			case 40:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SPE:%02x", p[idx++]);
				if(type==39||type==40)
					SMTGW_LOG(LOG_LEVEL_DEBUG,"SPE:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"MS:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"MS:%02x", p[idx++]);
				
				SMTGW_LOG(LOG_LEVEL_DEBUG,"ms:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"hour:%02x", p[idx++]&0x0f);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"day:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"mon:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"year:%02x", p[idx++]);
				
				break;
			}
			case 45:
			case 46:
			case 47:
			case 48:
			{
				SMTGW_LOG(LOG_LEVEL_DEBUG,"yk ack");
				break;
			}
			default:
				break;
			
		}
		i++;
	}

}

void p104_proc_data(p104_dev_node_t *elm, unsigned char *lpin, int lenin)
{
	SMTGW_LOG(LOG_LEVEL_DEBUG,"info");
	
	int idx = 0;
	unsigned char *p = lpin;

	unsigned char id_type = p[idx+6];
	unsigned char vsq = p[idx+7]&0x80;
	unsigned char infocnt = p[idx+7]&0x7f;
	SMTGW_LOG(LOG_LEVEL_DEBUG,"id_type:%02x", id_type);
	SMTGW_LOG(LOG_LEVEL_DEBUG,"vsq:%02x, info cnt:%d", vsq, infocnt);
	p104_parse_data(elm, vsq, infocnt, id_type, p+12);
	
}

int p104_dev_list_add(plc_t *plcchn, int devaddr, char *ip, char *port)
{

	dev_node_t *dev_elm;
	time_t timenow;
	time(&timenow);
	int chaid = plcchn->chn;

	dev_elm = (dev_node_t *)malloc(sizeof(dev_node_t));
	memset(dev_elm, 0, sizeof(dev_node_t));
	p104_dev_node_t *elm = &dev_elm->dev;
	
	elm->devnum = devaddr;
	strcpy(elm->ip, ip);
	strcpy(elm->port, port);
	elm->LinkStartTimeout=0;
	elm->LinkStartTimeoutT1=timenow;
	elm->LinkStartTimeoutT2=timenow;
	elm->LinkStartTimeoutT3=timenow;
	elm->FullCallTimeout=timenow;
	elm->full_call_confirm=0;
	elm->link_start_confirm=0;
	elm->TimesynTimeout=timenow;
	elm->PowerCallTimeout=timenow;
	elm->linkidx=0;
	elm->fullcallidx=0;
	elm->reconnet_timeout=0;
	elm->send_sn=0;
	elm->recv_sn=0;
	elm->initok = 0;
	elm->fd = connect_server(ip, atoi(port));
	elm->connect_server = connect_server;
	elm->get_local_time = get_local_time;
	elm->SendData = p104_tcp_send;
	elm->RecvData= p104_tcp_recv;
	elm->ProcData = p104_proc_data;
	elm->liblog = mdbs_liblog;
	elm->data_dump = mdbs_dump;

	elm->acq_comm_app_addr = atoi(common_get_nvram_param("comm_addr", chaid));
	elm->acqreason_length= atoi(common_get_nvram_param("resn_len", chaid));
	if(elm->acqreason_length==0) elm->acqreason_length =1;
	elm->acqasduaddr_length= atoi(common_get_nvram_param("asdu_addr_len", chaid));
	if(elm->acqasduaddr_length==0) elm->acqasduaddr_length =2;
	elm->acqinfoaddr_length = atoi(common_get_nvram_param("info_addr_len", chaid));
	if(elm->acqinfoaddr_length==0) elm->acqinfoaddr_length =3;

	unsigned char fullcall_cycle[32]="";
	sprintf(fullcall_cycle, "fullcall_cycle%d", chaid);
	elm->fullcall_cycle = atoi(nvram_default_get(fullcall_cycle,"900"));

	unsigned char acqsvr_t3[32]="";
	sprintf(acqsvr_t3, "acqsvr_t3%d", chaid);
	elm->linktest_cycle = atoi(nvram_default_get(acqsvr_t3,"20"));

	unsigned char timesyn[32]="";
	sprintf(timesyn, "timesyn%d", chaid);
	elm->timesyn_cycle= atoi(nvram_default_get(timesyn,"1200")); 

	unsigned char eleccall_cycle[32]="";
	sprintf(eleccall_cycle, "eleccall_cycle");
	elm->electric_call_cycle= atoi(nvram_safe_get(eleccall_cycle)); 
	
	list_add_tail(&dev_elm->dev_node, &plcchn->p101_dev_list);

}

int p104_init_dev_list(plc_t *plcchn)
{
	char datalist[64]="";
	int ret = 0;
	
	p104_dev_list_init(plcchn);
	int chnid = plcchn->chn;	
	sprintf(datalist,"tcpdev_list%d",chnid);
	char *wordlist = nvram_safe_get(datalist);
	//char data_ctrl_count[64]="";
	char word[256];

	memset(word,0,sizeof(word));
	char *next = NULL;
	foreach(word, wordlist, next) {
		char *port = word;

	
		char devaddr[10]="";
		
		char devip[32]="";
		char devport[32]="";
		
		
		strcpy(devaddr,strsep(&port,","));
	
		strcpy(devip,strsep(&port,","));
		strcpy(devport,strsep(&port,","));
		p104_dev_list_add(plcchn, atoi(devaddr), devip, devport);
		ret++;

	}
	return ret;
}

p104_dev_node_t *p104_get_devnode(plc_t *plcchn, int devaddr)
{
	
	dev_node_t *dev_elm;
	struct list_head *dlist;
	struct list_head *dq;
	
	list_for_each_safe(dlist, dq, &plcchn->p101_dev_list) {
		dev_elm = list_entry(dlist, dev_node_t, dev_node); 
		p104_dev_node_t *dev = &dev_elm->dev;
		if(dev->devnum==devaddr) {
			return dev;
		}
	}
	
	return NULL;
}

int iec_61850_104_write_data(int fd, plc_t * plcchn, char * devaddr, char * resttype, unsigned int ioaddr, unsigned char * writeval, int writelen)
{
	p104_dev_node_t *dev_elm = p104_get_devnode(plcchn, atoi(devaddr));

	if(!dev_elm) {
		SMTGW_LOG(LOG_LEVEL_ERR,"dev %s no found!!!!!", devaddr);
		return 0;
	}
	p104_write_data(0, dev_elm, ioaddr, writeval, writelen);
	usleep(500000);
	return p104_write_data(1, dev_elm, ioaddr, writeval, writelen);
	
}

void p104_master(plc_t *plcchn)
{
	int skfd = -1;
	int iMaxFd;
	char svr[128]="";
	int port;
	fd_set read_sets;
	int iSelectRet;
	struct timeval timeo, tv;
	char recvbuf[1430] = "";
	int iRet = 0;
	char port_str[20] ="";
	int sn=0;
	
	int chaid = plcchn->chn;
	
	p104_init_dev_list(plcchn);

	int linkidx = 0x00;
	int fullcallidx = 0x00;
	while (1) {
		FD_ZERO(&read_sets);

		dev_node_t *dev_elm;
		struct list_head *list;
		struct list_head *q;

		list_for_each_safe(list, q, &plcchn->p101_dev_list) {
			dev_elm = list_entry(list, dev_node_t, dev_node);
			p104_dev_node_t *elm = &dev_elm->dev;
			if(elm->fd>0) {
				FD_SET(elm->fd,&read_sets);
				if(elm->fd>=iMaxFd)
					iMaxFd = elm->fd;
			}
			
		}

		timeo.tv_sec = 0;
		timeo.tv_usec = 10000;
		if((iSelectRet = select(iMaxFd+1,&read_sets,NULL,NULL,&timeo))<0) {
		
			SMTGW_LOG(LOG_LEVEL_ERR,"select err errno %d\n",errno);
			goto tcp_error_out;
		}

		list_for_each_safe(list, q, &plcchn->p101_dev_list) {
			dev_elm = list_entry(list, dev_node_t, dev_node);
			plc_mgmt_cmd_node_write(plcchn);
			p104_dev_node_t *elm = &dev_elm->dev;
			p104_elm_process(elm, &read_sets);
		}
		

	}
	tcp_error_out:

		if (skfd>0)
			close(skfd);
		return;
}

void *pro_104_master_hander(void *arg)
{
	plc_t *p = (plc_t *)arg;
	int chn = p->chn;
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s]chn%d enable", __func__, chn);
	while (1) {
		p104_master(p);
		sleep(3);
	}
}



