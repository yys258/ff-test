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
#include <sys/stat.h>
#include<sys/types.h>
#include<fcntl.h>

#include "timeout.h"
#include "mbport.h"
#include "port.h"
#include "mbcrc.h"
#include "common.h"

#define FILE_NAME "/tmp/root/dat.xml"


typedef struct modbus_stuct {
	unsigned char addr;
	unsigned char func;
	unsigned short staraddr;
	unsigned short num;
}modbus_stuct_t;

modbus_stuct_t modbus_stuct[5];

unsigned char AcqTimeout = 0;
unsigned char SerialDataAcqTimeout = 0;
unsigned char sladdr = 1;
unsigned char WriteTimeout = 0;

char wordlist[40000]="";
void mdbs_data_cpy()
{
	char addr_ctrl[64]="";
	sprintf(addr_ctrl,"addr_ctrl");
	//APP_TRACE("addr_ctrl=%s", addr_ctrl );
	strcpy(wordlist, nvram_safe_get(addr_ctrl));
}

void acq_timeout(void *pargu)
{
//  APP_TRACE("call register_timeout");
	AcqTimeout=1;
}

void Write_Timeout(void *pargu)
{
	WriteTimeout = 1;
}

void add_WriteTimeout_timer()
{
	WriteTimeout = 0;
	struct timeval timeo, tv;
	tv.tv_sec=1;
	tv.tv_usec=0;
	untimeout(Write_Timeout,NULL);
	timeout(Write_Timeout,NULL,tv);
}

void serial_date_timeout(void *pargu)
{
//  APP_TRACE("call register_timeout");
	SerialDataAcqTimeout=1;
}
int send_ascii_data(int fd, char *buf, int len, char *dataname, int filefd)
{
	int idx = 0;
	char ascbuf[1024] ="";
	char szRespBuf[1024]="";
	ascbuf[idx] = ':';idx++;
	int i;
	UCHAR           ucByte;
	for (i=0;i<len;i++) {
		ucByte = prvucMBBIN2CHAR( ( UCHAR )( (buf[i]&0xff) >> 4 ) );
		ascbuf[idx] = ucByte;idx++;
		ucByte = prvucMBBIN2CHAR( ( UCHAR )( (buf[i]&0xff) & 0x0F) );
		ascbuf[idx] = ucByte;idx++;
	}
	ascbuf[idx] = '\r';idx++;
	ascbuf[idx] = '\n';idx++;
	//write(fd,ascbuf,idx);
	int recvlen = modbus_data_write(fd,ascbuf,idx,szRespBuf,1024,1);
	if(recvlen>2) {
		APP_DUMP_BUFFER(recvlen, szRespBuf);
		return recvlen;
	} else {
		return -1;
	}
}

int modbus_cmd_write(int fd,char *szCmdBuf, int cmdlen, unsigned char *szRespBuf,int iMaxRespLen,int iTmOut,int expect_len)
{
	int j,iRet, ret, i = 0;
	time_t tm_cur,tm_end;
	unsigned short crc, crc_rcev;
	struct timeval tv_tm, tv_now;

	int iTmOuts = iTmOut;
	
	errno=0;
	if(iMaxRespLen==0)		//not allowd
		return 0;
	
	write(fd, szCmdBuf, cmdlen);
	APP_TRACE("[%s]write %d bytes",__func__, cmdlen);
	APP_DUMP_BUFFER(cmdlen, szCmdBuf);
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
				//goto write_fail;
			}
			else
				usleep(10000);
		}
		else if(iRet>0)
		{	
			j+=iRet;
			//APP_TRACE("len=%d, expect_len=%d", j, expect_len);
			if(expect_len==j) {
				crc = usMBCRC16(szRespBuf, j - 2);
				memcpy(&crc_rcev, &szRespBuf[j -2], 2);
				if (crc == crc_rcev) {
					APP_TRACE("recv Complete packet");
					return j;	
				}else {
					crc = htons(crc);
					if (crc == crc_rcev) {
						APP_TRACE("recv Complete packet!!!");
						return j;	
					}
				}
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
	//close(fd);
	return -1;
}


int modbus_cmd_write_1(int fd,unsigned char *szCmdBuf, int cmdlen, unsigned char *szRespBuf,int iTmOut,unsigned char *retcode)
{
	int j,iRet, ret, i = 0;
	time_t tm_cur,tm_end;
	unsigned short crc, crc_rcev;
	struct timeval tv_tm, tv_now;

	int iTmOuts = iTmOut;
	
	errno=0;

	int step = 0, expect_len = 0;

	
	write(fd, szCmdBuf, cmdlen);
	APP_TRACE("[%s]write %d bytes",__func__, cmdlen);
	APP_DUMP_BUFFER(cmdlen, szCmdBuf);
	usleep(20000);

	unsigned char devaddr = szCmdBuf[0];
	unsigned char funcode = szCmdBuf[1];

	//APP_TRACE("[%s](%d)", __func__, __LINE__);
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
		unsigned char ch;
		iRet=read(fd,&ch,1);
		if(iRet<0)
		{
			if(!(errno == EINTR || errno == EAGAIN))//EAGAIN:Resource temporarily unavailable
			{	
				APP_TRACE("read err!");
				//goto write_fail;
			}
			else
				usleep(10000);
		}
		else if(iRet>0)
		{	
			if(step == 0) {
				if(ch != devaddr) {
					APP_TRACE("devaddr no match");
				}else {
					szRespBuf[j++] = ch;
					step++;
				}
				//APP_TRACE("[%s](%d)", __func__, __LINE__);
			}else if(step==1) {
				if(ch != funcode) {
					if(funcode==(ch-0x80)) {
						szRespBuf[j++] = ch;
						expect_len = 5;
						APP_TRACE("[%s](%d)expect_len:%d", __func__, __LINE__, expect_len);
						step++;
					}else {
						APP_TRACE("funcode no match");
					}
				}else {
					szRespBuf[j++] = ch;
					step++;
				}
				//APP_TRACE("[%s](%d)", __func__, __LINE__);
			}else if(step==2) {
				if(expect_len==0) {
					expect_len = ch+5;
					szRespBuf[j++] = ch;
					if(ch>72) {
						APP_TRACE("length too long");
						continue;
					}
				}else {
					szRespBuf[j++] = ch;
				}
				step++;
				APP_TRACE("[%s](%d)expect_len:%d", __func__, __LINE__, expect_len);
			}else {
				szRespBuf[j++] = ch;
				if(j==expect_len) {
					//APP_TRACE("[%s](%d)", __func__, __LINE__);
					crc = usMBCRC16(szRespBuf, j - 2);
					APP_TRACE("recvlen=%d, crc=%04x",j, crc);
					memcpy(&crc_rcev, &szRespBuf[j -2], 2);
					if (crc == crc_rcev) {
						APP_TRACE("recv Complete packet!");
						*retcode = 1;
						return j;	
					}else {
						crc = htons(crc);
						if (crc == crc_rcev) {
							*retcode = 1;
							APP_TRACE("mdbs rtu recv Complete packet!!");
							return j;	
						}
					}
				}
			}

		}else {
			continue;
		}
		
	}

	return j;

write_fail:
	//close(fd);
	return -1;
}



int modbus_data_write(int fd,char *szCmdBuf, int cmdlen, unsigned char *szRespBuf,int iMaxRespLen,int iTmOut)
{
	int j,iRet, ret, i = 0;
	time_t tm_cur,tm_end;
	unsigned short crc, crc_rcev;
	struct timeval tv_tm, tv_now;

	int iTmOuts = iTmOut;
	
	errno=0;
	if(iMaxRespLen==0)		//not allowd
		return 0;
	
	write(fd, szCmdBuf, cmdlen);
	APP_TRACE("[%s]write %d bytes, fd=%d",__func__, cmdlen, fd);
	APP_DUMP_BUFFER(cmdlen, szCmdBuf);
	//usleep(10000);
	//sleep(1);
	j=0;

	APP_TRACE("iTmOut=%d ms", iTmOuts);
	gettimeofday(&tv_now,NULL);
	tv_tm.tv_sec = tv_now.tv_sec+iTmOuts/1000;
	tv_tm.tv_usec = tv_now.tv_usec +( iTmOuts%1000)*1000;
	APP_TRACE("tv_sec:%d s, tv_usec:%d us", iTmOuts/1000, ( iTmOuts%1000)*1000);
	//tv_tm.tv_sec = tv_now.tv_sec+iTmOut;
	//tv_tm.tv_usec = tv_now.tv_usec;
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
		//APP_TRACE("[%s]read %d bytes",__func__, iRet);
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
			if (j > 2) {
				/*crc = usMBCRC16(szRespBuf, j - 2);
				memcpy(&crc_rcev, &szRespBuf[j -2], 2);
				if (crc == crc_rcev) {
					return j;	
				}*/
			}
			
			if(j>=iMaxRespLen)
			{
                     		return j;		//Now read is over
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


int modbus_func_write_check(int f, int fd, int mod)
{
	if(f==0) {
		if(nvram_match("mdbswrite","1")) {
			modbus_func_write(fd, mod, nvram_safe_get("writeval"), nvram_safe_get("ctrl_data_name"));
			nvram_unset("mdbswrite");
			nvram_unset("writeval");
			nvram_unset("ctrl_data_name");
		}
		add_WriteTimeout_timer();
	} else {
		if(WriteTimeout) {
			//APP_TRACE("Write Timeout");
			if(nvram_match("mdbswrite","1")) {
				modbus_func_write(fd, mod, nvram_safe_get("writeval"), nvram_safe_get("ctrl_data_name"));
				nvram_unset("mdbswrite");
				nvram_unset("writeval");
				nvram_unset("ctrl_data_name");
			}
			add_WriteTimeout_timer();
		}
	}
}



int modbus_func_write(int fd, int wkmod, unsigned char *val, char *name)
{
	char wordlist[40000]="";
	char addr_ctrl[64]="";
	char addr_ctrl_count[64]="";
	sprintf(addr_ctrl_count,"addr_ctrl_count");
	sprintf(addr_ctrl,"addr_ctrl");

	strcpy(wordlist, nvram_safe_get(addr_ctrl));
	char word[256] = {0};
	char * next/*, *wordlist*/;

	int ret = 0, idx_t=0;

	int retrns = atoi(nvram_default_get("retrns", "1"));
	int retrnscnt = atoi(nvram_default_get("retrnscnt", "1"));
	int timescnt = 0;
	
	int datalen = 0, recvlen = 0, expect_len=0;

	APP_TRACE("====[%s]====", __func__);
	if(strlen(wordlist) == 0)
	{
		APP_TRACE("config empty");


	} else {

		int filefd;
		foreach(word, wordlist, next) {
			char *phonenum = word;
			char sladdr[10]="";
			char dataname[64]="";
			char func[10] = "";
			char s_addr[10] = "";
			char e_addr[10] = "";
#if 1
			char type[20]="";
#endif

			
			char szRespBuf[1024] = {0};
			char buff[32]="";
			int idx = 0;
			char buf[512] = "";
			timescnt = 0;

			int retrnscnt0 = retrnscnt;
			if (!phonenum)
				break;
			char *port = word;
			strcpy(sladdr, strsep(&port, ","));
			strcpy(dataname, strsep(&port, ","));
			strcpy(func, strsep(&port, ","));
			strcpy(s_addr, strsep(&port, ","));
			strcpy(e_addr, strsep(&port, ","));
#if 1
			strcpy(type, strsep(&port, ","));

#endif
			unsigned char  function_code = atoi(func);
			if(!((function_code ==0x05)||(function_code ==0x06)||(function_code ==0x0f)||(function_code ==0x10)))
				continue;
			if(strcmp(dataname, name))
				continue;
			unsigned char addr = atoi(sladdr);
			if (wkmod == ACQ_PROTOCOL_MODBUS_TCP) {
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x06;idx++;
				//buf[idx] = 0xff&addr;idx++;
				buf[idx] = 0xff&addr;idx++;
			}
			else {
				buf[idx] = 0xff&addr;idx++;
				
			}
			buf[idx] = atoi(func);idx++;//function code

			unsigned short start_addr =(unsigned short) atoi(s_addr);
			start_addr = htons(start_addr);
			memcpy(&buf[idx],&start_addr, 2);idx+=2;

			unsigned short cnt =(unsigned short) atoi(e_addr);
			if(function_code==0x01||function_code==0x02) {
				expect_len = 5+atoi(e_addr)/8+atoi(e_addr)%8?1:0;
			}else if(function_code==0x03||function_code==0x04) {
				expect_len = 5+atoi(e_addr)*2;
			}
			
			if((function_code==0x01)||(function_code==0x02)||(function_code==0x03)||(function_code==0x04)) {
				cnt = htons(cnt);
				memcpy(&buf[idx],&cnt, 2);idx+=2;
			} else if(function_code==0x05){
				//continue;
				if(atoi(val)==0) {
					buf[idx] = 0x00;idx++;
					buf[idx] = 0x00;idx++;
				} 
				if(atoi(val)==1) {
					buf[idx] = 0xff;idx++;
					buf[idx] = 0x00;idx++;
				}
			} else if(function_code == 0x06) {
				unsigned char out[10];
				int ln = str2hex(val, strlen(val), out);
				if(atoi(type)>=4) {
					memcpy(&buf[idx], out, 4);idx+=4;
				}
				else {
					memcpy(&buf[idx], out, 2);idx+=2;
				}
			}else if((function_code == 0x10)||(function_code == 0x0f)) {
				unsigned char out[512];
				int l = str2hex(val, strlen(val), out);
				cnt = l/2;
				cnt = htons(cnt);
				memcpy(&buf[idx], &cnt, 2);idx+=2;//reg num
				buf[idx]= l;idx++;//byte num
				memcpy(&buf[idx], out, l);idx+=l;
			}
			idx_t = idx;
			while (retrnscnt0--) {
				idx = idx_t;
				if (ACQ_PROTOCOL_MODBUS_RTU== wkmod){
					USHORT usCRC16 = usMBCRC16( ( UCHAR * ) buf, idx );
					buf[idx] = ( UCHAR )( usCRC16 & 0xFF );idx++;
					buf[idx] = ( UCHAR )( usCRC16 >> 8 );idx++;
					recvlen = modbus_data_write(fd,buf,idx,szRespBuf,1024,retrns);
					APP_TRACE("[%s]read %d bytes",__func__, recvlen);
					if(recvlen>2 ) {
						APP_DUMP_BUFFER(recvlen, szRespBuf);
						break;
					}
					else if(recvlen<0) {
						return -1;
					}
					//write(fd,buf,idx);
					
					
				}
				else if (ACQ_PROTOCOL_MODBUS_ASCII== wkmod) {
					UCHAR lrc = prvucMBLRC(buf, idx);
					buf[idx] = lrc&0xff;idx++;
					recvlen = send_ascii_data(fd,buf,idx,dataname, filefd);
					break;
					
				} else {
					//send(fd,buf,idx,0); 

					buf[5] = idx -6;
					
					recvlen = modbus_data_write(get_fd_by_devnum(atoi(sladdr)), buf, idx, szRespBuf,1024,retrns);
					APP_TRACE("[%s]read %d bytes",__func__, recvlen);
					if(recvlen>2 ) {
						APP_DUMP_BUFFER(recvlen, szRespBuf);
						break;
					}
					else if(recvlen<=0) {
						set_fd_by_devnum(atoi(sladdr));
						return -1;
					}
				}
				timescnt++;
				APP_TRACE("send %d times", timescnt);
				usleep(30000);
			}
			if(timescnt==retrnscnt)
				continue;
		}

		
	}
}


int modbus_master_write(int fd, int wkmod, int val, char *name)
{

	char wordlist[40000]="";
	char addr_ctrl[64]="";
	char addr_ctrl_count[64]="";
	sprintf(addr_ctrl_count,"addr_ctrl_count");
	sprintf(addr_ctrl,"addr_ctrl");

	strcpy(wordlist, nvram_safe_get(addr_ctrl));
	char word[256] = {0};
	char * next/*, *wordlist*/;

	int ret = 0, idx_t=0;

	int retrns = atoi(nvram_default_get("retrns", "1"));
	int retrnscnt = atoi(nvram_default_get("retrnscnt", "1"));
	int timescnt = 0;
	
	int datalen = 0, recvlen = 0;

	if(strlen(wordlist) == 0)
	{
		APP_TRACE("config empty");


	} else {

		int filefd;
		foreach(word, wordlist, next) {
			char *phonenum = word;
			char sladdr[10]="";
			char dataname[64]="";
			char func[10] = "";
			char s_addr[10] = "";
			char e_addr[10] = "";
#if 1
			char type[20]="";
#endif

			char szRespBuf[1024] = {0};
			char buff[32]="";
			int idx = 0;
			char buf[512] = "";
			timescnt = 0;

			int retrnscnt0 = retrnscnt;
			if (!phonenum)
				break;
			char *port = word;
			strcpy(sladdr, strsep(&port, ","));
			strcpy(dataname, strsep(&port, ","));
			strcpy(func, strsep(&port, ","));
			strcpy(s_addr, strsep(&port, ","));
			strcpy(e_addr, strsep(&port, ","));
#if 1
			strcpy(type, strsep(&port, ","));

#endif
			unsigned char  function_code = atoi(func);
			if(!(function_code ==0x05||function_code == 0x06||function_code == 0x0f||function_code == 0x10))
				continue;
			//if(strcmp(dataname, name))
			if(!strstr(name, dataname))
				continue;

			APP_TRACE("****************");
			APP_TRACE("[%s]set register", name);
			APP_TRACE("****************");
			unsigned char addr = atoi(sladdr);
			if (wkmod == ACQ_PROTOCOL_MODBUS_TCP) {
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x06;idx++;
				//buf[idx] = 0xff&addr;idx++;
				buf[idx] = 0xff&addr;idx++;
			}
			else {
				buf[idx] = 0xff&addr;idx++;
				
			}
			buf[idx] = atoi(func);idx++;//function code

			unsigned short start_addr =(unsigned short) atoi(s_addr);
			start_addr = htons(start_addr);
			memcpy(&buf[idx],&start_addr, 2);idx+=2;

			unsigned short cnt =(unsigned short) atoi(e_addr);
			if((function_code==0x01)||(function_code==0x02)||(function_code==0x03)||(function_code==0x04)) {
				cnt = htons(cnt);
				memcpy(&buf[idx],&cnt, 2);idx+=2;
			} else {
				if(function_code == 0x10||function_code == 0x0f) {
						buf[idx] = 0x00;idx++;
						buf[idx] = 0x02;idx++;
						buf[idx] = 0x04;idx++;

						unsigned char hexstr[32]="";
						str2hex(nvram_safe_get("mdbs_val"), strlen(nvram_safe_get("mdbs_val")), hexstr);
						memcpy(buf+idx, hexstr, 4);idx+=4;
						
				}else if(function_code == 0x06) {
					memcpy(buf+idx, &val, 2);idx+=2;
				}
				else{
					if(val==0) {
						buf[idx] = 0x00;idx++;
						buf[idx] = 0x00;idx++;
					} 
					if(val==1) {
						buf[idx] = 0xff;idx++;
						buf[idx] = 0x00;idx++;
					}
				}
			}
			idx_t = idx;
			while (retrnscnt0--) {
				idx = idx_t;
				if (ACQ_PROTOCOL_MODBUS_RTU== wkmod){
					int expect_len;
					if(function_code==0x01||function_code==0x02) {
						expect_len = 5+atoi(e_addr)/8+(atoi(e_addr)%8?1:0);
					}else if(function_code==0x03||function_code==0x04) {
						expect_len = 5+atoi(e_addr)*2;
					}
					USHORT usCRC16 = usMBCRC16( ( UCHAR * ) buf, idx );
					buf[idx] = ( UCHAR )( usCRC16 & 0xFF );idx++;
					buf[idx] = ( UCHAR )( usCRC16 >> 8 );idx++;
					recvlen = modbus_cmd_write(fd,buf,idx,szRespBuf,1024,retrns, 8);
					//recvlen = modbus_data_write(fd,buf,idx,szRespBuf,1024,retrns);
					APP_TRACE("[%s]read %d bytes",__func__, recvlen);
					if(recvlen>2 ) {
						APP_DUMP_BUFFER(recvlen, szRespBuf);
						break;
					}
					else if(recvlen<0) {
						return -1;
					}
					//write(fd,buf,idx);
					
					
				}
				else if (ACQ_PROTOCOL_MODBUS_ASCII== wkmod) {
					UCHAR lrc = prvucMBLRC(buf, idx);
					buf[idx] = lrc&0xff;idx++;
					recvlen = send_ascii_data(fd,buf,idx,dataname, filefd);
					break;
					
				} else {
					//send(fd,buf,idx,0); 
					buf[5]=0x0b;
					recvlen = modbus_data_write(get_fd_by_devnum(atoi(sladdr)), buf, idx, szRespBuf,1024,retrns);
					APP_TRACE("[%s]read %d bytes",__func__, recvlen);
					if(recvlen>2 ) {
						APP_DUMP_BUFFER(recvlen, szRespBuf);
						break;
					}
					else if(recvlen<=0) {
						set_fd_by_devnum(atoi(sladdr));
						return -1;
					}
				}
				timescnt++;
				APP_TRACE("send %d times", timescnt);
				usleep(30000);
			}
			if(timescnt==retrnscnt)
				continue;
		}

		
	}
}

void modbus_stuct_init()
{
	char word[256] = {0};
	char * next/*, *wordlist*/;

	int i = 0;
	APP_TRACE("modbus_stuct_init");
	register_list_init();
	for(i=1;i<=4;i++) {
		modbus_stuct[i].func = i;
		modbus_stuct[i].staraddr = 32767;
		modbus_stuct[i].num = 0;
		//APP_TRACE("startadd=%d", modbus_stuct[i].staraddr);
	}
	if(strlen(wordlist) == 0)
	{
		APP_TRACE("config empty");
		return;

	}

	foreach(word, wordlist, next) {
		char *phonenum = word;
		char sladdr[10]="";
		char dataname[64]="";
		char func[10] = "";
		char s_addr[10] = "";
		char e_addr[10] = "";

		char type[20]="";
		char coef[20]="";

		unsigned char szRespBuf[1024] = {0};
		char buff[32]="";
		int idx = 0,idx_tmp=0;
		char buf[512] = "";

		if (!strlen(phonenum))
			break;

		char *port = word;
		strcpy(sladdr, strsep(&port, ","));
		strcpy(dataname, strsep(&port, ","));
		strcpy(func, strsep(&port, ","));
		strcpy(s_addr, strsep(&port, ","));
		strcpy(e_addr, strsep(&port, ","));

		strcpy(type, strsep(&port, ","));
		
		unsigned char  function_code = atoi(func);
		if(function_code<5) {
			modbus_stuct[function_code].addr = atoi(sladdr);
			modbus_stuct[function_code].num++;
			unsigned short start_addr =atoi(s_addr);

			APP_TRACE("modbus_stuct[i].staraddr=%d, start addr=%d", modbus_stuct[function_code].staraddr, start_addr);
			if(modbus_stuct[function_code].staraddr>start_addr)
				modbus_stuct[function_code].staraddr=start_addr;

			register_list_add(atoi(sladdr), atoi(s_addr), dataname, atoi(type), function_code);
		}
		
	}
	for(i=1;i<=4;i++) {
		APP_TRACE("func=%d,startaddr=%d,num=%d",i, modbus_stuct[i].staraddr, modbus_stuct[i].num);
		register_list_sort(&register_list[i]);
	}
	register_list_print();
	
}
#define REGNUM 2

unsigned char modbus_get_bit(unsigned char *buf,int bit)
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

int modbus_data_save(unsigned char fun, unsigned char *buf, int len)
{

	char word[256] = {0};
	char * next/*, *wordlist*/;

	APP_TRACE("modbus_data_save");

	if(strlen(wordlist) == 0)
	{
		APP_TRACE("config empty");
		return;

	}

	unsigned char func;
	unsigned char out[256]="";
	int ret = 0;
		


	func = buf[1];
	APP_TRACE("func:write %d, recv %d", fun, func);
	if(func!=fun)
		return 0;
	unsigned char num = buf[2];
	APP_TRACE("num=%d", num);
	if(num>255) return 0;

	unsigned char dataval[255]="";
	memcpy(dataval, &buf[3], num);
	int idx  = 0, cnt, j=0;

	if((fun==0x01)||(fun==0x02)) cnt=num*8;
	
	if((fun==0x03)||(fun==0x04)) cnt=num/REGNUM;
			

	
	foreach(word, wordlist, next) {
		char *phonenum = word;
		char sladdr[10]="";
		char dataname[64]="";
		char func[10] = "";
		char s_addr[10] = "";
		char e_addr[10] = "";

		char type[20]="";
		char coef[20]="";

		unsigned char szRespBuf[1024] = {0};
		char buff[32]="";
		
		char buf[512] = "";

		if (!strlen(phonenum))
			break;

		char *port = word;
		strcpy(sladdr, strsep(&port, ","));
		strcpy(dataname, strsep(&port, ","));
		strcpy(func, strsep(&port, ","));
		strcpy(s_addr, strsep(&port, ","));
		strcpy(e_addr, strsep(&port, ","));

		strcpy(type, strsep(&port, ","));
		int typ = atoi(type);
		
		unsigned char  function_code = atoi(func);

		if(function_code!=fun) continue;

		
		if((fun==0x03)||(fun==0x04)) {
			//memcpy(out, &dataval[idx], 4);idx+=4;
			unsigned char out[32]="";
			if((typ==2)||(typ==3))  {
				switch_data_order(&dataval[idx], 2, out, atoi(type),coef);idx+=2;
			}else {
				switch_data_order(&dataval[idx], 4, out, atoi(type),coef);idx+=4;
			}
			
		}
		else if((fun==0x01)||(fun==0x02)) {
			unsigned char r = modbus_get_bit(dataval, j);
			j++;
		}

		
	}

}
int modbus_mult_read(int fd, int chaid)
{
	int i;
	int retrns = atoi(nvram_default_get("retrns", "1"));
	int retrnscnt = atoi(nvram_default_get("retrnscnt", "1"));
	int  retrnscnt1;
	int timescnt = 0;
	

	for(i=1;i<=4;i++) {
		if(modbus_stuct[i].num == 0) continue;
		unsigned char buf[512]="";
		int idx = 0;
		retrnscnt1 = retrnscnt;
		
		buf[idx] = 0xff&modbus_stuct[i].addr;idx++;
		buf[idx] = modbus_stuct[i].func;idx++;//function code

		unsigned short start_addr =modbus_stuct[i].staraddr;
		start_addr = htons(start_addr);
		memcpy(&buf[idx],&start_addr, 2);idx+=2;
		unsigned short cnt =modbus_stuct[i].num;
		cnt = htons(cnt);
		memcpy(&buf[idx],&cnt, 2);idx+=2;
		USHORT usCRC16 = usMBCRC16( ( UCHAR * ) buf, idx );
		buf[idx] = ( UCHAR )( usCRC16 & 0xFF );idx++;
		buf[idx] = ( UCHAR )( usCRC16 >> 8 );idx++;

		APP_TRACE("func=%d", i);
		APP_TRACE("iTmOut=%d ms", retrns);

		while (retrnscnt1--) {
			unsigned char szRespBuf[1024] = {0};
			int recvlen = modbus_data_write(fd,buf,idx,szRespBuf,1024,retrns);
			if(recvlen>2 ) {
				APP_TRACE("[%s]read %d bytes",__func__, recvlen);
				APP_DUMP_BUFFER(recvlen, szRespBuf);
				//modbus_data_save(i, szRespBuf, recvlen);
				register_data_save(i, szRespBuf, recvlen);
				break;
			}
			else if(recvlen<0) {
				return -1;
			}
		}
	}

	return 0;
}

int modbus_master_read(int fd, int wkmod)
{
	char addr_ctrl[64]="";
	char addr_ctrl_count[64]="";

	char word[256] = {0};
	char * next/*, *wordlist*/;

	int ret = 0;

	int retrns = atoi(nvram_default_get("retrns", "1"));
	int retrnscnt = atoi(nvram_default_get("retrnscnt", "1"));
	int timescnt = 0;
	
	int datalen = 0, recvlen = 0;


	if(strlen(wordlist) == 0)
	{
		APP_TRACE("config empty");


	} else {
		
		int filefd;
		foreach(word, wordlist, next) {
			char *phonenum = word;
			char sladdr[10]="";
			char dataname[64]="";
			char func[10] = "";
			char s_addr[10] = "";
			char e_addr[10] = "";
#if 1
			char type[20]="";
			char coef[20]="";
#endif
			unsigned char szRespBuf[1024] = {0};
			char buff[32]="";
			int idx = 0,idx_tmp=0;
			char buf[512] = "";
			timescnt = 0;

			int retrnscnt0 = retrnscnt;
			if (!strlen(phonenum))
				break;
			mdbs_write_check(fd, wkmod);
			modbus_func_write_check(0,fd, wkmod);
			char *port = word;
			strcpy(sladdr, strsep(&port, ","));
			strcpy(dataname, strsep(&port, ","));
			strcpy(func, strsep(&port, ","));
			strcpy(s_addr, strsep(&port, ","));
			strcpy(e_addr, strsep(&port, ","));
#if 1
			strcpy(type, strsep(&port, ","));

#endif
			unsigned char  function_code = atoi(func);
			if((function_code==0x05)||(function_code==0x06)||(function_code==0x10)||(function_code==0x0f))
				continue;

			unsigned char addr = atoi(sladdr);
			if (wkmod == ACQ_PROTOCOL_MODBUS_TCP) {
				static unsigned char sn = 0;
				buf[idx] = 0x00;idx++;
				buf[idx] = sn;idx++;sn++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x00;idx++;
				buf[idx] = 0x06;idx++;
				//buf[idx] = 0xff&addr;idx++;
				buf[idx] = 0xff&addr;idx++;
			}
			else {
				buf[idx] = 0xff&addr;idx++;
				
			}
			buf[idx] = atoi(func);idx++;//function code

			unsigned short start_addr =(unsigned short) atoi(s_addr);
			start_addr = htons(start_addr);
			memcpy(&buf[idx],&start_addr, 2);idx+=2;

			unsigned short cnt =(unsigned short) atoi(e_addr);
			if((function_code==0x01)||(function_code==0x02)||(function_code==0x03)||(function_code==0x04)) {
				cnt = htons(cnt);
				memcpy(&buf[idx],&cnt, 2);idx+=2;
			} else {
				continue;
			}
			idx_tmp = idx;
			while (retrnscnt0--) {
				idx=idx_tmp;
				if (ACQ_PROTOCOL_MODBUS_RTU== wkmod){
					USHORT usCRC16 = usMBCRC16( ( UCHAR * ) buf, idx );
					buf[idx] = ( UCHAR )( usCRC16 & 0xFF );idx++;
					buf[idx] = ( UCHAR )( usCRC16 >> 8 );idx++;
					int expect_len,  count = atoi(e_addr);

					if(function_code==0x01||function_code==0x02) {
						expect_len = 5+count/8+(count%8?1:0);
					}else if(function_code==0x03||function_code==0x04) {
						expect_len = 5+count*2;
					}
					//recvlen = modbus_data_write(fd,buf,idx,szRespBuf,1024,1000*retrns);
					recvlen = modbus_cmd_write(fd,buf,idx,szRespBuf,1024,retrns, expect_len);
					if(recvlen>2 ) {
						APP_TRACE("[%s]read %d bytes",__func__, recvlen);
						APP_DUMP_BUFFER(recvlen, szRespBuf);
						break;
					}
					else if(recvlen<0) {
						return -1;
					}
					//write(fd,buf,idx);
					
					
				}
				else if (ACQ_PROTOCOL_MODBUS_ASCII== wkmod) {
					UCHAR lrc = prvucMBLRC(buf, idx);
					buf[idx] = lrc&0xff;idx++;
					recvlen = send_ascii_data(fd,buf,idx,dataname, filefd);
					break;
					
				} else {
					//send(fd,buf,idx,0); 
					
					recvlen = modbus_data_write(get_fd_by_devnum(atoi(sladdr)), buf, idx, szRespBuf,1024,retrns);
					APP_TRACE("[%s]read %d bytes",__func__, recvlen);
					if(recvlen>2 ) {
						APP_DUMP_BUFFER(recvlen, szRespBuf);
						break;
					}
					else if(recvlen<=0) {
						set_fd_by_devnum(atoi(sladdr));
						return -1;
					}
				}
				timescnt++;
				APP_TRACE("send %d times", timescnt);
				//usleep(30000);
			}
			if(timescnt==retrnscnt)
				continue;
		}		
	}
}

void mdbstcp_dev_list_init(void)
{
	INIT_LIST_HEAD(&mdbstcp_dev_list);
}

int mdbstcp_dev_list_add(int devaddr, char *ip, char *port)
{

	mdbstcp_dev_node_t *dev_elm;

	dev_elm = (mdbstcp_dev_node_t *)malloc(sizeof(mdbstcp_dev_node_t));
	dev_elm->fd = -1;
	dev_elm->devnum = devaddr;
	strcpy(dev_elm->ip, ip);
	strcpy(dev_elm->port, port);
	dev_elm->reconnet_timeout=0;

	list_add_tail(&dev_elm->dev_node, &mdbstcp_dev_list);

}

void mdbstcp_connet_timeout(void *pargu)
{
	int *devnum = (int *)pargu;
	int devn = *devnum;
	mdbstcp_dev_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	//APP_TRACE("[%s](%d),devn=%d", __func__, __LINE__, devn);
	list_for_each_safe(list, q, &mdbstcp_dev_list) {
		//APP_TRACE("[%s](%d)", __func__, __LINE__);
		dev_elm = list_entry(list, mdbstcp_dev_node_t, dev_node); 
		if(dev_elm->devnum == devn) {
			dev_elm->reconnet_timeout = 1;
		}
		
	}
}

int mdbstcp_init_dev_list()
{
	char datalist[64]="";
	int ret = 0;
	
	mdbstcp_dev_list_init();
		
	sprintf(datalist,"dev_mdbstcp_ctrl");
	APP_TRACE("nvram get %s", datalist);
	char *wordlist = nvram_safe_get(datalist);
	//char data_ctrl_count[64]="";
	static char word[256];
	//int realcount = atoi(nvram_default_get(data_ctrl_count, "0"));
	memset(word,0,sizeof(word));
	char *next = NULL;
	foreach(word, wordlist, next) {
		char *port = word;
		if (!strlen(word)) {
			break;
		}
		char devnum[32]="";
		char devaddr[64]="";
		char devtype[32]="";
		char devip[32]="";
		char devport[32]="";
		
		strcpy(devnum,strsep(&port,","));
		strcpy(devaddr,strsep(&port,","));
		strcpy(devtype,strsep(&port,","));
		strcpy(devip,strsep(&port,","));
		strcpy(devport,strsep(&port,","));
		mdbstcp_dev_list_add(atoi(devaddr), devip, devport);
		ret++;

	}
	return ret;
}

void mdbstcp_dev_connect(void)
{
	struct timeval tv;
	mdbstcp_dev_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &mdbstcp_dev_list) {
		dev_elm = list_entry(list, mdbstcp_dev_node_t, dev_node);
		if(dev_elm->fd==-1) {
			dev_elm->fd = connect_server(dev_elm->ip, atoi(dev_elm->port));
		} 

		dev_elm->reconnet_timeout = 0;
		tv.tv_sec=5;
		tv.tv_usec=0;
		untimeout(mdbstcp_connet_timeout,&dev_elm->devnum);
		timeout(mdbstcp_connet_timeout,&dev_elm->devnum,tv);
		
		
	}
}


int get_fd_by_devnum(int devnum)
{
	struct timeval tv;
	mdbstcp_dev_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &mdbstcp_dev_list) {
		dev_elm = list_entry(list, mdbstcp_dev_node_t, dev_node);
		if(dev_elm->devnum==devnum) {
			return dev_elm->fd;
		} 
	}
	return -1;
}

int set_fd_by_devnum(int devnum)
{
	struct timeval tv;
	mdbstcp_dev_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &mdbstcp_dev_list) {
		dev_elm = list_entry(list, mdbstcp_dev_node_t, dev_node);
		if(dev_elm->devnum==devnum) {
			dev_elm->fd = -1;
			return 0;
		} 
	}
	return -1;
}


void check_dev_connect(void)
{
	struct timeval tv;
	mdbstcp_dev_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &mdbstcp_dev_list) {
		dev_elm = list_entry(list, mdbstcp_dev_node_t, dev_node);
		if(dev_elm->reconnet_timeout == 1) {
			dev_elm->reconnet_timeout = 0;
			if(dev_elm->fd<0) {
				dev_elm->fd = connect_server(dev_elm->ip, atoi(dev_elm->port));
			}

			tv.tv_sec=5;
			tv.tv_usec=0;
			untimeout(mdbstcp_connet_timeout,&dev_elm->devnum);
			timeout(mdbstcp_connet_timeout,&dev_elm->devnum,tv);
		} 
	}
	
}

void mdbstcp_master()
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
	
	mdbstcp_init_dev_list();
	mdbstcp_dev_connect();

	AcqTimeout = 0;
	tv.tv_sec=5;
	tv.tv_usec=0;
	untimeout(acq_timeout,NULL);
	timeout(acq_timeout,NULL,tv);
	int acqidx = 0x00;
	
	while (1) {
		usleep(20000);
		calltimeout();
		check_dev_connect();
		if (AcqTimeout == 1) {
			int r = modbus_master_read(skfd, ACQ_PROTOCOL_MODBUS_TCP);
			if(r == -1) {
				//return ;
				skfd = -1;
			}

			char savefile[64]="";
			sprintf(savefile, "%s",FILE_NAME);
			 char chn_lock[64] = "";
			 sprintf(chn_lock, "chn_lock");

			
			 int cnt = 100;
			 while(cnt--) {
				 if(0 == atoi(nvram_safe_get(chn_lock))) {
				 	char cmdbuf[64]="";
					
					sprintf(cmdbuf, "cp %s %sbak", savefile, savefile);
					APP_TRACE("[%s]%s", __func__, cmdbuf);
				 	system(cmdbuf);
					break;
				 }
				 usleep(20000);
			 }
			char connstat[64]="";
			sprintf(connstat,"connstat");
			if(!nvram_match(connstat,"1")) {
				nvram_set(connstat,"1");
			}
			
			AcqTimeout = 0;
			int acqintv = atoi(nvram_safe_get("acqintv"));
	

			if(acqintv==0)
				acqintv = 10;
			tv.tv_sec=acqintv/1000;
			tv.tv_usec=(acqintv%1000)*1000;
			APP_TRACE("tv.tv_sec:%d s, tv.tv_usec:%d us", tv.tv_sec, tv.tv_usec);
			untimeout(acq_timeout,NULL);
			timeout(acq_timeout,NULL,tv);
		}

	}
	if (skfd>0)
		close(skfd);
	
}


void modbus_tcp_master()
{
	int skfd = -1;
	char svr[128]="";
	int port;
	struct timeval tv;
	char port_str[20] ="";
	
	strcpy(svr, get_nvram_param("remoteip"));
	strcpy(port_str, get_nvram_param("remote_port"));
	port = atoi(port_str);
	int cnt = 5;
	while (cnt--) {
		skfd = connect_server(svr, port);
		if (skfd<0) {
			APP_TRACE("connect fail");
			//return ;
		}
		else {
			break;
		}
	}
	if (skfd<0) {
		APP_TRACE("skfd connect fail");
		return;
	}

	AcqTimeout = 0;
	tv.tv_sec=5;
	tv.tv_usec=0;
	untimeout(acq_timeout,NULL);
	timeout(acq_timeout,NULL,tv);
	int acqidx = 0x00;
	while (1) {
		usleep(20000);
		calltimeout();
		if (AcqTimeout == 1) {
			char addr_str[10]="";
			strcpy(addr_str, get_nvram_param("acqsvr_sladdr"));
			if (sladdr>atoi(addr_str))
				sladdr = 1;
			//send(skfd, "hello world!", strlen("hello world!"), 0);
			int r = modbus_master_read(skfd, ACQ_PROTOCOL_MODBUS_TCP);
			if(r == -1) {
				return ;
			}
			char connstat[64]="";
			sprintf(connstat,"connstat");
			if(!nvram_match(connstat,"1")) {
				nvram_set(connstat,"1");
			}
			sladdr++;
			acqidx++;
			if (acqidx>=4) {
				acqidx=0;
			}
			AcqTimeout = 0;
			int acqintv = atoi(nvram_safe_get("acqintv"));
	

			if(acqintv==0)
				acqintv = 10;
			tv.tv_sec = acqintv;
			tv.tv_usec=0;
			untimeout(acq_timeout,NULL);
			timeout(acq_timeout,NULL,tv);
		}

	}
	if (skfd>0)
		close(skfd);
	
}

#define COM_MAX_ZERO_ERR_CNT 5

void mdbs_write_check(int fd, int mod)
{
 	if(nvram_match("mdbs_write", "1")) {
		unsigned char doublepoints[64] = "";
		strcpy(doublepoints, nvram_safe_get("ctrl_data_name2"));
		/*char *p = doublepoints, *p0 = doublepoints;
		p = strstr(doublepoints, ")");
		char dev[10]="";
		strncpy(dev, doublepoints+1, p-p0-1);
		APP_TRACE("dev:%s\n", dev);*/
		
	
		if(strlen(doublepoints)>0) {
			modbus_master_write(fd,mod,atoi(nvram_safe_get("mdbs_val1")), nvram_safe_get("ctrl_data_name"));
			modbus_master_write(fd,mod,atoi(nvram_safe_get("mdbs_val2")), nvram_safe_get("ctrl_data_name2"));
		}else {
			modbus_master_write(fd,mod,atoi(nvram_safe_get("mdbs_val")), nvram_safe_get("ctrl_data_name"));
		}
		nvram_set("mdbs_write","0");
		nvram_unset("mdbs_val");
		nvram_unset("mdbs_val1");
		nvram_unset("mdbs_val2");
		nvram_unset("ctrl_data_name");
		nvram_unset("ctrl_data_name2");
 	}

}
void modbus_rtu_ascii_master(int wkmod)
{
	int serialfd = -1;
	char svr[128]="";
	int port;
	struct timeval tv;
	char port_str[20] ="";
	int acqintv = atoi(nvram_safe_get("acqintv"));
	

	if(acqintv==0)
		acqintv = 10;
	strcpy(svr, get_nvram_param("acqsvr_remoteip"));
	strcpy(port_str, get_nvram_param("acqsvr_remote_port"));
	port = atoi(port_str);

	com_param_t param;
	get_com_param(&param, ACQ);


	char szDevice[64]="";
	if(param.comidx==8) {
		sprintf( szDevice, "/dev/ttyS1");
	} else {
		sprintf( szDevice, "/dev/ttyUSB%d", param.comidx);
	}
	//sprintf( szDevice, "/dev/ttyS1");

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
		
	AcqTimeout = 0;
	tv.tv_sec=5;
	tv.tv_usec=0;
	untimeout(acq_timeout,NULL);
	timeout(acq_timeout,NULL,tv);

	add_WriteTimeout_timer();

	nvram_unset("xmlread");
	nvram_set("xml","write");
	while (1) {
		usleep(2000);
		//calltimeout();
		mdbs_write_check(serialfd, wkmod);
		modbus_func_write_check(1,serialfd, wkmod);
		AcqTimeout = 1;
		if (AcqTimeout == 1) {
			int r;

			r = modbus_master_read(serialfd, wkmod);

			char savefile[64]="";
			sprintf(savefile, "%s",FILE_NAME);
			 char chn_lock[64] = "";
			 sprintf(chn_lock, "chn_lock");
			 int cnt = 100;
			 while(cnt--) {
				 if(0 == atoi(nvram_safe_get(chn_lock))) {
				 	char cmdbuf[64]="";
					
					sprintf(cmdbuf, "cp %s %sbak", savefile, savefile);
					APP_TRACE("[%s]%s", __func__, cmdbuf);
				 	system(cmdbuf);
					break;
				 }
				 usleep(20000);
			 }
			
			APP_TRACE("###########:mdbs cmd loop!!!");
			AcqTimeout = 0;
			
			tv.tv_sec=acqintv/1000;
			tv.tv_usec=(acqintv%1000)*1000;

			if(tv.tv_sec>0)
				sleep(tv.tv_sec);
			if(tv.tv_usec>0)
				usleep(tv.tv_usec);
			//APP_TRACE("tv.tv_sec:%d s, tv.tv_usec:%d us", tv.tv_sec, tv.tv_usec);
			//untimeout(acq_timeout,NULL);
			//timeout(acq_timeout,NULL,tv);
			char connstat[64]="";
			sprintf(connstat,"connstat");
			if(!nvram_match(connstat,"1")) {
				nvram_set(connstat,"1");
			}
			if(r==-1) return;
		}
	}
}


int modbus_master_proc(int wkmd)
{
	mdbs_data_cpy();

	if (wkmd == ACQ_PROTOCOL_MODBUS_TCP) {
		mdbstcp_master();
		APP_TRACE("modbus_master_proc:exit");
		char connstat[64]="";
		sprintf(connstat,"connstat");
		nvram_unset(connstat);
		
	}
	else  {
		modbus_rtu_ascii_master(wkmd);
		char connstat[64]="";
		sprintf(connstat,"connstat");
		nvram_unset(connstat);
	}
	return 0;
}
