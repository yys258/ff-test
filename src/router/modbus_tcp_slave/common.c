#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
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

#include "timeout.h"
#include "common.h"
#include "list.h"

#include <termios.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <stdarg.h>
#include <syslog.h>


struct speed {
    int speed_int, speed_val;
} p101_speeds[] = {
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

static int p101_translate_speed (int bps)
{
    struct speed *speedp;

    if (bps != 0) {
	for (speedp = p101_speeds; speedp->speed_int; speedp++) {
	    if (bps == speedp->speed_int)
		return speedp->speed_val;
	}
	APP_TRACE("speed %d not support", bps);
    }
    return 0;
}

int p101_setup_com(int fd,int inspeed,int databits,int stopbits,int parity,int flowctrl)
{
	struct termios options;
	int speed;
	APP_TRACE("setup_com:speed %d databits %d stopbits %d parity %d flowctrl %d",inspeed,databits,stopbits,parity,flowctrl);
	if  ( tcgetattr( fd,&options)  !=  0)
	{
		APP_TRACE("tcgetattr err");
		goto setup_fail;
	}
	options.c_cflag |= (CLOCAL | CREAD);

	options.c_cflag &= ~CSIZE;
	switch (databits) 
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
    speed =p101_translate_speed(inspeed);
    if (speed) {
	cfsetospeed (&options, speed);
	cfsetispeed (&options, speed);
    }
	else
		goto setup_fail;


	switch (parity)
	{
	case 0:
		options.c_cflag &= ~PARENB;   // Clear parity enable 
	//	options.c_iflag &= ~INPCK;     // Enable parity checking 
                options.c_iflag &=~(INPCK |ISTRIP);
		break;
	
	case 1:
		options.c_cflag |= (PARODD | PARENB);   
		options.c_iflag |= INPCK;             // Disnable parity checking 
		break;
	case 2:
		options.c_cflag |= PARENB;     // Enable parity 
		options.c_cflag &= ~PARODD;   
		options.c_iflag |= INPCK;       // Disnable parity checking 
		break;

//	case 'S':
//	case 's':  //as no parity
//		options.c_cflag &= ~PARENB;
//		options.c_cflag &= ~CSTOPB;
//		break;

	default:
		APP_TRACE("Unsupported parity");
		goto setup_fail;
	}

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
		options.c_iflag |= (INPCK);//revise parity problem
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
    //options.c_iflag &= ~(IGNBRK | IGNPAR);
    //options.c_iflag &= ~PARMRK;
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);	
    //options.c_lflag &= ~(ISIG | ICANON | ECHO | ECHOE | ECHOK | ECHONL);
//tsb add 
#ifdef HAVE_NONL
	options.c_oflag &=~(ONLCR|OCRNL);
	options.c_lflag |= (ICANON );
#endif
	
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


int p10_setup_com(int fd,int inspeed,int databits,int stopbits,int parity,int flowctrl)
{
	struct termios options;
	int speed;
	//APP_TRACE("setup_com:speed %d databits %d stopbits %d parity %d flowctrl %d",inspeed,databits,stopbits,parity,flowctrl);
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
    speed = p101_translate_speed(inspeed);
    if (speed) {
	cfsetospeed (&options, speed);
	cfsetispeed (&options, speed);
    }
	else
		goto setup_fail;


	switch (parity)
	{
	case 0:
	
		options.c_cflag &= ~PARENB;   // Clear parity enable 
	//	options.c_iflag &= ~INPCK;     // Enable parity checking 
                options.c_iflag &=~(INPCK |ISTRIP);
		break;
	case 1:
	
		options.c_cflag |= (PARODD | PARENB);  // 设置为奇效验 
		options.c_iflag |= INPCK;             // Disnable parity checking 
		break;
	case 2:
		options.c_cflag |= PARENB;     // Enable parity 
		options.c_cflag &= ~PARODD;   // 转换为偶效验  
		options.c_iflag |= INPCK;       // Disnable parity checking 
		break;

	default:
		APP_TRACE("Unsupported parity");
		goto setup_fail;
	}

        switch ( databits )
        {
        case 8:
            options.c_cflag |= CS8;
            break;
        case 7:
            options.c_cflag |= CS7;
            break;
        default:
			APP_TRACE("Unsupported databits");
            //bStatus = FALSE;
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
	if ((parity != 0)&&(parity != 0))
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

int open_port(char *pPortPath)
{
      int fd;
      fd = open(pPortPath, O_RDWR | O_NOCTTY | O_NDELAY,0);
      if (fd == -1)
      {
		  APP_TRACE("lora_app: can not open port:%s", pPortPath);
		  return -1;
      }

      else
		   fcntl(fd, F_SETFL, 0);

      return (fd);
 }

char  *get_nvram_param(char *ori)
{
	char tmp[64]="";
	sprintf(tmp, "%s", ori);
	return nvram_safe_get(tmp);
}

void get_webconf(web_config_t *web_config)
{
	web_config->acq_protocol = atoi(get_nvram_param("acqsvr_usepro"));
	web_config->acq_phy_port = atoi(get_nvram_param("acqsvr_portsel"));
	//web_config->data_protocol = atoi(get_nvram_param("datasvr_usepro"));
	web_config->data_protocol = DATA_PROTOCOL_MODBUS_TCP;
	web_config->data_phy_port = atoi(get_nvram_param("datasvr_portsel"));
	APP_TRACE("acq proto:%d", web_config->acq_protocol );
	APP_TRACE("acq phy_port:%d", web_config->acq_phy_port );
	APP_TRACE("data proto:%d", web_config->data_protocol);
	APP_TRACE("data phy_port:%d", web_config->data_phy_port );
}

void get_com_param(com_param_t *param,  protye_t f)
{
	param->speed = atoi(get_nvram_param("com_baudrate"));
	param->databits = atoi(get_nvram_param("com_databit"));
	param->stopbits = atoi(get_nvram_param("com_stopbit"));
	param->parity = atoi(get_nvram_param("com_parity"));
	param->flowctrl = atoi(get_nvram_param("com_flowcontrol"));

	APP_TRACE("ttyUSB%d,baud:%d,databit:%d,stopbit:%d,parity:%d, flowctrl:%d",param->comidx, 
		param->speed, param->databits, param->stopbits, param->parity, param->flowctrl);
}

/*
*Connect
*return: 1--succ, 0--fail
*/
int connect_with_time_limit(int *sockfd,int iRetryTimes,int iRetryInterval,char *szDst,unsigned int uiRemPort)/*(struct sockaddr_in *)addrDst*/ 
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

	set_keepalive(*sockfd);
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
		usleep(20000);
        	errno=0;
	//	APP_TRACE("connect time %d",i);
		status=connect(*sockfd,(struct sockaddr *)&host,sizeof(host)); 
		if(-1==status)
		{
			if(EINPROGRESS!=errno)
			{
//				APP_TRACE("connect err");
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
				close(sockfd);
				iRet=0;
//				goto connect_fail;

				break;				

			default: 			/*success */ 

				if( FD_ISSET(*sockfd,&mask) ) 
				{ 
					err=1; 
					errlen=1; 
					getsockopt(*sockfd,SOL_SOCKET,SO_ERROR,(char*)&err,&errlen); 
					if(err==0)
					{
						iRet=1;
						//add by hjm 2013-1-17 connect status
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

int connect_server(char *svr, int port)
{
	int iRet, sockfd = -1;
	int connect_err_cnt = 0;

	iRet=connect_with_time_limit(&sockfd,1,2,svr, port);

	if (iRet == 0)
		return -1;

	return sockfd;
}


int set_keepalive(int sock)
{
        int keepAlive = 1;//设定KeepAlive 
#if 0	
        int keepIdle = 60;//开始首次KeepAlive探测前的TCP空闭时间 
        int keepInterval = 30;//两次KeepAlive探测间的时间间隔 
        int keepCount = 5;//判定断开前的KeepAlive探测次数 
#else	
        int keepIdle = 60;//开始首次KeepAlive探测前的TCP空闭时间 
        int keepInterval = 60;//两次KeepAlive探测间的时间间隔 
        int keepCount = 2;//判定断开前的KeepAlive探测次数 
#endif		
	int nodelay = 1;
        if(setsockopt(sock,SOL_SOCKET,SO_KEEPALIVE,(void*)&keepAlive,sizeof(keepAlive)) == -1) 
        { 
             APP_TRACE("enable keepalive fail\n");        
        } 
         
        if(setsockopt(sock,SOL_TCP,TCP_KEEPIDLE,(void *)&keepIdle,sizeof(keepIdle)) == -1) 
        { 
             APP_TRACE("set keepidle fail\n");
        } 

        if(setsockopt(sock,SOL_TCP,TCP_KEEPINTVL,(void *)&keepInterval,sizeof(keepInterval)) == -1) 
        {
	     APP_TRACE("set keepinterval fail\n");
        } 
         
        if(setsockopt(sock,SOL_TCP,TCP_KEEPCNT,(void *)&keepCount,sizeof(keepCount)) == -1) 
        {
	     APP_TRACE("set keepcnt fail\n");
        } 
#ifdef HAVE_SHANGHAIBANGBO
	  if(setsockopt(sock,SOL_TCP,TCP_NODELAY,(void *)&nodelay,sizeof(nodelay)) == -1) 
        {
	     APP_TRACE("set keepcnt fail\n");
        } else {
        	APP_TRACE("tcp nodelay!");
        }
#endif
}

void set_local_time(st_time_t *timeTmp)
{
	char cmd[128] = {0};
	time_t timep, timep0;
	time(&timep);
	
	int sec = (timeTmp->millisec_h*255+timeTmp->millisec_l)/1000;
	
	
	//sprintf(cmd, "rtc_tm ss %d %02d %02d %02d %02d %02d", timeTmp->year+2000, timeTmp->month, timeTmp->date,
	//	timeTmp->hour, timeTmp->min, sec);
	sprintf(cmd, "date -s %d%02d%02d%02d%02d.%02d", timeTmp->year+2000, timeTmp->month, timeTmp->date, timeTmp->hour, timeTmp->min, sec);
	APP_TRACE("settime:%s", cmd);
	return ;
	if(0 ==atoi(nvram_safe_get("timesync"))) {
		system(cmd);
		APP_TRACE("now:%s", cmd);
		nvram_set("timesync","1");
		APP_TRACE("exit");
	}
	
}

void get_local_time(st_time_t *timeTmp)
{
	time_t timep;
	struct tm *p;
	time(&timep);
	p=localtime(&timep);
	timeTmp->year = p->tm_year + 1900;
	timeTmp->month = p->tm_mon + 1;
	timeTmp->date = p->tm_mday;
	timeTmp->tm_wday = p->tm_wday ;
	timeTmp->hour = p->tm_hour;
	timeTmp->min = p->tm_min;
	timeTmp->millisec_h = p->tm_sec*1000/255;
	timeTmp->millisec_l = p->tm_sec*1000%255;
}

int find_file_by_name(char *devaddr, char *dataname, char *filename)
{
	FILE *fp = NULL;
	int ret = 0;
	char ch;
	int ii = 0, j=0;
	int num = 0;
	int stringlen = strlen(dataname);
	
	fp= fopen(filename, "r");

	if(fp) {
		while((ch = fgetc(fp))!= EOF) {
			if(ch == dataname[ii]) {
				ii++;
				if(ii == stringlen) {
					APP_TRACE("[%s]dataname=%s", __func__, dataname);
					
					fclose(fp);
					ret = 1;
					
				}
			}else {
				ii=0;
			}
		}
		fclose(fp);
	}
	return ret;
}

int find_file(char *devaddr, char *dataname, char *filename)
{
	memset(filename, 0, 128);
	sprintf(filename, "/tmp/elec_dev_%s.dat", devaddr);
	if(find_file_by_name(devaddr, dataname, filename))
		return 1;
	memset(filename, 0, 128);
	sprintf(filename, "/tmp/yx_dev_%s", devaddr);
	if(find_file_by_name(devaddr, dataname, filename))
		return 1;
	memset(filename, 0, 128);
	sprintf(filename, "/tmp/yc_dev_%s", devaddr);
	if(find_file_by_name(devaddr, dataname, filename))
		return 1;
	return 0;
}

int get_dataname(char *dataname, char *datatype, char *databuf, char *type, char *func)
{
	char ch;
	int num = 0;
	int stringlen = strlen(dataname);
	int i = 0, j= 0;
	return j;

}

 #define FILE_NAME "/tmp/root/dat.xml"


int str2hex(unsigned char *org, int len, unsigned char *out)
{
	int idx = 0, i = 0;

	while(i<len) {
		out[idx] = prvucMBCHAR2BIN(org[i])*16;i++;
		out[idx] +=prvucMBCHAR2BIN(org[i]);
		i++;
		idx++;
	}
	return idx;
	
}
void hex2str(unsigned char *org, int len, unsigned char *out)
{
	int i =0;
	int idx=0;
	char str[]="0123456789ABCDEF";
	

	while(i<len) {
		unsigned char tmp[2] = "";
		tmp[0] = str[org[i]/16];
		tmp[1] = str[org[i]%16];
		memcpy(out+idx, tmp, 2);
		idx+=2;
		i++;
	}
}


int  modbus_ascii2rtu(unsigned char *org, int orglen, unsigned char *out)
{
	int idx = 0,i=0;
	char *p = org;
	p++;
	while (i<(orglen-3)) {
		out[idx] = prvucMBCHAR2BIN(*(p++))*16+prvucMBCHAR2BIN(*(p++));
		idx++;
		i+=2;
		
	}
	
	int j;
	for (j=0;j<idx;j++) {
		APP_TRACE("%02x ", out[j]);
	}
	APP_TRACE("\n");
	return idx;
	
}

static void strupr(char *src, char *dst)
{
    int   i;

    i   =   0;
    while(dst[i]=src[i])
    {
          if( (dst[i]<='z') && (dst[i]>='a') )
				dst[i] = dst[i] - 'a' +  'A';
          i++;
    }

}

double str2float(char *str)
{
	double ret = 0.0000000, intp, intp1;
	char ints[32]="";
	char flts[32]="";
	
	char *p0 = str;
	char *p1=strstr(str, "-");
	char *p2 = strstr(str, ".");
	char *p3 = str;
	
	while(*p3!=0)p3++;
	if(p1) {
		if(p2)
			strncpy(ints, p1+1, p2-p1);
		else
			strncpy(ints, p1+1, p3-p1);
		intp = atoi(ints);
	}
	else {
		if(p2)
			strncpy(ints, p0, p2-p0);
		else
			strncpy(ints, p0, p3-p0);
		intp = atoi(ints);
	}
	if(!p2) {
		if(p1) 
			return 0.0 - intp;
		else 
			return intp;
	}
	
	p2++;
	if(p3>=p2)
		strncpy(flts, p2, p3-p2);

	int l = strlen(flts);

	int i;

	intp1 = 0.0;
	for(i=l-1;i>=0;i--) {
		intp1= (intp1+ (flts[i]-48))/10.0;
	}

	if(p1) 
	{
		ret = 0.0-(intp+intp1);
	}
	else
		ret = intp+intp1;
		
	
	return ret;
}

     
      
bool IsSocketClosed(int clientSocket)  
{  
     char buff[32];
     int recvBytes = recv(clientSocket, buff, sizeof(buff), MSG_PEEK);  
       
     int sockErr = errno;  
       
       
     if( recvBytes > 0) //Get data  
		return false;  
       
     if( (recvBytes == -1) && (sockErr == EWOULDBLOCK) ) //No receive data  
		return false;  
         
     return true;  
}  

int check_send_msg_fmt(unsigned char *buf, int len)
{

	if(buf[0]!=0x68) return 0;

	unsigned char datalen = buf[1];

	if(datalen+2 != len) return 0;

	return 1;
	
}

int sendtcpmsg(int skfd, unsigned char *buf, int len)
{
	if(skfd<0) return 0;
/*
	if(IsSocketClosed(skfd)) {
		APP_TRACE("socket closed");
		return 0;
	}else {
		;//APP_TRACE("establish");
	}
 */
 	if(check_send_msg_fmt(buf, len)) {
		return send(skfd, buf, len, MSG_NOSIGNAL);
 	}else {
 		APP_TRACE("pkg fmt err!!!");
		return 0;
 	}
}

int data_2_float(char *in, int len, char *out)
{

		long int tmpv, *repdata;
		memcpy(&tmpv, in, 4);
		float *tmpfv0, tmpfv1, result;
		tmpv = htonl(tmpv);
		tmpfv0 = &tmpv;
		tmpfv1 = *tmpfv0;


		APP_TRACE("original data:%f", tmpfv1);
		
		repdata = &tmpfv1;
		memcpy(out, repdata, 4);
		APP_DUMP_BUFFER(4, out);
		return 4;
	
}

#ifdef HAVE_Turkey_Ztelemetri
char mdbs_databuf[40000]="";

void init_mdbs_data(void)
{
	int i;

	for(i=0;i<=4;i++) {
		char tmpbuf[32]="";
		sprintf(tmpbuf, "addr_ctrl%d", i);
		if(strlen(nvram_safe_get(tmpbuf))>0) {
			strcpy(mdbs_databuf, nvram_safe_get(tmpbuf));
			return;
		}
	}
}

void get_data_from_mdbsbuf(char *name, char *maxout, char *minout)
{
	//char *wordlist = mdbs_databuf;
	extern unsigned char datalist[40000];
	char *wordlist = datalist;
	char word[256] = {0};
	char * next;
	
	if(strlen(wordlist) == 0)
	{
		APP_TRACE("config empty");
		return;
	}
	foreach(word, wordlist, next) {
		if(strlen(word)==0) break;
		char *port = word;
		char dataaddr[32]="";
		char dataname[64]="";
		char colltype[32]="";
		char value[32]="";
		char multiplier[32]="";
		char divider[32]="";
		char offset[32]="";
		char max[20]="";
		char min[20]="";

		/*strcpy(sladdr, strsep(&port, ","));
		strcpy(dataname, strsep(&port, ","));
		strcpy(func, strsep(&port, ","));
		strcpy(s_addr, strsep(&port, ","));
		strcpy(e_addr, strsep(&port, ","));
		strcpy(mul, strsep(&port, ","));
		strcpy(div, strsep(&port, ","));*/
		strcpy(dataaddr,strsep(&port,","));
		strcpy(dataname,strsep(&port,","));
		strcpy(colltype,strsep(&port,","));
		strcpy(multiplier,strsep(&port,","));
		strcpy(divider,strsep(&port,","));
		strcpy(offset,strsep(&port,","));
		strcpy(max, strsep(&port, ","));
		strcpy(min, strsep(&port, ","));

		if(strcmp(colltype, "36")) {
			continue;
		}
		if(!strcmp(dataname, name)) {
			strcpy(maxout, max);
			strcpy(minout, min);
			break;
		}

	}
	
}

int data_switch_float(char *in, int len, char *out, char *multiplier, char *divider, char *offset)
{
	if((strlen(multiplier)==0)||(strlen(divider)==0)) return;

		long int tmpv, *repdata;
		memcpy(&tmpv, in, 4);
		float *tmpfv0, tmpfv1, mult, divid, off,result;
		tmpv = htonl(tmpv);
		tmpfv0 = &tmpv;
		tmpfv1 = *tmpfv0;
		mult = (float)str2float(multiplier);
		divid = (float)str2float(divider);
		off =  (float)str2float(offset);
		if(divid == 0.0) {
			return 0;
		}
		result = tmpfv1*mult/divid+off;
		APP_TRACE("original data:%f, mut:%f,divid:%f, offset:%f, result:%f", tmpfv1, mult,divid, off, result);
		
		repdata = &result;
		memcpy(out, repdata, 4);
		APP_DUMP_BUFFER(4, out);
		return 4;
	
}



void calculation2float(char* in, char *multiplier, char *divider, char *offset, float *r)
{
	double ret = 0.0;

	if((strlen(multiplier)==0)||(strlen(divider)==0)) return ret;

		long int tmpv, *repdata;
		memcpy(&tmpv, in, 4);
		float *tmpfv0, tmpfv1, mult, divid, off;
		tmpv = htonl(tmpv);
		tmpfv0 = &tmpv;
		tmpfv1 = *tmpfv0;
		mult = (float)atof(multiplier);
		divid = (float)atof(divider);
		off =  (float)atof(offset);
		if(divid == 0.0) {
			return 0;
		}
		double result = tmpfv1*mult/divid+off;
		//APP_TRACE("[calculation2float]:%f, mut:%f,divid:%f, offset:%f, result:%f", tmpfv1, mult,divid, off, result);
		*r = (float)result;
		
	
}

#endif

void switch_buf(unsigned char *org, int len, unsigned char *out, unsigned char dattyp)
{
	int i = 0;
	int j = 0;
	unsigned char *dat = out;
	APP_TRACE("[%s]", __func__);
	while(i<len) {
		if(dattyp==3) {
			dat[j++] = org[i+1];
			dat[j++] = org[i];
			//dat[2] = out[0];
			//dat[3] = out[1];
			//memcpy(out, dat, 2);
			i+=2;
			
			
		}
		else if((dattyp == 5)||(dattyp==7)) {
			dat[j++] = org[i+2];
			dat[j++] = org[i+3];
			dat[j++] = org[i];
			dat[j++] = org[i+1];
			//memcpy(out, dat, 4);
			i+=4;
			
			
		}else {
			dat[j++] = org[i++];
		}

	}

	APP_DUMP_BUFFER(len, dat);
}


void switch_data_order(char *org, int len, char *out, unsigned char dattyp, char *coef)
{
	int num = len;

	int i=0,j=0;

	unsigned char tmpout[1024]="";

	
	if(nvram_match("bitorder","2")) {
	
		for(i=0;i<num;i+=2) {
			tmpout[j]=org[i+1];j++;
			tmpout[j]=org[i];j++;
			
		}
		memcpy(out, tmpout, len);
	} else {
		memcpy(tmpout, org, len);
		memcpy(out, org, len);
	}

	char dat[256] = "";
	j = 0;
	int f = 0;

	while(i<num) {
		if(dattyp==3) {
			dat[j++] = out[i+1];
			dat[j++] = out[i];
			//dat[2] = out[0];
			//dat[3] = out[1];
			//memcpy(out, dat, 2);
			i+=2;
			f = 1;
			
		}
		else if((dattyp == 5)||(dattyp==7)) {
			dat[j++] = out[i+2];
			dat[j++] = out[i+3];
			dat[j++] = out[i];
			dat[j++] = out[i+1];
			//memcpy(out, dat, 4);
			i+=4;
			f = 1;
			
		}else {
			dat[j++] = out[i++];
		}

	}
	memcpy(out, dat, len);

	

	if(strlen(coef)>0) {
		if(!strcmp(coef, "1")) return;
		if(!strcmp(coef, "1.0"))return;
		if(!strcmp(coef, "0.0"))return;
		if(!strcmp(coef, "0"))return;
		float f = (float)atof(coef);
		long int orgdata;
		memcpy(&orgdata, out, 4);
		orgdata= htonl(orgdata);
		float *tmpf = &orgdata;
		float tmpf1 = *tmpf;
		float result =tmpf1*f;
		long int *r = &result;
		long int r1 = *r;
		r1 = htonl(r1);
		memcpy(out, &r1, 4);
		APP_DUMP_BUFFER(4, out);
	}	
}

char iec_data[40000]="";
void iec_data_init(int chaid)
{
	char *wordlist;
	char addr_ctrl[64]="";
	sprintf(addr_ctrl,"collection_ctrl%d",chaid);
	wordlist = nvram_safe_get(addr_ctrl);
	strcpy(iec_data, wordlist);
}
void store_elec_data(unsigned char *buf, unsigned char  len)
{
	int i= 0, j=0, f=0, f1=0;
	static char word[256];
	char *next, *wordlist;

	wordlist = iec_data;
	unsigned char pkgaddr = buf[5];
	unsigned char infocnt = 0x7f&buf[7];
	unsigned int infoaddr0 = 0;
	int infoaddr_length = atoi(nvram_safe_get("info_addr_len"));

	
	if((buf[7]&0x80)==0x80) {
		APP_TRACE("[%s](%d)", __func__, __LINE__);
		memcpy(&infoaddr0, &buf[10], infoaddr_length);
		f = 1;
	}


	unsigned char *p = &buf[10];

	while (i<infocnt) {
		unsigned short infoaddr = 0;
		if(f) {
			infoaddr = infoaddr0+i;
			if(i==0) j+=infoaddr_length;
		} else {
		       APP_TRACE("[%s](%d)infoaddr_length=%d", __func__, __LINE__,infoaddr_length);
			memcpy(&infoaddr, p+j, infoaddr_length);j+=infoaddr_length;
		}

		foreach(word, wordlist, next) {
				char devaddr[10]="";
				char colladdr[10] = "";
				char colltype[10]="";
				char dataname[64] = "";
				
				char *port = word;
				if (strlen(port)==0)
					break;
				strcpy(devaddr, strsep(&port, ","));
				strcpy(colladdr, strsep(&port, ","));
				strcpy(colltype, strsep(&port, ","));
				strcpy(dataname, strsep(&port, ","));
				//APP_TRACE("[%s](%d)", __func__, __LINE__);
				if((atoi(devaddr) != pkgaddr)&&(atoi(devaddr) != htons(pkgaddr))) continue;
				if((atoi(colladdr) != infoaddr)&&(atoi(colladdr) != htons(infoaddr))) continue;
				//APP_TRACE("[%s](%d)", __func__, __LINE__);

				unsigned char databuf[10]="";
				memcpy(databuf,p+j,5);j+=5;
				//APP_DUMP_BUFFER(5,databuf);
				f1 = 1;
		}

		i++;
	}


}

void store_yc_data(unsigned char *buf, unsigned char  len)
{
	int i= 0, j=0, f=0, f1=0;
	static char word[256];
	char *next, *wordlist;

	wordlist = iec_data;
	unsigned char pkgaddr = buf[5];
	unsigned char infocnt = 0x7f&buf[7];
	unsigned int infoaddr0 = 0;
	int infoaddr_length = atoi(nvram_safe_get("info_addr_len"));

	
	if((buf[7]&0x80)==0x80) {
		memcpy(&infoaddr0, &buf[10], infoaddr_length);
		f = 1;
	}

	/*char filename[64]="";
	sprintf(filename,"/tmp/tmp_yc_dev_%d", pkgaddr);
	unlink(filename);

	char cmd[64]="";
	sprintf(cmd,"touch %s;chmod 777 %s",filename, filename);
	system(cmd);
	int filefd = open(filename, O_WRONLY|O_APPEND);*/
	int filefd;
		
	unsigned char *p = &buf[10];

	while (i<infocnt) {
		unsigned int infoaddr = 0;
		if(f) {
			infoaddr = infoaddr0+i;
			if(i==0) j+=infoaddr_length;
		} else {
			memcpy(&infoaddr, p+j, infoaddr_length);j+=infoaddr_length;
		}
		foreach(word, wordlist, next) {
				char devaddr[10]="";
				char colladdr[10] = "";
				char colltype[10]="";
				char dataname[64] = "";
				
				char *port = word;
				if (strlen(port)==0)
					break;
				strcpy(devaddr, strsep(&port, ","));
				strcpy(colladdr, strsep(&port, ","));
				strcpy(colltype, strsep(&port, ","));
				strcpy(dataname, strsep(&port, ","));
				APP_TRACE("[%s](%d)colladdr=%d,infoaddr=%d", __func__, __LINE__,atoi(colladdr),infoaddr);
				if((atoi(devaddr) != pkgaddr)&&(atoi(devaddr) != htons(pkgaddr))) continue;
				if((atoi(colladdr) != infoaddr)&&(atoi(colladdr) != htons(infoaddr))) continue;

				APP_TRACE("[%s](%d)", __func__, __LINE__);
				unsigned char databuf[10]="";
				if(buf[6]==0x15) {
					APP_TRACE("[%s](%d)", __func__, __LINE__);
					memcpy(databuf,p+j,2);j+=2;
				}else if(buf[6]==0x09) {
					APP_TRACE("[%s](%d)", __func__, __LINE__);
					memcpy(databuf,p+j,3);j+=3;
				}
				f1 =1;
				
		}
		i++;
	}
	//close(filefd);
	if(f1==1) {
		char filename0[64]="";
		sprintf(filename0, "/tmp/yc_dev_%d", pkgaddr);
		APP_TRACE("[%s](%d):del %s",__func__, __LINE__, filename0);
		unlink(filename0);
		char mvfilecmd[128]="";
		sprintf(mvfilecmd,"mv /tmp/tmp_yc_dev_%d  /tmp/yc_dev_%d", pkgaddr,pkgaddr);
		system(mvfilecmd);
		nvram_set("yc","1");
	}

}


void store_yx_data(unsigned char *buf, unsigned char  len)
{
	int i= 0, j=0, f=0, f1=0;
	static char word[256];
	char *next, *wordlist;

	wordlist = iec_data;
	unsigned char pkgaddr = buf[5];
	unsigned char infocnt = 0x7f&buf[7];
	unsigned int infoaddr0 = 0;
	int infoaddr_length = atoi(nvram_safe_get("info_addr_len"));

	
	if((buf[7]&0x80)==0x80) {
		memcpy(&infoaddr0, &buf[10], infoaddr_length);
		f = 1;
	}

	char filename[64]="";
	sprintf(filename,"/tmp/tmp_yx_dev_%d", pkgaddr);
	unlink(filename);

	char cmd[64]="";
	sprintf(cmd,"touch %s;chmod 777 %s",filename, filename);
	system(cmd);
	int filefd = open(filename, O_WRONLY|O_APPEND);
		
	unsigned char *p = &buf[10];
      APP_TRACE("[%s](%d)infocnt=%d, infoaddr_length=%d", __func__, __LINE__, infocnt, infoaddr_length);
	while (i<infocnt) {
		unsigned int infoaddr = 0;
		if(f) {
			infoaddr = infoaddr0+i;
			if(i==0) j+=infoaddr_length;
		} else {
			memcpy(&infoaddr, p+j, infoaddr_length);j+=infoaddr_length;
			//infoaddr = htonl(infoaddr);
		}
		foreach(word, wordlist, next) {
				char devaddr[10]="";
				char colladdr[10] = "";
				char colltype[10]="";
				char dataname[64] = "";
				//APP_TRACE("[%s](%d)word=%s", __func__, __LINE__, word);
				char *port = word;
				if (strlen(port)==0)
					break;
				strcpy(devaddr, strsep(&port, ","));
				strcpy(colladdr, strsep(&port, ","));
				strcpy(colltype, strsep(&port, ","));
				strcpy(dataname, strsep(&port, ","));
				
				if((atoi(devaddr) != pkgaddr)&&(atoi(devaddr) != htons(pkgaddr))) continue;
				if((atoi(colladdr) != infoaddr)&&(atoi(colladdr) != htons(infoaddr))) continue;

				APP_TRACE("[%s](%d)colladdr=%d,infoaddr=%d", __func__, __LINE__,atoi(colladdr),infoaddr);
				//APP_TRACE("[%s](%d)", __func__, __LINE__);
				unsigned char databuf[10]="";
				if(buf[6]==0x14) {
					//APP_TRACE("[%s](%d)", __func__, __LINE__);
					memcpy(databuf,p+j,5);j+=5;
				}else if((buf[6]==0x01)||(buf[6]==0x03)) {
					APP_TRACE("[%s](%d)", __func__, __LINE__);
					memcpy(databuf,p+j,1);j+=1;
				}
				f1 = 1;
				
		}
		i++;
	}
	close(filefd);
	if(f1==1) {
		char filename0[64]="";
		sprintf(filename0, "/tmp/yx_dev_%d", pkgaddr);
		APP_TRACE("[%s](%d):del %s",__func__, __LINE__, filename0);
		unlink(filename0);
		char mvfilecmd[128]="";
		sprintf(mvfilecmd,"mv /tmp/tmp_yx_dev_%d  /tmp/yx_dev_%d", pkgaddr,pkgaddr);
		system(mvfilecmd);
		nvram_set("yx","1");
	}

}
void dev_list_init(void)
{
	INIT_LIST_HEAD(&dev_list);
}

int dev_list_add(int devaddr)
{

	dev_node_t *dev_elm;

	dev_elm = (dev_node_t *)malloc(sizeof(dev_node_t));
	dev_elm->devnum = devaddr;
	dev_elm->cur_state = 0;
	dev_elm->init_timeout = 0;
	dev_elm->eleccall_timeout = 0;
	dev_elm->fullcall_timeout = 0;
	dev_elm->timesyn_timeout = 0;
	dev_elm->retrns_timeout=0;
	dev_elm->retrnscnt=0;
	
	list_add_tail(&dev_elm->dev_node, &dev_list);

}

int dev_list_set_state(int devaddr, int state)
{
	dev_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &dev_list) {
		dev_elm = list_entry(list, dev_node_t, dev_node); 
		if(dev_elm->devnum == devaddr) {
			dev_elm->cur_state=state;
		}
		
	}
	
}

int dev_list_get_state(int devaddr)
{
	dev_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &dev_list) {
		dev_elm = list_entry(list, dev_node_t, dev_node); 
		if(dev_elm->devnum == devaddr) {
			return dev_elm->cur_state;
		}
		
	}
	
}

int dev_list_del(int devaddr)
{
	dev_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &dev_list) {
		dev_elm = list_entry(list, dev_node_t, dev_node); 
		if(dev_elm->devnum == devaddr) {
			list_del(&dev_elm->dev_node);
			free(dev_elm);
		}
		
	}
	
}

void data_list_init(void)
{
	INIT_LIST_HEAD(&data_list);
}

#ifdef HAVE_Turkey_Ztelemetri
int data_list_add(char *dataname, char *datatype, char *mut, char *div, char *offset, char *max, char *min)
{

	datalist_node_t *dev_elm;

	dev_elm = (dev_node_t *)malloc(sizeof(datalist_node_t));
	strcpy(dev_elm->dataname,dataname);
	strcpy(dev_elm->datatype,datatype);

	memset(dev_elm->datavalue, 0, sizeof(dev_elm->datavalue));
	strcpy(dev_elm->mut,mut);
	strcpy(dev_elm->div,div);
	strcpy(dev_elm->offset,offset);
	strcpy(dev_elm->max,max);
	strcpy(dev_elm->min,min);
	
	list_add_tail(&dev_elm->dev_node, &data_list);

}
#else

int data_list_add(char *dataname, char *datatype,char *infoaddr)
{

	datalist_node_t *dev_elm;

	dev_elm = (dev_node_t *)malloc(sizeof(datalist_node_t));
	strcpy(dev_elm->dataname,dataname);
	strcpy(dev_elm->datatype,datatype);
	strcpy(dev_elm->infoaddr,infoaddr);
	
	memset(dev_elm->datavalue, 0, sizeof(dev_elm->datavalue));
	
	list_add_tail(&dev_elm->dev_node, &data_list);

}
#endif
int data_list_print(void)
{

	datalist_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	list_for_each_safe(list, q, &data_list) {
		dev_elm = list_entry(list, datalist_node_t, dev_node); 
		APP_TRACE("list name:%s", dev_elm->dataname);
		
	}

}

void register_list_init(void)
{
	INIT_LIST_HEAD(&register_list[0]);
	INIT_LIST_HEAD(&register_list[1]);
	INIT_LIST_HEAD(&register_list[2]);
	INIT_LIST_HEAD(&register_list[3]);
	INIT_LIST_HEAD(&register_list[4]);
}

int register_list_add(char devid, unsigned short startaddr, char *dataname, unsigned char datatype, unsigned char func)
{

	mdbs_register_node_t *reg_elm;

	reg_elm = (mdbs_register_node_t *)malloc(sizeof(mdbs_register_node_t));
	strcpy(reg_elm->dataname,dataname);
	reg_elm->devaddr = devid;
	reg_elm->type = datatype;
	if((datatype==2)||(datatype==3))
		reg_elm->len = 2;
	else 
		reg_elm->len = 4;
	reg_elm->regaddr = startaddr;
	//APP_TRACE("[%s](%d)", __func__, __LINE__);
	list_add_tail(&reg_elm->dev_node, &register_list[func]);
	//APP_TRACE("[%s](%d)", __func__, __LINE__);

}

void swap(struct list_head *pa, struct list_head *pb)
{
	struct list_head node = {&node, &node};
	__list_add(&node, pa, pa->next);
	list_del(pa);
	__list_add(pa, pb, pb->next);
	list_del(pb);
	__list_add(pb, &node, node.next);
	list_del(&node);
}

int cmp_list(struct list_head *pa, struct list_head *pb)
{
	mdbs_register_node_t *pda = list_entry(pa, mdbs_register_node_t, dev_node);
	mdbs_register_node_t *pdb = list_entry(pb, mdbs_register_node_t, dev_node);

	//APP_TRACE("[%s](%d), pda->regaddr:%d, pdb->regaddr:%d", __func__, __LINE__, pda->regaddr, pdb->regaddr);
	if(pda->regaddr>pdb->regaddr)
		return 1;
	else if(pda->regaddr<pdb->regaddr)
		return -1;
	else
		return 0;
}

void register_list_sort(struct list_head *head/*, int (*cmp)(const struct list_head *a, const struct list_head *b)*/)
{
	struct list_head *i, *j,*min;

	for(i=head->next;i!=head->prev;i=i->next) {
		min = i;
		for(j=i->next;j!=head;j=j->next) {			
			if(cmp_list(j,min)<0) {
				min = j;
				
			}
		}
		if(min!=i) {
			swap(min, i);
			
			i = min;
		}
	}
}

int register_list_print(void)
{

	mdbs_register_node_t *reg_elm;
	struct list_head *list;
	struct list_head *q;

	int i;
	for (i=1;i<=4;i++) {
		list_for_each_safe(list, q, &register_list[i]) {
			reg_elm = list_entry(list, mdbs_register_node_t, dev_node); 
			APP_TRACE("func:%d, data name:%s, addr:%d", i ,reg_elm->dataname, reg_elm->regaddr);
			
		}
	}

	return 0;

}

void register_data_save(unsigned char fun, unsigned char *buf, int len)
{
	mdbs_register_node_t *reg_elm;
	struct list_head *list;
	struct list_head *q;
	int idx = 0, j = 0;

	unsigned char func;
	func = buf[1];
	APP_TRACE("func:write %d, recv %d", fun, func);
	if(func!=fun)
		return;
	unsigned char num = buf[2];
	APP_TRACE("num=%d", num);
	if(num>255) return 0;
	
	unsigned char dataval[255]="";
	memcpy(dataval, &buf[3], num);

	list_for_each_safe(list, q, &register_list[fun]) {
		reg_elm = list_entry(list, mdbs_register_node_t, dev_node); 
		APP_TRACE("func:%d, data name:%s, addr:%d", fun ,reg_elm->dataname, reg_elm->regaddr);
		if((fun==0x03)||(fun==0x04)) {
			//memcpy(out, &dataval[idx], 4);idx+=4;
			unsigned char out[32]="";

			switch_data_order(&dataval[idx], reg_elm->len, out, fun,"");idx+=reg_elm->len;
			APP_TRACE("run 03/04");
			
		}
		else if((fun==0x01)||(fun==0x02)) {
			unsigned char r = modbus_get_bit(dataval, j);
			j++;
			APP_TRACE("run 01/02");
		}
	}
	
}

unsigned char ucSrlDataShouldOut=0;

void serial_timeout(void *pargu)
{
        //APP_TRACE("call serial_timeout");
	ucSrlDataShouldOut=1;
}

#if 1

void Rtu2Tcp_proc(int chaid)
{
	
	/* master file descriptor list */	
	fd_set master;	
	/* temp file descriptor list for select() */	
	fd_set read_fds;	
	/* server address */	
	struct sockaddr_in serveraddr;	
	
	/* client address */	
	struct sockaddr_in clientaddr;	
	/* maximum file descriptor number */	
	int fdmax;	
	/* listening socket descriptor */	
	int listener;	
	/* newly accept()ed socket descriptor */	
	//int newfd;	
	/* buffer for client data */	
	char szSndBuf[1024]="";
	char szRcvBuf[1024*2] = {0};	
	int nbytes;
	
	/* for setsockopt() SO_REUSEADDR, below */
	
	int yes = 1;	
	int addrlen;	
	int i, j;	
	struct timeval timeo;
	int iCount;
//	int iConfappMask=1;
	struct com_param param;
	struct timeval tv;
	int nZeroErrCnt=0;
	unsigned char szMBAP[6]={0};
//	Sys_Info sSysInfo;
	////////////////ttyS0 operation

	get_com_param(&param, ACQ);
	char szDevice[64]="";
	if(param.comidx==8) {
		sprintf( szDevice, "/dev/ttyS1");
	} else {
		sprintf( szDevice, "/dev/ttyUSB%d", param.comidx);
	}

	APP_TRACE("Use %s", szDevice);
	int serialfd = open_port(szDevice);
        if(serialfd < 0)
	{
		APP_TRACE("port open error");
        goto tcpsvr_error_out ;
	}
	
	if(0==p101_setup_com(serialfd,param.speed,param.databits,param.stopbits,param.parity,param.flowctrl))
	{
		APP_TRACE("setup COM1 err");

		goto tcpsvr_error_out ;
	}
        APP_TRACE("COM1 Open ok");

	sysprintf("iptables -D INPUT  -p tcp --dport %s -j ACCEPT", get_nvram_param("listenport"));
	sysprintf("iptables -I INPUT  -p tcp --dport %s -j ACCEPT", get_nvram_param("listenport"));
	
	FD_ZERO(&master);	
	FD_ZERO(&read_fds);	
	/* get the listener */	
	if((listener = socket(AF_INET, SOCK_STREAM, 0)) == -1)
	{		
		APP_TRACE("Server-socket() error lol!\n");		
		/*just exit lol!*/		
		goto tcpsvr_error_out;		
	}	
	APP_TRACE("Server-socket() is OK...\n");	
	/*"address already in use" error message */	
	if(setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) == -1)		
	{		
		APP_TRACE("Server-setsockopt() error lol!\n");		
		goto tcpsvr_error_out;		
	}

	APP_TRACE("Server-setsockopt() is OK...\n");
	/* bind */
	serveraddr.sin_family = AF_INET;	
	serveraddr.sin_addr.s_addr = INADDR_ANY;	
	serveraddr.sin_port = htons(atoi(get_nvram_param("listen_port")));

	memset(&(serveraddr.sin_zero), '\0', 8);
	if(bind(listener, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1)
	{
		APP_TRACE("Server-bind() error lol!");
		goto tcpsvr_error_out;		
	}
	APP_TRACE("Server-bind(%s) is OK...\n", get_nvram_param("listen_port"));

	nvram_set("ser_tcpstatus","3");

	if(listen(listener, 10) == -1)		
	{		
		APP_TRACE("Server-listen() error lol!\n");		
		goto tcpsvr_error_out;		
	}
	nvram_set("sertcp_con_status", "0");
        APP_TRACE("Server-listen() is OK...\n");
	/* add the listener to the master set */	
	FD_SET(listener, &master);	
	FD_SET(serialfd, &master);	
	/* keep track of the biggest file descriptor */
	fdmax = listener; /* so far, it's this one*/
	if(serialfd>fdmax)
		fdmax=serialfd;
	iCount=0;
	/* loop */	
	for(;;)
	{ 
		/* copy it */
		read_fds = master;		
		if(select(fdmax+1, &read_fds, NULL, NULL, timeleft(&timeo)) <0 )			
		{	

			APP_TRACE("select err");
			goto tcpsvr_error_out;

		}		
		//APP_TRACE("Server-select() is OK...\n");
		calltimeout();
		////////////////send serial data out
		if(((1==ucSrlDataShouldOut))&&(iCount>0))
		{
			if(1)
			{
				//ckeck crc16 vaild
				if(iCount<4)
				{
					APP_TRACE("Modbus RTU --> Modbus TCP: rtu's data len less than 4, no send to tcp");
					goto skip_modbus_no_send;
				}

				unsigned short usRtuCrc16=usMBCRC16((unsigned char *)szRcvBuf, (iCount-2));
				if (0!=memcmp(&usRtuCrc16, szRcvBuf+(iCount-2), 2) )
				{
					APP_TRACE("Modbus RTU --> Modbus TCP: crc16 invalid, no send to tcp");
					goto skip_modbus_no_send;
				}

				APP_TRACE("Ser_app: Modbus RTU --> Modbus TCP Client");
				char szModBuf[1024]={0};
				unsigned short  nModLen=iCount-2;
				memcpy(szModBuf, szRcvBuf, nModLen);

				unsigned char szUsLen[2]={0};
				memcpy(szUsLen, &nModLen, 2);
				szMBAP[4]=szUsLen[1];
				szMBAP[5]=szUsLen[0];

				//memst(szRcvBuf, 0, iCount);
				memcpy(szRcvBuf, szMBAP, 6); iCount=6;
				memcpy(szRcvBuf+iCount, szModBuf, nModLen); iCount += nModLen;
			}

			for(j = 0; j <= fdmax; j++)
			{							
				/* send to everyone! */							
				if(FD_ISSET(j, &master)) 								
				{								
					/* except the listener and ourselves */								
					if(j != listener&& j!=serialfd)									
					{	
						if(send(j, szRcvBuf, iCount, MSG_NOSIGNAL) == -1)
						{
							APP_TRACE("snd tty data out err\n");
							goto tcpsvr_error_out;
						}
						
					}								
				}							
			}

		memset(szRcvBuf, 0, sizeof(szRcvBuf));
skip_modbus_no_send:
			if(ucSrlDataShouldOut==1)
				ucSrlDataShouldOut=0;
			iCount=0;
		}
	
		int newfd = -1;
		/*run through the existing connections looking for data to be read*/	
		for(i = 0; i <= fdmax; i++)			
		{			
			if(FD_ISSET(i, &read_fds))				
			{ /* we got one... */
				if(i == listener)					
				{				
					/* handle new connections */					
					addrlen = sizeof(clientaddr);

					APP_TRACE("[%s](%d)", __func__, __LINE__);
					if((newfd = accept(listener, (struct sockaddr *)&clientaddr, (socklen_t *)&addrlen)) == -1)						
					{						
						APP_TRACE("Server-accept() error lol!\n");						
						goto tcpsvr_error_out;
					}	
					if(newfd <= 0)
					{
						close(newfd);
					}
					else						
					{
						nvram_set("sertcp_con_status", "1");
						APP_TRACE("Server-accept() is OK...\n");		
						//FD_ZERO(&master);	
						//FD_SET(listener, &master);	
						FD_SET(newfd, &master); /* add to master set */						
						if(newfd > fdmax)							
						{ /* keep track of the maximum */							
							fdmax = newfd;					
						}		
						APP_TRACE(" New connection from %s on socket %d\n", inet_ntoa(clientaddr.sin_addr), newfd);
					}
				}
				else if(i!=serialfd)
				{
					/* handle data from a client */
					if((nbytes = recv(i, szSndBuf, sizeof(szSndBuf), 0)) <= 0)
					{						
						/* got error or connection closed by client */						
						if(nbytes == 0)		
						{
							/* connection closed */							
							APP_TRACE("socket %d hung up\n", i);	
						}
						else							
							APP_TRACE("recv() error lol!\n");						
						/* close it... */						
						close(i);	
						/* remove from master set */						
						FD_CLR(i, &master);	
						if(i == newfd)
							newfd = -1;
					}					
					else			
					{
		
						if(nbytes >= 9)
						{
							APP_TRACE("Ser_app: Modbus TCP --> Modbus RTU");
							memcpy(szMBAP, szSndBuf, 6);
							
							unsigned char szModTcp[1024]={0};
							unsigned short nModTcpLen=nbytes-6;
							memcpy(szModTcp, szSndBuf+6, nModTcpLen);
							unsigned short usCrc16=usMBCRC16(szModTcp, nModTcpLen);
							memcpy(szSndBuf, szModTcp, nModTcpLen);
							memcpy(szSndBuf+nModTcpLen, &usCrc16, 2); nbytes = nModTcpLen+2;
						}
						/* we got some data from a client*/	
						if(write(serialfd,szSndBuf,nbytes)<0)
					    	{
							APP_TRACE("serialfd write err");
					  	   	goto tcpsvr_error_out;
					    	}
						APP_TRACE("write to rs485");
						APP_DUMP_BUFFER(nbytes, szSndBuf);
						memset(szSndBuf, 0, sizeof(szSndBuf));
					}					
				}
				else;
			}
		}

#ifdef	LINK_MANAGEMENT_VERSION

		if(1 == ParseClientSndBufData(szSndBuf, szRcvBuf))
		{
			iCount = sizeof(szRcvBuf);
			memset(szSndBuf, 0, sizeof(szSndBuf));
			tv.tv_sec=0;
			tv.tv_usec=20000; //uClinux gettimeofday  tv.usec increase 10000 once

			untimeout(serial_timeout,NULL);
			timeout(serial_timeout,NULL,tv);
			APP_TRACE("return parse,iCount:%d",iCount);
		}	
#else
		if(FD_ISSET(serialfd,&read_fds))
		{
			//com1 has data to send out
			while(1){
			APP_TRACE("serial fd read\n");
			nbytes=read(serialfd,szRcvBuf+iCount,sizeof(szRcvBuf)-iCount-1-16);

			//#endif
			if(nbytes<0)
			{
				APP_TRACE("serialfd read err");
				goto tcpsvr_error_out;
			}
			else if(nbytes>0)
			{
				iCount+=nbytes;
				ucSrlDataShouldOut=0;
				APP_TRACE("serial read,iCount:%d",iCount);
				// TRACE_CONTENTS(iCount,szRcvBuf);
				#ifdef HAVE_ROTODA
				cmd_log('1',szRcvBuf,iCount);
				#endif
				nZeroErrCnt=0;
			}
			else
			{
				tv.tv_sec=0;
				tv.tv_usec=atoi(nvram_default_get("serchecktime", "20000")); //uClinux gettimeofday  tv.usec increase 10000 once

				untimeout(serial_timeout,NULL);
				timeout(serial_timeout,NULL,tv);

				if(0==sizeof(szRcvBuf)-iCount-1-16) 
				{
					untimeout(serial_timeout,NULL);
					serial_timeout(NULL);//call serial_timeout to send out
				}
				APP_TRACE("com zero len[%d]",iCount);
				
				nZeroErrCnt++;
				if(5==nZeroErrCnt)
				{
					APP_TRACE("ser_app: tcp_server zero recv err max, go to reopen...");
					//goto tcpsvr_error_out;
				}
				break;
			}
			}
		}
#endif


	}
	tcpsvr_error_out:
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

	if(serialfd>0)
	{
		close(serialfd);
		serialfd=-1;
	}
	nvram_set("sertcp_con_status", "0");
	untimeout(serial_timeout,NULL);
   	return ;
}



void Rtu2tcp_client_proc(int chaid)
{
	int skfd = -1;
	int iMaxFd;
	char svr[128]="";
	int port;
	fd_set read_sets;
	int iSelectRet;
	struct timeval timeo, tv;
	char recvbuf[1430] = "";
	char szRcvBuf[1024*2] = {0};
	int iRet = 0,iCount=0;
	char port_str[20] ="";
	int nZeroErrCnt=0;
	unsigned char szMBAP[6]={0};
	
	strcpy(svr, get_nvram_param("remoteip"));
	strcpy(port_str, get_nvram_param("remote_port"));
	port = atoi(port_str);
	int cnt = 5;

	struct com_param param;
	get_com_param(&param, ACQ);
	char szDevice[64]="";
	if(param.comidx==8) {
		sprintf( szDevice, "/dev/ttyS1");
	} else {
		sprintf( szDevice, "/dev/ttyUSB%d", param.comidx);
	}

	APP_TRACE("Use %s", szDevice);
	int serialfd = open_port(szDevice);
        if(serialfd < 0)
	{
		APP_TRACE("port open error");
        goto tcp_error_out ;
	}
	
	if(0==p101_setup_com(serialfd,param.speed,param.databits,param.stopbits,param.parity,param.flowctrl))
	{
		APP_TRACE("setup COM1 err");

		goto tcp_error_out ;
	}
        APP_TRACE("COM1 Open ok");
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


	while (1) {
		FD_ZERO(&read_sets);
		FD_SET(skfd,&read_sets);
		FD_SET(serialfd, &read_sets);	
	
		iMaxFd = skfd; /* so far, it's this one*/
		if(serialfd>iMaxFd) 
			iMaxFd=serialfd;
		
		if((iSelectRet = select(iMaxFd+1,&read_sets,NULL,NULL,timeleft(&timeo)))<0) {
		
			APP_TRACE("select err errno %d\n",errno);
			goto tcp_error_out;
		}
		usleep(20000);
		calltimeout();

		if(((1==ucSrlDataShouldOut))&&(iCount>0)) {
			if(1)
			{
				//ckeck crc16 vaild
				if(iCount<4)
				{
					APP_TRACE("Modbus RTU --> Modbus TCP: rtu's data len less than 4, no send to tcp");
					goto skip_modbus_no_send;
				}

				unsigned short usRtuCrc16=usMBCRC16((unsigned char *)szRcvBuf, (iCount-2));
				if (0!=memcmp(&usRtuCrc16, szRcvBuf+(iCount-2), 2) )
				{
					APP_TRACE("Modbus RTU --> Modbus TCP: crc16 invalid, no send to tcp");
					goto skip_modbus_no_send;
				}

				APP_TRACE("dpu100: Modbus RTU --> Modbus TCP Client");
				char szModBuf[1024]={0};
				unsigned short  nModLen=iCount-2;
				memcpy(szModBuf, szRcvBuf, nModLen);

				unsigned char szUsLen[2]={0};
				memcpy(szUsLen, &nModLen, 2);
				szMBAP[4]=szUsLen[1];
				szMBAP[5]=szUsLen[0];

				//memst(szRcvBuf, 0, iCount);
				memcpy(szRcvBuf, szMBAP, 6); iCount=6;
				memcpy(szRcvBuf+iCount, szModBuf, nModLen); iCount += nModLen;
			}

			if(send(skfd, szRcvBuf, iCount, MSG_NOSIGNAL) == -1)
			{
				APP_TRACE("snd tty data out err\n");
				goto tcp_error_out;
			}
			

		    memset(szRcvBuf, 0, sizeof(szRcvBuf));
skip_modbus_no_send:
			if(ucSrlDataShouldOut==1)
				ucSrlDataShouldOut=0;
			iCount=0;
		}
		
#if 1
		if(FD_ISSET(skfd,&read_sets)) {
			if((iRet=recv(skfd,recvbuf,sizeof(recvbuf),0))==-1)
			{
				APP_TRACE("sock rcv err,no %x\n",errno);
				if(errno!=EAGAIN)
				{
					APP_TRACE("sockfd recv err\n");
					
					goto tcp_error_out;
				}
			}
			else if(iRet>0)
			{
				APP_TRACE("recv %d bytes from net\n",iRet);
				APP_DUMP_BUFFER(iRet, recvbuf);
				if(iRet >= 9)
				{
					APP_TRACE("dpu100: Modbus TCP --> Modbus RTU");
					memcpy(szMBAP, recvbuf, 6);
					
					unsigned char szModTcp[1024]={0};
					unsigned short nModTcpLen=iRet-6;
					memcpy(szModTcp, recvbuf+6, nModTcpLen);
					unsigned short usCrc16=usMBCRC16(szModTcp, nModTcpLen);
					memcpy(recvbuf, szModTcp, nModTcpLen);
					memcpy(recvbuf+nModTcpLen, &usCrc16, 2); iRet = nModTcpLen+2;
				}
				/* we got some data from a client*/	
				if(write(serialfd,recvbuf,iRet)<0)
			    	{
					APP_TRACE("serialfd write err");
			  	   	goto tcp_error_out;
			    	}
				APP_TRACE("write to rs485");
				APP_DUMP_BUFFER(iRet, recvbuf);
				memset(recvbuf, 0, sizeof(recvbuf));
			}
			else {
					APP_TRACE("sockfd recv 0\n");
					
					goto tcp_error_out;
			}
		}
		
		if(FD_ISSET(serialfd,&read_sets))
		{

			while(1){
				APP_TRACE("serial fd read\n");
				int nbytes=read(serialfd,szRcvBuf+iCount,sizeof(szRcvBuf)-iCount-1-16);

				if(nbytes<0)
				{
					APP_TRACE("serialfd read err");
					goto tcp_error_out;
				}
				else if(nbytes>0)
				{
					iCount+=nbytes;
					ucSrlDataShouldOut=0;
					APP_TRACE("serial read,iCount:%d",iCount);

					nZeroErrCnt=0;
				}
				else
				{
					tv.tv_sec=0;
					tv.tv_usec=atoi(nvram_default_get("serchecktime", "20000")); //uClinux gettimeofday  tv.usec increase 10000 once

					untimeout(serial_timeout,NULL);
					timeout(serial_timeout,NULL,tv);

					if(0==sizeof(szRcvBuf)-iCount-1-16) 
					{
						untimeout(serial_timeout,NULL);
						serial_timeout(NULL);//call serial_timeout to send out
					}
					APP_TRACE("com zero len[%d]",iCount);
					
					nZeroErrCnt++;
					if(5==nZeroErrCnt)
					{
						APP_TRACE(" tcp_server zero recv err max, go to reopen...");
						goto tcp_error_out;
					}
					break;
				}
			}
		}
#endif

	}
tcp_error_out:
	if (skfd>0)
		close(skfd);
	if(serialfd>0)
		close(serialfd);
	
}

void dec2hex(unsigned short n, unsigned char *buf)
{
	short i=0;
	short mod;
	while(n){
		mod = n%16;
		buf[i++]=mod;
		n=n/16;
	}

	int j,k;//得进行反序。
	for(j=0,k=i-1;j<i/2;j++,k--){
		char temp;
		temp = buf[j];
		buf[j] = buf[k];
		buf[k] = temp;
	}

	for(j=0; j<=i/2; j++){
        buf[j] = (buf[j*2]<<4)|buf[j*2+1];
    }
    buf[j]='\0';
}

#endif
