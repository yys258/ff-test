#ifndef __LIBIEC__H__
#define __LIBIEC__H__

#include <sys/queue.h>

#define REPORT_MODE_DEFAULT 0
#define REPORT_MODE_BY_INTV 1

typedef struct double_point_s{
	unsigned char val[2];
	unsigned char index;
	unsigned int addr;
	void *arg;
}double_point_t;
typedef struct iec_node_list_s {
	unsigned char iv;
	unsigned char rpt_disable;
	unsigned char datalen;
	int ioaddr;
	time_t timelast;
	time_t rpt_intv;
	unsigned char databuf[8];
	CIRCLEQ_ENTRY(iec_node_list_s) link;
}iec_node_list_t;

typedef struct iec_type_list_s {
	int type;
	CIRCLEQ_ENTRY(iec_type_list_s) link;
	CIRCLEQ_HEAD(iec_node_list_Head, iec_node_list_s) iec_node_list_head;
}iec_type_list_t;

typedef struct iec_ctx_s {
	int ctxid;
	CIRCLEQ_HEAD(iec_type_list_Head, iec_type_list_s) iec_type_list_head;
}iec_ctx_t;

typedef struct pack_node_s {
	int ioaddr_size;
	unsigned char type;
	iec_node_list_t *nl;
	double_point_t *dbp;
	void *arg;
}pack_node_t;

typedef struct iec_rpt_s {
	int type;
	int report_reason;
	int count;
	void *arg;
}iec_rpt_t;

typedef struct iec_info_s {
	int ioaddr_size;
	int devaddr_size;
	int commaddr_size;
	int reason_size;
	int fragment_size;
	int maxcnt;
	int report_reason;
	unsigned char rpt_disable;
	void *arg;
	int (*msg_report)(unsigned char *databuf, int datalen, iec_rpt_t *rtp);
	int (*iec_pack_node)(pack_node_t *n, unsigned char *buf);
	void  (*report_change_data)(void *loop, iec_node_list_t *nl, unsigned char type);
	
}iec_info_t;

#endif

