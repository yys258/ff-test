#ifndef _DEV_MGR_PACK_V2_
#define _DEV_MGR_PACK_V2_

//#define BUF_SIZE  1450 //1450
#define BUF_SIZE  10240

#define PKT_HEAD 0xFE
#define PKT_HEAD1 0xDC
#define PKT_END  0xCD
#define PKT_END1  0xEF

typedef struct _stu_pack_info
{
	unsigned char szCmd;//命令码
	unsigned char szPktSeq[2];//包序号
	
	unsigned short nDataLen;
	unsigned char *pszData;
	
}_STU_PACKET_INFO;

extern char szDevID[32];
extern char g_szSvrID[32];

int send_data_pack(const _STU_PACKET_INFO stPktInfo, unsigned char *szSendData, unsigned short *nSendLen);

int recv_data_parse_v2(const unsigned char *szRecvData, const unsigned short nRecvLen
                    , unsigned char *szParseData, unsigned short *nParseLen);

//打印调试日志
int DebugHexCode( char *title, unsigned char *hexdata, int hexlen, char *file, long line );

#define LOGF( title, hexdata, hexlen ) DebugHexCode( title, hexdata, hexlen, __FILE__, __LINE__ ); 

#endif
