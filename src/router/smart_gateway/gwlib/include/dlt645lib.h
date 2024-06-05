#ifndef _DLT645_H_
#define  _DLT645_H_

#define DLT_645_2007 0
#define DLT_645_1997 1

typedef struct dlt645_lib_s {
	unsigned char dlt645_proro_type;
	unsigned char preambles;
	int fd;
	int iTmOuts;
	int (*dlt_msg_recv)(int fd, unsigned char *data, int len);
	int (*dlt_msg_send)(int fd, unsigned char *data, int len);
	unsigned long long (*get_now_time_ms)();
	int (*sys_timeout_ms)(unsigned long long timeoutms, unsigned long long lasttime);
	void (*ms_sleep)(int ms);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
}dlt645_lib_t;

int dlt645_msg_rqst(dlt645_lib_t *d, unsigned char *linkaddr, unsigned char *datatyp, unsigned char *retbuf);

#endif

