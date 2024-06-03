#include "misc.h"
#include "cJSON.h"
#include <stdio.h>
#include <string.h>
#include <bcmnvram.h>
#include <netinet/in.h> 
#include <sys/types.h> 
#include <sys/socket.h> 
#include <utils.h>
#include <shutils.h>
#include <moduletype.h>
#include <errno.h> 
#include <regex.h>

#define FW_VERSION "V2.2.0"

struct list_head plc_list;
struct list_head plc_once_list;

static int get_version(char* manufacturer,char* model);
extern int check_reply_queue_flag;
extern lin_mq_t *check_reply_queue;

static float get_CPU_Utilizationrate()
{
	FILE		*fp;
	char		buf[128];
	char		cpu[5];
	long int	user, nice, sys, idle, iowait, irq, softirq;
	long int	all1, all2, idle1, idle2;
	float		usage;

	/*while(1) */
	{
		fp = fopen( "/proc/stat", "r" );
		if ( fp == NULL )
		{
			APP_TRACE( "fopen:/proc/stat fail!" );
		}
		fgets( buf, sizeof(buf), fp );
		sscanf( buf, "%s%d%d%d%d%d%d%d", cpu, &user, &nice, &sys, &idle, &iowait, &irq, &softirq );
		all1	= user + nice + sys + idle + iowait + irq + softirq;
		idle1	= idle;
		rewind( fp );
		/*第二次取数据*/
		sleep( 1 );
		memset( buf, 0, sizeof(buf) );
		cpu[0]	= '\0';
		user	= nice = sys = idle = iowait = irq = softirq = 0;
		fgets( buf, sizeof(buf), fp );

		sscanf( buf, "%s%d%d%d%d%d%d%d", cpu, &user, &nice, &sys, &idle, &iowait, &irq, &softirq );

		all2	= user + nice + sys + idle + iowait + irq + softirq;
		idle2	= idle;

		usage = (float) (all2 - all1 - (idle2 - idle1) ) / (all2 - all1) * 10000;

		/*
		 * APP_TRACE("[%s][%s][%d]all=%d\n",__FILE__,__FUNCTION__,__LINE__, all2-all1);
		 * APP_TRACE("[%s][%s][%d]ilde=%d\n",__FILE__,__FUNCTION__,__LINE__, all2-all1-(idle2-idle1));
		 */
		usage /= 100;
		APP_TRACE("[%s][%s][%d]cpu use = %.2f%%\n",__FILE__,__FUNCTION__,__LINE__, usage); 
		if ( usage > 100 )
		{
			usage = 100.00;
		}

		fclose( fp );
	}
	return(usage);
}


static int get_MEM_Utilizationrate()
{
	FILE	*fp;
	char	buf[128];
	char	mem[5];
	char	mem_free[32]	= "";
	char	*num		= NULL;
	int	ret		= 0;
	/*while(1) */
	{
		fp = fopen( "/proc/meminfo", "r" );
		if ( fp == NULL )
		{
			APP_TRACE( "fopen:/proc/meminfo fail!" );
		}
		while ( fgets( buf, sizeof(buf), fp ) )
		{
			num = strstr( buf, "MemFree" );
			if ( num != NULL )
			{
				memcpy( mem_free, buf + 18, 6 );
				ret = atoi( mem_free );
				break;
			}
		}
		/*free(num); */
		fclose( fp );
	}
	return(ret);
}


static int get_Flash_Utilizationrate()
{
	char res[128] = "";
#ifdef HAVE_IPQ4019_ENABLE_EXT_MTD
	get_cmd_rslt( "du -s /tmp/third_party/data/ | awk -F \" \" '{print $1}'", res, 128 );
#elif HAVE_JFFS2
	get_cmd_rslt( "du -s /jffs | awk -F \" \" '{print $1}'", res, 128 );
#else 
	get_cmd_rslt( "du -s /tmp | awk -F \" \" '{print $1}'", res, 128 );
#endif
#ifdef HAVE_JFFS2
	int ret = 1024 - atoi( res );
#else
	int ret = 54128 - atoi( res );
#endif
	if ( ret < 0 )
	{
		ret = 0;
	}
	return(ret);
}		
static int getIndexOfSigns( char ch )
{
	if ( ch >= '0' && ch <= '9' )
	{
		return(ch - '0');
	}
	if ( ch >= 'A' && ch <= 'F' )
	{
		return(ch - 'A' + 10);
	}
	if ( ch >= 'a' && ch <= 'f' )
	{
		return(ch - 'a' + 10);
	}
	return(-1);
}
static int hexToDec( char *source )
{
	int	sum	= 0;
	int	t	= 1;
	int	i, len;

	len = strlen( source );
	for ( i = len - 1; i >= 0; i-- )
	{
		sum	+= t * getIndexOfSigns( *(source + i) );
		t	*= 16;
	}

	return(sum);
}
static long long c2i( char ch )
{
	if ( isdigit( ch ) )
		return(ch - 48);

	if ( ch < 'A' || (ch > 'F' && ch < 'a') || ch > 'z' )
		return(-1);
	if ( isalpha( ch ) )
		return(isupper( ch ) ? ch - 55 : ch - 87);

	return(-1);
}
static long long hex2dec2( char *hex )
{
	int		len;
	long long	num = 0;
	long long	temp;
	int		bits;
	int		i;

	len = strlen( hex );

	for ( i = 0, temp = 0; i < len; i++, temp = 0 )
	{
		temp = c2i( *(hex + i) );
		bits	= (len - i - 1) * 4;
		temp	= temp << bits;

		num = num | temp;
	}

	return(num);
}
static void replace( char *oldstr, char *newstr, char *oldsubstr, char *newsubstr )
{
	int	i, j;
	int	nLen	= strlen( oldstr );
	int	nLenSub = strlen( oldsubstr );
	for ( i = 0, j = 0; i < nLen;)
	{
		if ( 0 == strncmp( oldstr + i, oldsubstr, nLenSub ) )
		{
			strcat( newstr + j, newsubstr );
			j	+= strlen( newsubstr );
			i	+= nLenSub;
		}
		else 
		{
			newstr[j++] = oldstr[i++];
		}
	}
}
static char *remove_char(char *str) 
{
    char* start = str;
    char* end;
 
    // 去掉开头的空白字符
    while(*start && isspace((unsigned char)*start)) {
        start++;
    }
 
    // 如果字符串全是空白字符
    if(!*start) {
        *str = '\0';
        return;
    }
 
    // 去掉结尾的空白字符
    end = start + strlen(start) - 1;
    while(end > start && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
 
    // 移除开头的空格后的字符串到原字符串
    strcpy(str, start);
}
#ifdef HAVE_IPQ4019
static int dbm = 255;
static int bkup_dbm = 255;
#else
static int dbm = 113;
static int bkup_dbm = 113;
#endif
static void signal_dbm_string(uint8_t *wp)
{
	char *ptmp;
	int i = 99;
	int dbm_tmp = 113;
	dbm = 113;
	if(strlen(nvram_safe_get("dbm")))
		i = atoi(nvram_safe_get("dbm"));
	if(i>=0 && i<=31)
		dbm=51+(31-i)*2;
	else if(i<99)
		dbm=51;
	else if(i==99)
		dbm=113;
	else if(i>=100 && i<=191)
	{
		dbm=116-i+100;
	}
	else 
		dbm=116;
	dbm_tmp = dbm;
	switch(atoi(nvram_safe_get("3gmodule")))
	{
		case MODULE_ZTE_MC8630:
		case MODULE_ZTE_MC8630C:
        	case MODULE_YUGE_CEM630:
		case MODULE_ZTE_MC8630L:
		case MODULE_HUAWEI_EM660:
	//	case MODULE_HUAWEI_MC509:
		case MODULE_ANYDATA_DTL818:
		{
			if(i>=0 && i<=31)
				dbm=125-i*50/31;
			else if(i<99)
				dbm=75;
			else if(i==99)
				dbm=125;
			dbm_tmp = dbm - 20;
		}
			break;
		case MODULE_CX630x:
			i = atoi(nvram_safe_get("dbm"));
			break;
		case MODULE_FIBOCOM_L810:
			if(i>=0 && i<=97)
				dbm = 141-i;
			else if(i == 255)
				dbm = 125;
			else
				dbm = 116;
			dbm_tmp = dbm;
			break;
		default:
			break;
	}
	sprintf(wp, "%d", dbm_tmp);
    return 0;
}
static void signal_dbm_string_5G_dbm(uint8_t *wp,int is_bkup)
{
	char *ptmp;
	int dbm_tmp = 255;
	int tmpval=0;
	int moduletype=0;

	char module_name_nv[20]={0};
	
	if(is_bkup)
	{
		dbm_tmp = atoi(nvram_default_get("bkup_5g_rsrp", "255"));
		moduletype = atoi(nvram_safe_get("bkup3gmodule"));
		strcpy(module_name_nv,"bkupmodulename");
	}
	else
	{
		dbm_tmp = atoi(nvram_default_get("5g_rsrp", "255"));
		moduletype = atoi(nvram_safe_get("3gmodule"));
		strcpy(module_name_nv,"modulename");
	}

	tmpval = dbm_tmp;
	
	char *pcol1,*pcol2,*pcol3,*pcol4,*pcol5;
	#define SIGNAL_BAR_GRAY      "F5F5F5"
	#define SIGNAL_BAR_GREEN     "00FF00"
	pcol1=pcol2=pcol3=pcol4=pcol5=SIGNAL_BAR_GRAY;
	
	if(nvram_match(module_name_nv,"FM150") || nvram_match(module_name_nv,"FM650") || (moduletype == MODULE_FIBOCOM_FG132))
	{
		if(dbm_tmp>0 && dbm_tmp<=126)
			dbm_tmp -= 157;
	}
	else if(moduletype == MODULE_HUAWEI_MH5000 || moduletype == MODULE_HUAWEI_MH5000_32)
	{
		if(dbm_tmp>0 && dbm_tmp<=97)
			dbm_tmp -= 141;
	}
	else if( moduletype == MODULE_SLM730 )
	{
		if(dbm_tmp>0 && dbm_tmp<=97)
			dbm_tmp -= 141;
	}
	else if(nvram_match(module_name_nv,"N510M"))
	{
		if(dbm_tmp<0)
			dbm_tmp = dbm_tmp/10;
	}

	sprintf(wp, "%d", dbm_tmp);

	return 0;
}

static void signal_dbm_string_lte(uint8_t *wp)
{
	char *ptmp;
	int tmpval=0;

	dbm = 255;
	
	int dbm_tmp = atoi(nvram_default_get("lte_rsrp", "255"));
	int moduletype = atoi(nvram_safe_get("3gmodule"));
	
	tmpval = dbm_tmp;

	if(moduletype == MODULE_HUAWEI_MH5000 || moduletype == MODULE_HUAWEI_MH5000_32)
	{
		if(dbm_tmp==255)
		{
			dbm_tmp = atoi(nvram_default_get("wcdma_rssi", "255"));
			
			if(dbm_tmp>0 && dbm_tmp<=96)
			{
				dbm_tmp -= 121;
				dbm = dbm_tmp;
			}
		}
		
		if(dbm_tmp>0 && dbm_tmp<=97)
		{
			dbm_tmp -= 141;
			dbm = dbm_tmp;
		}
	}
	else if(nvram_match("modulename","FM150") || nvram_match("modulename","FM650") )
	{
		if(dbm_tmp>0 && dbm_tmp<=126)
		{
			dbm_tmp -= 141;
			dbm = dbm_tmp;
		}
	}
	#ifdef HAVE_IPQ4019
	else if(moduletype == MODULE_FIBOCOM_FG132)
	{
		if(dbm_tmp>0 && dbm_tmp<255)
		{
			dbm_tmp -= 141;
			dbm = dbm_tmp;
		}
	}
	else if(nvram_match("modulename","N510M"))
	{
		if(dbm_tmp<0)
		{
			dbm_tmp = dbm_tmp/10;
			dbm = dbm_tmp;
		}
	}
	#endif
	else
	{
		dbm = dbm_tmp;
	}
	sprintf(wp, "%d", dbm);

	return 0;
}
static void bkup_signal_dbm_string(uint8_t *wp)
{
	char *ptmp;
	int i = 99;
	int bkup_dbm_tmp = 113;
	bkup_dbm = 113;
	if(strlen(nvram_safe_get("bkup_dbm")))
		i = atoi(nvram_safe_get("bkup_dbm"));
	if(i>=0 && i<=31)
		bkup_dbm=51+(31-i)*2;
	else if(i<99)
		bkup_dbm=51;
	else if(i==99)
		bkup_dbm=113;
	else if(i>=100 && i<=191)
	{
		bkup_dbm=116-i+100;
	}
	else 
		bkup_dbm=116;
	bkup_dbm_tmp = bkup_dbm;
	switch(atoi(nvram_safe_get("bkup3gmodule")))
	{
		case MODULE_ZTE_MC8630:
		case MODULE_ZTE_MC8630C:
        	case MODULE_YUGE_CEM630:
		case MODULE_ZTE_MC8630L:
		case MODULE_HUAWEI_EM660:
	//	case MODULE_HUAWEI_MC509:
		case MODULE_ANYDATA_DTL818:
		{
			if(i>=0 && i<=31)
				bkup_dbm=125-i*50/31;
			else if(i<99)
				bkup_dbm=75;
			else if(i==99)
				bkup_dbm=125;
			bkup_dbm_tmp = bkup_dbm - 20;
		}
			break;
		default:
			break;
	}
	sprintf(wp, "%d", bkup_dbm_tmp);
	return 0;
}
static void bkup_signal_dbm_string_lte(uint8_t *wp)
{
	char *ptmp;
	int tmpval=0;

	bkup_dbm = 255;
	
	int dbm_tmp = atoi(nvram_default_get("bkup_lte_rsrp", "255"));
	int moduletype = atoi(nvram_safe_get("bkup3gmodule"));
	
	tmpval = dbm_tmp;

	if(moduletype == MODULE_HUAWEI_MH5000 || moduletype == MODULE_HUAWEI_MH5000_32)
	{
		if(dbm_tmp==255)
		{
			dbm_tmp = atoi(nvram_default_get("bkup_wcdma_rssi", "255"));
			
			if(dbm_tmp>0 && dbm_tmp<=96)
			{
				dbm_tmp -= 121;
				bkup_dbm = dbm_tmp;
			}
		}
		
		if(dbm_tmp>0 && dbm_tmp<=97)
		{
			dbm_tmp -= 141;
			bkup_dbm = dbm_tmp;
		}
	}
	else if(nvram_match("bkupmodulename","FM150") || nvram_match("bkupmodulename","FM650") )
	{
		if(dbm_tmp>0 && dbm_tmp<=126)
		{
			dbm_tmp -= 141;
			bkup_dbm = dbm_tmp;
		}
	}
	else
	{
		bkup_dbm = dbm_tmp;
	}
	sprintf(wp, "%d", bkup_dbm);

	return 0;
}
void Rssi_Rsrp_dbm2Buf(int i, char *buf)
{
	int dbm;
	if(nvram_match("920_NC5", "920_NC5"))
		dbm = -113+i*2;
	else
		 dbm = -120-1+i;

	if((dbm>=-75) && (dbm<=-51)){
		sprintf(buf, "%d dBm - Excellent", dbm);
	}else if((dbm>=-90) && (dbm<=-76)){
		sprintf(buf, "%d dBm - Good", dbm);
	}else if((dbm>=-100) && (dbm<=-91)){
		sprintf(buf, "%d dBm - Mid Cell", dbm);
	//}else if((dbm>=-120) && (dbm<=-101)){
	}else if(dbm<=-101){
		sprintf(buf, "%d dBm - Cell Edge", dbm);
	}
}

void Sinr_dbm2Buf(int i, char *buf)
{
	float dbm;
	dbm = ((i-101)*2)/10.0;

	if(dbm>25){
		sprintf(buf, "%0.1f dB - Great signal", dbm);
	}else if((dbm>=18) && (dbm<=25)){
		sprintf(buf, "%0.1f dB - Very good", dbm);
	}else if((dbm>=11) && (dbm<=18)){
		sprintf(buf, "%0.1f dB - Medium", dbm);
	}else if((dbm>=5) && (dbm<=10)){
		sprintf(buf, "%0.1f dB - Low", dbm);
	}else{
		sprintf(buf, "%0.1f dB - Very poor", dbm);
	}
}

void Rsrq_dbm2Buf(int i, char *buf)
{
	float dbm;
	dbm = -20+i/2.0;

	if(dbm>=-10){
		sprintf(buf, "%0.1f dB - Excellent", dbm);
	}else if((dbm>=-15) && (dbm<-10)){
		sprintf(buf, "%0.1f dB - Good", dbm);
	}else if((dbm>=-20) && (dbm<-15)){
		sprintf(buf, "%0.1f dB - Mid Cell", dbm);
	}else if(dbm<-20){
		sprintf(buf, "%0.1f dB - Cell Edge", dbm);
	}
}

void Ecio_dbm2Buf(int i, char *buf)
{
	float dbm;
	dbm = -32.5+i/2.0;
	
	if((dbm>=-1.5) && (dbm<=0)){
		sprintf(buf, "%0.1f dB - Excellent", dbm);
	}else if((dbm>=-5.9) && (dbm<-1.5)){
		sprintf(buf, "%0.1f dB - Good", dbm);
	}else if((dbm>=-9) && (dbm<-5.9)){
		sprintf(buf, "%0.1f dB - Marginal", dbm);
	}else if(dbm<-9){
		sprintf(buf, "%0.1f dB - Poor/Unacceptable", dbm);
	}
}

void nvram_status_get( uint8_t * param, uint8_t * out )
{
	char	*wan_ipaddr, *wan_netmask, *wan_gateway;
	char	*wan_proto	= nvram_safe_get( "wan_proto" );
	int	wan_link	= check_wan_link( 0 );
	int	trans		= 0;
	int	module_type	= atoi( nvram_safe_get( "3gmodule" ) );
	//APP_TRACE("[%s][%s][%d]=====param = %s===============module_type = %d\n",__FILE__,__FUNCTION__,__LINE__, param, module_type);
	if ( !strcmp( wan_proto, "pptp" ) )
	{
		wan_ipaddr =
			wan_link ? nvram_safe_get( "pptp_get_ip" ) :
			nvram_safe_get( "wan_ipaddr" );
		wan_netmask =
			wan_link ? nvram_safe_get( "wan_netmask" ) :
			nvram_safe_get( "wan_netmask" );
		wan_gateway =
			wan_link ? nvram_safe_get( "wan_gateway" ) :
			nvram_safe_get( "pptp_server_ip" );
	}
	else if ( !strcmp( wan_proto, "pppoe" )
#ifdef HAVE_PPPOATM
		    || !strcmp( wan_proto, "pppoa" )
#endif
#ifdef HAVE_3G
		    || !strcmp( wan_proto, "3g" )
#ifdef HAVE_DUALSIM
		    || !strcmp( wan_proto, "3glink" )
#endif
#endif
		    )
	{
		wan_ipaddr =
			wan_link ? nvram_safe_get( "wan_ipaddr" ) : "0.0.0.0";
		wan_netmask =
			wan_link ? nvram_safe_get( "wan_netmask" ) : "0.0.0.0";
		wan_gateway =
			wan_link ? nvram_safe_get( "wan_gateway" ) : "0.0.0.0";
	}
#ifdef HAVE_L2TP
	else if ( !strcmp( wan_proto, "l2tp" ) )
	{
		wan_ipaddr =
			wan_link ? nvram_safe_get( "l2tp_get_ip" ) :
			nvram_safe_get( "wan_ipaddr" );
		wan_netmask =
			wan_link ? nvram_safe_get( "wan_netmask" ) :
			nvram_safe_get( "wan_netmask" );
		wan_gateway =
			wan_link ? nvram_safe_get( "wan_gateway" ) :
			nvram_safe_get( "wan_gateway" );
	}
#endif
	else 
	{
		wan_ipaddr	= nvram_safe_get( "wan_ipaddr" );
		wan_gateway	= nvram_safe_get( "wan_gateway" );
		wan_netmask	= nvram_safe_get( "wan_netmask" );
	}

	if ( !strcmp( param, "wan_ipaddr" ) )
	{
		if ( getWET() || !strcmp( wan_proto, "disabled" ) )
		{
			sprintf(out, "%s", "已禁用");
		} 
		else
			sprintf(out, "%s", wan_ipaddr);
	} 
	else if ( !strcmp( param, "wan_netmask" ) )
		sprintf(out, "%s", wan_netmask);
	else if ( !strcmp( param, "wan_gateway" ) )
		sprintf( out, "%s", wan_gateway );
#ifdef HAVE_SPYZ
	else if ( !strcmp( param, "wan_3g_pin" ) )
	{
		if ( nvram_match( "allow_pin", "1" ) )
			sprintf( out, "checked" );
		else
			sprintf( out, "checking..." );
	}
	else if ( !strcmp( param, "wan_3g_imsi" ) )
	{
		if ( nvram_match( "allow_imsi", "1" ) )
			sprintf( out, "checked" );
		else
			sprintf( out, "checking..." );
	}

#endif
#ifdef HAVE_SHANGHAI_HANPING
	else if ( !strcmp( param, "lan_status_str" ) )
	{
		status_lan_string( out );
	}
	else if ( !strcmp( param, "ping_status_str" ) )
	{
		status_ping_string( out );
	}
	else if ( !strcmp( param, "dev_apn" ) )
	{
		switch ( atoi( nvram_safe_get( "3gmodule" ) ) )
		{
		case MODULE_ZTE_MC8630:
		case MODULE_ZTE_MC8630C:
		case MODULE_ZTE_MC8630L:
		case MODULE_HUAWEI_EM660:
		case MODULE_ANYDATA_DTL818:
		{
			sprintf( out, "%s", nvram_safe_get( "ppp_username" ) );
		}
		break;
		default:
			sprintf( out, "%s", nvram_safe_get( "wan_apn" ) );
			break;
		}
	}
#endif
	else if ( (!strcmp( param, "wan_3g_signal" ) ) && (!strcmp( wan_proto, "3g" )
#ifdef HAVE_DUALSIM
							  || !strcmp( wan_proto, "3glink" )
#endif
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
							  || !strcmp( wan_proto, "dhcp" ) || !strcmp( wan_proto, "dhcp1" ) || !strcmp( wan_proto, "4gdhcp" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							  ) )
	{
		signal_dbm_string( out );
		/*websWrite(wp, "-40 DBm"); */
	}
	else if ( (!strcmp( param, "wan_3g_signal_str" ) ) && (!strcmp( wan_proto, "3g" )
#ifdef HAVE_DUALSIM
							       || !strcmp( wan_proto, "3glink" )
#endif
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
							       || !strcmp( wan_proto, "dhcp" ) || !strcmp( wan_proto, "dhcp1" ) || !strcmp( wan_proto, "4gdhcp" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							       ) )
	{
#ifdef HAVE_SINGAGPRE_POWER
		unsigned int dbm_cen = 0;
		switch ( atoi( nvram_safe_get( "3gmodule" ) ) )
		{
		case MODULE_ZTE_MC8630:
		case MODULE_ZTE_MC8630C:
		case MODULE_YUGE_CEM630:
		case MODULE_ZTE_MC8630L:
		case MODULE_HUAWEI_EM660:
		/*	case MODULE_HUAWEI_MC509: */
		case MODULE_ANYDATA_DTL818:
		{
			dbm_cen = 250 - 2 * dbm;
		}
		break;
		default:
			dbm_cen = 100 - 50 * (dbm - 51) / 31;
			break;
		}
		if ( dbm > 0 )
			sprintf( out, "-%d", dbm );
		else
			sprintf( out, "%d", dbm );

#elif HAVE_SZZJ
		sprintf( out, "-%d", dbm);
#else
		if ( atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_CX630x )
		{
			int idBm = atoi( nvram_safe_get( "dbm" ) );
			if ( idBm >= 200 && idBm <= 297 )
				sprintf( out, "%d", idBm - 341 );
			else
				sprintf( out, "N-NONE" );
		}else{
			if ( dbm > 0 )
			{
				if ( dbm == 255 )
					sprintf( out, "N-NONE" );
				else
					sprintf( out, "-%d", dbm );
			}else
				sprintf( out, "%d", dbm );
		}
#endif
	}
	else if ( (!strcmp( param, "wan_3g_net" ) ) && (!strcmp( wan_proto, "3g" )
#ifdef HAVE_DUALSIM
							|| !strcmp( wan_proto, "3glink" )
#endif
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
							|| !strcmp( wan_proto, "dhcp" ) || !strcmp( wan_proto, "dhcp1" ) || !strcmp( wan_proto, "4gdhcp" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							) )
	{
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
		if ( strlen( nvram_safe_get( "network" ) ) )
		{
#if defined(HAVE_MAXON) && defined(HAVE_MTK7621) || defined(HAVE_FF8020231103KA7K)
			char *pNetwork = nvram_safe_get( "network" );
			if ( strstr( pNetwork, "LTE" ) )
				sprintf( out, "4G %s", nvram_safe_get( "network" ) );
			else if ( strstr( pNetwork, "PA" ) || strstr( pNetwork, "UMTS" ) || strstr( pNetwork, "EDGE" ) )
				sprintf( out, "3G %s", nvram_safe_get( "network" ) );
			else if ( strstr( pNetwork, "GSM" ) || strstr( pNetwork, "GPRS" ) )
				sprintf( out, "2G %s", nvram_safe_get( "network" ) );
			else
#endif
			sprintf( out, "%s", nvram_safe_get( "network" ) );
		}
#else
		if ( strlen( nvram_safe_get( "network" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out, "%s", nvram_safe_get( "network" ) );
#endif
		else
			sprintf( out, "%s", "N-NONE" );
	}
#ifdef HAVE_SHANGHAI_HANPING
	else if ( (!strcmp( param, "dev_type" ) ) && (!strcmp( wan_proto, "3g" )
#ifdef HAVE_DUALSIM
						     || !strcmp( wan_proto, "3glink" )
#endif
						     ) )
	{
		if ( strlen( nvram_safe_get( "dev_type" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out, "%s", (char *) nvram_safe_get( "dev_type" ) );
		else
			sprintf( out, "%s", "UNKNOWN" );
	}
	else if ( (!strcmp( param, "sn" ) ) && (!strcmp( wan_proto, "3g" )
#ifdef HAVE_DUALSIM
						|| !strcmp( wan_proto, "3glink" )
#endif
						) )
	{
		if ( strlen( nvram_safe_get( "sn" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out, "%s", (char *) nvram_safe_get( "sn" ) );
		else
			sprintf( out, "%s", "UNKNOWN" );
	}
#endif
	else if ( (!strcmp( param, "imei" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
						 || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
						 ) )
	{
		if ( strlen( nvram_safe_get( "imei" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out, "%s", (char *) nvram_safe_get( "imei" ) );
		else
			sprintf( out, "%s", "UNKNOWN" );
	}
#if defined(HAVE_ELEKTRO) || defined(HAVE_OneCommerce) || defined(HAVE_FF625510001231B4)
	else if ( (!strcmp( param, "cellid" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
						   || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
						   ) )
	{
		if ( strlen( nvram_safe_get( "cellid" ) ) && module_type != MODULE_UNKNOWN )
		{
#ifdef HAVE_OneCommerce
			char szCellID[12] = { 0 };
			strcpy( szCellID, (char *) nvram_safe_get( "cellid" ) );
			if ( strlen( szCellID ) > 2 )
			{
				char szBuf1[4] = { 0 }, szBuf2[8] = { 0 }, szCellID1[4] = { 0 }, szCellID2[8] = { 0 };
				strncpy( szBuf1, szCellID + strlen( szCellID ) - 2, 2 );
				strncpy( szBuf2, szCellID, strlen( szCellID ) - 2 );
				hexToDec( szBuf1 );

				sprintf( out, "%07u-%03u", hexToDec( szBuf2 ), hexToDec( szBuf1 ) );
			}else
				sprintf( out, "%s", "" );
#else
			sprintf( out, "%s", (char *) nvram_safe_get( "cellid" ) );
#endif
		}else
			sprintf( out, "%s", "UNKNOWN" );
	}
	else if ( (!strcmp( param, "cellid1" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
						     || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
						     ) )
	{
		if ( strlen( nvram_safe_get( "cellid" ) ) && module_type != MODULE_UNKNOWN )
		{
			/*#ifndef HAVE_DUALSIM */
			sprintf( out, "%u", hexToDec( nvram_safe_get( "cellid" ) ) );
			/*
			 * #else
			 * websWrite(wp, T("%s"), nvram_safe_get("cellid"));
			 * #endif
			 */
		}else
			sprintf( out, "%s", "UNKNOWN" );
	}
	else if ( (!strcmp( param, "pci" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
						 || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
						 ) )
	{
		if ( strlen( nvram_safe_get( "pci" ) ) && module_type != MODULE_UNKNOWN )
		{
#ifdef HAVE_DUALSIM
			sprintf( out,  "%s" , nvram_safe_get( "pci" ) );
#else
			sprintf( out,  "%u" , hexToDec( nvram_safe_get( "pci" ) ) );
#endif
		}else
			sprintf( out,  "%s" , "UNKNOWN" );
	}
	else if ( (!strcmp( param, "earfcn" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
						    || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
						    ) )
	{
		if ( strlen( nvram_safe_get( "earfcn" ) ) && module_type != MODULE_UNKNOWN )
#ifdef HAVE_DUALSIM
			sprintf( out,  "%s" , nvram_safe_get( "earfcn" ) );
#else
			sprintf( out,  "%u" , hexToDec( nvram_safe_get( "earfcn" ) ) );
#endif
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}
	else if ( (!strcmp( param, "imsi" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
						  || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
						  ) )
	{
		if ( strlen( nvram_safe_get( "imsi" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , (char *) nvram_safe_get( "imsi" ) );
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}
#endif
	else if ( (!strcmp( param, "iccid" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
						  || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
						  ) )
	{
		if ( strlen( nvram_safe_get( "iccid" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , (char *) nvram_safe_get( "iccid" ) );
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}
#ifdef HAVE_DNN_FM150
	else if ( !strcmp( param, "wan_ipaddr2" ) && (!strcmp( wan_proto, "4gdhcp" ) || !strcmp( wan_proto, "4gdhcp1" ) ) )
	{
		if ( !strcmp( nvram_safe_get( "modulename" ), "RM500U" ) )
		{
			char usb1_ipaddr[32] = "";
			sprintf( usb1_ipaddr, "%s", nvram_safe_get( "usb1_ipaddr" ) );
			if ( strlen( usb1_ipaddr ) != NULL && atoi( nvram_safe_get( "dobkupwan" ) ) != 1 )
			{
				sprintf( out,  "%s" , usb1_ipaddr );
			}else
				sprintf( out,  "%s" , "0.0.0.0" );
		}else{
			if ( access( "/tmp/.wanuptime", R_OK ) == 0 )
			{
				sprintf( out,  "%s" , (char *) nvram_safe_get( "wan_ipaddr2" ) );
			}else{
				sprintf( out,  "%s" , "0.0.0.0" );
			}
		}
	}
	else if ( !strcmp( param, "wan_netmask2" ) && (!strcmp( wan_proto, "4gdhcp" ) || !strcmp( wan_proto, "4gdhcp1" ) ) )
	{
		if ( !strcmp( nvram_safe_get( "modulename" ), "RM500U" ) )
		{
			char usb1_netmask[32] = "";
			sprintf( usb1_netmask, "%s", nvram_safe_get( "usb1_netmask" ) );
			if ( strlen( usb1_netmask ) != NULL && atoi( nvram_safe_get( "dobkupwan" ) ) != 1 )
			{
				sprintf( out,  "%s" , usb1_netmask );
			}else
				sprintf( out,  "%s" , "0.0.0.0" );
		}else{
			if ( access( "/tmp/.wanuptime", R_OK ) == 0 )
			{
				sprintf( out,  "%s" , (char *) nvram_safe_get( "wan_netmask2" ) );
			}else{
				sprintf( out,  "%s" , "0.0.0.0" );
			}
		}
	}
	else if ( !strcmp( param, "wan_gateway2" ) && (!strcmp( wan_proto, "4gdhcp" ) || !strcmp( wan_proto, "4gdhcp1" ) ) )
	{
		if ( !strcmp( nvram_safe_get( "modulename" ), "RM500U" ) )
		{
			char usb1_gateway[32] = "";
			sprintf( usb1_gateway, "%s", nvram_safe_get( "usb1_gateway" ) );
			if ( strlen( usb1_gateway ) != NULL && atoi( nvram_safe_get( "dobkupwan" ) ) != 1 )
			{
				sprintf( out,  "%s" , usb1_gateway );
			}else
				sprintf( out,  "%s" , "0.0.0.0" );
		}else{
			if ( access( "/tmp/.wanuptime", R_OK ) == 0 )
			{
				sprintf( out,  "%s" , (char *) nvram_safe_get( "wan_gateway2" ) );
			}else{
				sprintf( out,  "%s" , "0.0.0.0" );
			}
		}
	}
#endif
#if defined(HAVE_3GADVANCED) || defined(HAVE_MEXICO_ONLINE_SERVICE) || defined(HAVE_OPER) || defined(HAVE_WICO) || defined(HAVE_JEAPtyLtd) || defined(HAVE_FF79200000039975_Indonesia) || \
	defined(HAVE_FF625330001182D4) || defined(HAVE_FF62535000286645) || defined(HAVE_FF62544000381E6D) || defined(HAVE_FF9320200420GJKR) || defined(HAVE_FF80200000065C6F) || \
	defined(HAVE_FF9020220309EMC7) || defined(HAVE_FF9020230308Y3QV) || defined(HAVE_IPQ4019_OVERSEAS) || defined(HAVE_FF8020231103KA7K) || \
	defined(HAVE_FF625510001231B4)
	else if ( (!strcmp( param, "wan_3g_Provider" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							    || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							    ) )
	{
		if ( strlen( nvram_safe_get( "networkprovider" ) ) && module_type != MODULE_UNKNOWN )
#if defined(HAVE_JEAPtyLtd) || defined(HAVE_FF625330001182D4) || defined(HAVE_FF62535000286645) || defined(HAVE_FF9320200420GJKR)
			sprintf( out,  "%s" , nvram_safe_get( "networkprovider" ) );
#else
			get_provider_info( out, (char *) nvram_safe_get( "networkprovider" ) );
#endif
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}else if ( (!strcmp( param, "wan_lte_scell" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							   || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							   ) )
	{
		if ( strlen( nvram_safe_get( "maxon_ltescell" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "maxon_ltescell" ) );
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}else if ( (!strcmp( param, "wan_ltebw" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
						       || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
						       ) )
	{
		if ( strlen( nvram_safe_get( "maxon_ltebw" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "maxon_ltebw" ) );
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}else if ( (!strcmp( param, "wan_lteSband" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							  || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							  ) )
	{
		if ( strlen( nvram_safe_get( "maxon_lteSband" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "maxon_lteSband" ) );
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}else if ( (!strcmp( param, "wan_lte_ca" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							|| !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							) )
	{
		if ( strlen( nvram_safe_get( "maxon_lteca" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "maxon_lteca" ) );
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}else if ( (!strcmp( param, "wan_lte_band" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							  || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							  ) )
	{
		if ( strlen( nvram_safe_get( "band" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "band" ) );
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}else if ( (!strcmp( param, "wan_3g_band" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							 || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							 ) )
	{
		if ( strlen( nvram_safe_get( "bandstr" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "bandstr" ) );
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}
#elif defined(HAVE_WICO)
	else if ( !strcmp( param, "networkprovider" ) )
	{
		if ( strlen( nvram_safe_get( "networkprovider" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "networkprovider" ) );
		else
			sprintf( out,  "%s" , "" );
	}
#elif defined(HAVE_ELEKTRO) || defined(HAVE_FF6254400031867D) || defined(HAVE_FF625330001098BF)
	else if ( (!strcmp( param, "wan_3g_Provider" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							    || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							    ) )
	{
		if ( strlen( nvram_safe_get( "networkprovider" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , (char *) nvram_safe_get( "networkprovider" ) );
		else
			sprintf( out,  "%s" , "UNKNOWN" );
	}
#endif
#ifdef HAVE_FF8020231103KA7K
	else if ( (!strcmp( param, "wan_conStatus" ) ) )
	{
		FILE *fp;

		fp = fopen( "/tmp/.wanuptime", "r" );
		if ( !fp )
		{
			sprintf( out,  "%s" , "Disconnected" );
		}else{
			sprintf( out,  "%s" , "Connected" );
			fclose( fp );
		}
	}else if ( (!strcmp( param, "cur_sim_card" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							  || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							  ) )
	{
		if ( nvram_match( "dobkupwan", "1" ) )
		{
			sprintf( out,  "%s" , "SIM2" );
		}else if ( nvram_match( "dobkupwan", "0" ) )
		{
			sprintf( out,  "%s" , "SIM1" );
		}else
			sprintf( out,  "%s" , "UNKNOWN" );
	}
#endif
#if defined(HAVE_FF625330001098BF)
	else if ( (!strcmp( param, "dbm1" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" ) ) )
	{
		sprintf( out,  "%s" , nvram_safe_get( "dbm1" ) );
	}else if ( (!strcmp( param, "dbm2" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" ) ) )
	{
		sprintf( out,  "%s" , nvram_safe_get( "dbm2" ) );
	}else if ( (!strcmp( param, "dbm3" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" ) ) )
	{
		sprintf( out,  "%s" , nvram_safe_get( "dbm3" ) );
	}
#endif
#if defined(HAVE_JEAPtyLtd) || defined(HAVE_FF62535000286645) || defined(HAVE_FF79100000097691) || defined(HAVE_FF02202109286) || defined(HAVE_FF9020230308Y3QV) || defined(HAVE_IPQ4019_OVERSEAS) || \
	defined(HAVE_FF8020231103KA7K)
	else if ( (!strcmp( param, "wan_simStatus" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							  || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							  ) )
	{
#if defined(HAVE_FF8020231103KA7K)
		sprintf( out,  "%s" , nvram_match( "sim_card", "simok" )?"active":"inactive" );
#else
		sprintf( out,  "%s" , nvram_match( "sim_card", "simok" )?"Ok":"not inserted" );
#endif
	}else if ( (!strcmp( param, "wan_netStatus" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							   || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							   ) )
	{
		char szNetwork[64] = "", szStatName[64] = "";
		strcpy( szNetwork, nvram_safe_get( "network" ) );
		if ( strstr( szNetwork, "5G" ) || strstr( szNetwork, "NR" ) )
			strcpy( szStatName, "cregStat_5G" );
		else
			strcpy( szStatName, "cregStat" );
		if ( nvram_match( szStatName, "0" ) || nvram_match( szStatName, "2" ) )
		{
			sprintf( out,  "%s" , "not registered" );
		}else if ( nvram_match( szStatName, "1" ) )
		{
			sprintf( out,  "%s" , "registered, home network" );
		}else if ( nvram_match( szStatName, "3" ) )
		{
			sprintf( out,  "%s" , "registration denied" );
		}else if ( nvram_match( szStatName, "5" ) )
		{
			sprintf( out,  "%s" , "registered, roaming" );
#ifdef HAVE_FF02202109286
		}else if ( nvram_match( szStatName, "4" ) )
		{
			sprintf( out,  "%s" , "unknow" );
#endif
		}else{
			sprintf( out,  "%s" , "not registered" );
		}
	}else if ( (!strcmp( param, "Cellular_Status" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							     || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							     ) )
	{
		char szNetwork[64] = "", szStatName[64] = "";
		strcpy( szNetwork, nvram_safe_get( "network" ) );
		if ( strstr( szNetwork, "5G" ) || strstr( szNetwork, "NR" ) )
			strcpy( szStatName, "cregStat_5G" );
		else
			strcpy( szStatName, "cregStat" );

		if ( nvram_match( szStatName, "1" ) )
		{
			sprintf( out,  "%s" , "Up" );
		}else{
			sprintf( out,  "%s" , "Down" );
		}
	}else if ( (!strcmp( param, "wan_apn" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
						     || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
						     ) )
	{
		sprintf( out,  "%s" , nvram_safe_get( "wan_apn" ) );
	}else if ( (!strcmp( param, "wan_3gmodule" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							  || !strcmp( wan_proto, "3glink" ) || !strcmp( wan_proto, "4gdhcp1" )
#endif
							  ) )
	{
		sprintf( out,  "%s" , nvram_safe_get( "wan_model" ) );
	}
#endif
#if defined(HAVE_NORBULK) || defined(HAVE_NEXTSYS) || defined(HAVE_FEIXIN_L2TP_NEW) || defined(HAVE_FF79100000097691)
	else if ( (!strcmp( param, "wan_3g_imsi" ) ) && (!strcmp( wan_proto, "3g" ) || !strcmp( wan_proto, "4gdhcp" )
#ifdef HAVE_DUALSIM
							|| !strcmp( wan_proto, "3glink" )
#endif
							) )
	{
		if ( strlen( nvram_safe_get( "check_wan_imsi" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , (char *) nvram_safe_get( "check_wan_imsi" ) );
		if ( strlen( nvram_safe_get( "imsi" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , (char *) nvram_safe_get( "imsi" ) );
		else
			sprintf( out,  "%s" , "UNKNOWN,PLS WAIT... ..." );
	}
#endif
#ifdef HAVE_PORTIT
	if ( !strcmp( param, "dualstate" ) )
	{
		if ( nvram_match( "3gonly", "1" ) )
			sprintf( out,  "%s" , "3G Only" );
		else if ( nvram_match( "wanonly", "1" ) )
			sprintf( out,  "%s" , "WAN/ SAT Only" );
		else
			sprintf( out,  "%s" , "Automatic" );
	}
#endif
	/*||defined(HAVE_HUAWEI_AUTH) */
	else if ( !strcmp( param, "Pacific_arfcn" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_arfcn" ) ) && module_type != MODULE_UNKNOWN )
		{
			sprintf( out,  "%s" , nvram_safe_get( "Pacific_arfcn" ) );
		}else
			sprintf( out,  "%s" , "" );
	}
	else if ( !strcmp( param, "Pacific_MonscTAC" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_MonscTAC" ) ) && module_type != MODULE_UNKNOWN )
		{
			sprintf( out,  "%s" , nvram_safe_get( "Pacific_MonscTAC" ) );
		}else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacific_MonscPCI" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_MonscPCI" ) ) && module_type != MODULE_UNKNOWN )
		{
			sprintf( out,  "%s" , nvram_safe_get( "Pacific_MonscPCI" ) );
		}else
			sprintf( out,  "%s" , "" );
	}
	else if ( !strcmp( param, "Pacific_bs_num" ) )
	{
		char szCellID[32] = "";
		strcpy( szCellID, nvram_safe_get( "Pacific_cell_id" ) );
		char *pNetwork = nvram_safe_get( "network" );

		if ( (atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_HUAWEI_MH5000 || atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_HUAWEI_MH5000_32
		      || atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_LONGSUNG_LM9165 || atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_LONGSUNG_U8300)
		     && (pNetwork && strstr( pNetwork, "NR" ) != NULL || strstr( pNetwork, "5G" ) != NULL || strstr( pNetwork, "SA" ) != NULL) && (strlen( szCellID ) == 9) )
		{
			char szTempID[16] = "";
			strncpy( szTempID, szCellID, 6 );
			sprintf( out,  "%u" , hexToDec( szTempID ) );
		}else{
			sprintf( out,  "%s" , "" );
		}
	}
	else if ( !strcmp( param, "Pacific_cell_id" ) )
	{
		if ( nvram_safe_get( "Pacific_cell_id" ) && module_type != MODULE_UNKNOWN )
		{
			sprintf( out,  "%s" , nvram_safe_get( "Pacific_cell_id" ) );
		}else
			sprintf( out,  "%s" , "" );
	}
	else if ( !strcmp( param, "band" ) )
	{
#if defined(HAVE_QCA9531) || defined(HAVE_MTK7628)
		if ( atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_LIANXUN
		     || atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_HUAWEI_ME909 || atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_HUAWEI_MH5000
		     )
		{
			sprintf( out, "%s", nvram_safe_get( "Pacific_arfcn" ) );
		}else
#endif
		{
			if ( strlen( nvram_safe_get( "band" ) ) && module_type != MODULE_UNKNOWN )
				sprintf( out,  "%s" , nvram_safe_get( "band" ) );
			else
				sprintf( out,  "%s" , "" );
		}
	}
#if defined(HAVE_FF3720200421ESEJ) || (defined(HAVE_FF62532000562275_2) && defined(HAVE_QCA9531))
	else if ( !strcmp( param, "rsrq" ) && (module_type == MODULE_HUAWEI_ME909 || module_type == MODULE_HUAWEI_MH5000 ||
					      module_type == MODULE_HUAWEI_MH5000_32 || module_type == MODULE_SIMCOM_8200EA ||
					      module_type == MODULE_QUECT_RM500Q || module_type == MODULE_QUECT_RM500U ||
					      module_type == MODULE_NWY_720 || nvram_match( "modulename", "N510M" ) ||
					      module_type == MODULE_MG_SRM821 ||
					      module_type == MODULE_MG_SRM810 ||
					      module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90 ||
					      module_type == MODULE_TDTE_MT5710 ||
					      module_type == MODULE_FIBOCOM_FG132 ||
					      module_type == MODULE_LONGSUNG_LM9165 || module_type == MODULE_LONGSUNG_U8300)
		  && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_NWY_720 )
		{
			char *ptmpVal = nvram_safe_get( "rsrq" );

			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
		}else if ( module_type == MODULE_LONGSUNG_LM9165 )/*for 668 */
		{
			char *ptmpVal = nvram_safe_get( "rsrq" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , -19.5 + ( (float) atoi( ptmpVal ) - 1) * 0.5 );
		}else if ( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_SIMCOM_8200EA
			   || module_type == MODULE_HUAWEI_ME909 || module_type == MODULE_HUAWEI_MH5000
			   || module_type == MODULE_HUAWEI_MH5000_32 || module_type == MODULE_MG_SRM821
			   || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90
			   || module_type == MODULE_TDTE_MT5710 || module_type == MODULE_MG_SRM810 )
		{
			char *ptmpVal = nvram_safe_get( "rsrq" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%s" , ptmpVal );
		}else if ( nvram_match( "modulename", "N510M" ) )
		{
			char *ptmpVal = nvram_safe_get( "rsrq" );
			if ( strlen( ptmpVal ) > 0 )
			{
				if ( atoi( ptmpVal ) < 0 )
					sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
			}
		}else if ( module_type == MODULE_FIBOCOM_FG132 )
		{
			int rsrq = atoi( nvram_default_get( "rsrq", "255" ) );
			if ( rsrq >= 0 && rsrq <= 34 )
			{
				sprintf( out,  "%.1lf" , -20.0 + ( (float) rsrq / 2) );
			}
			/*
			 * else
			 * websWrite(wp,T("N-NONE"));
			 */
		}else {
			int iRsrq = atoi( nvram_default_get( "rsrq", "255" ) );
			if ( module_type == MODULE_QUECT_RM500U )
			{
				/*
				 * if((iRsrq>=-50) && (iRsrq<=128))
				 * websWrite(wp,T("%.1f dB"), ((float)iRsrq)*(0.5) - 43);
				 */
				if ( (iRsrq >= -43) && (iRsrq <= 20) )
					sprintf( out,  "%d" , iRsrq );
			}else if ( module_type == MODULE_HUAWEI_MH5000_32 )
			{
				if ( (iRsrq >= 0) && (iRsrq <= 34) )
					sprintf( out,  "%.1f" , -19.5 + ( (float) iRsrq - 1) * 0.5 );
			}else if ( (iRsrq >= 0) && (iRsrq <= 34) )
			{
				sprintf( out,  "%.1f" , -20 + ( (float) iRsrq) / 2 );
			}
		}
	}
	else if ( !strcmp( param, "rsrp" ) && (module_type == MODULE_HUAWEI_ME909 ||
					       module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32 ||
					       module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_QUECT_RM500Q ||
					       module_type == MODULE_QUECT_RM500U || module_type == MODULE_NWY_720 ||
					       nvram_match( "modulename", "N510M" ) || module_type == MODULE_LONGSUNG_LM9165 ||
					       module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( module_type == MODULE_NWY_720 )
		{
			char *ptmpVal = nvram_safe_get( "rsrp" );

			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
		}else if ( module_type == MODULE_LONGSUNG_LM9165 )/*for 668 */
		{
			char *ptmpVal = nvram_safe_get( "rsrp" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%d" , atoi( ptmpVal ) - 141 );
		}else if ( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			   || module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000
			   || module_type == MODULE_QUECT_RM500U || module_type == MODULE_HUAWEI_MH5000_32 )
		{
			char *ptmpVal = nvram_safe_get( "rsrp" );

			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%s" , ptmpVal );
		}else if ( nvram_match( "modulename", "N510M" ) )
		{
			char *ptmpVal = nvram_safe_get( "rsrp" );
			if ( strlen( ptmpVal ) > 0 )
			{
				if ( atoi( ptmpVal ) < 0 )
					sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
			}
		}else {
			int iRsrp = atoi( nvram_default_get( "rsrp", "255" ) );

			if ( (iRsrp >= 0) && (iRsrp <= 126) )
			{
				sprintf( out,  "%d" , -141 + iRsrp );
			}
		}
	}
	else if ( !strcmp( param, "rssi" ) && (module_type == MODULE_HUAWEI_ME909 ||
					       module_type == MODULE_HUAWEI_MH5000 ||
					       module_type == MODULE_HUAWEI_MH5000_32 ||
					       module_type == MODULE_SIMCOM_8200EA ||
					       module_type == MODULE_QUECT_RM500Q ||
					       module_type == MODULE_QUECT_RM500U ||
					       module_type == MODULE_LONGSUNG_LM9165 ||
					       module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( module_type == MODULE_QUECT_RM500Q
		     || module_type == MODULE_QUECT_RM500U
		     || module_type == MODULE_SIMCOM_8200EA )
		{
			char *ptmpVal = nvram_safe_get( "rssi" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%s", ptmpVal );
		}else if ( module_type == MODULE_LONGSUNG_LM9165 )/*for 668 */
		{
			char *ptmpVal = nvram_safe_get( "rssi" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%d" , atoi( ptmpVal ) - 141 );
		}else {
			int iRssi = atoi( nvram_default_get( "rssi", "255" ) );

			if ( nvram_match( "modulename", "FM150" ) || nvram_match( "modulename", "FM650" ) )
			{
				if ( (iRssi >= 0) && (iRssi <= 126) )
				{
					if ( strstr( nvram_safe_get( "network" ), "CDMA" ) || strstr( nvram_safe_get( "network" ), "cdma" ) )
						sprintf( out,  "%d" , -121 + iRssi );
					else
						sprintf( out,  "%d" , -141 + iRssi ); /*LTE */
					/* -157 NR */
				}
			}else if ( (iRssi >= 0) && (iRssi <= 96) )
			{
				sprintf( out, "%d" , -121 + iRssi );
			}
		}
	}
	else if ( !strcmp( param, "sinr" ) && (module_type == MODULE_HUAWEI_ME909 ||
					       module_type == MODULE_HUAWEI_MH5000 ||
					       module_type == MODULE_HUAWEI_MH5000_32 ||
					       module_type == MODULE_SIMCOM_8200EA ||
					       module_type == MODULE_QUECT_RM500Q ||
					       module_type == MODULE_QUECT_RM500U ||
					       module_type == MODULE_NWY_720 ||
					       nvram_match( "modulename", "N510M" ) ||
					       module_type == MODULE_LONGSUNG_LM9165 ||
					       module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( module_type == MODULE_NWY_720 )
		{
			char *ptmpVal = nvram_safe_get( "sinr" );

			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
		}else if ( module_type == MODULE_LONGSUNG_LM9165 )/*for 668,rssnr */
		{
			char *ptmpVal = nvram_safe_get( "sinr" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , (float) atoi( ptmpVal ) / 2 );
		}else if ( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_QUECT_RM500U )
		{
			char *ptmpVal = nvram_safe_get( "sinr" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%d" , atoi( ptmpVal ) * 2 - 20 );
		}else if ( module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_ME909
			   || module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32 )
		{
			char *ptmpVal = nvram_safe_get( "sinr" );

			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , (float) atof( ptmpVal ) );
		}else if ( nvram_match( "modulename", "N510M" ) )
		{
			char *ptmpVal = nvram_safe_get( "sinr" );
			if ( strlen( ptmpVal ) > 0 )
			{
				/*if(atoi(ptmpVal)<0) */
				sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
			}
		}else {
			int iSinr = atoi( nvram_default_get( "sinr", "255" ) );
			if ( (iSinr >= 0) && (iSinr <= 251) )
			{
				if ( module_type == MODULE_LONGSUNG_U8300 )
					sprintf( out,  "%.1f" , iSinr * 0.5 );
				else
					sprintf( out,  "%.1f" , -20 + (iSinr - 1) * 0.2 );
			}
		}
	}
#endif
#if defined(HAVE_Pacific_Online) || (defined(HAVE_BeiJingHuaTai) && !defined(HAVE_RK_PROJECT) ) || defined(HAVE_FF62511000823060) || defined(HAVE_FF9920200616IXVV) || defined(HAVE_FF02202109286) || defined(HAVE_FF625510001231B4)||(defined(HAVE_FF62532000562275_2) && defined(HAVE_QCA9531))
	else if ( !strcmp( param, "Pacific_gps_coordinates" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_gps_coordinates" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s", nvram_safe_get( "Pacific_gps_coordinates" ) );
		else
			sprintf( out,  "%s", "" );
	}else if ( !strcmp( param, "Pacific_rsrp" ) || !strcmp( param, "rsrp" ) )
	{
		if ( (strlen( nvram_safe_get( "rsrp" ) ) || strlen( nvram_safe_get( "Pacific_rsrp" ) ) ) && module_type != MODULE_UNKNOWN )
		{
			char szBuf[32] = { 0 };
#if defined(HAVE_FF62511000823060) || defined(HAVE_FF02202109286)
			strcpy( szBuf, nvram_safe_get( "rsrp" ) );
#else
			if ( atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_SIMCOM_7100 )
			{
				sprintf( szBuf, "%d", atoi( nvram_safe_get( "rsrp" ) ) / 10 );
			}
			else if(atoi(nvram_safe_get("3gmodule")) == MODULE_FIBOCOM_L610)
			{
				int i = atoi(nvram_safe_get("rsrp"))-141;
				sprintf(szBuf, "%d", i);
			}
			else
			{
				sprintf( szBuf, "%s", nvram_safe_get( "rsrp" ) );
			}
#endif
			sprintf( out,  "%s", szBuf );
		}else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacific_rsrq" ) || !strcmp( param, "rsrq" ) )
	{
		if ( (nvram_safe_get( "Pacific_rsrq" ) || nvram_safe_get( "rsrq" ) ) && module_type != MODULE_UNKNOWN )
		{
			char szBuf[32] = { 0 };
#if defined(HAVE_FF02202109286)
			strcpy( szBuf, nvram_safe_get( "Pacific_rsrq" ) );
#else
			if ( module_type == MODULE_SIMCOM_7100 )
			{
				sprintf( szBuf, "%s", nvram_safe_get( "rsrq" ) );
			}
			else if(module_type == MODULE_FIBOCOM_L610)
			{
				float i = atoi(nvram_safe_get("rsrq"))/2-20;
				sprintf(szBuf, "%.1f", i);
			}
			else
			{
				int i = atoi( nvram_safe_get( "Pacific_rsrq" ) );
				Rsrq_dbm2Buf( i, szBuf );
			}
#endif
			sprintf( out,  "%s" , szBuf );
		}
		else
			sprintf( out,  "%s" , "" );
	}
	else if ( !strcmp( param, "Pacific_sinr" ) || !strcmp( param, "sinr" ) )
	{
		if ( (nvram_safe_get( "Pacific_sinr" ) || nvram_safe_get( "sinr" ) ) && module_type != MODULE_UNKNOWN )
		{
			char szBuf[32] = { 0 };
#if defined(HAVE_FF62511000823060)
			strcpy( szBuf, nvram_safe_get( "Pacific_sinr" ) );
#elif defined(HAVE_FF02202109286)
			strcpy( szBuf, nvram_safe_get( "sinr" ) );
#else
			if ( module_type == MODULE_SIMCOM_7100 )
			{
				sprintf( szBuf, "%s", nvram_safe_get( "sinr" ) );
			}
			else if(module_type == MODULE_FIBOCOM_L610)
			{
				int i = atoi(nvram_safe_get("sinr"))/2;
				sprintf(szBuf, "%d", i);
			}
			else
			{
				int i = atoi( nvram_safe_get( "Pacific_sinr" ) );
				Sinr_dbm2Buf( i, szBuf );
			}
#endif
			sprintf( out,  "%s" , szBuf );
		}else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacific_ecio" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_ecio" ) ) && module_type != MODULE_UNKNOWN )
		{
			char	szBuf[32]	= { 0 };
			int	i		= atoi( nvram_safe_get( "Pacific_ecio" ) );
			Ecio_dbm2Buf( i, szBuf );
			sprintf( out,  "%s" , szBuf );

			/*websWrite(wp,T("%s"),nvram_safe_get("Pacific_sinr")); */
		}else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacific_tx_power" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_tx_power" ) ) && module_type != MODULE_UNKNOWN )
		{
			sprintf( out,  "%s" , nvram_safe_get( "Pacific_tx_power" ) );
		}else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacific_lac" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_lac" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "Pacific_lac" ) );
		else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacifif_MONSC" ) )
	{
		if ( strlen( nvram_safe_get( "Pacifif_MONSC" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "Pacifif_MONSC" ) );
		else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacifif_MONNC" ) )
	{
		if ( strlen( nvram_safe_get( "Pacifif_MONNC" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "Pacifif_MONNC" ) );
		else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacific_rssi" ) || !strcmp( param, "rssi" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_rssi" ) ) && module_type != MODULE_UNKNOWN )
		{
			char szBuf[32] = { 0 };
#if defined(HAVE_FF62511000823060) || defined(HAVE_FF02202109286)
			strcpy( szBuf, nvram_safe_get( "Pacific_rssi" ) );
#elif (defined(HAVE_FF62532000562275_2) && defined(HAVE_QCA9531))
			int iRssi = atoi(nvram_default_get("rssi", "255"));
			APP_TRACE("[%s][%s][%d]iRssi = %d\n",__FILE__,__FUNCTION__,__LINE__, iRssi);
			if(module_type == MODULE_FIBOCOM_L610)
			{
				sprintf(szBuf, "%d", iRssi - 111);
			}
			else if(module_type == MODULE_NWY_720)//Rsrp is equivalent to rssi
			{
				char *ptmpVal = nvram_safe_get("rsrp");

				if(strlen(ptmpVal) > 0)
					sprintf(szBuf, "%.1f", (float)(atof(ptmpVal)/10));
			}
			else if((iRssi>=0) && (iRssi<=96))
			{
				sprintf(szBuf, "%d", iRssi-121);
			}
#else
			int i = atoi( nvram_safe_get( "Pacific_rssi" ) );
			Rssi_Rsrp_dbm2Buf( i, szBuf );
#endif
			sprintf( out, "%s" , szBuf );

			/*websWrite(wp,T("%s"),nvram_safe_get("Pacific_rssi")); */
		}else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacific_tac" ) )
	{
		if ( strlen( nvram_safe_get( "imei" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "imei" ) );
		else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacific_mnc" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_mnc" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "Pacific_mnc" ) );
		else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacific_mcc" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_mcc" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "Pacific_mcc" ) );
		else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "iccid" ) )
	{
		if ( strlen( nvram_safe_get( "iccid" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "iccid" ) );
		else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "operator_name" ) )
	{
		if ( strlen( nvram_safe_get( "networkprovider" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "networkprovider" ) );
		else
			sprintf( out,  "%s" , "" );
	}else if ( !strcmp( param, "Pacific_CGMM" ) )
	{
		if ( strlen( nvram_safe_get( "Pacific_CGMM" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "Pacific_CGMM" ) );
		else
			sprintf( out,  "%s", "" );
	}else if ( !strcmp( param, "Pacific_imsi" ) )
	{
		if ( strlen( nvram_safe_get( "imsi" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "imsi" ) );
		else
			sprintf( out,  "%s" , "" );
	}
#endif
#if defined(HAVE_IPQ4019) || defined(HAVE_NORMAL_5G) || defined(HAVE_QCA9531)
	else if ( !strcmp( param, "wan_5g_signal" ) && (!strcmp( wan_proto, "4gdhcp" ) || !strcmp( wan_proto, "4gdhcp1" )
						       ) )
	{
		signal_dbm_string_5G_dbm( out, 0 );
	}
	else if ( !strcmp( param, "wan_3g_5grsrp" ) && (module_type == MODULE_HUAWEI_ME909 ||
							module_type == MODULE_HUAWEI_MH5000 ||
							module_type == MODULE_ZTE_ZM9000 ||
							module_type == MODULE_LONGSUNG_U8300 ||
							module_type == MODULE_F03X ||
							module_type == MODULE_HUAWEI_MH5000_32 ||
							nvram_match( "modulename", "N510M" ) ||
							module_type == MODULE_MG_SRM821 ||
							module_type == MODULE_MG_SRM810 ||
							module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90 ||
							module_type == MODULE_TDTE_MT5710 ||
							module_type == MODULE_SIMCOM_8200EA ||
							module_type == MODULE_FIBOCOM_FG132 ||
							module_type == MODULE_QUECT_RM500Q ||
							module_type == MODULE_QUECT_RM500U ||
							module_type == MODULE_FORGE_SLM630)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" )
		       ) )
	{
		char *pNetwork = nvram_safe_get( "network" );

		if ( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_F03X
		     || module_type == MODULE_ZTE_ZM9000 || nvram_match( "modulename", "N510M" )
		     || module_type == MODULE_QUECT_RM500U || module_type == MODULE_HUAWEI_MH5000
		     || module_type == MODULE_HUAWEI_MH5000_32 || module_type == MODULE_HUAWEI_ME909
		     || module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_MG_SRM821
		     || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_MG_SRM810
		     || module_type == MODULE_TDTE_MT5710 || module_type == MODULE_LIERDA_NR90 )
		{
			int i = atoi( nvram_default_get( "5g_rsrp", "-145" ) );

			if ( nvram_match( "modulename", "N510M" ) )
				i = i / 10;
			if ( i > -44 || i < -140 )
				sprintf( out,  "N-NONE"  );
			else
				sprintf( out,  "%d" , i );
		}else if ( module_type == MODULE_FIBOCOM_FG132 )
		{
			int i = atoi( nvram_default_get( "5g_rsrp", "255" ) );
			if ( i > 126 || i < 0 )
				sprintf( out,  "N-NONE" );
			else
				sprintf( out,  "%d" , i - 157 );
		}else {
			unsigned int i = atoi( nvram_default_get( "5g_rsrp", "255" ) );

			if ( (i > 0) && (i < 255) )
			{
				if ( nvram_match( "modulename", "FM150" ) || nvram_match( "modulename", "FM650" ) )
					sprintf( out,  "%d" , -157 + i );
				else
					sprintf( out,  "%d" , -141 + i );
			}else
				sprintf( out,  "N-NONE"  );
		}
	}
#if defined(HAVE_HUAWEI_AUTH) || defined(HAVE_FF62511000804CB2)
	else if ( !strcmp( param, "imei" ) )
	{
		if ( (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "imei" ) );
	}else if ( !strcmp( param, "imsi" ) )
	{
		if ( (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) && module_type != MODULE_UNKNOWN )
			sprintf( out,  "%s" , nvram_safe_get( "imsi" ) );
	}else if ( !strcmp( param, "rsrq" ) && (module_type == MODULE_HUAWEI_ME909 || module_type == MODULE_HUAWEI_MH5000 ||
					       module_type == MODULE_HUAWEI_MH5000_32 || module_type == MODULE_SIMCOM_8200EA ||
					       module_type == MODULE_QUECT_RM500Q || module_type == MODULE_QUECT_RM500U ||
					       module_type == MODULE_NWY_720 || nvram_match( "modulename", "N510M" ) ||
					       module_type == MODULE_MG_SRM821 ||
					       module_type == MODULE_MG_SRM810 ||
					       module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90 ||
					       module_type == MODULE_TDTE_MT5710 ||
					       module_type == MODULE_FIBOCOM_FG132 ||
					       module_type == MODULE_LONGSUNG_LM9165 || module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_NWY_720 )
		{
			char *ptmpVal = nvram_safe_get( "rsrq" );

			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
		}else if ( module_type == MODULE_LONGSUNG_LM9165 )/*for 668 */
		{
			char *ptmpVal = nvram_safe_get( "rsrq" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , -19.5 + ( (float) atoi( ptmpVal ) - 1) * 0.5 );
		}else if ( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_SIMCOM_8200EA
			   || module_type == MODULE_HUAWEI_ME909 || module_type == MODULE_HUAWEI_MH5000
			   || module_type == MODULE_HUAWEI_MH5000_32 || module_type == MODULE_MG_SRM821
			   || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90
			   || module_type == MODULE_TDTE_MT5710 || module_type == MODULE_MG_SRM810 )
		{
			char *ptmpVal = nvram_safe_get( "rsrq" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%s" , ptmpVal );
		}else if ( nvram_match( "modulename", "N510M" ) )
		{
			char *ptmpVal = nvram_safe_get( "rsrq" );
			if ( strlen( ptmpVal ) > 0 )
			{
				if ( atoi( ptmpVal ) < 0 )
					sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
			}
		}else if ( module_type == MODULE_FIBOCOM_FG132 )
		{
			int rsrq = atoi( nvram_default_get( "rsrq", "255" ) );
			if ( rsrq >= 0 && rsrq <= 34 )
			{
				sprintf( out,  "%.1lf" , -20.0 + ( (float) rsrq / 2) );
			}
			/*
			 * else
			 * websWrite(wp,T("N-NONE"));
			 */
		}else {
			int iRsrq = atoi( nvram_default_get( "rsrq", "255" ) );
			if ( module_type == MODULE_QUECT_RM500U )
			{
				/*
				 * if((iRsrq>=-50) && (iRsrq<=128))
				 * websWrite(wp,T("%.1f dB"), ((float)iRsrq)*(0.5) - 43);
				 */
				if ( (iRsrq >= -43) && (iRsrq <= 20) )
					sprintf( out,  "%d" , iRsrq );
			}else if ( module_type == MODULE_HUAWEI_MH5000_32 )
			{
				if ( (iRsrq >= 0) && (iRsrq <= 34) )
					sprintf( out,  "%.1f" , -19.5 + ( (float) iRsrq - 1) * 0.5 );
			}else if ( (iRsrq >= 0) && (iRsrq <= 34) )
			{
				sprintf( out,  "%.1f" , -20 + ( (float) iRsrq) / 2 );
			}
		}
	}
	else if ( !strcmp( param, "rsrp" ) && (module_type == MODULE_HUAWEI_ME909 ||
					       module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32 ||
					       module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_QUECT_RM500Q ||
					       module_type == MODULE_QUECT_RM500U || module_type == MODULE_NWY_720 ||
					       module_type == MODULE_MG_SRM821 ||
					       module_type == MODULE_MG_SRM810 ||
					       module_type == MODULE_LIERDA_NE16U ||
					       module_type == MODULE_LIERDA_NR90 ||
					       module_type == MODULE_TDTE_MT5710 ||
					       module_type == MODULE_FIBOCOM_FG132 ||
					       nvram_match( "modulename", "N510M" ) || module_type == MODULE_LONGSUNG_LM9165 ||
					       module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( module_type == MODULE_NWY_720 )
		{
			char *ptmpVal = nvram_safe_get( "rsrp" );

			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
		}else if ( module_type == MODULE_LONGSUNG_LM9165 )/*for 668 */
		{
			char *ptmpVal = nvram_safe_get( "rsrp" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%d" , atoi( ptmpVal ) - 141 );
		}else if ( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			   || module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000
			   || module_type == MODULE_QUECT_RM500U || module_type == MODULE_HUAWEI_MH5000_32
			   || module_type == MODULE_MG_SRM821 || module_type == MODULE_TDTE_MT5710
			   || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90 || module_type == MODULE_MG_SRM810 )
		{
			char *ptmpVal = nvram_safe_get( "rsrp" );

			if ( strlen( ptmpVal ) > 0 )
			{
				sprintf( out,  "%s" , ptmpVal );
			}
		}else if ( nvram_match( "modulename", "N510M" ) )
		{
			char *ptmpVal = nvram_safe_get( "rsrp" );
			if ( strlen( ptmpVal ) > 0 )
			{
				if ( atoi( ptmpVal ) < 0 )
					sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
			}
		}else if ( module_type == MODULE_FIBOCOM_FG132 )
		{
			int rsrp = atoi( nvram_default_get( "rsrp", "255" ) );
			if ( rsrp >= 0 && rsrp <= 97 )
				sprintf( out,  "%d" , -141 + rsrp );
			/*else websWrite(wp,T("N-NONE")); */
		}else  {
			int iRsrp = atoi( nvram_default_get( "rsrp", "255" ) );

			if ( (iRsrp >= 0) && (iRsrp <= 126) )
			{
				sprintf( out,  "%d" , -141 + iRsrp );
			}
		}
	}
	else if ( !strcmp( param, "rssi" ) && (module_type == MODULE_HUAWEI_ME909 ||
					       module_type == MODULE_HUAWEI_MH5000 ||
					       module_type == MODULE_HUAWEI_MH5000_32 ||
					       module_type == MODULE_SIMCOM_8200EA ||
					       module_type == MODULE_QUECT_RM500Q ||
					       module_type == MODULE_QUECT_RM500U ||
					       module_type == MODULE_MG_SRM821 ||
					       module_type == MODULE_MG_SRM810 ||
					       module_type == MODULE_LIERDA_NE16U ||
					       module_type == MODULE_LIERDA_NR90 ||
					       module_type == MODULE_TDTE_MT5710 ||
					       module_type == MODULE_LONGSUNG_LM9165 ||
					       module_type == MODULE_NWY_720 ||
					       module_type == MODULE_FIBOCOM_FG132 ||
					       module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( module_type == MODULE_QUECT_RM500Q
		     || module_type == MODULE_QUECT_RM500U
		     || module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_LIERDA_NR90
		     || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_MG_SRM810
		     || module_type == MODULE_MG_SRM821 || module_type == MODULE_TDTE_MT5710 )
		{
			char *ptmpVal = nvram_safe_get( "rssi" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%s" , ptmpVal );
		}else if ( module_type == MODULE_LONGSUNG_LM9165 )/*for 668 */
		{
			char *ptmpVal = nvram_safe_get( "rssi" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%d" , atoi( ptmpVal ) - 141 );
		}else if ( module_type == MODULE_FIBOCOM_FG132 )
		{
			int rssi = atoi( nvram_default_get( "rssi", "255" ) );
			if ( rssi >= 0 && rssi <= 63 )
				sprintf( out,  "%d" , -111 + rssi );
			/*else websWrite(wp,T("N-NONE")); */
		}else {
			int iRssi = atoi( nvram_default_get( "rssi", "255" ) );

			if ( nvram_match( "modulename", "FM150" ) || nvram_match( "modulename", "FM650" ) )
			{
				if ( (iRssi >= 0) && (iRssi <= 126) )
				{
					if ( strstr( nvram_safe_get( "network" ), "CDMA" ) || strstr( nvram_safe_get( "network" ), "cdma" ) )
						sprintf( out,  "%d" , -121 + iRssi );
					else
						sprintf( out,  "%d" , -141 + iRssi );   /*LTE */
					/* -157 NR */
				}
			}else if ( module_type == MODULE_NWY_720 )                              /*Rsrp is equivalent to rssi */
			{
				char *ptmpVal = nvram_safe_get( "rsrp" );

				if ( strlen( ptmpVal ) > 0 )
					sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
			}else if ( (iRssi >= 0) && (iRssi <= 96) )
			{
				sprintf( out,  "%d" , -121 + iRssi );
			}
		}
	}
	else if ( !strcmp( param, "5grssi" ) && (module_type == MODULE_HUAWEI_ME909 ||
						 module_type == MODULE_HUAWEI_MH5000 ||
						 module_type == MODULE_HUAWEI_MH5000_32 ||
						 nvram_match( "modulename", "SIM8200" ) ||
						 module_type == MODULE_QUECT_RM500Q ||
						 module_type == MODULE_QUECT_RM500U ||
						 module_type == MODULE_MG_SRM821 ||
						 module_type == MODULE_MG_SRM810 ||
						 module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90 ||
						 module_type == MODULE_TDTE_MT5710 ||
						 module_type == MODULE_FIBOCOM_FG132 ||
						 module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( module_type == MODULE_QUECT_RM500Q
		     || module_type == MODULE_QUECT_RM500U
		     || nvram_match( "modulename", "SIM8200" ) || module_type == MODULE_MG_SRM821
		     || module_type == MODULE_TDTE_MT5710 || module_type == MODULE_LIERDA_NE16U
		     || module_type == MODULE_MG_SRM810 || module_type == MODULE_LIERDA_NR90 )
		{
			char *ptmpVal = nvram_safe_get( "5grssi" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%s" , ptmpVal );
		}else {
			int iRssi = atoi( nvram_default_get( "5grssi", "255" ) );

			if ( nvram_match( "modulename", "FM150" ) || nvram_match( "modulename", "FM650" ) )
			{
				if ( (iRssi >= 0) && (iRssi <= 126) )
				{
					if ( strstr( nvram_safe_get( "network" ), "CDMA" ) || strstr( nvram_safe_get( "network" ), "cdma" ) )
						sprintf( out,  "%d" , -121 + iRssi );
					else
						sprintf( out,  "%d" , -141 + iRssi ); /*LTE */
					/* -157 NR */
				}
			}else if ( (iRssi >= 0) && (iRssi <= 96) )
			{
				sprintf( out,  "%d" , -121 + iRssi );
			}
		}
	}
	else if ( !strcmp( param, "sinr" ) && (module_type == MODULE_HUAWEI_ME909 ||
					       module_type == MODULE_HUAWEI_MH5000 ||
					       module_type == MODULE_HUAWEI_MH5000_32 ||
					       module_type == MODULE_SIMCOM_8200EA ||
					       module_type == MODULE_QUECT_RM500Q ||
					       module_type == MODULE_QUECT_RM500U ||
					       module_type == MODULE_MG_SRM821 ||
					       module_type == MODULE_MG_SRM810 ||
					       module_type == MODULE_FIBOCOM_FG132 ||
					       module_type == MODULE_LIERDA_NE16U ||
					       module_type == MODULE_LIERDA_NR90 ||
					       module_type == MODULE_TDTE_MT5710 ||
					       module_type == MODULE_NWY_720 ||
					       nvram_match( "modulename", "N510M" ) ||
					       module_type == MODULE_LONGSUNG_LM9165 ||
					       module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( module_type == MODULE_NWY_720 || module_type == MODULE_MG_SRM821 || module_type == MODULE_MG_SRM810 )
		{
			char *ptmpVal = nvram_safe_get( "sinr" );

			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
		}else if ( module_type == MODULE_LONGSUNG_LM9165 )/*for 668,rssnr */
		{
			char *ptmpVal = nvram_safe_get( "sinr" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%.1f" , (float) atoi( ptmpVal ) / 2 );
		}else if ( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_QUECT_RM500U || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90 )
		{
			char *ptmpVal = nvram_safe_get( "sinr" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%d" , atoi( ptmpVal ) * 2 - 20 );
		}else if ( module_type == MODULE_FIBOCOM_FG132 )
		{
			int sinr = atoi( nvram_default_get( "sinr", "255" ) );
			if ( sinr >= -100 && sinr <= 100 )
				sprintf( out,  "%.1f" , (float) sinr / 2 );
			/*else websWrite(wp,T("N-NONE")); */
		}else if ( module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_ME909
			   || module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32
			   || module_type == MODULE_TDTE_MT5710 )
		{
			char *ptmpVal = nvram_safe_get( "sinr" );

			if ( strlen( ptmpVal ) > 0 )
			{
				sprintf( out,  "%.1f" , (float) atof( ptmpVal ) );
			}
		}else if ( nvram_match( "modulename", "N510M" ) )
		{
			char *ptmpVal = nvram_safe_get( "sinr" );
			if ( strlen( ptmpVal ) > 0 )
			{
				/*if(atoi(ptmpVal)<0) */
				sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
			}
		}else {
			int iSinr = atoi( nvram_default_get( "sinr", "255" ) );
			if ( (iSinr >= 0) && (iSinr <= 251) )
			{
				if ( module_type == MODULE_LONGSUNG_U8300 )
					sprintf( out,  "%.1f" , iSinr * 0.5 );
				else
					sprintf( out,  "%.1f" , -20 + (iSinr - 1) * 0.2 );
			}
		}
	}else if ( !strcmp( param, "5grsrq" ) && (module_type == MODULE_HUAWEI_ME909 ||
						 module_type == MODULE_HUAWEI_MH5000 ||
						 module_type == MODULE_HUAWEI_MH5000_32 ||
						 module_type == MODULE_SIMCOM_8200EA ||
						 module_type == MODULE_QUECT_RM500Q ||
						 module_type == MODULE_QUECT_RM500U ||
						 module_type == MODULE_FIBOCOM_FG132 ||
						 module_type == MODULE_MG_SRM821 ||
						 module_type == MODULE_MG_SRM810 ||
						 module_type == MODULE_LIERDA_NE16U ||
						 module_type == MODULE_LIERDA_NR90 ||
						 module_type == MODULE_TDTE_MT5710 ||
						 nvram_match( "modulename", "N510M" ) ||
						 module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
		     || module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000
		     || module_type == MODULE_HUAWEI_MH5000_32 || module_type == MODULE_MG_SRM821
		     || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_MG_SRM810
		     || module_type == MODULE_TDTE_MT5710 || module_type == MODULE_LIERDA_NR90 )
		{
			char *ptmpVal = nvram_safe_get( "5grsrq" );
			if ( strlen( ptmpVal ) > 0 )
				sprintf( out,  "%s" , ptmpVal );
		}else if ( nvram_match( "modulename", "N510M" ) )
		{
			char *ptmpVal = nvram_safe_get( "5grsrq" );
			if ( strlen( ptmpVal ) > 0 )
			{
				if ( atoi( ptmpVal ) < 0 )
					sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
			}
		}else if ( module_type == MODULE_FIBOCOM_FG132 )
		{
			int rsrq_5g = atoi( nvram_default_get( "5grsrq", "255" ) );
			if ( rsrq_5g >= 0 && rsrq_5g <= 126 )
				sprintf( out,  "%.1f" , -43.5 + ( (float) rsrq_5g / 2) );
			/*else websWrite(wp,T("N-NONE")); */
		}else {
			int rsrq_5g = atoi( nvram_default_get( "5grsrq", "255" ) );

			if ( module_type == MODULE_QUECT_RM500U )
			{
				if ( (rsrq_5g >= -43) && (rsrq_5g <= 20) )
					sprintf( out,  "%d" , rsrq_5g );
			}else if ( module_type == MODULE_HUAWEI_MH5000_32 )
			{
				if ( (rsrq_5g >= 0) && (rsrq_5g <= 34) )
					sprintf( out,  "%.1f" , ( (float) rsrq_5g - 1) * 0.5 - 19.5 );
			}else if ( (rsrq_5g >= 0) && (rsrq_5g <= 254) )
			{
				if ( atoi( nvram_safe_get( "3gmodule" ) ) == MODULE_LONGSUNG_U8300 )
					sprintf( out,  "%.1f" , -43 + (rsrq_5g - 1) * 0.5 );
				else
					sprintf( out,  "%.1f" , -20 + ( (float) rsrq_5g) / 2 );
			}
		}
	}else if ( (!strcmp( param, "5grsrp" ) || !strcmp( param, "5g_rsrp" ) ) && (module_type == MODULE_HUAWEI_ME909 ||
										  module_type == MODULE_HUAWEI_MH5000 ||
										  module_type == MODULE_HUAWEI_MH5000_32 ||
										  module_type == MODULE_SIMCOM_8200EA ||
										  module_type == MODULE_QUECT_RM500Q ||
										  module_type == MODULE_QUECT_RM500U ||
										  module_type == MODULE_MG_SRM821 ||
										  module_type == MODULE_MG_SRM810 ||
										  module_type == MODULE_LIERDA_NE16U ||
										  module_type == MODULE_LIERDA_NR90 ||
										  module_type == MODULE_TDTE_MT5710 ||
										  nvram_match( "modulename", "N510M" ) ||
										  module_type == MODULE_FIBOCOM_FG132 ||
										  module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
		     || module_type == MODULE_QUECT_RM500U || module_type == MODULE_HUAWEI_MH5000
		     || module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000_32
		     || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_MG_SRM810
		     || module_type == MODULE_MG_SRM821 || module_type == MODULE_TDTE_MT5710
		     || module_type == MODULE_LIERDA_NR90 )
		{
			char *ptmpVal = nvram_safe_get( "5g_rsrp" );
			if ( strlen( ptmpVal ) > 0 )
			{
				if ( atoi( ptmpVal ) < 0 )
				{
					sprintf( out,  "%s" , ptmpVal );
				}
			}
		}else if ( nvram_match( "modulename", "N510M" ) )
		{
			char *ptmpVal = nvram_safe_get( "5g_rsrp" );
			if ( strlen( ptmpVal ) > 0 )
			{
				if ( atoi( ptmpVal ) < 0 )
					sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
			}
		}else if ( module_type == MODULE_FIBOCOM_FG132 )
		{
			int rsrq_5g = atoi( nvram_default_get( "5grsrp", "255" ) );
			if ( rsrq_5g >= 0 && rsrq_5g <= 126 )
				sprintf( out,  "%d" , -157 + rsrq_5g );
			/*else websWrite(wp,T("N-NONE")); */
		}else  {
			int iRsrp = atoi( nvram_default_get( "5g_rsrp", "255" ) );

			if ( (iRsrp >= 0) && (iRsrp <= 126) )
			{
				if ( module_type == MODULE_LONGSUNG_U8300 )
					sprintf( out,  "%d" , -157 + iRsrp );   /*����ͨ5g */
				else
					sprintf( out,  "%d" , -141 + iRsrp );   /*��Ϊ5g����Զ5g */
			}
		}
	}else if ( !strcmp( param, "5gsinr" ) && (module_type == MODULE_HUAWEI_ME909 ||
						 module_type == MODULE_HUAWEI_MH5000 ||
						 module_type == MODULE_HUAWEI_MH5000_32 ||
						 module_type == MODULE_SIMCOM_8200EA ||
						 module_type == MODULE_QUECT_RM500Q ||
						 module_type == MODULE_QUECT_RM500U ||
						 module_type == MODULE_MG_SRM821 ||
						 module_type == MODULE_MG_SRM810 ||
						 module_type == MODULE_LIERDA_NE16U ||
						 module_type == MODULE_LIERDA_NR90 ||
						 module_type == MODULE_TDTE_MT5710 ||
						 module_type == MODULE_FIBOCOM_FG132 ||
						 nvram_match( "modulename", "N510M" ) ||
						 module_type == MODULE_LONGSUNG_U8300)
		   && (nvram_match( "wan_proto", "4gdhcp" ) || nvram_match( "wan_proto", "4gdhcp1" ) ) )
	{
		if ( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
		     || module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000
		     || module_type == MODULE_HUAWEI_MH5000_32 || module_type == MODULE_TDTE_MT5710 )
		{
			char *ptmpVal = nvram_safe_get( "5gsinr" );
			if ( strlen( ptmpVal ) > 0 )
			{
				sprintf( out,  "%s" , ptmpVal );
			}
		}else if ( nvram_match( "modulename", "N510M" ) || module_type == MODULE_MG_SRM821
			   || module_type == MODULE_MG_SRM810 )
		{
			char *ptmpVal = nvram_safe_get( "5gsinr" );
			if ( strlen( ptmpVal ) > 0 )
			{
				sprintf( out,  "%.1f" , (float) (atof( ptmpVal ) / 10) );
			}
		}else if ( module_type == MODULE_FIBOCOM_FG132 )
		{
			int sinr_5g = atoi( nvram_default_get( "5gsinr", "255" ) );
			if ( sinr_5g >= 0 && sinr_5g <= 127 )
				sprintf( out,  "%.1f" , -23.5 + (float) sinr_5g / 2 );
			/*else websWrite(wp,T("N-NONE")); */
		}else {
			int iSinr = atoi( nvram_default_get( "5gsinr", "255" ) );

			if ( module_type == MODULE_QUECT_RM500U || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90 )
			{
				if ( iSinr == 0 && nvram_match( "network", "LTE" ) )
					sprintf( out,  "0"  );
				else if ( (iSinr >= -23) && (iSinr <= 40) )
					sprintf( out,  "%d" , iSinr );
			}else if ( (iSinr >= 0) && (iSinr <= 251) )
			{
				if ( module_type == MODULE_LONGSUNG_U8300 )
					sprintf( out,  "%.1f" , -23 + (iSinr - 1) * 0.5 );
				else
					sprintf( out,  "%.1f" , -20 + (iSinr - 1) * 0.2 );
			}
		}
	}
#endif
#endif
	return;
}
void nvram_bkup_status_get( uint8_t * param, uint8_t * out )
{
	char *bkup_wan_ipaddr, *bkup_wan_netmask, *bkup_wan_gateway;
	char *bkup_wan_proto = nvram_safe_get("bkup_wan_proto");
	int bkup_wan_link = 0;
#ifdef HAVE_DUALSIM
	bkup_wan_link = check_bkup_wan_link(0);
#endif
	int trans = 0;
	int module_type = atoi(nvram_safe_get("bkup3gmodule")); 
	if (!strcmp(bkup_wan_proto, "pppoe")
#ifdef HAVE_3G
	|| !strcmp(bkup_wan_proto, "3g")
	|| !strcmp(bkup_wan_proto, "3glink")
#endif	
	) {
		bkup_wan_ipaddr =
		    bkup_wan_link ? nvram_safe_get("bkup_wan_ipaddr") : "0.0.0.0";
		bkup_wan_netmask =
		    bkup_wan_link ? nvram_safe_get("bkup_wan_netmask") : "0.0.0.0";
		bkup_wan_gateway =
		    bkup_wan_link ? nvram_safe_get("bkup_wan_gateway") : "0.0.0.0";
	} 
	else {
		bkup_wan_ipaddr = nvram_safe_get("bkup_wan_ipaddr");
		bkup_wan_gateway = nvram_safe_get("bkup_wan_gateway");
		bkup_wan_netmask = nvram_safe_get("bkup_wan_netmask");
	}

	if (!strcmp(param, "bkup_wan_ipaddr")) {
		if (getWET() || !strcmp(bkup_wan_proto, "disabled")) {
			sprintf(out, "%s", "已禁用");
		} else
			sprintf(out, "%s", bkup_wan_ipaddr);
	} else if (!strcmp(param, "bkup_wan_netmask"))
		sprintf(out, "%s", bkup_wan_netmask);
	else if (!strcmp(param, "bkup_wan_gateway"))
		sprintf(out, "%s", bkup_wan_gateway);
	else if ((!strcmp(param, "bkup_wan_3g_signal"))&&((!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "3glink"))
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
			|| !strcmp(bkup_wan_proto, "dhcp") || !strcmp(bkup_wan_proto, "dhcp1") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
	{
		#if defined(HAVE_IPQ4019)
		if(module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32
			|| nvram_match("bkupmodulename","FM150")
			|| nvram_match("bkupmodulename","FM650")
			|| module_type == MODULE_QUECT_RM500Q
		    || module_type == MODULE_QUECT_RM500U
		    || module_type == MODULE_F03X
		    || module_type == MODULE_MG_SRM821
		    || module_type == MODULE_MG_SRM810
		    || module_type == MODULE_LIERDA_NE16U
		    || module_type == MODULE_LIERDA_NR90
		    || module_type == MODULE_TDTE_MT5710
		    || module_type == MODULE_FIBOCOM_FG132
		    || module_type == MODULE_SIMCOM_8200EA
		#if defined(HAVE_IPQ4019)
			|| nvram_match("bkupmodulename","N510M")
		#endif
		)
		{
			bkup_signal_dbm_string_lte(out);
		}
		else
		#endif
			bkup_signal_dbm_string(out);
		//websWrite(wp, "-40 DBm");
	}
	else if ((!strcmp(param, "bkup_wan_3g_signal_str"))&&((!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "3glink"))
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
			|| !strcmp(bkup_wan_proto, "dhcp") || !strcmp(bkup_wan_proto, "dhcp1") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
	{
#ifdef HAVE_SINGAGPRE_POWER
		unsigned int dbm_cen = 0;
		switch(atoi(nvram_safe_get("bkup3gmodule")))
		{
			case MODULE_ZTE_MC8630:
			case MODULE_ZTE_MC8630C:
			case MODULE_ZTE_MC8630L:
			case MODULE_HUAWEI_EM660:
		//	case MODULE_HUAWEI_MC509:
			case MODULE_ANYDATA_DTL818:
			{
				dbm_cen = 250 - 2 * bkup_dbm;
			}
			break;
			default:
				dbm_cen = 100 - 50 * ( bkup_dbm - 51 ) / 31;
			break;
		}

		if(dbm>0)
			sprintf(out, "-%d dBm(%d%%)",bkup_dbm, dbm_cen);
		else
			sprintf(out, "%d dBm(%d%%)",bkup_dbm, dbm_cen);
#else
		#if defined(HAVE_IPQ4019)
			if(bkup_dbm>0)
			{
				if(bkup_dbm==255)
					sprintf(out, "N-NONE");
				else
					sprintf(out, "-%d dBm",bkup_dbm);
			}
			else
				sprintf(out, "%d dBm",bkup_dbm);
		#else
			if(dbm>0)
				sprintf(out, "-%d dBm",bkup_dbm);
			else
				sprintf(out, "%d dBm",bkup_dbm);			
		#endif
#endif
	}
	else if((!strcmp(param, "bkup_wan_3g_net"))&&((!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "3glink"))
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
			|| !strcmp(bkup_wan_proto, "dhcp") || !strcmp(bkup_wan_proto, "dhcp1") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
	{
#if defined(HAVE_MC7710) || defined(HAVE_MC7750) || defined(HAVE_ME3760) || defined(HAVE_KMCL250) || defined(HAVE_U8300) || defined(HAVE_TDLTE_MANAGE)
		if(strlen(nvram_safe_get("bkup_network")))
		{
			#if defined(HAVE_FF8020231103KA7K)
			char *pNetwork = nvram_safe_get("bkup_network");
			if(strstr(pNetwork, "LTE"))
				sprintf(out,"4G %s",nvram_safe_get("bkup_network"));
			else if(strstr(pNetwork, "PA") || strstr(pNetwork, "UMTS") || strstr(pNetwork, "EDGE"))
				sprintf(out,"3G %s",nvram_safe_get("bkup_network"));
			else if(strstr(pNetwork, "GSM") || strstr(pNetwork, "GPRS"))
				sprintf(out,"2G %s",nvram_safe_get("bkup_network"));
			else
			#endif
				sprintf(out,"%s",nvram_safe_get("bkup_network"));
			
		}
#else
		if(strlen(nvram_safe_get("bkup_network")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_network"));
#endif
		else
			sprintf(out,"%s","N-NONE");
	}
	else if((!strcmp(param, "bkup_imei"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("bkup_imei")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s", (char *)nvram_safe_get("bkup_imei"));
		else
			sprintf(out,"%s","UNKNOWN");
	}
	else if((!strcmp(param, "iccid"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
	))
	{
		if(strlen(nvram_safe_get("bkup_iccid")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s", (char *)nvram_safe_get("bkup_iccid"));
		else
			sprintf(out,"%s","UNKNOWN");
	}
#ifdef HAVE_FF8020231103KA7K
	else if((!strcmp(param, "bkup_wan_conStatus")))
	{
		FILE *fp;
	
		if (!(fp = fopen("/tmp/.bkupwanuptime", "r")))
		{
			sprintf(out, "%s", "Disconnected");
		}else
		{
			sprintf(out, "%s", "Connected");
			fclose(fp);
		}
		
		
	}
		else if((!strcmp(param, "bkup_cur_sim_card"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
			|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
	))
	{
		if(nvram_match("dobkupwan", "1"))
		{
			sprintf(out, "%s", "SIM2");

		}else if(nvram_match("dobkupwan", "0"))
		{
			sprintf(out, "%s", "SIM1");
		}else
			sprintf(out,"%s","UNKNOWN");
	}
#endif

#if defined(HAVE_3GADVANCED)||defined(HAVE_MEXICO_ONLINE_SERVICE)||defined(HAVE_WICO)||defined(HAVE_JEAPtyLtd)||defined(HAVE_FF79200000039975_Indonesia)|| \
	defined(HAVE_FF62535000286645)||defined(HAVE_OPER)||defined(HAVE_FF9320200420GJKR)||defined(HAVE_FF9020230308Y3QV)||defined(HAVE_IPQ4019_OVERSEAS)|| \
	defined(HAVE_FF8020231103KA7K)
	else if((!strcmp(param, "bkup_wan_3g_Provider"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")))
	{
		if(strlen(nvram_safe_get("bkup_networkprovider")) && module_type != MODULE_UNKNOWN)
			#if defined(HAVE_JEAPtyLtd)||defined(HAVE_FF62535000286645)||defined(HAVE_FF9320200420GJKR)
			sprintf(out,"%s",nvram_safe_get("bkup_networkprovider"));
			#else
			get_provider_info(out, (char *)nvram_safe_get("bkup_networkprovider"));
			#endif
		else
			sprintf(out,"%s","UNKNOWN");
	}
	else if((!strcmp(param, "bkup_wan_3g_band"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")))
	{
		if(strlen(nvram_safe_get("bandstr")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bandstr"));
		else
			sprintf(out,"%s","UNKNOWN");
	}
#elif defined(HAVE_WICO)
	else if(!strcmp(param, "bkup_networkprovider"))
	{
		if(strlen(nvram_safe_get("bkup_networkprovider")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_networkprovider"));
		else
			sprintf(out,"%s","");
	}
#endif
	#ifdef HAVE_DNN_FM150
	else if(!strcmp(param, "bkup_wan_ipaddr2") && (!strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1"))){
		if(!strcmp(nvram_safe_get("modulename"), "RM500U") )
		{
			char usb1_ipaddr[32] = "";
			sprintf(usb1_ipaddr, "%s", nvram_safe_get("usb1_ipaddr"));
			if(strlen(usb1_ipaddr) != NULL&& atoi(nvram_safe_get("dobkupwan") )== 1)
			{
				sprintf(out, "%s", usb1_ipaddr);
			}else
				sprintf(out, "%s", "0.0.0.0");
		}else
		{
			if(access("/tmp/.bkupwanuptime", R_OK) == 0){
				sprintf(out, "%s", (char *)nvram_safe_get("bkup_wan_ipaddr2"));
			}else{
				sprintf(out, "%s", "0.0.0.0");
			}
		}
	}
	else if(!strcmp(param, "bkup_wan_netmask2") && (!strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1"))){
		if(!strcmp(nvram_safe_get("modulename"), "RM500U"))
		{
			char usb1_netmask[32] = "";
			sprintf(usb1_netmask, "%s", nvram_safe_get("usb1_netmask"));
			if(strlen(usb1_netmask) != NULL&& atoi(nvram_safe_get("dobkupwan") )== 1)
			{
				sprintf(out, "%s", usb1_netmask);
			}else
				sprintf(out, "%s", "0.0.0.0");
		}else
		{
			if(access("/tmp/.bkupwanuptime", R_OK) == 0){
				sprintf(out, "%s", (char *)nvram_safe_get("bkup_wan_netmask2"));
			}else{
				sprintf(out, "%s", "0.0.0.0");
			}
		}
	}
	else if(!strcmp(param, "bkup_wan_gateway2") && (!strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1"))){
		if(!strcmp(nvram_safe_get("modulename"), "RM500U"))
		{
			char usb1_gateway[32] = "";
			sprintf(usb1_gateway, "%s", nvram_safe_get("usb1_gateway"));
			if(strlen(usb1_gateway) != NULL&& atoi(nvram_safe_get("dobkupwan") )== 1)
			{
				sprintf(out, "%s", usb1_gateway);
			}else
				sprintf(out, "%s", "0.0.0.0");
		}else
		{
			if(access("/tmp/.bkupwanuptime", R_OK) == 0){
				sprintf(out, "%s", (char *)nvram_safe_get("bkup_wan_gateway2"));
			}else{
				sprintf(out, "%s", "0.0.0.0");
			}
		}
	}
	#endif
#if defined(HAVE_JEAPtyLtd)||defined(HAVE_FF62535000286645)||defined(HAVE_FF79100000097691)||defined(HAVE_FF9020230308Y3QV)||defined(HAVE_IPQ4019_OVERSEAS) || \
	defined(HAVE_FF8020231103KA7K)
		else if((!strcmp(param, "bkup_wan_simStatus"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
			|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
		{
		#if defined(HAVE_FF8020231103KA7K)
			sprintf(out, "%s", nvram_match("bkup_sim_card", "simok")?"active":"inactive");
		#else
			sprintf(out, "%s", nvram_match("bkup_sim_card", "simok")?"Ok":"not inserted");
		#endif
		}
		else if((!strcmp(param, "bkup_wan_netStatus"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
			|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
		{
			char szNetwork[64]="", szStatName[64]="";
			strcpy(szNetwork, nvram_safe_get("bkup_network"));
			if(strstr(szNetwork, "5G") || strstr(szNetwork, "NR"))
				strcpy(szStatName, "bkup_cregStat_5G");
			else
				strcpy(szStatName, "bkup_cregStat");
			if(nvram_match(szStatName, "0") || nvram_match(szStatName, "2")){
				sprintf(out,"%s","not registered");
			}else if(nvram_match(szStatName, "1")){
				sprintf(out,"%s","registered, home network");
			}else if(nvram_match(szStatName, "3")){
				sprintf(out,"%s","registration denied");
			}else if(nvram_match(szStatName, "5")){
				sprintf(out,"%s","registered, roaming");
			}else{
				sprintf(out,"%s","not registered");
			}
		}else if((!strcmp(param, "bkup_Cellular_Status"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
		|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
	))
	{
		char szNetwork[64]="", szStatName[64]="";
		strcpy(szNetwork, nvram_safe_get("bkup_network"));
		if(strstr(szNetwork, "5G") || strstr(szNetwork, "NR"))
			strcpy(szStatName, "bkup_cregStat_5G");
		else
			strcpy(szStatName, "bkup_cregStat");
		
		if(nvram_match(szStatName, "1")){
			sprintf(out,"%s","Up");
		}else{
			sprintf(out,"%s","Down");
		}
	}
		else if((!strcmp(param, "bkup_wan_apn"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
			|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
		{
			sprintf(out, "%s", nvram_safe_get("bkup_wan_apn"));
		}
		else if((!strcmp(param, "bkup_wan_3gmodule"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp")
#ifdef HAVE_DUALSIM
			|| !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
#endif
		))
		{
			sprintf(out,"%s", nvram_safe_get("bkup_wan_model"));
		}
#endif

	#if defined(HAVE_ELEKTRO)||defined(HAVE_OneCommerce)
	else if((!strcmp(param, "bkup_cellid"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")
	))
	{
		if(strlen(nvram_safe_get("bkup_cellid")) && module_type != MODULE_UNKNOWN){
			#ifdef HAVE_OneCommerce
			char szCellID[12]={0};
			strcpy(szCellID, (char *)nvram_safe_get("bkup_cellid"));
			if(strlen(szCellID)>2){
				char szBuf1[4]={0}, szBuf2[8]={0}, szCellID1[4]={0}, szCellID2[8]={0};
				strncpy(szBuf1, szCellID+strlen(szCellID)-2, 2);
				strncpy(szBuf2, szCellID, strlen(szCellID)-2);
				hexToDec(szBuf1);

				sprintf(out, "%07u-%03u", hexToDec(szBuf2), hexToDec(szBuf1));
			}else
				sprintf(out, "%s", "");
			#else
			sprintf(out, "%s", (char *)nvram_safe_get("bkup_cellid"));
			#endif
		}else
			sprintf(out,"%s","UNKNOWN");
	}
	#endif
#if defined(HAVE_NORBULK)||defined(HAVE_NEXTSYS)||defined(HAVE_FEIXIN_L2TP_NEW)
	else if((!strcmp(param, "bkup_wan_3g_imsi"))&&(!strcmp(bkup_wan_proto, "3g") || !strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "3glink") || !strcmp(bkup_wan_proto, "4gdhcp1")))
	{
		if(strlen(nvram_safe_get("bkup_imsi")) && module_type != MODULE_UNKNOWN)
			sprintf(out, "%s", (char *)nvram_safe_get("bkup_imsi"));
		else
			sprintf(out,"%s","UNKNOWN,PLS WAIT... ...");
	}
#endif

	else if(!strcmp(param, "bkup_Pacific_arfcn"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_arfcn")) && module_type != MODULE_UNKNOWN){
			sprintf(out,"%s",nvram_safe_get("bkup_Pacific_arfcn"));
		}else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_MonscTAC"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_MonscTAC")) && module_type != MODULE_UNKNOWN)
		{
				sprintf(out,"%s",nvram_safe_get("bkup_Pacific_MonscTAC"));
		}else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_MonscPCI"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_MonscPCI")) && module_type != MODULE_UNKNOWN){
			sprintf(out,"%s",nvram_safe_get("bkup_Pacific_MonscPCI"));
		}else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_cell_id"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_cell_id")) && module_type != MODULE_UNKNOWN)
		{
			#ifdef HAVE_FF62511000804CB2
			if(module_type == MODULE_NWY_720)
			{
				char *p1 = nvram_safe_get("bkup_Pacific_cell_id");
				p1 += strlen(" 0x");
				sprintf(out, "%u", hexToDec(p1));
			}else
				sprintf(out, "%u", hexToDec(nvram_safe_get("bkup_Pacific_cell_id")));
			#else
				sprintf(out,"%s",nvram_safe_get("bkup_Pacific_cell_id"));
			#endif
		}
		else
			sprintf(out,"%s","");
	}
	
	#if defined(HAVE_Pacific_Online)||(defined(HAVE_BeiJingHuaTai) && !defined(HAVE_RK_PROJECT) )||defined(HAVE_FF9920200616IXVV)
	else if(!strcmp(param, "bkup_Pacific_gps_coordinates"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_gps_coordinates")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_Pacific_gps_coordinates"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_rsrp")||!strcmp(param, "bkup_rsrp"))
	{
		if(module_type != MODULE_UNKNOWN){
			char szBuf[32]={0};
			if(atoi(nvram_safe_get("bkup3gmodule")) == MODULE_SIMCOM_7100){
				sprintf(szBuf, "%d dBm", atoi(nvram_safe_get("bkup_rsrp"))/10);
			}else{
				sprintf(szBuf, "%s dBm", nvram_safe_get("bkup_rsrp"));
			}
			sprintf(out,"%s", szBuf);
		}else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_rsrq")||!strcmp(param, "bkup_rsrq"))
	{
		if(module_type != MODULE_UNKNOWN){
			char szBuf[32]={0};
			if(atoi(nvram_safe_get("bkup3gmodule")) == MODULE_SIMCOM_7100){
				sprintf(szBuf, "%s dB", nvram_safe_get("bkup_rsrq"));
			}else{
				int i = atoi(nvram_safe_get("bkup_Pacific_rsrq"));
				Rsrq_dbm2Buf(i, szBuf);
			}
			sprintf(out,"%s",szBuf);
		}else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_sinr")||!strcmp(param, "bkup_sinr"))
	{
		if(module_type != MODULE_UNKNOWN){
			char szBuf[32]={0};
			if(atoi(nvram_safe_get("bkup3gmodule")) == MODULE_SIMCOM_7100)
				sprintf(szBuf, "%s dB", nvram_safe_get("bkup_sinr"));
			else{
				int i = atoi(nvram_safe_get("bkup_Pacific_sinr"));
				Sinr_dbm2Buf(i, szBuf);
			}
			sprintf(out,"%s", szBuf);
			
			//websWrite(wp,T("%s"),nvram_safe_get("bkup_Pacific_sinr"));
		}else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_ecio"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_ecio")) && module_type != MODULE_UNKNOWN){
			char szBuf[32]={0};
			int i = atoi(nvram_safe_get("bkup_Pacific_ecio"));
			Ecio_dbm2Buf(i, szBuf);
			sprintf(out,"%s", szBuf);
			
			//websWrite(wp,T("%s"),nvram_safe_get("bkup_Pacific_sinr"));
		}else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_tx_power"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_tx_power")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_Pacific_tx_power"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_lac"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_lac")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_Pacific_lac"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacifif_MONSC"))
	{
		if(strlen(nvram_safe_get("bkup_Pacifif_MONSC")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_Pacifif_MONSC"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacifif_MONNC"))
	{
		if(strlen(nvram_safe_get("bkup_Pacifif_MONNC")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_Pacifif_MONNC"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_rssi"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_rssi")) && module_type != MODULE_UNKNOWN){
			char szBuf[32]={0};
			int i = atoi(nvram_safe_get("bkup_Pacific_rssi"));
			Rssi_Rsrp_dbm2Buf(i, szBuf);
			sprintf(out,"%s", szBuf);
			
			//websWrite(wp,T("%s"),nvram_safe_get("bkup_Pacific_rssi"));
		}else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_tac"))
	{
		if(strlen(nvram_safe_get("bkup_imei")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_imei"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_mnc"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_mnc")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_Pacific_mnc"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_mcc"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_mcc")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_Pacific_mcc"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_iccid"))
	{
		if(strlen(nvram_safe_get("bkup_iccid")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_iccid"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_operator_name"))
	{
		if(strlen(nvram_safe_get("bkup_networkprovider")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_networkprovider"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_CGMM"))
	{
		if(strlen(nvram_safe_get("bkup_Pacific_CGMM")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_Pacific_CGMM"));
		else
			sprintf(out,"%s","");
	}
	else if(!strcmp(param, "bkup_Pacific_imsi"))
	{
		if(strlen(nvram_safe_get("bkup_imsi")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s",nvram_safe_get("bkup_imsi"));
		else
			sprintf(out,"%s","");
	}
	#endif
	#if defined(HAVE_IPQ4019)
	else if (!strcmp(param, "bkup_wan_5g_signal")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_ZTE_ZM9000 || 
		module_type == MODULE_LONGSUNG_U8300 || 
		module_type == MODULE_F03X || 
		module_type == MODULE_HUAWEI_MH5000_32 ||
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q||
		module_type == MODULE_QUECT_RM500U||
		module_type == MODULE_MG_SRM821||
		module_type == MODULE_MG_SRM810||
		module_type == MODULE_LIERDA_NE16U|| module_type == MODULE_LIERDA_NR90||
		module_type == MODULE_TDTE_MT5710 || module_type == MODULE_FIBOCOM_FG132||
		nvram_match("bkupmodulename","N510M") ||
		module_type == MODULE_FORGE_SLM630)
		&& (!strcmp(bkup_wan_proto, "4gdhcp") || !strcmp(bkup_wan_proto, "4gdhcp1")
	)){
		signal_dbm_string_5G_dbm(out,1);
	}
	else if(!strcmp(param, "bkup_wan_3g_5grsrp")&&(module_type == MODULE_HUAWEI_ME909 ||
		module_type == MODULE_HUAWEI_MH5000|| module_type == MODULE_ZTE_ZM9000 || 
		module_type == MODULE_LONGSUNG_U8300 || 
		module_type == MODULE_F03X || 
		module_type == MODULE_HUAWEI_MH5000_32 ||
		module_type == MODULE_QUECT_RM500Q ||
		nvram_match("bkupmodulename","N510M") ||
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_MG_SRM821||
		module_type == MODULE_MG_SRM810||
		module_type == MODULE_LIERDA_NE16U|| module_type == MODULE_LIERDA_NR90||
		module_type == MODULE_TDTE_MT5710|| module_type == MODULE_FIBOCOM_FG132 ||
		module_type == MODULE_QUECT_RM500U)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1")
	)){
		char *pNetwork = nvram_safe_get("bkup_network");
			
		if( module_type == MODULE_QUECT_RM500Q || module_type == MODULE_F03X 
			|| module_type == MODULE_ZTE_ZM9000 || module_type == MODULE_SIMCOM_8200EA 
			|| module_type == MODULE_QUECT_RM500U || nvram_match("bkupmodulename","N510M")
			|| module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32
			|| module_type == MODULE_HUAWEI_ME909 || module_type == MODULE_MG_SRM821
			|| module_type == MODULE_TDTE_MT5710 )
		{
			int i = atoi(nvram_default_get("bkup_5g_rsrp","-145"));
			
			if(nvram_match("bkupmodulename","N510M"))
				i = i/10;
			if(i>-44 || i < -140)
				sprintf(out,"N-NONE");
			else
				sprintf(out,"%d dBm", i);
		}
		else if( module_type == MODULE_FIBOCOM_FG132){
			int i = atoi(nvram_default_get("bkup_5g_rsrp","-157"));
			if(i>126 || i < 0)
				sprintf(out,"N-NONE");
			else
				sprintf(out,"%d dBm", i-157);
		}

		else{
			int iRsrp = atoi(nvram_default_get("bkup_5g_rsrp", "255"));
			
			if((iRsrp>=0) && (iRsrp<=126)){
				if(nvram_match("bkupmodulename","FM150") || nvram_match("bkupmodulename","FM650") )
					sprintf(out,"%d", -157+iRsrp);
				else
					sprintf(out,"%d", -141+iRsrp);
			}else
				sprintf(out,"N-NONE");
		}
	}
	#endif
#ifdef HAVE_FF3720200421ESEJ
    else if(!strcmp(param, "bkup_rsrq")&&(module_type == MODULE_HUAWEI_ME909 || 
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_MG_SRM821||
		module_type == MODULE_MG_SRM810||
		module_type == MODULE_LIERDA_NE16U|| module_type == MODULE_LIERDA_NR90||
		module_type == MODULE_TDTE_MT5710|| module_type == MODULE_FIBOCOM_FG132 ||
		module_type == MODULE_NWY_720 ||
		nvram_match("bkupmodulename","N510M") ||
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(module_type == MODULE_NWY_720)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrq");

			if( strlen(ptmpVal)>0 )
				sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrq");
			if( strlen(ptmpVal)>0 )
				sprintf(out,"%.1f", -19.5+((float)atoi(ptmpVal)-1)*0.5);
		}
		else  if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			|| module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_HUAWEI_MH5000_32 || module_type == MODULE_MG_SRM821
			|| module_type == MODULE_MG_SRM810
			|| module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90|| module_type == MODULE_TDTE_MT5710)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrq");
			if( strlen(ptmpVal)>0 )
				sprintf(out,"%s", ptmpVal);
		}
		else if(nvram_match("bkupmodulename","N510M")){
			char *ptmpVal = nvram_safe_get("bkup_rsrq");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else if(module_type == MODULE_FIBOCOM_FG132){
			int bkup_rsrq = atoi(nvram_default_get("bkup_rsrq","255"));
			if(bkup_rsrq >= 0 && bkup_rsrq <= 34)
			{
				sprintf(out,"%.1lf",-20.0+((float)bkup_rsrq/2));
			}
			//else
			//	websWrite(wp,T("N-NONE"));
		}
		else
		{
			int iRsrq = atoi(nvram_default_get("bkup_rsrq", "255"));
			if(module_type == MODULE_QUECT_RM500U)
			{
				if((iRsrq>=-43) && (iRsrq<=20))
					sprintf(out,"%d", iRsrq);
			}
			else if(module_type == MODULE_HUAWEI_MH5000_32)
			{
				if((iRsrq>=0) && (iRsrq<=34))
					sprintf(out,"%.1f", -19.5+((float)iRsrq-1)*0.5);
			}			
			else if((iRsrq>=0) && (iRsrq<=34)){
				sprintf(out,"%.1f", -20+((float)iRsrq)/2);
			}
		}
	}
    else if(!strcmp(param, "bkup_rsrp")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		nvram_match("bkupmodulename","N510M") ||
		module_type == MODULE_NWY_720 ||
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){
		if(module_type == MODULE_NWY_720)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");

			if( strlen(ptmpVal)>0 )
				sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");
			if( strlen(ptmpVal)>0 )
				sprintf(out,"%d", atoi(ptmpVal) - 141 );
		}
		else if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			|| nvram_match("bkupmodulename","SIM8200") || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_QUECT_RM500U || module_type == MODULE_HUAWEI_MH5000_32)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");

			if( strlen(ptmpVal)>0 )
				sprintf(out,"%s", ptmpVal);
		}
		else if(nvram_match("bkupmodulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else
		{
			int iRsrp = atoi(nvram_default_get("bkup_rsrp", "255"));
			
			if((iRsrp>=0) && (iRsrp<=126)){
					sprintf(out,"%d", -141+iRsrp);
			}
		}
	}
		else if(!strcmp(param, "bkup_rssi")&&(module_type == MODULE_HUAWEI_ME909||
				module_type == MODULE_HUAWEI_MH5000 || 
				module_type == MODULE_HUAWEI_MH5000_32 || 
				module_type == MODULE_SIMCOM_8200EA ||
				module_type == MODULE_QUECT_RM500Q	|| 
				module_type == MODULE_QUECT_RM500U	|| 
				module_type == MODULE_LONGSUNG_LM9165 ||
				module_type == MODULE_LONGSUNG_U8300)
				&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){
				if(module_type == MODULE_QUECT_RM500Q 
					|| module_type == MODULE_QUECT_RM500U
					|| module_type == MODULE_SIMCOM_8200EA )
				{
					char *ptmpVal = nvram_safe_get("bkup_rssi");
					if( strlen(ptmpVal)>0 )
						sprintf(out,"%s", ptmpVal);
				}
				else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
				{
					char *ptmpVal = nvram_safe_get("bkup_rssi");
					if( strlen(ptmpVal)>0 )
						sprintf(out,"%d", atoi(ptmpVal) - 141 );
				}
				else
				{
					int iRssi = atoi(nvram_default_get("bkup_rssi", "255"));
		
					if(nvram_match("bkupmodulename","FM150") || nvram_match("bkupmodulename","FM650"))
					{
						if((iRssi>=0) && (iRssi<=126)){
							if(strstr(nvram_safe_get("bkup_network"),"CDMA") || strstr(nvram_safe_get("bkup_network"),"cdma"))
								sprintf(out,"%d", -121+iRssi);
							else
								sprintf(out,"%d", -141+iRssi);//LTE
								// -157 NR
						}
					}
					else if((iRssi>=0) && (iRssi<=96)){
						sprintf(out,"%d", -121+iRssi);
					}
				}
			}
	else if(!strcmp(param, "bkup_sinr")&&(module_type == MODULE_HUAWEI_ME909||
			module_type == MODULE_HUAWEI_MH5000 || 
			module_type == MODULE_HUAWEI_MH5000_32 || 
			module_type == MODULE_SIMCOM_8200EA ||
			module_type == MODULE_QUECT_RM500Q	|| 
			module_type == MODULE_QUECT_RM500U	|| 
			module_type == MODULE_NWY_720 ||
			nvram_match("bkupmodulename","N510M") ||
			module_type == MODULE_LONGSUNG_LM9165 ||
			module_type == MODULE_LONGSUNG_U8300)
			&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){
			if(module_type == MODULE_NWY_720)
			{
				char *ptmpVal = nvram_safe_get("bkup_sinr");
	
				if( strlen(ptmpVal)>0 )
					sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
			}
			else if(module_type == MODULE_LONGSUNG_LM9165)
			{
				char *ptmpVal = nvram_safe_get("bkup_sinr");
	
				if( strlen(ptmpVal)>0 )
					sprintf(out,"%.1f", (float)atoi(ptmpVal)/2);
			}
			else if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_QUECT_RM500U)
			{
				char *ptmpVal = nvram_safe_get("bkup_sinr");
				if( strlen(ptmpVal)>0 )
					sprintf(out,"%d", atoi(ptmpVal) * 2 - 20);
			}
			else if(module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_ME909 
				|| module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32)
			{
				char *ptmpVal = nvram_safe_get("bkup_sinr");
	
				if( strlen(ptmpVal)>0 )
					sprintf(out,"%.1f", (float)atof(ptmpVal));
			}
			else if(nvram_match("bkupmodulename","N510M"))
			{
				char *ptmpVal = nvram_safe_get("bkup_sinr");
				if(strlen(ptmpVal)>0)
				{
					//if(atoi(ptmpVal)<0)
						sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
				}
			}
			else
			{
				int iSinr = atoi(nvram_default_get("bkup_sinr", "255"));
				if((iSinr>=0) && (iSinr<=251)){
					if(module_type == MODULE_LONGSUNG_U8300)
						sprintf(out,"%.1f", iSinr*0.5);
					else
						sprintf(out,"%.1f", -20+(iSinr-1)*0.2);
				}
			}
		}
#endif
	#if 1//defined(HAVE_HUAWEI_AUTH) || defined(HAVE_FF62511000804CB2)
	else if(!strcmp(param, "bkup_imei"))
	{
		if( (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s", nvram_safe_get("bkup_imei"));
	}
	else if(!strcmp(param, "bkup_imsi"))
	{
		if( (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1")) && module_type != MODULE_UNKNOWN)
			sprintf(out,"%s", nvram_safe_get("bkup_imsi"));
	}
	else if(!strcmp(param, "bkup_rsrq")&&(module_type == MODULE_HUAWEI_ME909 || 
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_MG_SRM821||
		module_type == MODULE_MG_SRM810||
		module_type == MODULE_LIERDA_NE16U|| module_type == MODULE_LIERDA_NR90||
		module_type == MODULE_TDTE_MT5710|| module_type == MODULE_FIBOCOM_FG132 ||
		module_type == MODULE_NWY_720 ||
		nvram_match("bkupmodulename","N510M") ||
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(module_type == MODULE_NWY_720)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrq");

			if( strlen(ptmpVal)>0 )
				sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrq");
			if( strlen(ptmpVal)>0 )
				sprintf(out,"%.1f", -19.5+((float)atoi(ptmpVal)-1)*0.5);
		}
		else  if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			|| module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_HUAWEI_MH5000_32 || module_type == MODULE_MG_SRM821
			|| module_type == MODULE_MG_SRM810
			|| module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90|| module_type == MODULE_TDTE_MT5710)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrq");
			if( strlen(ptmpVal)>0 )
				sprintf(out,"%s", ptmpVal);
		}
		else if(nvram_match("bkupmodulename","N510M")){
			char *ptmpVal = nvram_safe_get("bkup_rsrq");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else if(module_type == MODULE_FIBOCOM_FG132){
			int bkup_rsrq = atoi(nvram_default_get("bkup_rsrq","255"));
			if(bkup_rsrq >= 0 && bkup_rsrq <= 34)
			{
				sprintf(out,"%.1lf",-20.0+((float)bkup_rsrq/2));
			}
			//else
			//	websWrite(wp,T("N-NONE"));
		}
		else
		{
			int iRsrq = atoi(nvram_default_get("bkup_rsrq", "255"));
			if(module_type == MODULE_QUECT_RM500U)
			{
				if((iRsrq>=-43) && (iRsrq<=20))
					sprintf(out,"%d", iRsrq);
			}
			else if(module_type == MODULE_HUAWEI_MH5000_32)
			{
				if((iRsrq>=0) && (iRsrq<=34))
					sprintf(out,"%.1f", -19.5+((float)iRsrq-1)*0.5);
			}			
			else if((iRsrq>=0) && (iRsrq<=34)){
				sprintf(out,"%.1f", -20+((float)iRsrq)/2);
			}
		}
	}
	else if(!strcmp(param, "bkup_rsrp")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_MG_SRM821  ||
		module_type == MODULE_MG_SRM810  ||
		module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90||
		module_type == MODULE_TDTE_MT5710|| module_type == MODULE_FIBOCOM_FG132 ||
		nvram_match("bkupmodulename","N510M") ||
		module_type == MODULE_NWY_720 ||
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(module_type == MODULE_NWY_720)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");

			if( strlen(ptmpVal)>0 )
				sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");
			if( strlen(ptmpVal)>0 )
				sprintf(out,"%d", atoi(ptmpVal) - 141 );
		}
		else if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			|| nvram_match("bkupmodulename","SIM8200") || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_QUECT_RM500U || module_type == MODULE_HUAWEI_MH5000_32 
			|| module_type == MODULE_TDTE_MT5710
			|| module_type == MODULE_LIERDA_NE16U
			|| module_type == MODULE_LIERDA_NR90
			|| module_type == MODULE_MG_SRM821
			|| module_type == MODULE_MG_SRM810)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");

			if( strlen(ptmpVal)>0 )
				sprintf(out,"%s", ptmpVal);
		}
		else if(nvram_match("bkupmodulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else if(module_type == MODULE_FIBOCOM_FG132){
			int rsrp = atoi(nvram_default_get("bkup_rsrp", "255"));
			if(rsrp >= 0 && rsrp <= 97)
				sprintf(out,"%d",-141+rsrp);
			//else websWrite(wp,T("N-NONE"));
		}
		else
		{
			int iRsrp = atoi(nvram_default_get("bkup_rsrp", "255"));
			
			if((iRsrp>=0) && (iRsrp<=126)){
					sprintf(out,"%d", -141+iRsrp);
			}
		}
	}
	else if(!strcmp(param, "bkup_rssi")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_MG_SRM821||
		module_type == MODULE_MG_SRM810||
		module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90||
		module_type == MODULE_TDTE_MT5710|| module_type == MODULE_FIBOCOM_FG132 ||
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_NWY_720 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(module_type == MODULE_QUECT_RM500Q 
			|| module_type == MODULE_QUECT_RM500U
			|| module_type == MODULE_LIERDA_NE16U
			|| module_type == MODULE_LIERDA_NR90
			|| module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_MG_SRM821
			|| module_type == MODULE_TDTE_MT5710 || module_type == MODULE_MG_SRM810 )
		{
			char *ptmpVal = nvram_safe_get("bkup_rssi");
			if( strlen(ptmpVal)>0 )
				sprintf(out,"%s", ptmpVal);
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)//for 668
		{
			char *ptmpVal = nvram_safe_get("bkup_rssi");
			if( strlen(ptmpVal)>0 )
				sprintf(out,"%d", atoi(ptmpVal) - 141 );
		}
		else if(module_type == MODULE_NWY_720)
		{
			char *ptmpVal = nvram_safe_get("bkup_rsrp");

			if( strlen(ptmpVal)>0 )
				sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
		}
		else if(module_type == MODULE_FIBOCOM_FG132){
			int bkup_rssi = atoi(nvram_default_get("bkup_rssi","255"));
			if( bkup_rssi >= 0 && bkup_rssi <= 63 )
				sprintf(out,"%d", -111 + bkup_rssi);
			//else websWrite(wp,T("N-NONE"));
		}
		else
		{
			int iRssi = atoi(nvram_default_get("bkup_rssi", "255"));

			if(nvram_match("bkupmodulename","FM150") || nvram_match("bkupmodulename","FM650"))
			{
				if((iRssi>=0) && (iRssi<=126)){
					if(strstr(nvram_safe_get("bkup_network"),"CDMA") || strstr(nvram_safe_get("bkup_network"),"cdma"))
						sprintf(out,"%d", -121+iRssi);
					else
						sprintf(out,"%d", -141+iRssi);//LTE
						// -157 NR
				}
			}
			else if((iRssi>=0) && (iRssi<=96)){
				sprintf(out,"%d", -121+iRssi);
			}
		}
	}
	else if(!strcmp(param, "bkup_5grssi")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		nvram_match("bkupmodulename","SIM8200") ||
		module_type == MODULE_MG_SRM821 ||
		module_type == MODULE_MG_SRM810 ||
		module_type == MODULE_TDTE_MT5710||
		module_type == MODULE_QUECT_RM500Q  ||
		module_type == MODULE_QUECT_RM500U  || module_type == MODULE_FIBOCOM_FG132 ||
		module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(atoi(nvram_safe_get("bkup3gmodule")) == MODULE_QUECT_RM500Q 
			|| atoi(nvram_safe_get("bkup3gmodule")) == MODULE_QUECT_RM500U
			|| nvram_match("bkupmodulename","SIM8200") || module_type == MODULE_MG_SRM821 
			|| module_type == MODULE_MG_SRM810
			|| module_type == MODULE_LIERDA_NE16U
			|| module_type == MODULE_LIERDA_NR90
			|| module_type == MODULE_TDTE_MT5710)
		{
			char *ptmpVal = nvram_safe_get("bkup_5grssi");
			if( strlen(ptmpVal)>0 )
				sprintf(out,"%s", ptmpVal);
		}
		else
		{
			int iRssi = atoi(nvram_default_get("bkup_5grssi", "255"));

			if(nvram_match("bkupmodulename","FM150") || nvram_match("bkupmodulename","FM650"))
			{
				if((iRssi>=0) && (iRssi<=126)){
					if(strstr(nvram_safe_get("bkup_network"),"CDMA") || strstr(nvram_safe_get("bkup_network"),"cdma"))
						sprintf(out,"%d", -121+iRssi);
					else
						sprintf(out,"%d", -141+iRssi);//LTE
						// -157 NR
				}
			}
			else if((iRssi>=0) && (iRssi<=96)){
				sprintf(out,"%d", -121+iRssi);
			}
		}
	}
	else if(!strcmp(param, "bkup_sinr")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_MG_SRM821||
		module_type == MODULE_MG_SRM810||
		module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90||
		module_type == MODULE_TDTE_MT5710|| module_type == MODULE_FIBOCOM_FG132 ||
		module_type == MODULE_NWY_720 ||
		nvram_match("bkupmodulename","N510M") ||
		module_type == MODULE_LONGSUNG_LM9165 ||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){

		if(module_type == MODULE_NWY_720 || module_type == MODULE_MG_SRM821 || module_type == MODULE_MG_SRM810 
			||	module_type == MODULE_TDTE_MT5710)
		{
			char *ptmpVal = nvram_safe_get("bkup_sinr");

			if( strlen(ptmpVal)>0 )
			{
				sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else if(module_type == MODULE_LONGSUNG_LM9165)
		{
			char *ptmpVal = nvram_safe_get("bkup_sinr");

			if( strlen(ptmpVal)>0 )
				sprintf(out,"%.1f", (float)atoi(ptmpVal)/2);
		}
		else if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_QUECT_RM500U || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90)
		{
			char *ptmpVal = nvram_safe_get("bkup_sinr");
			if( strlen(ptmpVal)>0 )
				sprintf(out,"%d", atoi(ptmpVal) * 2 - 20);
		}
		else if(module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_ME909 
			|| module_type == MODULE_HUAWEI_MH5000 || module_type == MODULE_HUAWEI_MH5000_32)
		{
			char *ptmpVal = nvram_safe_get("bkup_sinr");

			if( strlen(ptmpVal)>0 )
				sprintf(out,"%.1f", (float)atof(ptmpVal));
		}
		else if(nvram_match("bkupmodulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_sinr");
			if(strlen(ptmpVal)>0)
			{
				//if(atoi(ptmpVal)<0)
					sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else if(module_type == MODULE_FIBOCOM_FG132){
			int bkup_sinr = atoi(nvram_default_get("bkup_sinr","255"));
			if( bkup_sinr >=-100 && bkup_sinr <= 100 )
				sprintf(out,"%.1f", (float)bkup_sinr/2);
			//else websWrite(wp,T("N-NONE"));
		}
		else
		{
			int iSinr = atoi(nvram_default_get("bkup_sinr", "255"));
			if((iSinr>=0) && (iSinr<=251)){
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out,"%.1f", iSinr*0.5);
				else
					sprintf(out,"%.1f", -20+(iSinr-1)*0.2);
			}
		}
	}
	else if(!strcmp(param, "bkup_5grsrq")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		nvram_match("bkupmodulename","N510M") ||
		module_type == MODULE_MG_SRM821||
		module_type == MODULE_MG_SRM810||
		module_type == MODULE_TDTE_MT5710 ||
		module_type == MODULE_QUECT_RM500U  || module_type == MODULE_FIBOCOM_FG132 ||
		module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90||
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){
		if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_SIMCOM_8200EA
			|| module_type == MODULE_MG_SRM821  || module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90
			|| module_type == MODULE_MG_SRM810
			|| module_type == MODULE_TDTE_MT5710 )
		{
			char *ptmpVal = nvram_safe_get("bkup_5grsrq");
			if(strlen(ptmpVal)>0)
			{
				sprintf(out,"%s", ptmpVal);
			}
		}
		else if(nvram_match("bkupmodulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_5grsrq");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else if(module_type == MODULE_HUAWEI_ME909 || module_type == MODULE_HUAWEI_MH5000 
			|| module_type == MODULE_HUAWEI_MH5000_32)
		{
			char *ptmpVal = nvram_safe_get("bkup_5grsrq");
			if(strlen(ptmpVal)>0)
				sprintf(out,"%.1f", (float)(atof(ptmpVal)));
		}
		else if(module_type == MODULE_FIBOCOM_FG132){
			int bkup_5grsrq = atoi(nvram_default_get("bkup_5grsrq", "255"));
			if(bkup_5grsrq >= 0 && bkup_5grsrq <= 126)
				sprintf(out,"%.1f",-43.5+((float)bkup_5grsrq/2));
			//else websWrite(wp,T("N-NONE"));
		}
		else
		{
			int iRsrq = atoi(nvram_default_get("bkup_5grsrq", "255"));

			if(module_type == MODULE_QUECT_RM500U)
			{
				if((iRsrq>=-43) && (iRsrq<=20))
					sprintf(out,"%d", iRsrq);
			}
			else if(module_type == MODULE_HUAWEI_MH5000_32)
			{
				if((iRsrq>=0) && (iRsrq<=34))
					sprintf(out,"%.1f", ((float)iRsrq-1)*0.5 - 19.5 );
			}
			else if((iRsrq>=0) && (iRsrq<=254)){
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out,"%.1f", -43+(iRsrq-1)*0.5);
				else
					sprintf(out,"%.1f", -20+((float)iRsrq)/2);
			}
		}
	}
	else if( (!strcmp(param, "bkup_5grsrp") || !strcmp(param, "bkup_5g_rsrp"))&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  || 
		module_type == MODULE_MG_SRM821 ||
		module_type == MODULE_MG_SRM810 ||
		module_type == MODULE_TDTE_MT5710 || module_type == MODULE_FIBOCOM_FG132 ||
		module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90 ||
		nvram_match("bkupmodulename","N510M") ||
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){
		if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			|| module_type == MODULE_QUECT_RM500U || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000_32 
			|| module_type == MODULE_LIERDA_NE16U
			|| module_type == MODULE_LIERDA_NR90
			|| module_type == MODULE_MG_SRM821 || module_type == MODULE_MG_SRM810 || module_type == MODULE_TDTE_MT5710 )
		{
			char *ptmpVal = nvram_safe_get("bkup_5g_rsrp");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
				{
					sprintf( out,  "%s" , ptmpVal );
				}
			}
		}
		else if(nvram_match("bkupmodulename","N510M"))
		{
			char *ptmpVal = nvram_safe_get("bkup_5g_rsrp");
			if(strlen(ptmpVal)>0)
			{
				if(atoi(ptmpVal)<0)
					sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else if(module_type == MODULE_FIBOCOM_FG132){
			int bkup_5g_rsrp = atoi(nvram_default_get("bkup_5g_rsrp", "255"));
			if(bkup_5g_rsrp >= 0 && bkup_5g_rsrp <= 126)
				sprintf(out,"%d",-157+bkup_5g_rsrp);
			//else websWrite(wp,T("N-NONE"));
		}
		else
		{
			int iRsrp = 255;
			if(nvram_invmatch("bkup_5g_rsrp", ""))
				iRsrp = atoi(nvram_safe_get("bkup_5g_rsrp"));
			
			if((iRsrp>=0) && (iRsrp<=126)){
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out,"%d", -157+iRsrp);//����ͨ5g
				else
					sprintf(out,"%d", -141+iRsrp);//��Ϊ5g����Զ5g
			}
		}
	}
	else if(!strcmp(param, "bkup_5gsinr")&&(module_type == MODULE_HUAWEI_ME909||
		module_type == MODULE_HUAWEI_MH5000 || 
		module_type == MODULE_HUAWEI_MH5000_32 || 
		module_type == MODULE_SIMCOM_8200EA ||
		module_type == MODULE_QUECT_RM500Q  ||
		module_type == MODULE_MG_SRM821||
		module_type == MODULE_MG_SRM810||
		module_type == MODULE_LIERDA_NE16U || module_type == MODULE_LIERDA_NR90 ||
		module_type == MODULE_TDTE_MT5710 || module_type == MODULE_FIBOCOM_FG132 ||
		nvram_match("bkupmodulename","N510M") ||
		module_type == MODULE_QUECT_RM500U  || 
		module_type == MODULE_LONGSUNG_U8300)
		&& (nvram_match("bkup_wan_proto", "4gdhcp")||nvram_match("bkup_wan_proto", "4gdhcp1"))){
		if(module_type == MODULE_QUECT_RM500Q || module_type == MODULE_HUAWEI_ME909
			|| module_type == MODULE_SIMCOM_8200EA || module_type == MODULE_HUAWEI_MH5000
			|| module_type == MODULE_HUAWEI_MH5000_32 || module_type == MODULE_TDTE_MT5710)
		{
			char *ptmpVal = nvram_safe_get("bkup_5gsinr");
			if(strlen(ptmpVal)>0)
			{
				sprintf(out,"%s", ptmpVal);
			}
		}
		else if(nvram_match("bkupmodulename","N510M") || module_type == MODULE_MG_SRM821 
			|| module_type == MODULE_MG_SRM810
			|| module_type == MODULE_LIERDA_NE16U
			|| module_type == MODULE_LIERDA_NR90)
		{
			char *ptmpVal = nvram_safe_get("bkup_5gsinr");
			if(strlen(ptmpVal)>0)
			{
				//if(atoi(ptmpVal)<0)
					sprintf(out,"%.1f", (float)(atof(ptmpVal)/10));
			}
		}
		else if(module_type == MODULE_FIBOCOM_FG132){
			int bkup_5gsinr = atoi(nvram_default_get("bkup_5gsinr", "255"));
			if(bkup_5gsinr >= 0 && bkup_5gsinr <= 127)
				sprintf(out,"%.1f",-23.5+(float)bkup_5gsinr/2);
			//else websWrite(wp,T("N-NONE"));
		}
		else
		{
			int iSinr = atoi(nvram_default_get("bkup_5gsinr", "255"));

			if(module_type == MODULE_QUECT_RM500U)
			{
				if(iSinr==0 && nvram_match("network","LTE"))
					sprintf(out,"0");
				else if((iSinr>=-23) && (iSinr<=40))
					sprintf(out,"%d", iSinr);
			}
			else if((iSinr>=0) && (iSinr<=251)){
				if(module_type == MODULE_LONGSUNG_U8300)
					sprintf(out,"%.1f", -23+(iSinr-1)*0.5);
				else
					sprintf(out,"%.1f", -20+(iSinr-1)*0.2);
			}
		}
	}
	else if(!strcmp(param, "bkup_band"))
	{
		#if defined(HAVE_QCA9531)||defined(HAVE_MTK7628)
		if(atoi(nvram_safe_get("bkup3gmodule")) == MODULE_LIANXUN
		|| atoi(nvram_safe_get("bkup3gmodule")) == MODULE_HUAWEI_ME909 || atoi(nvram_safe_get("bkup3gmodule")) == MODULE_HUAWEI_MH5000
		){
			sprintf(out, "%s", nvram_safe_get("bkup_Pacific_arfcn"));
		}else
		#endif
		{
			if(strlen(nvram_safe_get("bkup_band")) && module_type != MODULE_UNKNOWN)
				sprintf(out,"%s",nvram_safe_get("bkup_band"));
			else
				sprintf(out,"%s","");
		}
	}
	#endif


	return;
}
char* get_instance()
{
	static char instance[50]={"0"};

	return instance;
}

char* to_uper(char* src)
{
	while (*src != '\0')
	{
		if (*src >= 'a' && *src <= 'z')
			*src -= 32;
		src++;
	}
	return src;
}

void to_lower( char *str )
{
	int i = 0;
	while ( str[i] != 0 )
	{
		if ( (str[i] >= 'A') && (str[i] <= 'Z') )
			str[i] += 32;
		i++;
	}
}

char* get_sn(char* buf)
{
	static char tmpbuf[50]={0};
	char mac[50]={0};
	
	if(strlen(nvram_safe_get("SN")) > 0)
	{
		sprintf(tmpbuf,"ZXWT%s",nvram_safe_get("SN"));
		//strcpy(tmpbuf,"ZXWTF19890619");//nvram_safe_get("SN"));
	}
	else
	{
		strcpy(mac,nvram_safe_get("wan_hwaddr"));

		char *token=strtok(mac,":");
		while(token!=NULL)
		{
			strcat(tmpbuf,token);
			token=strtok(NULL,":");
		}
	}

	to_uper(tmpbuf);
	
	if(buf)
		strcpy(buf,tmpbuf);

	return tmpbuf;
}

char* get_wan_proto(void)
{
	static char wan_proto[20]={0};
	
	strcpy(wan_proto,nvram_safe_get("wan_proto"));

	//3g,4gdhcp,static,dhcp,pppoe

	if( strcmp(wan_proto,"4gdhcp") == 0 )
	{
		strcpy(wan_proto,"4G");
	}
	else
	{
		to_uper(wan_proto);
	}	

	return wan_proto;

}

void get_reg_info(char* model,char* manufacturer,char* fw_version)
{
	//cJSON * pJsonRoot = NULL;
	//char manufacturer[20]={0};
	//char model[50]={0};

	if(!get_version(manufacturer,model))
	{
		strcpy(manufacturer,"ZXWT");
		#ifdef HAVE_MTK7621
			strcpy(model,"CTN-IR120-511");
		#else
			strcpy(model,"CTN-IR110-511");
		#endif
	}

    //if( NULL == (pJsonRoot = cJSON_CreateObject()) )
    //    return NULL;
	
	//cJSON_AddStringToObject(pJsonRoot, "manufacturer", manufacturer);
	//cJSON_AddStringToObject(pJsonRoot, "model", model);
	//cJSON_AddStringToObject(pJsonRoot, "firmwareVersion", FW_VERSION);

	strcpy(fw_version,FW_VERSION);

	//char * p = cJSON_Print(pJsonRoot);
    //cJSON_Delete(pJsonRoot);

    //return p;//need to free outside
    
}
/*
char* get_reg_info()
{
	cJSON * pJsonRoot = NULL;
	char manufacturer[20]={0};
	char model[50]={0};

	if(!get_version(manufacturer,model))
	{
		strcpy(manufacturer,"ZXWT");
		#ifdef HAVE_MTK7621
			strcpy(model,"CTN-IR120-511");
		#else
			strcpy(model,"CTN-IR110-511");
		#endif
	}

    if( NULL == (pJsonRoot = cJSON_CreateObject()) )
        return NULL;
	
	cJSON_AddStringToObject(pJsonRoot, "manufacturer", manufacturer);
	cJSON_AddStringToObject(pJsonRoot, "model", model);
	cJSON_AddStringToObject(pJsonRoot, "firmwareVersion", FW_VERSION);

	char * p = cJSON_Print(pJsonRoot);
    cJSON_Delete(pJsonRoot);

    return p;//need to free outside
}*/

//int g_heartbeat_id = 0;

char* get_router_info()
{
/*
heartbeat			�������ܿ���
heartbeatperiod		�������ڣ���λΪ�룻
wifi				wifi���ܿ���
wanmode				WAN������ģʽ״̬�����磺3G/4G NDISģʽ��3G/4G PPPģʽ��DHCPģʽ��PPPOEģʽ��AUTOģʽ��STATICģʽ�ȣ�
cgreg				��������ע��״̬����������ԭ�����磺δע�ᡢ�����������硢��ע�ᡢ��ע�������Ρ�ע�ᱻ�ܾ���ԭ��δ֪�ȣ�
modem				��������ģ��״̬
imei				��������ģ��IMEI��ģ��ʶ����
sim					SIM��״̬
iccid				SIM��ICCID��SIM������
imsi				SIM��IMSI��SIM��ʶ����
cnsmod				��ǰ����������ʽ��ģ���������ʽ
csq					��ǰ���������ź��������ź�ǿ��
softver				·�����̼��汾
cellid				��վCELL ID
logreport			·����������־���

gps					gps���ܿ��أ���ѡ
gpsdata				gps��Ϣ����ѡ
lbs					��վ��λ���ܿ��أ���ѡ
lbsdata				��վ��λ��Ϣ����ѡ
modulehw			����ģ��Ӳ���汾����ѡ
modulesw			����ģ�������汾����ѡ
*/
	char wan_proto[20]={0};
	cJSON  *pJsonData = NULL;//* pJsonRoot = NULL,

	if( NULL == (pJsonData = cJSON_CreateObject()) )
        return NULL;

	//cJSON_AddStringToObject(pJsonRoot, "type", "router");

	//pJsonData = cJSON_CreateObject();

	//cJSON_AddItemToObject(pJsonRoot, "data",pJsonData);
	//cJSON_AddNumberToObject(pJsonData, "id", ++g_heartbeat_id);
//	cJSON_AddStringToObject(pJsonData, "serialNumber", get_sn(NULL) );//nvram_safe_get("SN")
//	cJSON_AddStringToObject(pJsonData, "reportTime", get_time_stamp(0));
//	cJSON_AddNumberToObject(pJsonData, "messageType",1 );
	
	cJSON_AddStringToObject(pJsonData, "heartbeat", nvram_safe_get("mqtt_unicom_hb"));
	cJSON_AddStringToObject(pJsonData, "heartbeatperiod", nvram_safe_get("mqtt_unicom_hb_period"));
	cJSON_AddStringToObject(pJsonData, "wifi", nvram_match("wl0_net_mode","disabled") ? "0" : "1");

	//#ifdef HAVE_MTK7621
	//{"wl0_5G_net_mode", "b-only", 0},
	//#endif
	
	cJSON_AddStringToObject(pJsonData, "wanmode",get_wan_proto());

	strcpy(wan_proto,nvram_safe_get("wan_proto"));
	if( !( (strcmp(wan_proto,"3g")==0) || (strcmp(wan_proto,"4gdhcp")==0) ) )
	{
		cJSON_AddStringToObject(pJsonData, "cgreg", "Not in 3G/4G mode");
		cJSON_AddStringToObject(pJsonData, "modem", "0");
		cJSON_AddStringToObject(pJsonData, "imei", "");
		cJSON_AddStringToObject(pJsonData, "sim", "");
		cJSON_AddStringToObject(pJsonData, "iccid", "");
		cJSON_AddStringToObject(pJsonData, "imsi", "");
		cJSON_AddStringToObject(pJsonData, "cnsmod", "");
		cJSON_AddStringToObject(pJsonData, "csq", "");
		cJSON_AddStringToObject(pJsonData, "cellid", "");
	}
	else
	{
		cJSON_AddStringToObject(pJsonData, "cgreg", "Registered");
		cJSON_AddStringToObject(pJsonData, "modem", "1");
		cJSON_AddStringToObject(pJsonData, "imei", nvram_safe_get("imei"));
		cJSON_AddStringToObject(pJsonData, "sim", "1");
		cJSON_AddStringToObject(pJsonData, "iccid", nvram_safe_get("iccid"));
		cJSON_AddStringToObject(pJsonData, "imsi", nvram_safe_get("imsi"));
		cJSON_AddStringToObject(pJsonData, "cnsmod", nvram_safe_get("network"));
		cJSON_AddStringToObject(pJsonData, "csq", nvram_safe_get("dbm"));
		cJSON_AddStringToObject(pJsonData, "cellid", nvram_safe_get("mc_cid"));
	}

	
	cJSON_AddStringToObject(pJsonData, "softver", FW_VERSION);
	
	cJSON_AddStringToObject(pJsonData, "logreport", "0");
	cJSON_AddStringToObject(pJsonData, "address", nvram_safe_get("mqtt_unicom_location"));
	

	char * p = cJSON_Print(pJsonData);
    cJSON_Delete(pJsonData);

    return p;//need to free outside
}

/*
 {
"reboot" : ��1��, 
"setheartbeat"�� ��1����
"sethtperiod"�� ��30����
"resetmodule"�� ��0����
"setwan"����0����	
	}
*/

static int get_version(char* manufacturer,char* model)
{
	char model_name[10]={0};
	char buf[512]={0};
	char hw_version[10];
	char tmp_omi[100]={0};
	int len = 0;
	int ret = 0;
	int i = 0;

	FILE *fp = NULL;
	fp = fopen("/tmp/version", "r");
	if(fp)
	{
		//size_t fread(void *ptr, size_t size, size_t nmemb, FILE *stream);
		//ZXWT CTN-IR110-511(Jun 21 2019 09:03:10) std

		len = fread(buf,1,512,fp);
		if(len > 0)
		{
			sscanf( buf, "%s %s",model_name, hw_version);

			for(i=0;i<strlen(hw_version);++i)
			{
				if(hw_version[i]==' ' || hw_version[i]=='(')
				{
					hw_version[i]=0;
					break;
				}	
			}
			
			//printf("model_name:%s, hw_version:%s\n",model_name,hw_version);

			if(strlen(model_name)>0 && strlen(hw_version)>0)
			{
				strcpy(manufacturer,model_name);
				strcpy(model,hw_version);
				ret = 1;
			}
		}
		
		fclose(fp);
	}

	return ret;
}
void cJSON_AddHeadJson(cJSON* root)
{
	char msg_id[16] = "";
	int now_time = time(0) - 28800 - 300;
	struct timeval    tv; 
	struct timezone tz; 
	gettimeofday(&tv, &tz); 
    sprintf(msg_id, "%ld%03d", now_time, (tv.tv_usec/1000));
	cJSON_AddStringToObject(root, "id", msg_id);	
    cJSON_AddStringToObject(root, "version", "1.0");
}
void cJSON_AddsubJson(cJSON *root, char type, char *dataname, int dataval, char *datastr)
{
    cJSON* dataObj = cJSON_CreateObject();
	cJSON_AddItemToObject(root, dataname, dataObj);
	struct timeval sendtime;
	gettimeofday(&sendtime, NULL);
    char time_s[32] = "";
	long long now_time = (long long)(sendtime.tv_sec - 28800 - 300) * 1000 + (long long)sendtime.tv_usec / 1000;
    sprintf(time_s, "%lld", now_time);
	if(type == DATA_BIT || type == DATA_UINT8 || type == DATA_INT16 || type == DATA_UINT16 || type == DATA_INT32 || type == DATA_UINT32) 
	{
		if(type == DATA_INT16) 
		{
			unsigned short datv = dataval;
			if(datv&0x8000) 
			{
				datv = ~datv+1;
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateNumber(-datv));
			}
			else 
			{
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateNumber(dataval));
			}
		}
		else if(type == DATA_BIT) 
		{
			if(dataval == 0x81) 
			{
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateTrue());
			}
			else if(dataval == 0x80) 
			{
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateFalse());
			}
			else if(dataval > 0x00) 
			{
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateTrue());
			}
			else 
			{
				cJSON_AddItemToObject(dataObj, "value", cJSON_CreateFalse());
			}
		}
		else 
		{
			cJSON_AddItemToObject(dataObj, "value", cJSON_CreateNumber(dataval));
		}
	}
	else if(type == DATA_FLOAT)
	{
		cJSON_AddNstringToObject(dataObj, "value", datastr);
	}
	else if(type == DATA_STRING)
	{
		cJSON_AddStringToObject(dataObj, "value", datastr);
	}
    //cJSON_AddNstringToObject(dataObj, "time", time_s);
} 
int OneBox_Info01()
{
	cJSON  *root = cJSON_CreateObject();
	cJSON_AddHeadJson(root);
	cJSON  *params = cJSON_CreateObject();
	cJSON  *OneBox_Info01 = cJSON_CreateObject();
	cJSON  *value = cJSON_CreateObject();
	cJSON_AddStringToObject(value, "cpuModel", "QCA9531");
	cJSON_AddNumberToObject(value, "ramSize", 123396);
	cJSON_AddNumberToObject(value, "flashSize", 1024);
	//cJSON_AddsubJson(params, DATA_STRING, "cpuModel", 0, "QCA9531");
	//cJSON_AddsubJson(params, DATA_INT32, "ramSize", 131072, "");
	//cJSON_AddsubJson(params, DATA_INT32, "flashSize", 10240, "");
	char mac_cmd[1024] = "", mac_str[128] = "";
	sprintf(mac_cmd, "ifconfig %s | grep HWaddr | awk -F \" \" '{printf $5}'", nvram_default_get("wan_iface", "eth0"));
	get_cmd_rslt( mac_cmd, mac_str, 128 );
	if ( strlen( mac_str ) > 0 )
	{
		remove_blank(mac_str);
		//cJSON_AddsubJson(params, DATA_STRING, "mac", 0, mac_str);
		cJSON_AddStringToObject(value, "mac", mac_str);
	}
	else
	{
		//cJSON_AddsubJson(params, DATA_STRING, "mac", 0, nvram_safe_get( "5g_mac" ));
		cJSON_AddStringToObject(value, "mac", nvram_safe_get( "5g_mac" ));
	}
	char ipv6_str[128] = "";
	char temp[1024] = "";
	if ( nvram_match( "dobkupwan", "1" ) )
	{
		char *ipv6addr = NULL;
		if ( nvram_match( "ipv6_typ", "ipv6native" ) || nvram_match( "ipv6_typ", "ip6gre" ) || nvram_match( "ipv6_typ", "ipv6dslite" ) || nvram_match( "bkup_wan_proto", "dhcp" ) )
		{
#ifdef HAVE_DUALSIM
			ipv6addr = getifaddr( get_bkup_wan_face(), AF_INET6, 0 );
#endif
		}
		if ( ipv6addr )
		{
			sprintf( temp, "%s,%s", nvram_safe_get( "bkup_wan_ipaddr" ), ipv6addr );
		}
		else 
		{
			sprintf( temp, "%s", nvram_safe_get( "bkup_wan_ipaddr" ) );
			
		}
	}
	else 
	{
		char *ipv6addr = NULL;
		if ( nvram_match( "ipv6_typ", "ipv6native" ) || nvram_match( "ipv6_typ", "ip6gre" ) || nvram_match( "ipv6_typ", "ipv6dslite" ) || nvram_match( "wan_proto", "dhcp" ) )
		{
#ifdef HAVE_DUALSIM
			ipv6addr = getifaddr( get_wan_face(), AF_INET6, 0 );
#endif
		}
		if ( ipv6addr )
		{
			sprintf( temp, "%s,%s", nvram_safe_get( "wan_ipaddr" ), ipv6addr );
		}
		else 
		{
			sprintf( temp, "%s", nvram_safe_get( "wan_ipaddr" ) );
		}
	}
	//cJSON_AddsubJson(params, DATA_STRING, "moduleIP", 0, temp);
	cJSON_AddStringToObject(value, "moduleIP", temp);
	cJSON_AddItemToObject(OneBox_Info01, "value", value);
	cJSON_AddItemToObject(params, "OneBox_Info01", OneBox_Info01);
	cJSON_AddItemToObject(root, "params", params);
	char * p = cJSON_Print(root);
    cJSON_Delete(root);
    return p;
}
int OneBox_Info02()
{
	cJSON  *root = cJSON_CreateObject();
	cJSON_AddHeadJson(root);
	cJSON  *params = cJSON_CreateObject();
	cJSON  *OneBox_Info02 = cJSON_CreateObject();
	cJSON  *value = cJSON_CreateObject();
	if ( nvram_match( "dobkupwan", "1" ) )
	{
		//cJSON_AddsubJson(params, DATA_STRING, "imei", 0, nvram_safe_get("bkup_imei"));
		//cJSON_AddsubJson(params, DATA_STRING, "imsi", 0, nvram_safe_get("bkup_imsi"));
		//cJSON_AddsubJson(params, DATA_STRING, "iccid", 0, nvram_safe_get("bkup_iccid"));
		cJSON_AddStringToObject(value, "imei", nvram_safe_get( "bkup_imei" ));
		cJSON_AddStringToObject(value, "imsi", nvram_safe_get( "bkup_imsi" ));
		cJSON_AddStringToObject(value, "iccid", nvram_safe_get( "bkup_iccid" ));
	}
	else 
	{
		//cJSON_AddsubJson(params, DATA_STRING, "imei", 0, nvram_safe_get("imei"));
		//cJSON_AddsubJson(params, DATA_STRING, "imsi", 0, nvram_safe_get("imsi"));
		//cJSON_AddsubJson(params, DATA_STRING, "iccid", 0, nvram_safe_get("iccid"));
		cJSON_AddStringToObject(value, "imei", nvram_safe_get( "imei" ));
		cJSON_AddStringToObject(value, "imsi", nvram_safe_get( "imsi" ));
		cJSON_AddStringToObject(value, "iccid", nvram_safe_get( "iccid" ));
	}
	//cJSON_AddsubJson(params, DATA_STRING, "sn", 0, nvram_safe_get("SN"));
	cJSON_AddStringToObject(value, "sn", nvram_safe_get( "SN" ));
	cJSON_AddItemToObject(OneBox_Info02, "value", value);
	cJSON_AddItemToObject(params, "OneBox_Info02", OneBox_Info02);
	cJSON_AddItemToObject(root, "params", params);
	char * p = cJSON_Print(root);
    cJSON_Delete(root);
    return p;
}
int OneBox_Status()
{
	cJSON  *root = cJSON_CreateObject();
	cJSON_AddHeadJson(root);
	cJSON  *params = cJSON_CreateObject();
	cJSON  *OneBox_Status = cJSON_CreateObject();
	cJSON  *value = cJSON_CreateObject();
	unsigned char	localTime[128] = "";
	struct tm	*t;
	time_t		tt;
	time( &tt );
	t = localtime( &tt );
	sprintf( localTime, "%4d-%02d-%02d-%02d-%02d-%02d", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec );
	char	runTime[128]	= "";
	char	cmd[512]	= "cat /proc/uptime | awk -F. '{run_days=$1 / 86400;run_hour=($1 % 86400)/3600;run_minute=($1 % 3600)/60;run_second=$1 % 60;printf(\"%02dd%02dh%02dm%02ds\",run_days,run_hour,run_minute,run_second)}' > /tmp/root/runTime";
	system( cmd );
	FILE *fp1 = fopen( "/tmp/root/runTime", "r" );
	if ( !fp1 )
	{
		APP_TRACE( "[%s][%s][%d]/tmp/root/runTime open fail[errno = %d:%s]\n", __FILE__, __FUNCTION__, __LINE__, errno, strerror( errno ) );
		sprintf( runTime, "%s", "xxdxxhxxmxxs" );
	}
	else 
	{
		fgets( runTime, sizeof(runTime), fp1 );
		/*APP_TRACE("[%s][%s][%d]runTime = %s\n",__FILE__,__FUNCTION__,__LINE__,runTime); */
		fclose( fp1 );
	}
	int RAM = 0, Flash = 0;
	RAM	= get_MEM_Utilizationrate();
	Flash	= get_Flash_Utilizationrate();
	unsigned char cpu_temperature_str[8] = "";
	char CPU[8] = "";
	sprintf(CPU, "%.2f", get_CPU_Utilizationrate());
	get_cmd_rslt( "cat /sys/class/net/wifi1/thermal/temp", cpu_temperature_str, 8 );
	//cJSON_AddsubJson(params, DATA_STRING, "localTime", 0, localTime);
	//cJSON_AddsubJson(params, DATA_STRING, "runTime", 0, runTime);
	//cJSON_AddsubJson(params, DATA_FLOAT, "CPU", 0, CPU);
	//cJSON_AddsubJson(params, DATA_UINT32, "RAM", RAM, "");
	//cJSON_AddsubJson(params, DATA_UINT32, "Flash", Flash, "");
	//cJSON_AddsubJson(params, DATA_FLOAT, "temperature", 0, "18");
	cJSON_AddStringToObject(value, "localTime", localTime);
	cJSON_AddStringToObject(value, "runTime", runTime);
	cJSON_AddNstringToObject(value, "CPU", CPU);
	cJSON_AddNumberToObject(value, "RAM", RAM);
	cJSON_AddNumberToObject(value, "Flash", Flash);
	cJSON_AddNumberToObject(value, "temperature", 0);
	cJSON_AddItemToObject(OneBox_Status, "value", value);
	cJSON_AddItemToObject(params, "OneBox_Status", OneBox_Status);
	cJSON_AddItemToObject(root, "params", params);
	char * p = cJSON_Print(root);
    cJSON_Delete(root);
    return p;
}
int OneBox_NetInfo01()
{
	cJSON  *root = cJSON_CreateObject();
	cJSON_AddHeadJson(root);
	cJSON  *params = cJSON_CreateObject();
	cJSON  *OneBox_NetInfo01 = cJSON_CreateObject();
	cJSON  *value = cJSON_CreateObject();
	char sinr_str[32] = "";
	char *pNetwork;
	if ( nvram_match( "dobkupwan", "1" ) )
	{
		pNetwork = nvram_safe_get( "bkup_network" );
		if ( (strcasestr( pNetwork, "NR" ) || strcasestr( pNetwork, "SA" ) ) )
		{
			nvram_bkup_status_get( "bkup_5gsinr", sinr_str );
		}
		else 
		{
			nvram_bkup_status_get( "bkup_sinr", sinr_str );
		}
	}
	else 
	{
		pNetwork = nvram_safe_get( "network" );
		if ( (strcasestr( pNetwork, "NR" ) || strcasestr( pNetwork, "SA" ) ) )
		{
			nvram_status_get( "5gsinr", sinr_str );
		}
		else
		{
			nvram_status_get( "sinr", sinr_str );
		}
	}
	if ( strlen( sinr_str ) > 0 )
	{
		//cJSON_AddsubJson(params, DATA_INT32, "downlinkSINR", atoi(sinr_str), "");
		cJSON_AddNumberToObject(value, "downlinkSINR",  atoi(sinr_str));
	}
	else
	{
		//cJSON_AddsubJson(params, DATA_INT32, "downlinkSINR", 0, "");
		cJSON_AddNumberToObject(value, "downlinkSINR", 0);
	}
	cJSON_AddItemToObject(OneBox_NetInfo01, "value", value);
	cJSON_AddItemToObject(params, "OneBox_NetInfo01", OneBox_NetInfo01);
	cJSON_AddItemToObject(root, "params", params);
	char * p = cJSON_Print(root);
    cJSON_Delete(root);
    return p;
}
int OneBox_NetInfo02()
{
	cJSON  *root = cJSON_CreateObject();
	cJSON_AddHeadJson(root);
	cJSON  *params = cJSON_CreateObject();
	cJSON  *OneBox_NetInfo02 = cJSON_CreateObject();
	cJSON  *value = cJSON_CreateObject();
	long long ppci = 0;
	char sysmode[32] = "";
	char MonscPCI[32]= "";
	if ( nvram_match( "dobkupwan", "1" ) )
	{
		sprintf(MonscPCI, nvram_safe_get( "bkup_Pacific_MonscPCI" ));
		sprintf( sysmode, "%s", nvram_safe_get( "bkup_network" ) );
	}
	else 
	{
		sprintf(MonscPCI, nvram_safe_get( "Pacific_MonscPCI" ));
		sprintf( sysmode, "%s", nvram_safe_get( "network" ) );
	}
	remove_char(MonscPCI);
	ppci = hex2dec2(MonscPCI);
	long long parfcn = 0;
	char Pacific_arfcn[32]= "";
	if ( nvram_match( "dobkupwan", "1" ) )
	{
		sprintf(Pacific_arfcn, nvram_safe_get( "bkup_Pacific_arfcn" ));
		
	}
	else 
	{
		sprintf(Pacific_arfcn, nvram_safe_get( "Pacific_arfcn" ));
	}
	remove_char(Pacific_arfcn);
	parfcn = hex2dec2(Pacific_arfcn);
	//APP_TRACE("[%s][%s][%d]ppci = %lld\n",__FILE__,__FUNCTION__,__LINE__, ppci);
	//APP_TRACE("[%s][%s][%d]parfcn = %lld\n",__FILE__,__FUNCTION__,__LINE__, parfcn);
	char	APN_DNN[256]	= "";
	char	APN_old[256]	= "";
	char	APN_new[256]	= "";
	sprintf( APN_old, "%s", nvram_default_get( "APN_DNN", "0" ) );
	replace( APN_old, APN_new, "+", ";" );
	remove_char( APN_new );
	if ( strstr( "APN_new", "+" ) )
	{
		memcpy( APN_DNN, APN_new, strlen( APN_new ) - 1 );
	}
	else 
	{
		memcpy( APN_DNN, APN_new, strlen( APN_new ) );
	}
	//cJSON_AddsubJson(params, DATA_INT32, "PCI", ppci, "");
	//cJSON_AddsubJson(params, DATA_STRING, "sysmode", 0, sysmode);
	//cJSON_AddsubJson(params, DATA_INT32, "CellEARFCN", parfcn, "");
	//cJSON_AddsubJson(params, DATA_STRING, "APN_DNN", 0, APN_DNN);
	cJSON_AddNumberToObject(value, "PCI", ppci);
	cJSON_AddStringToObject(value, "sysmode", sysmode);
	cJSON_AddNumberToObject(value, "CellEARFCN", parfcn);
	cJSON_AddStringToObject(value, "APN_DNN", APN_DNN);
	cJSON_AddItemToObject(OneBox_NetInfo02, "value", value);
	cJSON_AddItemToObject(params, "OneBox_NetInfo02", OneBox_NetInfo02);
	cJSON_AddItemToObject(root, "params", params);
	char * p = cJSON_Print(root);
    cJSON_Delete(root);
    return p;
}
int downlinkRSRP()
{
	cJSON  *root = cJSON_CreateObject();
	cJSON_AddHeadJson(root);
	cJSON  *params = cJSON_CreateObject();
	cJSON  *downlinkRSRP = cJSON_CreateObject();
	cJSON  *value = cJSON_CreateObject();
	char rsrp_str[32] = "";
	char *pNetwork;
	if ( nvram_match( "dobkupwan", "1" ) )
	{
		pNetwork = nvram_safe_get( "bkup_network" );
		if ( (strcasestr( pNetwork, "NR" ) || strcasestr( pNetwork, "SA" ) ) )
		{
			nvram_bkup_status_get( "bkup_5grsrp", rsrp_str );
		}
		else 
		{
			nvram_bkup_status_get( "bkup_rsrp", rsrp_str );
		}
	}
	else 
	{
		pNetwork = nvram_safe_get( "network" );
		if ( (strcasestr( pNetwork, "NR" ) || strcasestr( pNetwork, "SA" ) ) )
		{
			nvram_status_get( "5grsrp", rsrp_str );
		}
		else 
		{
			nvram_status_get( "rsrp", rsrp_str );
		}
	}
	//cJSON_AddsubJson(params, DATA_INT32, "cmcc", atoi(rsrp_str), "");
	//cJSON_AddsubJson(params, DATA_INT32, "cucc", atoi(rsrp_str), "");
	//cJSON_AddsubJson(params, DATA_INT32, "ctcc", atoi(rsrp_str), "");
	cJSON_AddNumberToObject(value, "cmcc", atoi(rsrp_str));
	cJSON_AddNumberToObject(value, "cucc", atoi(rsrp_str));
	cJSON_AddNumberToObject(value, "ctcc", atoi(rsrp_str));
	cJSON_AddItemToObject(downlinkRSRP, "value", value);
	cJSON_AddItemToObject(params, "downlinkRSRP", downlinkRSRP);
	cJSON_AddItemToObject(root, "params", params);
	char * p = cJSON_Print(root);
    cJSON_Delete(root);
    return p;
}
int downlinkRSSI()
{
	cJSON  *root = cJSON_CreateObject();
	cJSON_AddHeadJson(root);
	cJSON  *params = cJSON_CreateObject();
	cJSON  *downlinkRSSI = cJSON_CreateObject();
	cJSON  *value = cJSON_CreateObject();
	char rssi_str[32] = "";
	char *pNetwork;
	if ( nvram_match( "dobkupwan", "1" ) )
	{
		pNetwork = nvram_safe_get( "bkup_network" );
		if ( (strcasestr( pNetwork, "NR" ) || strcasestr( pNetwork, "SA" ) ) )
		{
			nvram_bkup_status_get( "bkup_5grssi", rssi_str );
		}
		else 
		{
			nvram_bkup_status_get( "bkup_rssi", rssi_str );
		}
	}
	else 
	{
		pNetwork = nvram_safe_get( "network" );
		if ( (strcasestr( pNetwork, "NR" ) || strcasestr( pNetwork, "SA" ) ) )
		{
			nvram_status_get( "5grssi", rssi_str );
		}
		else 
		{
			nvram_status_get( "rssi", rssi_str );
		}
	}
	//cJSON_AddsubJson(params, DATA_INT32, "cmcc", atoi(rssi_str), "");
	//cJSON_AddsubJson(params, DATA_INT32, "cucc", atoi(rssi_str), "");
	//cJSON_AddsubJson(params, DATA_INT32, "ctcc", atoi(rssi_str), "");
	cJSON_AddNumberToObject(value, "cmcc", atoi(rssi_str));
	cJSON_AddNumberToObject(value, "cucc", atoi(rssi_str));
	cJSON_AddNumberToObject(value, "ctcc", atoi(rssi_str));
	cJSON_AddItemToObject(downlinkRSSI, "value", value);
	cJSON_AddItemToObject(params, "downlinkRSSI", downlinkRSSI);
	cJSON_AddItemToObject(root, "params", params);
	char * p = cJSON_Print(root);
    cJSON_Delete(root);
    return p;
}
int set_reply(char *id)
{
	cJSON  *root = cJSON_CreateObject();
	cJSON_AddStringToObject(root, "id", id);
	cJSON_AddNumberToObject(root, "code", 0);
	cJSON_AddStringToObject(root, "msg", "success");
	char * p = cJSON_Print(root);
    cJSON_Delete(root);
    return p;
}

int pingResp(char *linkID, char *ping_serv_name, char *ping_dev_name)
{
	cJSON  *root = cJSON_CreateObject();
	cJSON_AddHeadJson(root);
	cJSON  *params = cJSON_CreateObject();
	cJSON  *pingResp = cJSON_CreateObject();
	cJSON  *item = cJSON_CreateObject();
	cJSON  *value = cJSON_CreateArray();
	cJSON_AddStringToObject(item, "linkID", linkID);
	int i = 0;
	for(i = 0; i < 2; i++)
	{
		char addr[256] = "", min[32] = "", max[32] = "", avg[32] = "";
		int succuss = 0, failure = 0, is_ip = 0;
		char cmd[1024] = "", res[1024] = "";
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		if(i == 0)
		{
			if(strlen(ping_serv_name) > 0)
			{
				sprintf(cmd, "cat %s | grep \"ping statistics\" | awk -F \" \" '{print $2}'", ping_serv_name);
				get_cmd_rslt(cmd, addr, 1024);
			}
		}
		else
		{
			if(strlen(ping_dev_name) > 0)
			{
				sprintf(cmd, "cat %s | grep \"ping statistics\" | awk -F \" \" '{print $2}'", ping_dev_name);
				get_cmd_rslt(cmd, addr, 1024);
			}
		}
		remove_blank(addr);
		memset(cmd, 0, sizeof(cmd));
		if(i == 0)
		{
			if(strlen(ping_serv_name) > 0)
			{
				sprintf(cmd, "cat %s | grep min | awk -F \"= \" '{print $2}' | awk -F \"/\" '{print $1}'", ping_serv_name);
				get_cmd_rslt(cmd, min, 1024);
			}
		}
		else
		{
			if(strlen(ping_dev_name) > 0)
			{
				sprintf(cmd, "cat %s | grep min | awk -F \"= \" '{print $2}' | awk -F \"/\" '{print $1}'", ping_dev_name);
				get_cmd_rslt(cmd, min, 1024);
			}
		}
		if(atof(min) == 0)
		{
			sprintf(min, "0.000");
		}
		remove_blank(min);
		memset(cmd, 0, sizeof(cmd));
		if(i == 0)
		{
			if(strlen(ping_serv_name) > 0)
			{
				sprintf(cmd, "cat %s | grep min | awk -F \"= \" '{print $2}' | awk -F \"/\" '{print $2}'", ping_serv_name);
				get_cmd_rslt(cmd, avg, 1024);
			}
		}	
		else
		{
			if(strlen(ping_dev_name) > 0)
			{
				sprintf(cmd, "cat %s | grep min | awk -F \"= \" '{print $2}' | awk -F \"/\" '{print $2}'", ping_dev_name);
				get_cmd_rslt(cmd, avg, 1024);
			}
		}
		if(atof(avg) == 0)
		{
			sprintf(avg, "0.000");
		}
		remove_blank(avg);
		memset(cmd, 0, sizeof(cmd));
		if(i == 0)
		{
			if(strlen(ping_serv_name) > 0)
			{
				sprintf(cmd, "cat %s | grep min | awk -F \"= \" '{print $2}' | awk -F \"/\" '{print $3}' | awk -F \" \" '{print $1}'", ping_serv_name);
				get_cmd_rslt(cmd, max, 1024);
			}
		}
		else
		{
			if(strlen(ping_dev_name) > 0)
			{
				sprintf(cmd, "cat %s | grep min | awk -F \"= \" '{print $2}' | awk -F \"/\" '{print $3}' | awk -F \" \" '{print $1}'", ping_dev_name);
				get_cmd_rslt(cmd, max, 1024);
			}
		}
		if(atof(max) == 0)
		{
			sprintf(max, "0.000");
		}
		remove_blank(max);
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		if(i == 0)
		{
			if(strlen(ping_serv_name) > 0)
			{
				sprintf(cmd, "cat %s | grep \"received\" | awk -F \" \" '{print $4}'", ping_serv_name);
				get_cmd_rslt(cmd, res, 1024);
			}
		}
		else
		{
			if(strlen(ping_dev_name) > 0)
			{
				sprintf(cmd, "cat %s | grep \"received\" | awk -F \" \" '{print $4}'", ping_dev_name);
				get_cmd_rslt(cmd, res, 1024);
			}
		}
		succuss = atoi(res);
		memset(cmd, 0, sizeof(cmd));
		memset(res, 0, sizeof(res));
		if(i == 0)
		{
			if(strlen(ping_serv_name) > 0)
			{
				sprintf(cmd, "cat %s | grep \"received\" | awk -F \" \" '{print $1}'", ping_serv_name);
				get_cmd_rslt(cmd, res, 1024);
			}
		}
		else
		{
			if(strlen(ping_dev_name) > 0)
			{
				sprintf(cmd, "cat %s | grep \"received\" | awk -F \" \" '{print $1}'", ping_dev_name);
				get_cmd_rslt(cmd, res, 1024);
			}
		}
		failure = atoi(res) - succuss;
		if(i == 0)
		{
			cJSON  *serv = cJSON_CreateObject();
			cJSON_AddStringToObject(serv, "addr", addr);
			cJSON_AddNstringToObject(serv, "min", min);
			cJSON_AddNstringToObject(serv, "max", max);
			cJSON_AddNstringToObject(serv, "avg", avg);
			cJSON_AddNumberToObject(serv, "succeed", succuss);
			cJSON_AddNumberToObject(serv, "failed", failure);
			cJSON_AddItemToObject(item, "serv", serv);
		}
		else if(i == 1)
		{
			cJSON  *dev = cJSON_CreateObject();
			cJSON_AddStringToObject(dev, "addr", addr);
			cJSON_AddNstringToObject(dev, "min", min);
			cJSON_AddNstringToObject(dev, "max", max);
			cJSON_AddNstringToObject(dev, "avg", avg);
			cJSON_AddNumberToObject(dev, "succeed", succuss);
			cJSON_AddNumberToObject(dev, "failed", failure);
			cJSON_AddItemToObject(item, "dev", dev);
		}
	}
	cJSON_AddItemToArray(value, item);
	cJSON_AddItemToObject(pingResp, "value", value);
	cJSON_AddItemToObject(params, "pingResp", pingResp);
	cJSON_AddItemToObject(root, "params", params);
	char * p = cJSON_Print(root);
	if (lin_mq_send_msg(check_reply_queue, p, strlen(p)) != 0)
	{
		APP_TRACE("[PID:%d][%s][%s][%d]send err\n", getpid(),__FILE__,__FUNCTION__,__LINE__);
	}
	check_reply_queue_flag = 1;
    cJSON_Delete(root);
	//APP_TRACE("[%s][%s][%d]p :%s\n",__FILE__,__FUNCTION__,__LINE__, p);
    return p;
}
#if 0
int traceResp(char *trace_test_name)
{
	cJSON  *root = cJSON_CreateObject();
	cJSON_AddHeadJson(root);
	cJSON  *params = cJSON_CreateObject();
	cJSON  *tracertResp = cJSON_CreateObject();
	cJSON  *item = cJSON_CreateObject();
	cJSON  *value = cJSON_CreateArray();
	int node = 0, real_node = 0;
	char cmd[1024] = "", res[2048] = "";
	sprintf(cmd, "cat %s | grep hops | awk -F \" \" '{printf $5}'", trace_test_name);
	get_cmd_rslt(cmd, res, 2048);	
	node = atoi(res);
	
	memset(cmd, 0, sizeof(cmd));
	memset(res, 0, sizeof(res));
	sprintf(cmd, "cat %s | grep hops | awk -F \" \" '{print $3$4}' | awk -F \",\" '{print $1}'", trace_test_name);
	get_cmd_rslt(cmd, res, 2048);	
	remove_blank(res);
	cJSON_AddStringToObject(item, "addr", res);

	cJSON  *path = cJSON_CreateArray();
	int i = 0;
	for(; i < node-1; i++)
	{
		cJSON  *node_item = cJSON_CreateObject();
		char sn_cmd[1024] = "", sn_res[1024] = "";
		sprintf(sn_cmd, "cat %s | sed -n %dp | awk -F \" \" '{printf $1}'", trace_test_name, i+2);
		get_cmd_rslt(sn_cmd, sn_res, 2048);
		if(atoi(sn_res)-1 == i)
		{
			memset(cmd, 0, sizeof(cmd));
			memset(res, 0, sizeof(res));
			sprintf(cmd, "cat %s | sed -n %dp | awk -F \" \" '{printf $2}'", trace_test_name, i+2);
			get_cmd_rslt(cmd, res, 2048);	
			remove_blank(res);
			if(strlen(res) > 0)
			{
				cJSON_AddStringToObject(node_item, "addr", res);
			}
			else
			{
				cJSON_AddStringToObject(node_item, "addr", "*");
			}
			memset(cmd, 0, sizeof(cmd));
			memset(res, 0, sizeof(res));
			sprintf(cmd, "cat %s | sed -n %dp | awk -F \" \" '{printf $3}'", trace_test_name, i+2);
			get_cmd_rslt(cmd, res, 2048);	
			remove_blank(res);
			if(strlen(res) > 0)
			{
				cJSON_AddNstringToObject(node_item, "delay", res);
			}
			else
			{
				cJSON_AddStringToObject(node_item, "delay", "*");
			}
			cJSON_AddItemToArray(path, node_item);
			real_node++;
		}
	}
	cJSON_AddNumberToObject(item, "node", real_node);
	cJSON_AddItemToObject(item, "path", path);
	cJSON_AddItemToArray(value, item);
	cJSON_AddItemToObject(tracertResp, "value", value);
	cJSON_AddItemToObject(params, "tracertResp", tracertResp);
	cJSON_AddItemToObject(root, "params", params);
	char * p = cJSON_Print(root);
	if (lin_mq_send_msg(check_reply_queue, p, strlen(p)) != 0)
	{
		APP_TRACE("[PID:%d][%s][%s][%d]send err\n", getpid(),__FILE__,__FUNCTION__,__LINE__);
	}
	check_reply_queue_flag = 1;
    cJSON_Delete(root);
    return p;
}
#endif
void *ping_task_proc()
{
    while(1)
    {
        time_t timenow;
		time(&timenow);
        usleep(200);
		if(nvram_match("start_ping_status", "1"))
		{
			int i = 0;
			ping_test_t *p_elm;
			struct list_head *p_list;
			struct list_head *p_q;
			list_for_each_safe(p_list, p_q, &plc_list) 
			{
				p_elm = list_entry(p_list, ping_test_t, p_node);
				if(strlen(p_elm->ping_cmd) > 0 && p_elm->ping_period > 0)
				{
					if(timenow - p_elm->last_ping_time >= p_elm->ping_period) 
					{
						char cmd[1024] = "", res[1024] = "";
			            p_elm->last_ping_time = timenow;
						APP_TRACE("[%s][%s][%d]p_elm->linkID = %s\n",__FILE__,__FUNCTION__,__LINE__, p_elm->linkID);
						APP_TRACE("[%s][%s][%d]p_elm->ping_cmd = %s\n",__FILE__,__FUNCTION__,__LINE__, p_elm->ping_cmd);
						get_cmd_rslt(p_elm->ping_cmd, res, 1024);
					}
				}
			}
			list_for_each_safe(p_list, p_q, &plc_list) 
			{
				p_elm = list_entry(p_list, ping_test_t, p_node);
				char ping_serv_name[1024] = "", ping_dev_name[1024] = "";
				char cmd1[1024] = "", res1[1024] = "";
				char cmd2[1024] = "", res2[1024] = "";
				char cmd3[1024] = "", res3[1024] = "";
				char cmd4[1024] = "", res4[1024] = "";
				if(p_elm->serv_exist == 1 && p_elm->dev_exist == 0)
				{
					sprintf(ping_serv_name, "/tmp/ping_serv_%s.txt", p_elm->linkID);
					sprintf(cmd1, "cat %s | grep \"ping transmitted\"", ping_serv_name);
					sprintf(cmd3, "cat %s | grep \"packets transmitted\"", ping_serv_name);
					get_cmd_rslt(cmd1, res1, 1024);	
					get_cmd_rslt(cmd3, res3, 1024);	
					if((strlen(res1) > 0 || strlen(res3) > 0))
					{
						pingResp(p_elm->linkID, ping_serv_name, "");
						unlink(ping_serv_name);
						unlink(ping_dev_name);
					}
				}
				else if(p_elm->serv_exist == 0 && p_elm->dev_exist == 1)
				{
					sprintf(ping_dev_name, "/tmp/ping_dev_%s.txt", p_elm->linkID);
					sprintf(cmd2, "cat %s | grep \"ping transmitted\"", ping_dev_name);
					sprintf(cmd4, "cat %s | grep \"packets transmitted\"", ping_dev_name);
					get_cmd_rslt(cmd2, res2, 1024);	
					get_cmd_rslt(cmd4, res4, 1024);
					if((strlen(res2) > 0 || strlen(res4) > 0))
					{
						pingResp(p_elm->linkID, "", ping_dev_name);
						unlink(ping_serv_name);
						unlink(ping_dev_name);
					}
				}
				else if(p_elm->serv_exist == 1 && p_elm->dev_exist == 1)
				{
					sprintf(ping_serv_name, "/tmp/ping_serv_%s.txt", p_elm->linkID);
					sprintf(cmd1, "cat %s | grep \"ping transmitted\"", ping_serv_name);
					sprintf(cmd3, "cat %s | grep \"packets transmitted\"", ping_serv_name);
					get_cmd_rslt(cmd1, res1, 1024);	
					get_cmd_rslt(cmd3, res3, 1024);	

					sprintf(ping_dev_name, "/tmp/ping_dev_%s.txt", p_elm->linkID);
					sprintf(cmd2, "cat %s | grep \"ping transmitted\"", ping_dev_name);
					sprintf(cmd4, "cat %s | grep \"packets transmitted\"", ping_dev_name);
					get_cmd_rslt(cmd2, res2, 1024);	
					get_cmd_rslt(cmd4, res4, 1024);
					
					if((strlen(res1) > 0 || strlen(res3) > 0) && (strlen(res2) > 0 || strlen(res4) > 0))
					{
						pingResp(p_elm->linkID, ping_serv_name, ping_dev_name);
						unlink(ping_serv_name);
						unlink(ping_dev_name);
					}
				}
			}
		}
    }
}
void *ping_once_task_proc()
{
    while(1)
    {
        usleep(200);
		if(nvram_match("start_ping_status", "1"))
		{
			int i = 0;
			ping_once_test_t *p_elm;
			struct list_head *p_list;
			struct list_head *p_q;
			list_for_each_safe(p_list, p_q, &plc_once_list) 
			{
				p_elm = list_entry(p_list, ping_once_test_t, p_node);
				if(strlen(p_elm->ping_cmd) > 0 && p_elm->status == 0)
				{
					char cmd[1024] = "", res[1024] = "";
					APP_TRACE("[%s][%s][%d]p_elm->linkID = %s\n",__FILE__,__FUNCTION__,__LINE__, p_elm->linkID);
					APP_TRACE("[%s][%s][%d]p_elm->ping_cmd = %s\n",__FILE__,__FUNCTION__,__LINE__, p_elm->ping_cmd);
					get_cmd_rslt(p_elm->ping_cmd, res, 1024);
					p_elm->status = 1;
				}
			}
			list_for_each_safe(p_list, p_q, &plc_once_list) 
			{
				p_elm = list_entry(p_list, ping_once_test_t, p_node);
				if(p_elm->status == 1)
				{
					char ping_serv_name[1024] = "", ping_dev_name[1024] = "";
					char cmd1[1024] = "", res1[1024] = "";
					char cmd2[1024] = "", res2[1024] = "";
					char cmd3[1024] = "", res3[1024] = "";
					char cmd4[1024] = "", res4[1024] = "";
					if(p_elm->serv_exist == 1 && p_elm->dev_exist == 0)
					{
						sprintf(ping_serv_name, "/tmp/ping_serv_once_%s.txt", p_elm->linkID);
						sprintf(cmd1, "cat %s | grep \"ping transmitted\"", ping_serv_name);
						sprintf(cmd3, "cat %s | grep \"packets transmitted\"", ping_serv_name);
						get_cmd_rslt(cmd1, res1, 1024);	
						get_cmd_rslt(cmd3, res3, 1024);	
						if((strlen(res1) > 0 || strlen(res3) > 0))
						{
							pingResp(p_elm->linkID, ping_serv_name, "");
							unlink(ping_serv_name);
							list_del(&p_elm->p_node);
							free(p_elm);
						}
					}
					else if(p_elm->serv_exist == 0 && p_elm->dev_exist == 1)
					{
						APP_TRACE("[%s][%s][%d]p_elm->linkID = %s\n",__FILE__,__FUNCTION__,__LINE__, p_elm->linkID);
						sprintf(ping_dev_name, "/tmp/ping_dev_once_%s.txt", p_elm->linkID);
						sprintf(cmd2, "cat %s | grep \"ping transmitted\"", ping_dev_name);
						sprintf(cmd4, "cat %s | grep \"packets transmitted\"", ping_dev_name);
						get_cmd_rslt(cmd2, res2, 1024);	
						get_cmd_rslt(cmd4, res4, 1024);
						if((strlen(res2) > 0 || strlen(res4) > 0))
						{
							APP_TRACE("[%s][%s][%d]p_elm->linkID = %s\n",__FILE__,__FUNCTION__,__LINE__, p_elm->linkID);
							pingResp(p_elm->linkID, "", ping_dev_name);
							unlink(ping_dev_name);
							list_del(&p_elm->p_node);
							free(p_elm);
						}
					}
					else if(p_elm->serv_exist == 1 && p_elm->dev_exist == 1)
					{
						sprintf(ping_serv_name, "/tmp/ping_serv_once_%s.txt", p_elm->linkID);
						sprintf(cmd1, "cat %s | grep \"ping transmitted\"", ping_serv_name);
						sprintf(cmd3, "cat %s | grep \"packets transmitted\"", ping_serv_name);
						get_cmd_rslt(cmd1, res1, 1024);	
						get_cmd_rslt(cmd3, res3, 1024);	

						sprintf(ping_dev_name, "/tmp/ping_dev_once_%s.txt", p_elm->linkID);
						sprintf(cmd2, "cat %s | grep \"ping transmitted\"", ping_dev_name);
						sprintf(cmd4, "cat %s | grep \"packets transmitted\"", ping_dev_name);
						get_cmd_rslt(cmd2, res2, 1024);	
						get_cmd_rslt(cmd4, res4, 1024);
						
						if((strlen(res1) > 0 || strlen(res3) > 0) && (strlen(res2) > 0 || strlen(res4) > 0))
						{
							pingResp(p_elm->linkID, ping_serv_name, ping_dev_name);
							unlink(ping_serv_name);
							unlink(ping_dev_name);
							list_del(&p_elm->p_node);
							free(p_elm);
						}
					}
				}
			}
		}
    }
}

