#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <string.h>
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
//for socket
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <math.h>
#include <netinet/tcp.h>

#include <sys/ipc.h>
#include <sys/shm.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include "moduletype.h"
#include "timeout.h"
#include "common.h"

#define IODATA1    0xF003001C
#define WATCHDOG_BIT (1<<12)

#define ok_error(num) ((num)==EIO)

#define	NO_PARITY	0
#define	ODD_PARITY	1
#define	EVEN_PARITY	2


void fatal_error(const char *format,...);
/*
*  timer functions
*/
void APP_TRACE(const char *format,...);

char szRcvBuf[BUF_SIZE+1+16];//left 5 bytes for dtu format

char szSndBuf[BUF_SIZE+1+16];

struct callout *pcallout=NULL;

int modulefd;
int newfd = -1;

//#define HAVE_NONL  1
/*
*Macros
*/
#define MODE_SER2NET  1
#define MODE_ETH2PPP  3
#define MODE_SER2PPP  2
#define MODE_COMMON   4

#define Base_Addr	0x3FF0000

#define VPint	*(volatile unsigned int *)
#define VPshort	*(volatile unsigned short *)
#define VPchar	*(volatile unsigned char *)


/* ******************* */
/* I/O Ports Registers */
/* ******************* */
#define IOPMOD		(Base_Addr+0x5000)
#define IOPCON		(Base_Addr+0x5004)
#define IOPDATA		(Base_Addr+0x5008)
#define IOPCON1		(Base_Addr+0x500C)

#define LOWER_TTL  0
#define HIGHER_TT  1

int set_keepalive_arg(int sock,int idle,int interval,int count);
/*
 * List of valid speeds.
 */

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


/* Table of CRC values for highorder byte */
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
/* Table of CRC values for loworder byte */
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

static unsigned char prvucMBCHAR2BIN( unsigned char ucCharacter )
{
    if( ( ucCharacter >= '0' ) && ( ucCharacter <= '9' ) )
    {
        return ( unsigned char )( ucCharacter - '0' );
    }
    else if( ( ucCharacter >= 'A' ) && ( ucCharacter <= 'F' ) )
    {
        return ( unsigned char )( ucCharacter - 'A' + 0x0A );
    }
    else
    {
        return 0xFF;
    }
}

unsigned short char2Hex(char *charStr, char *hexStr)
{
	unsigned short iLen=0;
	char *pTmp = strtok(charStr, " ");

	if(pTmp){
		do{
			if(strlen(pTmp)==2){
				hexStr[iLen] = prvucMBCHAR2BIN(pTmp[0])*16 + prvucMBCHAR2BIN(pTmp[1]);
			}else if(strlen(pTmp)==1){
				hexStr[iLen]=prvucMBCHAR2BIN(pTmp[0]);
			}
			printf("%.2X ", hexStr[iLen]);
			iLen++;
			pTmp = strtok(NULL, " ");
		}while(pTmp);
		printf("\n");

		return iLen;
	}else{
		return 0;
	}
}

/*
*Connect
*return: 1--succ, 0--fail
*/
int ConnectWithTimeLimit(int *sockfd,int iRetryTimes,int iRetryInterval,char *szDst,unsigned int uiRemPort)/*(struct sockaddr_in *)addrDst*/ 
{
	int i; 
	int iRet;
	int status;
	struct hostent *hp;
	struct sockaddr_in host;
	int	err; 
    	int errlen; 
//	int sockfd;
	struct timeval timeout={3,0};
    	fd_set mask;

	
	iRet=0;
	status=-1;
	*sockfd=-1;

	if((iRetryTimes<1) || (iRetryInterval<1) || (0==uiRemPort) || 0==strlen(szDst))
	{
		APP_TRACE("invalid param");
		return 0;
	}


	
	host.sin_family=AF_INET; 
//	host.sin_addr.s_addr=htonl(addr); 
	host.sin_port=htons(uiRemPort); 
	APP_TRACE("Connect %s:%u",szDst,uiRemPort);
	if(inet_aton(szDst,&host.sin_addr))
	{
		//dot notation ip string,  do nothing
		;
	}
	else
	{
		//dns get ip

		hp = gethostbyname(szDst);
		if (!hp) {
			/*
			(void)fprintf(stderr,
			    "ping: unknown host %s\n", target);

            */
			 APP_TRACE("unknown host %s", szDst);
			return 0;
		}
		host.sin_family = hp->h_addrtype;
		if (hp->h_length > (int)sizeof(host.sin_addr)) {
			hp->h_length = sizeof(host.sin_addr);
		}
		memcpy(&host.sin_addr, hp->h_addr, hp->h_length);
		APP_TRACE("Resolved: %s[%s]",szDst,inet_ntoa(*(struct in_addr *)&host.sin_addr.s_addr));


	}

	if ( (*sockfd=socket(AF_INET,SOCK_STREAM,0))<0 ) 
	{ 
		APP_TRACE("create sock err"); 
		iRet=0;
		goto connect_out; 
	}

	/* O_NDELAY = FNDELAY = O_NONBLOCK */ 
	
	if(fcntl(*sockfd,F_SETFL,O_NDELAY) < 0 ) 	/* non_block socket */ 
	{ 
		APP_TRACE("set sock non_block error"); 
		iRet=0;
		APP_TRACE("fcntl err");
		goto connect_out; 
		
	} 

	for(i=0;i<iRetryTimes;i++) 
	{ 	
        	errno=0;
	//	APP_TRACE("connect time %d",i);
		usleep(20000);
		status=connect(*sockfd,(struct sockaddr *)&host,sizeof(host)); 
		if(-1==status)
		{
			if(EINPROGRESS!=errno)
			{
				APP_TRACE("connect err %d", errno);
				iRet=0;
				continue;
//				goto connect_fail;
			}
		}

		timeout.tv_sec=iRetryInterval; 
		timeout.tv_usec=0; 		/* timeout value*/ 
		FD_ZERO( & mask); 
		FD_SET(*sockfd,& mask);
		status=select(*sockfd+1,(fd_set *)0, &mask, (fd_set *)0,& timeout); 

		switch(status) 
		{ 
			case -1: 
				APP_TRACE("select err"); 
				iRet=0;
//				goto connect_fail;
				break;				
				
			case 0: 				/* connect timeout */ 
				APP_TRACE("connect tmout"); 
				iRet=0;
//				goto connect_fail;
				break;				

			default: 			/*success */ 
				if( FD_ISSET(*sockfd,&mask) ) 
				{ 
					err=1; 
#ifdef HAVE_QCA9531
					socklen_t len;
					len = sizeof (err);
					getsockopt(*sockfd,SOL_SOCKET,SO_ERROR,(void *)&err,&len);
#else
					errlen=1; 
					getsockopt(*sockfd,SOL_SOCKET,SO_ERROR,(char*)&err,(socklen_t *)&errlen); 
#endif
					if(err==0)
					{
						iRet=1;

						APP_TRACE("connected");
						goto connect_out;
					}
					else
						iRet=0;
				} 
                            break;
		} 
	}
connect_out:
//	          close(sockfd);
//buffalo add 20070316
                          if((iRet==0)&&(*sockfd>0))
                          {
                              close(*sockfd);
			      *sockfd=-1;
                          } 
//buffalo end
			  return (iRet);
}


void prefix_ipaddr_get(char *name, char *buf, int type)
{
	if (type == 1)
		sprintf(buf, "%d.%d.%d.",
			get_single_ip(nvram_safe_get(name), 0),
			get_single_ip(nvram_safe_get(name), 1),
			get_single_ip(nvram_safe_get(name), 2));
	if (type == 2)
		sprintf(buf, "%d.%d.", get_single_ip(nvram_safe_get(name), 0), get_single_ip(nvram_safe_get(name), 1));
}


#define WITH_PROMPT     1

unsigned short mdbssn = 0;
char AcqTimeout = 0;

static void acq_timeout(void *pargu)
{
	AcqTimeout= 1;
}

void add_acq_timer()
{
	APP_TRACE("modbus tcp master add timer");
	struct timeval tv;
	
	AcqTimeout = 0;
	
	tv.tv_sec = atoi(nvram_default_get("modbusInterval", "60"));
	tv.tv_usec= 0;
	untimeout(acq_timeout, NULL);
	timeout(acq_timeout, NULL, tv);
}

int mdbs_cmd_write(int fd,char *szCmdBuf, int cmdlen, unsigned char *szRespBuf,int iMaxRespLen,int iTmOut,int expect_len)
{
	int j,iRet;
	struct timeval tv_tm, tv_now;
	unsigned short crc, crc_rcev;
	int iTmOuts = iTmOut;
	
	errno=0;
	if(iMaxRespLen==0)		//not allowd
		return 0;
	
	//write(fd, szCmdBuf, cmdlen);
	send(fd, szCmdBuf, cmdlen, 0);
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
		//iRet=read(fd,szRespBuf+j,iMaxRespLen);
		iRet=recv(fd,szRespBuf+j,iMaxRespLen,0);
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
			APP_TRACE("len=%d, expect_len=%d", j, expect_len);
			if(expect_len==j) {
				crc = CRC16(szRespBuf, j - 2);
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
	close(fd);
	return -1;
}

int StringToHex(char *str, unsigned char *out, unsigned int *outlen)
{
	char *p = str;
	char high = 0, low = 0;
	int tmplen = strlen(p), cnt = 0;
	tmplen = strlen(p);
	if(tmplen%2 == 1){
		if((*p>='0')&&(*p<='9')){
			out[cnt] = *p - '0';
		}else if((*p>='a')&&(*p<='f')){
			out[cnt] = *p - 'a'+10;
		}else if((*p>='A')&&(*p<='F')){
			out[cnt] = *p - 'A'+10;
		}
		p++;
		cnt++;
		tmplen++;
	}

	while(cnt < (tmplen / 2)){
		high = ((*p > '9') && ((*p <= 'F') || (*p <= 'f'))) ? *p - 48 - 7 : *p - 48;
		low = (*(++ p) > '9' && ((*p <= 'F') || (*p <= 'f'))) ? *(p) - 48 - 7 : *(p) - 48;
		out[cnt] = ((high & 0x0f) << 4 | (low & 0x0f));
		p ++;
		cnt ++;
	}

	if(tmplen % 2 != 0) 
		out[cnt] = ((*p > '9') && ((*p <= 'F') || (*p <= 'f'))) ? *p - 48 - 7 : *p - 48;
	if(outlen != NULL)
		*outlen = tmplen / 2 + tmplen % 2;
	return tmplen / 2 + tmplen % 2;
}

int mdbstcp_cmd_write(int fd,int sn, char *szCmdBuf, int cmdlen, unsigned char *szRespBuf,int iMaxRespLen,int iTmOut,int expect_len)
{
	int j,iRet;
	struct timeval tv_tm, tv_now;

	int iTmOuts = iTmOut;
	int step = 0;
	
	errno=0;
	if(iMaxRespLen==0)		//not allowd
		return 0;
	if(fd<0)
		return -1;
	iRet = send(fd, szCmdBuf, cmdlen, 0);
	APP_TRACE("[%s]send %d bytes!!",__func__, iRet);
	APP_DUMP_BUFFER(cmdlen, szCmdBuf);
	if(iRet<0) return -1;
	usleep(20000);

	j=0;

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
		//iRet=recv(fd,szRespBuf+j,expect_len-j, 0);
		//APP_TRACE("[%s]recv %d",__func__, iRet);
		iRet=recv(fd,&ch,1, 0);
		if(iRet<0)
		{
#if 0
			if(!(errno == EINTR || errno == EAGAIN))//EAGAIN:Resource temporarily unavailable
			{	
				APP_TRACE("read err!");
				goto write_fail;
			}
			else
				usleep(10000);
#endif
				if(errno!=EAGAIN)
				{
					APP_TRACE("sockfd recv err");
					return -1;
				}
		}
		else if(iRet>0)
		{	
			if(step==0) {
				if(ch==sn) {
					step++;
					szRespBuf[j++] = ch;
				}
			}else {
				szRespBuf[j++] = ch;
				//j+=iRet;
				
				if(expect_len==j) {
					APP_TRACE("len=%d, expect_len=%d", j, expect_len);
					return j;
				}
				
				if(j>=iMaxRespLen)
				{
								return j;
				}	
			}		
		}
		else
		{
			continue;
		}
	}

	return j;

write_fail:
	return -1;
}

int c2i(char ch)
{
	if(isdigit(ch))
		return ch - 48;
	if( ch < 'A' || (ch > 'F' && ch < 'a') || ch > 'z' )
		return -1;
	if(isalpha(ch))
		return isupper(ch) ? ch - 55 : ch - 87;
	return -1;
}

int hex2dec(char *hex)
{
	int len;
    int num = 0;
    int temp;
    int bits;
    int i;

   	len = strlen(hex);

    for (i=0, temp=0; i<len; i++, temp=0)
    {
     	temp = c2i( *(hex + i) );
        bits = (len - i - 1) * 4;
        temp = temp << bits;
        num = num | temp;
   	}
	return num;
}

void mdbstcp_dev_list_init(void)
{
	INIT_LIST_HEAD(&mdbstcp_dev_list);
}

int mdbs_list_add(char *devaddr,  char *func , char *startaddr, char *cnt, char *datatype, char *portid)
{

	devlist_node_t *dev_elm;

	dev_elm = (devlist_node_t *)malloc(sizeof(devlist_node_t));

	dev_elm->devaddr= atoi(devaddr);

	dev_elm->func = atoi(func);
	dev_elm->startaddr = atoi(startaddr);
	strcpy(dev_elm->rgstoffset, startaddr);
	dev_elm->cnt = atoi(cnt);
	APP_TRACE("[mdbs_list_add]dev_elm->cnt:%d", dev_elm->cnt);
	dev_elm->datatype = atoi(datatype);
	strcpy(dev_elm->portid, portid);
	memset(dev_elm->databuf, 0, sizeof(dev_elm->databuf));
	dev_elm->recvFlag = 0;
	memset(dev_elm->recvbuf, 0, sizeof(dev_elm->recvbuf));
	list_add_tail(&dev_elm->dev_node, &mdbstcp_dev_list);

	return 0;

}

int mdbstcp_init_dev_list()
{
	char datalist[64]="";
	int ret = 0;
	
	mdbstcp_dev_list_init();

	sprintf(datalist,"mdbs_cmd");
	
	APP_TRACE("nvram get %s", datalist);
	char *wordlist = nvram_safe_get(datalist);
	static char word[256];
	memset(word,0,sizeof(word));
	char *next = NULL;
	foreach(word, wordlist, next) {
		char *port = word;
		if (!strlen(word)) {
			break;
		}

		char devaddr[10]="";
		char func[10] = "";
		char startaddr[10] = "";
		char s_cnt[10]="";
		char s_type[10]="";

		strcpy(devaddr, strsep(&port, ","));
		strcpy(func, strsep(&port, ","));
		strcpy(startaddr, strsep(&port, ","));
		strcpy(s_cnt, strsep(&port, ","));
		strcpy(s_type, strsep(&port, ","));
		mdbs_list_add(devaddr, func, startaddr, s_cnt, s_type, "portid");
		
		ret++;

	}
	return ret;
}

int mdbs_list_setval(unsigned char devaddr, unsigned char func, unsigned char *portid, unsigned char *buf, int len)
{
	devlist_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	APP_DUMP_BUFFER(len, (char *)buf);

	list_for_each_safe(list, q, &mdbstcp_dev_list)
	{
		dev_elm = list_entry(list, devlist_node_t, dev_node);
		if((dev_elm->devaddr==devaddr)&&(dev_elm->func==func)&&(!strcmp(dev_elm->portid, portid))) {
			APP_TRACE("dev_elm->devaddr:%d", dev_elm->devaddr);
			APP_DUMP_BUFFER(len, (char *)buf);
			memcpy(dev_elm->databuf, buf, len);
			
			if(dev_elm->datatype == 2||dev_elm->datatype == 3) {
				int l = 0;
				while(l<len) {
					//APP_TRACE("%s%d:%02x %02x", portid, l, buf[l], buf[l+1]);
					l+=2;
				}
			}else if(dev_elm->datatype == 4||dev_elm->datatype == 5||dev_elm->datatype == 6) {
				int l = 0;
				while(l<len) {
					//APP_TRACE("%s%d:%02x %02x %02x %02x", portid, l, buf[l], buf[l+1], buf[l+2], buf[l+3]);
					l+=4;
				}
			}
			break;
			//return 1;
		}
	}
	
	return 0;
	
}

void mdbs_data_proc(unsigned char dev, unsigned char fun, unsigned char *buf, int len, int i_type)
{
	int idx = 0;
	unsigned char val[512]="";

	APP_DUMP_BUFFER(len, (char *)buf);
	unsigned char devaddr = buf[idx];idx++;
	unsigned char func =  buf[idx];idx++;
	if(devaddr!= dev) return;
	if(func != fun) return;

	unsigned char num = buf[idx];idx++;
	
	memcpy(val, &buf[idx], num);
	APP_DUMP_BUFFER(num, (char *)val);

	mdbs_list_setval(devaddr, func, "portid", val, num);
	
	char nvramBuf[1024]={0};

	int iValue;
	if(i_type == 1){
		//iValue = hex2dec(val);
		//iValue = c2i(val[0]);
		iValue = (val[0]&0x000000ff);

		sprintf(nvramBuf, "%s%d ", nvram_safe_get("modbus_value"), iValue);
	}else if((i_type == 2) || (i_type == 3)){
		iValue = ((val[0]<<8)&0x0000ff00)+(val[1]&0x000000ff);
		sprintf(nvramBuf, "%s%d ", nvram_safe_get("modbus_value"), iValue);
	}
	else if((i_type == 4) || (i_type == 5) || (i_type == 6)){
		iValue = ((val[0]<<24)&0xff000000)+((val[1]<<16)&0x00ff0000)
						+((val[2]<<8)&0x0000ff00)+(val[3]&0x000000ff);
		if(i_type == 6){			
			float *ff = &iValue;
			sprintf(nvramBuf, "%s%f ", nvram_safe_get("modbus_value"), *ff);
		}else{
			sprintf(nvramBuf, "%s%d ", nvram_safe_get("modbus_value"), iValue);
		}
	}

	if(strlen(nvramBuf) > 0)
		nvram_set("modbus_value", nvramBuf);
}

int mdbstcp_master_read(int fd)
{
	char word[256]="";
	char *next;
	static unsigned char sn = 0;

	int acqtimeout = 1000;//ms
	
	char devlist[40*1000]="";
	char mdbs_cmd[64]="";

	sprintf(mdbs_cmd, "mdbs_cmd");

	strcpy(devlist, nvram_safe_get(mdbs_cmd));

	nvram_unset("modbus_value");
	nvram_unset("modbus_value_flag");

	foreach(word, devlist, next) {
		char *port = word;
		
		char devaddr[10]="";
		char func[10] = "";
		char startaddr[10] = "";
		char s_cnt[10]="";
		char s_type[10]="";

		int expect_len = 0, count=0;

		strcpy(devaddr, strsep(&port, ","));
		strcpy(func, strsep(&port, ","));
		strcpy(startaddr, strsep(&port, ","));
		strcpy(s_cnt, strsep(&port, ","));
		strcpy(s_type, strsep(&port, ","));

		unsigned char buf[256]="";
		int idx = 0;
		unsigned char function_code;
		buf[idx++] = sn;
		buf[idx++] = 0x00;
		buf[idx++] = 0x00;
		buf[idx++] = 0x00;
		buf[idx++] = 0x00;
		buf[idx++] = 0x06;
		
		buf[idx] = atoi(devaddr);idx++;
		buf[idx] = atoi(func);idx++;
		unsigned short start_addr = atoi(startaddr);
		start_addr = htons(start_addr);
		memcpy(&buf[idx], &start_addr, 2);idx+=2;
		unsigned short cnt;
		cnt = (unsigned short) atoi(s_cnt);
		if(atoi(s_type)>=4) {
			cnt*=2;
		}
		cnt = htons(cnt);
		memcpy(&buf[idx],&cnt, 2);idx+=2;
		/*USHORT usCRC16 = usMBCRC16( ( UCHAR * ) buf, idx );
		buf[idx] = ( UCHAR )( usCRC16 & 0xFF );idx++;
		buf[idx] = ( UCHAR )( usCRC16 >> 8 );idx++;*/

		function_code = atoi(func);
		expect_len,  count = atoi(s_cnt);
		if(function_code==0x01||function_code==0x02) {
			expect_len = 9+count/8+(count%8?1:0);
		}else if(function_code==0x03||function_code==0x04) {
			if(atoi(s_type)>=4) {
				expect_len = 9+count*4;
			}else {
				expect_len = 9+count*2;
			}
		}
		
		unsigned char szRespBuf[1024]="";
		APP_TRACE("expect_len:%d", expect_len);
		int recvlen = mdbstcp_cmd_write(fd, sn, buf,idx,szRespBuf,1024,acqtimeout,expect_len);
		if(recvlen>2) {
			APP_DUMP_BUFFER(recvlen, (char *)szRespBuf);
			if(szRespBuf[0] != sn) continue;

			mdbs_data_proc(atoi(devaddr), function_code, szRespBuf+6, recvlen-6, atoi(s_type));
			
			sn++;
		}
		else if(recvlen <0){
			APP_TRACE("[%s](%d)",__func__, __LINE__);
		}
		usleep(1000*10);
	}

	nvram_set("modbus_value_flag", "1");

	return 0;
}

static void *center_timer_ff_hander(void *arg)
{
	while(1)
	{
		center_process();
		sleep(10);
	}
}

int  center_create_thread(void)
{
	int ret ;
	pthread_t thread_id;
	
	APP_TRACE("pthread_create center_timer_hander ");
	ret = pthread_create(&thread_id, NULL, center_timer_ff_hander, NULL);
	if(ret != 0){
		APP_TRACE("create phread fail.\n");
		return -1;
    } 

	return 0;
}

void TcpClientProc(void)
{
	int sockfd = -1;
	int iRet;
	int iSelectRet;
	struct timeval tv;
	char server[80+1];
	int connect_err_cnt=0;
	sockfd=-1;
	int acqintv = atoi(nvram_default_get("modbusInterval", "60"));
	int remotePort = atoi(nvram_safe_get("modbus_tcp_remoteport"));

	strcpy(server, nvram_safe_get("modbus_tcp_remoteip"));

	if (strlen(server)==0 || !strcmp(server,"0.0.0.0"))
	{	
    	APP_TRACE("Remote IP configure err");
    	goto tcp_error_out;
	}

	if (remotePort<=0 || remotePort>65535 )
	{
		APP_TRACE("Remote Port configure err");
		goto tcp_error_out;
	}
		
	while (0==(iRet=ConnectWithTimeLimit(&sockfd,1,3,server,remotePort)))
	{
		if(connect_err_cnt++>4)
	   		goto tcp_error_out;
		
        sleep(5);
		strcpy(server, nvram_safe_get("modbus_tcp_remoteip"));

		if(0==iRet)
		{
			if(sockfd>0)
			{
				close(sockfd);
				sockfd=-1;
			}
		}
	}

	tv.tv_sec=acqintv;
	//tv.tv_usec=(acqintv%1000)*1000;
	
	//FD_ZERO(&read_sets);

	//if(sockfd>0)
	//	FD_SET(sockfd,&read_sets);
	//iMaxFd=sockfd+1;

	if(sockfd>0)
		set_keepalive_arg(sockfd, acqintv, acqintv, 5);

	//add_acq_timer();

	iSelectRet=-1;
	mdbstcp_init_dev_list();
	while(1)
	{
		if(tv.tv_sec>0)sleep(tv.tv_sec);
		//if(tv.tv_usec>0)usleep(tv.tv_usec);
		
		mdbstcp_master_read(sockfd);

		
	}//end of while(1)

tcp_error_out:

	   if(sockfd>0)
	   {
		   close(sockfd);
		   sockfd=-1;
	   }

	   APP_TRACE("TCP proc exit");
	   return;

}

int main(int argc, char *argv[])
{
	if (!nvram_match("modbus_tcp_enable","1")) {
		APP_TRACE("switch off modbus tcp master app");
		exit(0);
	}
		
	while(1)
	{
		APP_TRACE("enter main while");

		#ifdef HAVE_ModbusTcpMaster_PLC
		center_create_thread();
		#endif
		TcpClientProc();

		sleep(15);
	}	

	return 0;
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

int set_keepalive_arg(int sock,int idle,int interval,int count)
{
	int keepAlive = 1;//Éè¶¨KeepAlive 
	int keepIdle = 2;//¿ªÊ¼Ê×´ÎKeepAliveÌ½²âÇ°µÄTCP¿Õ±ÕÊ±¼ä
	int keepInterval = 2;//Á½´ÎKeepAliveÌ½²â¼äµÄÊ±¼ä¼ä¸ô
	int keepCount = 3;//ÅÐ¶¨¶Ï¿ªÇ°µÄKeepAliveÌ½²â´ÎÊý

	if(setsockopt(sock,SOL_SOCKET,SO_KEEPALIVE,(void*)&keepAlive,sizeof(keepAlive)) == -1) 
	{ 
	     printf("enable keepalive fail\n");        
	} 
	 
	if(setsockopt(sock,SOL_TCP,TCP_KEEPIDLE,(void *)&keepIdle,sizeof(keepIdle)) == -1) 
	{ 
	     printf("set keepidle fail\n");
	} 

	if(setsockopt(sock,SOL_TCP,TCP_KEEPINTVL,(void *)&keepInterval,sizeof(keepInterval)) == -1) 
	{
	 printf("set keepinterval fail\n");
	} 
	 
	if(setsockopt(sock,SOL_TCP,TCP_KEEPCNT,(void *)&keepCount,sizeof(keepCount)) == -1) 
	{
	 printf("set keepcnt fail\n");
	} 
	return 1;
}

