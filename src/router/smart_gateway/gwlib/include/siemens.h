#ifndef _SIEMENS_H_
#define _SIEMENS_H_

#include "comlib.h"

typedef enum{
	AREA_I=0,//inputs IW ID
	AREA_IW,AREA_ID,
	AREA_Q,//output QW QD
	AREA_QW,AREA_QD,
	AREA_M,// MD MW
	AREA_MD,AREA_MW,
	AREA_DB,//Data blocks
	AREA_VW,AREA_VD,
	AREA_SMW,AREA_SMD,
	AREA_SW,AREA_SD,
	AREA_Cnt,//Cnt
	AREA_Tim,//Time
	AREA_AIW,//AIW
	AREA_AQW,//AQW
	AREA_VByte,//VByte
	AREA_IByte,//IByte
	AREA_QByte,//QByte
	AREA_MByte,//MByte
	AREA_SMByte,//SMByte
	AREA_SByte,//SByte
	/*AREA_LBit=26,
	AREA_CBit,
	AREA_TBit,
	AREA_FBit,
	AREA_KBit=30,
	AREA_MBit,
	AREA_PBit,

	AREA_DW,
	AREA_LW,
	AREA_CW,
	AREA_TW,
	AREA_FW=37,
	AREA_KW,
	AREA_PW,
	AREA_ZW,
	AREA_ZBit=41,
	AREA_SBit,
	AREA_NW,
	AREA_NBit,
	AREA_DBit,
	AREA_RW,
	AREA_RBit,
	AREA_UW,
	AREA_UBit=49,*/
	AREA_QX=50,
	AREA_IX,
	AREA_MX,
	AREA_MULTI,
	AREA_NONE
}AREA_TYPE;

typedef enum{
	S7_300=0,
	S7_200_SMART,
	S1200,
	S7_200,
}S7_DEV_TYPE;

typedef struct  
{
	S7_DEV_TYPE type;
	P_SEND_DATA pSend;
	P_RECV_DATA pRecv;
	int param;
	unsigned char devaddr;
	unsigned char srcaddr;
	unsigned char handshark;
	unsigned char cputype;
	unsigned char framecout;
	unsigned char slotcout;
	unsigned short s_protocolDataUintReference;
	unsigned short localtsap;
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);

}S7COM_PARAM;


typedef enum{
	TPDU_SIZE=0xc0,
	SRC_TSAP = 0xc1,
	DST_TSAP = 0xc2,
}PARAMETER_CODE;


/*
数据类型：
位： IB(I0.0--I0.7八位) QB(输出) MB(中间变量) DBnDBX	地址: n.n(其中DBnDBX 多了地址块索引)
16位无符号/有符号/BCD/十六进制/二进制：IW QW MW DBnDBW	地址: n (其中DBnDBX 多了地址块索引)
32位无符号/有符号/BCD/单精度浮点数/十六进制/二进制/字符串：IW QW MW ID QD MD DBnDBD DBnDBW 地址：n (其中DBnDBX 多了地址块索引)
*/


typedef enum{
	S7COMM_AREA_SYSINFO         =        0x03,        /* System info of 200 family */
	S7COMM_AREA_S         =        0x04,
	S7COMM_AREA_SYSFLAGS        =        0x05,        /* System flags of 200 family */
	S7COMM_AREA_ANAIN           =        0x06,        /* analog inputs of 200 family */
	S7COMM_AREA_ANAOUT         =         0x07,        /* analog outputs of 200 family */
	S7COMM_AREA_P               =        0x80,        /* direct peripheral access */
	S7COMM_AREA_INPUTS         =         0x81,
	S7COMM_AREA_OUTPUTS       =          0x82,
	S7COMM_AREA_FLAGS         =          0x83,
	S7COMM_AREA_DB           =           0x84 ,       /* data blocks */
	S7COMM_AREA_DI           =           0x85  ,      /* instance data blocks */
	S7COMM_AREA_LOCAL        =           0x86 ,       /* local data (should not be accessible over network) */
	S7COMM_AREA_V            =           0x87 ,       /* previous (Vorgaenger) local data (should not be accessible over network)  */
	S7COMM_AREA_COUNTER       =          28  ,        /* S7 counters */
	S7COMM_AREA_TIMER         =          29  ,        /* S7 timers */
	S7COMM_AREA_COUNTER200     =         30  ,        /* IEC counters (200 family) */
	S7COMM_AREA_TIMER200       =         31 ,         /* IEC timers (200 family) */
}S7COMM_AREA;


#define S7COMM_PERRCOD_NO_ERROR                     0x0000
#define S7COMM_PERRCOD_INVALID_BLOCK_TYPE_NUM       0x0110
#define S7COMM_PERRCOD_INVALID_PARAM                0x0112
#define S7COMM_PERRCOD_PG_RESOURCE_ERROR            0x011A
#define S7COMM_PERRCOD_PLC_RESOURCE_ERROR           0x011B
#define S7COMM_PERRCOD_PROTOCOL_ERROR               0x011C
#define S7COMM_PERRCOD_USER_BUFFER_TOO_SHORT        0x011F
#define S7COMM_PERRCOD_REQ_INI_ERR                  0x0141
#define S7COMM_PERRCOD_VERSION_MISMATCH             0x01C0
#define S7COMM_PERRCOD_NOT_IMPLEMENTED              0x01F0
#define S7COMM_PERRCOD_L7_INVALID_CPU_STATE         0x8001
#define S7COMM_PERRCOD_L7_PDU_SIZE_ERR              0x8500
#define S7COMM_PERRCOD_L7_INVALID_SZL_ID            0xD401
#define S7COMM_PERRCOD_L7_INVALID_INDEX             0xD402
#define S7COMM_PERRCOD_L7_DGS_CONN_ALREADY_ANNOU    0xD403
#define S7COMM_PERRCOD_L7_MAX_USER_NB               0xD404
#define S7COMM_PERRCOD_L7_DGS_FKT_PAR_SYNTAX_ERR    0xD405
#define S7COMM_PERRCOD_L7_NO_INFO                   0xD406
#define S7COMM_PERRCOD_L7_PRT_FKT_PAR_SYNTAX_ERR    0xD601
#define S7COMM_PERRCOD_L7_INVALID_VAR_ADDR          0xD801
#define S7COMM_PERRCOD_L7_UNKNOWN_REQ               0xD802
#define S7COMM_PERRCOD_L7_INVALID_REQ_STATUS        0xD803

typedef enum{
	S7COMM_TRANSPORT_SIZE_BIT     =      1,
	S7COMM_TRANSPORT_SIZE_BYTE    =      2,
	S7COMM_TRANSPORT_SIZE_CHAR    =      3,
	/* types of 2 bytes length */
	S7COMM_TRANSPORT_SIZE_WORD     =     4,
	S7COMM_TRANSPORT_SIZE_INT      =     5,
	/* types of 4 bytes length */
	S7COMM_TRANSPORT_SIZE_DWORD    =     6,
	S7COMM_TRANSPORT_SIZE_DINT   =       7,
	S7COMM_TRANSPORT_SIZE_REAL    =      8,
	/* Special types */
	S7COMM_TRANSPORT_SIZE_DATE    =      9,
	S7COMM_TRANSPORT_SIZE_TOD      =     10,
	S7COMM_TRANSPORT_SIZE_TIME    =      11,
	S7COMM_TRANSPORT_SIZE_S5TIME   =     12,
	S7COMM_TRANSPORT_SIZE_DT      =      15,
	/* Timer or counter */
	S7COMM_TRANSPORT_SIZE_COUNTER   =    28,
	S7COMM_TRANSPORT_SIZE_TIMER   =      29,
	S7COMM_TRANSPORT_SIZE_IEC_COUNTER  = 30,
	S7COMM_TRANSPORT_SIZE_IEC_TIMER  =   31,
	S7COMM_TRANSPORT_SIZE_HS_COUNTER  =  32,
}S7COMM_TRANSPORT_SIZE;

typedef struct  
{
	S7COMM_TRANSPORT_SIZE transportSize;
	INT16U DB_number;
	INT16U len;
	S7COMM_AREA area;
	INT16U byteAddress;
	INT8U bitAddress;
	INT8U *pRet;
}S7COM_READ_PARAM;

typedef struct  
{
	S7COMM_TRANSPORT_SIZE transportSize;
	INT16U DB_number;
	INT16U len;
	S7COMM_AREA area;
	INT16U byteAddress;
	INT8U bitAddress;
	INT8U *pData;
}S7COM_WRITE_PARAM;

typedef struct{
	AREA_TYPE dataType;
	S7COMM_TRANSPORT_SIZE transSize;
	int len;
	S7COMM_AREA area;
	int itemCount;
}AREA_TAB;

#define S7COMM_RET_TRANSPORT_SIZE_OCTET_STRING	0x09
#define S7COMM_RET_TRANSPORT_SIZE_BYTE_WORD_DWORD	0x04

#define MAX_AMQ_CALLING	1

#define MAX_PDU_LEN		(240)

#define  MAX_TPDU_SIZE	(512)

/* Protocol identifier */
#define S7COMM_PROT_ID                      0x32

#define VAR_SPECIFICATION	0x12
#define SYNTAX_ID	0x10


#define  TPK_VERSION	0x03

typedef enum{
	CC_CONNECT_CONFIRM = 0x0D,
	CR_CONNECT_REQUEST = 0x0E,
	DT_DATA	=	0x0F,	
}ISO_PDU_TYPE;

typedef enum{
 S7COMM_ROSCTR_JOB   =                0x01,
S7COMM_ROSCTR_ACK = 0x02,
 S7COMM_ROSCTR_ACK_DATA  =            0x03,
 S7COMM_ROSCTR_USERDATA     =         0x07,
 S7COMM_ROSCTR_NONE = 0xFF,
}S7COMM_ROSCTR;

typedef enum{
	S7COMM_SERV_CPU             =        0x00,
	S7COMM_SERV_SETUPCOMM       =        0xF0,
	S7COMM_SERV_READVAR        =         0x04,
	S7COMM_SERV_WRITEVAR       =         0x05,
}FUNCTION_TYPE;

#endif

