#ifndef __MISC__H__XXXX
#define __MISC__H__XXXX
#include <time.h>
#include <sys/time.h>
#include "lin_msgqueue.h"
#include "list.h"
typedef enum{
		DATA_BIT=0,//λ
		DATA_UINT8=1,
		DATA_INT16=2,//16λ�з���
		DATA_UINT16=3,//16λ�޷���
		DATA_INT32=4,//32λ�з���
		DATA_UINT32=5,//32λ�޷���
		DATA_FLOAT=6,//�����ȸ�����
		DATA_STRING=7,//�ַ���
		DATA_BCD16=8,//16λBCD
		DATA_BCD32=9,//32λBCD
		DATA_HEX_16=10,//16λ16����
		DATA_HEX_32=11,//16λ32����
		DATA_BINARY_16=12,//16λ������
		DATA_BINARY_32=13,//32λ������
		DATA_FLOAT_64=14,
		DATA_INT_64=15,
		DATA_STRING_CHAR=16,
		DATA_MAX,
}PLC_DATA_TYPE;
#define PING_MAX 100	
typedef struct ping_test_s
{
	struct list_head p_node;
	time_t last_ping_time;
	int serv_exist;
	int dev_exist;
	char linkID[256];
	int ping_period;
	char ping_cmd[1024];
} ping_test_t;

typedef struct ping_once_test_s
{
	struct list_head p_node;
	int status;
	int serv_exist;
	int dev_exist;
	char linkID[256];
	char ping_cmd[1024];
} ping_once_test_t;

char* get_sn(char* buf);
void get_reg_info(char*m,char*f,char*v);

#endif