#ifndef  _COMLIB_H_
#define _COMLIB_H_

#define  TAB_SIZE(a)		(sizeof((a))/sizeof((a[0])))
#define ALIGN(n, m) ((n) <= 0 ? 0 : ((n)-1) / (m) + 1)

typedef unsigned char INT8U;
typedef unsigned short INT16U;
typedef unsigned long INT32U;
typedef unsigned char UCHAR;
typedef unsigned short USHORT;

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

#define bool unsigned char
#define true 1
#define false 0

typedef int (*P_SEND_DATA)(int param, void *pData, int len);
typedef int (*P_RECV_DATA)(int param, void *pRet, int getLen);

#define COMLIB_MODBUS_RTU 0
#define COMLIB_MODBUS_TCP 1
#define COMLIB_MODBUS_ASCII 2

#define COMLIB_DATA_BIT 0

typedef enum
{ // ~{N;~};16~{N;o?=^7o?=o?=o?=~};32~{N;o?=^7o?=o?=o?=~};~{o?=o?=o?=o?=o?=H8o?=o?=o?=o?=o?=~};
	TYPE_BIT = 0,
	TYPE_INT16U,
	TYPE_INT32U,
	TYPE_FLOAT,
	TYPE_BYTE,
	TYPE_STRING,
} DATA_Read_TYPE;

typedef enum{
	BASE_DECIMAL=0,//十进制
	BASE_OCTAL,//八进制
	BASE_HEX,//十六进制
}ADDRESS_BASE;//地址进制

typedef struct{
	char *pAddressType;//地址类型
	char *randStr;//格式范围
	int isNeedAddressIndex;//是否需要地址索引
	ADDRESS_BASE baseAddress;
}REG_INFO;



typedef struct st_time_s{
	unsigned short year;
	unsigned char month;
	unsigned char  date;
	unsigned char  tm_wday;
	unsigned char  hour;
	unsigned char  min;
	unsigned char  sec;
	unsigned char  millisec_l;
	unsigned char  millisec_h;
}st_time_t;

typedef struct liblog_s {
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
}liblog_t;

typedef struct comlib_mdbs_pa_s{
	int fd;
	unsigned char mode;
	unsigned char devaddr;
	unsigned char funcode;
	unsigned short startaddr;
	unsigned short cnt;
	unsigned char sn;
	unsigned char databuf[256];
	int datalen;
	int ctidx;
	int iTmOut;
	void *ptr;
	void (*mdbs_data_proc)(int ctidx,unsigned char *databuf, int len, void *ptr);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
	
}comlib_mdbs_pa_t;

typedef struct  
{
	P_SEND_DATA pSndData;
	P_RECV_DATA pRcvData;
	int pParam;
	int stationNum;//锟斤拷站锟斤拷址
	unsigned int acqtimeout;
	void *pa;
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
}PARAM_INFO;

void comlib_mdbs_ms_sleep(int ms);
unsigned long long comlib_mdbs_get_ms();
int comlib_mdbs_sys_timeout_ms(unsigned long long timeoutms, unsigned long long lasttime);
int comlib_mdbs_msg_send(void *fd, unsigned char  *buf, int len);
int comlib_mdbs_msg_recv(void *fd, unsigned char  *buf, int maxlen);
int delta_as_bit_match(char *reg);
unsigned short delta_as_get_start_address(char *addrtype, char *startaddr);

#endif
