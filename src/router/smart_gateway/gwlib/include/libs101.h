#ifndef __LIBS101_H_
#define __LIBS101_H_

#include<time.h>
#include "libiec.h"

#define S101_MAXCLI 5

#define TRNS_MODE_SERIAL 0
#define TRNS_MODE_TCPCLI 1
#define TRNS_MODE_TCPSVR 2

/*
#define MSG_YX 0
#define MSG_YC 1
#define MSG_FLOAT 2
*/
#define TYPE_B_RQST_LINK 0
#define TYPE_B_RESET_LINK 1
#define TYPE_B_CALL 2
#define TYPE_B_CALL_END 3
#define TYPE_B_START_INIT 4
#define TYPE_B_START_INIT_END 5
#define TYPE_B_LINK  255

#define sum_verify p101_sum_verify

typedef struct iec101_s {
	unsigned char is_balance;
	unsigned char trnsmode;
	unsigned char stat_type;
	unsigned char fcb;
	unsigned char databuf[768];
	unsigned char datalen;
	unsigned char prototype;
	unsigned char reason_length;
	unsigned char comm_addr_length;
	unsigned char link_addr_length;
	unsigned char info_addr_length;
	unsigned char linkreset;
	unsigned char LinkTesttimeout;
	unsigned char msg_send_f;
	unsigned char isneedack_end;
	unsigned char ctidx;
	unsigned short comm_app_addr;
	unsigned short link_addr;
	time_t cyctime;
	time_t per_cyc;
	time_t reconnettime;
	int fd;
	int (*SendData)(void *fd, unsigned char  *sdData,int sdDataLen);
	int (*RecvData)(void *fd, unsigned char  *sdData,int sdDataLen);
	int (*connect_server)(char *svr, int port);
	
}
iec101_t;

typedef struct ctrl_filed_s {
	unsigned char func_code:4;
	unsigned char dfc:1;
	unsigned char acd:1;
	//unsigned char dfc:1;
	unsigned char prm:1;
	unsigned char dir:1;
} ctrl_filed_t;

typedef struct FIX_LENG_FT12_S{
	unsigned char start;
	ctrl_filed_t ctrl_filed;
	unsigned char addr;
	struct {
		unsigned char cs;
		unsigned char tail;
	}end;
	
}FIX_LENG_FT12;

typedef struct s101_loop_s{
	unsigned char idx;
	unsigned char trnsmode;
	unsigned char rpt_disable;
	int fd;
	unsigned short port;
	char ip[64];
	iec_ctx_t *ctx;
	iec101_t cliskfds[S101_MAXCLI];
	time_t di_check_time;
	void (*s101_data_report)(iec101_t *obj, unsigned char reason);
	void (*s101_data_set)(iec101_t *obj, unsigned char type);
	void (*s101_history_report)(iec101_t *obj);
	void (*s101_di_change_check)(int ctidx);
	int (*s101_connect_check)(int svridx, char * ip, unsigned short port, int * clisockfd);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
}s101_loop_t;

#endif
