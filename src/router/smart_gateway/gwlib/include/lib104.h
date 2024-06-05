#include <time.h>
#include "comlib.h"

typedef struct P104_dev_node_s p104_dev_node_t;

typedef struct P104_dev_node_s {
	int fd;
	unsigned short send_sn;
	unsigned short recv_sn;
	int devnum;
	char ip[32];
	char port[10];
	
	time_t reconnet_timeout;
	time_t LinkStartTimeout;
	time_t LinkTesttimeout;
	time_t FullCallTimeout;
	time_t PowerCallTimeout;
	
	time_t TimesynTimeout;
	time_t LinkStartTimeoutT1;
	time_t LinkStartTimeoutT2;
	time_t LinkStartTimeoutT3;
	int timesyn_cycle;
	int fullcall_cycle;
	int retrns_cycle;
	int linktest_cycle;
	int electric_call_cycle;
	unsigned char power_call_confirm;
	unsigned char link_rqst_ok;
	unsigned char link_start_confirm;
	unsigned char full_call_confirm;
	unsigned char fullcallidx;
	unsigned char linkidx;
	unsigned char initok;
	unsigned char acqreason_length;
	unsigned char acqasduaddr_length;
	
	unsigned char acqinfoaddr_length;
	unsigned char link_test_timer;
	unsigned short acq_comm_app_addr;
	
	int (*connect_server)(char *svr, int port);
	void (*get_local_time)(st_time_t *timeTmp);
	int (*SendData)(int fd, unsigned char *buf, int len);
	int (*RecvData)(int fd, unsigned char *buf, int len);
	void (*ProcData)(p104_dev_node_t *elm, unsigned char *buf, int len);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
}
p104_dev_node_t;

