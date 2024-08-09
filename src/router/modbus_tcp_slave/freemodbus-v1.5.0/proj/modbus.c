/*
 * FreeModbus Libary: Win32 Demo Application
 * Copyright (C) 2006 Christian Walter <wolti@sil.at>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * File: $Id: demo.c,v 1.1 2007/09/12 10:15:56 wolti Exp $
 */

 /**********************************************************
 *	Linux TCP support.
 *	Based on Walter's project. 
 *	Modified by Steven Guo <gotop167@163.com>
 ***********************************************************/

/* ----------------------- Standard C Libs includes --------------------------*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"

/* ----------------------- Defines ------------------------------------------*/

#include "common.h"
#define PROG            "freemodbus"

#define REG_INPUT_START 1000
#define REG_INPUT_NREGS 600
#define REG_HOLDING_START 2000
#define REG_HOLDING_NREGS 1000
#define REG_COILS_START 3000
#define REG_COILS_NREGS 600
#define REG_Discrete_START 4000
#define REG_Discrete_NREGS 600

/* ----------------------- Static variables ---------------------------------*/
static USHORT   usRegInputStart = REG_INPUT_START;
static USHORT   usRegInputBuf[REG_INPUT_NREGS];
static USHORT   usRegHoldingStart = REG_HOLDING_START;
static USHORT   usRegHoldingBuf[REG_HOLDING_NREGS];
static USHORT   usCoilsStart = REG_COILS_START;
static CHAR   usCoilsBuf[REG_COILS_NREGS];
static USHORT   usDiscreteStart = REG_Discrete_START;
static CHAR   usDiscreteBuf[REG_Discrete_NREGS];

static pthread_mutex_t xLock = PTHREAD_MUTEX_INITIALIZER;
static enum ThreadState
{
    STOPPED,
    RUNNING,
    SHUTDOWN
} ePollThreadState;

/* ----------------------- Static functions ---------------------------------*/
static BOOL     bCreatePollingThread( void );
static enum ThreadState eGetPollingThreadState( void );
static void     eSetPollingThreadState( enum ThreadState eNewState );
static void* pvPollingThread( void *pvParameter );

static unsigned char mdbs_datalist[40000]="";
void find_dataname_by_addr(int addr, unsigned char type, char *name);
int mdbs_get_data(UCHAR f);

/* ----------------------- Start implementation -----------------------------*/
#define MODBUS_TCP 1
#define MODBUS_TCP_FALSE 0
BOOL bDoExit = FALSE;
BOOL
bSetSignal( int iSignalNr, void ( *pSigHandler ) ( int ) )
{
    BOOL            bResult;
    struct sigaction xNewSig, xOldSig;

    xNewSig.sa_handler = pSigHandler;
    sigemptyset( &xNewSig.sa_mask );
    xNewSig.sa_flags = 0;
    if( sigaction( iSignalNr, &xNewSig, &xOldSig ) != 0 )
    {
        bResult = FALSE;
    }
    else
    {
        bResult = TRUE;
    }
    return bResult;
}

void
vSigShutdown( int xSigNr )
{
    switch ( xSigNr )
    {
    case SIGQUIT:
    case SIGINT:
    case SIGTERM:
        vSetPollingThreadState( SHUTDOWN );
        bDoExit = TRUE;
    }
}

void
vSetPollingThreadState( enum ThreadState eNewState )
{
    ( void )pthread_mutex_lock( &xLock );
    ePollThreadState = eNewState;
    ( void )pthread_mutex_unlock( &xLock );
}

#define APPASCII(c)    ((((unsigned char)c)>=0x7f || ((unsigned char)c)<=0x20)? '.':c)
void APP_DUMP_BUFFER(int len,char *p)
{
//#define APP_TRACE printf
	int i,j,k,m;
    char szTemp[100],c[10];
	i=j=k=m=0;
	while((len>=16)&&((i+16)<len))
	{
		APP_TRACE("%02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x | %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",p[i]&0x0ff,p[i+1]&0x0ff,p[i+2]&0x0ff,p[i+3]&0x0ff,p[i+4]&0x0ff, 
		p[i+5]&0x0ff,p[i+6]&0x0ff,p[i+7]&0x0ff,p[i+8]&0x0ff,p[i+9]&0x0ff,p[i+10]&0x0ff,p[i+11]&0x0ff,p[i+12]&0x0ff,p[i+13]&0x0ff,p[i+14]&0x0ff,p[i+15]&0x0ff 
		,APPASCII(p[i]&0x0ff),APPASCII(p[i+1]&0x0ff),APPASCII(p[i+2]&0x0ff),APPASCII(p[i+3]&0x0ff),APPASCII(p[i+4]&0x0ff),APPASCII(p[i+5]&0x0ff), 
		APPASCII(p[i+6]&0x0ff),APPASCII(p[i+7]&0x0ff),APPASCII(p[i+8]&0x0ff),APPASCII(p[i+9]&0x0ff),APPASCII(p[i+10]&0x0ff),APPASCII(p[i+11]&0x0ff),
		APPASCII(p[i+12]&0x0ff),APPASCII(p[i+13]&0x0ff),APPASCII(p[i+14]&0x0ff),APPASCII(p[i+15]&0x0ff));
        if(i+16<len)
			i+=16;
        else 
        {
        	break;
        }
	}
	j=len-i;
    k=0;
	m=0;
	
	if(j>0)
	{
		while(k<j)
        {
		    sprintf(c,"%02x ",p[i+k++]&0x0ff);
			memcpy(szTemp+m,c,3);
			m+=3;
		}	
			
		while(k<16)
        {
			memcpy(szTemp+m,"   ",3);
            m+=3;
            k++;
        }
		k=0;
		
		memcpy(szTemp+m,"| ",2);
		m+=2;
		while(k<j)
		{
		    szTemp[m++]=APPASCII(p[i+k]&0x0ff);
			k++;
		}
        szTemp[m]=0;
		APP_TRACE("%s",szTemp);
	}
}


int
rtu_ascii_main( eMBMode mode )
{
    int             iExitCode;
    CHAR            cCh;
    com_param_t param;
    get_com_param(&param, DATA);
    unsigned char sladdr = atoi(get_nvram_param("datasvr_sladdr"));
   
    const UCHAR     ucSlaveID[] = { 0xAA, 0xBB, 0xCC };
    APP_TRACE("slave addr:%d", sladdr);
  /*  if( !bSetSignal( SIGQUIT, vSigShutdown ) ||
        !bSetSignal( SIGINT, vSigShutdown ) || !bSetSignal( SIGTERM, vSigShutdown ) )
    {
        fprintf( stderr, "%s: can't install signal handlers: %s!\n", PROG, strerror( errno ) );
        iExitCode = EXIT_FAILURE;
    }
    else */
    if( eMBInit( mode, sladdr, param.comidx, param.speed, param.parity) != MB_ENOERR )
     //if( eMBInit( MB_RTU, 0x0A, 0, 115200, MB_PAR_NONE) != MB_ENOERR ) //默认为奇校验
    {
        fprintf( stderr, "%s: can't initialize modbus stack!\n", PROG );
        iExitCode = EXIT_FAILURE;
    }
    else if( eMBSetSlaveID( 0x34, TRUE, ucSlaveID, 3 ) != MB_ENOERR )
    {
        fprintf( stderr, "%s: can't set slave id!\n", PROG );
        iExitCode = EXIT_FAILURE;
    }
    else
    {
       // vSetPollingThreadState( STOPPED );

	    vSetPollingThreadState( RUNNING );
		APP_TRACE("[%s](%d)", __func__, __LINE__);
	    if( eMBEnable(  ) == MB_ENOERR )
	    {
	    	APP_TRACE("[%s](%d)eMBEnable", __func__, __LINE__);
	        do
	        {
	        	//APP_TRACE("[%s](%d)", __func__, __LINE__);
	            if( eMBPoll(MODBUS_TCP_FALSE, 0) != MB_ENOERR )
	                break;
	            usRegInputBuf[0] = ( USHORT ) rand(  );
	        }
	        while( eGetPollingThreadState(  ) != SHUTDOWN );
	    }

	    ( void )eMBDisable(  );

	    vSetPollingThreadState( STOPPED );

    }
    return iExitCode;
}

int
modbus_main( char *mode)
{
    int             iExitCode;
    CHAR           cCh;
    BOOL            bDoExit;
    int proto = atoi(get_nvram_param("portsel"));
	APP_TRACE("[%s](%d)mode=%d", __func__, __LINE__,proto);
    int tcpport;
    char ip[64]="";
    if(proto == 1) {
	 strcpy(ip, get_nvram_param("remoteip"));
	 nvram_set("remoteip", ip);
	 tcpport = atoi(get_nvram_param("remote_port"));
	 nvram_set("remote_port", get_nvram_param("remote_port"));
    } else {
    	tcpport = atoi(get_nvram_param("listen_port"));
    }
    mdbs_init();
	//nvram_set("modbusrun", "1");
    if (0 == strcmp(mode, "rtu")) {
		rtu_ascii_main(MB_RTU);
    }
    else if (0 == strcmp(mode, "ascii")) {
		rtu_ascii_main(MB_ASCII);
    }
    else {
	    if( eMBTCPInit( ip, tcpport ) != MB_ENOERR )
	    {
	        fprintf( stderr, "%s: can't initialize modbus stack!\r\n", PROG );
	        iExitCode = EXIT_FAILURE;
	    }
	    else
	    {

		    eSetPollingThreadState( RUNNING );

		    if( eMBEnable(  ) == MB_ENOERR )
		    {
		 
		        do
		        {
		            if( eMBPoll(MODBUS_TCP,proto) != MB_ENOERR )
		                break;

		        }
		        while( eGetPollingThreadState(  ) != SHUTDOWN );
		    }

		    ( void )eMBDisable(  );

		    eSetPollingThreadState( STOPPED );

	}
   }
    return iExitCode;
}

BOOL
bCreatePollingThread( void )
{
    BOOL            bResult;
	pthread_t       xThread;
    if( eGetPollingThreadState(  ) == STOPPED )
    {
        if( pthread_create( &xThread, NULL, pvPollingThread, NULL ) != 0 )
        {
            /* Can't create the polling thread. */
            bResult = FALSE;
        }
        else
        {
            bResult = TRUE;
        }
    }
    else
    {
        bResult = FALSE;
    }

    return bResult;
}

void* pvPollingThread( void *pvParameter )
{
    eSetPollingThreadState( RUNNING );

    if( eMBEnable(  ) == MB_ENOERR )
    {
        do
        {
            if( eMBPoll(MODBUS_TCP,0) != MB_ENOERR )
                break;
        }
        while( eGetPollingThreadState(  ) != SHUTDOWN );
    }

    ( void )eMBDisable(  );

    eSetPollingThreadState( STOPPED );

    return 0;
}

enum ThreadState
eGetPollingThreadState(  )
{
    enum ThreadState eCurState;

    ( void )pthread_mutex_lock( &xLock );
    eCurState = ePollThreadState;
    ( void )pthread_mutex_unlock( &xLock );

    return eCurState;
}

void
eSetPollingThreadState( enum ThreadState eNewState )
{
    ( void )pthread_mutex_lock( &xLock );
    ePollThreadState = eNewState;
    ( void )pthread_mutex_unlock( &xLock );
}

eMBErrorCode
eMBRegInputCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs )
{
    eMBErrorCode    eStatus = MB_ENOERR;
    int             iRegIndex;

   int eMode = MB_REG_READ;
   if(eMode == MB_REG_WRITE) {
	char name[64]="";
	char datavalue[512]="";
	find_dataname_by_addr(usAddress-1, 0x06, name);
   	APP_TRACE("addr=%d, regnum=%d, name=%s", usAddress, usNRegs, name);
    	APP_DUMP_BUFFER(2*usNRegs, pucRegBuffer);
	 unsigned char outdata[512]="";
	 hex2str(pucRegBuffer, 2*usNRegs, outdata);
	 strcpy(datavalue, nvram_safe_get("writeval"));
	 int len = strlen(datavalue);
	 nvram_set("ctrl_data_name", name);
	 nvram_set("mdbswrite", "1");
	 if(len>0) {
	 	strcpy(datavalue+len, outdata);
		nvram_set("writeval",datavalue);
	 } else {
		nvram_set("writeval",outdata);
	 }
	return eStatus;
   }
   else if(eMode== MB_REG_READ) {
 	char name[64]="";
	char datavalue[512]="";
	char outvalue[512]="";
	find_dataname_by_addr1(usAddress-1, name);
	char datatype, type,func;
	int len = get_dataname(name, &datatype, datavalue, &type, &func);
	APP_DUMP_BUFFER(len, datavalue);
	if(len>=usNRegs*2) {
		memcpy(pucRegBuffer, datavalue, usNRegs*2);
		APP_TRACE("[eMBRegInputCB]addr=%d, regnum=%d, name=%s", usAddress-1, usNRegs, name);
		APP_DUMP_BUFFER(2*usNRegs, pucRegBuffer);
		return eStatus;
	} else {
		return MB_ENOREG;
	}
   }
   
  mdbs_get_data(MODBUS_MASTRT_READ_INPUTREQ);
    if( ( usAddress >= usRegInputStart )
        && ( usAddress + usNRegs <= usRegInputStart + REG_INPUT_NREGS ) )
    {
        iRegIndex = ( int )( usAddress - usRegInputStart );
        while( usNRegs > 0 )
        {
            *pucRegBuffer++ = ( unsigned char )( usRegInputBuf[iRegIndex-1] >> 8 );
            *pucRegBuffer++ = ( unsigned char )( usRegInputBuf[iRegIndex-1] & 0xFF );
            iRegIndex++;
            usNRegs--;
        }
    }
    else
    {
        eStatus = MB_ENOREG;
    }

    return eStatus;
}

eMBErrorCode
eMBRegHoldingCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs, eMBRegisterMode eMode )
{
    eMBErrorCode    eStatus = MB_ENOERR;
    int             iRegIndex;

   if(eMode == MB_REG_WRITE) {
	char name[64]="";
	char datavalue[2048]="";
	find_dataname_by_addr(usAddress-1, 0x06, name);
   	APP_TRACE("addr=%d, regnum=%d, name=%s", usAddress, usNRegs, name);
    	APP_DUMP_BUFFER(2*usNRegs, pucRegBuffer);
	 unsigned char outdata[512]="";
	 hex2str(pucRegBuffer, 2*usNRegs, outdata);
	 strcpy(datavalue, nvram_safe_get("writeval"));
	 int len = strlen(datavalue);
	 nvram_set("ctrl_data_name", name);
	 nvram_set("mdbswrite", "1");
	 APP_TRACE("----[%s]----", __func__);
	 if(len>0) {
	 	strcpy(datavalue+len, outdata);
		nvram_set("writeval",datavalue);
	 } else {
		nvram_set("writeval",outdata);
	 }
	return eStatus;
   }
   else if(eMode== MB_REG_READ) {
 	char name[64]="";
	char datavalue[512]="";
	char outvalue[512]="";
	find_dataname_by_addr1(usAddress-1, name);
	char datatype, type,func;
	int len = get_dataname(name, &datatype, datavalue, &type, &func);
	APP_DUMP_BUFFER(len, datavalue);
	if(len>=usNRegs*2) {
		memcpy(pucRegBuffer, datavalue, usNRegs*2);
		APP_TRACE("addr=%d, regnum=%d, name=%s", usAddress-1, usNRegs, name);
		APP_DUMP_BUFFER(2*usNRegs, pucRegBuffer);
		return eStatus;
	} else {
		return MB_ENOREG;
	}
   }

    if( ( usAddress >= usRegHoldingStart ) &&
        ( usAddress + usNRegs <= usRegHoldingStart + REG_HOLDING_NREGS ) )
    {
        iRegIndex = ( int )( usAddress - usRegHoldingStart );
        switch ( eMode )
        {
            /* Pass current register values to the protocol stack. */
        case MB_REG_READ:
	     mdbs_get_data(MODBUS_MASTRT_READ_HOLDREQ);
            while( usNRegs > 0 )
            {
                *pucRegBuffer++ = ( UCHAR ) ( usRegHoldingBuf[iRegIndex-1] >> 8 );
                *pucRegBuffer++ = ( UCHAR ) ( usRegHoldingBuf[iRegIndex-1] & 0xFF );
                iRegIndex++;
                usNRegs--;
            }
            break;

            /* Update current register values with new values from the
             * protocol stack. */
        case MB_REG_WRITE:
            while( usNRegs > 0 )
            {
                usRegHoldingBuf[iRegIndex-1] = *pucRegBuffer++ << 8;
                usRegHoldingBuf[iRegIndex-1] |= *pucRegBuffer++;
                iRegIndex++;
                usNRegs--;
            }
        }
    }
    else
    {
        eStatus = MB_ENOREG;
    }
    return eStatus;
}

typedef struct bit8_s{
	unsigned char bit0:1;
	unsigned char bit1:1;
	unsigned char bit2:1;
	unsigned char bit3:1;
	unsigned char bit4:1;
	unsigned char bit5:1;
	unsigned char bit6:1;
	unsigned char bit7:1;
}bit_t;

void set_bit_n(bit_t *byte, int n, unsigned char value)
{
	
	switch(n)
	{
		case 0:
			byte->bit0 =value;break;
		case 1:
			byte->bit1 =value;break;
		case 2:
			byte->bit2 =value;break;
		case 3:
			byte->bit3 =value;break;
		case 4:
			byte->bit4 =value;break;
		case 5:
			byte->bit5 =value;break;
		case 6:
			byte->bit6 =value;break;
		case 7:
			byte->bit7 =value;break;
		default:
			break;
	}
}

unsigned char get_bit_n(bit_t *byte, int n)
{
	
	switch(n)
	{
		case 0:
			return byte->bit0;
		case 1:
			return byte->bit1;
		case 2:
			return byte->bit2;
		case 3:
			return byte->bit3;
		case 4:
			return byte->bit4;
		case 5:
			return byte->bit5;
		case 6:
			return byte->bit6;
		case 7:
			return byte->bit7;
		default:
			break;
	}
	
}
eMBErrorCode
eMBRegCoilsCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNCoils, eMBRegisterMode eMode )
{

    eMBErrorCode    eStatus = MB_ENOERR;
    int             iRegIndex;

	int i = 0;

    if( ( usAddress >= usCoilsStart ) &&
        ( usAddress + usNCoils <= usCoilsStart + REG_COILS_NREGS ) )
    {

        iRegIndex = ( int )( usAddress - usCoilsStart );
	 //APP_TRACE("usAddress=%d, usCoilsStart=%d, iRegIndex=%d", usAddress, usCoilsStart, iRegIndex);
        switch ( eMode )
        {
            /* Pass current register values to the protocol stack. */
        case MB_REG_READ:
	    mdbs_get_data(MODBUS_MASTRT_READ_COILS);
	    APP_TRACE("[%s](%d)", __func__, __LINE__);
            while( usNCoils > 0 )
            {
                //*pucRegBuffer++ = ( UCHAR ) ( usCoilsBuf[iRegIndex] >> 8 );
                #if 0
                *pucRegBuffer++ = ( UCHAR ) ( usCoilsBuf[iRegIndex] & 0xFF );
                iRegIndex++;
                usNCoils--;
		  #endif
		 #if 1
		  unsigned char c = ( UCHAR ) ( usCoilsBuf[(iRegIndex-1)/8] & 0xFF );
		  
		  bit_t *b = (bit_t *)&c;
		  if((i%8)==0) {
		  	memset(&pucRegBuffer[i/8],0,1);
		  }
		  bit_t *bit=(bit_t *)&pucRegBuffer[i/8];

		  UCHAR bitn = get_bit_n(b,((iRegIndex-1)%8));
		  set_bit_n(bit, (i%8),get_bit_n(b,((iRegIndex-1)%8)));
		  UCHAR e = 0;
		  memcpy(&e,bit,1);
		  APP_TRACE("bit=%02x, bitn=%d", 0xff&e, bitn);
		  i++;
                iRegIndex++;
                usNCoils--;
		  #endif
		  
		  
            }
	     

            break;

            /* Update current register values with new values from the
             * protocol stack. */
        case MB_REG_WRITE:
            while( usNCoils > 0 )
            {
                //usCoilsBuf[iRegIndex] = *pucRegBuffer++ << 8;
                //usCoilsBuf[iRegIndex] |= *pucRegBuffer++;
                #if 0
                usCoilsBuf[iRegIndex] = *pucRegBuffer++;
		   APP_TRACE("%02x", 0xff&usCoilsBuf[iRegIndex]);
                iRegIndex++;
                usNCoils--;
		  #endif
		  #if 0
		  bit_t *bit=(bit_t *)&usCoilsBuf[iRegIndex/8];
		  set_bit_n(bit, iRegIndex%8,*pucRegBuffer++);
		  
                iRegIndex++;
		  #endif
		  usNCoils--;
                
            }
	     
        }
    }
    else
    {
    	
        eStatus = MB_ENOREG;
    }
    return eStatus;

}

eMBErrorCode
eMBRegDiscreteCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNDiscrete )
{
    //return MB_ENOREG;
    eMBErrorCode    eStatus = MB_ENOERR;
    int             iRegIndex;
    int i = 0;

    if( ( usAddress >= usDiscreteStart ) &&
        ( usAddress + usNDiscrete <= usDiscreteStart + REG_Discrete_NREGS ) )
    {
    	//printf("[%s]-(%d)\n", __func__, __LINE__);
        iRegIndex = ( int )( usAddress - usDiscreteStart );
	 eMBRegisterMode eMode =  MB_REG_READ;
        switch ( eMode )
        {
            /* Pass current register values to the protocol stack. */
        case MB_REG_READ:
	     mdbs_get_data(MODBUS_MASTRT_READ_DISCREATE);
            while( usNDiscrete > 0 )
            {
		 #if 1
		 
		  unsigned char c = usDiscreteBuf[(iRegIndex-1)/8];
		   APP_TRACE("iRegIndex=%d,c=%02x", iRegIndex, c);
		  bit_t *b = (bit_t *)&c;
		  if((i%8)==0) {
		  	memset(&pucRegBuffer[i/8],0,1);
		  }
		  bit_t *bit=(bit_t *)&pucRegBuffer[i/8];

		  UCHAR bitn = get_bit_n(b,((iRegIndex-1)%8));
		  set_bit_n(bit, (i%8),get_bit_n(b,((iRegIndex-1)%8)));
		  UCHAR e = 0;
		  memcpy(&e,bit,1);
		  APP_TRACE("bit=%02x, bitn=%d", 0xff&e, bitn);
		  i++;
                iRegIndex++;
                usNDiscrete--;
		  #endif
            }
            break;

        }
    }
    else
    {
    	//printf("[%s]-(%d)\n", __func__, __LINE__);
        eStatus = MB_ENOREG;
    }
    return eStatus;
}

//static unsigned char mdbs_datalist[40000]="";
void find_dataname_by_addr(int addr, unsigned char type, char *name)
{
	static char word[256];
	char *next;

	foreach(word, mdbs_datalist, next) {
		char *port = word;
		if (!strlen(port)) break;
		char dataaddr[32]="";
		char dataname[64]="";
		char func[32]="";

		strcpy(dataaddr,strsep(&port,","));
		strcpy(dataname,strsep(&port,","));
		strcpy(func,strsep(&port,","));
		//APP_TRACE("addr=%d, atoi(dataaddr)=%d,type=%d, atoi(colltype)=%d", addr, atoi(dataaddr), type, atoi(colltype));
		if(((0x10==atoi(func))||(0x06==atoi(func)))&&(addr==atoi(dataaddr))) {
			strcpy(name, dataname);
			return;
		}
	}
	
}

void find_dataname_by_addr1(int addr,char *name)
{
	static char word[256];
	char *next, *wordlist;

	foreach(word, mdbs_datalist, next) {
		char *port = word;
		if (!strlen(port)) break;
		char dataaddr[32]="";
		char dataname[64]="";
		char func[32]="";
		char value[32]="";

		strcpy(dataaddr,strsep(&port,","));
		strcpy(dataname,strsep(&port,","));
		strcpy(func,strsep(&port,","));
		//APP_TRACE("addr=%d, atoi(dataaddr)=%d,type=%d, atoi(colltype)=%d", addr, atoi(dataaddr), type, atoi(colltype));
		if((addr==atoi(dataaddr))) {
			strcpy(name, dataname);
			return;
		}
	}
	
}

int mdbs_init()
{
	static char word[256];
	char *next, *wordlist;

	char data_ctrl[64]="";
	
	sprintf(data_ctrl,"mdbs_data_ctrl");

	wordlist = nvram_safe_get(data_ctrl);
	strcpy(mdbs_datalist, wordlist);
	char funcode[32] = "";
	usCoilsBuf[0] = 0xaa;
	usCoilsBuf[1] = 0xbb;
	foreach(word, mdbs_datalist, next) {
		char *port = word;
		if (!port) break;
		char dataaddr[32]="";
		char dataname[64]="";
		char func[32]="";

		strcpy(dataaddr,strsep(&port,","));
		strcpy(dataname,strsep(&port,","));
		strcpy(func,strsep(&port,","));

		if(strcmp(func,funcode)) {
			int func_int = atoi(func);
			APP_TRACE("func:%d", func_int);
			if(func_int == MODBUS_MASTRT_READ_COILS) {
				usCoilsStart = atoi(dataaddr);
				APP_TRACE("usCoilsStart:%d", usCoilsStart);
			}
			if(func_int == MODBUS_MASTRT_READ_DISCREATE) {
				usDiscreteStart= atoi(dataaddr);
				APP_TRACE("usDiscreteStart:%d", usDiscreteStart);
			}
			if(func_int == MODBUS_MASTRT_READ_HOLDREQ) {
				usRegHoldingStart= atoi(dataaddr);
				APP_TRACE("usRegHoldingStart:%d", usRegHoldingStart);
			}
			if(func_int == MODBUS_MASTRT_READ_INPUTREQ) {
				usRegInputStart= atoi(dataaddr);
				APP_TRACE("usRegInputStart:%d", usRegInputStart);
			}
			strcpy(funcode, func);
		}
	}
}

int mdbs_get_data(UCHAR f)
{
	char word[256]="";
	char *next;
	unsigned char func,type, num=0;
	int coilidx = 0, discreteidx = 0, reghodidx =0, reginpidx = 0;

	unsigned char RegTmpBuf[1000]="";
	foreach(word, mdbs_datalist, next) {
		char *port = word;
		if (!port) break;
		char dataaddr[32]="";
		char dataname[64]="";
		char funcstr[32]="";

		strcpy(dataaddr,strsep(&port,","));
		strcpy(dataname,strsep(&port,","));
		strcpy(funcstr,strsep(&port,","));
		//strcpy(value,strsep(&port,","));
		//APP_TRACE("[%s](%d) dataname:%s", __func__, __LINE__,dataname);
		if(f == atoi(funcstr)) {
			APP_TRACE("[%s](%d) dataname:%s", __func__, __LINE__,dataname);
			if(f == MODBUS_MASTRT_READ_COILS) {
				num = get_dataname(dataname, dataaddr, RegTmpBuf+coilidx, &type, &func);
				coilidx+=num;
			}
			//APP_TRACE("[%s](%d)", __func__, __LINE__);
			if(f == MODBUS_MASTRT_READ_DISCREATE) {
				num = get_dataname(dataname, dataaddr, RegTmpBuf+discreteidx, &type, &func);
				discreteidx+=num;
				/*int i;
				for (i=0;i<num;i++) {
					APP_TRACE("%02x", 0xff&(*p++));
				}*/
			}
			if(f == MODBUS_MASTRT_READ_HOLDREQ) {
				num = get_dataname(dataname, dataaddr, RegTmpBuf+reghodidx, &type, &func);
				reghodidx+=num;

			}
			if(f == MODBUS_MASTRT_READ_INPUTREQ) {
				num = get_dataname(dataname, dataaddr, RegTmpBuf+reginpidx, &type, &func);
				reginpidx+=num;
			}
		}
		

		

	}

	if(f == MODBUS_MASTRT_READ_COILS) memcpy(usCoilsBuf, RegTmpBuf, coilidx);
	if(f == MODBUS_MASTRT_READ_DISCREATE) memcpy(usDiscreteBuf, RegTmpBuf, discreteidx);
	if(f == MODBUS_MASTRT_READ_HOLDREQ) memcpy(usRegHoldingBuf, RegTmpBuf, reghodidx);
	if(f == MODBUS_MASTRT_READ_INPUTREQ) memcpy(usRegInputBuf, RegTmpBuf, reginpidx);

	
	
}