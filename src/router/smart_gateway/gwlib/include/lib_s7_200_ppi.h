#ifndef _S7_200_PPI_H_
#define _S7_200_PPI_H_

#define SD 0x68
#define ED 0x16

#define RGST_S 0x04
#define RGST_SM 0x05
#define RGST_AI 0x06
#define RGST_AQ 0x07
#define RGST_C 0x1E
#define RGST_I 0x81
#define RGST_Q 0x82
#define RGST_M 0x83
#define RGST_V 0x84
#define RGST_T 0x1F

#define DATATYPE_BIT 0x01
#define DATATYPE_BYTE 0x08
#define DATATYPE_WORD 0x10
#define DATATYPE_DWRD 0x20

#define BUFLEN 1450

typedef struct {
	unsigned char da;
	unsigned char sa;
	unsigned char fc;

	unsigned char rdwr;

	unsigned char datalen;
	unsigned char datatype;
	unsigned char datanum;
	//add 20200902--
	unsigned char org_datatype;
	unsigned char bitidx;
	unsigned char datacnt;
	//---
	unsigned char rgst[2];
	unsigned char offset[3];

	unsigned char dataform;//数据形式，0x03:bit, 0x04:其他
	unsigned char databits;//数据位数
	unsigned char setdata[256];
	unsigned char startaddr[20];
	unsigned char devaddr_str[20];
	
}plc_param_t;

typedef struct {
	unsigned char databuf[BUFLEN];
	unsigned char chn;
	unsigned char sn;

	//plc_t *p;
	//int (*ProcData_v25)(plc_t *p, unsigned char *portid, void *procfd, unsigned char  *sdData,int sdDataLen, plc_param_t *pa);
	int (*ProcData_v25)(void *procfd, unsigned char  *sdData,int sdDataLen, plc_param_t *pa);

	//int datalen;
	unsigned char datalen;
	void *sendfd;
	void *procfd;
	int (*RecvData)(void *sendfd, unsigned char  *sdData,int sdDataLen);
	int (*SendData)(void *sendfd, unsigned char  *sdData,int sdDataLen);
	int (*ProcData)(unsigned char chn, unsigned char *portid, void *procfd, unsigned char  *sdData,int sdDataLen, plc_param_t *pa);
	
	
}data_process_class_t;

#endif

