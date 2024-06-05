#ifndef _PLC_H_
#define _PLC_H_
//#include "LibComm.h"

typedef struct mdbs_input_s {
	unsigned char mdbsrtu_overtcp;
	unsigned char iseth;
	unsigned char sn;
	unsigned char bindidx;
	unsigned int devtyp;
	void *ptr;
	void (*mdbs_data_proc)(int ctidx,unsigned char *databuf, int len,void *ptr);
}mdbs_input_t;

typedef struct delta_devp_input_s {
	unsigned char mode;
}delta_devp_input_t;

typedef struct s7com_dev_pa_s{
	unsigned char cputype;
	unsigned char framecout;
	unsigned char slotcout;
	unsigned short localtsap;
}s7com_dev_pa_t;

typedef struct fatek_input_s {
	char devaddr[16];
	unsigned char iseth;
}fatek_input_t;

typedef struct fatek_s {
	unsigned char is_eth_mode;
	unsigned char devaddr;
	unsigned char func;
	char reg[24];
	char startaddr[8];
	unsigned char cnt;
	unsigned char datalen;
	unsigned char data[512];

}fatek_t;

typedef struct hollysys_input_s {
	unsigned int devtyp;
	unsigned int *last_connect_timer;
	unsigned char iseth;
	char startaddr[12];
}misc_plc_input_t;

typedef struct s7ppi_input_s {
	unsigned char datatype;
	char devaddr[10];
	char startaddr[10];
}s7ppi_input_s;

typedef struct s7_input_s {
	s7com_dev_pa_t *devpa;
	unsigned short *sn;
	unsigned int devtyp;
	unsigned char srcaddr;
	unsigned char datatype;
	unsigned char iseth;
	char startaddr[10];
}s7_input_t;

typedef struct mitsubishi_input_s {
	unsigned int devtyp;
	char startaddr[10];
	unsigned char datatype;
}mitsubishi_input_t;

#endif
