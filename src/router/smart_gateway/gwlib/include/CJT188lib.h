#ifndef _CJT188_H_
#define _CJT188_H_

typedef struct mbus_s {
	int leadnum;
	int param;
	int iTmOuts;
	unsigned char instrument_type;
	unsigned char devaddr[7];
	unsigned char ctrl;
	unsigned char sn;
	unsigned char dataid[2];
	int (*pSndData)(int param, unsigned char *pData, int len);
	int (*pRcvData)(int param, unsigned char *pRet, int getLen);
	unsigned long long (*get_now_time_ms)();
	int (*sys_timeout_ms)(unsigned long long timeoutms, unsigned long long lasttime);
	void (*ms_sleep)(int ms);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);

}CJT188_t;

int cjt188_data_read_rqst(CJT188_t * m, unsigned char * data, int len);
int cjt188_write_read_rqst(CJT188_t * m, unsigned char * data, int len);

#endif
