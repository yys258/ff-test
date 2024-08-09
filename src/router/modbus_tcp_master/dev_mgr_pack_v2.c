#include <stdio.h>
#include <time.h>
#include <string.h>
#include <time.h>
#include <memory.h>
#include "dev_mgr_pack_v2.h"

char g_szSvrID[32]="00000000000000000000000000000000";//BCD
char szDevID[32]={0};

unsigned char CheckXor(unsigned char *strData,int len)  
{
	unsigned char checksum = 0;
	int i;
	for(i=0; i<len;i++)
	{ 
		checksum = checksum ^ strData[i];
	}

	return (unsigned char)checksum;
} 

//发送数据包封装
int send_data_pack(const _STU_PACKET_INFO stPktInfo, unsigned char *szSendData, unsigned short *nSendLen)
{
	unsigned short nTalSrcLen=0;
	unsigned char szTalSrc[BUF_SIZE-200]={0};

	unsigned char usDataCRC = 0;

	unsigned short nRelTalLen=0;

	unsigned char szMac[32]="", m[6]="";
	strcpy(szMac, nvram_safe_get("wan_hwaddr"));
	sscanf(szMac, "%x:%x:%x:%x:%x:%x",&m[0],&m[1],&m[2],&m[3],&m[4],&m[5]);

	memcpy(szTalSrc+nTalSrcLen, m, 6);									nTalSrcLen+=6;
	memcpy(szTalSrc+nTalSrcLen, stPktInfo.szPktSeq+1, 1);				nTalSrcLen+=1;
	memcpy(szTalSrc+nTalSrcLen, stPktInfo.szPktSeq, 1);					nTalSrcLen+=1;

	if(stPktInfo.nDataLen>0)
		memcpy(szTalSrc+nTalSrcLen, stPktInfo.pszData, stPktInfo.nDataLen);	nTalSrcLen+=stPktInfo.nDataLen;

	usDataCRC = CheckXor(szTalSrc, nTalSrcLen);
	szTalSrc[nTalSrcLen]=usDataCRC;  	nTalSrcLen+=1;

	szSendData[nRelTalLen]=PKT_HEAD;  	nRelTalLen+=1;
	szSendData[nRelTalLen]=PKT_HEAD1;	nRelTalLen+=1;

	szSendData[nRelTalLen]=stPktInfo.szCmd;	nRelTalLen+=1;
	unsigned short usDataAllLen=stPktInfo.nDataLen +1+1+6+9;
	usDataAllLen=((usDataAllLen&0x00ff)<<8)+((usDataAllLen&0xff00)>>8);
	memcpy(szSendData+nRelTalLen, &usDataAllLen, 2);					nRelTalLen+=2;
	szSendData[nRelTalLen]=0x01;  	nRelTalLen+=1;
	
	memcpy(szSendData+nRelTalLen, szTalSrc, nTalSrcLen); nRelTalLen+=nTalSrcLen;
	//APP_DUMP_BUFFER(nRelTalLen, szSendData);
	szSendData[nRelTalLen]=PKT_END;  	nRelTalLen+=1;
	szSendData[nRelTalLen]=PKT_END1;  	nRelTalLen+=1;
	*nSendLen=nRelTalLen;

	return 1;
}

//接收数据包解析
int recv_data_parse_v2(const unsigned char *szRecvData, const unsigned short nRecvLen
					, unsigned char *szParseData, unsigned short *nParseLen)
{//除起始字节与结束字节，在其它字段里出现为7D 01的2个字符转义7E，连续7D 02转义为7D
	unsigned short i=0;
	unsigned short j=0;
	unsigned char usCalcCRC=0;
	unsigned char usDataCRC=0;
	//char szRelData[BUF_SIZE]={0};

	unsigned short nPktRecLen=0;

	unsigned short usLenLen=0;

	//first character is 0x7E
	if((PKT_HEAD != szRecvData[0]) || (PKT_HEAD1 != szRecvData[1]))
	{
		printf("recv_data_parse err1: head is error\n");
		return -1;
	}

	//end character is 0x7E
	if((PKT_END != szRecvData[nRecvLen-2]) || (PKT_END1 != szRecvData[nRecvLen-1]))
	{
		printf("recv_data_parse err2: end is error\n");
		return -2;
	}

	//get all trans-len-len
	usLenLen=2;//head
	usLenLen+=2;//end

	//检验接收长度==包里面记录的总长度
	nPktRecLen = szRecvData[4]+(szRecvData[3]*256);
	if(nPktRecLen!=nRecvLen)
	{
		printf("recv_data_parse err3: recv len!=data_rec_len, %d, %d\n", nPktRecLen, nRecvLen);
		return -3;
	}

	unsigned char szTalSrc[1024]="";
	unsigned short nTalSrcLen = nRecvLen-6-3;
	
	memcpy(szTalSrc, szRecvData+6, nTalSrcLen);

	usCalcCRC = CheckXor(szTalSrc, nTalSrcLen);
	usDataCRC = szRecvData[nRecvLen-3];
	//printf("trace recv: calc_crc16=%X, data_crc16=%X\n", usCalcCRC, usDataCRC);
	if(usCalcCRC != usDataCRC)
	{
		printf("recv_data_parse err4: calc_crc16 %.04X!= data_crc16 %.04X\n", usCalcCRC, usDataCRC);
		return -4;
	}

	*nParseLen = nRecvLen-2-3;
	memcpy(szParseData, szRecvData+2, *nParseLen);
	memcpy(g_szSvrID, szParseData+3, 32);
	return 1;
}

#define  WRITE_BUF_SIZE		8192	//最大一次写入文件的缓存大小
int DebugHexCode( char *title, unsigned char *hexdata, int hexlen, char *file, long line )
{
	char temp[2048] = {0};
	int i;
	int changeline;
	int printa;
	int change;
	int k;
	
	int  nLen = 0; 
	char szWrite[WRITE_BUF_SIZE] = {0};
	
	for( i=strlen( file ); i>=0; i-- )
	{
		if( file[i] == '\\' )
		{
			break;
		}	
	}
	strcpy( temp, file+i+1 );

	nLen = 0;
	szWrite[nLen] = '\r';			nLen += 1;
	szWrite[nLen] = '\n';			nLen += 1;

	szWrite[nLen] = '[';			nLen += 1;
	for( i=0; i<strlen(temp); i++ )
	{
		szWrite[nLen] = temp[i];	nLen += 1;
	}
	szWrite[nLen] = ']';			nLen += 1;
	
	memset(temp, 0, 256);
	sprintf( temp, "%ld" , line );
	
	szWrite[nLen] = '(';			nLen += 1;
	for( i=0; i<strlen(temp); i++ )
	{
		szWrite[nLen] = temp[i];	nLen += 1;
	}
	szWrite[nLen] = ')';			nLen += 1;
	
//	TRACE( "%s", title );

	for( i=0; i<strlen(title); i++ )
	{
		szWrite[nLen] = title[i] ;	nLen += 1;
	}
	
	szWrite[nLen] = ':' ;			nLen += 1;
	szWrite[nLen] = '\r';			nLen += 1;
	szWrite[nLen] = '\n';			nLen += 1;

	change = 0;

	changeline = 0;

	for( i=0; i<hexlen; i++ )
	{
		if( change == 0 )
		{
			memset(temp, 0, 256);
			sprintf( temp, "%04X-%04X: ", changeline*16, (changeline+1)*16-1 );
			for(  k=0;k<strlen(temp); k++ )
			{
				szWrite[nLen] = temp[k];	nLen += 1;
			}
		}

		sprintf( temp, "%02x", hexdata[i] );
		
		szWrite[nLen] = temp[0] ;	nLen += 1;
		szWrite[nLen] = temp[1] ;	nLen += 1;
		szWrite[nLen] = ' ' ;		nLen += 1;
		
		if( change >= 15 )
		{
			szWrite[nLen] = ' ' ;   nLen += 1;
			szWrite[nLen] = ' ' ;   nLen += 1;
			for( printa = 1; printa <= 16; printa++)
			{
				if( isprint( hexdata[i-16+printa] ) )
				{
					szWrite[nLen] = hexdata[i-16+printa];	nLen += 1;
				}
				else
				{
					szWrite[nLen] = '.' ;		nLen += 1;
				}
			}
			
			change = 0;
			changeline++;
			szWrite[nLen] = '\r' ;		nLen += 1;
			szWrite[nLen] = '\n' ;		nLen += 1;

		}
		else
		{
			change++;
		}
	
	} 

	if( change != 0 )
	{
		for( printa =0; printa < ( 16 - change ); printa++ )
		{
			szWrite[nLen] = ' ' ;		nLen += 1;
			szWrite[nLen] = ' ' ;		nLen += 1;
			szWrite[nLen] = ' ' ;		nLen += 1;
		}
		szWrite[nLen] = ' ' ;			nLen += 1;
		szWrite[nLen] = ' ' ;			nLen += 1;

		for( printa = 0; printa < change; printa++)
		{
			if( isprint( hexdata[hexlen+printa-change] ) )
			{
				szWrite[nLen] = hexdata[hexlen+printa-change]; nLen += 1;
			}
			else
			{
				szWrite[nLen] = '.' ;		nLen += 1;
			}
		}

	}


	szWrite[nLen] = '\r' ;		nLen += 1;
	szWrite[nLen] = '\n' ;		nLen += 1;

	//------ 开始写入 文件 ----------------------------------------------
	/*char FileName[MAX_PATH] = {0};
	
	strcpy(FileName, ".\\Log");
	GetSystime(FileName+5, 5);//以Log 加日期为日志文件命名
	strcat(FileName, ".txt");
	
	FILE *fp = fopen(FileName, "a+");
	if (NULL == fp)
	{
		fclose(fp);
		return -1;
	}
	
	fwrite(szWrite, sizeof(char), nLen, fp);
	
	fclose(fp);*/

	if(!nvram_match("ser_app_en", "1"))
		printf(szWrite);

	return 0;

}

