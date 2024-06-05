#include "comlib.h"
#include "datatype.h"

#define MAX_TPDU_SIZE	(512)
#define SRC_TSAP_ADDR	(0x4b54)
#define DST_TSAP_ADDR	(0x0102)
#define MAX_AMQ_CALLING	1
#define MAX_AMQ_CALLED	1
#define MAX_PDU_LEN		(240)

static INT16U s_protocolDataUintReference = 1;

#define STX		0x02
#define DLE		0x10
#define ETX		0x03
#define NAK		0x15

#define SPEC_SN_ID	(0x10)

typedef enum{
S7_300_AREA_I,
S7_300_AREA_Q,
S7_300_AREA_M,
S7_300_AREA_DB,
S7_300_AREA_NONE
}REG_TYPE;


typedef struct s7_300_mpi {
	unsigned char devaddr;
	unsigned char devaddr_str[64];
	unsigned char chn;
	unsigned char bitAddress;
	unsigned char cnt;
	int address;
	int addressIndex;
	int client_socket;
	char addressType[32];
	PLC_DATA_TYPE type;
	unsigned char isRead;
	unsigned char isNetChannel;
	unsigned char writeval[32];
//	unsigned char portid[DATA_ID_LEN];
	unsigned char isconneted;
	unsigned char datatype;
	unsigned char startaddr[20];
	P_SEND_DATA pSend;
	P_RECV_DATA pRecv;
}Siemens_s7_300_t;

