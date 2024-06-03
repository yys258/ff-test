#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
#include <string.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <time.h>
#include <stdarg.h>
#include <syslog.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include "modbus.h"
#include "timeout.h"
#include "szylx_json.h"
#include "comm.h"
#include <sys/time.h>
#include <arpa/inet.h>


WebConf gWebConf;
struct _MODBUS_REG_TABLE_ modbus_reg_tab[15];

int g_sock=-1;

/* Table of CRC values for high–order byte */
unsigned char auchCRCHi[] = {
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01,
0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81,
0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01,
0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01,
0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01,
0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
0x40
} ;
/* Table of CRC values for low–order byte */
unsigned char auchCRCLo[] = {
0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7, 0x05, 0xC5, 0xC4,
0x04, 0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09,
0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD,
0x1D, 0x1C, 0xDC, 0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7,
0x37, 0xF5, 0x35, 0x34, 0xF4, 0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A,
0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE,
0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60, 0x61, 0xA1, 0x63, 0xA3, 0xA2,
0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F,
0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68, 0x78, 0xB8, 0xB9, 0x79, 0xBB,
0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0, 0x50, 0x90, 0x91,
0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C,
0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98, 0x88,
0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80,
0x40
};

static char* get_channelid(int bytecnt,char* str,int index);
	
//#define loghex( title, hexdata, hexlen ) DebugHexCode( title, hexdata, hexlen )
#define  WRITE_BUF_SIZE		4096	//最大一次写入文件的缓存大小

int DebugHexCode( char *title, unsigned char *hexdata, int hexlen )
{
	char temp[2048] = {0};
	int i;
	int changeline = 0;
	int change = 0;
	int  nLen = 0; 
	char szWrite[WRITE_BUF_SIZE] = {0};
	
	nLen = 0;

	if(strlen(title)>0)
	{
		szWrite[nLen] = '\r';			nLen += 1;
		szWrite[nLen] = '\n';			nLen += 1;
	}

	memset(temp, 0, sizeof(temp));

	for( i=0; i<strlen(title); i++ )
	{
		szWrite[nLen] = title[i] ;	nLen += 1;
	}

	if(strlen(title)>0)
	{
		szWrite[nLen] = ':' ;			nLen += 1;
		szWrite[nLen] = '\r';			nLen += 1;
		szWrite[nLen] = '\n';			nLen += 1;
	}

	for( i=0; i<hexlen; i++ )
	{
		if( change == 0 )
			memset(temp, 0, sizeof(temp));

		sprintf( temp, "%02x", hexdata[i] );
		
		szWrite[nLen] = temp[0] ;	nLen += 1;
		szWrite[nLen] = temp[1] ;	nLen += 1;
		szWrite[nLen] = ' ' ;		nLen += 1;
		
		if( change >= 15 )
		{
			change = 0;
			changeline++;
			szWrite[nLen] = '\r' ;		nLen += 1;
			szWrite[nLen] = '\n' ;		nLen += 1;
		}
		else
			change++;
	} 

	//szWrite[nLen] = '\r' ;		nLen += 1;
	//szWrite[nLen] = '\n' ;		nLen += 1;


	APP_TRACE("%s",szWrite);

	return 0;
}

unsigned short CRC16(unsigned char * puchMsg,unsigned short  usDataLen)
{
    unsigned char uchCRCHi = 0xFF ; /* high byte of CRC initialized */
    unsigned char uchCRCLo = 0xFF ; /* low byte of CRC initialized */
    unsigned uIndex ; /* will index into CRC lookup table */

    while (usDataLen--) /* pass through message buffer */
    {
        uIndex = uchCRCLo ^ *puchMsg++ ; /* calculate the CRC */
        uchCRCLo = uchCRCHi ^ auchCRCHi[uIndex] ;
        uchCRCHi = auchCRCLo[uIndex] ;
    }
    return (uchCRCHi << 8 | uchCRCLo) ;
}


int serialfd = -1;
unsigned char AcqTimeout = 0;
struct callout *pcallout=NULL;



void acq_timeout(void *pargu)
{
	AcqTimeout=1;
}

void fatal_error(const char *format,...)
{
	va_list argptr;
	char buffer[600];	//be care of not overflow


	va_start(argptr,format);
	vsprintf(buffer,format,argptr);
    va_end(argptr);

	printf("%s",buffer);//console
	printf("\r\n");


	syslog(LOG_INFO,"%s",buffer);//syslogd

}

int open_port(char *pPortPath)
{
	int fd = open(pPortPath, O_RDWR | O_NOCTTY | O_NDELAY,0);//
	
	if (fd == -1)
	{
		APP_TRACE("mqtt: can not open port:%s", pPortPath);
		return -1;
	}
	
	fcntl(fd, F_SETFL, 0);

	return (fd);
 }

struct speed {
    int speed_int, speed_val;
} speeds[] = {
#ifdef B50
    { 50, B50 },
#endif
#ifdef B75
    { 75, B75 },
#endif
#ifdef B110
    { 110, B110 },
#endif
#ifdef B134
    { 134, B134 },
#endif
#ifdef B150
    { 150, B150 },
#endif
#ifdef B200
    { 200, B200 },
#endif
#ifdef B300
    { 300, B300 },
#endif
#ifdef B600
    { 600, B600 },
#endif
#ifdef B1200
    { 1200, B1200 },
#endif
#ifdef B1800
    { 1800, B1800 },
#endif
#ifdef B2000
    { 2000, B2000 },
#endif
#ifdef B2400
    { 2400, B2400 },
#endif
#ifdef B3600
    { 3600, B3600 },
#endif
#ifdef B4800
    { 4800, B4800 },
#endif
#ifdef B7200
    { 7200, B7200 },
#endif
#ifdef B9600
    { 9600, B9600 },
#endif
#ifdef B19200
    { 19200, B19200 },
#endif
#ifdef B38400
    { 38400, B38400 },
#endif
#ifdef B57600
    { 57600, B57600 },
#endif
#ifdef B115200
    { 115200, B115200 },
#endif
#ifdef EXTA
    { 19200, EXTA },
#endif
#ifdef EXTB
    { 38400, EXTB },
#endif
#ifdef B230400
    { 230400, B230400 },
#endif
#ifdef B460800
    { 460800, B460800 },
#endif
    { 0, 0 }
};


static int translate_speed (int bps)
{
    struct speed *speedp;

    if (bps != 0) {
	for (speedp = speeds; speedp->speed_int; speedp++) {
	    if (bps == speedp->speed_int)
		return speedp->speed_val;
	}
	APP_TRACE("speed %d not support", bps);
    }
    return 0;
}


int setup_com(int fd,int inspeed,int databits,int stopbits,int parity,int flowctrl)
{
	struct termios options;
	int speed;
//	APP_TRACE("setup_com:speed %d databits %d stopbits %d parity %d flowctrl %d",inspeed,databits,stopbits,parity,flowctrl);
	if  ( tcgetattr( fd,&options)  !=  0)
	{
		APP_TRACE("tcgetattr err");
		goto setup_fail;
	}
	options.c_cflag |= (CLOCAL | CREAD);

	options.c_cflag &= ~CSIZE;
	switch (databits) //设置数据位数
	{
	case 5:
		options.c_cflag |= CS5;
		break;
	case 6:
		options.c_cflag |= CS6;
		break;
	case 7:
		options.c_cflag |= CS7;
		break;
	case 8:
		options.c_cflag |= CS8;
		break;
	default:
		APP_TRACE("invalid databits:%d",databits);
		goto setup_fail;
		break;
	}

    //set speed
    speed = translate_speed(inspeed);
    if (speed) {
	cfsetospeed (&options, speed);
	cfsetispeed (&options, speed);
    }
	else
		goto setup_fail;


	switch (parity)
	{
	case 'n':
	case 'N':
		options.c_cflag &= ~PARENB;   // Clear parity enable 
	//	options.c_iflag &= ~INPCK;     // Enable parity checking 
                options.c_iflag &=~(INPCK |ISTRIP);
		break;
	case 'o':
	case 'O':
		options.c_cflag |= (PARODD | PARENB);  // 设置为奇效验 
		options.c_iflag |= INPCK;             // Disnable parity checking 
		break;
	case 'e':
	case 'E':
		options.c_cflag |= PARENB;     // Enable parity 
		options.c_cflag &= ~PARODD;   // 转换为偶效验  
		options.c_iflag |= INPCK;       // Disnable parity checking 
		break;

	default:
		APP_TRACE("Unsupported parity");
		goto setup_fail;
	}
	// 设置停止位   
	switch (stopbits)
	{
	case 1:
		options.c_cflag &= ~CSTOPB;
		break;
	case 2:
		options.c_cflag |= CSTOPB;
		break;
	default:
		APP_TRACE("Unsupported stop bits");
		goto setup_fail;
		break;
	}
	// Set input parity option 
	if ((parity != 'n')&&(parity != 'N'))
		//options.c_iflag |= (INPCK | ISTRIP);//todo: should add  ISTRIP bit
		options.c_iflag |= (INPCK );//revise parity problem
               // options.c_iflag &=~(INPCK |ISTRIP);
    options.c_cc[VTIME] = 1; // 15 seconds
    options.c_cc[VMIN] = 0;
	
	//flow ctrl
	
    switch (flowctrl) {//0--none,  1--rtscts , 3, xonxoff

    case 0:
		options.c_cflag &= ~CRTSCTS;
        options.c_iflag &= ~(IXON | IXOFF| IXANY);
		break;
    case 1:
		options.c_cflag |= CRTSCTS;
		break;
		
    case 2:
		options.c_iflag     |= IXON | IXOFF;
		options.c_cc[VSTOP]  = 0x13;	// DC3 = XOFF = ^S 
		options.c_cc[VSTART] = 0x11;	// DC1 = XON  = ^Q 
		break;
		
    default:
		APP_TRACE("unsupported flowctrl");
		goto setup_fail;
		break;
    }
//tsb add 	
	if(2!=flowctrl)
	{
       options.c_iflag &=~(IXON | IXOFF | IXANY);
	}
	options.c_oflag &= ~OPOST;  
    options.c_iflag &=~(INLCR | IGNCR | ICRNL);
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);	
//tsb add 
	
	tcflush(fd,TCIFLUSH); // Update the options and do it NOW 
	if (tcsetattr(fd,TCSANOW,&options) != 0)
	{
		APP_TRACE("tcsetattr err");
		goto setup_fail;
	}
	return 1;

setup_fail:
	return 0;
 }


int get_webconf(WebConf *pConf)
{
	if (nvram_invmatch("ser_baudrate1",""))
		pConf->Baudrate1 =  atoi(nvram_get("ser_baudrate1"));
	else
		return 0;
	if (nvram_invmatch("ser_databit1",""))
		pConf->DataBit1 = atoi(nvram_get("ser_databit1"));
	else
		return 0;
	if (nvram_invmatch("ser_parity1",""))
		pConf->Parity1=atoi(nvram_get("ser_parity1"));
	else
		return 0;
	if (nvram_invmatch("ser_stopbit1",""))
		pConf->StopBit1=atoi(nvram_get("ser_stopbit1"));
	else
		return 0;
	if (nvram_invmatch("ser_flowcontrol1",""))
		pConf->FlowControl1=atoi(nvram_get("ser_flowcontrol1"));
	else
		return 0;

	return 1;
}


int parse_com_conf(WebConf *pconf,struct com_param *pval)
{
	//baudrate
	//switch(atoi(pconf->Baudrate1))
	switch (pconf->Baudrate1)
	{
	case 1:
		pval->speed=110;
		break;
	case 2:
		pval->speed=300;
		break;
	case 3:
		pval->speed=1200;
		break;
	case 4:
		pval->speed=2400;
		break;
	case 5:
		pval->speed=4800;
		break;
	case 6:
		pval->speed=9600;
		break;
	case 7:
		pval->speed=19200;
		break;
	case 8:
		pval->speed=38400;
		break;
	case 9:
		pval->speed=57600;
		break;
	case 10:
		pval->speed=115200;
		break;
	case 11:
		pval->speed=230400;
		break;
	default:
		APP_TRACE("baudrate conf error");
		goto com_param_fail;
		break;
	}

	//databits
	//switch(atoi(pconf->DataBit1))
	switch(pconf->DataBit1)
	{
	case 1:
		pval->databits=8;
		break;
	case 2:
		pval->databits=7;
		break;
	case 3:
		pval->databits=6;
		break;
	case 4:
		pval->databits=5;
		break;
	default:
		APP_TRACE("DataBit conf error");
		goto com_param_fail;
		break;
	}
	//parity
	//switch(atoi(pconf->Parity1))
	switch(pconf->Parity1)
	{
	case 1:
		pval->parity='n';
		break;
	case 2:
		pval->parity='o';
		break;
	case 3:
		pval->parity='e';
		break;
	default:
		APP_TRACE("parity conf error");
		goto com_param_fail;
		break;

	}

	//stopbit
	//switch(atoi(pconf->StopBit1))
	switch(pconf->StopBit1)
	{
	case 1:
		pval->stopbits=1;
		break;
	case 2:
		pval->stopbits=2;
		break;
	default:
		APP_TRACE("stopbit conf error");
		goto com_param_fail;
		break;
	}
	//flowctrl
	//switch(atoi(pconf->FlowControl1))
	switch(pconf->FlowControl1)
	{
	case 1:
		pval->flowctrl=0;
		break;
	case 2:
		pval->flowctrl=1;
		break;
	case 3:
		pval->flowctrl=2;
		break;
	default:
		APP_TRACE("flowctrl conf error");
		goto com_param_fail;
		break;
	}
	return 1;
com_param_fail:
	return 0;
}


int  modbus_master_data_pack(unsigned char addr, unsigned char funcode, unsigned short startaddr, unsigned short count, char *buf)
{
	int len = 0;
	unsigned short crc = 0x0;
	buf[0] = addr;
	buf[1] = funcode;
	len +=2;
	memcpy(buf+len, &startaddr, sizeof(short));
	len +=2;
	memcpy(buf+len, &count, sizeof(short));
	len += 2;
	crc = CRC16((unsigned char*)buf, 6);
	memcpy(buf+len, &crc, sizeof(short));
	len += 2;
	return len;
}


int get_ser_data(int fd, unsigned char *recv_buf,int max_len,int timeout_ms)
{
	int j=0,iRet;

	struct timeval tv_tm, tv_now;

	errno=0;
	
	if(max_len==0)		//not allowd
		return 0;
		
	gettimeofday(&tv_now,NULL);

	tv_tm.tv_sec = tv_now.tv_sec + timeout_ms/1000;
	tv_tm.tv_usec = tv_now.tv_usec + (timeout_ms%1000)*1000;//ms -> us

	memset(recv_buf, 0, max_len);
	
	while((tv_now.tv_sec<tv_tm.tv_sec) ||
		( tv_now.tv_sec==tv_tm.tv_sec && tv_now.tv_usec<tv_tm.tv_usec) )
	{
		errno=0;

		iRet=read(fd,recv_buf+j,max_len);

		gettimeofday(&tv_now,NULL);// update time  after read, this is important
		
		if(iRet<0)
		{
			if(!(errno == EINTR || errno == EAGAIN))//EAGAIN:Resource temporarily unavailable
			{	
				APP_TRACE("read err!,errno:%d",errno);
				goto ser_fail;
			}
			else
			{
				usleep(10000);
			}
		}
		else if(iRet>0)
		{
			tv_tm.tv_sec = tv_now.tv_sec+timeout_ms/1000;
			tv_tm.tv_usec = tv_now.tv_usec + (timeout_ms%1000)*1000;

	
			j += iRet;

		
			if(j>=max_len)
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
	
ser_fail:
	close(fd);
	log("*** mqtt_app read com fail\n");
	return -1;
}

int write_ser_data(int fd,char *szCmdBuf, int cmdlen,int iTmOut)
{
	int  ret, i = 0;

	struct timeval tv_tm, tv_now;
	
	errno=0;
		
	gettimeofday(&tv_now,NULL);
	tv_tm.tv_sec = tv_now.tv_sec+iTmOut/1000;
	tv_tm.tv_usec = tv_now.tv_usec + (iTmOut%1000)*1000;//ms -> us
	
	while((tv_now.tv_sec<tv_tm.tv_sec)
			||
			(tv_now.tv_sec==tv_tm.tv_sec
			 &&
			 tv_now.tv_usec<tv_tm.tv_usec)
			 )
	{
		gettimeofday(&tv_now,NULL);
		ret = write(fd, szCmdBuf+i, cmdlen);
		if (ret < 0) {
			APP_TRACE("[%s]write err,errno%d",__func__,errno);
			goto write_fail;
		} else if (ret > 0) {
			//modbus_master_dump_buffer(cmdlen, szCmdBuf);
			//APP_TRACE("[%s]write %d bytes",__func__, ret);
			if (ret == cmdlen) {
				break;
			}
		} else {
			i += ret;
			cmdlen -= ret;
		}
		
	}
	
	usleep(10000);

	return i;

write_fail:
	//close(fd);
	log("*** write_ser_data write to com fail\n");
	return -1;
}

int modbus_master_send(int fd,char *szCmdBuf, int cmdlen,int iTmOut)
{
	int  ret, i = 0;

	struct timeval tv_tm, tv_now;
	
	errno=0;
		
	gettimeofday(&tv_now,NULL);
	tv_tm.tv_sec = tv_now.tv_sec+iTmOut/1000;
	tv_tm.tv_usec = tv_now.tv_usec + (iTmOut%1000)*1000;//ms -> us
	
	while((tv_now.tv_sec<tv_tm.tv_sec)
			||
			(tv_now.tv_sec==tv_tm.tv_sec
			 &&
			 tv_now.tv_usec<tv_tm.tv_usec)
			 )
	{
		gettimeofday(&tv_now,NULL);
		ret = write(fd, szCmdBuf+i, cmdlen);
		if (ret < 0) {
			APP_TRACE("[%s]write err,errno%d",__func__,errno);
			goto write_fail;
		} else if (ret > 0) {
			//modbus_master_dump_buffer(cmdlen, szCmdBuf);
			//APP_TRACE("[%s]write %d bytes",__func__, ret);
			if (ret == cmdlen) {
				break;
			}
		} else {
			i += ret;
			cmdlen -= ret;
		}
		
	}
	
	usleep(10000);

	return i;

write_fail:
	//close(fd);
	log("***modbus_master_send write to com fail\n");
	return -1;
}

int modbus_master_data_get(int fd,char *szCmdBuf, int cmdlen, char *szRespBuf,int iMaxRespLen,int iTmOut)
{
	int j,iRet, ret, i = 0;
	//time_t tm_cur,tm_end;
	unsigned short crc, crc_rcev;
	struct timeval tv_tm, tv_now;

	//return -1;
	
	errno=0;
	
	if(iMaxRespLen==0)		//not allowd
		return 0;
		
	gettimeofday(&tv_now,NULL);
	tv_tm.tv_sec = tv_now.tv_sec+iTmOut/1000;
	tv_tm.tv_usec = tv_now.tv_usec + (iTmOut%1000)*1000;//ms -> us
	memset(szRespBuf, 0, iMaxRespLen);

	while((tv_now.tv_sec<tv_tm.tv_sec)
			||
			(tv_now.tv_sec==tv_tm.tv_sec
			 &&
			 tv_now.tv_usec<tv_tm.tv_usec)
			 )
	{
		gettimeofday(&tv_now,NULL);
		ret = write(fd, szCmdBuf+i, cmdlen);
		if (ret < 0) {
			APP_TRACE("[%s]write err,errno%d",__func__,errno);
			goto write_fail;
		} else if (ret > 0) {
			//modbus_master_dump_buffer(cmdlen, szCmdBuf);
			//APP_TRACE("[%s]write %d bytes",__func__, ret);
			if (ret == cmdlen) {
				break;
			}
		} else {
			i += ret;
			cmdlen -= ret;
		}
		
	}       
	usleep(10000);
	j=0;
	
	gettimeofday(&tv_now,NULL);
	tv_tm.tv_sec = tv_now.tv_sec+iTmOut/1000;
	tv_tm.tv_usec = tv_now.tv_usec + (iTmOut%1000)*1000;
	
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
				APP_TRACE("read err!,errno:%d",errno);
				goto write_fail;
			}
			else
				usleep(10000);
		}
		else if(iRet>0)
		{
			tv_tm.tv_sec = tv_now.tv_sec+iTmOut/1000;
			tv_tm.tv_usec = tv_now.tv_usec + (iTmOut%1000)*1000;
	
			j += iRet;
			//0B 04 10 C4 2C 00 02 BC FA 00 21 00 16 02 2B 02 9A 03 09 E0 D9
			//0B 04 10 C4 2C 00 02 BC FA 00 21 00 16 02 2B 02
			//need to fix a bug
			if (j > 2) {
				crc = CRC16((unsigned char*)szRespBuf, j - 2);
				memcpy(&crc_rcev, &szRespBuf[j -2], 2);
				if (crc == crc_rcev) {
					return j;	
				}
				else
				{
					loghex("** crc not ok yet",(unsigned char*)szRespBuf,j);
				}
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
	log("***szylx_modbus write to com fail\n");
	return -1;
}


int check_channelID_unique(char* addr,char* channelID)
{
	int ret = 1;
	char wordlist[4096]="";
	char word[256] = {0};
	char *next;

	strcpy(wordlist, nvram_safe_get("addr_ctrl"));

	if(strlen(wordlist) == 0)
	{
		return -1;
	}
	else
	{
		foreach(word, wordlist, next)
		{
			char *str = word;
			char sladdr[10] = "";
			char func[10] = "";
			char s_addr[10] = "";
			char count[10] = "";
			char cid[20] = "";
			char threshold[10] = "";
			char datatype[10]="";
			
			if (!str)
				break;

			strcpy(sladdr, strsep(&str, ","));
			strcpy(func, strsep(&str, ","));
			strcpy(s_addr, strsep(&str, ","));
			strcpy(count, strsep(&str, ","));
			strcpy(cid, strsep(&str, ","));
			strcpy(threshold, strsep(&str, ","));
			strcpy(datatype,  strsep(&str, ","));

			//地址不一样,通道ID一样
			if( (strcmp(addr,sladdr) != 0) && (strcmp(channelID,cid) == 0) )
				return 0;

		}
	}
	
	return ret;
}

/*
返回值:
0,列表空
1,-1,采集失败
2,发布失败(网络错误)
3,采集发送成功
4,串口错误
*/



int modbus_master_data_collection(int fd)
{
	int index = 0;
	char wordlist[4096]="";
	int ret = 0;
	
	int bAllMathEmpty = 0;
	char word[256] = {0};
	char * next;
	unsigned char szCmdBuf[1024] = {0};
	unsigned char szRespBuf[1024] = {0};
	int datalen = 0, recvlen = 0;
	int i;

	int tmo =  atoi(nvram_safe_get("grodly"));
	strcpy(wordlist, nvram_safe_get("addr_ctrl"));

	int comerr=0;
	
	if(strlen(wordlist) == 0)
	{
		APP_TRACE("szylx_modbus modbus item empty");
		bAllMathEmpty=1;
		return ret;
	}
	else
	{
		foreach(word, wordlist, next)
		{
			char *str = word;
			char sladdr[10]="";
			char func[10] = "";
			char s_addr[10] = "";
			char count[10] = "";
			char dtype[10] = {0};

			if (!str)
				break;

			strcpy(sladdr, strsep(&str, ","));
			strcpy(func, strsep(&str, ","));
			strcpy(s_addr, strsep(&str, ","));
			strcpy(count, strsep(&str, ","));
			strcpy(modbus_reg_tab[index].channelID, strsep(&str, ","));
			strcpy(modbus_reg_tab[index].threshold, strsep(&str, ","));
			strcpy(dtype,  strsep(&str, ","));
			strcpy(modbus_reg_tab[index].slv_addr,  sladdr);
				
			//APP_TRACE("szylx_modbus,func:%s,s_addr:%s,cnt:%s,acqchn:%s,threshold:%s",
			//	func, s_addr,count,modbus_reg_tab[index].channelID,modbus_reg_tab[index].threshold);
			unsigned char addr = (unsigned char )atoi(sladdr);
			unsigned char functioncode  = (unsigned char)atoi(func);
			unsigned short startaddr =htons( (unsigned short)atoi(s_addr));
			unsigned short cnt = htons( (unsigned short)atoi(count));

			
			unsigned short datatype = (unsigned short)atoi(dtype);
			modbus_reg_tab[index].datatype = datatype;

			int reg_count = atoi(count);
				
			if( functioncode == 0 || reg_count <= 0 )
				return ret;

			if( (datatype == 1) && (reg_count < 2) )
			{
				APP_TRACE("** reg num should be >=2 when datatype is float");
				return ret;
			}
			
			datalen = modbus_master_data_pack(addr, functioncode, startaddr, cnt, szCmdBuf);

			loghex("-->com send", szCmdBuf, datalen);
			
			recvlen = modbus_master_data_get(fd, szCmdBuf, datalen, szRespBuf, 1024, tmo);

			if (recvlen>4)
			{
				loghex("<==com recv", szRespBuf, recvlen);
				ret = modbus_master_data_unpack(index,szRespBuf, recvlen, reg_count);

				//-1: crc错误
				// 1: 采集失败,或指令有误
				// 2: 采集成功,发布失败
				// 3: 采集成功,发布成功

			}
			else
			{
				if(recvlen < 0)
				{
					comerr = 1;
					log("comerr = 1!!!");
				}
				
				log("recvlen:%d\n",recvlen);
				ret = 1;
			}

			if( ret == 1 || ret == -1 )
			{		
				//发送采集失败

				int uploadflag=0;
				if(modbus_reg_tab[index].errFlag==0)
				{
					//一个寄存器,两个字节, 浮点数需要偶数个寄存器 4的倍数字节
					if(datatype == 1)
						reg_count = reg_count/2;// 2个字节 一个float数
					
					for(i = 0; i< reg_count; ++i)//每个都
					{
					
					#if DISABLE_JSON
						char *p = "-1";
					#else
						char *p = get_monitor_unit_acq_value_json(-1,1,-1,get_channelid(reg_count,modbus_reg_tab[index].channelID,i+1));
					#endif
					
						char topicStr[512]={0};

						if(check_channelID_unique(modbus_reg_tab[index].slv_addr,modbus_reg_tab[index].channelID)==0)
						{
							sprintf(topicStr,"%s/%s/%s%s/%s",SAMPLE_VAL,
								nvram_safe_get("monitorid"),
								nvram_safe_get("acqid"),
								modbus_reg_tab[index].slv_addr,
								get_channelid(reg_count,modbus_reg_tab[index].channelID,i+1));
						}
						else
						{
							//sample-values/u-wei/rack-1/u-1
							sprintf(topicStr,"%s/%s/%s/%s",SAMPLE_VAL,
								nvram_safe_get("monitorid"),
								nvram_safe_get("acqid"),
								get_channelid(reg_count,modbus_reg_tab[index].channelID,i+1));
						}
						
						log("788 get data fail\ntopicStr:%s\n%s\n",topicStr,p);

						if(mqtt_send_publish(g_sock,topicStr,p,strlen(p))<0)
						{
							log("*** publish fail================");
							ret = 2;
						}
						else
							uploadflag = 1;
						
					#if !(DISABLE_JSON)
						free(p);
					#endif
					}
					
					if(uploadflag)//发布成功
					{
						modbus_reg_tab[index].errFlag = 1;//首次发布采集失败成功
						modbus_reg_tab[index].uploadFlag=0;
						memset(modbus_reg_tab[index].reg,0,sizeof(modbus_reg_tab[index].reg));
					}
				}
			}
			else if(ret == 2)
			{
				if(comerr == 1)
				{
					log("why go here comerr!");
					return 4;
				}
				return 2;
			}

			index++;
		}
	}

	if(comerr)
	{
		log("comerr ret 4!!!");
		ret = 4;
	}

	return ret;
}

//serial

//7b 		03 		00 0a 		00 02 	ef 93		读持续寄存器
//设备地址	功能码	起始地址	个数	CRC16

//7b 		03 		04 		00 0b 00 16 d1 f8	返回
//设备地址	功能码	字节数	数据		CRC16
//7b 83 02 e1 28 //非法地址(读取超过范围)
//7b 81 01 a0 49 //非法功能(设备上没实现)

/*
01  非法功能 		//设备未实现
02  非法数据地址	//访问地址超过范围
03  非法数据值 		
04  从站设备故障 
05  确认 
06  从属设备忙 
08  存储奇偶性差错 
0A  不可用网关路径 
0B  网关目标设备响应失败 

//tcp/udp
Tx
00 22 			00 00 				00 06 7B 		04 		00 0A 	 00 02
															起始地址 个数
Rx
00 22 			00 00 				00 07 7B		04 		04 		12 34 56 78 
00 00 			00 00 				00 07 7B 		04 		04 		12 34 56 78 
事务元标识符    协议标识符(0,modbus)长度  slave地址 功能码  字节数  数据
*/

//S1-S3
static char* get_channel_prefix(char *str)
{
	if(str==NULL)
		return NULL;
	
	static char prefix[20]={0};
	int len = 0;
	
	char *p = str,*q = str;

	if( (p=strstr(str,"-")!=NULL) && p!=q)
	{
		len = p-q-1;
		memcpy(prefix,str,len);
	}
	else
		strcpy(prefix,str);

	//APP_TRACE("prefix:%s",prefix);
	return prefix;
}


//这函数写的很烂,到时可能得改

static char* get_channelid(int count,char* str,int index)
{
	static char channelid[20]={0};
		
	if( count >1)
		sprintf(channelid,"%s%d",get_channel_prefix(str),index);
	else
		strcpy(channelid,get_channel_prefix(str));
	
	return channelid;
}

//处理阈值浮点数问题,大于阀值返回1
static int check_threshold(float val,char* threshold)
{
	int ret = 0;

	if( val > atof(threshold) )
			ret = 1;

	#if 0
	if(strstr(threshold,"."))
	{
		if( (float)val > atof(threshold) )
			ret = 1;
	}
	else
	{
		if( val > atoi(threshold) )
			ret = 1;
	}
	#endif
	

	return ret;
}

//7b 01 01 01 89 50 
//7b 01 01 03 08 91 

static int process_coils_reg_ack(int index,char *buf,int cnt)
{
	//int need_to_publish = 0;
	int val,value1,value2,i,j;
	int ret=0;
	USHORT bytecnt = 0;
	memcpy(&bytecnt, &buf[2], 1);

	UCHAR tmpval[100]={0};

	//每个位分开上传?

	int upFlag=0;

	//根据个数计算

	//分解到tmpval
	for(i=0;i<bytecnt;i++)
	{
		for(j=0;j<8;j++)
		{
			tmpval[j] = ( (buf[3+i] & (1 << j)) ) >> j;//modbus_reg_tab[index].reg[j]
			//log("tmpval[%d]:%d",j,tmpval[j]);
		}
	}

	
	for(i=0,j=0;i<cnt;i++)
	{
		j++;
		upFlag = 0;
		value1 = tmpval[i];
		value2 = modbus_reg_tab[index].reg[i];
		
		APP_TRACE("value1:%d,value2:%d",value1,value2);
		
		val = (value1 > value2) ? (value1-value2):(value2-value1);//绝对值

		if(modbus_reg_tab[index].uploadFlag!=1)//首次直接上传,后续需要判断阈值
		{
			APP_TRACE("%d,process_coils_reg_ack first time publish",index+1);
			upFlag = 1;
		}
		//判断阀值为0的情况 数据变化才上传
		else if(strcmp(modbus_reg_tab[index].threshold,"0")==0)
		{
			if(val > 0)
			{
				APP_TRACE("process_coils_reg_ack flag = 2\n");
				upFlag = 2;
			}
			else
			{
				APP_TRACE("process_coils_reg_ack threshold 0,and value not change\n");
			}
		}
		else if(check_threshold((float)val,modbus_reg_tab[index].threshold))//处理阈值浮点数问题
		{
			upFlag = 3;
			APP_TRACE("%d,process_coils_reg_ack upFlag = 3 ",index+1);
		}
		else
		{
			//APP_TRACE("equal not upload");
		}

		int uploadflag = 0;
		if(upFlag > 0)
		{
			//APP_TRACE("upFlag:%d",upFlag);
		#if DISABLE_JSON
			char p[10]={0};
			sprintf(p,"%d",(short)value1);
		#else
			char *p = get_monitor_unit_acq_value_json(value1,1,0,get_channelid(cnt,modbus_reg_tab[index].channelID,j));
		#endif

			char topicStr[512]={0};

			if(check_channelID_unique(modbus_reg_tab[index].slv_addr,modbus_reg_tab[index].channelID)==0)
			{
				sprintf(topicStr,"%s/%s/%s%s/%s",SAMPLE_VAL,
					nvram_safe_get("monitorid"),
					nvram_safe_get("acqid"),
					modbus_reg_tab[index].slv_addr,
					get_channelid(cnt,modbus_reg_tab[index].channelID,j));
			}
			else
			{
				sprintf(topicStr,"%s/%s/%s/%s",SAMPLE_VAL,
					nvram_safe_get("monitorid"),
					nvram_safe_get("acqid"),
					get_channelid(cnt,modbus_reg_tab[index].channelID,j));
			}
			
			APP_TRACE("topicStr:%s\n%s",topicStr,p);

			if(mqtt_send_publish(g_sock,topicStr,p,strlen(p))<0)
			{
				log("publish fail================");
				ret = 2;
			}
			else
				uploadflag = 1;
			
		#if !(DISABLE_JSON)
			free(p);
		#endif

			//publish
			if(uploadflag)//发布成功
			{
				modbus_reg_tab[index].reg[i]   = tmpval[i];

				APP_TRACE("j:%d,cnt:%d",j,cnt);
				
				if(upFlag==1)
				{
					if(j==cnt)
					{
						modbus_reg_tab[index].uploadFlag = 1;
						modbus_reg_tab[index].errFlag = 0;
						APP_TRACE("coils_reg first time upload ok");
					}
				}
				
				//APP_TRACE("%d,process_coils_reg_ack publish ok",index);
				ret = 1;
			}
			else
			{
				APP_TRACE("***** process_coils_reg_ack publish fail",index);
				ret = 2;
			}
		}
		
	}

	return ret;
}

/*
	{ 
		"monitoringUnitId": "u-wei",      //监控单元 ID 
		"sampleUnitId": "rack-1",        //采集单元 ID 
		"channelId": "u-1",          //采集通道 ID 
		"value": "1234567890",        //采集值，资产标签 
		"timestamp": "2014-10-01T12:00:00Z", //采集时间（UTC） 
		"cov": true,            //变化数据 
		"state": 0             //采集状态 
	}
*/

static int process_hold_reg_int(int index, char * buf, int cnt)
{
	//int need_to_publish = 0;
	int val,value1,value2;
	int i,j=0;
	int ret=0;
	USHORT bytecnt = 0;
	memcpy(&bytecnt, &buf[2], 1);

	int upFlag=0;

	//设备地址	功能码	字节数	数据		CRC16
	//7b 		03 		04 		00 0b 00 16 d1 f8
	
	for(i=0;i<bytecnt;i+=2)
	{
		j++;
		upFlag = 0;
		
		//APP_TRACE("value1: %#x %#x",(UCHAR)buf[3+i],(UCHAR)buf[3+i+1]);
		
		value1 = ((UCHAR)buf[3+i] << 8) | (UCHAR)buf[3+i+1];//data start from buf[3]
		value2 =  (modbus_reg_tab[index].reg[i]<<8) | modbus_reg_tab[index].reg[i+1];

		APP_TRACE("int value1:%d,value2:%d",(short)value1,(short)value2);
		
		val = (value1 > value2) ? (value1-value2):(value2-value1);//绝对值

		if(modbus_reg_tab[index].uploadFlag!=1)//首次直接上传,后续需要判断阈值
		{
			APP_TRACE("%d,process_hold_reg_ack first time publish",index+1);
			upFlag = 1;
		}
		//判断阀值为0的情况 数据变化才上传
		else if(strcmp(modbus_reg_tab[index].threshold,"0")==0)
		{
			if(val > 0)
			{
				APP_TRACE("process_hold_reg_ack, flag = 2 value change need to upload\n");
				upFlag = 2;
			}
			else
			{
				//APP_TRACE("process_hold_reg_ack threshold 0,and value not change\n");
			}
		}
		else if(check_threshold((float)val,modbus_reg_tab[index].threshold))//处理阈值浮点数问题
		{
			upFlag = 3;
			APP_TRACE("%d,process_hold_reg_ack flag = 3 need to report",index+1);
		}
		else
		{
			//APP_TRACE("equal not upload");
		}

		int uploadflag = 0;
		
		if(upFlag > 0)
		{
			APP_TRACE("upFlag:%d",upFlag);
		#if DISABLE_JSON
			char p[10]={0};
			sprintf(p,"%d",(short)value1);
		#else
			char *p = get_monitor_unit_acq_value_json(value1,1,0,get_channelid(cnt,modbus_reg_tab[index].channelID,j));
		#endif

			char topicStr[512]={0};
			if(check_channelID_unique(modbus_reg_tab[index].slv_addr,modbus_reg_tab[index].channelID)==0)
			{
				sprintf(topicStr,"%s/%s/%s%s/%s",SAMPLE_VAL,
				nvram_safe_get("monitorid"),
				nvram_safe_get("acqid"),
				modbus_reg_tab[index].slv_addr,
				get_channelid(cnt,modbus_reg_tab[index].channelID,j));
			}
			else
			{
				sprintf(topicStr,"%s/%s/%s/%s",SAMPLE_VAL,
					nvram_safe_get("monitorid"),
					nvram_safe_get("acqid"),
					get_channelid(cnt,modbus_reg_tab[index].channelID,j));
			}
		
			APP_TRACE("topicStr:%s\n%s",topicStr,p);

			if(mqtt_send_publish(g_sock,topicStr,p,strlen(p))<0)
			{
				log("publish fail================");
				ret = 2;
			}
			else
				uploadflag = 1;
			
		#if !(DISABLE_JSON)
			free(p);
		#endif
		
			//publish
			if(uploadflag)//发布成功
			{
				modbus_reg_tab[index].reg[i]   = (UCHAR)buf[3+i];
				modbus_reg_tab[index].reg[i+1] = (UCHAR)buf[3+i+1];

				//APP_TRACE("j:%d,bytecnt:%d",j,bytecnt);
				
				if(upFlag==1)
				{
					if( j == (bytecnt/2) )
					{
						APP_TRACE("hold_reg first time upload ok");
						modbus_reg_tab[index].uploadFlag = 1;
						modbus_reg_tab[index].errFlag = 0;
					}
				}
				
				//APP_TRACE("%d,process_hold_reg_ack publish ok",index);
				ret = 1;
			}
			else
			{
				APP_TRACE("**** process_hold_reg_ack publish fail",index);
				ret = 2;
			}
		}
		
	}

	return ret;
}

static int process_hold_reg_float(int index, char * buf, int cnt)
{
	//int need_to_publish = 0;
	float val,value1,value2;
	int i,j=0;
	int ret=0;
	USHORT bytecnt = 0;
	memcpy(&bytecnt, &buf[2], 1);

	int upFlag=0;

	//设备地址	功能码	字节数	数据		CRC16
	//7b 		03 		04 		00 0b 00 16 d1 f8
	
	for(i=0;i<bytecnt;i+=4)
	{
		if( !((bytecnt - i) >=4) )//has at least 4 bytes to read
			break;
		
		j++;
		upFlag = 0;
		
		//APP_TRACE("value1: %#x %#x",(UCHAR)buf[3+i],(UCHAR)buf[3+i+1]);
		unsigned char fval1[4]={0},fval2[4]={0};
		fval1[0] = buf[3+i+1];
		fval1[1] = buf[3+i];
		fval1[2] = buf[3+i+3];
		fval1[3] = buf[3+i+2];

		fval2[0] = modbus_reg_tab[index].reg[i+1];
		fval2[1] = modbus_reg_tab[index].reg[i];
		fval2[2] = modbus_reg_tab[index].reg[i+3];
		fval2[3] = modbus_reg_tab[index].reg[i+2];

		value1 = *((float*)fval1);
		value2 = *((float*)fval2);
		//value1 = ((UCHAR)buf[3+i] << 8) | (UCHAR)buf[3+i+1];//data start from buf[3]
		//value2 =  (modbus_reg_tab[index].reg[i]<<8) | modbus_reg_tab[index].reg[i+1];
		
		val = (value1 > value2) ? (value1-value2):(value2-value1);//绝对值

		APP_TRACE("float value1:%.2f,value2:%.2f,val:%.2f",value1,value2,val);

		if(modbus_reg_tab[index].uploadFlag!=1)//首次直接上传,后续需要判断阈值
		{
			APP_TRACE("%d,process_hold_reg_ack first time publish",index+1);
			upFlag = 1;
		}
		//判断阀值为0的情况 数据变化才上传
		else if(strcmp(modbus_reg_tab[index].threshold,"0")==0)
		{
			if(val > (float)0)
			{
				APP_TRACE("process_hold_reg_ack, flag = 2 value change need to upload\n");
				upFlag = 2;
			}
			else
			{
				//APP_TRACE("process_hold_reg_ack threshold 0,and value not change\n");
			}
		}
		else if(check_threshold(val,modbus_reg_tab[index].threshold))//处理阈值浮点数问题
		{
			upFlag = 3;
			APP_TRACE("%d,process_hold_reg_ack flag = 3 need to report",index+1);
		}
		else
		{
			//APP_TRACE("equal not upload");
		}

		int uploadflag = 0;
		
		if(upFlag > 0)
		{
			APP_TRACE("upFlag:%d",upFlag);
		#if DISABLE_JSON
			char p[10]={0};
			sprintf(p,"%.2f",value1);
		#else
			//json should modify again,value1 -> float
			char *p = get_monitor_unit_acq_value_json(value1,1,0,get_channelid(cnt/2,modbus_reg_tab[index].channelID,j));
		#endif

			char topicStr[512]={0};
			if(check_channelID_unique(modbus_reg_tab[index].slv_addr,modbus_reg_tab[index].channelID)==0)
			{
				sprintf(topicStr,"%s/%s/%s%s/%s",SAMPLE_VAL,
					nvram_safe_get("monitorid"),
					nvram_safe_get("acqid"),
					modbus_reg_tab[index].slv_addr,
					get_channelid(cnt/2,modbus_reg_tab[index].channelID,j));
			}
			else
			{
				sprintf(topicStr,"%s/%s/%s/%s",SAMPLE_VAL,
					nvram_safe_get("monitorid"),
					nvram_safe_get("acqid"),
					get_channelid(cnt/2,modbus_reg_tab[index].channelID,j));  // 2 reg 1 float
			}
		
			APP_TRACE("topicStr:%s\n%s",topicStr,p);

			if(mqtt_send_publish(g_sock,topicStr,p,strlen(p))<0)
			{
				log("publish fail================");
				ret = 2;
			}
			else
				uploadflag = 1;
			
		#if !(DISABLE_JSON)
			free(p);
		#endif
		
			//publish
			if(uploadflag)//发布成功
			{
				modbus_reg_tab[index].reg[i]   = (UCHAR)buf[3+i];
				modbus_reg_tab[index].reg[i+1] = (UCHAR)buf[3+i+1];
				modbus_reg_tab[index].reg[i+2] = (UCHAR)buf[3+i+2];
				modbus_reg_tab[index].reg[i+3] = (UCHAR)buf[3+i+3];

				//APP_TRACE("j:%d,bytecnt:%d",j,bytecnt);
				
				if(upFlag==1)
				{
					if( j == (bytecnt/4) )
					{
						APP_TRACE("hold_reg first time upload ok");
						modbus_reg_tab[index].uploadFlag = 1;
						modbus_reg_tab[index].errFlag = 0;
					}
				}
				
				//APP_TRACE("%d,process_hold_reg_ack publish ok",index);
				ret = 1;
			}
			else
			{
				APP_TRACE("**** process_hold_reg_ack publish fail",index);
				ret = 2;
			}
		}
		
	}

	return ret;
}

static int process_hold_reg_ack(int index,char *buf,int cnt)
{
	if(modbus_reg_tab[index].datatype == 1)
		return process_hold_reg_float(index,buf,cnt);
	else
		return process_hold_reg_int(index,buf,cnt);
}

/*
跟功能码有关

返回值: 

-1: crc错误
 1:	采集失败,或指令有误
 2: 采集成功,发布失败
 3: 采集成功,发布成功

*/
int modbus_master_data_unpack(int index,unsigned char *buf, int len, int cnt)
{
	USHORT crc, crc_rcev;

	int ret = 0;
	
	//APP_DUMP_BUFFER(len, buf);
	
	crc = CRC16(buf, len - 2);
	memcpy(&crc_rcev, &buf[len - 2], 2);
	
	if (crc != crc_rcev)
	{
		APP_TRACE("%s,crc err!",__FUNCTION__);
		return -1;
	}
	
	UCHAR fucnc = buf[1];
	
	switch (fucnc) 
	{
		case MODBUS_MASTRT_READ_COILS:
		case MODBUS_MASTRT_READ_DISCRETE:
		{
			if(fucnc == MODBUS_MASTRT_READ_COILS)
				APP_TRACE("==========READ_COILS ack==========");
			else
				APP_TRACE("==========READ_DISCRETE ack==========");

			int tmpval = process_coils_reg_ack(index,buf,cnt);

			if(tmpval==1)
				ret = 3;//采集并发布成功
			else if(tmpval==2)
				ret = 2;//采集成功,发布失败
				
			break;
		}
		
		case MODBUS_MASTRT_READ_HOLDREQ:
		case MODBUS_MASTRT_READ_INPUTREQ:
		{
			if(fucnc == MODBUS_MASTRT_READ_HOLDREQ)
				APP_TRACE("==========READ_HOLDREQ ack==========");
			else
				APP_TRACE("==========READ_INPUTREQ ack==========");

			int tmpval = process_hold_reg_ack(index,buf,cnt);

			if(tmpval==1)
				ret = 3;//采集并发布成功
			else if(tmpval==2)
				ret = 2;//采集成功,发布失败

			break;
		}
		
		//error==========================================
		case (MODBUS_MASTRT_READ_COILS|0x80):
		case (MODBUS_MASTRT_READ_DISCRETE|0x80):
		{
			if(fucnc == (MODBUS_MASTRT_READ_COILS|0x80))
				APP_TRACE("*** READ_COILS error:%02d",buf[2]);
			else
				APP_TRACE("*** READ_DISCRETE error:%02d",buf[2]);
			
			ret = 1;
			break;
		}
	
		case (MODBUS_MASTRT_READ_HOLDREQ|0x80):
		case (MODBUS_MASTRT_READ_INPUTREQ|0x80):
		{
			if(fucnc==(MODBUS_MASTRT_READ_HOLDREQ|0x80))
				APP_TRACE("*** READ_HOLDREQ error:%02d",buf[2]);
			else
				APP_TRACE("*** READ_INPUTREQ error:%02d",buf[2]);
			ret = 1;
			break;
		}
		

		default:
			APP_TRACE("******* functionCode:0x%02x not process**********",buf[1]);
			break;
	}

	return ret;
}

int init_com_port()
{
	int ret = -1;
	struct com_param param;
	
	get_webconf(&gWebConf);
	int fd = open_port(pCom1);
	
	if(fd < 0)
	{
		APP_TRACE("%s,port open error",__FUNCTION__);
		return ret;
	}

	if(0==parse_com_conf(&gWebConf,&param))
	{
		APP_TRACE("%s,parse_com error",__FUNCTION__);
		return ret;
	}

	if(0==setup_com(fd,param.speed,param.databits,param.stopbits,param.parity,param.flowctrl))
	{
		APP_TRACE("%s,setup %s err",__FUNCTION__,pCom1);
		return ret;
	}

	APP_TRACE("%s,%s Open ok",__FUNCTION__,pCom1);
	
	return fd;
}

int init_serial()
{
	int ser_fd = -1;
	//memset(&modbus_reg_tab,0,sizeof(modbus_reg_tab));

	AcqTimeout = 0;

	struct timeval tv;
	tv.tv_sec=1;
	tv.tv_usec=0;
	
	//untimeout(acq_timeout,NULL);
	//timeout(acq_timeout,NULL,tv);
	
	if( (ser_fd = init_com_port() ) < 0)
		return -1;

	return ser_fd;
}

int firsttime=1;

#if 0

int modbus_process(int serfd,int intv,int sock)
{
	int ret = 0;
	
	//write(serialfd, "hello com1\n", strlen("hello com1\n"));

	if( serfd < 0 )
		return 4;

	g_sock = sock;

	log("g_sock:%d\n",g_sock);
	
	struct timeval tv;
	
	//usleep(500000);
	calltimeout();
	
	if (AcqTimeout == 1)
	{
		ret = process_ser_data(serfd,sock);//modbus_master_data_collection(serfd);

		if(ret==2)//采集成功,发布失败
		{
			//重新初始化socket
			return 2;
		}
		else if(ret==4)
		{
			log("need to reinit ser!!!!!!!");
			return 4;//重新初始化串口
		}
		else
		{
		#if 0
			if(firsttime && (ret==3))//首次启动后能通信后发布一个采集状态正常的主题
			{
				firsttime = 0;
			#if DISABLE_JSON
				char *p = "0";
			#else
				char *p = get_monitor_unit_state_json(0,1,1,"_","_stat",1);
			#endif
			
				char topicStr[512]={0};
				sprintf(topicStr,"%s/%s/_/_state",SAMPLE_VAL,
						nvram_safe_get("monitorid"));

				if(mqtt_send_publish(g_sock,topicStr,p,strlen(p))<0)
					ret = 2;
			
			
				APP_TRACE("topicStr:%s\n%s",topicStr,p);
			
			#if !(DISABLE_JSON)
				free(p);
			#endif
			}
		#endif
		}
		
		AcqTimeout = 0;
		tv.tv_sec= intv;
		tv.tv_usec=0;
		untimeout(acq_timeout,NULL);
		timeout(acq_timeout,NULL,tv);
		

		log("--------------%s get ser data-------------------\n",get_time_stamp(0));
	}

	return ret;

}
#endif

