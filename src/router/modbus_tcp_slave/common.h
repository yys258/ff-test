#ifndef COMMON_H
#define COMMON_H

#define PHY_PORT_COM 0
#define PHY_PORT_TCPCLINT 1
#define PHY_PORT_SERVER 2
#define PHY_PORT_UDP 3

#define ACQ_PROTOCOL_NONE 0
#define ACQ_PROTOCOL_MODBUS_RTU 1
#define ACQ_PROTOCOL_MODBUS_ASCII 2
#define ACQ_PROTOCOL_MODBUS_TCP 3

#define DATA_PROTOCOL_NONE 0
#define DATA_PROTOCOL_MODBUS_RTU 1
#define DATA_PROTOCOL_MODBUS_ASCII 2
#define DATA_PROTOCOL_MODBUS_TCP 3

typedef struct web_config_s {
	int acq_protocol;
	int acq_phy_port;
	int data_protocol;
	int data_phy_port;
}web_config_t;

typedef struct com_param
{
	 int comidx;
        int speed;
        int databits;
        int stopbits;
        int parity;
        int flowctrl;

}com_param_t;

typedef enum protye{
	ACQ,
	DATA
}protye_t;

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
	
typedef struct st_time{
	uint16_t year;
	uint8_t month;
	uint8_t date;
	uint8_t tm_wday;
	uint8_t hour;
	uint8_t min;
	uint8_t millisec_l;
	uint8_t millisec_h;
	//uint8_t sec;
}st_time_t;

#define MODBUS_MASTRT_READ_COILS 0x01
#define MODBUS_MASTRT_READ_DISCREATE 0x02
#define MODBUS_MASTRT_READ_HOLDREQ 0x03
#define MODBUS_MASTRT_READ_INPUTREQ 0x04

#include"list.h"
typedef struct dev_node_s {
	int fd;
	struct list_head dev_node;
	int devnum;
	int retrnscnt;
	unsigned char cur_state;
	unsigned char init_timeout;
	unsigned char fullcall_timeout;
	unsigned char eleccall_timeout;
	unsigned char timesyn_timeout;
	unsigned char retrns_timeout;
	
}dev_node_t;

struct list_head dev_list; 

typedef struct P104_dev_node_s {
	struct list_head dev_node;
	int fd;
	unsigned short sn;
	unsigned short recv_sn;
	int devnum;
	char ip[32];
	char port[10];
	
	unsigned char reconnet_timeout;
	unsigned char LinkStartTimeout;
	unsigned char LinkTesttimeout;
	unsigned char FullCallTimeout;
	unsigned char PowerCallTimeout;
	unsigned char link_start_confirm;
	unsigned char full_call_confirm;
	unsigned char power_call_confirm;
	unsigned char TimesynTimeout;
	unsigned char LinkStartTimeoutT1;
	unsigned char LinkStartTimeoutT2;
	unsigned char LinkStartTimeoutT3;
	unsigned char fullcallidx;
	unsigned char linkidx;
	
}p104_dev_node_t;

struct list_head p104_dev_list; 

typedef struct mdbstcp_dev_node_s {
	struct list_head dev_node;
	int fd;
	int devnum;
	char ip[32];
	char port[10];
	unsigned char reconnet_timeout;
	
}mdbstcp_dev_node_t;

struct list_head mdbstcp_dev_list; 

typedef struct datalist_node_s {
	struct list_head dev_node;
	unsigned char dataname[128];
	unsigned char datavalue[128];
	unsigned char datatype[10];
	unsigned char infoaddr[10];
#ifdef HAVE_Turkey_Ztelemetri
	char mut[20];
	char div[20];
	char offset[20];
	char max[20];
	char min[20];
#endif
	
}datalist_node_t;

struct list_head data_list;
//struct callout *pcallout=NULL;

typedef struct mdbs_register_node_s {
	struct list_head dev_node;
	unsigned char devaddr;
	unsigned char func;
	unsigned short regaddr;
	unsigned char len;
	unsigned char type;
	unsigned char dataname[64];
}mdbs_register_node_t;


void dec2hex(unsigned short n, unsigned char *buf);
void hex2str(unsigned char *org, int len, unsigned char *out);

struct list_head register_list[5];

void serial_timeout(void *pargu);

struct list_head spabus_dev; 

typedef struct {
	struct list_head dev_node;
	unsigned char devaddr;
	unsigned char ycdata[512];
	unsigned char yxdata[64];
}spabus_dev_t;

void serial_timeout(void *pargu);
#endif

