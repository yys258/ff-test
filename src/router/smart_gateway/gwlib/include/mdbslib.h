#ifndef __MODBUSLIB_H__
#define __MODBUSLIB_H__

typedef enum
{
    MB_ENOERR,                  /*!< no error. */
    MB_ENOREG,                  /*!< illegal register address. */
    MB_EINVAL,                  /*!< illegal argument. */
    MB_EPORTERR,                /*!< porting layer error. */
    MB_ENORES,                  /*!< insufficient resources. */
    MB_EIO,                     /*!< I/O error. */
    MB_EILLSTATE,               /*!< protocol stack in illegal state. */
    MB_ETIMEDOUT                /*!< timeout error occurred. */
} eMBErrorCode;

typedef enum
{
    MB_EX_NONE = 0x00,
    MB_EX_ILLEGAL_FUNCTION = 0x01,
    MB_EX_ILLEGAL_DATA_ADDRESS = 0x02,
    MB_EX_ILLEGAL_DATA_VALUE = 0x03,
    MB_EX_SLAVE_DEVICE_FAILURE = 0x04,
    MB_EX_ACKNOWLEDGE = 0x05,
    MB_EX_SLAVE_BUSY = 0x06,
    MB_EX_MEMORY_PARITY_ERROR = 0x08,
    MB_EX_GATEWAY_PATH_FAILED = 0x0A,
    MB_EX_GATEWAY_TGT_FAILED = 0x0B
} eMBException;

typedef struct modbus_cmd_s {
	unsigned char devaddr;
	unsigned char funcode;
	unsigned char errcode;
	unsigned char datalen;
	unsigned short  startaddr;
	unsigned short  count;
	unsigned char databuf[256];
}modbus_cmd_t;

typedef struct modbus_param_s {
	void *fd;
	int timeout_ms;
	int retsucc;
	int trytimes;
	unsigned char tcp_envid[2];
	unsigned char tcp_proid[2];
	int (*mdbs_msg_send)(void *fd, unsigned char  *buf, int len);
	int (*mdbs_msg_recv)(void *fd, unsigned char  *buf, int maxlen);
	unsigned long long (*get_now_time_ms)();
	int (*sys_timeout_ms)(unsigned long long timeoutms, unsigned long long lasttime);
	void (*mdbs_ms_sleep)(int ms);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
}modbus_param_t;

int modbus_rtu_rqst(modbus_param_t *m, modbus_cmd_t *c, unsigned char *out);
int modbus_ascii_rqst(modbus_param_t *m, modbus_cmd_t *c, unsigned char *out);
int modbus_tcp_rqst(modbus_param_t *m, modbus_cmd_t *c, unsigned char *out);
int  modbus_ascii_resp(modbus_param_t *m, modbus_cmd_t *c);
int  modbus_rtu_resp(modbus_param_t *m, modbus_cmd_t *c);
int  modbus_tcp_resp(modbus_param_t *m, modbus_cmd_t *c);

#endif
