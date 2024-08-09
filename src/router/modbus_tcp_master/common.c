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
#include <termios.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <stdarg.h>
#include <syslog.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>

#include "timeout.h"
#include "common.h"
#include "list.h"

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

//flag=1:byte,flag = 0:bit
int get_regst_address(unsigned char *straddr, int flag)
{
	if(strlen(straddr)==0) return 0;

	char *p = straddr;
	char *p0 = p;
	char str1[32]="";
	char str2[10]="";
	unsigned int rest;
	
	if(p = strstr(straddr, ".")) {
		//p+=1;
		strncpy(str1, p0, p-p0);
		p+=1;
		p0 = p;

		while(*p != '\0') p++;

		strncpy(str2, p0, p-p0);

		//APP_TRACE("str1:%s, str2:%s\n", str1, str2);

		if(flag==1) {
			return atoi(str1);
		}else {
			return atoi(str2);
		}

	}else {
		if(flag==1) {
			return atoi(straddr);
		}else {
			return 0;
		}

	}

	
}

