#ifndef LSXGBCNET_H
#define LSXGBCNET_H
#include "comlib.h"

#define ENQ	0x05
#define EOT	0x04
#define ACK	0x06
#define ETX	0x03
#define NAK	0x15

typedef enum{
	AREA_LBit=26,
	AREA_CBit,
	AREA_TBit,
	AREA_FBit,
	AREA_KBit,
	AREA_MBit,
	AREA_PBit,

	AREA_DW,
	AREA_LW,
	AREA_CW,
	AREA_TW,
	AREA_FW,
	AREA_KW,
	AREA_PW,
	
	AREA_ZW,
	AREA_ZBit,
	AREA_SBit,
	AREA_NW,
	AREA_NBit,
	AREA_DBit,
	AREA_RW,
	AREA_RBit,
	AREA_UW,
	AREA_UBit,
	AREA_LS_NONE
}
LS_DATA_TYPE;

typedef struct ls_xgb_cnet_s
{
	unsigned char chn;
	LS_DATA_TYPE addressType;
	DATA_Read_TYPE type;
	unsigned char isRead;
	int address;
	int addressIndex;
	int isNetChannel;
	unsigned char isconneted;
	int subAddr;
	unsigned char writeval[32];
//	unsigned char portid[DATA_ID_LEN];
	unsigned char devaddr_str[32];
	unsigned char startaddr[32];
	
}ls_xgb_cnet_t;


typedef void (*LS_SEND_DATA)(INT32U param, void *pData, int len);
typedef int (*LS_RECV_DATA)(INT32U param, void *pRet, int getLen);

#endif
