#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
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

#define DATA_PROTOCOL_MODBUS_RTU 1
#define DATA_PROTOCOL_MODBUS_TCP 2

#define MDBSTCP_MODE_CLIENT 1
#define MDBSTCP_MODE_SERVER 2

#define BUFSIZE 1024

#define MAX_MDBS_MASTER 100

#define MDBS_ONLINE_TIMEOUT 300



typedef struct mdbs_hd_s {
	unsigned char type;
	unsigned char devaddr;
	unsigned char func;
	unsigned char len;
	unsigned char ctidx;
	unsigned char mdbstcp_head[6];
}mdbs_hd_t;

typedef struct mdbs_master_s {
	int fd;
	time_t online_check_time;
	//unsigned char reconnet;
	//time_t reconnet_time;
}mdbs_master_t;

typedef struct mdbs_rqst_proc_s {
	unsigned char  mode;
	unsigned char trnsmode;
	unsigned char mdbsslid;
	int fd;
	unsigned char *buf;
	unsigned char buf0[512];
	int len;
	int ctidx;
	time_t reconnet_time;
	time_t hrt_pkg_time;
	void (*func_hander)(int fd, mdbs_hd_t *hd, unsigned char *buf, int len);
	int (*reconnect_check)(int ctidx, int *fd);
	int (*send_hrt_pkg)(int ctidx, int *fd);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
}mdbs_rqst_proc_t;

