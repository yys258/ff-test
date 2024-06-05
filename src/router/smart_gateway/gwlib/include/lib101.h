#ifndef __LIB101_H_
#define __LIB101_H_

#include <time.h>

#include "comlib.h"

#define P101_MAXCLI 5

#define P101_UN_BALANCE 0
#define P101_BALANCE 1

#define STATE_LINK_CALL 0
#define STATE_LINK_RESET 1
#define STATE_FULL_CALL 2
#define STATE_USR1_CALL 3
#define STATE_USR2_CALL 4
#define STATE_BALANCE_LINK_RQST 5
#define STATE_BALANCE_RESET_RQST 6
#define STATE_BALANCE_INIT_OK 7

typedef struct p101_dev_node_s p101_dev_node_t;

typedef struct p101_dev_node_s {
	unsigned short devnum;
	unsigned char retrnscnt;
	unsigned char cur_state;
	time_t init_timeout;
	time_t fullcall_timeout;
	time_t timesyn_timeout;
	time_t retrns_timeout;
	time_t balance_linktest_timeout;
	time_t reconnet_timeout;
	unsigned char sn;
	unsigned short pubaddr;
	unsigned char linkaddr_len;
	unsigned char pubaddr_len;
	unsigned char resonlen;
	unsigned char ioaddrlen;
	unsigned char isblance;
	unsigned char retrnscntmax;
	int usr2call_cycle;
	int timesyn_cycle;
	int fullcall_cycle;
	int retrns_cycle;
	int balance_linktest_cycle;
	int fd;
	char ip[32];
	unsigned short port;

	void (*get_local_time)(st_time_t *timeTmp);
	int (*connect_server)(char *svr, int port);
	int (*SendData)(int fd, unsigned char *buf, int len);
	int (*RecvData)(int fd, unsigned char *buf, int len);
	void (*ProcData)(p101_dev_node_t *elm, unsigned char *buf, int len);
	void (*reset_data)(p101_dev_node_t *elm);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
}
p101_dev_node_t;

#endif


