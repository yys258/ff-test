#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>

#include "common.h"


unsigned char SpabusAcqTimeout = 0;

void spabus_acq_timeout(void *pargu)
{
	SpabusAcqTimeout=1;
}

unsigned char SpabusWriteTimeout = 0;
void spabus_write_timeout(void *pargu)
{
	SpabusWriteTimeout=1;
}

void add_spabus_write_timer()
{
	SpabusWriteTimeout = 0;
	struct timeval timeo, tv;
	tv.tv_sec=1;
	tv.tv_usec=0;
	untimeout(spabus_write_timeout,NULL);
	timeout(spabus_write_timeout,NULL,tv);
}

void spabus_write_check(int fd, int chaid)
{
	if(SpabusWriteTimeout) {

		add_spabus_write_timer();
	}
}

unsigned char checksum(unsigned char *pMsg, unsigned char len)
{
    unsigned char result = 0;
    while (len--)
    {
        result ^= *pMsg++;
    }
    return result;
}

void get_checksum(unsigned char *pMsg, unsigned char len, unsigned char *out)
{
	unsigned char rust = checksum(pMsg, len);
	hex2str(&rust, 1, out);
}

int data_conversion(unsigned char datatype, unsigned char *org, unsigned char *out)
{
	if(datatype==1) {
		unsigned char data = atoi(org);
		out[0] = data;
		return 1;
	}else if(datatype==2||datatype==3){
		short data = atoi(org);
		memcpy(out, &data, 2);
		return 2;
	}else if(datatype==4||datatype==5){
		int data = atoi(org);
		memcpy(out, &data, 4);
		return 4;
	}else if(datatype==6){
		//APP_TRACE("org:%s\n", org);
		float data = (double)atof(org);
		APP_TRACE("flt:%f\n", data);
		long int a, *b = (long int*)&data;
		a = *b;
		a = htonl(a);
		memcpy(out, &a, 4);
		return 4;
	}
}

int spabus_data_extract(unsigned char *dataname, unsigned char msgtype, unsigned char datatype, char *buf, int len, unsigned char *hexbuf)
{
	//lf<23D:5E2/5E4:CCcrlf
	//lf < n T : x x x x / x x & crlf x x / x x x : C C cr £ü £ü ¼ÌÐø×Ö·û 

	unsigned char databuf[512]="";
	//unsigned char hexbuf[512]="";
	int idx = 0, ret;

	char *p = strstr(buf, "D:");
	char *p0;
	
	if(p==NULL) return;
	p+=strlen("D:");
	p0 = p;

	char *p1 = strstr(p0, ":");
	if(p1==NULL) return;

	strncpy(databuf, p0, p1-p0);

	APP_TRACE("data=%s", databuf);

	char *port = databuf;
	//strcpy(dataname, strsep(&port, ","));
	char *p2 = strsep(&port, "/");
	while(p2) {
		char *p3 = strstr(p2,"&\r\n");
		if(!p3) {
			APP_TRACE("%s\n",p2);
			ret = data_conversion(datatype, p2, &hexbuf[idx]);idx+=ret;
		}else {
			//char *p22 = p2;
			unsigned char tmp[64]="";
			strncpy(tmp, p2, p3-p2);
			APP_TRACE("%s\n",tmp);
			ret = data_conversion(datatype, tmp, &hexbuf[idx]);idx+=ret;
			p3+=strlen("&\r\n");
			APP_TRACE("%s\n",p3);
			ret = data_conversion(datatype, p3, &hexbuf[idx]);idx+=ret;
		}
		p2 = strsep(&port, "/");
	}
	
	APP_DUMP_BUFFER(idx, hexbuf);

	return idx;
}

int spabus_cmd_write(int fd,char *szCmdBuf, int cmdlen, unsigned char *szRespBuf,int iMaxRespLen,int iTmOut)
{
	int j,iRet, ret, i = 0;
	time_t tm_cur,tm_end;
	unsigned char crc, crc_rcev;
	struct timeval tv_tm, tv_now;

	int iTmOuts = iTmOut;
	
	errno=0;
	if(iMaxRespLen==0)		//not allowd
		return 0;
	
	write(fd, szCmdBuf, cmdlen);
	APP_TRACE("[%s]write %d bytes",__func__, cmdlen);
	APP_TRACE("%s", szCmdBuf);
	//APP_DUMP_BUFFER(cmdlen, szCmdBuf);
	usleep(20000);

	j=0;

	//APP_TRACE("iTmOut=%d ms", iTmOuts);
	gettimeofday(&tv_now,NULL);
	tv_tm.tv_sec = tv_now.tv_sec+iTmOuts/1000;
	tv_tm.tv_usec = tv_now.tv_usec +( iTmOuts%1000)*1000;

	while((tv_now.tv_sec<tv_tm.tv_sec)
			||
			(tv_now.tv_sec==tv_tm.tv_sec
			 &&
			 tv_now.tv_usec<tv_tm.tv_usec)
			 )
	{
		gettimeofday(&tv_now,NULL);
		errno=0;
		iRet=read(fd,szRespBuf+j,iMaxRespLen);
		//APP_TRACE("[%s]read %d",__func__, iRet);
		if(iRet<0)
		{
			if(!(errno == EINTR || errno == EAGAIN))//EAGAIN:Resource temporarily unavailable
			{	
				APP_TRACE("read err!");
				goto write_fail;
			}
			else
				usleep(10000);
		}
		else if(iRet>0)
		{	
			j+=iRet;
			
			if(j>5&&strstr(szRespBuf, "\r\n")&&szRespBuf[j-4]==':') {
				crc = checksum(szRespBuf, j - 2);
				return j;
				/*crc_rcev = szRespBuf[j-2];
				if (crc == crc_rcev) {
					APP_TRACE("recv Complete packet");
					return j;	
				}else {
					crc = htons(crc);
					if (crc == crc_rcev) {
						APP_TRACE("recv Complete packet!!!");
						return j;	
					}
				}*/
			}
			
			if(j>=iMaxRespLen)
			{
                     		return j;
			}			
		}
		else
		{
			continue;
		}
	}

	return j;

write_fail:
	close(fd);
	return -1;
}


int get_data_cnt(unsigned char *data)
{
	if(strlen(data)==0) return 0;
	char *p, *p0 = data;
	char st[10]="", ed[10]="";
	if(p=strstr(data, "/")) {
		strncpy(st, p0, p-p0);
		p+=strlen("/");
		strcpy(ed, p);
		//APP_TRACE("p1:%s\n", st);
		//APP_TRACE("p2:%s\n", ed);
		return atoi(ed)-atoi(st)+1;
	}else {
		return 1;
	}
}

void  spabus_set_bit(unsigned char *buf,int bit, unsigned char bitval)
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

int spabus_cmd_proc(int fd, int chaid, unsigned char *devaddr)
{
	char wordlist[40000]="";
	char spabus_cmd[64]="";
	char spabus_cmd_count[64]="";
	unsigned char buf[128] = "";
	unsigned char ycbuf[512] = "";
	unsigned char yxbuf[512] = "";
	int ycidx = 0, yxidx=0;

	sprintf(spabus_cmd, "spabus_cmd%d", chaid);
	sprintf(spabus_cmd_count, "spabus_cmd_count%d", chaid);

	char word[256] = {0};
	char * next;

	int retrns = atoi(nvram_default_get("trnstimeout", "1"));

	strcpy(wordlist, nvram_safe_get(spabus_cmd));
	if(strlen(wordlist)==0) return 0;

	int yc_len = 0, yx_len=0;

	foreach(word, wordlist, next) {
		
		unsigned char dataname[64]="";
		unsigned char staaddr[10]="";//no use
		unsigned char msgtyp[10]="";
		unsigned char chnid[20]="";
		unsigned char datacategory[10]="";
		unsigned char datanum[20]="";
		unsigned char datatype[20]="";

		char *port = word;
		strcpy(dataname, strsep(&port, ","));
		strcpy(staaddr, strsep(&port, ","));
		strcpy(msgtyp, strsep(&port, ","));
		strcpy(chnid, strsep(&port, ","));
		strcpy(datacategory, strsep(&port, ","));
		strcpy(datanum, strsep(&port, ","));
		strcpy(datatype, strsep(&port, ","));

		
		int idx = 0, ret = 0, datacnt=0;
		memset(buf, 0, sizeof(buf));
		buf[idx] = '>';idx++;
		ret = sprintf(buf+idx, devaddr);idx+=ret;
		buf[idx] = msgtyp[0];idx++;
		ret = sprintf(buf+idx, chnid);idx+=ret;
		buf[idx] = datacategory[0];idx++;
		ret = sprintf(buf+idx, datanum);idx+=ret;
		buf[idx] = ':';idx++;
		unsigned char chcksum[2]="";
		get_checksum(buf, idx, chcksum);
		//APP_TRACE("chcksum=%s", chcksum);
		memcpy(buf+idx, chcksum,2);idx+=2;
		buf[idx] = 0x0d;idx++;

		datacnt = get_data_cnt(datanum);
		APP_TRACE("datacnt:%d", datacnt);

		unsigned char szRespBuf[1024]="";
		int recvlen = spabus_cmd_write(fd, buf, idx, szRespBuf, 1024, retrns);
		if(recvlen>0) {
			APP_TRACE("recv(%d):%s", recvlen, szRespBuf);
			unsigned char hexbuf[512]="";
			int ret = spabus_data_extract(dataname, datacategory, atoi(datatype), szRespBuf, recvlen,hexbuf);
			if(ret>0) {
				if(!strcmp(datacategory, "O")) {
					int i;
					for(i=0;i<ret;i++) {
						spabus_set_bit(yxbuf, yx_len+i, hexbuf[i]);
					}
				}else {
					memcpy(ycbuf+ycidx, hexbuf, ret);
				}
				//ycidx+=ret;
			}else {
				
			}
		}

		if(!strcmp(datacategory, "O")) {
			yx_len+=datacnt;
			yxidx = yx_len/8+(yx_len%8?1:0);
			APP_TRACE("yxidx:%d", yxidx);
		}else {
			yc_len+=datacnt;
			ycidx += datacnt*4;
			APP_TRACE("ycidx:%d", ycidx);
		}
		
		

		
	}

	unsigned char ycstrbuf[1024]="";
	unsigned char yxstrbuf[128]="";

	hex2str(ycbuf, ycidx, ycstrbuf);
	hex2str(yxbuf, yxidx, yxstrbuf);

	unsigned char nvram_str[64]="";
	sprintf(nvram_str, "yc_%s", devaddr);
	nvram_set(nvram_str, ycstrbuf);
	//APP_TRACE("%s=%s", nvram_str, ycstrbuf);

	sprintf(nvram_str, "yx_%s", devaddr);
	nvram_set(nvram_str, yxstrbuf);
	
	
	APP_TRACE("yc_len:%d, ycidx:%d, yx_len:%d", yc_len, ycidx, yx_len);
	APP_TRACE("yc dump:");
	APP_DUMP_BUFFER(ycidx, ycbuf);
	APP_TRACE("yx dump:");
	APP_DUMP_BUFFER(yxidx, yxbuf);
	
	
}


void spabus_master(int chaid, int wkmod)
{
	int serialfd = -1;
	int iMaxFd;
	char svr[128]="";
	int port;
	fd_set read_sets;
	int iSelectRet;
	struct timeval timeo, tv;
	char recvbuf[1430] = "";
	int iRet = 0;
	char port_str[20] ="";
	int iCount = 0;
	int nZeroErrCnt = 0;
	int acqintv = atoi(nvram_safe_get("pollintv"));
	

	if(acqintv==0)
		acqintv = 10;

	com_param_t param;
	get_com_param(chaid, &param, ACQ);


	char szDevice[64]="";
	if(param.comidx==8) {
		sprintf( szDevice, "/dev/ttyS1");
	} else {
		sprintf( szDevice, "/dev/ttyUSB%d", param.comidx);
	}

	APP_TRACE("Use %s", szDevice);
	serialfd = open_port(szDevice);
    	if(serialfd < 0)
	{
		APP_TRACE("port open error");
        	
	}
	
	if(0==p101_setup_com(serialfd,param.speed,param.databits,param.stopbits,param.parity,param.flowctrl))
	{
		APP_TRACE("setup COM1 err");

	}
        APP_TRACE("COM1 Open ok");
		
	SpabusAcqTimeout = 0;
	tv.tv_sec=5;
	tv.tv_usec=0;
	untimeout(spabus_acq_timeout,NULL);
	timeout(spabus_acq_timeout,NULL,tv);

	add_spabus_write_timer();

	int acqidx = 0x00;
	nvram_unset("xmlread");
	nvram_set("xml","write");
	int count = 0;
	while (1) {

		usleep(2000);
		calltimeout();
		spabus_write_check(serialfd, chaid);
		
		if (SpabusAcqTimeout == 1) {
			unsigned char devaddrs[128]="";
			char spa_addrs[32]="";
			sprintf(spa_addrs, "spa_addrs%d", chaid);
			strcpy(devaddrs, nvram_safe_get(spa_addrs));
			char *port = devaddrs;
			char *p;
			while(p = strsep(&port, ",")) {
				APP_TRACE("spabus process dev:%s", p);
				spabus_cmd_proc(serialfd, chaid, p);
			}
			APP_TRACE("###########:spabus cmd loop!!!");
			SpabusAcqTimeout = 0;
			
			tv.tv_sec=acqintv/1000;
			tv.tv_usec=(acqintv%1000)*1000;
			untimeout(spabus_acq_timeout,NULL);
			timeout(spabus_acq_timeout,NULL,tv);
			char connstat[64]="";
			sprintf(connstat,"connstat%d",chaid);
			if(!nvram_match(connstat,"1")) {
				nvram_set(connstat,"1");
			}
				
			
		}
	}
}


void spabus_services(int chn)
{
	APP_TRACE("start spabus services");
	spabus_master(chn, 0);
}

