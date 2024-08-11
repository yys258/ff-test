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

#include "lib101.h"
#include "log.h"
#include "list.h"
#include "libmdbs.h"

#ifdef HAVE_IEC1012104
#include "../../customized/iec1012104.h"
#endif

typedef struct dev_node_s {
	struct list_head dev_node;
	p101_dev_node_t dev;
	
}dev_node_t;

extern struct list_head plc_list;
extern fds_t fds[5];
extern void get_local_time(st_time_t *timeTmp);
extern int connect_server(char *svr, int port);

int p101_serial_send(int fd, unsigned char *buf, int len)
{
	if(fd>0) {
		SMTGW_LOG(LOG_LEVEL_DEBUG,"==>");
		SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, len, buf);
		return write(fd, buf, len);
	}
}

int p101_serial_recv(int fd, unsigned char *buf, int len)
{
	if(fd>0) {
		return read(fd, buf, len);
	}
}

int p101_tcp_send(int fd, unsigned char *buf, int len)
{
	if(fd>0) {
		SMTGW_LOG(LOG_LEVEL_DEBUG,"==>");
		SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG,len, buf);
		return send(fd, buf, len, 0);
	}
}

int p101_tcp_recv(int fd, unsigned char *buf, int len)
{
	if(fd>0) {
		return recv(fd, buf, len, 0);
	}
}

plc_t *p101_get_chn(p101_dev_node_t *elm)
{
	plc_t *plcelm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &plc_list) {
		plcelm = list_entry(list, plc_t, chn_node);
		if(plcelm->devtyp!=PLC_IEC_101_MASTER) continue;
		dev_node_t *dev_elm;
		struct list_head *dlist;
		struct list_head *dq;
		
		list_for_each_safe(dlist, dq, &plcelm->p101_dev_list) {
			dev_elm = list_entry(dlist, dev_node_t, dev_node); 
			p101_dev_node_t *dev = &dev_elm->dev;
			if(dev->devnum==elm->devnum) {
				return plcelm;
			}
		}
	}
	return NULL;
}

p101_dev_node_t *p101_get_devnode(plc_t *plcchn, int devaddr)
{
	
	dev_node_t *dev_elm;
	struct list_head *dlist;
	struct list_head *dq;
	
	list_for_each_safe(dlist, dq, &plcchn->p101_dev_list) {
		dev_elm = list_entry(dlist, dev_node_t, dev_node); 
		p101_dev_node_t *dev = &dev_elm->dev;
		if(dev->devnum==devaddr) {
			return dev;
		}
	}
	
	return NULL;
}

void p101_dev_list_init(plc_t *plcchn)
{
	INIT_LIST_HEAD(&plcchn->p101_dev_list);
}

int p101_dev_is_exist(plc_t *plcchn, int devaddr)
{
	dev_node_t *elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &plcchn->p101_dev_list) {
		elm = list_entry(list, dev_node_t, dev_node);
		p101_dev_node_t *dev_elm = &elm->dev;
		if(dev_elm->devnum == devaddr) {
			return 1;
		}
		
	}
	return 0;
	
}

int p101_init_dev_list(plc_t *plcchn)
{

	int ret = 0;
	int chnid= plcchn->chn;
	p101_dev_list_init(plcchn);
#ifdef HAVE_IEC1012104
	if(iec1012104_check()) {
		if(!p101_dev_is_exist(plcchn, atoi(nvram_safe_get("xlinkaddr")))) {
			p101_dev_list_add(plcchn, nvram_safe_get("xlinkaddr"));
		}
		return 1;
	}
#endif
	char wordlist[CMDMAXLEN]="";
	common_get_point_table(plcchn, wordlist, sizeof(wordlist));

	char word[256];
	
	memset(word,0,sizeof(word));
	char *next = NULL;
	foreach(word, wordlist, next) {
		char *port = word;
#ifdef HAVE_FF6251100081521B
		char devname[64]="";
		char sysid[64]="";
#elif HAVE_FF62536000162198_2
		char gwSn[64]="";
		char limit[32]="";
#elif HAVE_FF1620210517M635
        char groupID[32]="";
#elif HAVE_FF62535000239393_FG100
		char service_name[64]="";

#endif
		unsigned char dev[12]="";
#ifdef HAVE_FF6251100081521B
		strcpy(devname, strsep(&port, ","));
		strcpy(sysid, strsep(&port, ","));
#elif HAVE_FF62536000162198_2
		strcpy(gwSn, strsep(&port, ","));
		strcpy(limit, strsep(&port, ","));
#elif HAVE_FF1620210517M635
        strcpy(groupID, strsep(&port, ","));
#elif HAVE_FF62535000239393_FG100
        strcpy(service_name, strsep(&port, ","));

#endif
		strcpy(dev, strsep(&port, ","));

		if(!p101_dev_is_exist(plcchn, atoi(dev))) {
			p101_dev_list_add(plcchn, dev);
		}
		ret++;

	}
	return ret;
}


void p101_parse_data(p101_dev_node_t *elm, unsigned char sq, unsigned char infocnt, unsigned char type, unsigned char *databuf)
{
	int idx = 0, i=0;
	unsigned char *p= databuf;
	SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, 24,  p);
	int f = 0;
	int ret = 0;
	
	unsigned char buf[1024*100]="";
	unsigned short dataddr = 0;
	unsigned int dataddr_3bytes = 0;
	unsigned char addrstr[32]="";

	unsigned char s = sq;
		
	unsigned int ioaddress = 0;

	plc_t *plcchn = p101_get_chn(elm);
	if(!plcchn) {
		SMTGW_LOG(LOG_LEVEL_ERR,"plc no found!!!");
		return;
	}

	if(elm->pubaddr_len==2) {
		idx++;
	}
	
	while(i<infocnt) {
		//APP_TRACE("#sq=%02x", s);
		if(s!=0x80) {
			//信息体地址不连续
			if(elm->ioaddrlen==2) {
				SMTGW_LOG(LOG_LEVEL_DEBUG,"#info addr:%02x %02x", p[idx], p[idx+1]);
				memcpy(&dataddr, p+idx, 2);
				
#ifdef HAVE_QCA9531
				unsigned short tmpdataddr = dataddr;
				tmpdataddr = switch_word_data(tmpdataddr);
				sprintf(addrstr, "%d", tmpdataddr);
				ioaddress = tmpdataddr;
#else
				sprintf(addrstr, "%d", dataddr);
				ioaddress =  dataddr;
#endif
				idx+=2;
			}
			else if(elm->ioaddrlen==3) {
				SMTGW_LOG(LOG_LEVEL_DEBUG,"#info addr:%02x %02x %02x", p[idx], p[idx+1], p[idx+2]);
				dataddr_3bytes = p[idx+2];
				dataddr_3bytes = dataddr_3bytes*256+p[idx+1];
				dataddr_3bytes = dataddr_3bytes*256+p[idx];
				sprintf(addrstr, "%d", dataddr_3bytes);
				idx+=3;
			}
		}else {
			//连续
			if(elm->ioaddrlen==2) {
				if(f==0) {
					SMTGW_LOG(LOG_LEVEL_DEBUG,"info addr:%02x %02x", p[idx], p[idx+1]);
					memcpy(&dataddr, p+idx, 2);
					
					//sprintf(addrstr, "%d", dataddr);
					idx+=2;
					
					f = 1;
				}
				
				memset(addrstr, 0, sizeof(addrstr));
			
#ifdef HAVE_QCA9531
				unsigned short tmpdataddr = dataddr;
				tmpdataddr = switch_word_data(tmpdataddr);
				sprintf(addrstr, "%d", tmpdataddr+i);
				ioaddress = tmpdataddr+i;
				
#else
				sprintf(addrstr, "%d", dataddr+i);
				ioaddress = dataddr+i;
#endif
				SMTGW_LOG(LOG_LEVEL_DEBUG, "ioaddress=%d", ioaddress);
			}
			else if (elm->ioaddrlen==3) {		
				if(f==0) {
					SMTGW_LOG(LOG_LEVEL_DEBUG,"info addr:%02x %02x %02x", p[idx], p[idx+1], p[idx+2]);
					dataddr_3bytes = p[idx+2];
					dataddr_3bytes = dataddr_3bytes*256+p[idx+1];
					dataddr_3bytes = dataddr_3bytes*256+p[idx];
					idx+=3;
					
					f = 1;
				}
				memset(addrstr, 0, sizeof(addrstr));
				ioaddress=dataddr_3bytes+i;
				sprintf(addrstr, "%d", ioaddress);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"ioaddress=%d", ioaddress);
			}
			
		}
		
		switch(type){
			case 1:
			case 2:
			case 3:
			case 70:
			{
				unsigned char ch = p[idx++];
				SMTGW_LOG(LOG_LEVEL_DEBUG,"SIQ:%02x", ch);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"type:%d, infoaddr:%d", type, ioaddress);
				plc_mgmt_iec_datanode_set(plcchn, elm->devnum, ioaddress, &ch, 1);
				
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
				memcpy(&data, p+idx, 2);
#ifdef HAVE_QCA9531
				unsigned short tmpdata = data;
				tmpdata = switch_word_data(tmpdata);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"type:%d, infoaddr:%d", type, ioaddress);
				plc_mgmt_iec_datanode_set(plcchn, elm->devnum, ioaddress, &tmpdata, 2);
#else
				data = htons(data);
				plc_mgmt_iec_datanode_set(plcchn, elm->devnum, ioaddress, &data, 2);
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
				unsigned short data = 0;
				memcpy(&data, p+idx, 2);
#ifdef HAVE_QCA9531
				unsigned short tmpdata = data;
				tmpdata = switch_word_data(tmpdata);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"type:%d, infoaddr:%d", type, ioaddress);
				plc_mgmt_iec_datanode_set(plcchn, elm->devnum, ioaddress, &tmpdata, 2);
#else
				data = htons(data);
				plc_mgmt_iec_datanode_set(plcchn, elm->devnum, ioaddress, &data, 2);
#endif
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
				plc_mgmt_iec_datanode_set(plcchn, elm->devnum, ioaddress, data, 4);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"STD:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"STD:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"STD:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"STD:%02x", p[idx++]);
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
				plc_mgmt_iec_datanode_set(plcchn, elm->devnum, ioaddress, data, 4);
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
				unsigned char data[4] = {0};
				data[0] = p[idx+3];
				data[1] = p[idx+2];
				data[2] = p[idx+1];
				data[3] = p[idx];
				plc_mgmt_iec_datanode_set(plcchn, elm->devnum, ioaddress, data, 4);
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
				plc_mgmt_iec_datanode_set(plcchn, elm->devnum, ioaddress, &ch, 1);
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
				plc_mgmt_iec_datanode_set(plcchn, elm->devnum, ioaddress, data, 4);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"BSI:%02x", p[idx++]);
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
				SMTGW_LOG(LOG_LEVEL_NORMAL,"NVA:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"NVA:%02x", p[idx++]);
				
				SMTGW_LOG(LOG_LEVEL_NORMAL,"QDS:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"ms:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"hour:%02x", p[idx++]&0x0f);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"day:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"mon:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"year:%02x", p[idx++]);
				
				break;
			}
			case 38:
			case 39:
			case 40:
			{
				SMTGW_LOG(LOG_LEVEL_NORMAL,"SPE:%02x", p[idx++]);
				if(type==39||type==40)
					SMTGW_LOG(LOG_LEVEL_NORMAL,"SPE:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"MS:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"MS:%02x", p[idx++]);
				
				SMTGW_LOG(LOG_LEVEL_NORMAL,"ms:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"sec:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"min:%02x", p[idx++]&0x1f);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"hour:%02x", p[idx++]&0x0f);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"day:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"mon:%02x", p[idx++]);
				SMTGW_LOG(LOG_LEVEL_NORMAL,"year:%02x", p[idx++]);
				
				break;
			}
			case 45:
			case 46:
			case 47:
			case 48:
			{
				SMTGW_LOG(LOG_LEVEL_NORMAL,"yk ack");
				break;
			}
			default:
				break;
			
		}
		i++;
	}

}

void p101_reset_data_value(p101_dev_node_t *elm)
{
	DLOG(LOG_LEVEL_DEBUG,"xxx");
	plc_t *plcchn = p101_get_chn(elm);
	if(!plcchn) {
		DLOG(LOG_LEVEL_ERR,"plc no found!!!");
		return;
	}
	DLOG(LOG_LEVEL_DEBUG,"xxx");
	dnp3_datanode_reset(plcchn, elm->devnum);
#ifdef HAVE_SENVI
	char devaddr[12]="";
	sprintf(devaddr,"%d", elm->devnum);
	senvi_set_104_data_report_disable(plcchn, devaddr);
#endif
}

void p101_proc_data(p101_dev_node_t *elm, unsigned char *lpin, int lenin)
{
	int offset_idx = 0;
	SMTGW_LOG(LOG_LEVEL_DEBUG,"data length:%02x", lpin[offset_idx+1]);
	SMTGW_LOG(LOG_LEVEL_DEBUG,"ctrl:%02x", lpin[offset_idx+4]);
	SMTGW_LOG(LOG_LEVEL_DEBUG,"linkaddr:%02x", lpin[offset_idx+5]);
	if(elm->linkaddr_len==2) {
		offset_idx++;
	}
	unsigned char type = lpin[offset_idx+6];
	
	SMTGW_LOG(LOG_LEVEL_DEBUG,"type:%02x", type);
	
	SMTGW_LOG(LOG_LEVEL_DEBUG,"vsq:%02x", lpin[offset_idx+7]);
	unsigned char infocnt = lpin[offset_idx+7]&0x7f;
	unsigned char sq = lpin[offset_idx+7]&0x80;
	unsigned char vsq = lpin[offset_idx+7];
	unsigned char reson = lpin[offset_idx+8];
	
	unsigned short pubaddr;
	if(elm->resonlen==1) {
		pubaddr = lpin[offset_idx+9];
		if(elm->pubaddr_len==2) {
			unsigned short a = lpin[offset_idx+10];
			pubaddr=pubaddr+a*256;
		}
	}
	else if(elm->resonlen==2) {
		pubaddr = lpin[offset_idx+10];
		if(elm->pubaddr_len==2) {
			unsigned short a = lpin[offset_idx+11];
			pubaddr=pubaddr+a*256;
		}
	}
	
	
	SMTGW_LOG(LOG_LEVEL_DEBUG,"infocnt:%d", infocnt);
	SMTGW_LOG(LOG_LEVEL_DEBUG,"reson:%02x", lpin[offset_idx+8]);
	SMTGW_LOG(LOG_LEVEL_DEBUG,"common addr:%02x", lpin[offset_idx+9]);
	if(elm->resonlen==2) {
		offset_idx++;
	}
	int idx = 0, i=0;
	unsigned char *p= &lpin[offset_idx+10];
#ifdef HAVE_IEC1012104
	if(iec1012104_check()) {
		unsigned char p104asdu[512]="";
		iec1012104_t s;
		s.common_addr = elm->pubaddr_len;
		s.ioalen = elm->ioaddrlen;
		s.databuf = p;
		s.devaddr = elm->devnum;
		s.infocnt = infocnt;
		s.sq=sq;
		s.type = type;
		s.vsq = vsq;
		s.reson = reson;
		s.linkaddr = pubaddr;
		SMTGW_LOG(LOG_LEVEL_DEBUG, "[%s](%d)", __func__, __LINE__);
		int p104asdulen  = iec1012104_parse_data(&s, p104asdu);
		iec1012104_trans_to_104(&s, p104asdu,  p104asdulen);
		return ;
	}
#endif
	p101_parse_data(elm, sq, infocnt, type, p);
}

int p101_dev_list_add(plc_t *plcchn, char *devaddr)
{

	dev_node_t *elm;
	int chaid = plcchn->chn;
	time_t timenow;
	time(&timenow);
	
	elm = (dev_node_t *)malloc(sizeof(dev_node_t));
	memset(elm, 0, sizeof(dev_node_t));
	p101_dev_node_t *dev_elm = &elm->dev;
	dev_elm->devnum = atoi(devaddr);
	dev_elm->cur_state = 0;
	dev_elm->init_timeout = 0;
	dev_elm->fullcall_timeout = timenow;
	dev_elm->timesyn_timeout = timenow;
	dev_elm->retrns_timeout=timenow;
	dev_elm->balance_linktest_timeout=timenow;
	dev_elm->retrnscnt=0;

#ifdef HAVE_IEC1012104
	dev_elm->linkaddr_len= atoi(nvram_safe_get("xlinklen"));
	dev_elm->pubaddr= atoi(nvram_safe_get("xcomm_addr"));
	dev_elm->pubaddr_len= atoi(nvram_safe_get("xcommlen"));
	dev_elm->resonlen = atoi(nvram_safe_get("xresnlen"));
	dev_elm->ioaddrlen = atoi(nvram_safe_get("xinfolen"));
	dev_elm->fullcall_cycle= atoi(nvram_safe_get("xfullcall_cycle"));
	dev_elm->timesyn_cycle = atoi(nvram_safe_get("xtimesyn"));
	dev_elm->isblance =  atoi(nvram_safe_get("xbalance"));
#else
	dev_elm->linkaddr_len= atoi(common_get_nvram_param("linkaddr_len", chaid));
	dev_elm->pubaddr= atoi(common_get_nvram_param("comm_addr", chaid));
	dev_elm->pubaddr_len= atoi(common_get_nvram_param("asdu_addr_len", chaid));
	dev_elm->resonlen = atoi(common_get_nvram_param("resn_len", chaid));
	dev_elm->ioaddrlen = atoi(common_get_nvram_param("info_addr_len", chaid));
	dev_elm->fullcall_cycle= atoi(common_get_nvram_param("fullcall_cycle", chaid));
	dev_elm->timesyn_cycle = atoi(common_get_nvram_param("timesyn", chaid));
	dev_elm->isblance =  atoi(common_get_nvram_param("balance", chaid));
#endif

	dev_elm->usr1call_cycle= atoi(nvram_default_get("usr1call_cycle","1"));
	dev_elm->usr2call_cycle= atoi(nvram_default_get("usr2call_cycle","1"));

	dev_elm->retrns_cycle= 5;
	dev_elm->retrnscntmax = 3;
	dev_elm->liblog = mdbs_liblog;
	dev_elm->data_dump = mdbs_dump;
	
	if(dev_elm->isblance) {
		dev_elm->balance_linktest_cycle = 15;
		dev_elm->sn =1;
		dev_elm->retrns_cycle = 2*dev_elm->balance_linktest_cycle;
	}
	if(chaid>6) {
		dev_elm->SendData = p101_tcp_send;
		dev_elm->RecvData = p101_tcp_recv;
	}else {
		dev_elm->SendData = p101_serial_send;
		dev_elm->RecvData = p101_serial_recv;
		dev_elm->fd = fds[chaid-1].rs485fd;
	}
	dev_elm->get_local_time = get_local_time;
	dev_elm->ProcData = p101_proc_data;
	dev_elm->reset_data= p101_reset_data_value;
	if(chaid>6){
		tcp_dev_node_t  *t = plc_mgmt_tcp_get_ipinfo_by_dev(plcchn, devaddr);
		if(t==NULL) return 0;
		dev_elm->fd = connect_server(t->ip, t->port);
		dev_elm->connect_server = connect_server;
		strcpy(dev_elm->ip, t->ip);
		dev_elm->port = t->port;
		p101_link_state_call(dev_elm);
	}
	list_add_tail(&elm->dev_node, &plcchn->p101_dev_list);

}


int iec_61850_101_write_data(int fd, plc_t *plcchn, char *devaddr, char *resttype, unsigned int ioaddr, unsigned char *writeval, int writelen)
{
	p101_dev_node_t *dev_elm = p101_get_devnode(plcchn, atoi(devaddr));

	if(!dev_elm) {
		SMTGW_LOG(LOG_LEVEL_DEBUG,"dev %s no found!!!!!", devaddr);
		return 0;
	}
	p101_data_write(dev_elm, 0, ioaddr, writeval, writelen);
	usleep(500000);
	return p101_data_write(dev_elm, 1, ioaddr, writeval, writelen);
	
	
	
}


void p101_data_pkg_proc(plc_t *plcchn, unsigned char *lpin, int lenin,  int linkaddr_len)
{
	int i = 0;
	unsigned char devaddr = 0;
	
	while(i<lenin) {
		if(lpin[i]==0x10) {
			unsigned short devaddr;
			unsigned int pkglen = 5;
			if(linkaddr_len==2) {
				devaddr= lpin[i+3];
				devaddr=devaddr*256+lpin[i+2];
				
				pkglen = 6;
			}
			else {
				devaddr= lpin[i+2];
				pkglen = 5;
			}
			p101_dev_node_t *dev_elm = p101_get_devnode(plcchn, devaddr);
			if(dev_elm) {
				p101_msg_process(dev_elm, &lpin[i],pkglen);
			}
			i+=pkglen;
			
		} else if(lpin[i]==0x68) {
			if(lpin[i+1]!=lpin[i+2])
				return;
			unsigned short devaddr;
			if(linkaddr_len==2) {
				devaddr= lpin[i+6];
				devaddr=devaddr*256+lpin[i+5];
			}
			else {
				devaddr= lpin[i+5];
			}
			p101_dev_node_t *dev_elm = p101_get_devnode(plcchn, devaddr);
			if(dev_elm) {
				p101_msg_process(dev_elm, &lpin[i],lpin[i+1]+6);
			}
			i = i+lpin[i+1]+6;
		} else {
			SMTGW_LOG(LOG_LEVEL_DEBUG,"p101_recv_pkgproc:%02x", lpin[i]);
			i++;
		}
		
	}
}

void p101_state_process(plc_t *plcchn)
{
	dev_node_t *elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &plcchn->p101_dev_list) {
		elm = list_entry(list, dev_node_t, dev_node);
		plc_mgmt_cmd_node_write(plcchn);
		p101_dev_node_t *dev_elm = &elm->dev;
		p101_dev_process(dev_elm);
		
	}
	return 0;
	
}

int pro_101_master(plc_t *p)
{
	struct timeval timeo;
	struct timeval tv;
	int iSelectRet;
	fd_set master;
	fd_set read_fds;
	char serbuf[1450]="";
	int bufidx = 0;

	int chaid = p->chn;
	int iseth = 0;
	if(p->chn>6) iseth = 1;

	p101_init_dev_list(p);

	int serialfd = fds[chaid-1].rs485fd;
	int fdmax=-1;
	
	if(!iseth) {
		FD_ZERO(&master);	
		FD_ZERO(&read_fds);	
		FD_SET(serialfd, &master);
		fdmax=serialfd;
	}
	
	int iCount = 0, nZeroErrCnt = 0;
#define COM_MAX_ZERO_ERR_CNT 5

	char linkaddr_str[32]="";
	sprintf(linkaddr_str,"linkaddr_len%d", p->chn);
	int linkaddr_len= atoi(nvram_safe_get(linkaddr_str));
#ifdef HAVE_IEC1012104
	linkaddr_len = atoi(nvram_safe_get("xlinklen"));
#endif
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)linkaddr_len:%d", __func__, __LINE__,linkaddr_len);
	while (1) {
		dev_node_t *dev_elm;
		struct list_head *list;
		struct list_head *q;

		if(iseth) {
			list_for_each_safe(list, q, &p->p101_dev_list) {
				dev_elm = list_entry(list, dev_node_t, dev_node);
				p101_dev_node_t *elm = &dev_elm->dev;
				if(elm->fd>0) {
					FD_SET(elm->fd,&master);
					if(elm->fd>=fdmax)
						fdmax = elm->fd;
				}
				
			}
		}
		
		read_fds = master;
		timeo.tv_sec = 0;
		timeo.tv_usec = 20000;
		if(select(fdmax+1, &read_fds, NULL, NULL, &timeo) <0 ){
			;
		}

		if(iseth) {
			list_for_each_safe(list, q, &p->p101_dev_list) {
				dev_elm = list_entry(list, dev_node_t, dev_node);
				p101_dev_node_t *elm = &dev_elm->dev;
				p101_tcp_elm_process(elm, &read_fds);
				
			}
		}else {
			if(FD_ISSET(serialfd,&read_fds))
			{
				int z = 0;
				SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)data coming", __func__, __LINE__);
				struct timeval tv_tm, tv_now;
				char acqdelay[32]="";
				sprintf(acqdelay,"acqdelay%d", chaid);
				int iTmOuts = 3000;
		
				gettimeofday(&tv_now,NULL);
				tv_tm.tv_sec = tv_now.tv_sec+iTmOuts/1000;
				tv_tm.tv_usec = tv_now.tv_usec +( iTmOuts%1000)*1000;

				while((tv_now.tv_sec<tv_tm.tv_sec) ||(tv_now.tv_sec==tv_tm.tv_sec &&tv_now.tv_usec<tv_tm.tv_usec)){
					gettimeofday(&tv_now,NULL);
					//int iRet=read(serialfd, serbuf+bufidx,sizeof(serbuf)-bufidx);
					int iRet=read(serialfd, serbuf+bufidx,1);
					if(iRet>0) {
						//APP_TRACE("iRet=%d", iRet);
						bufidx+=iRet;
						z=0;
						if(serbuf[bufidx-1]==0x16) {
							unsigned char crc0 = serbuf[bufidx-2];
							unsigned char crc1 = p101_sum_verify(serbuf+1,bufidx-4);
							if((serbuf[0]==0x68)&&(serbuf[3]==0x68)) {
								crc1 = p101_sum_verify(serbuf+4,bufidx-6);
							}else if(serbuf[0]==0x10) {
								crc1 = p101_sum_verify(serbuf+1,bufidx-3);
							}
							SMTGW_LOG(LOG_LEVEL_DEBUG,"crc0:%02x, crc1:%02x", crc0, crc1);
							if(crc0==crc1) {
								SMTGW_LOG(LOG_LEVEL_DEBUG,"Receive a complete packet!");
								break;
							}
						}
					}
					else {
						//APP_TRACE("read 0, z:%d", z);
						usleep(5000);
						z++;
						if(z>=30)
							break;
					}
					
				}
			
			}
			if(bufidx>0) {
				SMTGW_LOG(LOG_LEVEL_DEBUG,"<==serilal read %d bytes", bufidx);
				SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, bufidx, serbuf);
				p101_data_pkg_proc(p, serbuf, bufidx, linkaddr_len);
				bufidx = 0;
				memset(serbuf, 0, sizeof(serbuf));
			}
		}
		p101_state_process(p);
		
	}
error_out:

	return 0;
}


void *pro_101_master_hander(void *arg)
{
	plc_t *p = (plc_t *)arg;
	
	int chn = p->chn;
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s]chn%d enable", __func__, chn);
	while (1) {
		pro_101_master(p);
		sleep(3);
	}
}





