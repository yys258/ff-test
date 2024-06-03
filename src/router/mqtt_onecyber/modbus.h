#ifndef __MODBUS__H__
#define __MODBUS__H__

typedef char    BOOL;
typedef unsigned char UCHAR;
typedef unsigned char BYTE;
typedef char    CHAR;
typedef unsigned short USHORT;
typedef short   SHORT;

typedef unsigned long ULONG;
typedef long    LONG;
typedef enum
{
    MB_PAR_NONE,                /*!< No parity. */
    MB_PAR_ODD,                 /*!< Odd parity. */
    MB_PAR_EVEN                 /*!< Even parity. */
} eMBParity;

typedef struct
{
    int     Baudrate1;                 //select
    int     DataBit1;                  //select
    int     Parity1;                   //select
    int     StopBit1;                  //select
    int     FlowControl1;              //select
    int     SubModeSW;                 //select
}WebConf;

#ifdef HAVE_QCA9531
#define pCom1	"/dev/ttyS0"
#else
#define pCom1	"/dev/ttyS1"
#endif
//配置的表
struct _MODBUS_REG_TABLE_
{
	char errFlag;//0,第一次采集异常,需要发送采集错误的信息,发送成功后置1,成功采集后置0
	char uploadFlag;//首次上传的标识,1为上传过
	char channelID[11];
	char threshold[11];//阀值
	unsigned short datatype;//数据类型
	char slv_addr[5];//从设备地址
	UCHAR reg[100];//1~50 reg,every reg has 2byte
};

typedef struct com_param
{
	 int comidx;
        int speed;
        int databits;
        int stopbits;
        int parity;
        int flowctrl;

}com_param_t;

#define MODBUS_MASTRT_READ_COILS 0x01
#define MODBUS_MASTRT_READ_DISCRETE 0x02
#define MODBUS_MASTRT_READ_HOLDREQ 0x03
#define MODBUS_MASTRT_READ_INPUTREQ 0x04

int init_serial();
int modbus_process(int serfd,int acq_intv,int sock);
int get_ser_data(int fd, unsigned char *recv_buf,int max_len,int timeout_ms);
int write_ser_data(int fd,char *szCmdBuf, int cmdlen,int iTmOut);

#define loghex( title, hexdata, hexlen ) DebugHexCode( title, hexdata, hexlen )

#endif
