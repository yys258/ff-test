#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>   
#include <errno.h> 
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>
#include <termios.h>
#include <stdarg.h>
#include <syslog.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>

typedef struct rs485_list_s{
	char chnname[10];
	char ttyusb[32];
}rs485_list_t;

typedef struct com_param
{
	 char comidx[64];
        int speed;
        int databits;
        int stopbits;
        int parity;
        int flowctrl;

}com_param_t;

#ifdef HAVE_F3x26TB_SER
rs485_list_t rs485_list[] =
{
#if defined(HAVE_26TB_310) || defined(HAVE_FF62536000162198_2)
	{"1", "/dev/ttyXRUSB0"},
	{"2", "/dev/ttyXRUSB3"},
	{"3", "/dev/ttyS1"},
	{"4", "/dev/ttyXRUSB1"},
#else
	{"1", "/dev/ttyUSB0"},
	{"2", "/dev/ttyUSB3"},
	{"3", "/dev/ttyS1"},
	{"4", "/dev/ttyUSB1"},
#endif
	{"NULL","NULL"}
};
#elif defined(HAVE_FNR130)||defined(HAVE_FNR120_CMIOT_MR880)
rs485_list_t rs485_list[] =
{
	{"1", "/dev/ttyMSM0"},
        {"2", "/dev/ttyQHS0"},
	
	{"NULL","NULL"}
};
#elif HAVE_MTK7622
rs485_list_t rs485_list[] =
{
	{"1", "/dev/ttyS1"},
        {"2", "/dev/ttyS2"},
	{"3", "/dev/ttyS3"},
	{"NULL","NULL"}
};
#else
rs485_list_t rs485_list[] = {
#ifdef HAVE_QCA9531
	{"1", "/dev/ttyS0"},
#elif defined(HAVE_IPQ4019)
	{"1", "/dev/ttyMSM0"},
#else
    #ifdef HAVE_FG310
    #ifdef HAVE_FG310_MJZH
    {"1", "/dev/ttyS1"},
    #else
    {"1", "/dev/ttyS0"},
    #endif
    #else
	{"1", "/dev/ttyS1"},
	#endif
#endif
#ifdef HAVE_FG110
    #ifdef HAVE_FG310
    #ifdef HAVE_FG310_MJZH
    {"2", "/dev/ttyXRUSB0"},
	{"3", "/dev/ttyXRUSB1"},
	{"4", "/dev/ttyXRUSB2"},
	{"5", "/dev/ttyXRUSB3"},
    #else
    {"2", "/dev/ttyS2"},
    #endif
    #elif defined(HAVE_IPQ4019)
    #elif defined(HAVE_TTYACM)
	{"2", "/dev/ttyACM0"},
	{"3", "/dev/ttyACM1"},
	{"4", "/dev/ttyACM2"},
	{"5", "/dev/ttyACM3"},
    #else
	{"2", "/dev/ttyXRUSB0"},
	{"3", "/dev/ttyXRUSB1"},
	{"4", "/dev/ttyXRUSB2"},
	{"5", "/dev/ttyXRUSB3"},
	#endif
#elif HAVE_SMTGW_LORA
    {"2", "/dev/ttyS0"},
	{"3", "/dev/ttyUSB1"},
	{"4", "/dev/ttyUSB2"},
	{"5", "/dev/ttyUSB3"},
#else
	{"2", "/dev/ttyUSB0"},
	{"3", "/dev/ttyUSB1"},
	{"4", "/dev/ttyUSB2"},
	{"5", "/dev/ttyUSB3"},
#endif
	{"NULL","NULL"}
};
#endif

#ifdef HAVE_F3x26TB_SER
rs485_list_t rs485_v2_list[] =
{
	{"1", "/dev/ttyACM0"},
	{"2", "/dev/ttyACM2"},
	{"3", "/dev/ttyS1"},
	{"4", "/dev/ttyACM1"},
	{"NULL","NULL"}
};

#endif

struct speed {
    int speed_int, speed_val;
} smtgw_speeds[] = {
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

int Get_firm_version(void)
{
	int ret = 0;

	char line[254];
	char getinfo[256]={0};
	unsigned short getlen=0;
	FILE *fp=NULL;
	memset(getinfo, 0x00,sizeof(getinfo));
	if(fp = popen("cat /proc/bus/usb/devices | grep WCH.CN","r"))
	{
		memset(line, 0, sizeof(line));
		while (fgets(line, sizeof(line), fp) != NULL)
		{
			if(strstr(line, "WCH.CN")!= NULL){
				ret = 1;
				APP_TRACE( "WCH.CN");
				break;
			}
		}
		pclose(fp);
	}
	return ret;
}


void get_com_tty(char *chn, char *tty)
{
	int i = 0;

    #ifdef HAVE_F3x26TB_SER
    if(Get_firm_version()){
        while(strcmp(rs485_v2_list[i].chnname,"NULL")) {
    		if(!strcmp(rs485_v2_list[i].chnname, chn)) {
    			strcpy(tty, rs485_v2_list[i].ttyusb);
    			break;
    		}
    		i++;
    	}
    } else {
        while(strcmp(rs485_list[i].chnname,"NULL")) {
    		if(!strcmp(rs485_list[i].chnname, chn)) {
    			strcpy(tty, rs485_list[i].ttyusb);
    			break;
    		}
    		i++;
    	}
    }
    #else
	while(strcmp(rs485_list[i].chnname,"NULL")) {
		if(!strcmp(rs485_list[i].chnname, chn)) {
#ifdef HAVE_BACNET
			APP_TRACE("i=%d", i);
			if(i==0) {
				strcpy(tty, rs485_list[i].ttyusb);
			}
			else {
				int ret = Get_firm_version();
				APP_TRACE( "Get_firm_version ret=%d", ret);
				if(ret) {
					sprintf(tty, "/dev/ttyACM%d", i-1);
				}
				else {
					strcpy(tty, rs485_list[i].ttyusb);
				}
			}
#else
			strcpy(tty, rs485_list[i].ttyusb);
#endif
			break;
		}
		i++;
	}
    #endif
}

int smtgw_open_port(char *pPortPath)
{
	int fd;

  	fd = open(pPortPath, O_RDWR | O_NOCTTY | O_NDELAY,0);
	 if (fd == -1)
	 {
		  APP_TRACE("Can not open port:%s",pPortPath);
		  //return -1;
		  char *portpath;
		  if(strstr(pPortPath, "USB0")) {
		  	portpath = "/dev/ttyACM0";
		  }
		  else if(strstr(pPortPath, "USB1")) {
			portpath = "/dev/ttyACM1";
		  }
		   else if(strstr(pPortPath, "USB2")) {
			portpath = "/dev/ttyACM2";
		  }
		    else if(strstr(pPortPath, "USB3")) {
#ifdef HAVE_F3x26TB_SER
			portpath = "/dev/ttyACM2";
#else
			portpath = "/dev/ttyACM3";
#endif
		  }
		  else {
			return -1;
		  }
		 fd = open(portpath, O_RDWR | O_NOCTTY | O_NDELAY,0);
		 APP_TRACE("use bkup port:%s",portpath);
	 }
       else 
		fcntl(fd, F_SETFL, 0);
	 
        return (fd);
}

int smtgw_translate_speed (int bps)
{
    struct speed *speedp;

    if (bps != 0) {
	for (speedp = smtgw_speeds; speedp->speed_int; speedp++) {
	    if (bps == speedp->speed_int)
		return speedp->speed_val;
	}
	APP_TRACE("speed %d not support", bps);
    }
    return 0;
}

void get_com_param(char *chn, com_param_t *param)
{
	int i;
	char usecom[32] ="";
	get_com_tty(chn, param->comidx);

	char com_baudrate[48]="";
	char com_databit[48]="";
	char com_stopbit[48]="";
	char com_parity[48]="";
	char com_flowcontrol[48]="";

#ifdef HAVE_SMTGW3
	sprintf(com_baudrate, "smtgw3_com_baudrate_%s", chn);
	sprintf(com_databit, "smtgw3_com_databit_%s", chn);
	sprintf(com_stopbit, "smtgw3_com_stopbit_%s", chn);
	sprintf(com_parity, "smtgw3_com_parity_%s", chn);
	sprintf(com_flowcontrol, "smtgw3_com_flowcontrol_%s", chn);
#else
	sprintf(com_baudrate, "com_baudrate%s", chn);
	sprintf(com_databit, "com_databit%s", chn);
	sprintf(com_stopbit, "com_stopbit%s", chn);
	sprintf(com_parity, "com_parity%s", chn);
	sprintf(com_flowcontrol, "com_flowcontrol%s", chn);
#endif

	param->speed = atoi(nvram_default_get(com_baudrate, "115200"));
	param->databits = atoi(nvram_default_get(com_databit, "8"));
	param->stopbits = atoi(nvram_default_get(com_stopbit,"1"));
	param->parity = atoi(nvram_default_get(com_parity,"0"));
	param->flowctrl = atoi(nvram_default_get(com_flowcontrol, "0"));
#ifdef HAVE_ZM100
	if(!strcmp(chn,"6")) {
		param->speed = 115200;
		param->databits = 8;
		param->stopbits = 1;
		param->parity = 0;
		param->flowctrl = 0;
	}
#endif

	APP_TRACE("use:%s,baud:%d,databit:%d,stopbit:%d,parity:%d, flowctrl:%d",param->comidx, 
		param->speed, param->databits, param->stopbits, param->parity, param->flowctrl);

}

void get_svr_com_param(int svrchn, int comidx, com_param_t *param)
{
	int i;
	char usecom[32] ="";

	char index[10]="";
	sprintf(index, "%d", comidx);
	
	get_com_tty(index, param->comidx);

	char com_baudrate[48]="";
	char com_databit[48]="";
	char com_stopbit[48]="";
	char com_parity[48]="";
	char com_flowcontrol[48]="";
	sprintf(com_baudrate, "baudrate%d", svrchn);
	sprintf(com_databit, "databit%d", svrchn);
	sprintf(com_stopbit, "stopbit%d", svrchn);
	sprintf(com_parity, "parity%d", svrchn);
	sprintf(com_flowcontrol, "flowcontrol%d", svrchn);
	
	param->speed = atoi(nvram_safe_get(com_baudrate));
	param->databits = atoi(nvram_safe_get(com_databit));
	param->stopbits = atoi(nvram_safe_get(com_stopbit));
	param->parity = atoi(nvram_safe_get(com_parity));
	param->flowctrl = atoi(nvram_safe_get(com_flowcontrol));

	APP_TRACE("use:%s,baud:%d,databit:%d,stopbit:%d,parity:%d, flowctrl:%d",param->comidx, 
		param->speed, param->databits, param->stopbits, param->parity, param->flowctrl);

}

int smtgw_setup_com(int fd,int inspeed,int databits,int stopbits,int parity,int flowctrl)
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

	unsigned short cs = CS7;
	APP_DUMP_BUFFER(2,&cs);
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
	APP_DUMP_BUFFER(2, &options.c_cflag);
    //set speed
    speed =smtgw_translate_speed(inspeed);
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

	if(nvram_match("zm100_upgrade","1")) {
	    options.c_cc[VTIME] = 0;
	}
	else {
	     options.c_cc[VTIME] = 1;
	}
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

int smtgw_init_rs485_232(char *chn)
{
	int serialfd = 1;
	int saveing_flag, flag;

	com_param_t param;
	get_com_param(chn, &param);
	
	APP_TRACE("Use %s", param.comidx);
	serialfd = smtgw_open_port(param.comidx);
    	if(serialfd < 0)
	{
		APP_TRACE("port open error");
        	
	}
	if(0==smtgw_setup_com(serialfd,param.speed,param.databits,param.stopbits,param.parity,param.flowctrl))
	{
		APP_TRACE("setup COM1 err");

	}else {
        	APP_TRACE("COM:%s Open ok", param.comidx);
	}

	return serialfd;
}

int smtgw_init_svr_rs485_232(char *svrchn, int comidx)
{
	int serialfd = 1;
	int saveing_flag, flag;

	com_param_t param;
	get_svr_com_param(svrchn,  comidx, &param);
	
	APP_TRACE("Use %s", param.comidx);
	serialfd = smtgw_open_port(param.comidx);
    	if(serialfd < 0)
	{
		APP_TRACE("port open error");
	}
	
	if(0==smtgw_setup_com(serialfd,param.speed,param.databits,param.stopbits,param.parity,param.flowctrl))
	{
		APP_TRACE("setup COM1 err");

	}
        APP_TRACE("COM:%s Open ok", param.comidx);

	return serialfd;
}

int serial_test_init_rs485_232(char *tty)
{
	int serialfd = 1;
	int saveing_flag, flag;

	com_param_t param;
	//get_com_param(chn, &param);
	memset(&param, 0,sizeof(param));
	strcpy(param.comidx,  tty);
    #ifdef HAVE_MTK7622
	param.speed=9600;
    #else
    param.speed=115200;
    #endif
	param.databits=8;
	param.stopbits=1;
	param.parity=0;
	param.flowctrl=0;
	APP_TRACE("Use %s", param.comidx);
	serialfd = smtgw_open_port(param.comidx);
    	if(serialfd < 0)
	{
		APP_TRACE("port open error");
        	
	}
	if(0==smtgw_setup_com(serialfd,param.speed,param.databits,param.stopbits,param.parity,param.flowctrl))
	{
		APP_TRACE("setup  err");

	}else {
        	APP_TRACE("COM:%s Open ok", param.comidx);
	}

	return serialfd;
}


