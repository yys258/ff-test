#include<time.h>

#define SDNP3_MAXCLI 10

#define TRNS_MODE_SERIAL 0
#define TRNS_MODE_TCPCLI 1
#define TRNS_MODE_TCPSVR 2
/*
#define MSG_YX 0
#define MSG_YC 1
#define MSG_FLOAT 2
#define MSG_INT32 3
*/

#define APDU_MAX_LEN 2048
#define DNP3_BUF_LEN 1024*40
typedef struct dnp3s {
	unsigned char trnsseq;
	unsigned char appseq;
	unsigned char appseq_ack;
	unsigned char appfunc;
	unsigned short desaddr;
	unsigned short srcaddr;
	int fd;
	unsigned char *databuf;
	int datalen;
	int appmaxlen;
	time_t reconnettime;
	int (*data_write)(int fd, unsigned char *buf, int len);
}dnp3s_t;

typedef struct dnp3s_app_head {
	unsigned char ctrl;
	unsigned char func;
	unsigned char iin_l;
	unsigned char iin_h;
	
}dnp3s_app_head_t;


typedef struct dnp3_loop_s{
	unsigned char idx;
	unsigned char trnsmode;
	int fd;
	unsigned short port;
	char ip[64];
	time_t di_check_time;
	
	void (*sdnp3_data_parser)(dnp3s_t *obj);
	void (*sdnp3_on_connect)(dnp3s_t *obj);
	void (*sdnp3_di_change_check)(int idx);
	int (*sdnp3_connect_check)(int svridx, char * ip, unsigned short port, int * clisockfd);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
}dnp3_loop_t;

void dnp3_slv_apdu_proc(liblog_t *log, dnp3s_t *dnp3, dnp3s_app_head_t *hd, unsigned char *apdubuf, int apdulen);
void dnp3_slave_loop(dnp3_loop_t *lp);

