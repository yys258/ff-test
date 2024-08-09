#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>   
#include <errno.h> 
#include <pthread.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include <sys/types.h>
#include <termios.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <stdarg.h>

#include "timeout.h"
#include "common.h"
#include "list.h"

#define RESTBUFSIZE 65535
#define RESTBUFSIZE1 65535*10

unsigned char Coilsbuf[RESTBUFSIZE]="";
unsigned char Discbuf[RESTBUFSIZE]="";
unsigned char Holdbuf[RESTBUFSIZE*10]="";
unsigned char Inputbuf[RESTBUFSIZE*10]="";
unsigned short CoilsStartAddr = 1000;
unsigned short DiscStartAddr = 1000;
unsigned short HoldStartAddr = 3000;
unsigned short InputStartAddr = 1000;

unsigned short coilslen = 0;
unsigned short disclen = 0;
unsigned short inputlen = 0;
unsigned short holdlen = 0;



unsigned char modbus_datalist[40000]="";

typedef enum
{
    MB_ENOERR,                  /*!< no error. */
    MB_ENOREG,                  /*!< illegal register address. */
    MB_EINVAL,                  /*!< illegal argument. */
    MB_EPORTERR,                /*!< porting layer error. */
    MB_ENORES,                  /*!< insufficient resources. */
    MB_EIO,                     /*!< I/O error. */
    MB_EILLSTATE,               /*!< protocol stack in illegal state. */
    MB_ETIMEDOUT                /*!< timeout error occurred. */
} eMBErrorCode;

typedef enum
{
    MB_EX_NONE = 0x00,
    MB_EX_ILLEGAL_FUNCTION = 0x01,
    MB_EX_ILLEGAL_DATA_ADDRESS = 0x02,
    MB_EX_ILLEGAL_DATA_VALUE = 0x03,
    MB_EX_SLAVE_DEVICE_FAILURE = 0x04,
    MB_EX_ACKNOWLEDGE = 0x05,
    MB_EX_SLAVE_BUSY = 0x06,
    MB_EX_MEMORY_PARITY_ERROR = 0x08,
    MB_EX_GATEWAY_PATH_FAILED = 0x0A,
    MB_EX_GATEWAY_TGT_FAILED = 0x0B
} eMBException;
	
typedef struct mdbs_hd_s {
	unsigned char type;
	unsigned char devaddr;
	unsigned char func;
	unsigned char len;
	unsigned char mdbstcp_head[6];
}mdbs_hd_t;

unsigned char GetMdbsDataTimeout = 0;
void get_modbus_data_timeout(void *pargu)
{
	
	GetMdbsDataTimeout = 1;
}

void add_modbus_data_timer(void)
{
	GetMdbsDataTimeout = 0;
	
	struct timeval tv;

	tv.tv_sec = 5;
	tv.tv_usec = 0;

	untimeout(get_modbus_data_timeout, NULL);
	timeout(get_modbus_data_timeout, NULL, tv);
}

unsigned char ReportMdbsDataTimeout = 0;
void report_modbus_data_timeout(void *pargu)
{
	
	ReportMdbsDataTimeout = 1;
}

void init_report_data_timer(void)
{
	ReportMdbsDataTimeout = 0;
	
	struct timeval tv;

	tv.tv_sec = 5;
	tv.tv_usec = 0;

	untimeout(report_modbus_data_timeout, NULL);
	timeout(report_modbus_data_timeout, NULL, tv);
}

void add_report_data_timer(void)
{
	ReportMdbsDataTimeout = 0;
	
	struct timeval tv;

	tv.tv_sec = atoi(nvram_default_get("reportintv", "60"));
	tv.tv_usec = 0;

	if(tv.tv_sec == 0) {
		tv.tv_sec = 60*60*8;
	}

	untimeout(report_modbus_data_timeout, NULL);
	timeout(report_modbus_data_timeout, NULL, tv);
}

int pack_mdbs_data(unsigned char dev, unsigned char datatype, unsigned char *buf)
{
	int len = 0;
	unsigned char datalen = 0;
	unsigned char data[512]="";
	unsigned char strdata[512]="";
	buf[len++] = 0x0a;
	buf[len++] = 0x0a;
	buf[len++] = 0x00;
	buf[len++] = 0x01;

	if(datatype==0) {
		datalen = 3+228;
	}else if(datatype==1) {
		datalen = 3+3;
	}
	memcpy(buf+len, &datalen, 2);len+=2;

	buf[len++] = dev;
	

	unsigned char nvram_str[64]="";
	if(datatype==0) {
		buf[len++] = atoi(nvram_default_get("yc_func", "3"));
		buf[len++] = 228;
		
		sprintf(nvram_str, "yc_%d", dev);
		strcpy(strdata, nvram_safe_get(nvram_str));
	}else {
		buf[len++] = atoi(nvram_default_get("yx_func", "1"));
		buf[len++] = 0x03;
		sprintf(nvram_str, "yx_%d", dev);
		strcpy(strdata, nvram_safe_get(nvram_str));
	}
	str2hex(strdata, strlen(strdata), data);
	int l = datatype==1?3:228;
	memcpy(buf+len, data, l);len+= l;
	
	APP_DUMP_BUFFER(len, buf);

	return len;

	
}

void report_data_check(int fd)
{
	if(ReportMdbsDataTimeout==1) {
		unsigned char devaddrs[128]="";
		strcpy(devaddrs, nvram_safe_get("spa_addrs"));
		char *port = devaddrs;
		char *p;
		while(p = strsep(&port, ",")) {
			APP_TRACE("report data dev:%s", p);
			//spabus_cmd_proc(serialfd, chaid, p);
			unsigned char sendbuf[512]="";
			int len = pack_mdbs_data(atoi(p), 0, sendbuf);
			send(fd, sendbuf, len, 0);

			memset(sendbuf, 0, sizeof(sendbuf));
			usleep(500000);
			len = pack_mdbs_data(atoi(p), 1, sendbuf);
			send(fd, sendbuf, len, 0);
		}
		add_report_data_timer();
	}
}

unsigned char get_bit(unsigned char *buf,int bit)
{
	int byte_idx=0;
	unsigned char c = 0x00;
	int i = bit/8;
	byte_idx = bit%8;
	c= buf[i];
	unsigned char d = 1<<byte_idx;
	unsigned char ret = c&d;
	return ret>0?1:0;
	
}

void  set_bit(unsigned char *buf,int bit, unsigned char bitval)
{
	int byte_idx=0;
	unsigned char c;
	int i = bit/8;
	byte_idx = bit%8;
	c= buf[i];
	unsigned char d = 1<<byte_idx;

	if(bitval) {
		c |=d; 
		//APP_TRACE("set bit %d 1, d=%d", byte_idx, d);
	}else {
		c&=~d;
		//APP_TRACE("set bit %d 0, d=%d", byte_idx, d);
		
	}
	buf[i] = c;
	
	//APP_DUMP_BUFFER(10, buf);
	
}

int get_dibuf_val(unsigned char *buf, unsigned short baseaddr, unsigned short startaddr, unsigned short rgstcnt, unsigned char *retval)
{
	int ret = 0;
	unsigned short offset = startaddr - baseaddr;
	unsigned short tmpaddr = offset;
	int idx = 0;

	int cnt = (int)rgstcnt;

	//APP_TRACE("cnt=%d", cnt);
	while(cnt--) {
		unsigned char c = get_bit(buf, tmpaddr);tmpaddr++;
		//APP_TRACE("get bit c=%d", c);
		set_bit(retval, idx, c);idx++;
	}

	ret = idx/8+(idx%8==0?0:1);
	
	//APP_TRACE("ret=%d", ret);
	return ret;
}

void update_di_buf(unsigned char *dibuf, int idx, int offset)
{
}

void update_modbus_buf()
{
	char word[256]="";
	char *next, *wordlist;

	foreach(word, modbus_datalist, next) {
		char *port = word;
		char dataaddr[32]="";
		char dataname[64]="";
		char funcstr[32]="";
		char value[32]="";

		strcpy(dataaddr,strsep(&port,","));
		strcpy(dataname,strsep(&port,","));
		strcpy(funcstr,strsep(&port,","));

		unsigned char funcode = atoi(funcstr);
		unsigned char RegTmpBuf[512] = "";
		int ifaddr = atoi(dataaddr);

		unsigned char type, func;
		int num = get_dataname(dataname, dataaddr, RegTmpBuf, &type, &func);

		if(num>0) {
			if(funcode == 0x01) {
				int i = 0;

				set_bit(Coilsbuf,ifaddr-CoilsStartAddr, RegTmpBuf[0]);

			}
			if(funcode == 0x02) {
				set_bit(Discbuf,ifaddr-DiscStartAddr, RegTmpBuf[0]);
			}
			if(funcode == 0x03) {
				APP_TRACE("update offset:%d", ifaddr-HoldStartAddr);
				memcpy(&Holdbuf[ifaddr-HoldStartAddr], &RegTmpBuf[0], num);
			}
			if(funcode == 0x04) {
				memcpy(&Inputbuf[ifaddr-InputStartAddr], &RegTmpBuf[0], num);
			}
		}
	}
}

void update_data_timeout(int dbfd)
{
	if(GetMdbsDataTimeout) {
		//APP_TRACE("[%s]%d", __func__, __LINE__);
		update_modbus_buf();
		add_modbus_data_timer();
	}
}

int spabus_dev_add(unsigned char devaddr)
{

	spabus_dev_t *dev_elm;

	dev_elm = (spabus_dev_t *)malloc(sizeof(spabus_dev_t));
	dev_elm->devaddr = devaddr;
	memset(dev_elm->ycdata, 0, sizeof(dev_elm->ycdata));
	memset(dev_elm->yxdata, 0, sizeof(dev_elm->yxdata));

	list_add_tail(&dev_elm->dev_node, &spabus_dev);

	return 0;

}

int spabus_dev_init()
{
	INIT_LIST_HEAD(&spabus_dev);

	unsigned char devaddrs[128]="";
	strcpy(devaddrs, nvram_safe_get("spa_addrs"));
	char *port = devaddrs;
	char *p;
	while(p = strsep(&port, ",")) {
		spabus_dev_add(atoi(p));
	}

	return 0;
}

void spabus_data_updata()
{
	unsigned char devaddrs[128]="";
	strcpy(devaddrs, nvram_safe_get("spa_addrs"));
	char *port = devaddrs;
	char *p;
	while(p = strsep(&port, ",")) {
		spabus_dev_t *dev_elm;
		struct list_head *list;
		struct list_head *q;

		list_for_each_safe(list, q, &spabus_dev) {
			dev_elm = list_entry(list, spabus_dev_t, dev_node);
			if(dev_elm->devaddr==atoi(p)) {
				unsigned char strbuf[512]="";
				unsigned char nvramstr[64]="";
				sprintf("yc_%s",p);
				strcpy(strbuf, nvram_safe_get(nvramstr));
				str2hex(strbuf, strlen(strbuf), dev_elm->ycdata);
				memset(nvramstr, 0, sizeof(nvramstr));
				memset(strbuf, 0, sizeof(strbuf));
				strcpy(strbuf, nvram_safe_get(nvramstr));
				str2hex(strbuf, strlen(strbuf), dev_elm->yxdata);
			} 
		}
	}
}

int spabus_data_get_by_dev(unsigned char dev, unsigned char func, unsigned char *out)
{
	unsigned char strbuf[512]="";
	unsigned char nvramstr[64]="";
	
	if(func==0x01||func==0x02||func==atoi(nvram_default_get("yx_func", "1"))) {
		sprintf(nvramstr, "yx_%d", dev);
		strcpy(strbuf, nvram_safe_get(nvramstr));
		if(strlen(strbuf)==0) {
			return 0;
		}
		
		str2hex(strbuf, strlen(strbuf), out);
		
		return 3;
	}else if(func==0x03||func==0x04||func==atoi(nvram_default_get("yc_func", "3"))) {
		sprintf(nvramstr, "yc_%d", dev);
		strcpy(strbuf, nvram_safe_get(nvramstr));
		if(strlen(strbuf)==0) {
			return 0;
		}
		str2hex(strbuf, strlen(strbuf), out);
		return 228;
	}
}

int modbus_ack(int fd,  mdbs_hd_t *mdbs_hd, char *val, eMBErrorCode statcode)
{
	unsigned char buf[1024]="";
	int idx = 0, len_idx0=0, len_idx=0;

      if(mdbs_hd->type == DATA_PROTOCOL_MODBUS_TCP) {
		memcpy(&buf[idx], mdbs_hd->mdbstcp_head, 4);idx+=4;
		buf[idx]=0x00;len_idx0=idx;idx++;
		buf[idx]=0x00;len_idx = idx;idx++;
		
	}
	buf[idx]=mdbs_hd->devaddr;idx++;
	if(statcode != MB_EX_NONE) {
		buf[idx]=mdbs_hd->func+0x80;idx++;
		buf[idx]=statcode;idx++;
	} else {
		buf[idx]=mdbs_hd->func;idx++;
		buf[idx]=mdbs_hd->len;idx++;
		memcpy(&buf[idx], val, mdbs_hd->len);idx+=mdbs_hd->len;
	}
	if(mdbs_hd->type == DATA_PROTOCOL_MODBUS_RTU) {
		unsigned short usCRC16 = usMBCRC16( ( unsigned char * ) buf, idx );
		buf[idx] = ( unsigned char )( usCRC16 & 0xFF );idx++;
		buf[idx] = ( unsigned char )( usCRC16 >> 8 );idx++;
		write(fd, buf, idx);
	} else if(mdbs_hd->type == DATA_PROTOCOL_MODBUS_TCP) {
		buf[len_idx0] = (idx-6)/256;
		buf[len_idx] = (idx-6)%256;
		send(fd, buf, idx, 0);
	}
	APP_TRACE("==>send to master:");
	APP_DUMP_BUFFER(idx, buf);
	return idx;
	
}


void modbus_tcp_pkg_proc(int skfd, int chn, unsigned char *buf, int len)
{
	APP_DUMP_BUFFER(len, buf);

	char *p = &buf[6];
	int idx = 0;

	unsigned char devaddr = p[idx];idx++;
	unsigned char func = p[idx];idx++;

	unsigned short startaddr = 0;
	unsigned short rgstcnt = 0;

	memcpy(&startaddr, &p[idx], 2); idx+=2;
	memcpy(&rgstcnt, &p[idx], 2); idx+=2;

	startaddr = htons(startaddr);
	rgstcnt = htons(rgstcnt);

	mdbs_hd_t mdbs_hd;

	eMBException statcode = MB_EX_NONE;
	memcpy(mdbs_hd.mdbstcp_head, buf, 6);
	mdbs_hd.devaddr = devaddr;
	mdbs_hd.func = func;
	mdbs_hd.type = DATA_PROTOCOL_MODBUS_TCP;

	unsigned char val[512] = "";
	int idx1 = 0;

	APP_TRACE("devaddr:%d, func:%d, startaddr:%d,rgstcnt:%d", devaddr, func,startaddr, rgstcnt);

	unsigned char mydevaddr = atoi(get_nvram_param("datasvr_sladdr"));

	/*if(mydevaddr != devaddr) {
		APP_TRACE("devaddr err!, datasvr_sladdr%d:%d", chn, mydevaddr);
		return;
	}*/

	
	if(func == 0x01||func==atoi(nvram_default_get("yx_func", "1"))) {
		
		if(startaddr<CoilsStartAddr) {
			statcode = MB_EX_ILLEGAL_DATA_ADDRESS;
		}else if(startaddr>=CoilsStartAddr+RESTBUFSIZE) {
			statcode = MB_EX_ILLEGAL_DATA_ADDRESS;
		}else {
			unsigned char Coilsbuf[512]="";
			
			int ret = spabus_data_get_by_dev(devaddr, func, Coilsbuf);
			if(ret==0) {
				APP_TRACE("devaddr err!");
				return;
			}
			idx1 = get_dibuf_val(Coilsbuf, CoilsStartAddr, startaddr, rgstcnt, val);
			APP_TRACE("idx1=%d", idx1);
			APP_DUMP_BUFFER(idx1, val);
			mdbs_hd.len = idx1;
			
		}
		modbus_ack(skfd, &mdbs_hd, val, statcode);
	}
	else if(func == 0x02) {
		if(startaddr<DiscStartAddr) {
			statcode = MB_EX_ILLEGAL_DATA_ADDRESS;
		}else if(startaddr>=DiscStartAddr+RESTBUFSIZE) {
			statcode = MB_EX_ILLEGAL_DATA_ADDRESS;
		}else {
			idx1 = get_dibuf_val(Discbuf, DiscStartAddr, startaddr, rgstcnt, val);
			APP_TRACE("idx1=%d", idx1);
			APP_DUMP_BUFFER(idx1, val);
			mdbs_hd.len = idx1;
			
		}
		modbus_ack(skfd, &mdbs_hd, val, statcode);
	}
	else if(func == 0x03||func==atoi(nvram_default_get("yc_func", "3"))) {
		idx1 = rgstcnt*2;
		if(startaddr<HoldStartAddr) {
			statcode = MB_EX_ILLEGAL_DATA_ADDRESS;
		} else if(startaddr>=HoldStartAddr+RESTBUFSIZE1) {
			statcode = MB_EX_ILLEGAL_DATA_ADDRESS;
		}
		else {
			unsigned char Holdbuf[512]="";
			int ret = spabus_data_get_by_dev(devaddr, func, Holdbuf);
			if(ret==0) {
				APP_TRACE("devaddr err!");
				return;
			}
			char *p = &Holdbuf[(startaddr - HoldStartAddr)*2];
			memcpy(val, p, idx1);
			mdbs_hd.len = idx1;
			APP_DUMP_BUFFER(idx1, val);
		}
		modbus_ack(skfd, &mdbs_hd, val, statcode);
		
	}else if(func == 0x04) {
		idx1 = rgstcnt*2;
		if(startaddr<InputStartAddr) {
			statcode = MB_EX_ILLEGAL_DATA_ADDRESS;
		} else if(startaddr>=InputStartAddr+RESTBUFSIZE1) {
			statcode = MB_EX_ILLEGAL_DATA_ADDRESS;
		}
		else {
			char *p = &Inputbuf[(startaddr - InputStartAddr)*2];
			memcpy(val, p, idx1);
			mdbs_hd.len = idx1;
			APP_DUMP_BUFFER(idx1, val);
		}
		modbus_ack(skfd, &mdbs_hd, val, statcode);
		
	}
}


void modbus_tcp_pkg_parser(int skfd, int chn, unsigned char *buf, int len)
{
	int i = 0;

	while(i<len) {
		int pkglen = buf[i+5];
		APP_TRACE("len=%d,channel:%d", pkglen, chn);
		if(pkglen>0) {
			modbus_tcp_pkg_proc(skfd, chn, &buf[i], pkglen+6);
			i+=pkglen+6;
		}else {
			i++;
		}
	}
}

void modbus_tcp_slave_proc(int chn)
{
	APP_TRACE("start mdbstcp slave channel:%d", chn);
#define BUF_SIZE 1450
	fd_set master;
	fd_set read_fds;

	unsigned char szSndBuf[BUF_SIZE]="";

	int listener = -1, dbfd = -1,clisock, newfd;
	int yes = 1;	
	int addrlen,fdmax;


	struct sockaddr_in serveraddr;
	struct sockaddr_in clientaddr;

	int i, j;	
	struct timeval timeo;
	int iCount;

	struct timeval tv;

	//DiStartAddr = atoi(nvram_get_dpu100("yx_start_addr", chn));
	//AiStartAddr = atoi(nvram_get_dpu100("yc_start_addr", chn));
	
	int tcpport;
	char ip[64]="";
	int proto = atoi(get_nvram_param("portsel", chn));
	if(proto == 1) {
	 strcpy(ip, get_nvram_param("remoteip", chn));
	 nvram_set("remoteip", ip);
	 tcpport = atoi(get_nvram_param("remote_port", chn));
	 nvram_set("remote_port", get_nvram_param("remote_port", chn));
	} else {
		tcpport = atoi(get_nvram_param("listen_port", chn));
	}
	
	FD_ZERO(&master);	
	FD_ZERO(&read_fds);

	init_report_data_timer();

	

	if(proto == 2) {
		sysprintf("iptables -D INPUT  -p tcp --dport %d -j ACCEPT", tcpport);
		sysprintf("iptables -I INPUT  -p tcp --dport %d -j ACCEPT", tcpport);
		
		if((listener = socket(AF_INET, SOCK_STREAM, 0)) == -1)
		{		
			APP_TRACE("Server-socket() error lol!\n");			
			goto tcpsvr_error_out;		
		}	
		APP_TRACE("Server-socket() is OK...\n");		
		if(setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) == -1)		
		{		
			APP_TRACE("Server-setsockopt() error lol!\n");		
			goto tcpsvr_error_out;		
		}
		set_keepalive(listener);
		APP_TRACE("Server-setsockopt() is OK...\n");

		serveraddr.sin_family = AF_INET;	
		serveraddr.sin_addr.s_addr = INADDR_ANY;	

		serveraddr.sin_port = htons(tcpport);



		memset(&(serveraddr.sin_zero), '\0', 8);
		if(bind(listener, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1)
		{
			APP_TRACE("Server-bind() error lol!");
			goto tcpsvr_error_out;		
		}
		APP_TRACE("Server-bind() is OK...\n");
		
		if(listen(listener, 10) == -1)		
		{		
			APP_TRACE("Server-listen() error lol!\n");
			goto tcpsvr_error_out;		
		}
		
	        APP_TRACE("Server-listen() is OK...\n");
		
		FD_SET(listener, &master);	
		fdmax = listener; 

	}
	else if(proto == 1) {
		while(1) {
			clisock = connect_server(ip, tcpport);
			if(clisock>0) 
				break;
			sleep(5);
		}
		APP_TRACE("[%s](%d)newfd=%d",__func__, __LINE__,clisock);
		FD_SET(clisock, &read_fds);	
		fdmax = clisock; 

	}

	iCount=0;

	add_modbus_data_timer();
	for(;;)
	{ 
		/* copy it */
		if(proto == 2) {
			read_fds = master;
		}else {
			FD_ZERO(&read_fds);
			if(clisock>0) {
				FD_SET(clisock, &read_fds);	
				fdmax = clisock; 
			}
			newfd = clisock;
			
		}
		
		if(select(fdmax+1, &read_fds, NULL, NULL, timeleft(&timeo)) <0 )			
		{	

			APP_TRACE("select err");
			goto tcpsvr_error_out;

		}
		
		calltimeout();
		update_data_timeout(dbfd);

		report_data_check(clisock);
		
		if(proto == 2) {
			for(i = 0; i <= fdmax; i++)			
			{	

				if(i==dbfd) continue;
				
				if(FD_ISSET(i, &read_fds))				
				{ 
					if(i == listener)					
					{				
										
						addrlen = sizeof(clientaddr);
						APP_TRACE("[%s](%d)", __func__, __LINE__);
						if((newfd = accept(listener, (struct sockaddr *)&clientaddr, (socklen_t *)&addrlen)) == -1)						
						{						
							APP_TRACE("Server-accept() error lol!\n");						
							goto tcpsvr_error_out;
						}	

						else						
						{

							APP_TRACE("Server-accept() is OK...\n");	
							
							set_keepalive(newfd);
							FD_SET(newfd, &master); /* add to master set */						
							if(newfd > fdmax)							
							{ 						
								fdmax = newfd;					
							}		

							APP_TRACE(" New connection from %s on socket %d\n", inet_ntoa(clientaddr.sin_addr), newfd);

						}
					}

					else

					{
						int nbytes;
						if((nbytes = recv(i, szSndBuf, sizeof(szSndBuf), 0)) <= 0)
						{						
							if(nbytes == 0)		
							{
								/* connection closed */							
								APP_TRACE("\nsocket %d hung up\n", i);	
								
							}
							else	 				
								APP_TRACE("recv() error lol!\n");	
								
							/* close it... */						
							close(i);	

							/* remove from master set */						
							FD_CLR(i, &master);	
							if(i == newfd)
								newfd = -1;


							//goto tcpsvr_error_out;
								
						}					
						else			
						{	
								char connstat[64]="";
								sprintf(connstat,"connstat%d",chn);
								if(!nvram_match(connstat,"1")) {
									nvram_set(connstat,"1");
								}
								APP_TRACE("recv tcp client:%d bytes\n", nbytes);
								//APP_DUMP_BUFFER(nbytes, szSndBuf);
								modbus_tcp_pkg_parser(i, chn, szSndBuf, nbytes);
								memset(szSndBuf, 0, sizeof(szSndBuf));
						}					
					}
					
				}
			}
		}
		else if(proto == 1) {
			if(FD_ISSET(clisock, &read_fds)){
				  	int nbytes;
					if((nbytes=recv(clisock,szSndBuf,sizeof(szSndBuf),0))==-1)
					{

							APP_TRACE("sock rcv err,no %x\n",errno);
							if(errno!=EAGAIN)
							{

								APP_TRACE("sockfd recv err\n");								
								goto tcpsvr_error_out;

							}

					}
					else if(nbytes>0)
					{

						APP_TRACE("recv %d bytes from net\n",nbytes);
						APP_DUMP_BUFFER(nbytes, szSndBuf);
						char connstat[64]="";
						sprintf(connstat,"connstat%d",chn);
						if(!nvram_match(connstat,"1")) {
							nvram_set(connstat,"1");
						}
						modbus_tcp_pkg_parser(clisock, chn,szSndBuf, nbytes);
						memset(szSndBuf, 0, sizeof(szSndBuf));

					}
					else
					{
						APP_TRACE("conn was closed\n");
						goto tcpsvr_error_out;

					}	

				}
			
		}

	}
tcpsvr_error_out:
	if(proto == 2) {
		for(j = 0; j <= fdmax; j++)
		{	
			if(FD_ISSET(j, &master)) 								
			{
				if(j==listener)
					listener=-1;
				close(j);								
			}	
		}
		if(listener>0)
		{
			close(listener);
			listener=-1;
		}
		if(newfd > 0)
		{
			close(newfd);
			newfd = -1;
		}

	}
}


void start_modbus_services(int chn, int proto)
{
	//CoilsStartAddr = atoi(get_nvram_param("coils_addr", chn));
	DiscStartAddr = atoi(get_nvram_param("disc_addr", chn));
	//HoldStartAddr = atoi(get_nvram_param("hold_addr", chn));
	InputStartAddr = atoi(get_nvram_param("input_addr", chn));

	char data_ctrl[64]="";
	
	sprintf(data_ctrl,"mdbs_data_ctrl%d",chn);

	char *wordlist = nvram_safe_get(data_ctrl);
	strcpy(modbus_datalist, wordlist);
	
	switch(proto){
		case DATA_PROTOCOL_MODBUS_ASCII:
		case DATA_PROTOCOL_MODBUS_RTU:
		{
			break;
		}
		case DATA_PROTOCOL_MODBUS_TCP:
		{	modbus_tcp_slave_proc(chn);
			break;
		}
	}
}

