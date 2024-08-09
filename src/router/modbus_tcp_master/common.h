#ifndef COMMON_HDR
#define COMMON_HDR
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include<string.h>
#include<stdio.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include "list.h"

/*
* Macros
*/
#define COM_MAX_ZERO_ERR_CNT 5

#define    SUBMODE_SW_UDP      1
#define    SUBMODE_SW_PUREUDP  2
#define    SUBMODE_SW_TCP      3
#define    SUBMODE_SW_PURETCP  4
#define    SUBMODE_SW_TCPSVR   5
#define	   SUBMODE_SW_TCST	   6
#define    SUBMODE_SW_MODBUS_TCP 7
#define    SUBMODE_SW_DCUDP 8
#define    SUBMODE_SW_MODBUS_RTU 9
#define    SUBMODE_SW_HTTP 10
#define    SUBMODE_SW_DCTCP 11
//added by junjinlee 2012-05-25 begin
#define MODE_SER2NET  1
#define MODE_ETH2PPP  3
#define MODE_SER2PPP  2
#define MODE_COMMON   4

#define	SIGNAL_SER2PPP 57
#define SIGPPPON    58
#define SIGPPPOFF   62

#define         DEBUG_TYPE_CONSOLE      0
#define         DEBUG_TYPE_NET          1


#define BUF_SIZE  8096

extern	char szRcvBuf[BUF_SIZE+1+16];//left 16 bytes for dtu format
extern  char szSndBuf[BUF_SIZE+1+16];
extern unsigned int submode;
/*
*  functions declaration
*/
extern void APP_TRACE(const char *format,...);

unsigned short CRC16(unsigned char * puchMsg,unsigned short  usDataLen);
unsigned char get_bit(unsigned char *buf,int bit);
int get_regst_address(unsigned char *straddr, int flag);

struct list_head mdbstcp_dev_list; 

typedef struct devlist_node_s {
	struct list_head dev_node;
	unsigned char devaddr;
	unsigned char func;
	unsigned char datatype;
	unsigned short startaddr;
	unsigned char rgstoffset[24];
	unsigned short cnt;
	unsigned char name[64];
	unsigned char portid[64];
	unsigned char databuf[128];
	unsigned char recvFlag;
	unsigned char recvbuf[128];
}devlist_node_t;

#endif
