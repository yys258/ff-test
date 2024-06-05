#ifndef DNP3MASTER_H
#define DNP3MASTER_H

#include <time.h>

#define FALSE 0
#define TRUE 1

/********************  link function code ********************/

#define		REM_LINK_RESET		0 	/* PRM=1 */
#define 		USER_PRO_RESET		1
#define		LINK_TEST			2
#define		USER_DATA			3
#define		NO_CON_USER_DATA	4
#define		REQ_LINK_STATUS		9

#define		LINK_ACK			0	/* PRM=0 */
#define		LINK_NACK			1
#define		LINK_STATUS			11
#define		NO_FUNC_LINK_SERV	14
#define		NO_USED_LINK_SERV	15

#define		NO_USED				33	/* PRM=0 or 1 */

/********************** application function code ************************/

#define     APP_CONFIRM		        0     /* Transfer Function Codes */
#define     APP_READ             	1
#define     APP_WRITE             	2

#define     APP_SELECT          	3    /* Control Function Codes */	
#define     APP_OPERATE             4
#define     APP_DIR_OPERATE			5
#define     APP_NO_ACK_DIR_OPERATE	6

#define	    APP_IMME_FREEZE			7    /* Freeze Function Codes */
#define	    APP_NO_ACK_IMME_FREEZE	8
#define	    APP_FREEZE_CLEAR		9
#define	    APP_NO_ACK_FREEZE_CLEAR	10
#define	    APP_FREEZE_TIME			11
#define	    APP_NO_ACK_FREEZE_TIME	12

#define	    APP_COLD_RESTART		13    /* App Control Function Codes */
#define	    APP_WARM_RESTART		14
#define	    APP_INIT_DATA_TO_DEF	15
#define	    APP_INIT_APPLICATION	16
#define	    APP_START				17
#define	    APP_STOP				18

#define	    APP_SAVE_CONFIG			19    /* Config Function Codes */
#define	    APP_ENABLE_UNSOLICIT_MESS	20
#define	    APP_DISABLE_UNSOLICIT_MESS	21
#define	    APP_ASSIGN_CLASS		22

#define	    APP_DELAY_MEASUREMENT	23   /* Time Synchronization Function Codes */

#define	    APP_RESP_CONFIRM		0    /* Response Function Codes */
#define	    APP_RESPONSE_CODE		129  /* Response to a request message */
#define	    APP_UNSOLICIT_MESS		130  /* Unsolicited Response */

/**********  Mask Code for the DNP Link Layer ************/

#define	    LINK_FIRST_START_OCTET	0x05
#define     LINK_SECOND_START_OCTET	0x64

#define	    LINK_DIR_MASK		0x80
#define	    LINK_PRM_MASK		0x40
#define	    LINK_FCB_MASK		0x20
#define	    LINK_FCV_MASK		0x10

#define	    LINK_DFC_MASK		0x10

#define	    LINK_FUNC_CODE_MASK		0x0f


/****** each layer interface status  *******/

#define	    LINK_STATUS_OK		0
#define	    LINK_STATUS_ERR		1
#define	    LINK_STATUS_NACK		2
#define	    LINK_STATUS_BUSY		3

#define	    TRANS_STATUS_OK		0
#define	    TRANS_STATUS_ERR		1
#define	    TRANS_STATUS_BUSY		2

/************ Mask Code for the DNP Transport Layer ***************/

#define     TRANS_FIN_MASK		0x80
#define     TRANS_FIR_MASK		0x40
		
#define     TRANS_SEQU_MASK		0x3f

/*********** Mask Code for the DNP Application Layer **************/

#define	    APP_FIR_MASK		0x80
#define	    APP_FIN_MASK		0x40
#define     APP_CON_MASK		0x20

#define	    APP_SEQU_MASK		0x1f

#define	    APP_IIN_BIT1_MASK		0x02	/* for read class 1 */
#define	    APP_IIN_BIT2_MASK		0x04	/* for read class 2 */ 
#define	    APP_IIN_BIT3_MASK		0x08	/* for read class 3 */
#define	    APP_IIN_BIT4_MASK		0x10    /* for time synchronization */
#define	    APP_IIN_BIT5_MASK		0x20 	/* output point in the local state */
#define     APP_IIN_BIT6_MASK		0x40	/* device trouble */
#define     APP_IIN_BIT7_MASK		0x80	/* device restart */

#define	    APP_INDEX_SIZE_MASK		0x70
#define	    APP_QUAL_CODE_MASK		0x0f

#define	    APP_NO_INDEX_PREFIX		0	/*  about index size */
#define	    APP_WITH_BYTE_INDEX		1
#define	    APP_WITH_WORD_INDEX		2
#define	    APP_WITH_DWORD_INDEX	3
#define	    APP_WITH_BYTE_INDEX_SIZE	4
#define	    APP_WITH_WORD_INDEX_SIZE	5
#define	    APP_WITH_DWORD_INDEX_SIZE	6

#define	    APP_BYTE_START_STOP		0	/*  about qualifier code */
#define	    APP_WORD_START_STOP		1
#define	    APP_DWORD_START_STOP	2

#define	    APP_BYTE_ABSOLUTE_ADDS	3
#define	    APP_WORD_ABSOLUTE_ADDS	4
#define	    APP_DWORD_ABSOLUTE_ADDS	5

#define	    APP_ALL_DATA_OBJECT		6 	/* no range field */

#define	    APP_BYTE_SINGLE_FIELD	7	/* the Range Field's value = the number of data obj */
#define	    APP_WORD_SINGLE_FIELD	8
#define	    APP_DWORD_SINGLE_FIELD	9

#define	    APP_FREE_FORMAT		11

/*---- 限定词码的意义(Qualifier Code) ------*/

#define     START_STOP_BYTE             0 
#define     START_STOP_WORD             1 
#define     START_STOP_DWORD            2 
#define     ABSOLUTE_ADDRESS_BYTE       3 
#define     ABSOLUTE_ADDRESS_WORD       4 
#define     ABSOLUTE_ADDRESS_DWORD      5 
#define     ALL_OBJECTS                 6 
#define     SINGLE_FIELD_BYTE           7 
#define     SINGLE_FIELD_WORD           8 
#define     SINGLE_FIELD_DWORD          9 

/*----- Qualifier Index types ----*/

#define     NO_INDEX    	   	0
#define     BYTE_INDEX  	   	1 
#define     WORD_INDEX  	   	2 
#define     DWORD_INDEX 	  	3 

/*---- 数据应用层数据类型宏定义 ------*/

     /*   object     */

#define     DNP_BINARY_INPUT             1 
#define     DNP_BINARY_INPUT_CHANGE      2 
#define     DNP_BINARY_OUTPUT            10 
#define     DNP_CONTROL_BLOCK            12 
#define     DNP_COUNTER_INPUT            20 
#define     DNP_FROZEN_COUNTER_INPUT     21 
#define     DNP_COUNTER_INPUT_EVENT      22 
#define     DNP_FROZEN_COUNTER_EVENT     23 
#define     DNP_ANALOG_INPUT             30 
#define     DNP_FROZEN_ANALOG	         31 
#define     DNP_ANALOG_INPUT_CHANGE      32 
#define     DNP_FROZEN_ANALOG_CHANGE     33 
#define     DNP_ANALOG_OUTPUT_STATUS     40 
#define     DNP_ANALOG_OUTPUT_BLOCK      41 
#define     DNP_TIME_DATE                50 
#define     DNP_TIME_DATE_CTO	         51 
#define     DNP_TIME_DELAY               52  
#define     DNP_CLASS_DATA               60 
#define     DNP_DEVICE_DATA	  	 80 
#define     DNP_ALT_NUM	 		 100 

#define     DNP_MAX_OBJECTS              101 

/****-------  all dnp frame type ---------*/

#define	    ALL_BIT_BIN_INPUT			0
#define	    SINGLE_BIT_BIN_INPUT		1
#define	    BIN_INPUT_WITH_STATUS		2

#define	    ALL_BIN_INPUT_CHANGE		3
#define	    BIN_INPUT_CHANGE_NO_TIME		4
#define	    BIN_INPUT_CHANGE_WITH_TIME		5

#define	    CTRL_RELAY_OUTPUT_BLOCK		6 

#define	    ALL_ANALOG_INPUT			7
#define	    WORD_ANALOG_INPUT			8
#define	    WORD_ANALOG_INPUT_NO_FLAG		9

#define	    TIME_AND_DATE			10

#define	    CLASS_0_DATA			11
#define	    CLASS_1_DATA			12
#define	    CLASS_0_1_DATA			13
#define	    CLASS_2_DATA			14
#define	    CLASS_3_DATA			15

#define		AnalogInput32			16
#define		AnalogInput16			17
#define		AnalogInputNoFlag32		18
#define		AnalogInputShortFloat	19
#define		AnalogChangeEvent		20
#define		AnalogChgEventNoWTime32	21
#define		AnalogChgEventWTime32	22
#define		AnalogChgEventWTime16	23
#define		ShortFloatAnalogChgEvent 24
#define		ALL_BIN_OUTPUT			25
#define		BIN_OUTPUT				26
#define		BIN_OUTPUT_STATUS		27
#define		CONTROL_RELAY_OUTPUT_BLOCK 28
#define		ALL_BIN_COUNTER			29
#define		BIN_COUNTER32			30
#define		BIN_COUNTER16			31
#define		BIN_CounterNoFlag32		32
#define		BIN_CounterNoFlag16		33
#define		ALL_FrozenCounter		34
#define		FrozenCounter32			35
#define		FrozenCounter16			36
#define		FrozenCounterNoFlag32	37
#define		FrozenCounterNoFlag16	38
#define		ALL_CounterChgEvent		39
#define		ALL_AnalogOuputStatus	40
#define		AnalogOutputStatus32	41
#define		AnalogOutputStatus16	42
#define		ShortFloatAnalogOutputStatus 43
#define		AnalogOutputBlock32		44
#define		AnalogOutputBlock16		45
#define		ShortFloatAnalogOutputBlock 46
#define		TIME_AND_DATE_CTO		47
#define		UnSynchronisedTIME_AND_DATA_CTO 48

#define     FRAME_NO_USED		55

/*-----------  frame response type  ----------*/

#define	    APP_CONFIRM			0
#define     APP_RESPONSE		1
#define	    APP_UNSOLICITIED		2

/*----------  yk type  ---------------*/

#define		DNP_TK_SELECT		0
#define		DNP_TK_OPERATE		1
#define		DNP_TK_DIRECT		2

#define		YK_CLOSE			1
#define		YK_TRIP				2

/*---------  about DNP parameter  ------------*/

#define	    MAX_PACK_COUNT		6

//#define	    LOCAL_SOURCE_ADDR		0x0320

#define	    DNP_FTU_TOTAL		5

/* -------   */

#define   PW_BREAKER_REL_RDB_NO		53
#define   PW_FTU_NODE_RDB_NO		54


#define  PW_EVERY_FAC_FTU_NUM		10
#define  PW_EVERY_FAC_SW_NUM		40
#define  PW_EVERY_FTU_SW_NUM		5

#define  PW_FTU_YK_ON_TYPE		0x01
#define  PW_FTU_YK_OFF_TYPE		0x02
#define  PW_STATION_YK_ON_TYPE		0x03
#define  PW_STATION_YK_OFF_TYPE		0x04

#define  PW_GET_FTU_POWER_TYPE      	0x05
#define  PW_GET_FTU_ALL_YX_TYPE     	0x06


#define  EXIST		1
#ifdef HAVE_FF_PMO_QR_002
#include "dnp3api.h"

#define  T_NONE		2
#else
#define  NONE		2
#endif

typedef struct DnpYkStruct{
	unsigned char	fac_no ;   
	unsigned char	ftu_no ;		
	unsigned short	sw_no ;
	unsigned char	status; 
	unsigned char	type;
}DnpYkStruct_t;

typedef struct DnpYcStruct{
	unsigned char datalen;
	unsigned char	status; 
	unsigned char	type;
	unsigned char index;
	unsigned char databuf[8];
}DnpYcStruct_t;

#define TYPE_AI_FLT "AI_float"
#define TYPE_AI_16BIT "AI_16bit"
#define TYPE_AI_32BIT "AI_32bit"
#define TYPE_AO_FLT "AO_float"
#define TYPE_AO_16BIT "AO_16bit"
#define TYPE_AO_32BIT "AO_32bit"
#define TYPE_DI "BinaryInput"
#define TYPE_DO "BinaryOutput"
#define TYPE_DI2 "BinaryInput2"

typedef struct dnp3_rqst_s{
	int datatype;
	int overturn;
	DnpYkStruct_t DnpYk;
	DnpYcStruct_t DnpYc;
}dnp3_rqst_t;

typedef struct dnp3_s {
	int fd;
	unsigned char isnet;
	unsigned char trnsseq;
	unsigned char appseq;
	unsigned char linkfcv;
	unsigned char linkfcb;
	unsigned short desaddr;
	unsigned short srcaddr;
	unsigned char *databuf;
	unsigned char linkstat;
	unsigned char lostcnt;
	unsigned char lostcnt_max;
	unsigned char linkalive_check_on;
	unsigned char relay_qualifier;
	int datalen;
	int iTmOuts;
	time_t timereconnect;
	time_t timeclass0;
	time_t timeclass0_intv;
	time_t timeclass1;
	time_t timeclass1_intv;
	time_t timeclass2;
	time_t timeclass2_intv;
	time_t timeclass3;
	time_t timeclass3_intv;
	time_t timesync;
	time_t timesync_intv;
	time_t timeresetink;
	time_t timelink_alive;
	
	int (*data_write)(int fd, unsigned char *buf, int len);
	int (*data_read)(int fd, unsigned char *buf, int len);
	void (*data_parser)(struct dnp3_s *dnp3);
	void (*linkreset_callbak)(struct dnp3_s *dnp3);
	void (*link_disconnet_callback)(struct dnp3_s *dnp3);
	void (*link_connet_callback)(struct dnp3_s *dnp3);
	unsigned long long (*get_now_time_ms)();
	int (*sys_timeout_ms)(unsigned long long timeoutms, unsigned long long lasttime);
	void (*ms_sleep)(int ms);
	void (*liblog)(const char *format,...);
	void (*data_dump)(char *label, unsigned char *buf, int  len);
	void *ptr;
}
dnp3_t;

#endif
