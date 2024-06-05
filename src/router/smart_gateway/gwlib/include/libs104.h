#ifndef __LIBS104__H_
#define __LIBS104__H_

#include<time.h>
#include "libiec.h"

#define P104_MAXCLI 5

#define SERVER 2
#define CLIENT 1

/*
#define MSG_YX 0
#define MSG_YC 1
#define MSG_FLOAT 2
*/

typedef struct cliskfds_s {
	unsigned char databuf[512];
	int datalen;
	int skfd;
	unsigned char linkreset;
	
	unsigned short send_sn;
	unsigned short recv_sn;
	unsigned char direxe;
	unsigned char direxetimeout;
	unsigned char ctidx;
	unsigned char reason_length;
	unsigned char comm_addr_length;
 	unsigned char info_length;
	unsigned short comm_app_addr;
	unsigned char T0;
	unsigned char T1;
	unsigned char T2;
	unsigned char T3;

	time_t LinkTesttimeout;
	time_t LinkTestcycle;

	time_t LinkConnTimeout;

	time_t reporttimeout;
	time_t per_cyc;

	time_t T0_last_time;
	time_t T0_intv_time;
	time_t T1_last_time;
	time_t T1_intv_time;
	time_t T2_last_time;
	time_t T2_intv_time;
	time_t T3_last_time;
	time_t T3_intv_time;
	
	
	int (*SendData)(void *sendfd, unsigned char  *sdData,int sdDataLen);
}cliskfds_t;

typedef struct s104_loop_s{
	unsigned char idx;
	unsigned char trnsmode;
	//unsigned char rptchk;
	unsigned char rpt_disable;
	int fd;
	unsigned short port;
	char ip[64];
	time_t di_check_time;

	iec_ctx_t *ctx;
	cliskfds_t cliskfds[P104_MAXCLI];

	void (*s104_time_sync)();
	void (*s104_data_report)(cliskfds_t *obj, unsigned char reason);
	void (*s104_history_report)(cliskfds_t *obj);
	void (*s104_data_set)(cliskfds_t *obj, unsigned char type);
	void (*s104_di_change_check)(int ctidx);
	int (*s104_connect_check)(int svridx, char * ip, unsigned short port, int * clisockfd);
	int (*iec_pack_node)(pack_node_t *n, unsigned char *buf);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
}s104_loop_t;

#endif

