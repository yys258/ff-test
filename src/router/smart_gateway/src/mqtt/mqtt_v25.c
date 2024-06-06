#include <sys/types.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <time.h>
#include <stdarg.h>
#include <syslog.h>
/*for socket */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
/*buffalo add 20070423 */
#include <netinet/tcp.h>
#include <pthread.h>
/*
 * buffalo end
 * for webconf
 */
#include <sys/ipc.h>
#include <sys/shm.h>
#include <ctype.h>
#include <sys/time.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include <sys/wait.h>
#include <semaphore.h>

#include <assert.h>
#include <net/if.h>
#ifdef HAVE_MQTT_V_2_0_18	
#include "../../mosquitto-2.0.18/client/client_shared.h"
#else
#include "client_shared.h"
#endif
#include "mosquitto.h"

#include "common.h"
#include "list.h"
#include "log.h"
#include "history.h"
#ifdef HAVE_FF4120230328CHHR_PRINT_TIME
#include <time.h>
#endif

struct list_head dev_list[CHNNUM];
extern ct_t ct[MAXCENTERNUM];
extern pack_chg_msg_t pack_chg[CHNNUM + 1];
extern struct list_head plc_list;

int		restore_packlen			= 0;
unsigned char	restore_packbuf[1024 * 100]	= "";
extern fds_t	fds[5];

#ifdef HAVE_FF2620201009IRML
extern char		subtopname[4][128];
extern unsigned char	willpayload[1024 * 101];
#endif
#ifdef HAVE_FF6620231109EUWD
extern char *datatyp_key[];
typedef struct report_period_s
{
    int period;
    char devname[60];
    char dataname[48];
} report_period_t;

report_period_t array[2000];
int report_period_t_cnt = 0;
int unique_numbers[2000];
int distinct_count = 0;
int compare(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

void get_report_period_array()
{
	struct list_head *p_list;
	struct list_head *p_q;
	int tmp_time_array[2000];
	int tmp_time_array_cnt = 0;
	plc_t *p_elm;
	list_for_each_safe(p_list, p_q, &plc_list)
	{
		p_elm = list_entry(p_list, plc_t, chn_node);
		if(p_elm->devtyp != PLC_PQMTC)
			continue;

		for (size_t i = 0; i < 65; i++)
		{
			char cmd_cnt_s[64] = "";
			char word[256] = "";
			char *next, *wordlist;

			sprintf(cmd_cnt_s, "%s%d", datatyp_key[i], p_elm->chn);
			char cmd_buf[48] = "";
			strcpy(cmd_buf, nvram_safe_get(cmd_cnt_s));
			wordlist = cmd_buf;
			char is_collect[5] = "";
			char report_period[10] = "";
			char collect_period[10] = "";
			foreach (word, wordlist, next)
			{
				char *port = word;
				strcpy(is_collect, strsep(&port, ","));
				strcpy(report_period, strsep(&port, ","));
				strcpy(collect_period, strsep(&port, ","));
			}
			if(atoi(is_collect) == 0)
				continue;

			tmp_time_array[tmp_time_array_cnt++] = atoi(report_period);
		}
	}

	qsort(tmp_time_array, tmp_time_array_cnt, sizeof(int), compare);

    for (int i = 0; i < tmp_time_array_cnt; i++) {
        if (i == 0 || tmp_time_array[i] != tmp_time_array[i - 1]) {
			unique_numbers[distinct_count++] = tmp_time_array[i];
        }
    }

	
	list_for_each_safe(p_list, p_q, &plc_list)
	{
		p_elm = list_entry(p_list, plc_t, chn_node);
		if(p_elm->devtyp != PLC_PQMTC)
			continue;
		
		plc_data_node_t *elm;
		struct list_head *list;
		struct list_head *q;

		list_for_each_safe(list, q, &p_elm->plc_data_list)
		{
			elm = list_entry(list, plc_data_node_t, node);
			for(int i = 0; i < distinct_count; i++)
			{
				if(unique_numbers[i] == elm->report_period)
				{
					array[report_period_t_cnt].period = elm->report_period;
					strcpy(array[report_period_t_cnt].devname,(p_elm->pqmtc_dev_node).devname);
					strcpy(array[report_period_t_cnt].dataname,elm->portid);
					report_period_t_cnt++;
				}
			}
		}

	}

/*	 SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d) 不同的数字数组个数：%d", __func__, __LINE__,distinct_count);
	 for(int i = 0; i < distinct_count; i++)
	{
		SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d) 不同的数字数组%d:%d", __func__, __LINE__,i+1,unique_numbers[i]);
	}

	SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d) 不同的上报结构体数组个数：%d", __func__, __LINE__,report_period_t_cnt);
	for(int i = 0; i < report_period_t_cnt; i++)
	{
		SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d) 不同的上报结构体数组%d:周期(%d) 设备名(%s) 数据名(%s)", __func__, __LINE__,i+1,array[i].period,array[i].devname,array[i].dataname);
	}*/
}

#endif
#ifdef HAVE_FG300
int control_flag;
#endif
#ifdef HAVE_FF3720200421ESEJ_R100
extern int post_pack( const char *host, int port, const char *page, int len, const char *content, char *data, const int mehtod );


#endif
unsigned char timebuf[64] = "";

int pack_ff_json_node_v25( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
			   unsigned char *datastr, unsigned char iv );


int pack_ff_json_node_V25( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
			   unsigned char *datastr, unsigned char iv );


#ifdef HAVE_FG300

int ff_fg300_Pack_Read_Data( ct_t *ct, unsigned char *portid, char *buf )
{
	ct_mqtt_t		*p = &ct->pa.mqtt_s;
	plc_t			*p_elm;
	struct list_head	*p_list;
	struct list_head	*p_q;

	/* unsigned char buf[1024*100] = ""; */
	int ret = 0, idx = 0;
#define MAXLEN 1024 * 99
	int i = 0, j = 0, nodecnt = 0, maxnode = p->maxnode;

	extern unsigned char timebuf[64];
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	int sret = 0, startpos = 0;

	char	*devcode;
	int	devpos = 0;

	list_for_each_safe( p_list, p_q, &plc_list )
	{
		p_elm = list_entry( p_list, plc_t, chn_node );

		if ( !(p_elm->bindcenter == 0 || p_elm->bindcenter == (ct->idx + 1) ) )
			continue;

		plc_data_node_t		*elm;
		struct list_head	*list;
		struct list_head	*q;

		list_for_each_safe( list, q, &p_elm->plc_data_list )
		{
			elm = list_entry( list, plc_data_node_t, node );
			if ( elm->rdwr == 2 )
				continue;
			if ( !strstr( portid, elm->portid ) )
				continue;
			numcmp_t	*np		= elm->numcmp;
			int		rpt_org_data	= 0;
			int		rpt_oper_data	= 0;
			mqtt_get_report_attribute( np, &rpt_org_data, &rpt_oper_data );
			for ( j = 0; j < elm->cnt; j++ )
			{
				char	dataname[DATA_ID_LEN]	= "";
				char	dataval[256]		= "";
				common_get_node_value( j, elm, dataname, dataval, 0 );
				if ( strcmp( portid, dataname ) )
					continue;
				if ( (nodecnt >= maxnode) || ret >= MAXLEN )
				{
					mqtt_ff_send_v25( ct, buf, ret );
					ret	= 0;
					nodecnt = 0;
					usleep( 200000 );
					memset( buf, 0, sizeof(buf) );
				}
				nodecnt++;
				char	dataid[64]	= "";
				char	oprval[32]	= "";

				if ( rpt_org_data )
				{
					ret += pack_ff_json_node_V25( buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv );
				}
				if ( rpt_oper_data )
				{
					if ( elm->cnt == 1 )
					{
						sprintf( dataid, "%s", np->dataid );
					}else {
						sprintf( dataid, "%s%d", np->dataid, j + 1 );
					}
					plc_mgmt_plc_val_compt( elm, dataval, oprval );
					ret += pack_ff_json_node_V25( buf + ret, elm->devaddr_str, elm->datatype, dataid, 0, oprval, elm->iv );
				}

				if ( elm->datatype == DATA_STRING )
				{
					break;
				}
				break;
			}
		}
	}

	return(ret);
}


void ff_get_messageid( ct_t *ct, char *buf )
{
	char		did[64]			= "";
	unsigned char	sendbuf[1024 * 100]	= "";
	memset( sendbuf, 0x00, sizeof(sendbuf) );
	int ret = 0;
	get_json_value_by_name( buf, "did", 0, did );
	if ( strlen( did ) == 0 )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "did no match\n" );
		goto ret_error;
	}

	if ( !nvram_match( "SN", did ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "did no match\n" );
		goto ret_error;
	}

	if ( !strstr( buf, "content" ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
		goto ret_error;
	}

	if ( strstr( buf, "ctime" ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
		goto ret_error;
	}

	char	*p1	= strstr( buf, "[" );
	char	*p2	= strstr( buf, "]" );

	if ( !(p1 && p2) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
		goto ret_error;
	}

	char *p = strstr( p1, "{" );
	while ( p = strstr( p, "{" ) )
	{
		char *pp = strstr( p, "}" );
		if ( !pp )
		{
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
			goto ret_error;
		}
		char tmpbuf[512] = "";
		strncpy( tmpbuf, p, pp - p + 1 );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "node:%s\n", tmpbuf );
		char	pid[64]		= "";
		char	addr[64]	= "";
		char	addrv[64]	= "";
		get_json_value_by_name( tmpbuf, "pid", 0, pid );
		get_json_value_by_name( tmpbuf, "\"addr\"", 0, addr );
		get_json_value_by_name( tmpbuf, "\"addrv\"", 0, addrv );
		p = pp;

		if ( !(strlen( pid ) && strlen( addr ) ) )
		{
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
			continue;
		}
		if ( plc_mgmt_plcid_match( pid ) )
		{
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "pid %s match", pid );
			nvram_set( "setpid", pid );
		}     else{
			DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "pid %s no match", pid );
			continue;
		}

		int f = 0;
#if !defined(HAVE_FG310) || defined(HAVE_FG320)
		if ( nvram_match( "io_in1_id", addr ) )
		{
			ret += pack_ff_json_node_v25( sendbuf + ret, "6", DATA_BIT, nvram_safe_get( "io_in1_id" ), get_gpio( 16 ), "", 0 );
		} else if ( nvram_match( "io_in2_id", addr ) )
		{
			ret += pack_ff_json_node_v25( sendbuf + ret, "6", DATA_BIT, nvram_safe_get( "io_in2_id" ), get_gpio( 15 ), "", 0 );
		} else if ( nvram_match( "io_in3_id", addr ) )
		{
			ret += pack_ff_json_node_v25( sendbuf + ret, "6", DATA_BIT, nvram_safe_get( "io_in3_id" ), get_gpio( 13 ), "", 0 );
		} else if ( nvram_match( "io_in4_id", addr ) )
		{
			ret += pack_ff_json_node_v25( sendbuf + ret, "6", DATA_BIT, nvram_safe_get( "io_in4_id" ), get_gpio( 22 ), "", 0 );
		}

		if ( nvram_match( "io_out1_id", addr ) )
		{
			if ( 1 == strlen( addrv ) )
			{
				set_gpio( 14, atoi( addrv ) );
				nvram_set( "io_do1", addrv );
				nvram_commit();
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 14, atoi( addrv ) );
			}
			ret += pack_ff_json_node_v25( sendbuf + ret, "6", DATA_BIT, nvram_safe_get( "io_out1_id" ), atoi( nvram_safe_get( "io_do1" ) ), "", 0 );

			f = 1;
		}
		if ( nvram_match( "io_out2_id", addr ) )
		{
			if ( 1 == strlen( addrv ) )
			{
				set_gpio( 17, atoi( addrv ) );
				nvram_set( "io_do2", addrv );
				nvram_commit();
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 17, atoi( addrv ) );
			}
			ret	+= pack_ff_json_node_v25( sendbuf + ret, "6", DATA_BIT, nvram_safe_get( "io_out2_id" ), atoi( nvram_safe_get( "io_do2" ) ), "", 0 );
			f	= 1;
		}
		if ( nvram_match( "relay1_id", addr ) )
		{
			if ( 1 == strlen( addrv ) )
			{
				set_gpio( 30, atoi( addrv ) );
				nvram_set( "io_do3", addrv );
				nvram_commit();
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 30, atoi( addrv ) );
			}
			ret	+= pack_ff_json_node_v25( sendbuf + ret, "6", DATA_BIT, nvram_safe_get( "relay1_id" ), atoi( nvram_safe_get( "io_do3" ) ), "", 0 );
			f	= 1;
		}
		if ( nvram_match( "relay2_id", addr ) )
		{
			if ( 1 == strlen( addrv ) )
			{
				set_gpio( 29, atoi( addrv ) );
				nvram_set( "io_do4", addrv );
				nvram_commit();
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 29, atoi( addrv ) );
			}
			ret	+= pack_ff_json_node_v25( sendbuf + ret, "6", DATA_BIT, nvram_safe_get( "relay2_id" ), atoi( nvram_safe_get( "io_do4" ) ), "", 0 );
			f	= 1;
		}
#endif

		if ( !strcmp( addr, "AC_OUT1" ) )
		{
			f = 1;
			if ( 1 == strlen( addrv ) )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set AC_OUT1 ,vlaue:%d", atoi( addrv ) );
				nvram_set( "ac_enabled1", addrv );
				nvram_set( "ac_dc_switch", "1" );
				nvram_commit();
			}
			ret += pack_ff_json_node_v25( sendbuf + ret, "6", DATA_STRING, "AC_OUT1", 0, nvram_safe_get( "ac_enabled1" ), 0 );
		}else if ( !strcmp( addr, "AC_OUT2" ) )
		{
			f = 1;
			if ( 1 == strlen( addrv ) )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set AC_OUT2 ,vlaue:%d", atoi( addrv ) );
				nvram_set( "ac_enabled2", addrv );
				nvram_set( "ac_dc_switch", "1" );
				nvram_commit();
			}
			ret += pack_ff_json_node_v25( sendbuf + ret, "6", DATA_STRING, "AC_OUT2", 0, nvram_safe_get( "ac_enabled2" ), 0 );
		}else if ( !strcmp( addr, "AC_OUT3" ) )
		{
			f = 1;
			if ( 1 == strlen( addrv ) )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set AC_OUT3 ,vlaue:%d", atoi( addrv ) );
				nvram_set( "ac_enabled3", addrv );
				nvram_set( "ac_dc_switch", "1" );
				nvram_commit();
			}
			ret += pack_ff_json_node_v25( sendbuf + ret, "6", DATA_STRING, "AC_OUT3", 0, nvram_safe_get( "ac_enabled3" ), 0 );
		}else if ( !strcmp( addr, "DC_OUT1" ) )
		{
			f = 1;
			if ( 1 == strlen( addrv ) )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set DC_OUT1 ,vlaue:%d", atoi( addrv ) );
				nvram_set( "dc_enabled1", addrv );
				nvram_set( "ac_dc_switch", "1" );
				nvram_commit();
			}
			ret += pack_ff_json_node_v25( sendbuf + ret, "6", DATA_STRING, "DC_OUT1", 0, nvram_safe_get( "dc_enabled1" ), 0 );
		}else if ( !strcmp( addr, "DC_OUT2" ) )
		{
			f = 1;
			if ( 1 == strlen( addrv ) )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set DC_OUT2 ,vlaue:%d", atoi( addrv ) );
				nvram_set( "dc_enabled2", addrv );
				nvram_set( "ac_dc_switch", "1" );
				nvram_commit();
			}
			ret += pack_ff_json_node_v25( sendbuf + ret, "6", DATA_STRING, "DC_OUT2", 0, nvram_safe_get( "dc_enabled2" ), 0 );
		}
		if ( 0 == strlen( addrv ) )
		{
			/*DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "ff_fg300_Pack_Read_Data is here======>"); */
			ret	+= ff_fg300_Pack_Read_Data( ct, addr, sendbuf + ret );
			f	= 1;
		}
		if ( !f )
		{
			if ( !writelist_insert( addr, addrv ) )
			{
				DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "mqtt set data fail" );
			}
		}
	}
	/*DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "sendbuf=[%d][%s]======>",ret,sendbuf); */
	if ( strlen( sendbuf ) > 0 )
	{
		mqtt_ff_send_v25( ct, sendbuf, ret );
	}
	control_flag = 1;
	return;

ret_error:
	control_flag = 0;
	return;
}


#endif


int set_gpio_val( char *dataname, char *dataval )
{
	int f = 0;

#ifdef HAVE_FG300
#if !defined(HAVE_FG310) || (defined(HAVE_FG310) && defined(HAVE_FG310_MJZH) )
	if ( nvram_match( "io_out1_id", dataname ) )
	{
		set_gpio( 14, atoi( dataval ) );
		nvram_set( "io_do1", dataval );
		nvram_commit();
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 14, atoi( dataval ) );
		f = 1;
	}
	if ( nvram_match( "io_out2_id", dataname ) )
	{
		set_gpio( 17, atoi( dataval ) );
		nvram_set( "io_do2", dataval );
		nvram_commit();
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 17, atoi( dataval ) );
		f = 1;
	}
	if ( nvram_match( "relay1_id", dataname ) )
	{
		set_gpio( 30, atoi( dataval ) );
		nvram_set( "io_do3", dataval );
		nvram_commit();
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 30, atoi( dataval ) );
		f = 1;
	}
	if ( nvram_match( "relay2_id", dataname ) )
	{
		set_gpio( 29, atoi( dataval ) );
		nvram_set( "io_do4", dataval );
		nvram_commit();
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 29, atoi( dataval ) );
		f = 1;
	}
#endif
	if ( !strcmp( dataname, "AC_OUT1" ) )
	{
		f = 1;
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set AC_OUT1 ,vlaue:%d", atoi( dataval ) );
		nvram_set( "ac_enabled1", dataval );
		nvram_set( "ac_dc_switch", "1" );
		 nvram_commit();
	}else if ( !strcmp( dataname, "AC_OUT2" ) )
	{
		f = 1;
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set AC_OUT2 ,vlaue:%d", atoi( dataval ) );
		nvram_set( "ac_enabled2", dataval );
		nvram_set( "ac_dc_switch", "1" );
		 nvram_commit();
	}else if ( !strcmp( dataname, "AC_OUT3" ) )
	{
		f = 1;
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set AC_OUT3 ,vlaue:%d", atoi( dataval ) );
		nvram_set( "ac_enabled3", dataval );
		nvram_set( "ac_dc_switch", "1" );
		 nvram_commit();
	}else if ( !strcmp( dataname, "DC_OUT1" ) )
	{
		f = 1;
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set DC_OUT1 ,vlaue:%d", atoi( dataval ) );
		nvram_set( "dc_enabled1", dataval );
		nvram_set( "ac_dc_switch", "1" );
		 nvram_commit();
	}else if ( !strcmp( dataname, "DC_OUT2" ) )
	{
		f = 1;
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set DC_OUT2 ,vlaue:%d", atoi( dataval ) );
		nvram_set( "dc_enabled2", dataval );
		nvram_set( "ac_dc_switch", "1" );
		 nvram_commit();
	}
#ifdef HAVE_FF34202004046WBY
	if ( nvram_match( "totaldataclean_command", dataname ) )
	{
		if ( 1 == atoi( dataval ) )
		{
			nvram_set( "chn1_dc_totalpower", "0" );
			nvram_set( "chn2_dc_totalpower", "0" );
			nvram_set( "chn1_totalpower", "0.000000" );
			nvram_set( "chn2_totalpower", "0.000000" );
			nvram_set( "chn3_totalpower", "0.000000" );
			nvram_commit();
			nvram_set( "clean_power_flag", "1" );
		}
	}
#endif

#else
#if defined(HAVE_ZM100) || defined(HAVE_FGD100_V1_1)
	if ( nvram_match( "io_out1_id", dataname ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 1, atoi( dataval ) );
		writelist_ack_intsert( dataname );

		if ( nvram_match( "io_out1", "1" ) )
		{
			nvram_set( "set_gpio_do_stat", "1" );
			nvram_set( "DO1", dataval );
			writelist_ack_set_val( dataname, 0 );
		}else {
			SMTGW_LOG( LOG_LEVEL_WARN, "gpio set %d not allow!!!", 1 );
			writelist_ack_set_val( dataname, 1 );
		}
		f = 1;
	}
	if ( nvram_match( "io_out2_id", dataname ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 2, atoi( dataval ) );
		writelist_ack_intsert( dataname );

		if ( nvram_match( "io_out2", "1" ) )
		{
			nvram_set( "set_gpio_do_stat", "1" );
			nvram_set( "DO2", dataval );
			writelist_ack_set_val( dataname, 0 );
		}else {
			SMTGW_LOG( LOG_LEVEL_WARN, "gpio set %d not allow!!!", 2 );
			writelist_ack_set_val( dataname, 1 );
		}
		f = 1;
	}
	if ( nvram_match( "io_out3_id", dataname ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 3, atoi( dataval ) );
		writelist_ack_intsert( dataname );

		if ( nvram_match( "io_out3", "1" ) )
		{
			nvram_set( "set_gpio_do_stat", "1" );
			nvram_set( "DO3", dataval );
			writelist_ack_set_val( dataname, 0 );
		}else {
			SMTGW_LOG( LOG_LEVEL_WARN, "gpio set %d not allow!!!", 3 );
			writelist_ack_set_val( dataname, 1 );
		}
		f = 1;
	}
	if ( nvram_match( "io_out4_id", dataname ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d,vlaue:%d", 4, atoi( dataval ) );
		writelist_ack_intsert( dataname );

		if ( nvram_match( "io_out4", "1" ) )
		{
			nvram_set( "set_gpio_do_stat", "1" );
			nvram_set( "DO4", dataval );
			writelist_ack_set_val( dataname, 0 );
		}else {
			SMTGW_LOG( LOG_LEVEL_WARN, "gpio set %d not allow!!!", 4 );
			writelist_ack_set_val( dataname, 1 );
		}
		f = 1;
	}
#else
	if ( nvram_match( "io_out3_id", dataname ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d ,vlaue:%d", DO0_GE1_TXD1_OUTPUT0, atoi( dataval ) );
		writelist_ack_intsert( dataname );
		if ( nvram_match( "io_out3", "1" ) )
		{
#ifdef HAVE_FF62511000508AE8
			/*DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"  smtgw ===  atoi(dataval)=%d  dataval=%s",atoi(dataval),dataval); */
			nvram_set( "io_out3_do", dataval );
#endif
			set_gpio( DO0_GE1_TXD1_OUTPUT0, atoi( dataval ) );
			writelist_ack_set_val( dataname, 0 );
		}else {
			SMTGW_LOG( LOG_LEVEL_WARN, "gpio set %d not allow!!!", DO0_GE1_TXD1_OUTPUT0 );
			writelist_ack_set_val( dataname, 1 );
		}
		f = 1;
	}
	if ( nvram_match( "relay_id", dataname ) )
	{
		writelist_ack_intsert( dataname );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "set gpio %d ,vlaue:%d", 21, atoi( dataval ) );
		if ( nvram_match( "io_out4", "1" ) )
		{
			set_gpio( 21, atoi( dataval ) );
#ifdef HAVE_FF62511000508AE8
			/*DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"  smtgw ===  dataval=%s ",dataval); */
			nvram_set( "io_out4_relay", dataval );
#endif
			writelist_ack_set_val( dataname, 0 );
		}else {
			SMTGW_LOG( LOG_LEVEL_WARN, "gpio set 21 not allow!!!" );
			writelist_ack_set_val( dataname, 1 );
		}
		f = 1;
	}
#endif
#endif
	return(f);
}


#ifdef HAVE_FF0120200404O7S0
void switch_sync_json_data( char *buf )
{
	/*
	 * char buf[256]="{\"SN\":\"FDC160804762\",\"DT\":\"1581579959\",\"MG\":[{\"P\":\"1\",\"T\":\"A31\",\"V\":\"50\"}]}";
	 * char buf[256]="{"sync": "1","utime": "2022/02/26 11:20:13","content": [{"addr": "DC_OUT1"}, {"addr": "DC_OUT2"}]}";
	 */

	if ( strstr( buf, "{\"sync\"" ) )
	{
		char	sync[64]	= "";
		char	timebuf[64]	= "";
		char	datebuf[32]	= "";
		char	hourbuf[32]	= "";
		get_json_value_by_name( buf, "sync", 0, sync );
		if ( strcmp( sync, "1" ) )
		{
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "sync no match" );
			return;
		}
		get_json_value_by_name( buf, "utime", 0, timebuf );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "timebuf=====[%s]", timebuf );
		const char	s[2] = " ";
		char		*token;
		char		*datetoken;
		char		*timetoken;
		token = strtok( timebuf, s );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "token1=====[%s]", token );
		strcpy( datebuf, token );
		token = strtok( NULL, s );
		strcpy( hourbuf, token );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "token2=====[%s]", token );
		char *token1 = strtok( datebuf, "/" );
		nvram_set( "school_year", token1 );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "token year=====[%s]", token1 );
		token1 = strtok( NULL, "/" );
		nvram_set( "school_month", token1 );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "token mon=====[%s]", token1 );
		token1 = strtok( NULL, "/" );
		nvram_set( "school_day", token1 );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "token day=====[%s]", token1 );
		char *token2 = strtok( hourbuf, ":" );
		nvram_set( "school_hour", token2 );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "token hour=====[%s]", token2 );
		token2 = strtok( NULL, ":" );
		nvram_set( "school_min", token2 );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "token min=====[%s]", token2 );
		token2 = strtok( NULL, ":" );
		nvram_set( "school_sec", token2 );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "token sec=====[%s]", token2 );

		nvram_set( "ntp_enable", "1" );
		nvram_commit();
	} else {
		char did[64] = "";
		if ( !strstr( buf, "{\"did\"" ) )
		{
			DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "pkg fmt err" );
#ifdef HAVE_FG300
			control_flag = 0;
#endif
			return;
		}

		char	*pid	= strstr( buf, "\"pid\"" );
		char	*addr	= strstr( buf, "\"addr\"" );
		if ( !pid )
		{
			DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "lost pid" );
#ifdef HAVE_FG300
			control_flag = 0;
#endif
			return;
		}
		if ( addr )
		{
			if ( pid - addr > 0 )
			{
				DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "pid  addr fmt err" );
#ifdef HAVE_FG300
				control_flag = 0;
#endif
				return;
			}
		}

		get_json_value_by_name( buf, "did", 0, did );
		if ( !nvram_match( "SN", did ) )
		{
			DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "did no match" );
#ifdef HAVE_FG300
			control_flag = 0;
#endif
			return;
		}

		char type[32] = "";
		get_json_value_by_name( buf, "type", 0, type );

		if ( strstr( buf, "ctime" ) )
		{
#ifdef HAVE_FG300
			control_flag = 0;
#endif
			return;
		}

		char *p0 = buf;

		char *p = strstr( p0, "pid" );

		while ( p )
		{
			char	dataname[DATA_ID_LEN]	= "";
			char	dataval[64]		= "";
			char	pid[32]			= "";

			get_json_value_by_name( p, "pid", 0, pid );
			if ( plc_mgmt_plcid_match( pid ) )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "pid %s match", pid );
				nvram_set( "setpid", pid );
			}else {
				DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "pid %s no match", pid );
				p	= strstr( p, "addrv" );
				p	+= strlen( "addrv" );
				p	= strstr( p, "pid" );
				continue;
			}

			get_json_value_by_name( p, "addr", 0, dataname );
			get_json_value_by_name( p, "addrv", 0, dataval );

			int f = 0;

			if ( nvram_match( "chn_en6", "1" ) )
			{
				f = set_gpio_val( dataname, dataval );
				if ( f )
				{
					p	= strstr( p, "addrv" );
					p	+= strlen( "addrv" );
					p	= strstr( p, "pid" );
					continue;
				}
			}

			if ( (!f) && strlen( dataname ) > 0 )
			{
				if ( !writelist_insert( dataname, dataval ) )
				{
					DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "mqtt set data fail" );
				}
				nvram_set( "batch_setup", "1" );
			}

			p	= strstr( p, "addrv" );
			p	+= strlen( "addrv" );
			p	= strstr( p, "pid" );
		}

#ifdef HAVE_FG300
		control_flag = 1;
#endif
	}
}


#endif

#ifdef HAVE_FF4120230328CHHR

int FF4120230328CHHR_json_head_v25( unsigned char *buf, ct_t *ct )
{
	int idx = 0, ret = 0;

	ct_mqtt_t *p = &ct->pa.mqtt_s;

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"macAddress\":\"%s\",", nvram_safe_get( "et0macaddr" ) );
	char projectId[64] = "";
	sprintf( projectId, "projectId%s", nvram_safe_get( "datasvrchn" ) );
	ret += sprintf( buf + ret, "\"projectId\":\"%s\",", nvram_safe_get( projectId ) );
#if defined(HAVE_FF4120230328CHHR_PRINT_TIME)
	ret += sprintf( buf + ret, "\"ClientID\":\"%s\",", p->clientid );
	time_t		timep;
	struct tm	*pt;
	char		timestamp[64] = "";
	time( &timep );
	pt = gmtime( &timep );
	/*         pt->tm_hour+= 8;// hour+8 */
	sprintf( timestamp, "%04d%02d%02d%02d%02d%02d", pt->tm_year + 1900, pt->tm_mon + 1, pt->tm_mday, pt->tm_hour, pt->tm_min, pt->tm_sec );

	/*      APP_TRACE("[%s] [%s] [%d]  qqqq timestamp=%s",__FILE__,__func__,__LINE__,timestamp); */
	ret += sprintf( buf + ret, "\"time\":\"%s\",", timestamp );
#endif
	return ret;
}


int FF4120230328CHHR_history_json_head_v25( unsigned char *buf, ct_t *ct, char *time_buf )
{
	int	year, month, day, hour, minter, second;
	int	idx = 0, ret = 0;

	ct_mqtt_t *p = &ct->pa.mqtt_s;

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"macAddress\":\"%s\",", nvram_safe_get( "et0macaddr" ) );
	char projectId[64] = "";
	sprintf( projectId, "projectId%s", nvram_safe_get( "datasvrchn" ) );
	ret += sprintf( buf + ret, "\"projectId\":\"%s\",", nvram_safe_get( projectId ) );
#if defined(HAVE_FF4120230328CHHR_PRINT_TIME)
	ret += sprintf( buf + ret, "\"ClientID\":\"%s\",", p->clientid );
	time_t		timep;
	struct tm	*pt;
	char		timestamp[64] = "";
	time( &timep );
	pt = gmtime( &timep );
	/*         pt->tm_hour+= 8;// hour+8 */
/*	sprintf(timestamp, "%04d%02d%02d%02d%02d%02d", pt->tm_year + 1900, pt->tm_mon + 1, pt->tm_mday, pt->tm_hour, pt->tm_min, pt->tm_sec); */

	/*      APP_TRACE("[%s] [%s] [%d]  qqqq timestamp=%s",__FILE__,__func__,__LINE__,timestamp); */

	sscanf( time_buf, "%4d/%2d/%2d %2d:%2d:%2d", &year, &month, &day, &hour, &minter, &second );
	sprintf( timestamp, "%04d%02d%02d%02d%02d%02d", year, month, day, hour, minter, second );
/* APP_TRACE("[%s] [%s] [%d]  qqqq timestamp=%s",__FILE__,__func__,__LINE__,timestamp); */

	ret += sprintf( buf + ret, "\"time\":\"%s\",", timestamp );
#endif
	return ret;
}


int FF4120230328CHHR_json_tail_v25( unsigned char *buf )
{
	int ret = 0;
	ret += sprintf(buf, "}");
	return ret;
}


int FF4120230328CHHR_mqtt_ff_send_v25( ct_t *ct, char *buf, int len )
{
	unsigned char	senduf[1024 * 101]	= "";
	ct_mqtt_t	*p			= &ct->pa.mqtt_s;
	int		ret			= FF4120230328CHHR_json_head_v25( senduf, ct );
	memcpy( senduf + ret, buf, len );
	ret += len;
	ret--;
	ret += FF4120230328CHHR_json_tail_v25( senduf + ret );

	SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s]==>len:%d, topic:%s", __func__, ret, p->pubtopic );
	PRINT_APP_TRACE( senduf, ret );

	char connstat[32] = "";
	sprintf( connstat, "connstat%d", ct->idx + 1 );
	if ( 0 == atoi( nvram_safe_get( connstat ) ) )
	{
		if ( p->datastore == 1 )
		{
			common_history_msg_store( ct, senduf );
		}
	}else {
		mosquitto_publish( p->mosq, NULL, p->pubtopic, ret, senduf, 1, false );
	}
}


int FF4120230328CHHR_pack_ff_json_node_V25( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
					    unsigned char *datastr, unsigned char iv )
{
	int ret_len = 0;
	ret_len += sprintf( buf, "\"%s\":\"%s\",", data_addr, iv ? "" : datastr );
	return(ret_len);
}


void FF4120230328CHHR_Pack_Report_Data_V25( ct_t *ct )
{
	ct_mqtt_t		*p = &ct->pa.mqtt_s;
	plc_t			*p_elm;
	struct list_head	*p_list;
	struct list_head	*p_q;

	unsigned char	buf[1024 * 100] = "";
	int		ret = 0, idx = 0;
#define MAXLEN 1024 * 99
	int i = 0, j = 0, nodecnt = 0, maxnode = p->maxnode;

	extern unsigned char timebuf[64];
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	int sret = 0, startpos = 0;

	char	*devcode;
	int	devpos = 0;

	list_for_each_safe( p_list, p_q, &plc_list )
	{
		p_elm = list_entry( p_list, plc_t, chn_node );

		if ( !(p_elm->bindcenter == 0 || p_elm->bindcenter == (ct->idx + 1) ) )
			continue;

		plc_data_node_t		*elm;
		struct list_head	*list;
		struct list_head	*q;

		list_for_each_safe( list, q, &p_elm->plc_data_list )
		{
			elm = list_entry( list, plc_data_node_t, node );

			if ( elm->rdwr == 2 )
				continue;
			for ( j = 0; j < elm->cnt; j++ )
			{
				char	dataname[DATA_ID_LEN]	= "";
				char	dataval[256]		= "";
				common_get_node_value( j, elm, dataname, dataval, 0 );
				if ( (nodecnt >= maxnode) || ret >= MAXLEN )
				{
					FF4120230328CHHR_mqtt_ff_send_v25( ct, buf, ret );
					ret	= 0;
					nodecnt = 0;
					usleep( 200000 );
					memset( buf, 0, sizeof(buf) );
				}
				nodecnt++;
				numcmp_t *np = elm->numcmp;
				if ( np )
				{
					char	dataid[64]	= "";
					char	plcval[32]	= "";
					char	outval[32]	= "";

					if ( np->plcrpt )
					{
						ret += FF4120230328CHHR_pack_ff_json_node_V25( buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv );
					}

					if ( elm->cnt == 1 )
					{
						sprintf( dataid, "%s", np->dataid );
					}else {
						sprintf( dataid, "%s%d", np->dataid, j + 1 );
					}

					plc_mgmt_plc_val_compt( elm, dataval, outval );
					ret += FF4120230328CHHR_pack_ff_json_node_V25( buf + ret, elm->devaddr_str, DATA_STRING, dataid, 0, outval, elm->iv );
				}else {
					ret += FF4120230328CHHR_pack_ff_json_node_V25( buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv );
				}
				if ( elm->datatype == DATA_STRING || elm->datatype == DATA_STRING_CHAR )
				{
					break;
				}
			}
		}
	}
	if ( nvram_match( "chn_en6", "1" ) && nvram_match( "ioaplpro", "0" ) )
	{
		int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
		if ( bindcenter == 0 || bindcenter == (ct->idx + 1) )
		{
			if ( nvram_match( "io_in1", "1" ) )
			{
				unsigned char di1[8] = "";
				sprintf( di1, "%d", get_gpio( 17 ) );
				ret += FF4120230328CHHR_pack_ff_json_node_V25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in1_id" ), 0, di1, 0 );
			}
			if ( nvram_match( "io_in2", "1" ) )
			{
				unsigned char di2[8] = "";
				sprintf( di2, "%d", get_gpio( 29 ) );
				ret += FF4120230328CHHR_pack_ff_json_node_V25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in2_id" ), 0, di2, 0 );
			}
		}
	}
	if ( strlen( buf ) > 0 )
	{
		FF4120230328CHHR_mqtt_ff_send_v25( ct, buf, ret );
	}
}


int FF4120230328CHHR_history_msg_send( ct_t *ct, char *data, int len )
{
	unsigned char	sendbuf[1024 * 101]	= "";
	char		data_buf[1024 * 10]	= "";
/*	APP_TRACE("[%s] [%s] [%d]  qqqq data=%s",__FILE__,__func__,__LINE__,data); */
	cJSON	*root = cJSON_Parse( data );
	int	ret;
	if ( root == NULL )
	{
		APP_TRACE( "[%s][%s][%d]Error before: [%s]\n", __FILE__, __FUNCTION__, __LINE__, cJSON_GetErrorPtr() );
		return;
	}else  {
		cJSON	*addr	= cJSON_GetObjectItem( root, "addr" );
		cJSON	*addrv	= cJSON_GetObjectItem( root, "addrv" );
		cJSON	*ctime	= cJSON_GetObjectItem( root, "ctime" );
		sprintf( data_buf, "\"%s\":\"%s\",", addr->valuestring, addrv->valuestring );
/*		APP_TRACE("[%s] [%s] [%d]  qqqq data_buf=%s  ctime=%s",__FILE__,__func__,__LINE__,data_buf,ctime->valuestring); */
		ret = FF4120230328CHHR_history_json_head_v25( sendbuf, ct, ctime->valuestring );
	}
	memcpy( sendbuf + ret, data_buf, strlen( data_buf ) );
	ret += strlen( data_buf );
	ret--;
	ret += FF4120230328CHHR_json_tail_v25( sendbuf + ret );

	SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s]==>len:%d", __func__, ret );
	PRINT_APP_TRACE( sendbuf, ret );
/*	APP_TRACE("[%s] [%s] [%d]  qqqq sendbuf=%s",__FILE__,__func__,__LINE__,sendbuf); */
	history_send_buffer_add( ct, sendbuf, ret );
}


void FF4120230328CHHR_history_data_report( ct_t *ct, char *msg, int len )
{
	FF4120230328CHHR_mqtt_ff_send_v25( ct, msg, len );
}


#endif


#ifdef HAVE_FF9020210511VNRB_FG100
char	messageId_send[512]	= "";
char	addr_send[128]		= "";
void get_messageid( unsigned char *recvbuf )
{
	cJSON* root = cJSON_Parse( recvbuf );
	if ( root == NULL )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "Error before: [%s]\n", cJSON_GetErrorPtr() );
		return;
	}else  {
		cJSON	* messageId	= cJSON_GetObjectItem( root, "messageId" );
		cJSON	* content	= cJSON_GetObjectItem( root, "content" );
		/*DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL," messageId=%s  ",messageId->valuestring); */
		memset( messageId_send, 0, strlen( messageId_send ) );
		sprintf( messageId_send, "%s", messageId->valuestring );
		int node = cJSON_GetArraySize( content );
		if ( node > 0 )
		{
			DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "toponode = %d\n", node );
			for ( int i = 0; i < node; i++ )
			{
				cJSON	* msg	= cJSON_GetArrayItem( content, i );
				cJSON	* addr	= cJSON_GetObjectItem( msg, "addr" );
				if ( addr == NULL || addr->type != cJSON_String )
				{
					DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "this node addr is NULL!\n" );
				}else {
					DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, " \addr - %s\n", addr->valuestring );
					memset( addr_send, 0, strlen( addr_send ) );
					sprintf( addr_send, "%s", addr->valuestring );
				}
			}
		}
		/*nvram_set("messageId",messageId->valuestring); */
	}
	/*char *msg = cJSON_Print(root); */
}


#endif
#ifdef HAVE_FF2620220721BP5V
#define ATTR_MAX_COUNT 20

struct sub_msg_s
{
	char	msgid[128];
	char	method[128];
	char	ts[128];
	int	sharding;
	/* char payload_attr[ATTR_MAX_COUNT][128]; */
	char	product_code[128];
	char	device_code[128];
	char	payload_str[228];

	int	chn;
	char	slave_addr[128];
	void	(*func)( ct_t *ct, struct sub_msg_s *msg );
};
typedef struct sub_msg_s sub_msg_t;

struct method_handle
{
	char	method[128];
	void	(*handle)( struct sub_msg_s );
};

static char msg_type[128] = "";

static char meta_key[9][128] = {
	"iot.props.report.period.seconds",
	"iot.props.report.serverip",
	"iot.device.manufacturer.name",
	"iot.device.manufacture.date",
	"iot.device.memory.size",
	"iot.device.name",
	"iot.device.model",
	"iot.project.name",
	"iot.device.active.date"
};

int FF2620220721BP5V_plc_cmd_write( struct sub_msg_s *msg )
{
	plc_t			*elm;
	struct list_head	*list;
	struct list_head	*q;

	list_for_each_safe( list, q, &plc_list )
	{
		elm = list_entry( list, plc_t, chn_node );

		if ( msg->chn != elm->chn )
			continue;

		int chn = elm->chn;
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [FF2620220721BP5V_plc_cmd_write] chn%d\n", chn );

		cmd_write_param_t	wp;
		plc_fun_routine_t	*plc = plc_mgmt_get_map( elm->devtyp );
		if ( (!plc) && (!plc->plc_write) )
		{
			SMTGW_LOG( LOG_LEVEL_ERR, "[st] [FF2620220721BP5V_plc_cmd_write] PLC Write func no found!!!" );
			return;
		}
		int webwritelen = strlen( nvram_safe_get( "plc_write" ) );

		if ( nvram_match( "batch_setup", "1" ) || (webwritelen > 0) )
		{
			SMTGW_LOG( LOG_LEVEL_DEBUG, "[st] [FF2620220721BP5V_plc_cmd_write] (885)" );
		}else {
			return;
		}

		if ( webwritelen > 0 )
		{
			char	devaddr[20]	= "";
			char	startaddr[20]	= "";
			char	addrtype[32]	= "";
			char	addrindex[24]	= "";
			char	datatype[10]	= "";
			char	dataval[64]	= "";

			if ( plc_mgmt_write_match( elm, devaddr, datatype, addrtype, addrindex, startaddr, dataval ) )
			{
				if ( (elm->devtyp >= PLC_INVANCE_H1UH2U_RTU) && (elm->devtyp <= PLC_INVANCE_H5U_TCP) )
				{
					char tmp[32] = "";
					strcpy( tmp, addrtype );
					memset( addrtype, 0, sizeof(addrtype) );
					inovance_reg_switch( atoi( datatype ), tmp, addrtype );
				}

				plc_mgmt_set_write_param( &wp, atoi( datatype ), devaddr, addrtype, addrindex, startaddr, "webportid", dataval, "1" );
				if ( plc->plc_write( elm, &wp ) )
				{
					nvram_set( "plc_write_ret", "1" );
				}else {
					nvram_set( "plc_write_ret", "0" );
				}

				nvram_unset( "plc_write" );
			}
		}

		char	word[256] = "";
		char	*next;
		char	wordlist[CMDMAXLEN] = "";
		common_get_point_table( elm, wordlist, sizeof(wordlist) );

		foreach( word, wordlist, next )
		{
			char	*port			= word;
			char	devaddr[20]		= "";
			char	startaddr[20]		= "";
			char	addrtype[32]		= "";
			char	datatype[10]		= "";
			char	rdwr[10]		= "";
			char	portid[DATA_ID_LEN]	= "";
			char	datanum[24]		= "";
			char	addrindex[24]		= "";

			SMTGW_LOG( LOG_LEVEL_ERR, "[st] [FF2620220721BP5V_plc_cmd_write] port:%s ", port );

			if ( elm->devtyp == PLC_MDBS_RTU || elm->devtyp == PLC_MDBS_TCP || elm->devtyp == PLC_MDBS_ASCII )
			{
				strcpy( devaddr, strsep( &port, "," ) );
				strcpy( addrtype, strsep( &port, "," ) );
				strcpy( startaddr, strsep( &port, "," ) );
				strcpy( datanum, strsep( &port, "," ) );
				strcpy( datatype, strsep( &port, "," ) );
				strcpy( portid, strsep( &port, "," ) );
			}else {
				strcpy( devaddr, strsep( &port, "," ) );
				strcpy( datatype, strsep( &port, "," ) );
				strcpy( addrtype, strsep( &port, "," ) );
				if ( elm->devtyp == PLC_TM200 || elm->devtyp == PLC_TM200_TCP )
				{
					if ( atoi( datatype ) )
					{
						strcpy( addrtype, "5" );
					}
				}
				if ( elm->devtyp == PLC_S7_300_MPI || elm->devtyp == PLC_S7_300_TCP || elm->devtyp == PLC_S7_SMT200 || elm->devtyp == PLC_S7_SMT200_TCP || elm->devtyp == PLC_S7_1200 )
				{
					strcpy( addrindex, strsep( &port, "," ) );
				}
				if ( (elm->devtyp >= PLC_INVANCE_H1UH2U_RTU) && (elm->devtyp <= PLC_INVANCE_H5U_TCP) )
				{
					char tmp[32] = "";
					strcpy( tmp, addrtype );
					memset( addrtype, 0, sizeof(addrtype) );
					inovance_reg_switch( atoi( datatype ), tmp, addrtype );
				}
				strcpy( startaddr, strsep( &port, "," ) ); /*??~{o?=o?=~}?~{o?=o?=~}??~{o?=o?=~} */
				strcpy( rdwr, strsep( &port, "," ) );
				/* if(atoi(rdwr)==1) continue; */
				strcpy( datanum, strsep( &port, "," ) );
				strcpy( portid, strsep( &port, "," ) );
			}

			int	index	= 0;
			int	dp	= atoi( datatype );

			if ( nvram_match( "batch_setup", "1" ) )
			{
				char	dataval[64]	= "";
				int	datp		= atoi( datatype );
				{
					/* SMTGW_APP_TRACE("[%s][%s][%d]\n", __FILE__, __FUNCTION__, __LINE__); */
					if ( index > 0 )
					{
						int data_addr;
						if ( datp == DATA_UINT32 || datp == DATA_INT32 || datp == DATA_FLOAT )
						{
							if ( elm->uint16_width == 1 )
							{
								data_addr = atoi( startaddr ) + (index - 1) * 4;
							}else {
								data_addr = atoi( startaddr ) + (index - 1) * 2;
							}
						}else if ( datp == DATA_BIT )
						{
							data_addr = atoi( startaddr ) + (index - 1);
						}else {
							if ( elm->uint16_width == 1 )
							{
								data_addr = atoi( startaddr ) + (index - 1) * 2;
							}else {
								data_addr = atoi( startaddr ) + (index - 1);
							}
						}

						sprintf( startaddr, "%d", data_addr );
						char idx[20] = "";
						sprintf( idx, "%d", index );
						strcat( portid, idx );
					}

					if ( atoi( rdwr ) == 1 )
					{
						SMTGW_LOG( LOG_LEVEL_ERR, "portid %s match, but no allow write!!!!", portid );
						writelist_ack_set_val( portid, 1 );
					}else {
						SMTGW_LOG( LOG_LEVEL_NORMAL, "portid %s match", portid );
						char nvram_str[128] = "";
						sprintf( nvram_str, "%d PLCSET %s %s %s %s %s", chn, devaddr, datatype, addrtype, startaddr, dataval );
						SMTGW_LOG( LOG_LEVEL_NORMAL, "str set:%s", nvram_str );

						plc_mgmt_set_write_param( &wp, atoi( datatype ), devaddr, addrtype, addrindex, startaddr, portid, dataval, datanum );
						int ret = plc->plc_write( elm, &wp );
						writelist_ack_set_val( portid, ret ? 0 : 1 );
						return(ret);
					}
				}
			}else {
				continue;
			}
		}
	}

	return(0);
}


int FF2620220721BP5V_event_mqtt_ff_send_v25( ct_t *ct, char *buf, int len )
{
	unsigned char	senduf[1024 * 101]	= "";
	ct_mqtt_t	*p			= &ct->pa.mqtt_s;
	int		ret			= FF2620220721BP5V_pack_ff_json_head_v25( senduf, ct, 6 );
	/* ret += sprintf(senduf + ret, "}"); */
	memcpy( senduf + ret, buf, len );
	ret	+= len;
	ret	+= sprintf( senduf + ret, "}" );

	PRINT_APP_TRACE( senduf, ret );
	char connstat[32] = "";
	sprintf( connstat, "connstat%d", ct->idx + 1 );
	if ( 0 == atoi( nvram_safe_get( connstat ) ) )
	{
		if ( p->datastore == 1 )
		{
			common_history_msg_store( ct, senduf );
		}
	}else {
		mosquitto_publish( p->mosq, NULL, p->pubtopic, ret, senduf, 1, false );
	}
}


void FF2620220721BP5V_plc_cmd_read( struct sub_msg_s *msg )
{
	plc_t			*elm;
	struct list_head	*list;
	struct list_head	*q;

	list_for_each_safe( list, q, &plc_list )
	{
		elm = list_entry( list, plc_t, chn_node );

		if ( msg->chn != elm->chn )
			continue;

		int chn = elm->chn;
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [FF2620220721BP5V_plc_cmd_read] chn%d\n", chn );

		plc_fun_routine_t *plc = plc_mgmt_get_map( elm->devtyp );
		if ( !plc )
		{
			SMTGW_LOG( LOG_LEVEL_ERR, "[st][FF2620220721BP5V_plc_cmd_read]PLC UNKNOWN" );
			/* sleep(30); */
			return;
		}else {
			SMTGW_LOG( LOG_LEVEL_NORMAL, "[st][FF2620220721BP5V_plc_cmd_read] start %s services", plc->plctype_str );
		}

		if ( plc->plc_read )
		{
			FF2620220721BP5V_cmd_node_read( elm, plc, msg->slave_addr );
		}
	}
}


int sub_dev_chn_match( struct sub_msg_s *msg )
{
	int plc_chn_num = atoi( nvram_safe_get( "chnlistcnt" ) );
	for ( int i = 0; i < plc_chn_num; i++ )
	{
		char en[32] = "";
		sprintf( en, "chn_en%d", i + 1 );
		if ( !nvram_match( en, "1" ) )
			continue;

		char	subdev_cnt[32]		= "";
		char	subdev_list[128]	= "";
		sprintf( subdev_list, "hainay_subdev_list%d", i + 1 );

		char *list_str = NULL;
		list_str = nvram_get( subdev_list );
		if ( list_str == NULL || strlen( list_str ) == 0 )
			continue;

		char	word[256] = "";
		char	*next, *wordlist;
		char	arglist[256] = "";

		strcpy( arglist, list_str );

		wordlist = arglist;

		char	tmp_product_id[128]	= "";
		char	tmp_device_id[128]	= "";
		char	tmp_addr[128]		= "";
		foreach( word, wordlist, next )
		{
			char *port = word;
			strcpy( tmp_addr, strsep( &port, "," ) );
			strcpy( tmp_product_id, strsep( &port, "," ) );
			strcpy( tmp_device_id, strsep( &port, "," ) );

			if ( strcmp( tmp_product_id, msg->product_code ) == 0 && strcmp( tmp_device_id, msg->device_code ) == 0 )
			{
				msg->chn = i + 1;
				strcpy( msg->slave_addr, tmp_addr );
				SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [sub_dev_chn_match] chn:%d addr:%s", msg->chn, msg->slave_addr );
				return(1);
			}
		}
	}
	return(0);
}


void func_prop_read( ct_t *ct, struct sub_msg_s *msg )
{
	SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_prop_read] method:%s\n payload:%s", msg->method, msg->payload_str );

	char tmp[127] = "";
	sprintf( tmp, "{\"payload\":%s}", msg->payload_str );
	cJSON *root = cJSON_Parse( tmp );
	/*
	 * if(!cJSON_IsArray(root))
	 * {
	 * 	SMTGW_LOG(LOG_LEVEL_ERR, "[st] [func_prop_read] payload fmt error");
	 * 	return;
	 * }
	 */

	char	attr[20][20];
	int	array_size;
	cJSON	*item;
	cJSON	*payload_array = cJSON_GetObjectItem( root, "payload" );
	if ( payload_array != NULL )
	{
		array_size = cJSON_GetArraySize( payload_array );
		for ( int i = 0; i < array_size; i++ )
		{
			item = cJSON_GetArrayItem( payload_array, i );
			if ( item != NULL && item->type == cJSON_String )
			{
				strcpy( attr[i], item->valuestring );
				SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_prop_read] attr[%d]:%s", i, attr[i] );
			}
		}
	}

	if ( !sub_dev_chn_match( msg ) )
		return;

	FF2620220721BP5V_plc_cmd_read( msg );
	FF2620220721BP5V_report_msg_v25( ct, msg, attr, array_size );
}


void func_prop_write( ct_t *ct, struct sub_msg_s *msg )
{
	SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_prop_write] method:%s\n payload:%s", msg->method, msg->payload_str );
	char tmp[127] = "";
	sprintf( tmp, "{\"payload\":%s}", msg->payload_str );
	cJSON *root = cJSON_Parse( tmp );
	/*
	 * if(!cJSON_IsArray(root))
	 * {
	 * 	SMTGW_LOG(LOG_LEVEL_ERR, "[st] [func_prop_read] payload fmt error");
	 * 	return;
	 * }
	 */

	char	attr[20][20];
	char	attr_value[20][20];
	int	array_size;
	cJSON	*item;
	cJSON	*payload_array = cJSON_GetObjectItem( root, "payload" );
	if ( payload_array != NULL )
	{
		array_size = cJSON_GetArraySize( payload_array );
		for ( int i = 0; i < array_size; i++ )
		{
			item = cJSON_GetArrayItem( payload_array, i );
			if ( item != NULL && item->type == cJSON_Number )
			{
				strcpy( attr[i], item->string );
				double tmp;
				tmp	= item->valuedouble;
				tmp	= tmp - (int) tmp;
				if ( tmp != 0 )
					sprintf( attr_value[i], "%lf", item->valuedouble );
				else
					sprintf( attr_value[i], "%d", item->valueint );
				/* strcpy(attr_value[i], item->number); */
				SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_prop_write] %s:%s", attr[i], attr_value[i] );
			}else {
				return;
			}
		}
	}

	if ( !sub_dev_chn_match( msg ) )
		return;
	if ( plc_mgmt_plcid_match( msg->slave_addr ) )
	{
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_prop_write] slave_addr %s match", msg->slave_addr );
		nvram_set( "setpid", msg->slave_addr );
	}else {
		SMTGW_LOG( LOG_LEVEL_ERR, "[st] [func_prop_write] error :slave_addr %s no match", msg->slave_addr );
		return;
	}
	for ( int i = 0; i < array_size; i++ )
	{
		if ( !writelist_insert( attr[i], attr_value[i] ) )
		{
			strcpy( attr_value[i], "false" );
			SMTGW_LOG( LOG_LEVEL_ERR, "[st] [func_prop_write] mqtt set data fail" );
		}else {
			strcpy( attr_value[i], "true" );
		}
		/*
		 * int Rt = set_meta_date(ct->svrchn, meta_key[j], attr_value[j]);
		 * SMTGW_LOG(LOG_LEVEL_NORMAL, "[st] [func_meta_write] meta_key:%s attr_value:%s", meta_key[j], attr_value[j]);
		 * if (Rt)
		 * 	strcpy(attr_value[j], "false");
		 * else
		 * 	strcpy(attr_value[j], "true");
		 */
	}

	FF2620220721BP5V_plc_cmd_write( msg );

	int		ret		= 0;
	unsigned char	timebuf[64]	= "";
	char		buf[1024]	= "";
	ct_mqtt_t	*p		= &ct->pa.mqtt_s;
	GetTimeStamp( timebuf, 0x94 );

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"msgId\":\"%s\",", msg->msgid );
	ret	+= sprintf( buf + ret, "\"ts\":\"%s\",", timebuf );
	ret	+= sprintf( buf + ret, "\"method\":\"%s.reply\",", msg_type );
	ret	+= sprintf( buf + ret, "\"payload\":{" );
	for ( int i = 0; i < array_size; i++ )
	{
		ret += sprintf( buf + ret, "\"%s\":%s,", attr[i], attr_value[i] );
	}
	ret--;
	ret += sprintf( buf + ret, "}}" );
	SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_prop_write] sendbuf:%s", buf );
	mosquitto_publish( p->mosq, NULL, p->pubtopic, ret, buf, 1, false );
	strcpy( msg_type, "" );
}


void func_invoke( ct_t *ct, struct sub_msg_s *msg )
{
	SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_invoke] method:%s\n payload:%s", msg->method, msg->payload_str );
}


int set_meta_date( int chn, const char *key, const char *value )
{
	SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [set_meta_date] key:%s,value:%s", key, value );
	if ( strcmp( key, "iot.props.report.period.seconds" ) == 0 )
	{
		char keep_alive[4] = "";
		sprintf( keep_alive, "mqtt_keepalive%d", chn );
		nvram_set( keep_alive, value );
	}
	if ( strcmp( key, "iot.props.report.serverip" ) == 0 )
	{
		char tmp_value[20] = "";
		strcpy( tmp_value, value );
		char	ser_remoteip[4]		= "";
		char	ser_remoteport[4]	= "";
		sprintf( ser_remoteip, "ser_remoteip%d", chn );
		sprintf( ser_remoteport, "ser_remoteport%d", chn );
		nvram_set( ser_remoteip, strsep( &tmp_value, ":" ) );
		nvram_set( ser_remoteport, tmp_value );
	}
	if ( strcmp( key, "iot.device.manufacturer.name" ) == 0 )
	{
		return(1);
	}
	if ( strcmp( key, "iot.device.manufacture.date" ) == 0 )
	{
		return(1);
	}
	if ( strcmp( key, "iot.device.memory.size" ) == 0 )
	{
		return(1);
	}
	if ( strcmp( key, "iot.device.name" ) == 0 )
	{
		nvram_set( "device_name", value );
	}
	if ( strcmp( key, "iot.device.model" ) == 0 )
	{
		return(1);
	}
	if ( strcmp( key, "iot.project.name" ) == 0 )
	{
		nvram_set( "project_name", value );
	}
	if ( strcmp( key, "iot.device.active.date" ) == 0 )
	{
		nvram_set( "active_date", value );
	}
	return(0);
}


void get_meta_date( int chn, const char *key, char *value )
{
	if ( strcmp( key, "iot.props.report.period.seconds" ) == 0 )
	{
		char keep_alive[28] = "";
		sprintf( keep_alive, "mqtt_keepalive%d", chn );
		strcpy( value, nvram_get( keep_alive ) );
	}
	if ( strcmp( key, "iot.props.report.serverip" ) == 0 )
	{
		char	ser_remoteip[28]	= "";
		char	ser_remoteport[28]	= "";
		sprintf( ser_remoteip, "ser_remoteip%d", chn );
		sprintf( ser_remoteport, "ser_remoteport%d", chn );
		sprintf( value, "%s:%s", nvram_get( ser_remoteip ), nvram_get( ser_remoteport ) );
	}
	if ( strcmp( key, "iot.device.manufacturer.name" ) == 0 )
	{
		strcpy( value, nvram_default_get( "manufacurer_name", "Four-Faith" ) );
	}
	if ( strcmp( key, "iot.device.manufacture.date" ) == 0 )
	{
		char	date_str[128]	= "";
		char	tmp[30]		= "";
		strcpy( date_str, nvram_get( "softver" ) );
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [get_meta_date] softver:%s,date_str:%s", nvram_get( "softver" ), date_str );
		char	*left	= strchr( date_str, '(' );
		char	*right	= strrchr( date_str, ')' );
		/* strsep((char **)&date_str, "("); */

		if ( left != NULL && right != NULL )
		{
			int	len = right - left - 1;
			char	sub[len + 1];
			strncpy( sub, left + 1, len );
			sub[len] = '\0';
			SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [get_meta_date] sub:%s", sub );
			strcpy( value, sub );
		}
	}
	if ( strcmp( key, "iot.device.memory.size" ) == 0 )
	{
		FILE	*fp;
		char	buffer[30];
		fp = popen( "cat /proc/meminfo | grep MemFree | awk '{print $2}'", "r" );
		if ( fp == NULL )
		{
			SMTGW_LOG( LOG_LEVEL_ERR, "[st] [get_meta_date] popen error" );
			return;
		}
		while ( fgets( buffer, sizeof(buffer), fp ) != NULL )
		{
			SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [get_meta_date] memfree:%s kb", buffer );
		}
		int mem = atoi( buffer ) * 1000;
		sprintf( buffer, "%d", mem );
		strcpy( value, buffer );
		pclose( fp );
	}
	if ( strcmp( key, "iot.device.name" ) == 0 )
	{
		strcpy( value, nvram_default_get( "device_name", "Four-Faith" ) );
	}
	if ( strcmp( key, "iot.device.model" ) == 0 )
	{
		strcpy( value, nvram_get( "solfware_ver" ) );
	}
	if ( strcmp( key, "iot.project.name" ) == 0 )
	{
		strcpy( value, nvram_default_get( "project_name", "" ) );
	}
	if ( strcmp( key, "iot.device.active.date" ) == 0 )
	{
		strcpy( value, nvram_default_get( "active_date", "" ) );
	}
}


void func_meta_read( ct_t *ct, struct sub_msg_s *msg )
{
	SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_meta_read] method:%s\n payload:%s", msg->method, msg->payload_str );
	char tmp[127] = "";
	sprintf( tmp, "{\"payload\":%s}", msg->payload_str );
	cJSON *root = cJSON_Parse( tmp );
	/*
	 * if(!cJSON_IsArray(root))
	 * {
	 * 	SMTGW_LOG(LOG_LEVEL_ERR, "[st] [func_prop_read] payload fmt error");
	 * 	return;
	 * }
	 */

	char	attr[20][40];
	char	attr_value[20][40];
	int	array_size;
	cJSON	*item;
	cJSON	*payload_array = cJSON_GetObjectItem( root, "payload" );
	if ( payload_array != NULL )
	{
		array_size = cJSON_GetArraySize( payload_array );
		for ( int i = 0; i < array_size; i++ )
		{
			item = cJSON_GetArrayItem( payload_array, i );
			if ( item != NULL && item->type == cJSON_String )
			{
				strcpy( attr[i], item->valuestring );
				SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_meta_read] attr[%d]:%s", i, attr[i] );
			}
		}
	}

	char meta_value[9][128] = {};

	memset( meta_value, 0, sizeof(meta_value) );

	for ( int i = 0; i < array_size; i++ )
	{
		for ( int j = 0; j < 9; j++ )
		{
			if ( strcmp( attr[i], meta_key[j] ) != 0 )
				continue;
			get_meta_date( ct->svrchn, meta_key[j], attr_value[i] );
			SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_meta_read] meta_key:%s attr_value:%s", meta_key[j], attr_value[i] );
		}
	}

	int		idx = 0, ret = 0;
	unsigned char	timebuf[64]	= "";
	char		buf[1024]	= "";
	ct_mqtt_t	*p		= &ct->pa.mqtt_s;
	GetTimeStamp( timebuf, 0x94 );

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"msgId\":\"%s\",", msg->msgid );
	ret	+= sprintf( buf + ret, "\"ts\":\"%s\",", timebuf );
	ret	+= sprintf( buf + ret, "\"method\":\"%s.reply\",", msg_type );
	ret	+= sprintf( buf + ret, "\"payload\":{" );
	for ( int i = 0; i < array_size; i++ )
	{
		ret += sprintf( buf + ret, "\"%s\":\"%s\",", attr[i], attr_value[i] );
	}
	ret--;
	ret += sprintf( buf + ret, "}}" );

	SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_meta_read] sendbuf:%s", buf );
	mosquitto_publish( p->mosq, NULL, p->pubtopic, ret, buf, 1, false );
	strcpy( msg_type, "" );
}


void func_meta_write( ct_t *ct, struct sub_msg_s *msg )
{
	SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_meta_write] method:%s\n payload:%s", msg->method, msg->payload_str );
	char tmp[127] = "";
	sprintf( tmp, "{\"payload\":%s}", msg->payload_str );
	cJSON *root = cJSON_Parse( tmp );
	/*
	 * if(!cJSON_IsArray(root))
	 * {
	 * 	SMTGW_LOG(LOG_LEVEL_ERR, "[st] [func_prop_read] payload fmt error");
	 * 	return;
	 * }
	 */

	char	attr[20][40];
	char	attr_value[20][40] = { "" };
	int	array_size;
	cJSON	*item;
	cJSON	*payload_array = cJSON_GetObjectItem( root, "payload" );
	if ( payload_array != NULL )
	{
		array_size = cJSON_GetArraySize( payload_array );
		for ( int i = 0; i < array_size; i++ )
		{
			item = cJSON_GetArrayItem( payload_array, i );
			if ( item != NULL && item->type == cJSON_String )
			{
				strcpy( attr[i], item->string );
				strcpy( attr_value[i], item->valuestring );
				SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_meta_write] %s:%s", attr[i], attr_value[i] );
			}
		}
	}

	int tmp_restart_flag = 0;

	for ( int i = 0; i < array_size; i++ )
	{
		for ( int j = 0; j < 9; j++ )
		{
			if ( strcmp( attr[i], meta_key[j] ) != 0 )
				continue;

			if ( strcmp( meta_key[j], "iot.props.report.period.seconds" ) == 0 )
				tmp_restart_flag = 1;

			int Rt = set_meta_date( ct->svrchn, meta_key[j], attr_value[i] );
			SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_meta_write] meta_key:%s attr_value:%s", meta_key[j], attr_value[i] );
			if ( Rt )
				strcpy( attr_value[i], "false" );
			else
				strcpy( attr_value[i], "true" );
		}
	}
	nvram_commit();

	int		idx = 0, ret = 0;
	unsigned char	timebuf[64]	= "";
	char		buf[1024]	= "";
	ct_mqtt_t	*p		= &ct->pa.mqtt_s;
	GetTimeStamp( timebuf, 0x94 );

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"msgId\":\"%s\",", msg->msgid );
	ret	+= sprintf( buf + ret, "\"ts\":\"%s\",", timebuf );
	ret	+= sprintf( buf + ret, "\"method\":\"%s.reply\",", msg_type );
	ret	+= sprintf( buf + ret, "\"payload\":{" );
	for ( int i = 0; i < array_size; i++ )
	{
		ret += sprintf( buf + ret, "\"%s\":%s,", attr[i], attr_value[i] );
	}
	ret--;
	ret += sprintf( buf + ret, "}}" );
	SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_meta_write] sendbuf:%s", buf );
	mosquitto_publish( p->mosq, NULL, p->pubtopic, ret, buf, 1, false );
	strcpy( msg_type, "" );
	if ( tmp_restart_flag )
		p->restart_flag = 1;
}


void func_fetch_reply( ct_t *ct, struct sub_msg_s *msg )
{
	SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [func_fetch_reply] method:%s\n payload:%s", msg->method, msg->payload_str );
}


struct method_handle method_handles[] =
{
	{ "device.prop.read",	     func_prop_read   },
	{ "device.prop.write",	     func_prop_write  },
	{ "device.function.invoke",  func_invoke      },
	{ "device.meta.read",	     func_meta_read   },
	{ "device.meta.write",	     func_meta_write  },
	{ "device.meta.fetch.reply", func_fetch_reply }
};

int method_match( sub_msg_t *msg )
{
	for ( int i = 0; i < 6; i++ )
	{
		if ( !strcmp( msg->method, method_handles[i].method ) )
		{
			msg->func = method_handles[i].handle;
			SMTGW_LOG( LOG_LEVEL_NORMAL, "method_match success\n" );
			return(1);
		}
	}
	return(0);
}


int sub_message_parsing( char *buf, sub_msg_t *msg )
{
	int ret = 0;

	cJSON *root = cJSON_Parse( buf );
	if ( root == NULL )
	{
		SMTGW_LOG( LOG_LEVEL_ERR, "[sub_message_parsing][826]Error before: [%s]\n", cJSON_GetErrorPtr() );
		return(1);
	}else {
		char *pr = cJSON_Print( root );
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] recv msg: %s\n", pr );
		free( pr );

		cJSON	*msg_id		= cJSON_GetObjectItem( root, "msgId" );
		cJSON	*method		= cJSON_GetObjectItem( root, "method" );
		cJSON	*payload	= cJSON_GetObjectItem( root, "payload" );
		if ( msg_id == NULL || method == NULL || payload == NULL || msg_id->type == cJSON_NULL || method->type == cJSON_NULL || payload->type == cJSON_NULL )
		{
			SMTGW_LOG( LOG_LEVEL_ERR, "[sub_message_parsing][848]sub msg fmt error!\n" );
			return(1);
		}else {
			char *tpr = cJSON_Print( payload );
			SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] recv msg_payload: %s\n", tpr );

			strcpy( msg->msgid, msg_id->valuestring );
			strcpy( msg->method, method->valuestring );
			strcpy( msg_type, msg->method );
			strcpy( msg->payload_str, tpr );
			free( tpr );

			cJSON	*sharding	= cJSON_GetObjectItem( root, "sharding" );
			cJSON	*sub		= cJSON_GetObjectItem( root, "sub" );

			if ( sharding != NULL && sharding->type != cJSON_NULL )
			{
				msg->sharding = sharding->valueint;
			}

			if ( sub != NULL && sub->type != cJSON_NULL )
			{
				strcpy( msg->product_code, cJSON_GetObjectItem( sub, "product_code" )->valuestring );
				strcpy( msg->device_code, cJSON_GetObjectItem( sub, "device_code" )->valuestring );
				SMTGW_LOG( LOG_LEVEL_NORMAL, "[sub_message_parsing][968] product_id:%s,device_id:%s\n", msg->product_code, msg->device_code );
			}

			if ( !method_match( msg ) )
			{
				SMTGW_LOG( LOG_LEVEL_ERR, "[sub_message_parsing][886] error:method no found!\n" );
				return(1);
			}
		}
	}
	return(ret);
}


#endif
#ifdef HAVE_FF6253300015819B_20231024
int io_control_package( int pid, char *addr, char *addrv, char *pBuf, int len )
{
	int		idx	= 0;
	unsigned char	crc	= 0;
	unsigned char	crc2	= 0;
	/*
	 * str2hex(pid,strlen(pid),);
	 * APP_TRACE("[%s] [%s] [%d] check error pid=%d",__FILE__,__func__,__LINE__,pid);
	 */
	pBuf[idx] = pid;
	idx++;
	/*	APP_TRACE("[%s] [%s] [%d] check error",__FILE__,__func__,__LINE__); */
	pBuf[idx] = 0x05;
	idx++;
	/*	APP_TRACE("[%s] [%s] [%d] check error addr=%s  addrv=%s strlen(addr)=%d",__FILE__,__func__,__LINE__,addr,addrv,strlen(addr)); */
	if ( strcmp( addr, "IO1" ) == 0 && strlen( addr ) == 3 )
	{
		pBuf[idx] = 0x00;
		idx++;
		pBuf[idx] = 0x01;
		idx++;
	}else if ( strcmp( addr, "IO2" ) == 0 && strlen( addr ) == 3 )
	{
		pBuf[idx] = 0x00;
		idx++;
		pBuf[idx] = 0x02;
		idx++;
	}else if ( strcmp( addr, "IO3" ) == 0 && strlen( addr ) == 3 )
	{
		pBuf[idx] = 0x00;
		idx++;
		pBuf[idx] = 0x03;
		idx++;
	}else if ( strcmp( addr, "IO4" ) == 0 && strlen( addr ) == 3 )
	{
		pBuf[idx] = 0x00;
		idx++;
		pBuf[idx] = 0x04;
		idx++;
	}else if ( strcmp( addr, "IO5" ) == 0 && strlen( addr ) == 3 )
	{
		pBuf[idx] = 0x00;
		idx++;
		pBuf[idx] = 0x05;
		idx++;
	}
	/*	APP_TRACE("[%s] [%s] [%d] check error",__FILE__,__func__,__LINE__); */
	if ( strcmp( addrv, "FF" ) == 0 && strlen( addrv ) == 2 )
	{
		pBuf[idx] = 0xFF;
		idx++;
	}else if ( strcmp( addrv, "00" ) == 0 && strlen( addrv ) == 2 )
	{
		pBuf[idx] = 0x00;
		idx++;
	}
	pBuf[idx] = 0x00;
	idx++;
	USHORT		usCRC16 = usMBCRC16( (UCHAR *) &pBuf[0], idx );
	unsigned char	c1	= usCRC16 & 0xff;
	unsigned char	c2	= usCRC16 >> 8;
	pBuf[idx] = c1;
	idx++;
	pBuf[idx] = c2;
	idx++;
	/*
	 * crc=calcFCS(&pBuf[0],idx);
	 * APP_TRACE("[%s] [%s] [%d] check error",__FILE__,__func__,__LINE__);
	 *   	 pBuf[idx]=crc;idx++;
	 * crc2=calcFCS(&pBuf[0],idx);
	 * 	pBuf[idx]=crc2;idx++;
	 */
	APP_DUMP_BUFFER( len, pBuf );
	len = idx;
	/*
	 *    iCount_lora=idx;
	 *  i_lora_test=1;
	 */

	return len;
}

void set_ff_json_data(ct_t *ct, char *buf, int len)
{
	/*char buf[256]="{\"did\":\"FDC170804767\",\"utime\":\"2021-09-07 14:20:43\",\"content\":[{\"pid\":\"1\",\"addr\":\"A2\",\"addrv\":\"1030\"}]}"; */
	char did[64] = "";
	get_json_value_by_name( buf, "did", 0, did );
	if ( strlen( did ) == 0 )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "did no match\n" );
		goto ret_error;
	}

	if ( !nvram_match( "SN", did ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "did no match\n" );
		goto ret_error;
	}
#ifdef HAVE_FF0220230411CPN4
	char manufacturer[64] = "";
	sprintf( manufacturer, "manufacturer%s", nvram_safe_get( "chn" ) );
	if ( nvram_match( manufacturer, "4" ) )
	{
		if ( strstr( buf, "action" ) && strstr( buf, "get" ) )
		{
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "match get pcl data \n" );
			nvram_set( "mudbus_get_to_mqtt", "1" );
			return;
		}
	}
#endif
	if ( !strstr( buf, "content" ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
		goto ret_error;
	}

	if ( strstr( buf, "ctime" ) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
		goto ret_error;
	}

	char	*p1	= strstr( buf, "[" );
	char	*p2	= strstr( buf, "]" );

	if ( !(p1 && p2) )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
		goto ret_error;
	}

	char *p = strstr( p1, "{" );
	while ( p = strstr( p, "{" ) )
	{
		char *pp = strstr( p, "}" );
		if ( !pp )
		{
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
			goto ret_error;
		}
		char tmpbuf[512] = "";
		strncpy( tmpbuf, p, pp - p + 1 );
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "node:%s\n", tmpbuf );
		char pid[64] = "";

		char	addr[64]	= "";
		char	addrv[64]	= "";
#ifdef HAVE_FF6253300015819B_20231024

		char io_control[64] = "";
		if ( nvram_match( "chn_en2", "1" ) && nvram_match( "lora_io_control2", "1" ) )
		{
			get_json_value_by_name( tmpbuf, "io_control", 0, io_control );
			APP_TRACE( "[%s] [%s] [%d] io_control=%s", __FILE__, __func__, __LINE__, io_control );
		}

#endif

		get_json_value_by_name( tmpbuf, "pid", 0, pid );
		get_json_value_by_name( tmpbuf, "\"addr\"", 0, addr );
		get_json_value_by_name( tmpbuf, "\"addrv\"", 0, addrv );
#ifdef HAVE_FF6253300015819B_20231024

		if ( atoi( io_control ) == 1 && nvram_match( "chn_en2", "1" ) && nvram_match( "lora_io_control2", "1" ) )
		{
			char	pBuf[64] = "";
			int	len = 0, i = 0;
			len = io_control_package( atoi( pid ), addr, addrv, pBuf, len );
			SMTGW_LOG( LOG_LEVEL_DEBUG, "io control send buf" );
			APP_DUMP_BUFFER( len, pBuf );
			/*			for(i=0;i<5;i++) { */

			APP_TRACE( "[%s] [%s] [%d] fds[i]]rs485fd=%d", __FILE__, __func__, __LINE__, fds[1].rs485fd );
			SMTGW_LOG( LOG_LEVEL_DEBUG, "send %d bytes to lora", len );
			if ( fds[1].rs485fd > 0 )
			{
				int write_iret = 0;
				write_iret = write( fds[1].rs485fd, pBuf, len );
				APP_TRACE( "[%s] [%s] [%d] write_iret=%d", __FILE__, __func__, __LINE__, write_iret );
			}

			/*				} */
			break;
		}else {
			p = pp;
			if ( !(strlen( pid ) && strlen( addr ) && strlen( addrv ) ) )
			{
				SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s](%d)fmt err!\n", __func__, __LINE__ );
				continue;
			}
			if ( plc_mgmt_plcid_match( pid ) )
			{
				SMTGW_LOG( LOG_LEVEL_NORMAL, "pid %s match", pid );
				nvram_set( "setpid", pid );
			}else {
				SMTGW_LOG( LOG_LEVEL_ERR, "pid %s no match", pid );
				continue;
			}

			int f = 0;
#ifndef HAVE_SMTGW_V26
			if ( nvram_match( "chn_en6", "1" ) )
			{
				f = set_gpio_val( addr, addrv );
			}
#endif
			if ( !f )
			{
				if ( !writelist_insert( addr, addrv ) )
				{
					SMTGW_LOG( LOG_LEVEL_ERR, "[%s](%d)mqtt set data fail", __func__, __LINE__ );
				}
			}
		}

#endif
	}
#ifdef HAVE_FG300
	control_flag = 1;

#endif
	return;

ret_error:
#ifdef HAVE_FG300
	control_flag = 0;
#endif
	return;
}
#elif defined(HAVE_FF052023111658JO)
//void set_ff_json_data(char *buf)
void set_ff_json_data(ct_t *ct, char *buf, int len)
{
	// char buf[256]="{\"did\":\"FDC170804767\",\"utime\":\"2021-09-07 14:20:43\",\"content\":[{\"pid\":\"1\",\"addr\":\"A2\",\"addrv\":\"1030\"}]}";
	char did[64] = "";
	get_json_value_by_name(buf, "siteName", 0, did);
	if (strlen(did) == 0)
	{
		SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d)siteName no match\n", __func__, __LINE__);
		goto ret_error;
	}

	if (!strstr(buf, "devices"))
	{
		SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d)fmt err!\n", __func__, __LINE__);
		goto ret_error;
	}

	char *pBuf = strstr(buf, "telemetry");
	if (pBuf == NULL)
	{
		SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d)fmt err!\n", __func__, __LINE__);
		goto ret_error;
	}

	char *p1 = strstr(pBuf, "[");
	char *p2 = strstr(pBuf, "]");

	if (!(p1 && p2))
	{
		SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d)fmt err!\n", __func__, __LINE__);
		goto ret_error;
	}

	char *p = strstr(p1, "{");
	while (p = strstr(p, "{"))
	{
		char *pp = strstr(p, "}");
		if (!pp)
		{
			SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d)fmt err!\n", __func__, __LINE__);
			goto ret_error;
		}
		char tmpbuf[512] = "";
		strncpy(tmpbuf, p, pp - p + 1);
		SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d)node:%s\n", __func__, __LINE__, tmpbuf);
		char addr[128] = "";
		char addrv[64] = "";
		char oid[64] = "";
		
		char *p_start = strstr(tmpbuf, "\"");
		if(!p_start)
			continue;
		char *p_mid = strstr(p_start+1, "\"");
		if (!p_mid)
			continue;
		strncpy(addr, p_start+1, strlen(p_start)-1-strlen(p_mid));

		char *p_start2 = strstr(p_mid+1, "\"");
		if(p_start2){
			char *p_end = strstr(p_start2+1, "\"");
			if (!p_end)
				continue;
			strncpy(addrv, p_start2+1, strlen(p_start2)-1-strlen(p_end));
		}else{//int
			p_start2 = strstr(p_mid+1, ":");
			char *p_end = strstr(p_start2+1, "}");
			if (!p_end)
				continue;
			strncpy(addrv, p_start2+1, strlen(p_start2)-1-strlen(p_end));
		}
		
		SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d)node:%s,%s\n", __func__, __LINE__,addr, addrv);
		
		p = pp;
		if (!(strlen(addr) && strlen(addrv)))
		{
			SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d)fmt err!\n", __func__, __LINE__);
			continue;
		}
		if (plc_mgmt_dataid_match(addr, addrv, oid))
		{
			SMTGW_LOG(LOG_LEVEL_NORMAL, "data id %s match", addr);
		}
		else
		{
			SMTGW_LOG(LOG_LEVEL_ERR, "data id %s no match", addr);
			continue;
		}

		/*int f = 0;
		if (!f)
		{
			if (!writelist_insert(addr, addrv))
			{
				SMTGW_LOG(LOG_LEVEL_ERR, "[%s](%d)mqtt set data fail", __func__, __LINE__);
			}
		}*/
	}
	return;

ret_error:
	return;
}
#else
void set_ff_json_data(ct_t *ct, char *buf, int len)
{
	// char buf[256]="{\"did\":\"FDC170804767\",\"utime\":\"2021-09-07 14:20:43\",\"content\":[{\"pid\":\"1\",\"addr\":\"A2\",\"addrv\":\"1030\"}]}";

#ifdef HAVE_SMTGW_ITERATION
	mqtt_topic_set_json_data(ct, buf, len);
	return;
#endif
	
	char did[64] = "";
	get_json_value_by_name( buf, "did", 0, did );
	if ( strlen( did ) == 0 )
	{
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s](%d)did no match\n", __func__, __LINE__ );
		goto ret_error;
	}

	if ( !nvram_match( "SN", did ) )
	{
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s](%d)did no match\n", __func__, __LINE__ );
		goto ret_error;
	}
#ifdef HAVE_FF0220230411CPN4
	char manufacturer[64] = "";
	sprintf( manufacturer, "manufacturer%s", nvram_safe_get( "chn" ) );
	if ( nvram_match( manufacturer, "4" ) )
	{
		if ( strstr( buf, "action" ) && strstr( buf, "get" ) )
		{
			SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s](%d)match get pcl data \n", __func__, __LINE__ );
			nvram_set( "mudbus_get_to_mqtt", "1" );
			return;
		}
	}
#endif
	if ( !strstr( buf, "content" ) )
	{
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s](%d)fmt err!\n", __func__, __LINE__ );
		goto ret_error;
	}

	if ( strstr( buf, "ctime" ) )
	{
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s](%d)fmt err!\n", __func__, __LINE__ );
		goto ret_error;
	}

	char	*p1	= strstr( buf, "[" );
	char	*p2	= strstr( buf, "]" );

	if ( !(p1 && p2) )
	{
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s](%d)fmt err!\n", __func__, __LINE__ );
		goto ret_error;
	}

	char *p = strstr( p1, "{" );
	while ( p = strstr( p, "{" ) )
	{
		char *pp = strstr( p, "}" );
		if ( !pp )
		{
			SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s](%d)fmt err!\n", __func__, __LINE__ );
			goto ret_error;
		}
		char tmpbuf[512] = "";
		strncpy( tmpbuf, p, pp - p + 1 );
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s](%d)node:%s\n", __func__, __LINE__, tmpbuf );
		char pid[64] = "";
#ifdef HAVE_FF62535000239393
		char addr[128] = "";
#else
		char addr[64] = "";
#endif
		char addrv[64] = "";
		get_json_value_by_name( tmpbuf, "pid", 0, pid );
		get_json_value_by_name( tmpbuf, "\"addr\"", 0, addr );
		get_json_value_by_name( tmpbuf, "\"addrv\"", 0, addrv );
		p = pp;
#ifdef HAVE_FF62535000239393
		char industryid[128] = "", temp[128] = "";
		sprintf( industryid, "%s/%s", nvram_safe_get( "industryid" ), nvram_safe_get( "SN" ) );
		if ( strcasestr( addr, industryid ) )
		{
			strcpy( temp, addr + strlen( industryid ) + 4 );
			memset( addr, 0, sizeof(addr) );
			strcpy( addr, temp );
		}else {
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
			continue;
		}
#endif
		if ( !(strlen( pid ) && strlen( addr ) && strlen( addrv ) ) )
		{
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "fmt err!\n" );
			continue;
		}
		if ( plc_mgmt_plcid_match( pid ) )
		{
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "pid %s match", pid );
			nvram_set( "setpid", pid );
		}     else{
			DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "pid %s no match", pid );
			continue;
		}

		int f = 0;
#ifndef HAVE_SMTGW_V26
		if ( nvram_match( "chn_en6", "1" ) )
		{
#ifdef HAVE_ZM100
			if ( !strcmp( addr, nvram_default_get( "io_in1_id", "DI1" ) ) || !strcmp( addr, nvram_default_get( "io_in2_id", "DI2" ) ) || !strcmp( addr, nvram_default_get( "io_in3_id", "DI3" ) ) || !strcmp( addr, nvram_default_get( "io_in4_id", "DI4" ) )
			     || !strcmp( addr, nvram_default_get( "io_out1_id", "DO1" ) ) || !strcmp( addr, nvram_default_get( "io_out2_id", "DO2" ) ) || !strcmp( addr, nvram_default_get( "io_out3_id", "DO3" ) ) || !strcmp( addr, nvram_default_get( "io_out4_id", "DO4" ) ) )
			{
				nvram_set( addr, addrv );
				f = 1;
			}
#else
			f = set_gpio_val( addr, addrv );
#endif
		}
#endif
		if ( !f )
		{
			if ( !writelist_insert( addr, addrv ) )
			{
				DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "mqtt set data fail" );
			}
		}
	}
#ifdef HAVE_FG300
	control_flag = 1;

#endif
	return;

ret_error:
#ifdef HAVE_FG300
	control_flag = 0;
#endif
	return;
}


#endif
int mosq_match( struct mosquitto *mosq )
{
	int i;

	int centcnt = atoi( nvram_safe_get( "centercnt" ) );
	for ( i = 0; i < centcnt; i++ )
	{
		if ( ct[i].pa.mqtt_s.mosq == mosq )
		{
			return(i + 1);
		}
	}

	return(0);
}


#ifdef HAVE_FF9120200214W6ER
int FF9120200214W6ER_sub_msg_proc( char *buf )
{
	cJSON *root = cJSON_Parse( buf );
	if ( root == NULL )
	{
		SMTGW_LOG( LOG_LEVEL_ERR, "[FF9120200214W6ER_sub_msg_proc]root json parsing Error\n" );
		return(1);
	}else {
		char *pr = cJSON_Print( root );
		SMTGW_LOG( LOG_LEVEL_DEBUG, "[st] recv msg: %s\n", pr );
		free( pr );

		cJSON	*action		= cJSON_GetObjectItem( root, "Action" );
		cJSON	*id		= cJSON_GetObjectItem( root, "Id" );
		cJSON	*eid		= cJSON_GetObjectItem( root, "Eid" );
		cJSON	*registers	= cJSON_GetObjectItem( root, "Registers" );

		if ( action == NULL || id == NULL || eid == NULL || registers == NULL || action->type != cJSON_String || id->type != cJSON_String || eid->type != cJSON_String || registers->type != cJSON_Array )
		{
			SMTGW_LOG( LOG_LEVEL_ERR, "[FF9120200214W6ER_sub_msg_proc] Json fmt error!\n" );
			return(1);
		}else {
			char	b_action[10]	= "";
			char	b_id[48]	= "";
			char	b_eid[48]	= "";

			strcpy( b_action, action->valuestring );
			strcpy( b_id, id->valuestring );
			strcpy( b_eid, eid->valuestring );

			if ( strcmp( b_action, "Write" ) )
			{
				SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] action is not Write" );
				return(1);
			}

			plc_t			*p_elm;
			struct list_head	*p_list;
			struct list_head	*p_q;

			int	chncnt		= atoi( nvram_safe_get( "chnlistcnt" ) );
			int	chn_flag	= 0;
			list_for_each_safe( p_list, p_q, &plc_list )
			{
				p_elm = list_entry( p_list, plc_t, chn_node );
				char	word[256] = "";
				char	*next, *wordlist;
				char	dev_para_cmd[32]	= "";
				char	dev_para_cmd_count[32]	= "";
				char	cmdlist[1024 * 5]	= "";
				sprintf( dev_para_cmd, "dev_para_list%d", p_elm->chn );
				sprintf( dev_para_cmd_count, "dev_para_cnt%d", p_elm->chn );
				strcpy( cmdlist, nvram_safe_get( dev_para_cmd ) );
				int realcount = atoi( nvram_safe_get( dev_para_cmd_count ) );

				if ( realcount == 0 )
					continue;

				wordlist = cmdlist;
				int	compare_flag	= 0;
				char	plc_id[10]	= "";
				foreach( word, wordlist, next )
				{
					char	devaddr[32]	= "";
					char	dev_pid[128]	= "";
					char	dev_seq[128]	= "";
					char	dev_gid[128]	= "";
					char	dev_eid[128]	= "";
					char	*port		= word;

					strcpy( devaddr, strsep( &port, "," ) );
					strcpy( dev_pid, strsep( &port, "," ) );
					strcpy( dev_seq, strsep( &port, "," ) );
					strcpy( dev_gid, strsep( &port, "," ) );
					strcpy( dev_eid, strsep( &port, "," ) );

					SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] b_id:%s b_eid:%s chn:%d", b_id, b_eid, p_elm->chn );
					SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] dev_gid:%s dev_eid:%s", dev_gid, dev_eid );
					if ( strcmp( b_id, dev_gid ) == 0 && strcmp( b_eid, dev_eid ) == 0 )
					{
						compare_flag = 1;
						SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] match gid:%s eid:%s chn:%d", dev_gid, dev_eid, p_elm->chn );
						strcpy( plc_id, devaddr );
						break;
					}
				}

				if ( compare_flag != 1 )
				{
					chn_flag++;
					if ( chn_flag == chncnt )
					{
						SMTGW_LOG( LOG_LEVEL_ERR, "[st] id no match,count full" );
						return(1);
					}

					SMTGW_LOG( LOG_LEVEL_ERR, "[st] id no match,count:%d", chn_flag );
					continue;
				}

				if ( plc_mgmt_plcid_match( plc_id ) )
				{
					SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] plc_id %s match", plc_id );
					nvram_set( "setpid", plc_id );
				}else {
					SMTGW_LOG( LOG_LEVEL_ERR, "[st] plc_id %s no match", plc_id );
					return(1);
				}

				int	array_size;
				cJSON	*item;
				array_size = cJSON_GetArraySize( registers );
				if ( array_size <= 0 )
				{
					SMTGW_LOG( LOG_LEVEL_ERR, "[st] [FF9120200214W6ER_sub_msg_proc] arrary is empty" );
					return(1);
				}

				cJSON	*c_key, *c_value;
				char	key[20]		= "";
				char	value[20]	= "";
				for ( int i = 0; i < array_size; i++ )
				{
					item = cJSON_GetArrayItem( registers, i );

					if ( item == NULL || item->type != cJSON_Object )
					{
						SMTGW_LOG( LOG_LEVEL_DEBUG, "[st] [FF9120200214W6ER_sub_msg_proc] registers key-value fmt error" );
						return(1);
					}

					c_key	= cJSON_GetObjectItem( item, "Key" );
					c_value = cJSON_GetObjectItem( item, "Value" );

					if ( c_key == NULL || c_key->type != cJSON_String )
					{
						SMTGW_LOG( LOG_LEVEL_DEBUG, "[st] [FF9120200214W6ER_sub_msg_proc] registers key parsing error" );
						return(1);
					}

					if ( c_value == NULL || c_value->type != cJSON_String )
					{
						SMTGW_LOG( LOG_LEVEL_DEBUG, "[st] [FF9120200214W6ER_sub_msg_proc] registers value parsing error" );
						return(1);
					}
					strcpy( key, c_key->valuestring );
					strcpy( value, c_value->valuestring );
					if ( !writelist_insert( key, value ) )
					{
						SMTGW_LOG( LOG_LEVEL_ERR, "[st] mqtt set data fail", __func__, __LINE__ );
						return(1);
					}
					SMTGW_LOG( LOG_LEVEL_DEBUG, "[st] writelist_insert key:%s value:%s success", key, value );
					return(0);
				}
			}
		}
	}
	return(0);
}


#endif

void sub_message_hander( ct_t *ct, struct mosquitto *mosq, const struct mosquitto_message *message )
{
	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "<==[%s]:", message->topic );
	PRINT_APP_TRACE( message->payload, message->payloadlen );
	ct_mqtt_t *mp = &ct->pa.mqtt_s;
#ifdef HAVE_FF2620201009IRML
	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "<==[%s]:" );
	set_ff_json_data_FF2620201009IRML( ct, message );
#elif HAVE_FF3620200214HPJL
	FF3620200214HPJL_Sub_Msg_proc(ct, message);
#elif HAVE_LK
	lk_set_json_data( message->payload );
#elif HAVE_FF62544002080BBC_2
	FF62544002080BBC_Sub_Msg_proc( ct, message );
#elif HAVE_FF0120200404O7S0
	switch_sync_json_data( message->payload );
#elif HAVE_FF27202111292Y68
	FF27202111292Y68_sub_msg_proc( ct, message->payload );
#elif HAVE_FF2020211109ZZJ5
	FF2020211109ZZJ5_sub_msg_proc( ct, message->payload );
#elif HAVE_FF4020220713DNWO
	FF4020220713DNWO_sub_msg_proc( ct, message->payload );
/*
 * #elif HAVE_FF62535000239393_FG100
 *   FF62535000239393_FG100_msg_proc(message->payload);
 */
#elif HAVE_FF3720200421ESEJ
	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "#####FF3720200421ESEJ_sub_msg_proc" );
	FF3720200421ESEJ_sub_msg_proc( message->payload );
#elif HAVE_FF04202002146LS0
	FF04202002146LS0_Sub_Msg_proc( ct, message->payload );
#elif HAVE_FG300
	ff_get_messageid( ct, message->payload );
#elif HAVE_FF2620220721BP5V
	sub_msg_t msg;
	msg.func = NULL;
	if ( sub_message_parsing( message->payload, &msg ) )
	{
		SMTGW_LOG( LOG_LEVEL_ERR, "[sub_message_hander] message parsing err" );
		return;
	}

	msg.func( ct, &msg );
#elif HAVE_FF9120200214W6ER
	if ( FF9120200214W6ER_sub_msg_proc( message->payload ) )
	{
		SMTGW_LOG( LOG_LEVEL_ERR, "[st] FF9120200214W6ER_sub_msg_proc error" );
		return;
	}
#else
#ifdef HAVE_SQLITE_HISTORY_DATA
	if ( strstr( message->topic, "history" ) != NULL )
	{
		parse_ff_json_data( ct, message );
	}else
#endif

#ifdef HAVE_FF9020210511VNRB_FG100
	get_messageid( message->payload );
#endif

#if defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	FF682023101371UN_message_handle(ct,mosq,message);
#endif

	set_ff_json_data(ct, message->payload, message->payloadlen);
#endif
}


void mqtt_message_trans_hander( ct_t *ct, struct mosquitto *mosq, const struct mosquitto_message *message )
{
	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "<==[%s]:", message->topic );
	int i = 0;

	for ( i = 0; i < 5; i++ )
	{
		if ( !fds[i].enable )
			continue;
		char bindcenter[32] = "";
		sprintf( bindcenter, "bindcenter%d", i + 1 );
		int bct = atoi( nvram_safe_get( bindcenter ) );
		/* if((bct == ct->idx+1)||(bct==0)) { */
		if ( muli_center_bind_check( ct, bct ) )
		{
			DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "send %d bytes to serial", message->payloadlen );
			write( fds[i].rs485fd, message->payload, message->payloadlen );
		}
	}

	eth_trans_center_data(ct, message->payload, message->payloadlen);
}


void log_callback_v25( struct mosquitto *mosq, void *obj, int level, const char *str )
{
	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "%s\n", str );
}


void connect_callback_v25( struct mosquitto *mosq, void *obj, int result )
{
	int			i;
	struct mosq_config	*cfg;
	assert( obj );
	cfg = (struct mosq_config *) obj;
	int svrchn;
	if ( !result )
	{
		for ( i = 0; i < cfg->topic_count; i++ )
		{
			usleep( 10000 );
			mosquitto_subscribe( mosq, NULL, cfg->topics[i], cfg->qos );
		}

		svrchn = mosq_match( mosq );
		if ( svrchn > 0 )
		{
			/*DBGDUMP(LOG_LEVEL_DEBUG, "########this is a thread test!\n"); */
#ifdef HAVE_FF625350005989AD_G100
			ct[svrchn - 1].pa.mqtt_s.uptimes = time( 0 ) - 28800;
#endif
			common_set_svr_conn_stat( svrchn, 1 );
#ifdef HAVE_FF2620220721BP5V
			FF2620220721BP5V_meta_date_report( &ct[svrchn - 1], svrchn );
#endif
#ifdef HAVE_FF04202002146LS0
			FF04202002146LS0_Reg_Info_Report( &ct[svrchn - 1] );
#endif
#ifdef HAVE_FF62536000162198_2
			Zhengbangyun_Device_Ping_Message_Reply( &ct[svrchn - 1] );
			Zhengbangyun_Device_Config_Message_Reply( &ct[svrchn - 1] );
#endif
#ifdef HAVE_FF6251100081521B
			extern is_xasn_mqtt_disuptime;
			is_xasn_mqtt_disuptime = 0;
			unsigned char	buf[2048] = "";
			extern int	xasn_seq;
			Xasn_Device_Info_Message_Reply( &ct[svrchn - 1], xasn_seq );
			xasn_seq++;
			ct_mqtt_t *p = &ct->pa.mqtt_s;
			Xasn_Ntp_Request_Report( p );
#endif
#ifdef HAVE_FF625410001196A0
			cJSON * root = cJSON_CreateObject();
			MIXIOT_Base_Data_Message_Reply( root );
			MIXIOT_Data_Message_Send( &ct[svrchn - 1], root );
			cJSON_Delete( root );
#endif
#ifdef HAVE_FF8520200404P0LL_2
			system( "killall ff_devlist;touch /tmp/root/maclist;ff_devlist&" );
			device_will_set( &ct[svrchn - 1] );
			shan_yuan_file_mgmt_start( &ct[svrchn - 1] );
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
			if ( ct[svrchn - 1].proto == TRNS_PROTO_ALI_YUN )
			{
				char connect_type[128] = "";
				sprintf( connect_type, "connect_type%d", svrchn );
				if ( nvram_match( connect_type, "1" ) )
				{
					sleep( 3 );
					nvram_set( "combine_login_end", "0" );
					Ali_Iot_thing_topo_get( &ct[svrchn - 1] );
				}
			}
#endif
#ifdef HAVE_MQTT_ONENET
			if ( ct[svrchn - 1].proto == TRNS_PROTO_ONENET_STUDIO )
			{
				char connect_type[128] = "";
				sprintf( connect_type, "connect_type%d", svrchn );
				if ( nvram_match( connect_type, "1" ) )
				{
					time( &last_time_test );
					Onenet_topo_get( &ct[svrchn - 1] );
				}
			}
#endif
#ifdef HAVE_FF6253300011388E
			if ( ct[svrchn - 1].proto == TRNS_PROTO_UNILINK )
			{
				/*Unilink_thing_device_info_post(&ct[svrchn-1]); */
				char connect_type[128] = "";
				sprintf( connect_type, "connect_type%d", svrchn );
				if ( nvram_match( connect_type, "1" ) )
				{
					Unilink_thing_topo_get( &ct[svrchn - 1] );
				}
			}
#endif
#ifdef HAVE_MQTT_CGY2
			if ( ct[svrchn - 1].proto == TRNS_PROTO_CGY )
			{
				cyy_baseinfo_report( ct );
			}
#endif
#ifdef HAVE_FF8520230417O8CI
			if ( ct[svrchn - 1].proto == TRNS_PROTO_YSD_MQTT )
			{
				YSD_basic_report( &ct[svrchn - 1] );
			}
#endif


/*#ifdef HAVE_FF9020230208426O
 * if(ct[svrchn-1].proto==TRNS_PROTO_MQTT_FF)
 * {
 *  FF9020230208426O_get_auth(&ct[svrchn-1]);
 * }
 #endif*/
		}else {
			DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "svrchn no match!!!" );
		}
	}else {
		if ( result && !cfg->quiet )
		{
			fprintf( stderr, "%s\n", mosquitto_connack_string( result ) );
		}
	}
	if ( ct[svrchn - 1].proto == TRNS_PROTO_FF_MQTT_NEW )
	{
		FF_MQTT_send_devinfo_V25( &ct[svrchn - 1].pa.mqtt_s );
#ifdef HAVE_FF62531000126088
		FF_MQTT_Pack_On_Off_Line( &ct[svrchn - 1], 1 );
#endif
	}
#ifdef HAVE_GENYUN
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_GENYUN )
	{
		genyun_top_sub_v25( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF625420001837F4_YK
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_YK_MQTT )
	{
		yk_mqtt_subscribe( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_HUAWEI_IOTDA
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_HUAWEI_IOTDA )
	{
		huawei_iotdata_topic_sub( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF62564000194A7B
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_KC )
	{
		FF62564000194A7B_mqtt_subtopic( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF8520200404P0LL_2
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_SANYUN )
	{
		nvram_set( "isrcvcig", "0" );
	}
#endif
#ifdef HAVE_FF625310012896D7_LIKONG
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_LIKONG )
	{
		lk_topic_sub( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF7980000009287F
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_ITALY_MQTT )
	{
		FF7980000009287F_sub( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF722022052403YI
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_MQTT_EDGE )
	{
		FF722022052403YI_mqtt_subtopic( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF1220210121KN7Q
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_MQTT_HM )
	{
		FF1220210121KN7Q_topic_subscribe( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_GEN_YUN_V4
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_GENYUN_V4 )
	{
		genyun_v4_topic_subscribe( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF3820230308VGNK
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_WZSW )
	{
		FF3820230308VGNK_topic_init( &ct[svrchn - 1] );
		FF3820230308VGNK_rgst( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF8820220827WNJJ
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_MQTT_FF )
	{
		char device_status_en[32] = "";
		sprintf( device_status_en, "device_status_en%d", svrchn );
		if ( nvram_match( device_status_en, "1" ) )
		{
			FF8820220827WNJJ_device_status_reply( &ct[svrchn - 1] );
		}
	}
#endif
#ifdef HAVE_CTWING_NEW
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_CTWING_NEW )
	{
		ctwing_online_proc( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF9920230928Z1M9
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_MQTT_ZF )
	{
		FF9920230928Z1M9_subscribe_all( &ct[svrchn - 1] );
	}
#endif

#ifdef HAVE_AK_MQTT
	else if ( ct[svrchn - 1].proto == TRNS_PROTO_MQTT_YK )
	{
		yk_mqtt_ubcribe_topic(&ct[svrchn - 1]);
	}
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	else if (ct[svrchn - 1].proto == TRNS_IOT_PLATFORM_ACCESS_PROTOCOL)
	{
		iot_connect_online_proc(&ct[svrchn - 1]);
	}
#endif
#ifdef HAVE_FF625610001202D2_FNR200
	else if(ct[svrchn-1].proto == TRNS_PROTO_ZTE_IP_SOLIDIFIED)
	{
		my_zte_connect_handler(&ct[svrchn-1].pa.mqtt_s);

		Init_ZTE_Notify_Param();
		pthread_t thread_id = 0;
		extern void *ZTE_Monitor_Hander(void *arg);
		int ret = pthread_create(&thread_id, NULL, ZTE_Monitor_Hander, &ct[svrchn-1]);
		if (ret != 0) {
			APP_TRACE("create ZTE_Monitor_Hander  fail.\n");
		}

	}
	else if(ct[svrchn-1].proto == TRNS_PROTO_ZTE_VXLAN)
	{
		my_zte_vxlan_connect_handler(&ct[svrchn-1].pa.mqtt_s);
		time_t timenow;
		time(&timenow);
		ct[svrchn-1].pa.mqtt_s.connect_timeout = timenow;
	}
#endif

	else
	{
		;
	}

	ct_mqtt_t *p = &ct[svrchn - 1].pa.mqtt_s;
	if ( p->datastore )
	{
		p->restoremsgflag = 1;
	}
}


void subscribe_callback_v25( struct mosquitto *mosq, void *obj, int mid, int qos_count, const int *granted_qos )
{
	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "subscribe_callback_v25" );
	int			i;
	struct mosq_config	*cfg;
	assert( obj );
	cfg = (struct mosq_config *) obj;

	if ( !cfg->quiet )
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "Subscribed (mid: %d): %d", mid, granted_qos[0] );
	for ( i = 1; i < qos_count; i++ )
	{
		if ( !cfg->quiet )
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, ", %d", granted_qos[i] );
	}
	if ( !cfg->quiet )
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "\n" );
}


#ifdef HAVE_FF9020210511VNRB_FG100
int plc_mqtt_msg_send_json( ct_t *ct, struct mosquitto *mosq, cJSON * root )
{
	ct_mqtt_t	*mp	= &ct->pa.mqtt_s;
	char		*msg	= cJSON_Print( root );
	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, " msg=%s  top=%s", msg, mp->pubtopic );
	if ( msg != NULL )
	{
		if ( mosq )
		{
			/*strcpy(mqtt_pubtopic, nvram_safe_get("mqtt_pubtopic")); */
			mosquitto_publish( mosq, NULL, mp->pubtopic, strlen( msg ), msg, 0, false );
			free( msg );
			return(1);
		}else {
			free( msg );
			return(-1);
		}
	}
}


/*void send_data_to_platform(ct_t *ct, struct mosquitto *mosq, const struct mosquitto_message *message) */
void send_data_to_platform( ct_t *ct, struct mosquitto *mosq )
{
	ct_mqtt_t		*p = &ct->pa.mqtt_s;
	plc_t			*p_elm;
	struct list_head	*p_list;
	struct list_head	*p_q;

	int idx = 0;

	list_for_each_safe( p_list, p_q, &plc_list )
	{
		p_elm = list_entry( p_list, plc_t, chn_node );

		if ( !(p_elm->bindcenter == 0 || p_elm->bindcenter == (ct->idx + 1) ) )
			continue;
		plc_data_node_t		*elm;
		struct list_head	*list;
		struct list_head	*q;

		list_for_each_safe( list, q, &p_elm->plc_data_list )
		{
			elm = list_entry( list, plc_data_node_t, node );
			/*DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL," elm->rdwr=%d  plc_write_iret=%s",elm->rdwr,nvram_safe_get("plc_write_iret")); */
			if ( strcmp( elm->portid, addr_send ) != 0 )
			{
				continue;
			}
			if ( elm->rdwr == 1 )
			{
				continue;
			}
		}
	}


	int loop_i;
	for ( loop_i = 0; loop_i < 3; loop_i++ )
	{
		/*sleep(3); */
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, " plc_write_iret=%s", nvram_safe_get( "plc_write_iret" ) );
		if ( nvram_match( "plc_write_iret", "1" ) )
		{
			unsigned char	timebuf[64]	= "";
			int		iret_send	= 0;
			GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );
			cJSON* root = cJSON_CreateObject();
			cJSON_AddItemToObject( root, "messageId", cJSON_CreateString( messageId_send ) );
			cJSON_AddItemToObject( root, "utime", cJSON_CreateString( timebuf ) );
			cJSON_AddItemToObject( root, "did", cJSON_CreateString( nvram_safe_get( "SN" ) ) );
			cJSON_AddItemToObject( root, "result", cJSON_CreateString( "success" ) );
			iret_send = plc_mqtt_msg_send_json( ct, mosq, root );
/*			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL," iret_send=%d",iret_send); */
			nvram_set( "plc_write_iret", "0" );
			if ( iret_send == 1 )
				break;
		}
	}
}


#endif

void message_callback_v25( struct mosquitto *mosq, void *obj, const struct mosquitto_message *message )
{
	struct mosq_config	*cfg;
	int			i;
	bool			res;

	int svrchn = mosq_match( mosq );
	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "svrchn:%d!!!", svrchn );
	common_set_svr_conn_stat( svrchn, 1 );
	ct_mqtt_t *p = NULL;
	if ( svrchn > 0 )
	{
		p = &ct[svrchn - 1].pa.mqtt_s;
		/*if(p->process_messages == false) return; */
	}

	assert( obj );
	cfg = (struct mosq_config *) obj;

	if ( message->retain && cfg->no_retain )
		return;

	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "topic:%s, payloadlen:%d", message->topic, message->payloadlen );
	/*SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_NORMAL, message->payloadlen, message->payload); */

	if ( cfg->filter_outs )
	{
		for ( i = 0; i < cfg->filter_out_count; i++ )
		{
			mosquitto_topic_matches_sub( cfg->filter_outs[i], message->topic, &res );
			if ( res )
				return;
		}
	}

	if ( cfg->verbose )
	{
		if ( message->payloadlen )
		{
			fwrite( "topic:", 1, strlen( "topic:" ), stdout );
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "%s ", message->topic );
			fwrite( message->payload, 1, message->payloadlen, stdout );
			if ( cfg->eol )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "\n" );
			}
		}else{
			if ( cfg->eol )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "%s (null)\n", message->topic );
			}
		}
		fflush( stdout );
	}else{
		if ( message->payloadlen )
		{
			int trnspro = ct[svrchn - 1].proto;
			if ( trnspro == TRNS_PROTO_MQTT_FF )
			{
#ifdef HAVE_FF2620220721BP5V
				ct[svrchn - 1].svrchn = svrchn;
#endif
#ifdef HAVE_FF5620211129SI74
				FF5620211129SI74_sub_hander( &ct[svrchn - 1], mosq, message );
#elif HAVE_FF7120200623S31L
				FF7120200623S31L_sub_hander( &ct[svrchn - 1], mosq, message );
				#elif HAVE_FF0120230811IDRX
				FF0120230811IDRX_message_hander(&ct[svrchn - 1], mosq, message);
#elif defined(HAVE_FF9020230208426O) || defined(HAVE_FF62561000158A92) || defined(HAVE_FF6252100019923C_THINGSBOARD) \
				|| defined(HAVE_FF62544000359005) || defined(HAVE_FF3620220217P3WK) || defined(HAVE_FF62532000562275_JETLINK)
				Public_Mqtt_Publish_Message_Hander( &ct[svrchn - 1], mosq, message );
#else
				sub_message_hander( &ct[svrchn - 1], mosq, message );
#endif
			}
			else if (trnspro == TRNS_PROTO_BAIDU_IOT)
				my_baidu_iot_message_hander(mosq, message);
			else if (trnspro == TRNS_PROTO_MQTT_PUAOYUN)
				mqtt_puao_yun_msg_proc(&ct[svrchn - 1], mosq, message);
#if defined(HAVE_FF4020220713DNWO)||defined(HAVE_FF3620200214HPJL)
			else if (trnspro == TRNS_PROTO_CUSTOM_MQTT)
			{
				sub_message_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_FF6253100011046B
			else if ( trnspro == TRNS_PROTO_WPG_MQTT )
			{
				WPG_sub_message_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
			else if (trnspro == TRNS_IOT_PLATFORM_ACCESS_PROTOCOL) {
				iot_message_hander(&ct[svrchn - 1], mosq, message);
			}
#endif
#ifdef HAVE_FF62535000239393_FG100
			else if ( trnspro == TRNS_PROTO_YD_MQTT )
			{
				sub_message_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_MQTT_ONENET
			else if ( trnspro == TRNS_PROTO_ONENET || trnspro == TRNS_PROTO_ONENET_IOT )
			{
				my_onenet_message_hander_v25( &ct[svrchn - 1], mosq, message );
			}else if ( trnspro == TRNS_PROTO_ONENET_STUDIO )
			{
				char connect_type[128] = "";
				sprintf( connect_type, "connect_type%d", svrchn );
				if ( nvram_match( connect_type, "1" ) )
				{
					Onenet_Publish_Message_Hander( &ct[svrchn - 1], mosq, message );
				}else {
					my_onenet_studio_message_hander_v25( &ct[svrchn - 1], mosq, message );
				}
			}
#endif
			else if ( trnspro == TRNS_PROTO_MQTT_TRNS )
			{
#ifdef HAVE_FF2220221008RFAZ
				FF2220221008RFAZ_mqtt_message_trans_hander( &ct[svrchn - 1], mosq, message );
#else
				mqtt_message_trans_hander( &ct[svrchn - 1], mosq, message );
#endif
			}
#ifdef  HAVE_FF62564000194A7B
			else if ( trnspro == TRNS_PROTO_KC )
			{
				FF62564000194A7B_message_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_FF62533000243162
			else if ( trnspro == TRNS_PROTO_KANEDA )
			{
				my_kaneda_message_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
			else if ( trnspro == TRNS_PROTO_ALI_YUN || trnspro == TRNS_PROTO_XASN || trnspro == TRNS_PROTO_MIXIOT || trnspro == TRNS_PROTO_ZHENG_BANG_YUN || trnspro == TRNS_PROTO_UNILINK
				  || trnspro == TRNS_PROTO_YFGW
#ifdef HAVE_FF625310015053EB
				  || trnspro == TRNS_PROTO_CTWING
#endif
#ifdef HAVE_FF625350005989AD_G100
				  || trnspro == TRNS_PROTO_QZDX
#endif
#ifdef HAVE_FF62536000139F7C
				  || trnspro == TRNS_PROTO_LKPT
#endif
#ifdef HAVE_FF2220220408RFBP
				  || trnspro == TRNS_PROTO_TXY
#endif
#ifdef HAVE_MQTT_CGY2
				  || trnspro == TRNS_PROTO_CGY
#endif
#ifdef HAVE_FF62531000190319_MQTT
				  || trnspro == TRNS_PROTO_PANDA_MQTT
#endif
#ifdef HAVE_FF8520230417O8CI
				  || trnspro == TRNS_PROTO_YSD_MQTT
#endif
#ifdef HAVE_FF625310004168A1_AKS
				  || trnspro == TRNS_PROTO_AKS_MQTT
#endif
#ifdef HAVE_FF62532000562275_JETLINK
				  || trnspro == TRNS_PROTO_JETLINKS
#endif
#ifdef HAVE_FF6253300015819B_MQTT
				  || trnspro == TRNS_PROTO_IOT_MQTT
#endif
				  )
			{
#if defined(HAVE_FF6251100081521B) || defined(HAVE_FF625410001196A0) || defined(HAVE_FF62536000162198_2) || defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_FF6253300011388E) \
				|| defined(HAVE_YFGW) || defined(HAVE_FF625310015053EB) || defined(HAVE_FF3420220524CD19) || defined(HAVE_FF625350005989AD_G100) || defined(HAVE_FF62536000139F7C) \
				|| defined(HAVE_FF2220220408RFBP) || defined(HAVE_MQTT_CGY2) || defined(HAVE_FF62531000190319_MQTT) || defined(HAVE_FF8520230417O8CI) || defined(HAVE_FF625310004168A1_AKS) \
				|| defined(HAVE_FF62532000562275_JETLINK) || defined(HAVE_FF6253300015819B_MQTT)
				Public_Mqtt_Publish_Message_Hander( &ct[svrchn - 1], mosq, message );
#endif
			}
#ifdef HAVE_FF8520200404P0LL_2
			else if ( trnspro == TRNS_PROTO_SANYUN )
			{
				shan_yuan_recv_msg_proc( &ct[svrchn - 1], message );
				/*my_snayun_message_hander(&ct[svrchn-1], message); */
			}
#endif
#ifdef HAVE_GENYUN
			else if ( trnspro == TRNS_PROTO_GENYUN )
			{
				genyun_mqtt_msgrecv_proc( &ct[svrchn - 1], message->topic, message->payload, message->payloadlen );
			}
#endif
			else if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
			{
				FF_MQTT_Sub_Msg_proc_V25( &ct[svrchn - 1], message );
			}
#ifdef HAVE_FF625420001837F4_YK
			else if ( trnspro == TRNS_PROTO_YK_MQTT )
			{
				yk_sub_message_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_HUAWEI_IOTDA
			else if ( trnspro == TRNS_PROTO_HUAWEI_IOTDA )
			{
				huawei_iotdata_msg_sub_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_FF62542000125940
			else if ( trnspro == TRNS_PROTO_QLS_MQTT )
			{
				FF62542000125940_Sub_Msg_proc( &ct[svrchn - 1], message );
			}
#endif
#ifdef HAVE_FF625310012896D7_LIKONG
			else if ( trnspro == TRNS_PROTO_LIKONG )
			{
				lk_msg_sub_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_FF722022052403YI
			else if ( trnspro == TRNS_PROTO_MQTT_EDGE )
			{
				FF722022052403YI_sub_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_FF7980000009287F
			else if ( trnspro == TRNS_PROTO_ITALY_MQTT )
			{
				FF7980000009287F_sub_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_FF1220210121KN7Q
			else if ( trnspro == TRNS_PROTO_MQTT_HM )
			{
				FF1220210121KN7Q_message_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_GEN_YUN_V4
			else if ( trnspro == TRNS_PROTO_GENYUN_V4 )
			{
				genyun_v4_message_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_FF3820230308VGNK
			else if ( trnspro == TRNS_PROTO_WZSW )
			{
				FF3820230308VGNK_message_hander( &ct[svrchn - 1], mosq, message );
			}
#endif
#ifdef HAVE_CTWING_NEW
			else if ( trnspro == TRNS_PROTO_CTWING_NEW )
			{
				ctwing_subcribe_msg_hander( &ct[svrchn - 1], message );
			}
#endif
#ifdef HAVE_FF9920230928Z1M9
			else if ( trnspro == TRNS_PROTO_MQTT_ZF )
			{
				FF9920230928Z1M9_subcribe_msg_hander( &ct[svrchn - 1], message );
			}
#endif
#ifdef HAVE_AK_MQTT
			else if ( trnspro == TRNS_PROTO_MQTT_YK )
			{
				yk_mqtt_subcribe_msg_hander( &ct[svrchn - 1], message );
			}
#endif
#ifdef HAVE_FF625610001202D2_FNR200
			else if(trnspro==TRNS_PROTO_ZTE_IP_SOLIDIFIED) {
				//my_zte_message_hander(&ct[svrchn-1], mosq, message);
				my_zte_message_hander(mosq, message);
			}
			else if(trnspro == TRNS_PROTO_ZTE_VXLAN) {
				my_zte_vxlan_message_hander(&ct[svrchn-1], message);
			}
#endif                 
		}
	}
	if ( cfg->msg_count > 0 )
	{
		if ( svrchn > 0 )
		{
			ct_mqtt_t *p = &ct[svrchn - 1].pa.mqtt_s;
			p->msg_count++;
			if ( cfg->msg_count == p->msg_count )
			{
				p->process_messages = false;
				mosquitto_disconnect( mosq );
			}
		}else {
			DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "svrchn no match!!!" );
		}
	}

#ifdef HAVE_FF9020210511VNRB_FG100
/*	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL," "); */
	/*send_data_to_platform(&ct[svrchn-1], mosq, message); */
#endif
}


void disconnect_callback_v25( struct mosquitto *mosq, void *obj, int result )
{
	int			i;
	struct mosq_config	*cfg;

	assert( obj );
	cfg = (struct mosq_config *) obj;

	DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "disconnect_callback v25######" );
#ifdef HAVE_FF6251100081521B
	extern is_xasn_mqtt_uptime;
	is_xasn_mqtt_uptime = 0;
#endif
	if ( result && !cfg->quiet )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "result = %d, %s\n", result, mosquitto_connack_string( result ) );
	}
	int svrchn = mosq_match( mosq );
	if ( svrchn > 0 )
	{
		ct_mqtt_t *p = &ct[svrchn - 1].pa.mqtt_s;
		p->disconnect_cnt++;
		if ( p->disconnect_cnt >= atoi( nvram_default_get( "mqtt_discn_cnt", "10" ) ) )
		{
			DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "mqtt disconnect more than 10 times" );
			exit(0);
		}
		common_set_svr_conn_stat( svrchn, 0 );
#ifdef HAVE_FF8520230417O8CI
		p->registed = 0;
#endif
		if ( p->datastore )
		{
			p->restoremsgflag = 0;
		}
#ifdef HAVE_FF625610001202D2_FNR200
		if(ct->proto == TRNS_PROTO_ZTE_VXLAN){
			strcpy(p->cpe_state, "initial");
		}
#endif
	}else {
		SMTGW_LOG( LOG_LEVEL_WARN, "svrchn no match!!!" );
	}
}


void publish_callback_v25( struct mosquitto *mosq, void *obj, int mid )
{
	int svrchn = mosq_match( mosq );
	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "[%d]<============Publish ACK", svrchn );
	ct_mqtt_t *p = &ct[svrchn - 1].pa.mqtt_s;
#ifdef HAVE_FF8520230417O8CI
	if ( nvram_match( "YSD_UpdateNotice", "1" ) )
	{
		nvram_set( "YSD_UpdateNotice", "0" );
		exit( 1 );
	}else if ( nvram_match( "YSD_ResetNotice", "1" ) )
	{
		nvram_set( "YSD_ResetNotice", "0" );
		system( "reboot" );
	}
#endif
	if ( svrchn > 0 )
	{
		ct_mqtt_t *p = &ct[svrchn - 1].pa.mqtt_s;
		p->disconnect_cnt = 0;
		smtgw_set_mqtt_upload_time();
	}else {
		DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "svrchn no match!!!" );
	}
	common_set_svr_conn_stat( svrchn, 1 );
#ifdef HAVE_FF2620220721BP5V

	if ( p->restart_flag )
	{
		system( "stopservice smtgw" );
	}
#endif
	p->check_ack_timeout= time(NULL);
	
}


void data_change_pack_single( ct_t *c, plc_t *p, char *data )
{
	int	i		= c->idx;
	int	len		= strlen( data );
	int	bindcenter	= p->bindcenter;

	if ( len == 0 )
		return;

	ct_mqtt_t *mp = &c->pa.mqtt_s;

#ifdef HAVE_LK
	if ( lk_report_datachang( c, p, data ) )
		return;
#endif

	pthread_mutex_lock( &p->data_change[i].mutex );
	if ( (c->proto == TRNS_PROTO_FF_MQTT_NEW) && (mp->mutchange == 2) )
	{
		strncpy( p->data_change[i].data + p->data_change[i].datalen, data, len );
		p->data_change[i].datalen += len;
		DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->data_change[i].datalen:%d", p->data_change[i].datalen );
		if ( p->data_change[i].datalen + 1024 >= CHANGBUFLEN )
		{
			p->data_change[i].send_flag = 1;
		}
	}
	else  
	{
		int cnt = 10;
		while ( p->data_change[i].send_flag && (cnt--) )
		{
			DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "center %d send_flag:%d", i + 1, p->data_change[i].send_flag );
			usleep( 10000 );
		}
		p->data_change[i].datalen = len;
		strncpy( p->data_change[i].data, data, len );
		p->data_change[i].data[len] = '\0';
		DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "center idx:%d", i );
		p->data_change[i].chn		= p->chn;
		p->data_change[i].send_flag	= 1;
		if ( c->proto == TRNS_PROTO_FF_MQTT_NEW )
		{
			char connstat[48] = "";
			sprintf( connstat, "connstat%d", c->idx + 1 );

			if ( 0 == atoi( nvram_safe_get( connstat ) ) )
			{
#ifdef HAVE_FF62533000172974
				FF62533000172974_Send_Data_v25( p->chn, c, p->data_change[i].data, mp->mutchange );
#elif HAVE_FF62542000125940
				FF62542000125940_Send_Data_v25( c, p->data_change[i].data );
#else
				FF_MQTT_Send_Data_v25( c, p->data_change[i].data, mp->mutchange );
#endif
				memset( p->data_change[i].data, 0, p->data_change[i].datalen );
				p->data_change[i].send_flag	= 0;
				p->data_change[i].datalen	= 0;
			}
		}
	}
	pthread_mutex_unlock( &p->data_change[i].mutex );
}

#ifdef HAVE_FF3820220210PBUQ
int FF3820220210PBUQ_data_change_send(ct_t *ct, char *buf, int len)
{
	unsigned char senduf[1024 * 101] = "";
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	int ret = 0;
	ret += sprintf(senduf, "{");
	ret += sprintf(senduf + ret, "\"env\":{");
	ret += sprintf(senduf + ret, "\"env_status\":1,");
	memcpy(senduf + ret, buf, len);
	ret += len;
	ret--;
	ret += sprintf(senduf + ret, "}}");

	SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s]==>len:%d, topic:%s", __func__, ret, p->pubtopic);
	PRINT_APP_TRACE(senduf, ret);

	char connstat[32] = "";
	sprintf(connstat, "connstat%d", ct->idx + 1);
	if (0 == atoi(nvram_safe_get(connstat)))
	{
		if (p->datastore == 1)
		{
			common_history_msg_store(ct, senduf);
		}
	}
	else
	{
		mosquitto_publish(p->mosq, NULL, p->pubtopic, ret, senduf, 1, false);
	}
}
#endif
#ifdef HAVE_FGD100_V1_1
void mqtt_io_change_report_check( ct_t *ct )
{
	int pack_ff_json_node_v25( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
				   unsigned char *datastr, unsigned char iv );


	char	buf[1024]	= "";
	int	ret		= 0;
	if ( nvram_match( "io_in1", "1" ) )
	{
		if ( ct->iov1 >= 0x80 )
		{
			int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
			/* if(bindcenter==0||bindcenter==(ct->idx+1)) { */
			if ( muli_center_bind_check( ct, bindcenter ) )
			{
				if ( ct->proto == TRNS_PROTO_MQTT_FF )
				{
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in1_id" ), ct->iov1 - 0x80, "", 0 );
				}
				#ifdef HAVE_MQTT_ONENET
				else if( ct->proto == TRNS_PROTO_ONENET_STUDIO )
				{
					ret+=Pack_Onenet_Iot_Json_Node(buf+ret, DATA_BIT, nvram_safe_get("io_in1_id"), ct->iov1-0x80);
				}
				#endif
			}

			ct->iov1 = 0;
		}
	}

	if ( nvram_match( "io_in2", "1" ) )
	{
		if ( ct->iov2 >= 0x80 )
		{
			int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
			/* if(bindcenter==0||bindcenter==(ct->idx+1)) { */
			if ( muli_center_bind_check( ct, bindcenter ) )
			{
				if ( ct->proto == TRNS_PROTO_MQTT_FF )
				{
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in2_id" ), ct->iov2 - 0x80, "", 0 );
				}
				#ifdef HAVE_MQTT_ONENET
				else if( ct->proto == TRNS_PROTO_ONENET_STUDIO )
				{
					ret+=Pack_Onenet_Iot_Json_Node(buf+ret, DATA_BIT, nvram_safe_get("io_in2_id"), ct->iov2-0x80);
				}
				#endif
			}
			ct->iov2 = 0;
		}
	}

	if ( nvram_match( "io_in3", "1" ) )
	{
		if ( ct->iov3 >= 0x80 )
		{
			int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
			if ( bindcenter == 0 || bindcenter == (ct->idx + 1) )
			{
				if ( ct->proto == TRNS_PROTO_MQTT_FF )
				{
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in3_id" ), ct->iov3 - 0x80, "", 0 );
				}
				#ifdef HAVE_MQTT_ONENET
				else if( ct->proto == TRNS_PROTO_ONENET_STUDIO )
				{
					ret+=Pack_Onenet_Iot_Json_Node(buf+ret, DATA_BIT, nvram_safe_get("io_in3_id"), ct->iov3-0x80);
				}
				#endif
			}

			ct->iov3 = 0;
		}
	}

	if ( nvram_match( "io_in4", "1" ) )
	{
		if ( ct->iov4 >= 0x80 )
		{
			int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
			if ( bindcenter == 0 || bindcenter == (ct->idx + 1) )
			{
				if ( ct->proto == TRNS_PROTO_MQTT_FF )
				{
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in4_id" ), ct->iov4 - 0x80, "", 0 );
				}
				#ifdef HAVE_MQTT_ONENET
				else if( ct->proto == TRNS_PROTO_ONENET_STUDIO )
				{
					ret+=Pack_Onenet_Iot_Json_Node(buf+ret, DATA_BIT, nvram_safe_get("io_in4_id"), ct->iov4-0x80);
				}
				#endif
			}
			ct->iov4 = 0;
		}
	}

	if ( nvram_match( "io_out1", "1" ) )
	{
		if ( ct->iov1 >= 0x80 )
		{
			int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
			/* if(bindcenter==0||bindcenter==(ct->idx+1)) { */
			if ( muli_center_bind_check( ct, bindcenter ) )
			{
				if ( ct->proto == TRNS_PROTO_MQTT_FF )
				{
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_out1_id" ), ct->iov5 - 0x80, "", 0 );
				}
				#ifdef HAVE_MQTT_ONENET
				else if( ct->proto == TRNS_PROTO_ONENET_STUDIO )
				{
					ret+=Pack_Onenet_Iot_Json_Node(buf+ret, DATA_BIT, nvram_safe_get("io_out1_id"), ct->iov5-0x80);
				}
				#endif
			}

			ct->iov5 = 0;
		}
	}

	if ( nvram_match( "io_out2", "1" ) )
	{
		if ( ct->iov2 >= 0x80 )
		{
			int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
			/* if(bindcenter==0||bindcenter==(ct->idx+1)) { */
			if ( muli_center_bind_check( ct, bindcenter ) )
			{
				if ( ct->proto == TRNS_PROTO_MQTT_FF )
				{
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_out2_id" ), ct->iov6 - 0x80, "", 0 );
				}
				#ifdef HAVE_MQTT_ONENET
				else if( ct->proto == TRNS_PROTO_ONENET_STUDIO )
				{
					ret+=Pack_Onenet_Iot_Json_Node(buf+ret, DATA_BIT, nvram_safe_get("io_out2_id"), ct->iov6-0x80);
				}
				#endif
			}
			ct->iov6 = 0;
		}
	}

	if ( nvram_match( "io_out3", "1" ) )
	{
		if ( ct->iov3 >= 0x80 )
		{
			int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
			if ( bindcenter == 0 || bindcenter == (ct->idx + 1) )
			{
				if ( ct->proto == TRNS_PROTO_MQTT_FF )
				{
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_out3_id" ), ct->iov7 - 0x80, "", 0 );
				}
				#ifdef HAVE_MQTT_ONENET
				else if( ct->proto == TRNS_PROTO_ONENET_STUDIO )
				{
					ret+=Pack_Onenet_Iot_Json_Node(buf+ret, DATA_BIT, nvram_safe_get("io_out3_id"), ct->iov7-0x80);
				}
				#endif
			}

			ct->iov7 = 0;
		}
	}

	if ( nvram_match( "io_out4", "1" ) )
	{
		if ( ct->iov4 >= 0x80 )
		{
			int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
			if ( bindcenter == 0 || bindcenter == (ct->idx + 1) )
			{
				if ( ct->proto == TRNS_PROTO_MQTT_FF )
				{
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_out4_id" ), ct->iov8 - 0x80, "", 0 );
				}
				#ifdef HAVE_MQTT_ONENET
				else if( ct->proto == TRNS_PROTO_ONENET_STUDIO )
				{
					ret+=Pack_Onenet_Iot_Json_Node(buf+ret, DATA_BIT, nvram_safe_get("io_out4_id"), ct->iov8-0x80);
				}
				#endif
			}
			ct->iov8 = 0;
		}
	}

	if ( ret > 0 )
	{
		if ( ct->proto == TRNS_PROTO_MQTT_FF )
		{
			APP_TRACE( "[%s] [%s] [%d]  report json IO", __FILE__, __func__, __LINE__ );
			mqtt_ff_send_v25( ct, buf, ret );
		}
		#ifdef HAVE_MQTT_ONENET
		else if( ct->proto == TRNS_PROTO_ONENET_STUDIO )
		{
			APP_TRACE( "[%s] [%s] [%d]  report json IO", __FILE__, __func__, __LINE__ );
			Onenet_Iot_Mqtt_Send_v25( ct, buf, ret );
		}
		#endif
	}
}


#else

void mqtt_io_change_report_check( ct_t *ct )
{
#ifdef HAVE_FF62511000508AE8
	int pack_ff_json_node_v25_io( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
				      unsigned char *datastr, unsigned char iv );


#else
	int pack_ff_json_node_v25( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
				   unsigned char *datastr, unsigned char iv );


#endif

	char	buf[1024]	= "";
	int	ret		= 0;

	if ( nvram_match( "io_in1", "1" ) )
	{
		if ( ct->iov1 >= 0x80 )
		{
			int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
			if ( bindcenter == 0 || bindcenter == (ct->idx + 1) )
			{
				if ( ct->proto == TRNS_PROTO_MQTT_FF )
				{
#ifdef HAVE_FF62511000508AE8
					ret += pack_ff_json_node_v25_io( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in1_id" ), ct->iov1 - 0x80, "", 0 );
#else
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in1_id" ), ct->iov1 - 0x80, "", 0 );
#endif
				}
			}
			ct->iov1 = 0;
		}
	}

	if ( nvram_match( "io_in2", "1" ) )
	{
		if ( ct->iov2 >= 0x80 )
		{
			int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
			if ( bindcenter == 0 || bindcenter == (ct->idx + 1) )
			{
				if ( ct->proto == TRNS_PROTO_MQTT_FF )
				{
#ifdef HAVE_FF62511000508AE8
					ret += pack_ff_json_node_v25_io( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in2_id" ), ct->iov2 - 0x80, "", 0 );
#else
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in2_id" ), ct->iov2 - 0x80, "", 0 );
#endif
				}
			}
			ct->iov2 = 0;
		}
	}
	if ( ret > 0 )
	{
		if ( ct->proto == TRNS_PROTO_MQTT_FF )
		{
			mqtt_ff_send_v25( ct, buf, ret );
		}
	}
}


#endif
void data_change_check( int trnspro, int svrchn, ct_t *ct )
{
	plc_t			*elm;
	struct list_head	*list;
	struct list_head	*q;

	ct_mqtt_t *p = &ct->pa.mqtt_s;
	list_for_each_safe( list, q, &plc_list )
	{
		elm = list_entry( list, plc_t, chn_node );
		pthread_mutex_lock( &elm->data_change[svrchn - 1].mutex );
#if defined(HAVE_FF625410001196A0)
		int size = 0;
		if ( change_rootObj != NULL )
		{
			size = cJSON_GetArraySize( change_rootObj );
		}
		else 
		{
			size = 0;
		}
		if ( elm->data_change[svrchn - 1].send_flag && elm->data_change[svrchn - 1].datalen || size > 0 )
#else
		if ( elm->data_change[svrchn - 1].send_flag && elm->data_change[svrchn - 1].datalen )
#endif
		{
			elm->data_change[svrchn - 1].send_flag = 0;
			if ( trnspro == TRNS_PROTO_MQTT_FF )
			{
#ifdef HAVE_FF6253100070470A
				send_FF6253100070470A_msg( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
#elif HAVE_LK
				lk_mqtt_msg_send( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
#elif HAVE_FF62544000177E9E
				FF62544000177E9E_mqtt_msg_send( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
#elif HAVE_FF9020230208426O
				FF9020230208426O_Change_Send( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
#elif HAVE_FF7820211207XN78
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
#elif HAVE_FF62561000158A92
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
#elif HAVE_FF6252100019923C_THINGSBOARD
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
#elif HAVE_FF62544000359005
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
#elif HAVE_FF3620220217P3WK
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
#elif HAVE_FF2020211109ZZJ5
				FF2020211109ZZJ5_msg_send( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
#elif HAVE_FF3320220215XKBN
				FF3320220215XKBN_mqtt_msg_send( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
#elif HAVE_FF62533000172974
				FF62533000172974_mqtt_ff_send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen, elm->chn );
#elif HAVE_FF4120230328CHHR
				FF4120230328CHHR_mqtt_ff_send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
#else
#ifdef HAVE_FF7820211207XN78
				char aplpro[32] = "";
				sprintf( aplpro, "aplpro%s", nvram_safe_get( "chn" ) );
				if ( nvram_match( aplpro, "2" ) )
				{
					mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
				}
				else
#endif
#ifdef HAVE_FF2620220721BP5V
				if ( elm->devtyp == 0 || elm->devtyp == 12 || elm->devtyp == 8 || elm->devtyp == 9 )
				{
					FF2620220721BP5V_event_mqtt_ff_send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
				}
				else 
				{
					mqtt_ff_send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
				}
#elif HAVE_SMTGW_ITERATION
				mqtt_topic_data_change_send( ct, elm->data_change[svrchn - 1].pubtopic, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
#elif HAVE_FF3820220210PBUQ
				FF3820220210PBUQ_data_change_send(ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen);
#else
				mqtt_ff_send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
#endif
#endif
			}
			else if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
			{
#ifdef HAVE_FF62533000172974
				FF62533000172974_Send_Data_v25( elm->chn, ct, elm->data_change[svrchn - 1].data, p->mutchange );
#else
				FF_MQTT_Send_Data_v25( ct, elm->data_change[svrchn - 1].data, p->mutchange );
#endif
			}
			else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
			else if(trnspro == TRNS_PROTO_HUAWEI_IOTDA) {
				huawei_iotdata_change_msg_send(ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen);
			}
			else if (trnspro == TRNS_PROTO_MQTT_TRNS)
			{
				mosquitto_publish(p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false);
			}
#ifdef HAVE_FF3620220217P3WK
			else if(trnspro == TRNS_PROTO_CY)
			{
				char pubtopic_val[128] = "";
				sprintf(pubtopic_val,"pub_topic%s",elm->data_change[svrchn - 1].pubtopic);
				cy_mqtt_ff_send_v25(ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen,nvram_safe_get(pubtopic_val));
			}
#endif
#ifdef HAVE_MQTT_ONENET
			else if ( trnspro == TRNS_PROTO_ONENET )
			{
				Onenet_Change_Send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
			}
			else if ( trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
			{
				Onenet_Iot_Change_Send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
				if ( trnspro == TRNS_PROTO_ONENET_STUDIO )
				{
					sleep( 2 );
				}
			}
#endif
#ifdef HAVE_FF62533000243162
			else if ( trnspro == TRNS_PROTO_KANEDA )
			{
				kaneda_mqtt_ff_send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
			}
#endif
#ifdef HAVE_FF62551000197E1D
			else if ( trnspro == TRNS_PROTO_YYXT )
			{
				yyxt_mqtt_ff_send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
			}
#endif
#ifdef HAVE_FF6251100081521B
			else if ( trnspro == TRNS_PROTO_XASN )
			{
				xasn_mqtt_send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
			}
#endif
#ifdef HAVE_FF625410001196A0
			else if ( trnspro == TRNS_PROTO_MIXIOT )
			{
				MIXIOT_Data_Message_Send( ct, change_rootObj );
				cJSON_Delete( change_rootObj );
				change_rootObj = cJSON_CreateObject();
			}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
			else if ( trnspro == TRNS_PROTO_ROMA )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_FF8520230417O8CI
			else if ( trnspro == TRNS_PROTO_YSD_MQTT )
			{
				uint8_t topic[256] = "";
				sprintf( topic, "mqtt/moinitor/%s/eventReport", p->clientid );
				mosquitto_publish( p->mosq, NULL, topic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_FF62536000162198_2
			else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
			{
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, p->tp_event );
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
				mosquitto_publish( p->mosq, NULL, p->tp_event, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_FF9920221027C2KV
			else if ( trnspro == TRNS_PROTO_FZSW )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_FF62536000139F7C
			else if ( trnspro == TRNS_PROTO_LKPT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_FF625310015053EB
			else if ( trnspro == TRNS_PROTO_CTWING )
			{
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, p->pubtopic );
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_CTWING_NEW
			else if ( trnspro == TRNS_PROTO_CTWING_NEW )
			{
				ctwing_send_change_data( ct, elm );
				/* mosquitto_publish(p->mosq, NULL, p->pubtopic, elm->data_change[svrchn-1].datalen, elm->data_change[svrchn-1].data, 1, false); */
			}
#endif
#ifdef HAVE_FF9920230928Z1M9
			else if ( trnspro == TRNS_PROTO_MQTT_ZF )
			{
				FF9920230928Z1M9_send_change_data( ct, elm );
				/* mosquitto_publish(p->mosq, NULL, p->pubtopic, elm->data_change[svrchn-1].datalen, elm->data_change[svrchn-1].data, 1, false); */
			}
#endif
#ifdef HAVE_AK_MQTT
			else if ( trnspro == TRNS_PROTO_MQTT_YK )
			{
				yk_mqtt_send_mqtt( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
				/* mosquitto_publish(p->mosq, NULL, p->pubtopic, elm->data_change[svrchn-1].datalen, elm->data_change[svrchn-1].data, 1, false); */
			}
#endif
#ifdef HAVE_YFGW
			else if ( trnspro == TRNS_PROTO_YFGW )
			{
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, p->pub );
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
				mosquitto_publish( p->mosq, NULL, p->pub, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
			else if ( trnspro == TRNS_PROTO_ALI_YUN )
			{
				ct_ali_iot_t *ali = ct->pa.mqtt_s.ali;
				if ( ali->ali_custom_topic )
				{
					mosquitto_publish( p->mosq, NULL, ali->custom_pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
				}
				else  
				{
					char connect_type[128] = "";
					sprintf( connect_type, "connect_type%d", svrchn );
					if ( nvram_match( connect_type, "1" ) )
					{
						DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, ali->property_pack_post );
						DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
						mosquitto_publish( p->mosq, NULL, ali->property_pack_post, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
					}
					else 
					{
						DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, ali->property_post );
						DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
						mosquitto_publish( p->mosq, NULL, ali->property_post, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
					}
				}
			}
#endif
#ifdef HAVE_FF625310004168A1_AKS
			else if ( trnspro == TRNS_PROTO_AKS_MQTT )
			{
				uint8_t totil_topic[256] = "";
				sprintf( totil_topic, "v1/%s/app/telemetry/%s", nvram_safe_get( "SN" ), p->pubtopic );
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, totil_topic );
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
				mosquitto_publish( p->mosq, NULL, totil_topic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_FF2220220408RFBP
			else if ( trnspro == TRNS_PROTO_TXY )
			{
				ct_ali_iot_t	*ali			= ct->pa.mqtt_s.ali;
				char		connect_type[128]	= "";
				sprintf( connect_type, "connect_type%d", svrchn );
				if ( nvram_match( connect_type, "1" ) )
				{
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, ali->property_pack_post );
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
					mosquitto_publish( p->mosq, NULL, ali->property_pack_post, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
				}else {
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, ali->property_post );
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
					mosquitto_publish( p->mosq, NULL, ali->property_post, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
				}
			}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
			else if ( trnspro == TRNS_PROTO_JETLINKS )
			{
				ct_ali_iot_t	*ali			= ct->pa.mqtt_s.ali;
				char		connect_type[128]	= "";
				sprintf( connect_type, "connect_type%d", svrchn );
				if ( nvram_match( connect_type, "1" ) )
				{
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, ali->property_pack_post );
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
					mosquitto_publish( p->mosq, NULL, ali->property_pack_post, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
				}else {
					uint8_t totail_topic[256] = "";
					sprintf( totail_topic, "/%s/%s/properties/report", p->productId, p->clientid );
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, totail_topic );
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
					mosquitto_publish( p->mosq, NULL, totail_topic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
				}
			}
#endif
#ifdef HAVE_FF6253300011388E
			else if ( trnspro == TRNS_PROTO_UNILINK )
			{
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", elm->data_change[svrchn - 1].datalen, p->pubtopic );
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "\nmsg = %s\n", elm->data_change[svrchn - 1].data );
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_FF625420001837F4_YK
			else if ( trnspro == TRNS_PROTO_YK_MQTT )
			{
				yk_mqtt_msg_send( ct, elm->data_change[svrchn - 1].data );
			}
#endif
#ifdef HAVE_FF62542000125940
			else if ( trnspro == TRNS_PROTO_QLS_MQTT )
			{
				FF62542000125940_Send_Data_v25( ct, elm->data_change[svrchn - 1].data );
			}
#endif
#ifdef HAVE_FF62564000194A7B
			else if ( trnspro == TRNS_PROTO_KC )
			{
				FF62564000194A7B_pack_change_data_send( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
			}
#endif
#ifdef HAVE_FF4020220713DNWO
			else if ( trnspro == TRNS_PROTO_CUSTOM_MQTT )
			{
				{
					mqtt_ff_send_DNWO( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
				}
#endif
#ifdef HAVE_FF3620200214HPJL
			else if (trnspro == TRNS_PROTO_CUSTOM_MQTT)
			{
				FF3620200214HPJL_MQTT_Send_Data_v25(ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen);
			}
#endif
#ifdef HAVE_FF4020220713DNWO
			else if (trnspro == TRNS_PROTO_CUSTOM_MQTT)
			{
				mqtt_ff_send_DNWO(ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen);
			}
#endif
#ifdef HAVE_FF6253100011046B
			else if ( trnspro == TRNS_PROTO_WPG_MQTT )
			{
				WPG_mqtt_send( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
			}
#endif
#ifdef HAVE_FF62535000239393_FG100
			else if ( trnspro == TRNS_PROTO_YD_MQTT )
			{
				plc_data_node_t		*p_elm;
				struct list_head	*list;
				struct list_head	*q;
				list_for_each_safe( list, q, &elm->plc_data_list )
				{
					p_elm = list_entry( list, plc_data_node_t, node );
					mqtt_ff_send_9393( p_elm, ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
				}
			}
#endif

#ifdef HAVE_FF62535000239393_FG100
			else if ( trnspro == TRNS_PROTO_YD_MQTT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_FF3420220524CD19
			else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_FF722022052403YI
			else if ( trnspro == TRNS_PROTO_MQTT_EDGE )
			{
				FF722022052403YI_msg_send( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
			}
#endif
#ifdef HAVE_FF1220210121KN7Q
			else if ( trnspro == TRNS_PROTO_MQTT_HM )
			{
				plc_dev_node_t *dev_elm = plc_mgmt_dev_info_get( elm->data_change[svrchn - 1].devaddr, elm );
				if ( dev_elm )
				{
					FF1220210121KN7Q_subdev_msg_send( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen, dev_elm );
				}
			}
#endif
#ifdef HAVE_FF62531000190319_MQTT
			else if ( trnspro == TRNS_PROTO_PANDA_MQTT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
#ifdef HAVE_FF6253300015819B_MQTT
			else if ( trnspro == TRNS_PROTO_IOT_MQTT )
			{
				mqtt_ff_send_v25( ct, elm->data_change[svrchn - 1].data, elm->data_change[svrchn - 1].datalen );
			}
#endif
#ifdef HAVE_FF6253300015819B_AES
			else if ( trnspro == TRNS_PROTO_AES_MQTT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, elm->data_change[svrchn - 1].datalen, elm->data_change[svrchn - 1].data, 1, false );
			}
#endif
			memset( elm->data_change[svrchn - 1].data, 0, elm->data_change[svrchn - 1].datalen );
			elm->data_change[svrchn - 1].datalen = 0;
		}
		pthread_mutex_unlock( &elm->data_change[svrchn - 1].mutex );
	}

	mqtt_io_change_report_check( ct );
}


void data_restore_check( ct_t *ct )
{
	ct_mqtt_t	*p	= &ct->pa.mqtt_s;
	int		trnspro = ct->proto;

	pthread_mutex_lock( &p->history_data.mutex );
	if ( p->history_data.send_flag )
	{
		if ( p->history_data.datalen > 0 )
		{
			if ( trnspro == TRNS_PROTO_MQTT_FF )
			{
#ifdef HAVE_FF9020230208426O
				FF9020230208426O_History_Send( ct, p->history_data.data, p->history_data.datalen );
#elif HAVE_SMTGW_ITERATION
				mqtt_topic_msg_restore_send( ct );
#else
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
#endif
			}
			else if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
			{
				FF_MQTT_Report_History_Data_V25( p, p->history_data.data );
			}
			else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
			else if(trnspro == TRNS_PROTO_HUAWEI_IOTDA) {
				huawei_iotdata_history_msg_send(ct, p->history_data.data, p->history_data.datalen);
			}
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
			else if(trnspro == TRNS_IOT_PLATFORM_ACCESS_PROTOCOL) {
				iot_mqtt_history_data_send(ct, p->history_data.data, p->history_data.datalen);
			}
#endif
#ifdef HAVE_FF1220210121KN7Q
			else if ( trnspro == TRNS_PROTO_MQTT_HM )
			{
				FF1220210121KN7Q_history_msg_send( p, p->history_data.data, p->history_data.datalen );
			}
#endif
#ifdef HAVE_MQTT_ONENET
			else if ( trnspro == TRNS_PROTO_ONENET || trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
			{
				if ( trnspro == TRNS_PROTO_ONENET_STUDIO )
				{
					ct_ali_iot_t	*ali			= ct->pa.mqtt_s.ali;
					char		connect_type[128]	= "";
					sprintf( connect_type, "connect_type%d", ct->idx + 1 );
					if ( nvram_match( connect_type, "1" ) )
					{
						DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n", p->history_data.datalen, ali->property_pack_post );
						mosquitto_publish( p->mosq, NULL, ali->property_pack_post, p->history_data.datalen, p->history_data.data, 1, false );
					}else {
						DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->pubtopic = %s\n", p->pubtopic );
						mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
					}
					sleep( 2 );
				}else {
					DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->pubtopic = %s\n", p->pubtopic );
					mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
				}
			}
#endif
#ifdef HAVE_FF62533000243162
			else if ( trnspro == TRNS_PROTO_KANEDA )
			{
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->pubtopic = %s\n", p->pubtopic );
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF62551000197E1D
			else if ( trnspro == TRNS_PROTO_YYXT )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->pubtopic = %s\n", p->pubtopic );
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF6251100081521B
			else if ( trnspro == TRNS_PROTO_XASN )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->history = %s\n", p->history );
				mosquitto_publish( p->mosq, NULL, p->history, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF62536000162198_2
			else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
			{
				if ( strstr( p->history_data.data, "boxName" ) != NULL )
				{
					DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->tp_event = %s\n", p->tp_event );
					mosquitto_publish( p->mosq, NULL, p->tp_event, p->history_data.datalen, p->history_data.data, 1, false );
				}else {
					DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->tp_event = %s\n", p->tp_event );
					mosquitto_publish( p->mosq, NULL, p->tp_event, p->history_data.datalen, p->history_data.data, 1, false );
				}
			}
#endif
#ifdef HAVE_FF625310015053EB
			else if ( trnspro == TRNS_PROTO_CTWING )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->pubtopic = %s\n", p->pubtopic );
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF8520230417O8CI
			else if ( trnspro == TRNS_PROTO_YSD_MQTT )
			{
				uint8_t topic[256] = "";
				sprintf( topic, "mqtt/moinitor/%s/Record", p->clientid );
				mosquitto_publish( p->mosq, NULL, topic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
			else if ( trnspro == TRNS_PROTO_ALI_YUN )
			{
				ct_ali_iot_t	*ali			= ct->pa.mqtt_s.ali;
				char		connect_type[128]	= "";
				sprintf( connect_type, "connect_type%d", ct->idx + 1 );
				if ( nvram_match( connect_type, "1" ) )
				{
					DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->property_pack_post = %s\n", ali->property_pack_post );
					if ( strstr( p->history_data.data, "thing.event.property.pack.post" ) )
					{
						mosquitto_publish( p->mosq, NULL, ali->property_pack_post, p->history_data.datalen, p->history_data.data, 1, false );
					}
				}else {
					DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->property_post = %s\n", ali->property_post );
					if ( strstr( p->history_data.data, "thing.event.property.post" ) )
					{
						mosquitto_publish( p->mosq, NULL, ali->property_post, p->history_data.datalen, p->history_data.data, 1, false );
					}
				}
			}
#endif
#ifdef HAVE_FF2220220408RFBP
			else if ( trnspro == TRNS_PROTO_TXY )
			{
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->pubtopic = %s\n", p->pubtopic );
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
			else if ( trnspro == TRNS_PROTO_JETLINKS )
			{
				FF62532000562275_JETLINK_history_data_send( ct );
			}
#endif
#ifdef HAVE_FF62535000239393_FG100
			else if ( trnspro == TRNS_PROTO_YD_MQTT )
			{
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->pubtopic = %s\n", p->pubtopic );
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF625310004168A1_AKS
			else if ( trnspro == TRNS_PROTO_AKS_MQTT )
			{
				uint8_t totil_topic[256] = "";
				sprintf( totil_topic, "v1/%s/app/telemetry/%s", nvram_safe_get( "SN" ), p->pubtopic );
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "totil_topic = %s\n", totil_topic );
				mosquitto_publish( p->mosq, NULL, totil_topic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF6253300011388E
			else if ( trnspro == TRNS_PROTO_UNILINK )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->property_post = %s\n", p->pubtopic );
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#if defined(HAVE_FF625410001196A0)
			else if ( trnspro == TRNS_PROTO_MIXIOT )
			{
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->pubtopic = %s\n", p->pubtopic );
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
			else if ( trnspro == TRNS_PROTO_ROMA )
			{
				/*DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"\n  pubtopic = %s, store buf :%s\n",p->pubtopic,p->history_data.data); */
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_YFGW
			else if ( trnspro == TRNS_PROTO_YFGW )
			{
				DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "p->history = %s\n", p->batch );
				mosquitto_publish( p->mosq, NULL, p->batch, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF3420220524CD19
			else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF62531000190319_MQTT
			else if ( trnspro == TRNS_PROTO_PANDA_MQTT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF9920230928Z1M9
			else if ( trnspro == TRNS_PROTO_MQTT_ZF )
			{
				FF9920230928Z1M9_history_check_send( ct );
			}
#endif
#ifdef HAVE_FF6253300015819B_MQTT
			else if ( trnspro == TRNS_PROTO_IOT_MQTT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
#ifdef HAVE_FF6253300015819B_AES
			else if ( trnspro == TRNS_PROTO_AES_MQTT )
			{
				mosquitto_publish( p->mosq, NULL, p->pubtopic, p->history_data.datalen, p->history_data.data, 1, false );
			}
#endif
			memset( p->history_data.data, 0, sizeof(HISTORY_BUF_LEN) );
			p->history_data.datalen = 0;
		}
		p->history_data.send_flag = 0;
	}
	pthread_mutex_unlock( &p->history_data.mutex );
}


void mqtt_periodic_reporting( int trnspro, int svrchn )
{
	if ( trnspro == TRNS_PROTO_BAIDU_IOT )
	{
		Baidu_Iot_Periodic_Reporting( &ct[svrchn - 1] );
	}  else if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
	{
#ifdef HAVE_FF62533000172974
		FF62533000172974_Pack_Report_Data_V25( &ct[svrchn - 1] );
#elif HAVE_SMTGW_V26
		mqtt_report_all_v26( &ct[svrchn - 1] );
#else
		FF_MQTT_Pack_Report_Data_V25( &ct[svrchn - 1] );
#endif
	}  else if ( trnspro == TRNS_PROTO_MQTT_PUAOYUN )
	{
		report_puao_yun_msg( &ct[svrchn - 1] );
	}
#ifdef HAVE_FF62533000243162
	else if ( trnspro == TRNS_PROTO_KANEDA )
	{
		kaneda_report_all_v25( &ct[svrchn - 1] );
	}
#endif
	else if ( trnspro == TRNS_PROTO_MQTT_TRNS )
	{
		;
	}
#ifdef HAVE_GENYUN
	else if ( trnspro == TRNS_PROTO_GENYUN )
	{
		genyun_report_all_v25( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF62536000162198
	else if ( trnspro == TRNS_PROTO_ZHENG_BANG )
	{
		report_ff_msg_all_v25_Bang( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF62536000162198_2
	else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
	{
		Zhengbangyun_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF62551000197E1D
	else if ( trnspro == TRNS_PROTO_YYXT )
	{
		yyxt_report_all_v25( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
	else if ( trnspro == TRNS_PROTO_ALI_YUN )
	{
		Ali_Iot_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF2220220408RFBP
	else if ( trnspro == TRNS_PROTO_TXY )
	{
		Tengxunyun_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif

#ifdef HAVE_FF6253300011388E
	else if ( trnspro == TRNS_PROTO_UNILINK )
	{
		Unilink_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_YFGW
	else if ( trnspro == TRNS_PROTO_YFGW )
	{
		YFGW_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_MQTT_ONENET
	else if ( trnspro == TRNS_PROTO_ONENET
		  || trnspro == TRNS_PROTO_ONENET_IOT
		  || trnspro == TRNS_PROTO_ONENET_STUDIO )
	{
		Onenet_Report_All_v25( trnspro, &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF6251100081521B
	else if ( trnspro == TRNS_PROTO_XASN )
	{
		xasn_report_all_v25( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF625410001196A0
	else if ( trnspro == TRNS_PROTO_MIXIOT )
	{
		MIXIOT_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
	else if ( trnspro == TRNS_PROTO_ROMA )
	{
		Roma_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF62533000233ACD
	else if ( trnspro == TRNS_PROTO_YUNKE_HAIRONG )
	{
		Hairong_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_MQTT_DAZK
	else if ( trnspro == TRNS_PROTO_DAZK )
	{
		DAZK_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF7980000009287F
	else if ( trnspro == TRNS_PROTO_ITALY_MQTT )
	{
		FF7980000009287F_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF1220210121KN7Q
	else if ( trnspro == TRNS_PROTO_MQTT_HM )
	{
		FF1220210121KN7Q_report( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF3420220524CD19
	else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
	{
		RUBAN_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF625420001837F4_YK
	else if ( trnspro == TRNS_PROTO_YK_MQTT )
	{
		yk_msg_report( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_HUAWEI_IOTDA
	else if ( trnspro == TRNS_PROTO_HUAWEI_IOTDA )
	{
		huawei_iotdata_properties_report( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF62542000125940
	else if ( trnspro == TRNS_PROTO_QLS_MQTT )
	{
		FF62542000125940_Pack_Report_Data( &ct[svrchn - 1] );
	}
#endif
#ifdef  HAVE_FF62564000194A7B
	else if ( trnspro == TRNS_PROTO_KC )
	{
		FF62564000194A7B_Report( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF625310015053EB
	else if ( trnspro == TRNS_PROTO_CTWING )
	{
		Ctwing_Report_All_v25( &ct[svrchn - 1], 0 );
	}
#endif
#ifdef HAVE_FF625310012896D7_LIKONG
	else if ( trnspro == TRNS_PROTO_LIKONG )
	{
		lk_report( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF4020220713DNWO
	else if ( trnspro == TRNS_PROTO_CUSTOM_MQTT )
	{
		FF4020220713DNWO_msg_report( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF6253100011046B
	else if ( trnspro == TRNS_PROTO_WPG_MQTT )
	{
		WPG_periodic_msg_report( &ct[svrchn - 1] );
	}
#endif

#ifdef HAVE_FF62535000239393_FG100
	else if ( trnspro == TRNS_PROTO_YD_MQTT )
	{
		/*FF62535000239393_FG100_msg_report(&ct[svrchn-1]); */
		FF62535000239393_FG100_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_GEN_YUN_V4
	else if ( trnspro == TRNS_PROTO_GENYUN_V4 )
	{
		genyun_v4_report( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF3820230308VGNK
	else if ( trnspro == TRNS_PROTO_WZSW )
	{
		FF3820230308VGNK_report( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_CTWING_NEW
	else if ( trnspro == TRNS_PROTO_CTWING_NEW )
	{
		ctwing_report_msg_all( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF9920221027C2KV
	else if ( trnspro == TRNS_PROTO_FZSW )
	{
		FF9920221027C2KV_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF62536000139F7C
	else if ( trnspro == TRNS_PROTO_LKPT )
	{
		FF62536000139F7C_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF3820230308VGNK
	else if ( trnspro == TRNS_PROTO_WZSW )
	{
		FF3820230308VGNK_report( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF62531000190319_MQTT
	else if ( trnspro == TRNS_PROTO_PANDA_MQTT )
	{
		FF62531000190319_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF8520230417O8CI
	else if ( trnspro == TRNS_PROTO_YSD_MQTT )
	{
		YSD_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF9920230928Z1M9
	else if ( trnspro == TRNS_PROTO_MQTT_ZF )
	{
		FF9920230928Z1M9_report_all( &ct[svrchn - 1] );
	}
#endif

#ifdef HAVE_AK_MQTT
	else if ( trnspro == TRNS_PROTO_MQTT_YK )
	{
		yk_mqtt_data_report_all( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF625310004168A1_AKS
	else if ( trnspro == TRNS_PROTO_AKS_MQTT )
	{
		AKS_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
	else if ( trnspro == TRNS_PROTO_JETLINKS )
	{
		FF62532000562275_JETLINK_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF3620220217P3WK
	else if (trnspro == TRNS_PROTO_CY){
		cy_report_ff_msg_all_v25(&ct[svrchn - 1]);
	}
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	else if(trnspro == TRNS_IOT_PLATFORM_ACCESS_PROTOCOL) {
		iot_properties_report(&ct[svrchn - 1]);
	}
#endif
#ifdef HAVE_FF6253300015819B_AES
	else if ( trnspro == TRNS_PROTO_AES_MQTT )
	{
		FF6253300015819B_AES_Periodic_Reporting( &ct[svrchn - 1] );
	}
#endif
	else
	{
#ifdef HAVE_FF6253100070470A
		report_FF6253100070470A_all( &ct[svrchn - 1] );
#elif HAVE_LK
		lk_report_msg( &ct[svrchn - 1] );
#elif HAVE_FF62544000177E9E
		FF62544000177E9E_report( &ct[svrchn - 1] );
#elif HAVE_FF0420211209DXGL
		FF0420211209DXGL_Report( &ct[svrchn - 1] );
#elif HAVE_FF91202111305171
		FF91202111305171_report( &ct[svrchn - 1] );
#elif HAVE_FF27202111292Y68
		FF27202111292Y68_report_mqtt_msg( &ct[svrchn - 1], 0, NULL );
#elif HAVE_FF2020211109ZZJ5
		FF2020211109ZZJ5_msg_report( &ct[svrchn - 1] );
#elif HAVE_FF62542000103358
		;
#elif HAVE_FF722022052403YI
		FF722022052403YI_report( &ct[svrchn - 1] );
#elif HAVE_FF62533000172974
		FF62533000172974_report_ff_msg_all_v25( &ct[svrchn - 1] );
#elif HAVE_FF5620211129SI74
		FF5620211129SI74_Report( &ct[svrchn - 1] );
#elif HAVE_FF7120200623S31L
		FF7120200623S31L_Report( &ct[svrchn - 1] );
#elif HAVE_FF6254300033564C
		FF6254300033564C_Report( &ct[svrchn - 1] );
#elif HAVE_FF4120230328CHHR
		if ( trnspro == TRNS_PROTO_MQTT_FF )
		{
			FF4120230328CHHR_Pack_Report_Data_V25( &ct[svrchn - 1] );
		}
#elif HAVE_FF62561000158A92
		if ( trnspro == TRNS_PROTO_MQTT_FF )
		{
			FF62561000158A92_Periodic_Reporting( &ct[svrchn - 1] );
		}
#elif HAVE_FF6252100019923C_THINGSBOARD
		if ( trnspro == TRNS_PROTO_MQTT_FF )
		{
			THINGSBOARD_Periodic_Reporting( &ct[svrchn - 1] );
		}
#elif HAVE_FF62544000359005
		if ( trnspro == TRNS_PROTO_MQTT_FF )
		{
			FF62544000359005_Periodic_Reporting( &ct[svrchn - 1] );
		}
#elif HAVE_FF3620220217P3WK
		if ( trnspro == TRNS_PROTO_MQTT_FF )
		{
			FF3620220217P3WK_Periodic_Reporting( &ct[svrchn - 1] );
		}
#else
#ifdef HAVE_SMTGW_V26
		mqtt_report_all_v26( &ct[svrchn - 1] );
#elif  HAVE_FF3720200421ESEJ
		FF3720200421ESEJ_Pack_Report_Data( &ct[svrchn - 1] );
#elif HAVE_FF9020230208426O
		FF9020230208426O_Periodic_Reporting( &ct[svrchn - 1] );
#elif HAVE_FF7820211207XN78
		FF7820211207XN78_Periodic_Reporting( &ct[svrchn - 1] );
#else
		report_ff_msg_all_v25( &ct[svrchn - 1] );
#endif
#endif
	}
}


void mqtt_heartbeat_reporting( int trnspro, int svrchn, struct mosquitto *mosq, ct_mqtt_t *p )
{
	if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
	{
		FF_MQTT_send_hrt_v25( p );
	}else if ( trnspro == TRNS_PROTO_MQTT_PUAOYUN )
	{
		mqtt_puao_yun_send_hrt( &ct[svrchn - 1] );
	}
#ifdef HAVE_FF625420001837F4_YK
	else if ( trnspro == TRNS_PROTO_YK_MQTT )
	{
		;
	}
#endif
#ifdef HAVE_FF62536000162198
	else if ( trnspro == TRNS_PROTO_ZHENG_BANG )
	{
		zheng_bang_yun_send_hrt( p );
	}
#endif
#ifdef HAVE_FF6253300011388E
	else if ( trnspro == TRNS_PROTO_UNILINK )
	{
		char connect_type[128] = "";
		sprintf( connect_type, "connect_type%d", svrchn );
		if ( nvram_match( connect_type, "1" ) )
		{
			Unilink_Check_Subdev_Connect_Proc( &ct[svrchn - 1] );
		}
	}
#endif
#ifdef HAVE_HUAWEI_IOTDA
	else if ( trnspro == TRNS_PROTO_HUAWEI_IOTDA )
	{
		;
	}
#endif
#ifdef HAVE_FF7980000009287F
	else if ( trnspro == TRNS_PROTO_ITALY_MQTT )
	{
		FF7980000009287F_Heart_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF1220210121KN7Q
	else if ( trnspro == TRNS_PROTO_MQTT_HM )
	{
		;
	}
#endif
#ifdef HAVE_GEN_YUN_V4
	else if ( trnspro == TRNS_PROTO_GENYUN_V4 )
	{
		;
	}
#endif
#ifdef HAVE_FF3420220524CD19
	else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
	{
		RUBAN_Heart_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF62564000194A7B
	else if ( trnspro == TRNS_PROTO_KC )
	{
		;
	}
#endif
#ifdef HAVE_FF625310012896D7_LIKONG
	else if ( trnspro == TRNS_PROTO_LIKONG )
	{
		lk_heart_report( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF625350005989AD_G100
	else if ( trnspro == TRNS_PROTO_QZDX )
	{
		if ( ct[svrchn - 1].pa.mqtt_s.login_flag == 0 )
		{
			FF625350005989AD_send_login( &ct[svrchn - 1] );
		}
	}
#endif
#ifdef HAVE_MQTT_CGY2
	else if ( trnspro == TRNS_PROTO_CGY )
	{
		cgy_heart_reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF722022052403YI
	else if ( trnspro == TRNS_PROTO_MQTT_EDGE )
	{
		FF722022052403YI_Heart_Reporting( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_CTWING_NEW
	else if ( trnspro == TRNS_PROTO_CTWING_NEW )
	{
		;
	}
#endif
#ifdef HAVE_FF9920230928Z1M9
	else if ( trnspro == TRNS_PROTO_MQTT_ZF )
	{
		;
	}
#endif
#ifdef HAVE_AK_MQTT
	else if ( trnspro == TRNS_PROTO_MQTT_YK )
	{
		;
	}
#endif
	else if ( trnspro == TRNS_PROTO_MQTT_FF )
	{
#if defined(HAVE_FF6253100070470A) || defined(HAVE_FF2620201009IRML) || defined(HAVE_LK) \
		|| defined(HAVE_FF62544000177E9E) || defined(HAVE_FF27202111292Y68) || defined(HAVE_FF2020211109ZZJ5) \
		|| defined(HAVE_FF3820230308VGNK) || defined(HAVE_FF4120230328CHHR)
		;
#elif HAVE_FF7120200623S31L
		FF7120200623S31L_Heart_Reporting( &ct[svrchn - 1] );
#elif HAVE_FF04202002146LS0
		FF04202002146LS0_HeartBeat_Report( p );
#else
		send_ff_hrt_v25( mosq );
#endif
	}
#ifdef HAVE_FF625610001202D2_FNR200
	else if(trnspro == TRNS_PROTO_ZTE_IP_SOLIDIFIED) {
		send_zte_hrt(p);
	}
	else if(trnspro == TRNS_PROTO_ZTE_VXLAN) {
		if(strcmp(p->cpe_state,"accessed") == 0){
			send_zte_vxlan_hrt(p);
		}
	}
#endif
}

void report_puao_yun( ct_mqtt_t *p, int trnspro, int svrchn, time_t timenow )
{
	if ( trnspro == TRNS_PROTO_MQTT_PUAOYUN )
	{
		if ( p->rgststat == 0 )
		{
			if ( timenow - p->rgst_time >= 5 )
			{
				p->rgst_time = timenow;
				mqtt_puao_yun_send_rgst( &ct[svrchn - 1] );
			}
		}
	}
}


void mqtt_report_history_data( ct_t *ct )
{
	ct_mqtt_t *p = NULL;
	p = &ct->pa.mqtt_s;
	int trnspro = ct->proto;
	if ( restore_packlen > 0 )
	{
		if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
		{
			FF_MQTT_Report_History_Data_V25( p, restore_packbuf );
		}
#ifdef HAVE_FF625420001837F4_YK
		else if ( trnspro == TRNS_PROTO_YK_MQTT )
		{
			yk_history_data_report( ct, restore_packbuf );
		}
#endif
#ifdef HAVE_FF4120230328CHHR
		else if ( trnspro == TRNS_PROTO_MQTT_FF )
		{
			APP_TRACE( "[%s] [%s] [%d] restore_packbuf=%s ", __FILE__, __func__, __LINE__, restore_packbuf );
			FF4120230328CHHR_history_data_report( ct, restore_packbuf, restore_packlen );
		}
#endif
		else {
			mosquitto_publish( p->mosq, NULL, p->pubtopic, restore_packlen, restore_packbuf, 1, false );
		}
		restore_packlen = 0;
		memcpy( restore_packbuf, 0, restore_packlen );
	}
}


void mqtt_misc_env( ct_t *ct )
{
#ifdef HAVE_FF7980000009287F
	FF7980000009287F_env_check( ct );
#endif
#ifdef HAVE_FF62542000103358
	FF62542000103358_data_report_check( ct );
#endif
#ifdef HAVE_FF1220210121KN7Q
	FF1220210121KN7Q_env_check( ct );
#endif
#ifdef HAVE_GEN_YUN_V4
	genyun_v4_env_check( ct );
#endif
#ifdef HAVE_FF3820230308VGNK
	FF3820230308VGNK_env_hander( ct );
#endif
#ifdef HAVE_FF62511000508AE8
	FF62511000508AE8_flip_do_time( ct );
	FF62511000508AE8_flip_relay_time( ct );
#endif
#ifdef HAVE_IOT_PLATFORM_ACCESS_PROTOCOL
	iot_dev_online_check( ct);
#endif
}


void on_misc_callback_v25( struct mosquitto *mosq, void *obj, int mid )
{
	int		svrchn	= mosq_match( mosq );
	ct_mqtt_t	*p	= NULL;
	if ( svrchn > 0 )
	{
		p = &ct[svrchn - 1].pa.mqtt_s;
	}  else{
		DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "svrchn no match!!!" );
		return MOSQ_ERR_SUCCESS;
	}
	int pi = p->mqtt_keepalive;
#ifdef HAVE_FF62533000233ACD
	pi = 1;
#endif
	int trnspro = ct[svrchn - 1].proto;

#ifdef HAVE_MQTT_TRNS
	if ( trnspro == TRNS_PROTO_MQTT_FF )
	{
		if ( p->trnslen > 0 )
		{
			char trnsmsg[1024] = "";
			DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->trnsbuf = \n" );
			SMTGW_LOG_DUMP_BUFFER( LOG_LEVEL_DEBUG, p->trnslen, p->trnsbuf );
			mosquitto_publish( p->mosq, NULL, p->pubtopic, p->trnslen, p->trnsbuf, 1, false );
		}
		memset( p->trnsbuf, 0, sizeof(p->trnsbuf) );
		p->trnslen = 0;
	}
#endif

	time_t timenow;
	time( &timenow );

	if ( nvram_match( "disable_mqtt_hrt", "1" ) )
	{
		p->last_time_hrt = timenow;
	}

	int keepmqttalived = atoi(nvram_default_get("mqttreport1", "10"));

	mqtt_report_history_data(&ct[svrchn - 1]);
	data_change_check(trnspro, svrchn, &ct[svrchn - 1]);
	data_restore_check(&ct[svrchn - 1]);
// #ifdef HAVE_FF7820211207XN78
//	FF7820211207XN78_env_check(&ct[svrchn-1]);
// #endif
#ifdef HAVE_SMTGW_ITERATION
	rule_engine_alram_check(&ct[svrchn - 1]);
#endif
#ifdef HAVE_FF7820211207XN78
	char aplpro[32] = "";
	sprintf( aplpro, "aplpro%s", nvram_safe_get( "chn" ) );
	if ( nvram_match( aplpro, "2" ) )
	{
		FF7820211207XN78_env_check( &ct[svrchn - 1] );
	}else
#endif
	mqtt_misc_env( &ct[svrchn - 1] );

	if ( pi != 0 )
	{
#ifdef HAVE_FF6251100081521B
		report_xasn( p, trnspro, svrchn, timenow );
#else
		if ( abs( timenow - p->last_time_report ) >= pi )
		{
			p->last_time_report = timenow;
			mqtt_periodic_reporting( trnspro, svrchn );
		}
#endif
	}
#ifdef HAVE_FF6620231109EUWD
	time_t pqmtc_timenow;
	for(int i = 0; i < distinct_count; i++)
	{
		time(&pqmtc_timenow);
		if(abs(pqmtc_timenow - p->pqmtc_last_time_report[i]) >= unique_numbers[i])
		{
			p->pqmtc_last_time_report[i] = pqmtc_timenow;
			pqmtc_report_msg_all(&ct[svrchn - 1],unique_numbers[i]);
		}
		// SMTGW_LOG(LOG_LEVEL_DEBUG, "unique_numbers[i]:%d 相减：%d pqmtc_timenow:%d,pqmtc_last_time_report:%d",unique_numbers[i],abs(pqmtc_timenow - p->pqmtc_last_time_report[i]),pqmtc_timenow,p->pqmtc_last_time_report[i]);
	}
#endif
	int heatbeattime = 60;
#if defined(HAVE_FF3420220524CD19)
	heatbeattime = atoi( p->mqtt_heatbeattime );
#elif HAVE_FF7120200623S31L
	heatbeattime = atoi( nvram_default_get( "mqtt_heatbeattime", "10" ) );
#elif HAVE_FF7980000009287F
	if ( trnspro == TRNS_PROTO_ITALY_MQTT || trnspro == TRNS_PROTO_FF_MQTT_NEW )
	{
		heatbeattime = atoi( p->mqtt_heatbeattime );
	}
#elif HAVE_FF722022052403YI
	if ( trnspro == TRNS_PROTO_MQTT_EDGE )
	{
		heatbeattime = atoi( p->mqtt_heatbeattime );
	}
#endif

	if ( abs( timenow - p->last_time_hrt ) >= heatbeattime )
	{
#if !defined(HAVE_FF94202209027B26) && !defined(HAVE_FF9020230208426O) && !defined(HAVE_FF6252100019923C_THINGSBOARD)
		p->last_time_hrt = timenow;
		mqtt_heartbeat_reporting( trnspro, svrchn, mosq, p );
#endif
	}
#ifdef HAVE_FF9020230208426O
	if ( ct[svrchn - 1].proto == TRNS_PROTO_MQTT_FF )
	{
		int time_token = atoi( nvram_default_get( "time_token", "86400" ) );
		if ( abs( timenow - p->last_time_token ) >= time_token )
		{
			FF9020230208426O_get_auth( &ct[svrchn - 1] );
		}
		if ( abs( timenow - p->last_time_token ) >= 60 )
		{
			if ( p->time_token != 1 )
			{
				FF9020230208426O_get_auth( &ct[svrchn - 1] );
			}
		}
	}
#endif
#ifdef HAVE_FF62536000162198_2
	report_zhengbang( p, trnspro, svrchn, timenow );
#endif
#ifdef HAVE_TURKISH
	report_modbus_buff_data(p,  trnspro,  svrchn,  timenow);
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
	report_aliyun( &ct[svrchn - 1], trnspro, svrchn, timenow );
#endif
#ifdef HAVE_FF2220220408RFBP
	report_Tengxunyun( &ct[svrchn - 1], trnspro, svrchn, timenow );
#endif
#ifdef HAVE_MQTT_CGY2
	report_cgy( &ct[svrchn - 1], trnspro, svrchn, timenow );
#endif
#ifdef HAVE_MQTT_ONENET
	report_onenet( &ct[svrchn - 1], trnspro, svrchn, timenow );
#endif
	if (abs(timenow - p->last_time_keepalive) >= keepmqttalived)
	{
		p->last_time_keepalive = timenow;
		smtgw_set_mqtt_time();
	}
	if (abs(timenow - p->check_ack_timeout)>= heatbeattime*2)
	{
		p->check_ack_timeout = timenow;
		if(!nvram_match("check_mqtt_ack_disable","1")) {
			return MOSQ_ERR_INVAL;
		}
	}
	report_puao_yun(p, trnspro, svrchn, timenow);
#ifdef HAVE_FF625310015053EB
	report_CTWING( &ct[svrchn - 1], svrchn, trnspro, timenow );
#endif
#ifdef HAVE_FF8520200404P0LL_2
	report_SANYUN( &ct[svrchn - 1], svrchn, trnspro );
#endif
#ifdef HAVE_FF9020210511VNRB_FG100
	if ( nvram_match( "plc_write_iret", "1" ) )
	{
		send_data_to_platform( &ct[svrchn - 1], mosq );
	}
#endif
#ifdef HAVE_FF0220230411CPN4
	char manufacturer[64] = "";
	sprintf( manufacturer, "manufacturer%s", nvram_safe_get( "chn" ) );
	if ( nvram_match( manufacturer, "4" ) )
	{
		if ( nvram_match( "mudbus_get_to_mqtt", "1" ) )
		{
			nvram_set( "mudbus_get_to_mqtt", "0" );
			DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, " mudbus_get_to_mqtt" );
			report_ff_msg_all_v25( &ct[svrchn - 1] );
		}
	}
#endif
#ifdef HAVE_FF625350005989AD_G100
	if ( trnspro == TRNS_PROTO_QZDX )
	{
		if ( timenow - p->last_time_baseinfo >= 120 )
		{
			p->last_time_baseinfo = timenow;
			if ( ct[svrchn - 1].pa.mqtt_s.login_flag == 1 )
			{
				FF625350005989AD_send_baseinfo( &ct[svrchn - 1], 0 );
			}
		}
	}
#endif
#ifdef HAVE_MQTT_ONENET
	if ( trnspro == TRNS_PROTO_ONENET_STUDIO )
	{
		Onenet_Curr_Send( &ct[svrchn - 1] );
	}
#endif
#ifdef HAVE_FF8920211022V0OX
	if ( trnspro == TRNS_PROTO_MQTT_FF )
	{
		uint8_t device_status_en_str[32]	= "";
		uint8_t device_status_itv_str[32]	= "";
		sprintf( device_status_en_str, "device_status_en%d", svrchn );
		sprintf( device_status_itv_str, "device_status_itv%d", svrchn );
		if ( nvram_match( device_status_en_str, "1" ) )
		{
			int device_status_itv = atoi( nvram_default_get( device_status_itv_str, "10" ) );
			if ( timenow - p->last_device_status_time >= device_status_itv )
			{
				p->last_device_status_time = timenow;
				FF8920211022V0OX_send_device_status( &ct[svrchn - 1] );
			}
		}
	}
#endif
#ifdef HAVE_FF625610001202D2_FNR200
	if(trnspro == TRNS_PROTO_ZTE_VXLAN) {
		if(!strcmp(p->cpe_state,"accessing"))
		{
			if(timenow-p->connect_timeout >= 5) {
				p->connect_timeout = timenow;
				my_zte_vxlan_connect_handler(&ct[svrchn-1].pa.mqtt_s);
			}
		}
	}
#endif
	return MOSQ_ERR_SUCCESS;
}


#ifdef HAVE_FF9120200214W6ER
int FF9120200214W6ER_pack_ff_json_head_v25(unsigned char *buf, ct_t *ct, unsigned char *pid, unsigned char *seq, unsigned char *gid, unsigned char *eid, unsigned char *plc_id,unsigned char *dev_ismanualenter)
{
	int		idx = 0, ret = 0;
	ct_mqtt_t	*p = &ct->pa.mqtt_s;

	ret += sprintf( buf, "{" );
	{
		ret	+= sprintf( buf + ret, "\"PID\":%s,", pid );
		ret	+= sprintf( buf + ret, "\"Seq\":\"%s\",", seq );
		ret	+= sprintf( buf + ret, "\"GID\":\"%s\",", gid );
		ret	+= sprintf( buf + ret, "\"UNAME\":\"%s\",", p->mqtt_username );
		ret	+= sprintf( buf + ret, "\"UPASS\":\"%s\",", p->mqtt_pswd );

		char iccid[128] = "null";
		strcpy( iccid, nvram_safe_get( "iccid" ) );

		if ( !strcmp( iccid, "" ) )
		{
			strcpy( iccid, nvram_safe_get( "bkup_iccid" ) );
		}
		ret	+= sprintf( buf + ret, "\"SIM\":\"%s\",", iccid );
		ret	+= sprintf( buf + ret, "\"SlaveId\":%s,", plc_id );
		if(strlen(dev_ismanualenter) > 0)
		{
			ret += sprintf(buf + ret, "\"IsManualEnter\":%d,", atoi(dev_ismanualenter));
		}
		ret += sprintf(buf + ret, "\"EID\":\"%s\",", eid);
		ret	+= sprintf( buf + ret, "\"Registers\":" );
		ret	+= sprintf( buf + ret, "[" );
	}

	return ret;
}


#endif
#ifdef HAVE_FF6255000124101E
int pack_ff_json_head_v25( unsigned char *buf, ct_t *ct )
{
	int		idx = 0, ret = 0;
	unsigned char	timebuf[64]	= "";
	ct_mqtt_t	*p		= &ct->pa.mqtt_s;
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	ret += sprintf( buf, "{" );

	{
		ret	+= sprintf( buf + ret, "\"op\":1," );
		ret	+= sprintf( buf + ret, "\"to\":\"/in-cse/%s/%s\",", p->mqtt_aename, p->mqtt_eventname );
		ret	+= sprintf( buf + ret, "\"fr\":\"/in-cse/%s\",", p->mqtt_aename );
		ret	+= sprintf( buf + ret, "\"rqi\":\"1234\"," );
		ret	+= sprintf( buf + ret, "\"ty\":7," );
		ret	+= sprintf( buf + ret, "\"pc\":{" );
		ret	+= sprintf( buf + ret, "\"m2m:event\":{" );
		ret	+= sprintf( buf + ret, "\"lbl\":\"lable\"," );
		ret	+= sprintf( buf + ret, "\"cnf\":\"0\"," );
#if 1 /* def HAVE_FF6255000124101E_2 */
		ret += sprintf( buf + ret, "\"con\":{" );
#else
		ret += sprintf( buf + ret, "\"con\":[" );
#endif
	}

	return ret;
}
#elif defined(HAVE_FF052023111658JO)
int pack_ff_json_head_v25(unsigned char *buf, ct_t *ct)
{
	int idx = 0, ret = 0;
	unsigned char timebuf[64] = "";
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	GetTimeStamp(timebuf, TRNS_PROTO_MQTT_FF);

	time_t timep;
	time(&timep);

	ret += sprintf(buf + ret, "{\"collect_time\":\"%d\",", timep);
	ret += sprintf(buf + ret, "\"topic\":\"%s\",", p->pubtopic);
	ret += sprintf(buf + ret, "\"siteName\":\"%s\",", p->mqtt_siteName);
	ret += sprintf(buf + ret, "\"siteType\":\"%s\",", p->mqtt_siteType);
	ret += sprintf(buf + ret, "\"devices\":[");

	//ret += sprintf(buf, "{");
	//ret += sprintf(buf + ret, "\"collect_time\":\"%d\",", timep);
	ret += sprintf(buf + ret, "{\"collect_time\":\"%d\",", timep);
	ret += sprintf(buf + ret, "\"deviceName\":\"%s\",", p->mqtt_deviceName);
	ret += sprintf(buf + ret, "\"deviceType\":\"%s\",", p->mqtt_deviceType);
	ret += sprintf(buf + ret, "\"csu_type\":\"%s\",", p->mqtt_csu_type);
	ret += sprintf(buf + ret, "\"deviceIP\":\"%s\",", nvram_safe_get("wan_ipaddr"));
	ret += sprintf(buf + ret, "\"attributes\":[],");
	ret += sprintf(buf + ret, "\"telemetry\":[");

	return ret;
}
#else
int pack_ff_json_head_v25(unsigned char *buf, ct_t *ct)
{
	int idx = 0, ret = 0;
#if defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	return ret;
#endif
	unsigned char timebuf[64] = "";
	ct_mqtt_t	*p		= &ct->pa.mqtt_s;
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	ret += sprintf( buf, "{" );

#ifdef HAVE_FF62542000107789
	ret += sprintf( buf + ret, "\"properties\":{" );
#endif
#ifdef HAVE_FF62536000162198
	if ( ct->proto == TRNS_PROTO_ZHENG_BANG )
	{
		ret += sprintf( buf + ret, "\"type\":\"102\"," );

		ret	+= sprintf( buf + ret, "\"time\":\"%s\",", timebuf );
		ret	+= sprintf( buf + ret, "\"data\":[" );
	}else
#endif
#ifdef HAVE_FF1120221107APSU
	if ( ct->proto == TRNS_PROTO_MQTT_FF )
	{
		ret	+= sprintf( buf + ret, "\"did\":\"%s\",", p->clientid );
		ret	+= sprintf( buf + ret, "\"utime\":\"%s\",", timebuf );
		ret	+= sprintf( buf + ret, "\"content\":[" );
	}else
#endif
	{
#ifdef HAVE_FF0420211209DXGL
		GetTimeStamp( timebuf, 0x97 );
		ret	+= sprintf( buf + ret, "\"time\":\"%s\",", timebuf );
		ret	+= sprintf( buf + ret, "\"Data\":[" );
		char connstat[32] = "";
		sprintf( connstat, "connstat%d", ct->idx + 1 );
		if ( 0 == atoi( nvram_safe_get( connstat ) ) )
		{
			ret += sprintf( buf + ret, "{\"name\":\"mqtt_connect\",\"value\":\"%s\"},", "0" );
		}else  {
			ret += sprintf( buf + ret, "{\"name\":\"mqtt_connect\",\"value\":\"%s\"},", "1" );
		}
		return(ret);
#endif
#ifdef HAVE_FG310
		/*ret += sprintf(buf+ret, "\"rec\":0,"); */
#endif
		ret += sprintf( buf + ret, "\"did\":\"%s\",", nvram_safe_get( "SN" ) );

#ifdef HAVE_FF62534000197588
		ret += sprintf( buf + ret, "\"cid\":\"%s\",", p->clientid );
#endif
#ifdef HAVE_FF62532000562275_V2
		ret+=FF62532000562275_slave_dev_stat_pack(ct, buf+ret);
#endif
		ret += sprintf( buf + ret, "\"utime\":\"%s\",", timebuf );
#ifdef HAVE_FF2020211119W42O
		char randdata[64] = "";
		common_get_rand_data( randdata, 16 );
		ret += sprintf( buf + ret, "\"uuid\":\"%s\",", randdata );
#endif
#ifndef HAVE_FF14202004049EIS
		ret += sprintf( buf + ret, "\"content\":[" );
#endif
	}

	return ret;
}


#endif

int pack_ff_json_tail_v25( unsigned char *buf )
{
	int ret = 0;
#if defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
	int len = strlen(buf);
	buf[len-1] = '\0';
	return ret;
#endif
#if defined(HAVE_FF14202004049EIS)
	ret += sprintf( buf, "}" );
#elif HAVE_FF2620220721BP5V
	ret += sprintf( buf, "}}" );
#elif defined(HAVE_FF6255000124101E)
#if 1 /* def HAVE_FF6255000124101E_2 */
	ret += sprintf( buf + ret, "}}}}" );
#else
	ret += sprintf( buf + ret, "]}}}" );
#endif

	//	APP_TRACE("[%s] [%s] [%d]  FF6255000124101E_log ret=%d",__FILE__,__func__,__LINE__,ret);
	return ret;
#elif HAVE_FF62542000107789
	ret += sprintf(buf, "]}}");
#elif HAVE_FF052023111658JO
	ret += sprintf(buf, "]}]}");
#else
	ret += sprintf(buf, "]}");
#endif
}

int pack_mqtt_history_node(char *buf, history_pack_node_t *n)
{
	/*{"pid":"1","type":"0","addr":"A0","addrv":"104","ctime":"2023/09/07 17:41:31"}, */
	int ret = 0;

	ret += sprintf(buf + ret, "{");
	ret += sprintf(buf + ret, "\"pid\":\"%s\",", n->devaddr);
	ret += sprintf(buf + ret, "\"type\":\"%s\",", n->datatype);
	ret += sprintf(buf + ret, "\"addr\":\"%s\",", n->name);
	ret += sprintf(buf + ret, "\"addrv\":\"%s\",", n->value);
	n->ts[4] = '/';
	n->ts[7] = '/';
	
	ret += sprintf(buf + ret, "\"ctime\":\"%s\"", n->ts);
	ret += sprintf(buf + ret, "},");
	//DLOG(LOG_LEVEL_DEBUG, "ret:%d", ret);
	return ret;
}


void history_send_buffer_add( ct_t *ct, char *sendbuf, int sendlen )
{
	ct_mqtt_t *mp = &ct->pa.mqtt_s;

	while ( mp->history_data.datalen )
	{
		usleep( 100 * 1000 );
		DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "wait restore_packlen = 0" );
	}

	pthread_mutex_lock( &mp->history_data.mutex );
	if ( HISTORY_BUF_LEN > sendlen )
	{
		mp->history_data.datalen = sendlen;
		memcpy( mp->history_data.data, sendbuf, mp->history_data.datalen );
		mp->history_data.send_flag = 1;
	}
	pthread_mutex_unlock( &mp->history_data.mutex );
}


void history_send_buffer_add_with_devid( ct_t *ct, char *devid, char *sendbuf, int sendlen )
{
	ct_mqtt_t *mp = &ct->pa.mqtt_s;

	while ( mp->history_data.datalen )
	{
		usleep( 100 * 1000 );
		DLOG( LOG_LEVEL_DEBUG, "wait restore_packlen = 0" );
	}

	pthread_mutex_lock( &mp->history_data.mutex );
	DLOG( LOG_LEVEL_DEBUG, "xxx mp->history_data.datalen=%d, mp->history_data.datalen:%d", sendlen, mp->history_data.datalen );
	if ( HISTORY_BUF_LEN > sendlen )
	{
		mp->history_data.datalen = sendlen;
		sprintf( mp->history_data.devid, devid );
		PRINT_APP_TRACE( sendbuf, sendlen );
		memset( mp->history_data.data, 0, HISTORY_BUF_LEN );
		memcpy( mp->history_data.data, sendbuf, mp->history_data.datalen );
		PRINT_APP_TRACE( mp->history_data.data, sendlen );
		DLOG( LOG_LEVEL_DEBUG, "xxx" );
		mp->history_data.send_flag = 1;
	}
	pthread_mutex_unlock( &mp->history_data.mutex );
}


int history_msg_send( ct_t *ct, char *data, int len )
{
	unsigned char sendbuf[HISTORY_BUF_LEN] = "";
	int ret = pack_ff_json_head_v25(sendbuf, ct);
	memcpy( sendbuf + ret, data, len ); ret += len;
	ret--;
	ret += pack_ff_json_tail_v25( sendbuf + ret );

	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "==>len:%d", ret );
	PRINT_APP_TRACE( sendbuf, ret );

	history_send_buffer_add( ct, sendbuf, ret );
}


void history_ff_mqtt_data_restore( ct_t *ct, char *file )
{
	DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "xxx" );
	ct_mqtt_t		*p = &ct->pa.mqtt_s;
	history_data_restore_t	h;
	memset( &h, 0, sizeof(h) );
	if ( ct->proto == TRNS_PROTO_FF_MQTT_NEW )
	{
		extern int FF_MQTT_Pack_Hitstory_Json_Node( char *buf, history_pack_node_t *n );


		extern int FF_MQTT_History_Msg_Send( ct_t *ct, char *buf, int len );


		h.msg_send	= FF_MQTT_History_Msg_Send;
		h.pack_node	= FF_MQTT_Pack_Hitstory_Json_Node;
	}
#ifdef HAVE_CTWING_NEW
	else if ( ct->proto == TRNS_PROTO_CTWING_NEW )
	{
		ctwing_history_init( &h );
	}
#endif
#ifdef HAVE_FF9920230928Z1M9
	else if ( ct->proto == TRNS_PROTO_MQTT_ZF )
	{
		FF9920230928Z1M9_history_init( &h );
	}
#endif
	else{
#ifdef HAVE_FF4120230328CHHR
		if ( ct->proto == TRNS_PROTO_MQTT_FF )
			h.msg_send = FF4120230328CHHR_history_msg_send;
		else
			h.msg_send = history_msg_send;
#else
		h.msg_send = history_msg_send;
#endif
		h.pack_node = pack_mqtt_history_node;
	}
	h.ptr		= NULL;
	h.nodeidx	= 0;
	h.maxnode	= p->maxnode;
	DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "xxx" );
	history_data_file_parser( ct, file, &h );
}


#ifdef HAVE_FF1120221107APSU

int Rzhciot_pack_ff_json_tail_v25( unsigned char *buf, int index )
{
	int ret = 0;
	ret += sprintf( buf, "}," );
	char	DTUDeviceId[128]	= "";
	char	dtudeviceid[128]	= "";
	sprintf( dtudeviceid, "dtudeviceid%d", index );
	strcpy( DTUDeviceId, nvram_safe_get( dtudeviceid ) );
	ret	+= sprintf( buf + ret, "\"deviceNo\":\"%s\"", DTUDeviceId );
	ret	+= sprintf( buf + ret, "}" );
}


#endif

#ifdef HAVE_FF9120200214W6ER
int FF9120200214W6ER_mqtt_ff_send_v25(ct_t *ct, char *buf, int len, unsigned char *pid, unsigned char *seq, unsigned char *gid, unsigned char *eid, unsigned char *plc_id,unsigned char *dev_ismanualenter)
{
	unsigned char senduf[1024 * 101] = "";
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	int ret = FF9120200214W6ER_pack_ff_json_head_v25(senduf, ct, pid, seq, gid, eid, plc_id,dev_ismanualenter);
	memcpy(senduf + ret, buf, len);
	ret += len;
	ret--;
	ret += pack_ff_json_tail_v25( senduf + ret );

	SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s]==>len:%d, topic:%s", __func__, ret, p->pubtopic );
	PRINT_APP_TRACE( senduf, ret );

	char connstat[32] = "";
	sprintf( connstat, "connstat%d", ct->idx + 1 );
	if ( 0 == atoi( nvram_safe_get( connstat ) ) )
	{
		if ( p->datastore == 1 )
		{
			common_history_msg_store( ct, senduf );
		}
	}else {
		mosquitto_publish( p->mosq, NULL, p->pubtopic, ret, senduf, 1, false );
	}
}


#endif

int mqtt_ff_send_v25( ct_t *ct, char *buf, int len )
{
#ifdef HAVE_FF6620231109EUWD
	unsigned char senduf[1024 * 199] = "";
#else
	unsigned char senduf[1024 * 101] = "";
#endif
	ct_mqtt_t	*p			= &ct->pa.mqtt_s;
	int		ret			= pack_ff_json_head_v25( senduf, ct );
	memcpy( senduf + ret, buf, len ); ret += len;
	ret--;
	ret += pack_ff_json_tail_v25( senduf + ret );

	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "==>len:%d, topic:%s", ret, p->pubtopic );
	PRINT_APP_TRACE( senduf, ret );

	char connstat[32] = "";
	sprintf( connstat, "connstat%d", ct->idx + 1 );
	if ( 0 == atoi( nvram_safe_get( connstat ) ) )
	{
		if ( p->datastore == 1 )
		{
			common_history_msg_store( ct, senduf );
		}
	}else {
#ifdef HAVE_SQLITE_HISTORY_DATA
		common_history_msg_store( ct, senduf );
#endif
		mosquitto_publish( p->mosq, NULL, p->pubtopic, ret, senduf, 1, false );
#ifdef HAVE_FF3020210805FDTM
		FF3020210805FDTM_MSG_Send( ct, senduf, ret );
#endif
	}
#ifdef HAVE_FF7820200404VCM9
	xls_history_log_store( ct, senduf );
#endif
}


#ifdef HAVE_FF62511000508AE8
int pack_ff_json_node_v25_io( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
			      unsigned char *datastr, unsigned char iv )
{
	/*DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"  smtgw ==="); */
#ifdef HAVE_FF6253100070470A
	return(pack_FF6253100070470A_node( buf, devid, type, data_addr, dataval, datastr, iv ) );
#endif
#ifdef HAVE_FF62564000194A7B
	return(pack_FF62564000194A7B_node( buf, devid, type, data_addr, dataval, datastr, iv ) );
#endif
#ifdef HAVE_FF3320220215XKBN
	return(pack_FF3320220215XKBN_node( buf, devid, type, data_addr, dataval, datastr, iv ) );
#endif
	int		idx = 0, ret = 0, i = 0;
	unsigned char	timebuf[64]	= "";
	unsigned char	tmpbuf[128]	= "";
	char		*pRet		= tmpbuf;

	/*extern unsigned char timebuf[64]; */

	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"pid\":\"%s\",", devid );
	if ( type == 0 || type == 1 )
	{
		ret += sprintf( buf + ret, "\"type\":\"1\"," );
	}else {
		ret += sprintf( buf + ret, "\"type\":\"0\"," );
	}
	ret += sprintf( buf + ret, "\"addr\":\"%s\",", data_addr );
	if ( iv )
	{
		ret += sprintf( buf + ret, "\"addrv\":\"\"," );
	} else {
		if ( type == DATA_BIT || type == DATA_UINT8 || type == DATA_INT16 ||
		     type == DATA_UINT16 || type == DATA_INT32 || type == DATA_UINT32 )
		{
			if ( type == DATA_INT16 )
			{
				unsigned short datv = dataval;
				if ( datv & 0x8000 )
				{
					datv	= ~~datv + 1;
					ret	+= sprintf( buf + ret, "\"addrv\":\"-%d\",", datv );
				}else {
					ret += sprintf( buf + ret, "\"addrv\":\"%d\",", dataval );
				}
			}else if ( type == DATA_INT32 )
			{
				ret += sprintf( buf + ret, "\"addrv\":\"%d\",", dataval );
			}else if ( type == DATA_BIT )
			{
				if ( dataval == 0x81 )
				{
					ret += sprintf( buf + ret, "\"addrv\":\"0\"," );
				}else if ( dataval == 0x80 )
				{
					ret += sprintf( buf + ret, "\"addrv\":\"1\"," );
				}else if ( dataval > 0x00 )
				{
					ret += sprintf( buf + ret, "\"addrv\":\"0\"," );
				}else {
					ret += sprintf( buf + ret, "\"addrv\":\"1\"," );
				}
			}else  {
				ret += sprintf( buf + ret, "\"addrv\":\"%lu\",", dataval );
			}
		}else if ( type == DATA_FLOAT )
		{
			unsigned int	a	= dataval;
			float		*f	= &a;
			ret += sprintf( buf + ret, "\"addrv\":\"%f\",", *f );
		}else if ( type == DATA_STRING || type == DATA_STRING_CHAR )
		{
			ret += sprintf( buf + ret, "\"addrv\":\"%s\",", datastr );
		}else if ( type == DATA_BCD16 || type == DATA_BCD32 )
		{
			int		len		= 2;
			unsigned char	databuf[5]	= "";
			if ( type == DATA_BCD32 )
			{
				memcpy( databuf, datastr, 4 );
				len = 4;
			}else {
				len		= 2;
				databuf[0]	= datastr[1];
				databuf[1]	= datastr[0];
			}
			DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "datastr:" );
			SMTGW_LOG_DUMP_BUFFER( LOG_LEVEL_DEBUG, len, datastr );
			int r = 0;
			for ( i = 0; i < len; i++ )
			{
				r += sprintf( pRet + r, "%X%X", databuf[len - 1 - i] >> 4, databuf[len - 1 - i] & 0x0F );
			}
			ret += sprintf( buf + ret, "\"addrv\":\"%s\",", pRet );
		}else if ( type == DATA_HEX_16 || type == DATA_HEX_32 )
		{
			int		len		= 2;
			unsigned char	databuf[5]	= "";
			if ( type == DATA_BCD32 )
			{
				memcpy( databuf, datastr, 4 );
				len = 4;
			}else {
				len		= 2;
				databuf[0]	= datastr[1];
				databuf[1]	= datastr[0];
			}
			int r = 0;
			for ( i = 0; i < len; i++ )
			{
				r += sprintf( pRet + r, "%02X", databuf[i] );
			}
			ret += sprintf( buf + ret, "\"addrv\":\"%s\",", pRet );
		}else if ( type == DATA_BINARY_16 || type == DATA_BINARY_32 )
		{
			int		len		= 2;
			unsigned char	databuf[5]	= "";
			if ( type == DATA_BINARY_32 )
			{
				memcpy( databuf, datastr, 4 );
				len = 4;
			}else {
				len		= 2;
				databuf[0]	= datastr[1];
				databuf[1]	= datastr[0];
			}
			int idx = 0;
			for ( i = 0; i < len; i++ )
			{
				int j = 0;
				for ( j = 0; j < 8; j++ )
				{
					unsigned char ch;
					ch = get_bit( &databuf[i], 7 - j );
					if ( ch == 1 )
					{
						pRet[idx++] = '1';
					}else {
						pRet[idx++] = '0';
					}
				}
			}
			/**pRet = 0; */
			ret += sprintf( buf + ret, "\"addrv\":\"%s\",", pRet );
		}
	}
	ret	+= sprintf( buf + ret, "\"ctime\":\"%s\"", timebuf );
	ret	+= sprintf( buf + ret, "}" );

	ret += sprintf( buf + ret, "," );

	return(ret);
}


#endif
int pack_ff_json_node_v25( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
			   unsigned char *datastr, unsigned char iv )
{
#ifdef HAVE_FF6253100070470A
	return(pack_FF6253100070470A_node( buf, devid, type, data_addr, dataval, datastr, iv ) );
#endif
#ifdef HAVE_FF62564000194A7B
	return(pack_FF62564000194A7B_node( buf, devid, type, data_addr, dataval, datastr, iv ) );
#endif
#ifdef HAVE_FF3320220215XKBN
	return(pack_FF3320220215XKBN_node( buf, devid, type, data_addr, dataval, datastr, iv ) );
#endif
#ifdef HAVE_FF6253100011046B
	return(WPG_pack_node( buf, devid, type, data_addr, dataval, datastr, iv ) );
#endif
	int		idx = 0, ret = 0, i = 0;
	unsigned char	timebuf[64]	= "";
	unsigned char	tmpbuf[128]	= "";
	char		*pRet		= tmpbuf;

	/*extern unsigned char timebuf[64]; */

	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"pid\":\"%s\",", devid );
	if ( type == 0 || type == 1 )
	{
		ret += sprintf( buf + ret, "\"type\":\"1\"," );
	}else {
		ret += sprintf( buf + ret, "\"type\":\"0\"," );
	}
	ret += sprintf( buf + ret, "\"addr\":\"%s\",", data_addr );
	if ( iv )
	{
		ret += sprintf( buf + ret, "\"addrv\":\"\"," );
	} else {
		if ( type == DATA_BIT || type == DATA_UINT8 || type == DATA_INT16 ||
		     type == DATA_UINT16 || type == DATA_INT32 || type == DATA_UINT32 )
		{
			if ( type == DATA_INT16 )
			{
				unsigned short datv = dataval;
				if ( datv & 0x8000 )
				{
					datv	= ~~datv + 1;
					ret	+= sprintf( buf + ret, "\"addrv\":\"-%d\",", datv );
				}else {
					ret += sprintf( buf + ret, "\"addrv\":\"%d\",", dataval );
				}
			}else if ( type == DATA_INT32 )
			{
				ret += sprintf( buf + ret, "\"addrv\":\"%d\",", dataval );
			}else if ( type == DATA_BIT )
			{
				if ( dataval == 0x81 )
				{
					ret += sprintf( buf + ret, "\"addrv\":\"1\"," );
				}else if ( dataval == 0x80 )
				{
					ret += sprintf( buf + ret, "\"addrv\":\"0\"," );
				}else if ( dataval > 0x00 )
				{
					ret += sprintf( buf + ret, "\"addrv\":\"1\"," );
				}else {
					ret += sprintf( buf + ret, "\"addrv\":\"0\"," );
				}
			}else  {
				ret += sprintf( buf + ret, "\"addrv\":\"%lu\",", dataval );
			}
		}else if ( type == DATA_FLOAT )
		{
			unsigned int	a	= dataval;
			float		*f	= &a;
			ret += sprintf( buf + ret, "\"addrv\":\"%f\",", *f );
		}else if ( type == DATA_STRING || type == DATA_STRING_CHAR )
		{
			ret += sprintf( buf + ret, "\"addrv\":\"%s\",", datastr );
		}else if ( type == DATA_BCD16 || type == DATA_BCD32 )
		{
			int		len		= 2;
			unsigned char	databuf[5]	= "";
			if ( type == DATA_BCD32 )
			{
				memcpy( databuf, datastr, 4 );
				len = 4;
			}else {
				len		= 2;
				databuf[0]	= datastr[1];
				databuf[1]	= datastr[0];
			}
			DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "datastr:" );
			SMTGW_LOG_DUMP_BUFFER( LOG_LEVEL_DEBUG, len, datastr );
			int r = 0;
			for ( i = 0; i < len; i++ )
			{
				r += sprintf( pRet + r, "%X%X", databuf[len - 1 - i] >> 4, databuf[len - 1 - i] & 0x0F );
			}
			ret += sprintf( buf + ret, "\"addrv\":\"%s\",", pRet );
		}else if ( type == DATA_HEX_16 || type == DATA_HEX_32 )
		{
			int		len		= 2;
			unsigned char	databuf[5]	= "";
			if ( type == DATA_BCD32 )
			{
				memcpy( databuf, datastr, 4 );
				len = 4;
			}else {
				len		= 2;
				databuf[0]	= datastr[1];
				databuf[1]	= datastr[0];
			}
			int r = 0;
			for ( i = 0; i < len; i++ )
			{
				r += sprintf( pRet + r, "%02X", databuf[i] );
			}
			ret += sprintf( buf + ret, "\"addrv\":\"%s\",", pRet );
		}else if ( type == DATA_BINARY_16 || type == DATA_BINARY_32 )
		{
			int		len		= 2;
			unsigned char	databuf[5]	= "";
			if ( type == DATA_BINARY_32 )
			{
				memcpy( databuf, datastr, 4 );
				len = 4;
			}else {
				len		= 2;
				databuf[0]	= datastr[1];
				databuf[1]	= datastr[0];
			}
			int idx = 0;
			for ( i = 0; i < len; i++ )
			{
				int j = 0;
				for ( j = 0; j < 8; j++ )
				{
					unsigned char ch;
					ch = get_bit( &databuf[i], 7 - j );
					if ( ch == 1 )
					{
						pRet[idx++] = '1';
					}else {
						pRet[idx++] = '0';
					}
				}
			}
			/**pRet = 0; */
			ret += sprintf( buf + ret, "\"addrv\":\"%s\",", pRet );
		}
	}
	ret	+= sprintf( buf + ret, "\"ctime\":\"%s\"", timebuf );
	ret	+= sprintf( buf + ret, "}" );

	ret += sprintf( buf + ret, "," );

	return(ret);
}


#ifdef HAVE_FF2620220721BP5V
int FF2620220721BP5V_event_pack_ff_json_node_V25( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
						  unsigned char *datastr, unsigned char iv, plc_data_node_t *elm, plc_t *p )
{
	int		idx = 0, ret = 0, i = 0;
	unsigned char	timebuf[64]	= "";
	unsigned char	tmpbuf[128]	= "";
	char		*pRet		= tmpbuf;
	int		threshold_value = atoi( elm->threshold_value );

	switch ( type )
	{
	case DATA_UINT8: /* bool */
	{
		unsigned char	ch	= atoi( datastr );
		unsigned char	data	= atoi( elm->threshold_value );
		if ( !(ch > data) )
			return(ret);

		break;
	}
	case DATA_UINT16:       /* short */
	case DATA_INT16:        /* unsigned short */
	{
		unsigned short dataval = atoi( datastr );
		/*
		 * memcpy(&dataval, &elm->databuf[0], 2);
		 *  dataval = htons(dataval);
		 */

		unsigned short value = atoi( elm->threshold_value );
		/*
		 * memcpy(&value, &elm->threshold_value[0], 2);
		 *  value = htons(value);
		 */
		if ( !(dataval > value) )
		{
			return(ret);
		}
		break;
	}

	case DATA_UINT32: /* int32 */
	case DATA_INT32:
	{
		unsigned int dataval = atoi( datastr );

		unsigned int value = atoi( elm->threshold_value );
		if ( !(dataval > value) )
		{
			return(ret);
		}
		break;
	}
	case DATA_FLOAT: /* float */
	{
		float dataval = atof( datastr );

		float value = atof( elm->threshold_value );

		if ( !( (dataval > value) && (fabs( dataval - value ) > 1E-2) ) )
		{
			return(ret);
		}
		break;
	}
	default:
	{
		int dataval = atoi( datastr );
		if ( !(dataval > threshold_value) )
		{
			return(ret);
		}
		break;
	}
	}

	subdev_arg_t		*dev;
	struct list_head	*dev_list;
	struct list_head	*dev_q;

	list_for_each_safe( dev_list, dev_q, &p->subdev_args_list )
	{
		dev = list_entry( dev_list, subdev_arg_t, node );
		if ( strcmp( elm->devaddr_str, dev->addr ) == 0 )
		{
			/* GetTimeStamp(timebuf, TRNS_PROTO_MQTT_FF); */
			ret	+= sprintf( buf, "\"sub\":{" );
			ret	+= sprintf( buf + ret, "\"product_code\":\"%s\",", dev->product_id );
			ret	+= sprintf( buf + ret, "\"device_code\":\"%s\"", dev->device_id );
			ret	+= sprintf( buf + ret, "}," );
			ret	+= sprintf( buf + ret, "\"payload\":{" );
			ret	+= sprintf( buf + ret, "\"%s\":{", elm->threshold_id );
			if ( iv )
			{
				ret += sprintf( buf + ret, "\"%s\":null", data_addr );
			}else {
				switch ( type )
				{
				case DATA_UINT8:        /* bool */
				{
					unsigned char ch = atoi( datastr );
					ret += sprintf( buf + ret, "\"%s\":%c", data_addr, ch );
					break;
				}
				case DATA_UINT16:       /* short */
				case DATA_INT16:        /* unsigned short */
				{
					unsigned short dataval = atoi( datastr );
					ret += sprintf( buf + ret, "\"%s\":%hu", data_addr, dataval );
					break;
				}
				case DATA_UINT32:       /* int32 */
				case DATA_INT32:
				{
					unsigned int dataval = atoi( datastr );
					ret += sprintf( buf + ret, "\"%s\":%d", data_addr, dataval );
					break;
				}
				case DATA_FLOAT:        /* float */
				{
					float dataval = atof( datastr );
					ret += sprintf( buf + ret, "\"%s\":%.2f", data_addr, dataval );
					break;
				}
				default:
				{
					unsigned int dataval = atoi( datastr );
					ret += sprintf( buf + ret, "\"%s\":%d", data_addr, dataval );
					break;
				}
				}
				ret += sprintf( buf + ret, "}}" );
			}
		}

		return(ret);
	}
}


#endif

#ifdef HAVE_FF9120200214W6ER
int FF9120200214W6ER_pack_ff_json_node_V25( unsigned char *buf, unsigned char *devid, unsigned char *data_addr, int dataval,
					    unsigned char *datastr, unsigned char iv )
{
	int idx = 0, ret = 0, i = 0;

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"key\":%s,", data_addr );
	if ( iv )
	{
		ret += sprintf( buf + ret, "\"value\":\"\"" );
	}else {
		ret += sprintf( buf + ret, "\"value\":\"%s\"", datastr );
	}
	ret	+= sprintf( buf + ret, "}" );
	ret	+= sprintf( buf + ret, "," );

	return(ret);
}


#endif

#ifdef HAVE_FF3820220210PBUQ
int FF3820220210PBUQ_pack_ff_json_node_V25( unsigned char *buf, unsigned char *data_addr,
					    unsigned char *datastr, unsigned char iv )
{
	int ret = 0;
	if ( strstr( data_addr, "status" ) )
	{
		if ( iv )
		{
			ret += sprintf( buf + ret, "\"%s\":NULL,", data_addr );
		}else {
			ret += sprintf( buf + ret, "\"%s\":\"%s\",", data_addr, datastr );
		}
	}else{
		if ( iv )
		{
			ret += sprintf( buf + ret, "\"%s\":\"\",", data_addr );
		}else {
			ret += sprintf( buf + ret, "\"%s\":\"%s\",", data_addr, datastr );
		}
	}
	return(ret);
}


int pack_ff_json_node_V25_switch( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
				  unsigned char *datastr, unsigned char iv, int flag )
{
	if ( flag == 1 )
	{
		return(FF3820220210PBUQ_pack_ff_json_node_V25( buf, data_addr, datastr, iv ) );
	}

	int		idx = 0, ret = 0, i = 0;
	unsigned char	timebuf[64]	= "";
	unsigned char	tmpbuf[128]	= "";
	char		*pRet		= tmpbuf;

	/* SMTGW_LOG(LOG_LEVEL_DEBUG, "iv:%d\n", iv); */
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"pid\":\"%s\",", devid );
	if ( type == 0 || type == 1 )
	{
		ret += sprintf( buf + ret, "\"type\":\"1\"," );
	}else {
		ret += sprintf( buf + ret, "\"type\":\"0\"," );
	}
	ret += sprintf( buf + ret, "\"addr\":\"%s\",", data_addr );
	if ( iv )
	{
		ret += sprintf( buf + ret, "\"addrv\":\"\"," );
	}else {
		ret += sprintf( buf + ret, "\"addrv\":\"%s\",", datastr );
	}
	ret	+= sprintf( buf + ret, "\"ctime\":\"%s\"", timebuf );
	ret	+= sprintf( buf + ret, "}" );

	ret += sprintf( buf + ret, "," );

	return(ret);
}


#endif

#ifdef HAVE_FF62535000239393
int pack_ff_json_node_V25( unsigned char *buf, int chn, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
			   unsigned char *datastr, unsigned char iv )
#else
int pack_ff_json_node_V25( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
			   unsigned char *datastr, unsigned char iv )
#endif
{
#ifdef HAVE_FF052023111658JO
	return pack_FF052023111658JO_node(buf, devid, type, data_addr, dataval, datastr, iv);
#endif
#ifdef HAVE_FF6253100070470A
	return pack_FF6253100070470A_node(buf, devid, type, data_addr, dataval, datastr, iv);
#endif
#ifdef HAVE_FF62564000194A7B
	return pack_FF62564000194A7B_node(buf, devid, type, data_addr, dataval, datastr, iv);
#endif
#ifdef HAVE_FF14202004049EIS
	return sprintf(buf, "\"%s\":\"%s\",", data_addr, iv ? "" : datastr);
#endif

#ifdef HAVE_FF6255000124101E
	return pack_FF6255000124101E_node(buf, devid, type, data_addr, dataval, datastr, iv);
#endif

#if defined(HAVE_FF13202108201D1M) || defined(HAVE_FF4120230328CHHR)
	int ret_len = 0;
	ret_len += sprintf(buf, "\"%s\":\"%s\",", data_addr, iv ? "" : datastr);
	return ret_len;
#endif

#ifdef HAVE_FF3820220210PBUQ
	return FF3820220210PBUQ_pack_ff_json_node_V25(buf,data_addr,datastr,iv);
#endif
#ifdef HAVE_FF9120200214W6ER
	return FF9120200214W6ER_pack_ff_json_node_V25(buf, devid, data_addr, dataval, datastr, iv);
#endif
	int		idx = 0, ret = 0, i = 0;
	unsigned char	timebuf[64]	= "";
	unsigned char	tmpbuf[128]	= "";
	char		*pRet		= tmpbuf;

	/*DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "iv:%d\n", iv); */
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"pid\":\"%s\",", devid );
	if ( type == 0 || type == 1 )
	{
		ret += sprintf( buf + ret, "\"type\":\"1\"," );
	}  else{
		ret += sprintf( buf + ret, "\"type\":\"0\"," );
	}
#ifdef HAVE_FF62535000239393
	char serialnum[8] = "";
	if ( chn <= 5 )
	{
		sprintf( serialnum, "R%d", chn );
	}else {
		sprintf( serialnum, "L%d", chn - 6 );
	}
	ret += sprintf( buf + ret, "\"addr\":\"%s/%s.%s_%s\",", nvram_safe_get( "industryid" ), nvram_safe_get( "SN" ), serialnum, data_addr );
#else
	ret += sprintf( buf + ret, "\"addr\":\"%s\",", data_addr );
#endif
	if ( iv )
	{
		ret += sprintf( buf + ret, "\"addrv\":\"\"," );
	}  else{
		ret += sprintf( buf + ret, "\"addrv\":\"%s\",", datastr );
	}
	ret	+= sprintf( buf + ret, "\"ctime\":\"%s\"", timebuf );
	ret	+= sprintf( buf + ret, "}" );

	ret += sprintf( buf + ret, "," );

	return(ret);
}


#ifdef HAVE_FF1120221107APSU

int FF1120221107APSU_pack_ff_json_node_V25( unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval,
					    unsigned char *datastr, unsigned char iv )
{
	int ret_len = 0;
	ret_len += sprintf( buf, "\"%s\":%s,", data_addr, iv?"":datastr );
	return(ret_len);
}


int Rzhciot_pack_ff_json_head_v25( unsigned char *buf, ct_t *ct )
{
	int		ret		= 0;
	unsigned char	timebuf[64]	= "";
	ct_mqtt_t	*p		= &ct->pa.mqtt_s;

	GetTimeStamp( timebuf, 0x98 );

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"ts\":%s,", timebuf );
	ret	+= sprintf( buf + ret, "\"params\":{" );

	return(ret);
}


int Rzhciot_ff_send_v25( ct_t *ct, char *buf, int len )
{
	unsigned char	senduf[1024 * 101]	= "";
	ct_mqtt_t	*p			= &ct->pa.mqtt_s;
	memset( senduf, 0, sizeof(senduf) );
	int ret = Rzhciot_pack_ff_json_head_v25( senduf, ct );
	memcpy( senduf + ret, buf, len ); ret += len;
	if ( len > 0 )
	{
		ret += Rzhciot_pack_ff_json_tail_v25( senduf + ret - 1, ct->idx + 1 );
	} else {
		ret += Rzhciot_pack_ff_json_tail_v25( senduf + ret, ct->idx + 1 );
	}
	PRINT_APP_TRACE( senduf, ret );
	char connstat[32] = "";
	sprintf( connstat, "connstat%d", ct->idx + 1 );

	if ( 0 == atoi( nvram_safe_get( connstat ) ) )
	{
		if ( p->datastore == 1 )
		{
			common_history_msg_store( ct, senduf );
		}
	} else {
		if ( ct->sockfd > 0 && len > 0 )
		{
			senduf[ret - 1] = 0x0a;
			send( ct->sockfd, senduf, ret, MSG_NOSIGNAL );
		}
	}
}


int Rzhciot_report_ff_msg_all_v25( ct_t *ct )
{
	ct_mqtt_t		*p = &ct->pa.mqtt_s;
	plc_t			*p_elm;
	struct list_head	*p_list;
	struct list_head	*p_q;

	unsigned char	buf[1024 * 100] = "";
	int		ret = 0, idx = 0;
#define MAXLEN 1024 * 99
	int i = 0, j = 0, nodecnt = 0, maxnode = p->maxnode;

	extern unsigned char timebuf[64];
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );
	int	sret = 0, startpos = 0;
	char	*devcode;
	int	devpos = 0;

	list_for_each_safe( p_list, p_q, &plc_list )
	{
		p_elm = list_entry( p_list, plc_t, chn_node );

		if ( !(p_elm->bindcenter == 0 || p_elm->bindcenter == (ct->idx + 1) ) )
			continue;
		plc_data_node_t		*elm;
		struct list_head	*list;
		struct list_head	*q;

		list_for_each_safe( list, q, &p_elm->plc_data_list )
		{
			elm = list_entry( list, plc_data_node_t, node );
			if ( elm->rdwr == 2 )
				continue;
			for ( j = 0; j < elm->cnt; j++ )
			{
				char	dataname[DATA_ID_LEN]	= "";
				char	dataval[256]		= "";
				common_get_node_value( j, elm, dataname, dataval, 0 );
				if ( ret >= 1300 )
				{
					Rzhciot_ff_send_v25( ct, buf, ret );
					ret	= 0;
					nodecnt = 0;
					usleep( 200000 );
					memset( buf, 0, sizeof(buf) );
				}
				nodecnt++;
				numcmp_t *np = elm->numcmp;
				if ( np )
				{
					char	dataid[64]	= "";
					char	plcval[32]	= "";
					char	outval[32]	= "";

					if ( np->plcrpt )
					{
						ret += FF1120221107APSU_pack_ff_json_node_V25( buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv );
					}

					if ( elm->cnt == 1 )
					{
						sprintf( dataid, "%s", np->dataid );
					}else {
						sprintf( dataid, "%s%d", np->dataid, j + 1 );
					}
					plc_mgmt_plc_val_compt( elm, dataval, outval );
					ret += FF1120221107APSU_pack_ff_json_node_V25( buf + ret, elm->devaddr_str, DATA_STRING, dataid, 0, outval, elm->iv );
				} else {
					ret += FF1120221107APSU_pack_ff_json_node_V25( buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv );
				}
				if ( elm->datatype == DATA_STRING )
				{
					break;
				}
			}
		}
	}
	if ( strlen( buf ) > 0 )
	{
		Rzhciot_ff_send_v25( ct, buf, ret );
	}
}


#endif

#if defined(HAVE_FG310) || defined(HAVE_FF1120221107APSU)


int tcpcli_ff_send_v25( ct_t *ct, char *buf, int len )
{
	unsigned char	senduf[1024 * 101]	= "";
	ct_mqtt_t	*p			= &ct->pa.mqtt_s;
	memset( senduf, 0, sizeof(senduf) );
	int ret = pack_ff_json_head_v25( senduf, ct );
	memcpy( senduf + ret, buf, len ); ret += len;
	if ( len > 0 )
	{
		ret += pack_ff_json_tail_v25( senduf + ret - 1 );
	}else {
		ret += pack_ff_json_tail_v25( senduf + ret );
	}
	PRINT_APP_TRACE( senduf, ret );
	char connstat[32] = "";
	sprintf( connstat, "connstat%d", ct->idx + 1 );

	if ( 0 == atoi( nvram_safe_get( connstat ) ) )
	{
		if ( p->datastore == 1 )
		{
			common_history_msg_store( ct, senduf );
		}
	} else {
		if ( ct->sockfd > 0 && len > 0 )
		{
			senduf[ret - 1] = 0x0a;
			send( ct->sockfd, senduf, ret, MSG_NOSIGNAL );
		}
	}
}


int tcpcli_report_ff_msg_all_v25( ct_t *ct )
{
#ifdef HAVE_FF1120221107APSU
	Rzhciot_report_ff_msg_all_v25( ct );
	return(0);
#endif

	ct_mqtt_t		*p = &ct->pa.mqtt_s;
	plc_t			*p_elm;
	struct list_head	*p_list;
	struct list_head	*p_q;

	unsigned char	buf[1024 * 100] = "";
	int		ret = 0, idx = 0;
#define MAXLEN 1024 * 99
	int i = 0, j = 0, nodecnt = 0, maxnode = p->maxnode;

	extern unsigned char timebuf[64];
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );
	int	sret = 0, startpos = 0;
	char	*devcode;
	int	devpos = 0;

	list_for_each_safe( p_list, p_q, &plc_list )
	{
		p_elm = list_entry( p_list, plc_t, chn_node );

		if ( !(p_elm->bindcenter == 0 || p_elm->bindcenter == (ct->idx + 1) ) )
			continue;
		plc_data_node_t		*elm;
		struct list_head	*list;
		struct list_head	*q;

		list_for_each_safe( list, q, &p_elm->plc_data_list )
		{
			elm = list_entry( list, plc_data_node_t, node );
			if ( elm->rdwr == 2 )
				continue;
			for ( j = 0; j < elm->cnt; j++ )
			{
				char	dataname[DATA_ID_LEN]	= "";
				char	dataval[256]		= "";
				common_get_node_value( j, elm, dataname, dataval, 0 );
				if ( ret >= 1300 )
				{
					tcpcli_ff_send_v25( ct, buf, ret );
					ret	= 0;
					nodecnt = 0;
					usleep( 200000 );
					memset( buf, 0, sizeof(buf) );
				}
				nodecnt++;
				numcmp_t *np = elm->numcmp;
				if ( np )
				{
					char	dataid[64]	= "";
					char	plcval[32]	= "";
					char	outval[32]	= "";

					if (np->plcrpt)
					{
						ret += pack_ff_json_node_V25(buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv);
					}

					if (elm->cnt == 1)
					{
						sprintf(dataid, "%s", np->dataid);
					}
					else
					{
						sprintf(dataid, "%s%d", np->dataid, j + 1);
					}
					plc_mgmt_plc_val_compt(elm, dataval, outval);
					ret += pack_ff_json_node_V25(buf + ret, elm->devaddr_str, DATA_STRING, dataid, 0, outval, elm->iv);
				}
				else
				{
					ret += pack_ff_json_node_V25(buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv);
				}
				if (elm->datatype == DATA_STRING)
				{
					break;
				}
			}
		}
	}
	if ( nvram_match( "chn_en6", "1" ) )
	{
#if defined(HAVE_FG310) && !defined(HAVE_FG310_MJZH)
		ret	+= pack_ff_json_node_v25( buf + ret, "IO", DATA_STRING, "AC_OUT1", 0, nvram_safe_get( "ac_enabled1" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "IO", DATA_STRING, "AC_OUT2", 0, nvram_safe_get( "ac_enabled2" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "IO", DATA_STRING, "AC_OUT3", 0, nvram_safe_get( "ac_enabled3" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "IO", DATA_STRING, "DC_OUT1", 0, nvram_safe_get( "dc_enabled1" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "IO", DATA_STRING, "DC_OUT2", 0, nvram_safe_get( "dc_enabled2" ), 0 );
#endif
	}
	if ( strlen( buf ) > 0 )
	{
		tcpcli_ff_send_v25( ct, buf, ret );
	}
}


#endif

#ifdef HAVE_FF3820220210PBUQ
#include "FF3820220210PBUQ.h"
int mqtt_FF3820220210PBUQ_send_v25( ct_t *ct, char *buf, int len )
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	SMTGW_LOG( LOG_LEVEL_NORMAL, "[%s]==>len:%d, topic:%s", __func__, len, p->pubtopic );
	PRINT_APP_TRACE( buf, len );

	char connstat[32] = "";
	sprintf( connstat, "connstat%d", ct->idx + 1 );
	if ( 0 == atoi( nvram_safe_get( connstat ) ) )
	{
		if ( p->datastore == 1 )
		{
			common_history_msg_store( ct, buf );
		}
	}else {
		mosquitto_publish( p->mosq, NULL, p->pubtopic, len, buf, 1, false );
	}
}

int FF3820220210PBUQ_pack_ff_json_V25(unsigned char *buf,unsigned char *sendbuf,int len)
{
	int cnt = 0;
	
	if(strlen(buf)>0)
	{
		cnt += sprintf(sendbuf, "{");
		// cnt += sprintf(sendbuf + cnt, "\"ver\":\"cnm\"");
		cnt += sprintf(sendbuf + cnt, "\"ver\":\"%s\",",nvram_safe_get("softver"));
		cnt += sprintf(sendbuf + cnt, "\"env\": ");
		cnt += sprintf(sendbuf + cnt, "{");
		cnt += sprintf(sendbuf + cnt, "\"env_status\":1,");
		memcpy(sendbuf + cnt, buf, len);
		cnt += len;
		cnt--;
		cnt += sprintf(sendbuf + cnt, "}");
		cnt += sprintf(sendbuf + cnt, ",");

	}else{
		cnt += sprintf(sendbuf + cnt, "{");
		cnt += sprintf(sendbuf + cnt, "\"ver\":\"%s\",",nvram_safe_get("softver"));
		cnt += sprintf(sendbuf + cnt, "\"env\":{");
		cnt += sprintf(sendbuf + cnt, "\"env_status\":1");
		cnt += sprintf(sendbuf + cnt, "},");
	}

	if (nvram_match("chn_en6", "1"))
	{
		cnt += sprintf(sendbuf + cnt, "\"io\":{");
		cnt += sprintf(sendbuf + cnt, "\"io_in\":[{");
		cnt += sprintf(sendbuf + cnt, "\"name\":\"%s\",", nvram_safe_get("io_in1_id"));
		cnt += pack_gpio_value(sendbuf + cnt, get_gpio(16));
		cnt += sprintf(sendbuf + cnt, "},");
		cnt += sprintf(sendbuf + cnt, "{");

		cnt += sprintf(sendbuf + cnt, "\"name\":\"%s\",", nvram_safe_get("io_in2_id"));
		cnt += pack_gpio_value(sendbuf + cnt, get_gpio(15));
		cnt += sprintf(sendbuf + cnt, "}],");

		cnt += sprintf(sendbuf + cnt, "\"io_out\":[{");

		cnt += sprintf(sendbuf + cnt, "\"name\":\"%s\",", nvram_safe_get("io_out1_id"));
		cnt += pack_gpio_value(sendbuf + cnt, atoi(nvram_safe_get("io_do1")));
		cnt += sprintf(sendbuf + cnt, "},");
		cnt += sprintf(sendbuf + cnt, "{");

		cnt += sprintf(sendbuf + cnt, "\"name\":\"%s\",", nvram_safe_get("io_out2_id"));
		cnt += pack_gpio_value(sendbuf + cnt, atoi(nvram_safe_get("io_do2")));
		cnt += sprintf(sendbuf + cnt, "}]");

		cnt += sprintf(sendbuf + cnt, "},");
	}

	int is_online = 0;
	int	net_type	= 0;
	int	main_ret	= kpline_ping( 2, 2, nvram_get( "KpOnlineIcmpDest" ) );
	int	main_second_ret = kpline_ping( 2, 2, nvram_get( "KpOnlineIcmpSecDest" ) );
	char	wan_type[18];
	int	bk_main_ret, bk_main_second_ret;
	if ( strstr( nvram_safe_get( "wan_proto" ), "4gdhcp" ) )
		net_type = 1;

	if ( main_ret || main_second_ret )
	{
		is_online = 1;
		goto _exit;
	}

	if ( atoi( nvram_safe_get( "dualfailover" ) ) )
	{
		bk_main_ret		= kpline_ping( 2, 2, nvram_get( "bkup_KpOnlineIcmpDest" ) );
		bk_main_second_ret	= kpline_ping( 2, 2, nvram_get( "bkup_KpOnlineIcmpSecDest" ) );
		if ( bk_main_ret || bk_main_second_ret )
		{
			is_online = 1;
			if ( strstr( nvram_safe_get( "bkup_wan_proto" ), "4gdhcp" ) )
				net_type = 1;
		}
	}	

_exit:
	cnt += sprintf(sendbuf + cnt, "\"net\":{");
	cnt += sprintf(sendbuf + cnt, "\"net_status\":%d,", is_online);
	cnt += sprintf(sendbuf + cnt, "\"net_type\":%d", net_type);
	cnt += sprintf(sendbuf + cnt, "},");

	cnt += sprintf(sendbuf + cnt, "\"wifi\":{");
	cnt += sprintf(sendbuf + cnt, "\"wifi_status\":%d,", strcmp(nvram_safe_get("wl0_net_mode"),"disabled") == 0 ? 0 : 1);
	cnt += sprintf(sendbuf + cnt, "\"wifi_name\":\"%s\",", nvram_safe_get("wl0_ssid"));
	cnt += sprintf(sendbuf + cnt, "\"wifi_psw\":\"%s\"", nvram_safe_get("wl0_wpa_psk"));
	cnt += sprintf(sendbuf + cnt, "}");
	cnt += sprintf(sendbuf + cnt, "}");

	return cnt;
}

int pack_gpio_value(unsigned char *buf, int dataval)
{
	int ret = 0;
	if (dataval == 0x81)
	{
		ret += sprintf(buf + ret, "\"value\":\"1\"");
	}
	else if (dataval == 0x80)
	{
		ret += sprintf(buf + ret, "\"value\":\"0\"");
	}
	else if (dataval > 0x00)
	{
		ret += sprintf(buf + ret, "\"value\":\"1\"");
	}
	else
	{
		ret += sprintf(buf + ret, "\"value\":\"0\"");
	}

	return ret;
}


#endif

#ifdef HAVE_FG300
int pack_ff_fg300_msg( unsigned char *buf )
{
	int ret = 0;
	if ( nvram_match( "chn_en6", "1" ) )
	{
#ifndef HAVE_FG310
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_BIT, nvram_safe_get( "io_in1_id" ), get_gpio( 16 ), "", 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_BIT, nvram_safe_get( "io_in2_id" ), get_gpio( 15 ), "", 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_BIT, nvram_safe_get( "io_in3_id" ), get_gpio( 13 ), "", 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_BIT, nvram_safe_get( "io_in4_id" ), get_gpio( 22 ), "", 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_BIT, nvram_safe_get( "io_out1_id" ), atoi( nvram_safe_get( "io_do1" ) ), "", 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_BIT, nvram_safe_get( "io_out2_id" ), atoi( nvram_safe_get( "io_do2" ) ), "", 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_BIT, nvram_safe_get( "relay1_id" ), atoi( nvram_safe_get( "io_do3" ) ), "", 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_BIT, nvram_safe_get( "relay2_id" ), atoi( nvram_safe_get( "io_do4" ) ), "", 0 );
#endif
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "AC_OUT1", 0, nvram_safe_get( "ac_enabled1" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "AC_OUT2", 0, nvram_safe_get( "ac_enabled2" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "AC_OUT3", 0, nvram_safe_get( "ac_enabled3" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "DC_OUT1", 0, nvram_safe_get( "dc_enabled1" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "DC_OUT2", 0, nvram_safe_get( "dc_enabled2" ), 0 );
#ifndef HAVE_FG310
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "D_Tem", 0, nvram_safe_get( "board_temperature" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "AI1", 0, nvram_safe_get( "sensorampere1" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "AI2", 0, nvram_safe_get( "sensorampere2" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "DC12V_C", 0, nvram_safe_get( "DCampere1" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "DC24V_C", 0, nvram_safe_get( "DCampere2" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT1_SP", 0, nvram_safe_get( "chn1_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT2_SP", 0, nvram_safe_get( "chn2_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT3_SP", 0, nvram_safe_get( "chn3_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT1_Pz", 0, nvram_safe_get( "chn1_totalpower" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT2_Pz", 0, nvram_safe_get( "chn2_totalpower" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT3_Pz", 0, nvram_safe_get( "chn3_totalpower" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "DC12V_SP", 0, nvram_safe_get( "chn1_dc_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "DC24V_SP", 0, nvram_safe_get( "chn2_dc_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "DC12V_Pz", 0, nvram_safe_get( "chn1_dc_totalpower" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "DC24V_Pz", 0, nvram_safe_get( "chn2_dc_totalpower" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT1_AP", 0, nvram_safe_get( "chn1_active_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT2_AP", 0, nvram_safe_get( "chn2_active_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT3_AP", 0, nvram_safe_get( "chn3_active_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT1_Qz", 0, nvram_safe_get( "chn1_reactive_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT2_Qz", 0, nvram_safe_get( "chn2_reactive_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT3_Qz", 0, nvram_safe_get( "chn3_reactive_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT1_Sz", 0, nvram_safe_get( "chn1_inspecting_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT2_Sz", 0, nvram_safe_get( "chn2_inspecting_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT3_Sz", 0, nvram_safe_get( "chn3_inspecting_power" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT1_PF", 0, nvram_safe_get( "chn1_power_factor" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT2_PF", 0, nvram_safe_get( "chn2_power_factor" ), 0 );
		ret	+= pack_ff_json_node_v25( buf + ret, "6", DATA_STRING, "ACOUT3_PF", 0, nvram_safe_get( "chn3_power_factor" ), 0 );
#endif
	}
}


#endif

#ifdef HAVE_FF2620220721BP5V
void *FF2620220721BP5V_meta_date_period_report(void *arg)
{
	SMTGW_LOG(LOG_LEVEL_NORMAL, "[st] [FF2620220721BP5V_meta_date_period_report] period thread creat success");
	ct_mqtt_t *p = (ct_mqtt_t *)arg;
	// char meta_runtime[16] = {0};
	// strcpy(meta_runtime, nvram_safe_get("meta_runtime"));
	// time_t *runtime = NULL;
	// runtime = (time_t *)meta_runtime;

	int time = 0;

	while ( 1 )
	{
		if ( time >= 86400 )
		{
			time = 0;
			int		ret		= 0;
			unsigned char	timebuf[64]	= "";
			char		buf[1024]	= "";
			GetTimeStamp( timebuf, 0x94 );

			ret	+= sprintf( buf, "{" );
			ret	+= sprintf( buf + ret, "\"msgId\":\"%s\",", "xxx" );
			ret	+= sprintf( buf + ret, "\"ts\":\"%s\",", timebuf );
			ret	+= sprintf( buf + ret, "\"method\":\"device.meta.report\"," );
			ret	+= sprintf( buf + ret, "\"payload\": {" );

			char attr_value[20][20];
			for ( int j = 0; j < 9; j++ )
			{
				get_meta_date( p->svrchn, meta_key[j], attr_value[j] );
				SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [FF2620220721BP5V_meta_date_period_report] meta_key:%s attr_value:%s", meta_key[j], attr_value[j] );
			}

			for ( int i = 0; i < 9; i++ )
			{
				ret += sprintf( buf + ret, "\"%s\":\"%s\",", meta_key[i], attr_value[i] );
			}
			ret--;
			ret += sprintf( buf + ret, "}}" );
			SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [FF2620220721BP5V_meta_date_period_report] sendbuf:%s", buf );
			mosquitto_publish( p->mosq, NULL, p->pubtopic, ret, buf, 1, false );
		}

		time += 30;
		sleep( 30 );
	}
}


void FF2620220721BP5V_meta_date_report( ct_t *ct, int svrchn )
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	if (strcmp(nvram_safe_get("meta_report"), "false") == 0)
	{
		int		ret		= 0;
		unsigned char	timebuf[64]	= "";
		char		buf[1024]	= "";
		GetTimeStamp( timebuf, 0x94 );
		ret	+= sprintf( buf, "{" );
		ret	+= sprintf( buf + ret, "\"msgId\":\"%s\",", "xxx" );
		ret	+= sprintf( buf + ret, "\"ts\":\"%s\",", timebuf );
		ret	+= sprintf( buf + ret, "\"method\":\"device.meta.report\"," );
		ret	+= sprintf( buf + ret, "\"payload\": {" );

		char attr_value[20][40];
		for ( int j = 0; j < 9; j++ )
		{
			get_meta_date( svrchn, meta_key[j], attr_value[j] );
			SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [FF2620220721BP5V_meta_date_report] meta_key:%s attr_value:%s", meta_key[j], attr_value[j] );
		}
		/* MOSQ_ERR_SUCCESS */
		for ( int i = 0; i < 9; i++ )
		{
			ret += sprintf( buf + ret, "\"%s\":\"%s\",", meta_key[i], attr_value[i] );
		}
		ret--;
		ret += sprintf( buf + ret, "}}" );
		SMTGW_LOG( LOG_LEVEL_NORMAL, "[st] [FF2620220721BP5V_meta_date_report] sendbuf:%s", buf );
		int m_ret = mosquitto_publish( p->mosq, NULL, p->pubtopic, ret, buf, 1, false );
		nvram_set( "meta_report", "true" );
	}

	p->svrchn = svrchn;
	pthread_attr_t	att;
	pthread_t	taskId;
	pthread_attr_init( &att );
	pthread_attr_setdetachstate( &att, PTHREAD_CREATE_DETACHED );
	int result = pthread_create( &taskId, &att, FF2620220721BP5V_meta_date_period_report, (void *) p );
}


#endif


#ifdef HAVE_FF2620220721BP5V
int FF2620220721BP5V_pack_ff_json_subdev_key_v25( unsigned char *buf, subdev_arg_t *arg )
{
	int ret = strlen( buf );
	ret	+= sprintf( buf + ret, "\"sub\":{" );
	ret	+= sprintf( buf + ret, "\"product_code\":\"%s\",", arg->product_id );
	ret	+= sprintf( buf + ret, "\"device_code\":\"%s\"", arg->device_id );
	ret	+= sprintf( buf + ret, "}," );
	return(ret);
}


int FF2620220721BP5V_pack_ff_json_head_v25( unsigned char *buf, ct_t *ct, int type )
{
	int		idx = 0, ret = 0;
	unsigned char	timebuf[64]	= "";
	ct_mqtt_t	*p		= &ct->pa.mqtt_s;
	GetTimeStamp( timebuf, 0x94 );

	ret	+= sprintf( buf, "{" );
	ret	+= sprintf( buf + ret, "\"msgId\":\"%s\",", "xxx" );
	/* ret += sprintf(buf + ret, "\"ts\":\"%s\",", timebuf); */

	/*
	 * if (strcmp(msg_type, "device.prop.report") == 0)
	 * {
	 */
	if ( type == 0 )
	{
		ret += sprintf( buf + ret, "\"method\":\"device.prop.report\"," );
	}else if ( type == 6 )
	{
		ret += sprintf( buf + ret, "\"method\":\"device.event.report\"," );
	}else {
		ret += sprintf( buf + ret, "\"method\":\"device.prop.read.reply\"," );
	}

	/*
	 * }
	 * else
	 * {
	 * 	ret += sprintf(buf + ret, "\"method\":\"%s.reply\",", msg_type);
	 * }
	 */

	strcpy( msg_type, "" );
	return(ret);
}


int FF2620220721BP5V_mqtt_ff_send_v25( ct_t *ct, char *buf, int len, subdev_arg_t *arg, int type )
{
	unsigned char	senduf[1024 * 101]	= "";
	ct_mqtt_t	*p			= &ct->pa.mqtt_s;
	FF2620220721BP5V_pack_ff_json_head_v25( senduf, ct, type );
	int ret = FF2620220721BP5V_pack_ff_json_subdev_key_v25( senduf, arg );
	ret += sprintf( senduf + ret, "\"payload\": {" );
	memcpy( senduf + ret, buf, len );
	ret += len;
	ret--;
	ret += pack_ff_json_tail_v25( senduf + ret );

	PRINT_APP_TRACE( senduf, ret );

	char connstat[32] = "";
	sprintf( connstat, "connstat%d", ct->idx + 1 );
	if ( 0 == atoi( nvram_safe_get( connstat ) ) )
	{
		if ( p->datastore == 1 )
		{
			common_history_msg_store( ct, senduf );
		}
	}else {
		mosquitto_publish( p->mosq, NULL, p->pubtopic, ret, senduf, 1, false );
	}
}


int FF2620220721BP5V_pack_ff_json_node_v25( unsigned char *buf, unsigned char type, unsigned char *data_addr, int dataval,
					    unsigned char *datastr, unsigned char iv )
{
	int		idx = 0, ret = 0, i = 0;
	unsigned char	timebuf[64]	= "";
	unsigned char	tmpbuf[128]	= "";
	char		*pRet		= tmpbuf;

	/* SMTGW_LOG(LOG_LEVEL_DEBUG, "iv:%d\n", iv); */
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	/* ret += sprintf(buf, "{"); */
	if ( iv )
	{
		ret += sprintf( buf + ret, "\"%s\":null", data_addr );
	}else {
		/*
		 * switch (type)
		 * {
		 * case DATA_UINT8: // bool
		 * {
		 * unsigned char ch = atoi(datastr);
		 * ret += sprintf(buf + ret, "\"%s\":%c", data_addr, ch);
		 * break;
		 * }
		 * case DATA_UINT16: // short
		 * case DATA_INT16:  // unsigned short
		 * {
		 * unsigned short dataval = atoi(datastr);
		 * ret += sprintf(buf + ret, "\"%s\":%hu", data_addr, dataval);
		 * break;
		 * }
		 * case DATA_UINT32: // int32
		 * case DATA_INT32:
		 * {
		 * unsigned int dataval = atoi(datastr);
		 * ret += sprintf(buf + ret, "\"%s\":%d", data_addr, dataval);
		 * break;
		 * }
		 * case DATA_FLOAT: // float
		 * {
		 * float dataval = atof(datastr);
		 * ret += sprintf(buf + ret, "\"%s\":%.2f", data_addr, dataval);
		 * break;
		 * }
		 * default:
		 * {
		 * unsigned int dataval = atoi(datastr);
		 * ret += sprintf(buf + ret, "\"%s\":%d", data_addr, dataval);
		 * break;
		 * }
		 * }
		 * // ret += sprintf(buf + ret, "\"%s\":%s", data_addr, datastr);
		 */
		ret += sprintf( buf + ret, "\"%s\":%s", data_addr, datastr );
	}
	/* ret += sprintf(buf + ret, "}"); */

	ret += sprintf(buf + ret, ",");
	return ret;
}


int FF2620220721BP5V_report_msg_v25( ct_t *ct, struct sub_msg_s *msg, char attr[][20], int len )
{
	ct_mqtt_t		*p = &ct->pa.mqtt_s;
	plc_t			*p_elm;
	struct list_head	*p_list;
	struct list_head	*p_q;

	unsigned char	buf[1024 * 100] = "";
	int		ret = 0, idx = 0;
#define MAXLEN 1024 * 99
	int i = 0, j = 0, nodecnt = 0, maxnode = p->maxnode;

	extern unsigned char timebuf[64];
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	char connstat[32] = "";
	sprintf( connstat, "connstat%d", ct->idx + 1 );

	if ( !nvram_match( connstat, "1" ) )
	{
		history_data_record_by_center( ct );
		return(0);
	}

	int sret = 0, startpos = 0;

	char	*devcode;
	int	devpos = 0;
	list_for_each_safe( p_list, p_q, &plc_list )
	{
		p_elm = list_entry( p_list, plc_t, chn_node );
		if ( msg->chn != p_elm->chn )
			continue;

		if ( !(p_elm->bindcenter == 0 || p_elm->bindcenter == (ct->idx + 1) ) )
			continue;

		plc_data_node_t		*elm;
		struct list_head	*list;
		struct list_head	*q;

		subdev_arg_t		*dev;
		struct list_head	*dev_list;
		struct list_head	*dev_q;
		int			tmp = 0;
		if ( list_empty( &p_elm->plc_data_list ) )
			continue;
		list_for_each_safe( dev_list, dev_q, &p_elm->subdev_args_list )
		{
			dev = list_entry( dev_list, subdev_arg_t, node );
			if ( strcmp( dev->product_id, msg->product_code ) != 0 || strcmp( dev->device_id, msg->device_code ) != 0 )
				continue;
			list_for_each_safe( list, q, &p_elm->plc_data_list )
			{
				elm = list_entry( list, plc_data_node_t, node );

				int cmp_flag = 0;
				if ( !strcmp( elm->devaddr_str, dev->addr ) )
					cmp_flag = 1;
				if ( !cmp_flag )
					continue;
				if ( elm->rdwr == 2 )
					continue;
				int filter_flag = 0;

				for ( j = 0; j < elm->cnt; j++ )
				{
					char	dataname[DATA_ID_LEN]	= "";
					char	dataval[256]		= "";
					common_get_node_value( j, elm, dataname, dataval, 0 );
					for ( int i = 0; i < len; i++ )
					{
						if ( strcmp( dataname, attr[i] ) == 0 )
						{
							break;
						}else if ( i == len - 1 )
						{
							goto continue_;
						}
					}
					if ( (nodecnt >= maxnode) || ret >= MAXLEN )
					{
						mqtt_ff_send_v25( ct, buf, ret );

						ret	= 0;
						nodecnt = 0;
						usleep( 200000 );
						memset( buf, 0, sizeof(buf) );
					}
					nodecnt++;
					numcmp_t *np = elm->numcmp;
					if ( np )
					{
						char	dataid[64]	= "";
						char	plcval[32]	= "";
						char	outval[32]	= "";

						if ( np->plcrpt )
						{
							ret += FF2620220721BP5V_pack_ff_json_node_v25( buf + ret, elm->datatype, dataname, 0, dataval, elm->iv );
						}

						if ( elm->cnt == 1 )
						{
							sprintf( dataid, "%s", np->dataid );
						}else {
							sprintf( dataid, "%s%d", np->dataid, j + 1 );
						}

						plc_mgmt_plc_val_compt( elm, dataval, outval );
						ret += FF2620220721BP5V_pack_ff_json_node_v25( buf + ret, elm->datatype, dataname, 0, outval, elm->iv );
					}else {
						ret += FF2620220721BP5V_pack_ff_json_node_v25( buf + ret, elm->datatype, dataname, 0, dataval, elm->iv );
					}
					if ( elm->datatype == DATA_STRING || elm->datatype == DATA_STRING_CHAR )
					{
						break;
					}
				}
continue_:                      ;
			}

			FF2620220721BP5V_mqtt_ff_send_v25( ct, buf, ret, dev, 1 );
			memset( buf, 0, sizeof(buf) );
			ret = 0;
		}
	}
	if ( strlen( buf ) > 0 )
	{
		return;
	}
}
#endif
#ifdef HAVE_FF3620220217P3WK
int cy_mqtt_ff_send_v25(ct_t *ct, char *buf, int len,char *pub_topic)
{
	unsigned char senduf[1024 * 101] = "";
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	int ret = pack_ff_json_head_v25(senduf, ct);
	memcpy(senduf + ret, buf, len);
	ret += len;
	ret--;
	ret += pack_ff_json_tail_v25(senduf + ret);

	SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s]==>len:%d, topic:%s", __func__, ret,pub_topic);
	PRINT_APP_TRACE(senduf, ret);

	char connstat[32] = "";
	sprintf(connstat, "connstat%d", ct->idx + 1);
	if (0 == atoi(nvram_safe_get(connstat)))
	{
		if (p->datastore == 1)
		{
			common_history_msg_store(ct, senduf);
		}
	}
	else
	{
		mosquitto_publish(p->mosq, NULL,pub_topic, ret, senduf, 1, false);
	}
}

int cy_report_ff_msg_all_v25(ct_t *ct)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;

	unsigned char buf[1024 * 100] = "";
	int ret = 0, idx = 0;
#define MAXLEN 1024 * 99
	int i = 0, j = 0, nodecnt = 0, maxnode = p->maxnode;
	extern unsigned char timebuf[64];
	GetTimeStamp(timebuf, TRNS_PROTO_MQTT_FF);

	char connstat[32] = "";
	sprintf(connstat, "connstat%d", ct->idx + 1);
	if (!nvram_match(connstat, "1"))
	{
		history_data_record_by_center(ct);
		return 0;
	}

	int sret = 0, startpos = 0;

	char *devcode;
	int devpos = 0;
	for(int ryc = 0;ryc < p->multopic_cnt;ryc++)
	{

	
		list_for_each_safe(p_list, p_q, &plc_list)
		{
			p_elm = list_entry(p_list, plc_t, chn_node);

			DLOG(LOG_LEVEL_DEBUG, "xxx");
			if (!muli_center_bind_check(ct, p_elm->bindcenter))
				continue;

			plc_data_node_t *elm;
			struct list_head *list;
			struct list_head *q;
			list_for_each_safe(list, q, &p_elm->plc_data_list)
			{
				elm = list_entry(list, plc_data_node_t, node);
				char pub_topic[128] ="";
				char pub_topic_value[128] ="";
				sprintf(pub_topic,"pub_topic%s",elm->bind_topic);
				strcpy(pub_topic_value,nvram_safe_get(pub_topic));
				if (strcmp(pub_topic_value,p->mult_topic[ryc]) != 0)
					continue;
				
				if (elm->rdwr == 2)
					continue;
				for (j = 0; j < elm->cnt; j++)
				{
					char dataname[DATA_ID_LEN] = "";
					char dataval[256] = "";
					common_get_node_value(j, elm, dataname, dataval, 0);
					if ((nodecnt >= maxnode) || ret >= MAXLEN)
					{
						cy_mqtt_ff_send_v25(ct, buf, ret,p->mult_topic[ryc]);

						ret = 0;
						nodecnt = 0;
						usleep(200000);
						memset(buf, 0, sizeof(buf));
					}
					nodecnt++;
					numcmp_t *np = elm->numcmp;
					if (np)
					{
						char dataid[64] = "";
						char plcval[32] = "";
						char outval[32] = "";

						int plcrpt = np->plcrpt;
						if (plcrpt)
						{

							ret += pack_ff_json_node_V25(buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv);

						}
						if (elm->cnt == 1)
						{

							sprintf(dataid, "%s", np->dataid);
						}
						else
						{

							sprintf(dataid, "%s%d", np->dataid, j + 1);
						}

						plc_mgmt_plc_val_compt(elm, dataval, outval);


				ret += pack_ff_json_node_V25(buf + ret, elm->devaddr_str, DATA_STRING, dataid, 0, outval, elm->iv);
					}
					else
					{
				ret += pack_ff_json_node_V25(buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv);
					}
					if (elm->datatype == DATA_STRING || elm->datatype == DATA_STRING_CHAR)
					{
						break;
					}
				}
			}
		}

		if (strlen(buf) > 0)
		{
			cy_mqtt_ff_send_v25(ct, buf, ret,p->mult_topic[ryc]);
			memset(buf,0,sizeof(buf));
			ret = 0;
		}
	}
	if (nvram_match("chn_en6", "1") && nvram_match("ioaplpro", "0"))
	{
		int bindcenter = atoi(nvram_safe_get("iobindcenter"));
		if (muli_center_bind_check(ct, bindcenter))
		{


			if (nvram_match("io_in1", "1"))
			{
				//ret += pack_ff_json_node_v25(buf + ret, "IO", DATA_BIT, nvram_safe_get("io_in1_id"), get_gpio(17), "", 0);

			}
			if (nvram_match("io_in2", "1"))
			{
				//ret += pack_ff_json_node_v25(buf + ret, "IO", DATA_BIT, nvram_safe_get("io_in2_id"), get_gpio(29), "", 0);

			}
		}
	}

	
}
#endif

int report_ff_msg_all_v25( ct_t *ct )
{
#ifdef HAVE_SMTGW_ITERATION
	mqtt_topic_report_all( ct );
	return;
#endif
	ct_mqtt_t		*p = &ct->pa.mqtt_s;
	plc_t			*p_elm;
	struct list_head	*p_list;
	struct list_head	*p_q;

	unsigned char	buf[1024 * 100] = "";
	int		ret = 0, idx = 0;
#define MAXLEN 1024 * 99
	int i = 0, j = 0, nodecnt = 0, maxnode = p->maxnode;
#ifdef HAVE_FF3820220210PBUQ
	unsigned char sendbuf[1024 * 101];
	memset(sendbuf,0,sizeof(sendbuf));
	int topic_flag = atoi(nvram_safe_get("FF3820220210PBUQ_topic_flag"));
#endif
	extern unsigned char timebuf[64];
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );

	char connstat[32] = "";
	sprintf( connstat, "connstat%d", ct->idx + 1 );
	if ( !nvram_match( connstat, "1" ) )
	{
		history_data_record_by_center(ct);
		return 0;
	}

	int sret = 0, startpos = 0;

	char	*devcode;
	int	devpos = 0;
#ifdef HAVE_FF3320220215XKBN
	cJSON		* root		= cJSON_CreateObject();
	cJSON		* dataObj	= cJSON_CreateArray();
	unsigned char	timestamp[128]	= "";
	FF3320220215XKBN_get_time( timestamp );
	cJSON_AddItemToObject( root, "d", dataObj );
#endif

	list_for_each_safe( p_list, p_q, &plc_list )
	{
		p_elm = list_entry(p_list, plc_t, chn_node);
#ifdef HAVE_FF6620231109EUWD
		if(p_elm->devtyp == PLC_PQMTC)
			continue;	
#endif
		DLOG(LOG_LEVEL_DEBUG, "xxx");
		if (!muli_center_bind_check(ct, p_elm->bindcenter))
			continue;

		plc_data_node_t		*elm;
		struct list_head	*list;
		struct list_head	*q;
#ifdef HAVE_FF2620220721BP5V
		int			sub_count = 0;
		subdev_arg_t		*dev;
		struct list_head	*dev_list;
		struct list_head	*dev_q;
		int			tmp = 0;
		if ( list_empty( &p_elm->plc_data_list ) )
			continue;
		list_for_each_safe( dev_list, dev_q, &p_elm->subdev_args_list )
		{
			dev = list_entry( dev_list, subdev_arg_t, node );
#endif
#ifdef HAVE_FF9120200214W6ER
		char word[256] = "";
		char *next, *wordlist;
		char dev_para_cmd[32]		= "";
		char dev_para_cmd_count[32]	= "";
		char cmdlist[MAXLEN]		= "";
		sprintf( dev_para_cmd, "dev_para_list%d", p_elm->chn );
		sprintf( dev_para_cmd_count, "dev_para_cnt%d", p_elm->chn );
		strcpy( cmdlist, nvram_safe_get( dev_para_cmd ) );
		int realcount = atoi( nvram_safe_get( dev_para_cmd_count ) );
		wordlist = cmdlist;
		foreach( word, wordlist, next )
		{
			char	devaddr[32]	= "";
			char	dev_pid[128]	= "";
			char	dev_seq[128]	= "";
			char	dev_gid[128]	= "";
			char	dev_eid[128]	= "";
				char dev_ismanualenter[128] = "";
				char *port = word;
				strcpy(devaddr, strsep(&port, ","));
				strcpy(dev_pid, strsep(&port, ","));
				strcpy(dev_seq, strsep(&port, ","));
				strcpy(dev_gid, strsep(&port, ","));
				strcpy(dev_eid, strsep(&port, ","));
				strcpy(dev_ismanualenter, strsep(&port, ","));
#endif
		list_for_each_safe( list, q, &p_elm->plc_data_list )
		{
			elm = list_entry( list, plc_data_node_t, node );
#ifdef HAVE_FF9120200214W6ER
			if ( strcmp( devaddr, elm->devaddr_str ) != 0 )
				continue;
#endif
#ifdef HAVE_FF2620220721BP5V
			int cmp_flag = 0;

			if ( !strcmp( elm->devaddr_str, dev->addr ) )
				cmp_flag = 1;

			if ( !cmp_flag )
				continue;

			sub_count++;
#endif
#ifdef HAVE_FF62534000197588
			if ( elm->iv )
				continue;
#endif
#ifdef HAVE_FF0220230411CPN4
			char manufacturer[64] = "";
			sprintf( manufacturer, "manufacturer%s", nvram_safe_get( "chn" ) );
			/* APP_TRACE("[%s] [%s] [%d]  manufacturer=%s",__FILE__,__func__,__LINE__,manufacturer); */
			if ( nvram_match( manufacturer, "4" ) )
			{
				if ( elm->iv )
				{
					APP_TRACE( "[%s] [%s] [%d]  Collect null", __FILE__, __func__, __LINE__ );
					continue;
				}
			}
#endif
			if ( elm->rdwr == 2 )
				continue;
#ifdef HAVE_FF2620201009IRML
			int endflag = 0;
			if ( strstr( buf, elm->devicename ) )
			{
				startpos	= 0;
				devpos		= 0;
				memset( starbuf, 0x00, sizeof(starbuf) );
				memset( endbuf, 0x00, sizeof(endbuf) );
				devcode = strstr( buf, elm->devicename );

				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "strlen(buf)=[%d]devcodelen:%d[%s]", strlen( buf ), strlen( devcode ), devcode );
				startpos += (strlen( buf ) - strlen( devcode ) );
				while ( *devcode++ )
				{
					devpos++;
					if ( *devcode == '}' || *devcode == NULL )
						break;
				}
				startpos += devpos;
				strncpy( starbuf, buf, startpos );
				strcpy( endbuf, buf + startpos );

				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "orgbuf+sret:%s", buf + startpos );
				startpos += sprintf( starbuf + startpos, "," );
				memset( buf, 0x00, sizeof(buf) );
				memcpy( buf, starbuf, startpos );
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "orgbuf:%s", buf );
				ret = startpos;
			}
#endif
			for ( j = 0; j < elm->cnt; j++ )
			{
				char	dataname[DATA_ID_LEN]	= "";
				char	dataval[256]		= "";
				common_get_node_value( j, elm, dataname, dataval, 0 );
				if ( (nodecnt >= maxnode) || ret >= MAXLEN )
				{
#ifdef HAVE_FF2620201009IRML
					buf[ret - 1] = 0x7D;
					mqtt_ff_send_FF2620201009IRML( ct, buf, ret );
#elif HAVE_FF3320220215XKBN
					cJSON_AddItemToObject( root, "ts", cJSON_CreateString( timestamp ) );
					mqtt_ff_send_FF3320220215XKBN( ct, root, ret );
					cJSON_Delete( root );
					root	= cJSON_CreateObject();
					dataObj = cJSON_CreateArray();
					FF3320220215XKBN_get_time( timestamp );
					cJSON_AddItemToObject( root, "ts", cJSON_CreateString( timestamp ) );
					cJSON_AddItemToObject( root, "d", dataObj );
#elif HAVE_FF9120200214W6ER
					FF9120200214W6ER_mqtt_ff_send_v25(ct, buf, ret, dev_pid, dev_seq, dev_gid, dev_eid, devaddr,dev_ismanualenter);
#elif HAVE_FF3820220210PBUQ
					if ( topic_flag == 1 )
					{
						goto _FF3820220210PBUQ_send;
					}else{
						mqtt_ff_send_v25( ct, buf, ret );
					}

#else

					mqtt_ff_send_v25( ct, buf, ret );
#endif

					ret	= 0;
					nodecnt = 0;
					usleep( 200000 );
					memset( buf, 0, sizeof(buf) );
				}
				nodecnt++;
				numcmp_t *np = elm->numcmp;
				if ( np )
				{
					char	dataid[64]	= "";
					char	plcval[32]	= "";
					char	outval[32]	= "";

					int plcrpt = np->plcrpt;
#ifdef HAVE_SW
					plcrpt = 0;
#endif
#ifndef HAVE_FF2620220721BP5V
					if ( plcrpt )
					{
#ifdef HAVE_FF2620201009IRML
						if ( (elm->cnt - 1) == j )
						{
							endflag = 1;
						}else {
							endflag = 0;
						}
						ret += mqtt_pack_json_node( buf + ret, elm->datatype, dataname, dataval, "", elm->devicename, endflag, j, buf );
#elif HAVE_FF3320220215XKBN
						FF3320220215XKBN_Calculation_Data( dataObj, elm->datatype, dataname, dataval );
#elif HAVE_FF62535000239393
						ret += pack_ff_json_node_V25( buf + ret, p_elm->chn, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv );
#elif HAVE_FF3820220210PBUQ
						ret += pack_ff_json_node_V25_switch( buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv, topic_flag );
#else

						ret += pack_ff_json_node_V25( buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv );
#endif
					}
#endif
					if ( elm->cnt == 1 )
					{
						sprintf( dataid, "%s", np->dataid );
					}else {
						sprintf( dataid, "%s%d", np->dataid, j + 1 );
					}

					plc_mgmt_plc_val_compt( elm, dataval, outval );
#ifdef HAVE_FF2620201009IRML
					if ( (elm->cnt - 1) == j )
					{
						endflag = 1;
					}else{
						endflag = 0;
					}
					ret += mqtt_pack_json_node( buf + ret, elm->datatype, dataname, dataval, outval, elm->devicename, endflag, j, buf );
#elif HAVE_FF3320220215XKBN
					FF3320220215XKBN_Calculation_Data( dataObj, elm->datatype, dataname, dataval );
#elif HAVE_FF62535000239393
					ret += pack_ff_json_node_V25( buf + ret, p_elm->chn, elm->devaddr_str, DATA_STRING, dataid, 0, outval, elm->iv );
#elif HAVE_FF2620220721BP5V
					ret += FF2620220721BP5V_pack_ff_json_node_v25( buf + ret, elm->datatype, dataname, 0, outval, elm->iv );
#elif HAVE_FF3820220210PBUQ
					ret += pack_ff_json_node_V25_switch( buf + ret, elm->devaddr_str, DATA_STRING, dataid, 0, outval, elm->iv, topic_flag );
#else

					ret += pack_ff_json_node_V25( buf + ret, elm->devaddr_str, DATA_STRING, dataid, 0, outval, elm->iv );
#endif
				}else {
#ifdef HAVE_FF2620201009IRML
					if ( (elm->cnt - 1) == j )
					{
						endflag = 1;
					}else {
						endflag = 0;
					}
					ret += mqtt_pack_json_node( buf + ret, elm->datatype, addr_num, dataval, "", elm->devicename, endflag, j, buf );
#elif HAVE_FF3320220215XKBN
					FF3320220215XKBN_Calculation_Data( dataObj, elm->datatype, dataname, dataval );
#elif HAVE_FF62535000239393
					ret += pack_ff_json_node_V25( buf + ret, p_elm->chn, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv );
#elif HAVE_FF2620220721BP5V
					ret += FF2620220721BP5V_pack_ff_json_node_v25( buf + ret, elm->datatype, dataname, 0, dataval, elm->iv );
#elif HAVE_FF3820220210PBUQ
					ret += pack_ff_json_node_V25_switch( buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv, topic_flag );
#else
					ret += pack_ff_json_node_V25( buf + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv );
#endif
				}
				if ( elm->datatype == DATA_STRING || elm->datatype == DATA_STRING_CHAR )
				{
					break;
				}
			}
		}
#ifdef HAVE_FF9120200214W6ER
				if (strlen(buf) > 0)
					FF9120200214W6ER_mqtt_ff_send_v25(ct, buf, ret, dev_pid, dev_seq, dev_gid, dev_eid, devaddr,dev_ismanualenter);

		memset( buf, 0, sizeof(buf) );
		ret = 0;
	}
#endif
#ifdef HAVE_FF2620220721BP5V
		if ( sub_count != 0 )
		{
			FF2620220721BP5V_mqtt_ff_send_v25( ct, buf, ret, dev, 0 );
			memset( buf, 0, sizeof(buf) );
			sub_count	= 0;
			ret		= 0;
		}
	}
#endif
	}
#ifdef HAVE_FG300

#ifdef HAVE_FF3820220210PBUQ
	if ( topic_flag == 1 )
	{
_FF3820220210PBUQ_send:
		ret = FF3820220210PBUQ_pack_ff_json_V25(buf,sendbuf,ret);
		mqtt_FF3820220210PBUQ_send_v25(ct, sendbuf, ret);
	}else{
		ret += pack_ff_fg300_msg( buf + ret );
	}

#else
	ret += pack_ff_fg300_msg( buf + ret );
#endif

#else

	if ( nvram_match( "chn_en6", "1" ) && nvram_match( "ioaplpro", "0" ) )
	{
		int bindcenter = atoi( nvram_safe_get( "iobindcenter" ) );
		if ( muli_center_bind_check( ct, bindcenter ) )
		{
#ifdef HAVE_FGD100_V1_1
			if ( nvram_match( "io_in1", "1" ) )
			{
				ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in1_id" ), atoi( nvram_safe_get( "DI1" ) ), "", 0 );
			}
			if ( nvram_match( "io_in2", "1" ) )
			{
				ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in2_id" ), atoi( nvram_safe_get( "DI2" ) ), "", 0 );
			}
			if ( nvram_match( "io_in3", "1" ) )
			{
				ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in3_id" ), atoi( nvram_safe_get( "DI3" ) ), "", 0 );
			}
			if ( nvram_match( "io_in4", "1" ) )
			{
				ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_in4_id" ), atoi( nvram_safe_get( "DI4" ) ), "", 0 );
			}

			if ( nvram_match( "io_out1", "1" ) )
			{
				ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_out1_id" ), atoi( nvram_safe_get( "DO1" ) ), "", 0 );
			}
			if ( nvram_match( "io_out2", "1" ) )
			{
				ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_out2_id" ), atoi( nvram_safe_get( "DO2" ) ), "", 0 );
			}
			if ( nvram_match( "io_out3", "1" ) )
			{
				ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_out3_id" ), atoi( nvram_safe_get( "DO3" ) ), "", 0 );
			}
			if ( nvram_match( "io_out4", "1" ) )
			{
				ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_out4_id" ), atoi( nvram_safe_get( "DO4" ) ), "", 0 );
			}
			/*	APP_TRACE("[%s] [%s] [%d]  report json IO  buf=%sret=%d",__FILE__,__func__,__LINE__,buf,ret); */
#else

#ifdef HAVE_FF3320220215XKBN
			if ( nvram_match( "io_in1", "1" ) )
			{
				char val[4] = "";
				sprintf( val, "%d", get_gpio( 17 ) );
				FF3320220215XKBN_Calculation_Data( dataObj, DATA_BIT, nvram_safe_get( "io_in1_id" ), val );
			}
			if ( nvram_match( "io_in2", "1" ) )
			{
				char val[4] = "";
				sprintf( val, "%d", get_gpio( 29 ) );
				FF3320220215XKBN_Calculation_Data( dataObj, DATA_BIT, nvram_safe_get( "io_in2_id" ), val );
			}
#else

			if ( nvram_match( "io_in1", "1" ) )
			{
#ifdef HAVE_FF62511000508AE8
				ret += pack_ff_json_node_v25_io(buf + ret, "IO", DATA_BIT, nvram_safe_get("io_in1_id"), get_gpio(17), "", 0);
#else
				//ret += pack_ff_json_node_v25(buf + ret, "IO", DATA_BIT, nvram_safe_get("io_in1_id"), get_gpio(17), "", 0);
#endif
			}
			if (nvram_match("io_in2", "1"))
			{
#ifdef HAVE_FF62511000508AE8
				ret += pack_ff_json_node_v25_io(buf + ret, "IO", DATA_BIT, nvram_safe_get("io_in2_id"), get_gpio(29), "", 0);
#else
				//ret += pack_ff_json_node_v25(buf + ret, "IO", DATA_BIT, nvram_safe_get("io_in2_id"), get_gpio(29), "", 0);
#endif
			}
#ifdef HAVE_FF62511000508AE8
			{
				/* if(strlen(nvram_safe_get("io_out3_do"))>0){ */
				if ( nvram_match( "io_out3", "1" ) )
				{
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "io_out3_id" ), atoi( nvram_safe_get( "io_out3_do" ) ), "", 0 );
				}
				/* if(strlen(nvram_safe_get("io_out4_relay"))>0){ */
				if ( nvram_match( "io_out4", "1" ) )
				{
					ret += pack_ff_json_node_v25( buf + ret, "IO", DATA_BIT, nvram_safe_get( "relay_id" ), atoi( nvram_safe_get( "io_out4_relay" ) ), "", 0 );
				}
			}
#endif
#endif
#endif
		}
	}
#endif

#ifdef HAVE_FGD100_V1_1
	if ( nvram_match( "chn_en7", "1" ) && nvram_match( "adcaplpro", "0" ) )
	{
		int bindcenter = atoi( nvram_safe_get( "adcbindcenter" ) );
		if ( bindcenter == 0 || bindcenter == (ct->idx + 1) )
		{
			int adc_ret = fgd100_adc_data_pack( buf, ret );
			ret = adc_ret;
		}
	}
#endif
#ifdef HAVE_FF3320220215XKBN
	cJSON_AddItemToObject( root, "ts", cJSON_CreateString( timestamp ) );
	mqtt_ff_send_FF3320220215XKBN( ct, root, ret );
	cJSON_Delete( root );
#else

	if ( strlen( buf ) > 0 )
	{
#ifdef HAVE_FF2620201009IRML
		buf[ret - 1] = 0x7D;
		mqtt_ff_send_FF2620201009IRML( ct, buf, ret );
#elif HAVE_FF62564000194A7B
		buf[ret - 1] = 0x7D;
		mqtt_ff_send_FF62564000194A7B( ct, buf, ret );
#elif HAVE_FF2620220721BP5V
		return;
#elif HAVE_FF9120200214W6ER
		return;
#elif HAVE_FF3820220210PBUQ
		if ( topic_flag == 1 )
			return;

		mqtt_ff_send_v25( ct, buf, ret );
#else
		mqtt_ff_send_v25( ct, buf, ret );
#endif
	}
#endif
}
#ifdef HAVE_FF3620220217P3WK
typedef struct group_point_s
{
	char chnid[10];
	char devid[10];
	char portid[128];
} group_point_t;

void get_associated_point_group(group_point_t *gp,int *cnt,char *associated_portid,char *associated_devid,int chn)
{
	int group_chn = atoi(nvram_safe_get("pointgroupcnt"));
	char tmp_key[38] = "";
	int associated_idx;
	int tmp_cnt = 0;
	for(int i = 0; i<group_chn ;i++)
	{
		sprintf(tmp_key,"associated_point%d",i+1);
		associated_idx = atoi(nvram_safe_get(tmp_key));

		sprintf(tmp_key,"grouppoint_list%d",i+1);
		char word[256] = "";
		char *next, *wordlist;
		char devlist[256*5] = "";
		strcpy(devlist,nvram_safe_get(tmp_key));

		int idx = 0;
		int found = 0;
		foreach (word, devlist, next)
		{
			if(++idx == associated_idx)
			{
				char *port = word;
				char chnid[10] = "";
				char devid[10] = "";
				char portid[128] = "";

				strcpy(chnid, strsep(&port, ","));
				strcpy(devid, strsep(&port, ","));
				strcpy(portid, strsep(&port, ","));
				if(chn == atoi(chnid) && strcmp(associated_devid,devid) == 0 && strcmp(associated_portid,portid)==0)
				{
					found = 1;
					break;
				}
			}
			
		}
		idx = 0;
		if(found)
		{
			foreach (word, devlist, next)
			{
				if(++idx == associated_idx)continue;
				char *port = word;
				char chnid[10] = "";
				char devid[10] = "";
				char portid[128] = "";

				strcpy(gp[tmp_cnt].chnid, strsep(&port, ","));
				strcpy(gp[tmp_cnt].devid, strsep(&port, ","));
				strcpy(gp[tmp_cnt].portid, strsep(&port, ","));
				tmp_cnt++;
				
			}
			APP_TRACE("[st]associated found! arrary cnt:%d",tmp_cnt);
			*cnt = tmp_cnt;
			return;
		}
	}
	*cnt = tmp_cnt;
	return;

}
void pack_point_group_data(ct_t *ct,char *data,group_point_t *gp,int group_point_cnt)
{
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;

	unsigned char buf[1024 * 100] = "";
	int ret = 0, idx = 0;
	ret = strlen(data);
#define MAXLEN 1024 * 99
	int i = 0, j = 0, nodecnt = 0, maxnode = p->maxnode;
		list_for_each_safe(p_list, p_q, &plc_list)
		{
			p_elm = list_entry(p_list, plc_t, chn_node);
			DLOG(LOG_LEVEL_DEBUG, "xxx");
			if (!muli_center_bind_check(ct, p_elm->bindcenter))
				continue;
			plc_data_node_t *elm;
			struct list_head *list;
			struct list_head *q;
			list_for_each_safe(list, q, &p_elm->plc_data_list)
			{
				elm = list_entry(list, plc_data_node_t, node);
				for (int gp_cnt = 0; gp_cnt < group_point_cnt; gp_cnt++)
				{
					if(atoi(gp[gp_cnt].chnid)!=p_elm->chn ||strcmp(gp[gp_cnt].devid,elm->devaddr_str)!=0 || strcmp(gp[gp_cnt].portid,elm->portid)!=0)
					{
						if(gp_cnt == group_point_cnt-1)
						{
							goto _Filter;
						}
						
					}else{
						break;
					}
						
				}
				if (elm->rdwr == 2)
					continue;
				for (j = 0; j < elm->cnt; j++)
				{
					char dataname[DATA_ID_LEN] = "";
					char dataval[256] = "";
					common_get_node_value(j, elm, dataname, dataval, 0);
					// if ((nodecnt >= maxnode) || ret >= MAXLEN)
					// {
					// 	mqtt_ff_send_v25(ct, buf, ret);


					// 			ret = 0;
					// 			nodecnt = 0;
					// 			usleep(200000);
					// 			memset(buf, 0, sizeof(buf));
					// }
					nodecnt++;
					numcmp_t *np = elm->numcmp;
					if (np)
					{
						char dataid[64] = "";
						char plcval[32] = "";
						char outval[32] = "";
						int plcrpt = np->plcrpt;
						if (plcrpt)
						{
							ret += pack_ff_json_node_V25(data + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv);
						}
						if (elm->cnt == 1)
						{

							sprintf(dataid, "%s", np->dataid);
						}
						else
						{

							sprintf(dataid, "%s%d", np->dataid, j + 1);
						}
						plc_mgmt_plc_val_compt(elm, dataval, outval);
						ret += pack_ff_json_node_V25(data + ret, elm->devaddr_str, DATA_STRING, dataid, 0, outval, elm->iv);
					}
					else
					{
						ret += pack_ff_json_node_V25(data + ret, elm->devaddr_str, elm->datatype, dataname, 0, dataval, elm->iv);
					}
					if (elm->datatype == DATA_STRING || elm->datatype == DATA_STRING_CHAR)
					{
						break;
					}
				}
_Filter:
				APP_TRACE("[st]jump");
			}

		}
}

void FF3620220217P3WK_data_change_pack_single(ct_t *c, plc_t *p, char *data,char *pubtopic,char *associated_portid,char *associated_devid)
{
	int i = c->idx;
	int len = strlen(data);
	int bindcenter = p->bindcenter;
	if (len == 0)
		return;

	int chn = p->chn;
	ct_mqtt_t *mp = &c->pa.mqtt_s;
	group_point_t gp[20];

	int group_point_cnt = 0;
	get_associated_point_group(gp,&group_point_cnt,associated_portid,associated_devid,chn);
	APP_TRACE("[%s] [%d] group_point_cnt:%d",__func__,__LINE__,group_point_cnt);
	if( group_point_cnt > 0)
	{
		APP_TRACE("[%s] [%d] before:%s",__func__,__LINE__,data);
		pack_point_group_data(c,data,gp,group_point_cnt);
		APP_TRACE("[%s] [%d] after:%s",__func__,__LINE__,data);
		len = strlen(data);
	}
	

	pthread_mutex_lock(&p->data_change[i].mutex);
	if ((c->proto == TRNS_PROTO_FF_MQTT_NEW) && (mp->mutchange == 2))
	{
		strncpy(p->data_change[i].data + p->data_change[i].datalen, data, len);
		p->data_change[i].datalen += len;
		if (p->data_change[i].datalen + 1024 >= CHANGBUFLEN)
		{
			p->data_change[i].send_flag = 1;
		}
	}
	else
	{
		int cnt = 10;
		while (p->data_change[i].send_flag && (cnt--))
		{
			SMTGW_LOG(LOG_LEVEL_DEBUG, "[%s](%d)center %d send_flag:%d", __func__, __LINE__, i + 1, p->data_change[i].send_flag);
			usleep(10000);
		}
		p->data_change[i].datalen = len;
		strncpy(p->data_change[i].data, data, len);
		p->data_change[i].data[len] = '\0';
		SMTGW_LOG(LOG_LEVEL_DEBUG, "center idx:%d", i);

		p->data_change[i].chn = p->chn;
		p->data_change[i].send_flag = 1;

		if (c->proto == TRNS_PROTO_FF_MQTT_NEW)
		{
			char connstat[48] = "";
			sprintf(connstat, "connstat%d", c->idx + 1);

			if (0 == atoi(nvram_safe_get(connstat)))
			{
				FF_MQTT_Send_Data_v25(c, p->data_change[i].data, mp->mutchange);
				memset(p->data_change[i].data, 0, p->data_change[i].datalen);
				p->data_change[i].send_flag = 0;
				p->data_change[i].datalen = 0;
			}
		}

		strcpy(p->data_change[i].pubtopic,pubtopic);
	}
	pthread_mutex_unlock(&p->data_change[i].mutex);
}
#endif
int pack_change_data_v25(ct_t *c, plc_t *p, plc_data_node_t *elm, int len, unsigned char *out)
{

	int i = 0;
	int idx = 0;
	int steplen = 2;
	int ret = 0;

	int type = elm->datatype;
	int iv = elm->iv;
	int cnt = elm->cnt;
	char *data_addr = elm->portid;
	char *devid = elm->devaddr_str;
	char *in = elm->databuf;
	char buf[1024] = "";
#ifdef HAVE_FF3620220217P3WK
	char bind_topic[128] = "";
	strcpy(bind_topic,elm->bind_topic);
#endif
	int chn = p->chn;
	numcmp_t *np = elm->numcmp;

	char connstat[48] = "";
	sprintf( connstat, "connstat%d", c->idx + 1 );
	/*DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"connstat%d:%s", c->idx+1, nvram_safe_get(connstat)); */
	if ( elm->rdwr == 2 )
		return 0;
#if defined(HAVE_ALI_IOT_MDBS_NEW) || defined(HAVE_FF6253300011388E)
	char connect_type[128] = "";
	sprintf( connect_type, "connect_type%d", c->idx + 1 );
#endif
	int trnspro = c->proto;
	if ( (trnspro != TRNS_PROTO_FF_MQTT_NEW) && (trnspro != TRNS_PROTO_MQTT_FF) )
	{
		if ( 0 == atoi( nvram_safe_get( connstat ) ) )
		{
			return(0);
		}
	}

	extern unsigned char timebuf[64];
	GetTimeStamp( timebuf, TRNS_PROTO_MQTT_FF );
#ifdef HAVE_MQTT_ONENET
	ct_mqtt_t *o = &ct->pa.mqtt_s;
#endif

	if ( trnspro == TRNS_PROTO_MQTT_FF
	     || trnspro == TRNS_PROTO_BAIDU_IOT
	     || trnspro == TRNS_PROTO_FF_MQTT_NEW
#ifdef HAVE_MQTT_ONENET
	     || trnspro == TRNS_PROTO_ONENET
	     || trnspro == TRNS_PROTO_ONENET_IOT
	     || trnspro == TRNS_PROTO_ONENET_HY
	     || trnspro == TRNS_PROTO_ONENET_STUDIO
#endif
#ifdef HAVE_FF6251100081521B
	     || trnspro == TRNS_PROTO_XASN
#endif
#ifdef HAVE_FF62533000243162
	     || trnspro == TRNS_PROTO_KANEDA
#endif
#ifdef HAVE_FF62551000197E1D
	     || trnspro == TRNS_PROTO_YYXT
#endif
#ifdef HAVE_FF625410001196A0
	     || trnspro == TRNS_PROTO_MIXIOT
#endif
#ifdef HAVE_FF625420001837F4_YK
	     || trnspro == TRNS_PROTO_YK_MQTT
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
	     || trnspro == TRNS_PROTO_ALI_YUN
#endif
#ifdef HAVE_FF6253300011388E
	     || trnspro == TRNS_PROTO_UNILINK
#endif
#ifdef HAVE_FF62535000239393_FG100
	     || trnspro == TRNS_PROTO_YD_MQTT
#endif
#ifdef HAVE_FF3420220524CD19
	     || trnspro == TRNS_PROTO_RUBAN_IOT
#endif
	     || trnspro == TRNS_PROTO_ZHENG_BANG_YUN
#ifdef HAVE_FF62531000190319_MQTT
	     || trnspro == TRNS_PROTO_PANDA_MQTT
#endif
#ifdef HAVE_FF6253100011046B
	     || trnspro == TRNS_PROTO_WPG_MQTT
#endif
#ifdef HAVE_FF625310004168A1_AKS
	     || trnspro == TRNS_PROTO_AKS_MQTT
#endif
#ifdef HAVE_FF62532000562275_JETLINK
	     || trnspro == TRNS_PROTO_JETLINKS
#endif
#ifdef HAVE_FF6253300015819B_MQTT
		 || trnspro == TRNS_PROTO_IOT_MQTT
#endif
#ifdef HAVE_FF6253300015819B_AES
		 || trnspro == TRNS_PROTO_AES_MQTT
#endif
#ifdef HAVE_FF3620220217P3WK
		|| trnspro == TRNS_PROTO_CY
#endif
	     )
	{
		if ( !c->pa.mqtt_s.datachange_report )
			return 0;
	}

	DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->usesn:%d, ---------------c->proto:%d", c->pa.mqtt_s.usesn, trnspro );

	if ( type == DATA_BIT )
	{
		if ( cnt == 1 )
		{
			memset( buf, 0, sizeof(buf) );
			if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
			{
				FF_MQTT_Pack_Json_Node_V25( c, buf, elm, elm->portid, out[0], c->pa.mqtt_s.mutchange, 0 );
			}else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
			{
				Baidu_Iot_Change_thing_event_property_post( 0, buf, c, type, data_addr, out[0], "" );
			}
#ifdef HAVE_MQTT_ONENET
			else if ( trnspro == TRNS_PROTO_ONENET )
			{
				pack_onenet_json_node( buf, "", type, data_addr, out[0], o->onenet_reporttype, "" );
			}else if ( trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
			{
				Pack_Onenet_Iot_Json_Node( buf, type, data_addr, out[0] );
			}
#endif
#ifdef HAVE_FF62533000243162
			else if ( trnspro == TRNS_PROTO_KANEDA )
			{
				pack_kaneda_json_node( buf, type, data_addr, out[0], elm->iv );
			}
#endif
#ifdef HAVE_FF62551000197E1D
			else if ( trnspro == TRNS_PROTO_YYXT )
			{
				pack_yyxt_json_node( buf, type, data_addr, out[0] );
			}
#endif
#ifdef HAVE_FF62536000162198_2
			else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
			{
				if ( p->devtyp != PLC_TRNS )
				{
					unsigned char ADDR[16] = "";
					sprintf( ADDR, "%s.0", elm->startaddr );
					Zhengbangyun_Device_Change_Message_Reply( buf, p, c->idx, type, elm->count, elm->gwSn, out[0], elm->slave_off, elm->devaddr_str, ADDR );
					elm->change = 0;
				}
			}
#endif
#ifdef HAVE_FF625310015053EB
			else if ( trnspro == TRNS_PROTO_CTWING )
			{
				Ctwing_Device_Change_Message_Reply( buf, type, data_addr, out[0] );
			}
#endif
#ifdef HAVE_FF6251100081521B
			else if ( trnspro == TRNS_PROTO_XASN )
			{
				int now_time			= time( 0 ) - 28800;
				unsigned char sysID[128]	= "";
				unsigned char devnam[128]	= "";
				pack_xasn_json_node_head( buf, ret, elm->devname, elm->sysid );
				sprintf( sysID, "\"sysId\":\"%s\"", elm->sysid );
				sprintf( devnam, "\"dev\":\"%s\"", elm->devname );
				pack_xasn_json_node( 0, buf, type, data_addr, out[0], now_time, sysID, devnam, iv, "" );
			}
#endif
#ifdef HAVE_FF625410001196A0
			else if ( trnspro == TRNS_PROTO_MIXIOT )
			{
				change_rootObj = cJSON_CreateObject();
				MIXIOT_Calculation_Data( change_rootObj, type, data_addr, out[0] );
			}
#endif
#ifdef HAVE_MQTT_DAZK
			else if ( trnspro == TRNS_PROTO_DAZK )
			{
				DAZK_Device_Change_Message_Reply( c, type, data_addr, out[0], elm->acq_time );
			}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
			else if ( trnspro == TRNS_PROTO_ROMA )
			{
				char value[255] = "";
				common_get_change_node_value( elm, value, &out[0] );
				Roma_Change_Send_Pack( buf, c, elm, value );
			}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
			else if ( trnspro == TRNS_PROTO_ALI_YUN )
			{
				if ( nvram_match( connect_type, "1" ) )
				{
					Ali_Iot_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, out[0] );
				}else {
					Ali_Iot_Change_thing_event_property_post( buf, c, type, data_addr, out[0] );
				}
			}
#endif
#ifdef HAVE_FF62535000239393_FG100
			else if ( trnspro == TRNS_PROTO_YD_MQTT )
			{
				FF62535000239393_FG100_Change_thing_event_property_post( buf, c, type, data_addr, elm->service_name, out[0] );
			}
#endif
#ifdef HAVE_FF625310004168A1_AKS
			else if ( trnspro == TRNS_PROTO_AKS_MQTT )
			{
				if ( np )
				{
					uint8_t out_val[32]		= "";
					uint8_t data_val[256]		= "";
					uint8_t data_name[DATA_ID_LEN]	= "";
					common_get_node_value( i, elm, data_name, data_val, 0 );
					plc_mgmt_plc_val_compt( elm, data_val, out_val );
					AKS_Change_thing_event_property_post( 1, buf, c, elm->deviceID, DATA_STRING, data_addr, out[0], atoi( elm->devaddr_str ), out_val );
				}else {
					AKS_Change_thing_event_property_post( 0, buf, c, elm->deviceID, type, data_addr, out[0], atoi( elm->devaddr_str ), "" );
				}
			}
#endif
#ifdef HAVE_FF2220220408RFBP
			else if ( trnspro == TRNS_PROTO_TXY )
			{
				if ( np )
				{
					uint8_t out_val[32]		= "";
					uint8_t data_val[256]		= "";
					uint8_t data_name[DATA_ID_LEN]	= "";
					common_get_node_value( i, elm, data_name, data_val, 0 );
					plc_mgmt_plc_val_compt( elm, data_val, out_val );
					Tengxunyun_Change_thing_event_property_post( 1, buf, c, DATA_STRING, data_addr, out[0], atoi( elm->devaddr_str ), out_val );
				}else {
					Tengxunyun_Change_thing_event_property_post( 0, buf, c, type, data_addr, out[0], atoi( elm->devaddr_str ), "" );
				}
			}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
			else if ( trnspro == TRNS_PROTO_JETLINKS )
			{
				if ( np )
				{
					uint8_t out_val[32]		= "";
					uint8_t data_val[256]		= "";
					uint8_t data_name[DATA_ID_LEN]	= "";
					common_get_node_value( i, elm, data_name, data_val, 0 );
					plc_mgmt_plc_val_compt( elm, data_val, out_val );
					FF62532000562275_JETLINK_Change_thing_event_property_post( 1, buf, c, DATA_STRING, data_addr, out[0], atoi( elm->devaddr_str ), out_val );
				}else {
					FF62532000562275_JETLINK_Change_thing_event_property_post( 0, buf, c, type, data_addr, out[0], atoi( elm->devaddr_str ), "" );
				}
			}
#endif
#ifdef HAVE_FF9920221027C2KV
			else if ( trnspro == TRNS_PROTO_FZSW )
			{
				FF9920221027C2KV_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, elm->groupID, data_addr, out[0] );
			}
#endif
#ifdef HAVE_FF62536000139F7C
			else if ( trnspro == TRNS_PROTO_LKPT )
			{
				FF62536000139F7C_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, out[0] );
			}
#endif
#ifdef HAVE_FF6253300011388E
			else if ( trnspro == TRNS_PROTO_UNILINK )
			{
				if ( nvram_match( connect_type, "1" ) )
				{
					Unilink_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, out[0] );
				}else {
					Unilink_Change_thing_event_property_post( buf, c, type, data_addr, out[0] );
				}
			}
#endif
#ifdef HAVE_YFGW
			else if ( trnspro == TRNS_PROTO_YFGW )
			{
				YFGW_Change_thing_event_property_post( 0, buf, c, type, data_addr, out[0], "" );
			}
#endif
#ifdef HAVE_FF625420001837F4_YK
			else if ( trnspro == TRNS_PROTO_YK_MQTT )
			{
				char value[255] = "";
				common_get_change_node_value( elm, value, &out[0] );
				yk_pack_data_node( buf, data_addr, value, elm->devaddr_str );
			}
#endif
#ifdef HAVE_FF3420220524CD19
			else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
			{
				RUBAN_Change_Device_Data_Message_Reply( c, buf, type, data_addr, out[0], elm->databuf );
			}
#endif
#ifdef HAVE_FF62531000190319_MQTT
			else if ( trnspro == TRNS_PROTO_PANDA_MQTT )
			{
				FF62531000190319_Change_thing_event_property_post( 0, buf, c, type, data_addr, out[0], "" );
			}
#endif
#ifdef HAVE_FF6253300015819B_AES
			else if ( trnspro == TRNS_PROTO_AES_MQTT )
			{
				FF6253300015819B_AES_Change_thing_event_property_post( 0, buf, c, elm, type, data_addr, out[0], "" );
			}
#endif
			else {
#ifdef HAVE_LK
				lk_pack_json_node( buf, devid, type, data_addr, out[0], "", iv );
#elif HAVE_FF62544000177E9E
				FF62544000177E9E_pack_json_node( buf, devid, type, data_addr, out[0], "", iv );
#elif HAVE_FF9020230208426O
				FF9020230208426O_Change_thing_event_property_post( elm, buf, c, type, data_addr, elm->eventyp, out[0] );
#elif HAVE_FF3620220217P3WK
				FF3620220217P3WK_Change_thing_event_property_post( elm, 0, buf, c, elm->devaddr_str, type, data_addr, out[0], "" );
#elif HAVE_FF7820211207XN78
				FF7820211207XN78_Change_thing_event_property_post( 0, buf, c, type, data_addr, out[0], "" );
#elif HAVE_FF62561000158A92
				FF62561000158A92_Change_thing_event_property_post( 0, buf, c, type, data_addr, out[0], "" );
#elif HAVE_FF8520230417O8CI
				YSD_Change_thing_event_property_post( 0, buf, c, type, data_addr, out[0], "" );
#elif HAVE_FF6252100019923C_THINGSBOARD
				THINGSBOARD_Change_thing_event_property_post( 0, buf, c, type, data_addr, out[0], "" );
#elif HAVE_FF62544000359005
				FF62544000359005_Change_thing_event_property_post( 0, buf, c, elm->eqpId, type, data_addr, out[0], "" );
#else

				pack_ff_json_node_v25( buf, devid, type, data_addr, out[0], "", iv );
#endif
			}
#ifdef HAVE_FF3620220217P3WK
			FF3620220217P3WK_data_change_pack_single(c, p, buf,bind_topic,data_addr,devid);
#else
			data_change_pack_single(c, p, buf);
#endif
		} else {
			while ( i < cnt )
			{
				unsigned char ch0, ch1;
				ch0	= get_bit( in, i );
				ch1	= get_bit( out, i );
				if ( ch0 != ch1 )
				{
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "bit %d diff", i );
					char dataname[DATA_ID_LEN + 8] = "";
					if ( cnt != 1 )
					{
						sprintf( dataname, "%s%d", data_addr, i + 1 );
					}else {
						sprintf( dataname, "%s", data_addr );
					}

					memset( buf, 0, sizeof(buf) );
					if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
					{
						FF_MQTT_Pack_Json_Node_V25( c, buf, elm, dataname, ch1, c->pa.mqtt_s.mutchange, i );
					}else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
					{
						Baidu_Iot_Change_thing_event_property_post( 0, buf, c, type, data_addr, ch1, "" );
					}
#ifdef HAVE_MQTT_ONENET
					else if ( trnspro == TRNS_PROTO_ONENET )
					{
						pack_onenet_json_node( buf, "", type, dataname, ch1, o->onenet_reporttype, "" );
					}else if ( trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
					{
						Pack_Onenet_Iot_Json_Node( buf, type, dataname, ch1 );
					}
#endif
#ifdef HAVE_FF62533000243162
					else if ( trnspro == TRNS_PROTO_KANEDA )
					{
						pack_kaneda_json_node( buf, type, dataname, ch1, iv );
					}
#endif
#ifdef HAVE_FF62551000197E1D
					else if ( trnspro == TRNS_PROTO_YYXT )
					{
						pack_yyxt_json_node( buf, type, dataname, ch1 );
					}
#endif
#ifdef HAVE_FF62536000162198_2
					else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
					{
						if ( p->devtyp != PLC_TRNS )
						{
							unsigned char ADDR[16] = "";
							sprintf( ADDR, "%s.%d", elm->startaddr, i );
							Zhengbangyun_Device_Change_Message_Reply( buf, p, c->idx, type, elm->count, elm->gwSn, ch1, elm->slave_off, elm->devaddr_str, ADDR );
							elm->change = 0;
						}
					}
#endif
#ifdef HAVE_FF625310015053EB
					else if ( trnspro == TRNS_PROTO_CTWING )
					{
						Ctwing_Device_Change_Message_Reply( buf, type, dataname, ch1 );
					}
#endif
#ifdef HAVE_MQTT_DAZK
					else if ( trnspro == TRNS_PROTO_DAZK )
					{
						DAZK_Device_Change_Message_Reply( c, type, dataname, ch1, elm->acq_time );
					}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
					else if ( trnspro == TRNS_PROTO_ALI_YUN )
					{
						if ( nvram_match( connect_type, "1" ) )
						{
							Ali_Iot_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, ch1 );
						}else {
							Ali_Iot_Change_thing_event_property_post( buf, c, type, dataname, ch1 );
						}
					}
#endif
#ifdef HAVE_FF62535000239393_FG100
					else if ( trnspro == TRNS_PROTO_YD_MQTT )
					{
						FF62535000239393_FG100_Change_thing_event_property_post( buf, c, type, data_addr, elm->service_name, ch1 );
					}
#endif
#ifdef HAVE_FF625310004168A1_AKS
					else if ( trnspro == TRNS_PROTO_AKS_MQTT )
					{
						if ( np )
						{
							uint8_t out_val[32]		= "";
							uint8_t data_val[256]		= "";
							uint8_t data_name[DATA_ID_LEN]	= "";
							common_get_node_value( i, elm, data_name, data_val, 0 );
							plc_mgmt_plc_val_compt( elm, data_val, out_val );
							AKS_Change_thing_event_property_post( 1, buf, c, elm->deviceID, DATA_STRING, data_addr, ch1, atoi( elm->devaddr_str ), out_val );
						}else {
							AKS_Change_thing_event_property_post( 0, buf, c, elm->deviceID, type, data_addr, ch1, atoi( elm->devaddr_str ), "" );
						}
					}
#endif
#ifdef HAVE_FF2220220408RFBP
					else if ( trnspro == TRNS_PROTO_TXY )
					{
						if ( np )
						{
							uint8_t out_val[32]		= "";
							uint8_t data_val[256]		= "";
							uint8_t data_name[DATA_ID_LEN]	= "";
							common_get_node_value( i, elm, data_name, data_val, 0 );
							plc_mgmt_plc_val_compt( elm, data_val, out_val );
							Tengxunyun_Change_thing_event_property_post( 1, buf, c, DATA_STRING, data_addr, ch1, atoi( elm->devaddr_str ), out_val );
						}else {
							Tengxunyun_Change_thing_event_property_post( 0, buf, c, type, data_addr, ch1, atoi( elm->devaddr_str ), "" );
						}
					}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
					else if ( trnspro == TRNS_PROTO_JETLINKS )
					{
						if ( np )
						{
							uint8_t out_val[32]		= "";
							uint8_t data_val[256]		= "";
							uint8_t data_name[DATA_ID_LEN]	= "";
							common_get_node_value( i, elm, data_name, data_val, 0 );
							plc_mgmt_plc_val_compt( elm, data_val, out_val );
							FF62532000562275_JETLINK_Change_thing_event_property_post( 1, buf, c, DATA_STRING, data_addr, ch1, atoi( elm->devaddr_str ), out_val );
						}else {
							FF62532000562275_JETLINK_Change_thing_event_property_post( 0, buf, c, type, data_addr, ch1, atoi( elm->devaddr_str ), "" );
						}
					}
#endif
#ifdef HAVE_FF9920221027C2KV
					else if ( trnspro == TRNS_PROTO_FZSW )
					{
						FF9920221027C2KV_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, elm->groupID, data_addr, ch1 );
					}
#endif
#ifdef HAVE_FF62536000139F7C
					else if ( trnspro == TRNS_PROTO_LKPT )
					{
						FF62536000139F7C_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, ch1 );
					}
#endif
#ifdef HAVE_FF6253300011388E
					else if ( trnspro == TRNS_PROTO_UNILINK )
					{
						if ( nvram_match( connect_type, "1" ) )
						{
							Unilink_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, ch1 );
						}else {
							Unilink_Change_thing_event_property_post( buf, c, type, data_addr, ch1 );
						}
					}
#endif
#ifdef HAVE_YFGW
					else if ( trnspro == TRNS_PROTO_YFGW )
					{
						YFGW_Change_thing_event_property_post( 0, buf, c, type, data_addr, ch1, "" );
					}
#endif
#ifdef HAVE_FF6251100081521B
					else if ( trnspro == TRNS_PROTO_XASN )
					{
						int now_time			= time( 0 ) - 28800;
						unsigned char sysID[128]	= "";
						unsigned char devnam[128]	= "";
						pack_xasn_json_node_head( buf, ret, elm->devname, elm->sysid );
						sprintf( sysID, "\"sysId\":\"%s\"", elm->sysid );
						sprintf( devnam, "\"dev\":\"%s\"", elm->devname );
						pack_xasn_json_node( 0, buf, type, dataname, ch1, now_time, sysID, devnam, iv, "" );
					}
#endif
#ifdef HAVE_FF625410001196A0
					else if ( trnspro == TRNS_PROTO_MIXIOT )
					{
						change_rootObj = cJSON_CreateObject();
						MIXIOT_Calculation_Data( change_rootObj, type, dataname, ch1 );
					}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
					else if ( trnspro == TRNS_PROTO_ROMA )
					{
						char value[255] = "";
						common_get_change_node_value( elm, value, &out[0] );
						Roma_Change_Send_Pack( buf, c, elm, value );
					}
#endif
#ifdef HAVE_FF3420220524CD19
					else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
					{
						RUBAN_Change_Device_Data_Message_Reply( c, buf, type, dataname, ch1, elm->databuf );
					}
#endif
#ifdef HAVE_FF625420001837F4_YK
					else if ( trnspro == TRNS_PROTO_YK_MQTT )
					{
						char value[255] = "";
						common_get_change_node_value( elm, value, &ch1 );
						yk_pack_data_node( buf, dataname, value, elm->devaddr_str );
					}
#endif
#ifdef HAVE_FF62531000190319_MQTT
					else if ( trnspro == TRNS_PROTO_PANDA_MQTT )
					{
						FF62531000190319_Change_thing_event_property_post( 0, buf, c, type, data_addr, ch1, "" );
					}
#endif
#ifdef HAVE_FF8520230417O8CI
					else if ( trnspro == TRNS_PROTO_YSD_MQTT )
					{
						YSD_Change_thing_event_property_post( 0, buf, c, type, data_addr, ch1, "" );
					}
#endif
#ifdef HAVE_FF6253300015819B_AES
					else if ( trnspro == TRNS_PROTO_AES_MQTT )
					{
						FF6253300015819B_AES_Change_thing_event_property_post( 0, buf, c, elm, type, data_addr, ch1, "" );
					}
#endif
					else {
#ifdef HAVE_LK
						lk_pack_json_node( buf, devid, type, dataname, ch1, "", iv );
#elif HAVE_FF62544000177E9E
						FF62544000177E9E_pack_json_node( buf, devid, type, dataname, ch1, "", iv );
#elif HAVE_FF9020230208426O
						FF9020230208426O_Change_thing_event_property_post( elm, buf, c, type, dataname, elm->eventyp, ch1 );
#elif HAVE_FF3620220217P3WK
						FF3620220217P3WK_Change_thing_event_property_post( elm, 0, buf, c, elm->devaddr_str, type, data_addr, ch1, "" );
#elif HAVE_FF7820211207XN78
						FF7820211207XN78_Change_thing_event_property_post( 0, buf, c, type, data_addr, ch1, "" );
#elif HAVE_FF62561000158A92
						FF62561000158A92_Change_thing_event_property_post( 0, buf, c, type, data_addr, ch1, "" );
#elif HAVE_FF6252100019923C_THINGSBOARD
						THINGSBOARD_Change_thing_event_property_post( 0, buf, c, type, data_addr, ch1, "" );
#elif HAVE_FF62544000359005
						FF62544000359005_Change_thing_event_property_post( 0, buf, c, elm->eqpId, type, data_addr, ch1, "" );
#else

						pack_ff_json_node_v25( buf, devid, type, dataname, ch1, "", iv );
#endif
					}
#ifdef HAVE_FF3620220217P3WK
			FF3620220217P3WK_data_change_pack_single(c, p, buf,bind_topic,data_addr,devid);
#else
					data_change_pack_single(c, p, buf);
#endif
				}
				i++;
			}
		}
	}
	else if ( type == DATA_STRING )
	{
		return(0);
	}
	else  
	{
		steplen = LibGetLenByAddressType( type );
		while ( i < len )
		{
			idx++;
			int f				= 0;
			unsigned char tmpbuf[512]	= "";
			int l				= 0;
			if ( memcmp( in + i, out + i, steplen ) )
			{
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "diff:" );
				f = 1;
				SMTGW_LOG_DUMP_BUFFER( LOG_LEVEL_DEBUG, steplen, out + i );
#ifdef HAVE_FF62536000162198_2
				elm->change = 1;
#endif
				char dataname[DATA_ID_LEN + 8] = "";
				if ( len > steplen )
				{
					sprintf( dataname, "%s%d", data_addr, idx );
				}
				else 
				{
					sprintf( dataname, "%s", data_addr );
				}
				char dataid[DATA_ID_LEN + 8]	= "";
				char plcval[32]			= "";
				char outval[32]			= "";
				int ret				= 0;
				if ( np )
				{
					if ( elm->cnt == 1 )
					{
						sprintf( dataid, "%s", np->dataid );
					}else {
						sprintf( dataid, "%s%d", np->dataid, idx );
					}
				}
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "steplen = %d", steplen );
				if ( steplen == 1 )
				{
					unsigned char dataval = 0;
					dataval = out[0];
					memset( buf, 0, sizeof(buf) );
					if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
					{
						FF_MQTT_Pack_Json_Node_V25( c, buf, elm, dataname, dataval, 1 );
						DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "steplen = %d", steplen );
						data_change_pack_single( c, p, buf );
					}
					else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
					{
						Baidu_Iot_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
					}
#ifdef HAVE_MQTT_ONENET
					else if ( trnspro == TRNS_PROTO_ONENET )
					{
						pack_onenet_json_node( buf, "", type, dataname, dataval, o->onenet_reporttype, "" );
					}
					else if ( trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
					{
						Pack_Onenet_Iot_Json_Node( buf, type, dataname, dataval );
					}
#endif
#ifdef HAVE_FF62533000243162
					else if ( trnspro == TRNS_PROTO_KANEDA )
					{
						pack_kaneda_json_node( buf, type, dataname, dataval, iv );
					}
#endif
#ifdef HAVE_FF62551000197E1D
					else if ( trnspro == TRNS_PROTO_YYXT )
					{
						pack_yyxt_json_node( buf, type, dataname, dataval );
					}
#endif
#ifdef HAVE_FF62536000162198_2
					else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
					{
						if ( elm->change )
							if ( p->devtyp != PLC_TRNS )
							{
								unsigned char ADDR[16]	= "";
								int bitidx		= atoi( elm->startaddr ) + i;
								sprintf( ADDR, "%d", bitidx );
								Zhengbangyun_Device_Change_Message_Reply( buf, p, c->idx, type, elm->count, elm->gwSn, dataval, elm->slave_off, elm->devaddr_str, ADDR );
								elm->change = 0;
							}
					}
				}
#endif
#ifdef HAVE_FF625310015053EB
				else if ( trnspro == TRNS_PROTO_CTWING )
				{
					Ctwing_Device_Change_Message_Reply( buf, type, dataname, dataval );
				}
#endif
#ifdef HAVE_MQTT_DAZK
				else if ( trnspro == TRNS_PROTO_DAZK )
				{
					DAZK_Device_Change_Message_Reply( c, type, dataname, dataval, elm->acq_time );
				}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
				else if ( trnspro == TRNS_PROTO_ALI_YUN )
				{
					if ( nvram_match( connect_type, "1" ) )
					{
						Ali_Iot_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
					}else {
						Ali_Iot_Change_thing_event_property_post( buf, c, type, dataname, dataval );
					}
				}
#endif
#ifdef HAVE_FF62535000239393_FG100
				else if ( trnspro == TRNS_PROTO_YD_MQTT )
				{
					FF62535000239393_FG100_Change_thing_event_property_post( buf, c, type, data_addr, elm->service_name, dataval );
				}
#endif
#ifdef HAVE_FF625310004168A1_AKS
				else if ( trnspro == TRNS_PROTO_AKS_MQTT )
				{
					if ( np )
					{
						uint8_t out_val[32]		= "";
						uint8_t data_val[256]		= "";
						uint8_t data_name[DATA_ID_LEN]	= "";
						common_get_node_value( i, elm, data_name, data_val, 0 );
						plc_mgmt_plc_val_compt( elm, data_val, out_val );
						AKS_Change_thing_event_property_post( 1, buf, c, elm->deviceID, DATA_STRING, data_addr, dataval, atoi( elm->devaddr_str ), out_val );
					}else {
						AKS_Change_thing_event_property_post( 0, buf, c, elm->deviceID, type, data_addr, dataval, atoi( elm->devaddr_str ), "" );
					}
				}
#endif
#ifdef HAVE_FF2220220408RFBP
				else if ( trnspro == TRNS_PROTO_TXY )
				{
					if ( np )
					{
						uint8_t out_val[32]		= "";
						uint8_t data_val[256]		= "";
						uint8_t data_name[DATA_ID_LEN]	= "";
						common_get_node_value( i, elm, data_name, data_val, 0 );
						plc_mgmt_plc_val_compt( elm, data_val, out_val );
						Tengxunyun_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataid, dataval, atoi( elm->devaddr_str ), out_val );
					}else {
						Tengxunyun_Change_thing_event_property_post( 0, buf, c, type, dataid, dataval, atoi( elm->devaddr_str ), "" );
					}
				}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
				else if ( trnspro == TRNS_PROTO_JETLINKS )
				{
					if ( np )
					{
						uint8_t out_val[32]		= "";
						uint8_t data_val[256]		= "";
						uint8_t data_name[DATA_ID_LEN]	= "";
						common_get_node_value( i, elm, data_name, data_val, 0 );
						plc_mgmt_plc_val_compt( elm, data_val, out_val );
						FF62532000562275_JETLINK_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataid, dataval, atoi( elm->devaddr_str ), out_val );
					}else {
						FF62532000562275_JETLINK_Change_thing_event_property_post( 0, buf, c, type, dataid, dataval, atoi( elm->devaddr_str ), "" );
					}
				}
#endif
#ifdef HAVE_FF9920221027C2KV
				else if ( trnspro == TRNS_PROTO_FZSW )
				{
					FF9920221027C2KV_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, elm->groupID, data_addr, dataval );
				}
#endif
#ifdef HAVE_FF62536000139F7C
				else if ( trnspro == TRNS_PROTO_LKPT )
				{
					FF62536000139F7C_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
				}
#endif
#ifdef HAVE_FF625410001196A0
				else if ( trnspro == TRNS_PROTO_MIXIOT )
				{
					change_rootObj = cJSON_CreateObject();
					MIXIOT_Calculation_Data( change_rootObj, type, dataname, dataval );
				}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
				else if ( trnspro == TRNS_PROTO_ROMA )
				{
					char value[255] = "";
					common_get_change_node_value( elm, value, &out[0] );
					Roma_Change_Send_Pack( buf, c, elm, value );
				}
#endif
#ifdef HAVE_FF6253300011388E
				else if ( trnspro == TRNS_PROTO_UNILINK )
				{
					if ( nvram_match( connect_type, "1" ) )
					{
						Unilink_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
					}else {
						Unilink_Change_thing_event_property_post( buf, c, type, data_addr, dataval );
					}
				}
#endif
#ifdef HAVE_YFGW
				else if ( trnspro == TRNS_PROTO_YFGW )
				{
					YFGW_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
				}
#endif
#ifdef HAVE_FF6251100081521B
				else if ( trnspro == TRNS_PROTO_XASN )
				{
					int now_time			= time( 0 ) - 28800;
					unsigned char sysID[128]	= "";
					unsigned char devnam[128]	= "";
					pack_xasn_json_node_head( buf, ret, elm->devname, elm->sysid );
					sprintf( sysID, "\"sysId\":\"%s\"", elm->sysid );
					sprintf( devnam, "\"dev\":\"%s\"", elm->devname );
					numcmp_t *numcmp = NULL;
					numcmp = elm->numcmp;
					if ( numcmp )
					{
						char out_val[32]		= "";
						char data_val[256]		= "";
						char data_name[DATA_ID_LEN]	= "";
						common_get_node_value( idx, elm, data_name, data_val, 0 );
						plc_mgmt_plc_val_compt( elm, data_val, out_val );
						pack_xasn_json_node( 1, buf, type, data_name, dataval, now_time, sysID, devnam, iv, out_val );
					}else {
						pack_xasn_json_node( 0, buf, type, dataname, dataval, now_time, sysID, devnam, iv, "" );
					}
				}
#endif
#ifdef HAVE_FF625410001196A0
				else if ( trnspro == TRNS_PROTO_MIXIOT )
				{
					change_rootObj = cJSON_CreateObject();
					MIXIOT_Calculation_Data( change_rootObj, type, dataname, dataval );
				}
#endif
#ifdef HAVE_FF625420001837F4_YK
				else if ( trnspro == TRNS_PROTO_YK_MQTT )
				{
					char value[255] = "";
					common_get_change_node_value( elm, value, &out[0] );
					yk_pack_data_node( buf, dataname, value, elm->devaddr_str );
				}
#endif
#ifdef HAVE_FF3420220524CD19
				else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
				{
					RUBAN_Change_Device_Data_Message_Reply( c, buf, type, dataname, dataval, elm->databuf );
				}
#endif
#ifdef HAVE_FF62531000190319_MQTT
				if ( trnspro == TRNS_PROTO_PANDA_MQTT )
				{
					FF62531000190319_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
				}
#endif
#ifdef HAVE_FF8520230417O8CI
				else if ( trnspro == TRNS_PROTO_YSD_MQTT )
				{
					YSD_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );

				}
#endif
#ifdef HAVE_FF6253300015819B_AES
				else if ( trnspro == TRNS_PROTO_AES_MQTT )
				{
					FF6253300015819B_AES_Change_thing_event_property_post( 0, buf, c, elm, type, data_addr, dataval, "" );
				}
#endif
				else
				{
					DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,  "~~~~~~~~~~~~~~~~\n");
#ifdef HAVE_LK
						lk_pack_json_node( buf, devid, type, dataname, dataval, "", iv );
#elif HAVE_FF62544000177E9E
						FF62544000177E9E_pack_json_node( buf, devid, type, dataname, dataval, "", iv );
#elif HAVE_FF9020230208426O
						FF9020230208426O_Change_thing_event_property_post( elm, buf, c, type, dataname, elm->eventyp, dataval );
#elif HAVE_FF3620220217P3WK
						FF3620220217P3WK_Change_thing_event_property_post( elm, 0, buf, c, elm->devaddr_str, type, data_addr, dataval, "" );
#elif HAVE_FF7820211207XN78
						FF7820211207XN78_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
#elif HAVE_FF62561000158A92
						FF62561000158A92_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
#elif HAVE_FF6252100019923C_THINGSBOARD
						THINGSBOARD_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
#elif HAVE_FF62544000359005
						FF62544000359005_Change_thing_event_property_post( 0, buf, c, elm->eqpId, type, data_addr, dataval, "" );
#else
						pack_ff_json_node_v25( buf, devid, type, dataname, dataval, "", iv );
#endif
#ifdef HAVE_FF3620220217P3WK
			FF3620220217P3WK_data_change_pack_single(c, p, buf,bind_topic,data_addr,devid);
#else
					data_change_pack_single(c, p, buf);
#endif
					}
				}
				else if ( steplen == 2 )
				{
					unsigned short dataval = 0;
					memcpy( &dataval, out + i, steplen );
					dataval = htons( dataval );

					memset( buf, 0, sizeof(buf) );

					if ( np )
					{
						if ( np->plcrpt )
						{
							DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---" );
							if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
							{
								DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---" );
								ret += FF_MQTT_Pack_Json_Node_V25( c, buf + ret, elm, dataname, dataval, c->pa.mqtt_s.mutchange, idx - 1 );
							}else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
							{
								Baidu_Iot_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
							}
#ifdef HAVE_MQTT_ONENET
							else if ( trnspro == TRNS_PROTO_ONENET )
							{
								pack_onenet_json_node( buf, "", type, dataname, dataval, o->onenet_reporttype, "" );
							}else if ( trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
							{
								Pack_Onenet_Iot_Json_Node( buf, type, dataname, dataval );
							}
#endif
#ifdef HAVE_FF62533000243162
							else if ( trnspro == TRNS_PROTO_KANEDA )
							{
								pack_kaneda_json_node( buf, type, dataname, dataval, iv );
							}
#endif
#ifdef HAVE_FF62551000197E1D
							else if ( trnspro == TRNS_PROTO_YYXT )
							{
								pack_yyxt_json_node( buf, type, dataname, dataval );
							}
#endif
#ifdef HAVE_FF62536000162198_2
							else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
							{
								if ( elm->change )
									if ( p->devtyp != PLC_TRNS )
									{
										unsigned char ADDR[16]	= "";
										int bitidx		= atoi( elm->startaddr ) + i;
										sprintf( ADDR, "%d", bitidx );
										Zhengbangyun_Device_Change_Message_Reply( buf, p, c->idx, type, elm->count, elm->gwSn, dataval, elm->slave_off, elm->devaddr_str, ADDR );
										elm->change = 0;
									}
							}
						}
#endif
#ifdef HAVE_FF625310015053EB
							else if ( trnspro == TRNS_PROTO_CTWING )
							{
								Ctwing_Device_Change_Message_Reply( buf, type, dataname, dataval );
							}
#endif
#ifdef HAVE_MQTT_DAZK
							else if ( trnspro == TRNS_PROTO_DAZK )
							{
								DAZK_Device_Change_Message_Reply( c, type, dataname, dataval, elm->acq_time );
							}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
							else if ( trnspro == TRNS_PROTO_ALI_YUN )
							{
								if ( nvram_match( connect_type, "1" ) )
								{
									Ali_Iot_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
								}else {
									Ali_Iot_Change_thing_event_property_post( buf, c, type, dataname, dataval );
								}
							}
#endif
#ifdef HAVE_FF62535000239393_FG100
							else if ( trnspro == TRNS_PROTO_YD_MQTT )
							{
								FF62535000239393_FG100_Change_thing_event_property_post( buf, c, type, data_addr, elm->service_name, dataval );
							}
#endif
#ifdef HAVE_FF625310004168A1_AKS
							else if ( trnspro == TRNS_PROTO_AKS_MQTT )
							{
								if ( np )
								{
									uint8_t out_val[32]		= "";
									uint8_t data_val[256]		= "";
									uint8_t data_name[DATA_ID_LEN]	= "";
									common_get_node_value( i, elm, data_name, data_val, 0 );
									plc_mgmt_plc_val_compt( elm, data_val, out_val );
									AKS_Change_thing_event_property_post( 1, buf, c, elm->deviceID, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
								}else {
									AKS_Change_thing_event_property_post( 0, buf, c, elm->deviceID, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
								}
							}
#endif
#ifdef HAVE_FF2220220408RFBP
							else if ( trnspro == TRNS_PROTO_TXY )
							{
								if ( np )
								{
									uint8_t out_val[32]		= "";
									uint8_t data_val[256]		= "";
									uint8_t data_name[DATA_ID_LEN]	= "";
									common_get_node_value( i, elm, data_name, data_val, 0 );
									plc_mgmt_plc_val_compt( elm, data_val, out_val );
									Tengxunyun_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
								}else {
									Tengxunyun_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
								}
							}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
							else if ( trnspro == TRNS_PROTO_JETLINKS )
							{
								if ( np )
								{
									uint8_t out_val[32]		= "";
									uint8_t data_val[256]		= "";
									uint8_t data_name[DATA_ID_LEN]	= "";
									common_get_node_value( i, elm, data_name, data_val, 0 );
									plc_mgmt_plc_val_compt( elm, data_val, out_val );
									FF62532000562275_JETLINK_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
								}else {
									FF62532000562275_JETLINK_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
								}
							}
#endif
#ifdef HAVE_FF9920221027C2KV
							else if ( trnspro == TRNS_PROTO_FZSW )
							{
								FF9920221027C2KV_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, elm->groupID, data_addr, dataval );
							}
#endif
#ifdef HAVE_FF62536000139F7C
							else if ( trnspro == TRNS_PROTO_LKPT )
							{
								FF62536000139F7C_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
							}
#endif
#ifdef HAVE_FF6253300011388E
							else if ( trnspro == TRNS_PROTO_UNILINK )
							{
								if ( nvram_match( connect_type, "1" ) )
								{
									Unilink_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
								}else {
									Unilink_Change_thing_event_property_post( buf, c, type, data_addr, dataval );
								}
							}
#endif
#ifdef HAVE_YFGW
							else if ( trnspro == TRNS_PROTO_YFGW )
							{
								if ( np )
								{
									uint8_t out_val[32]		= "";
									uint8_t data_val[256]		= "";
									uint8_t data_name[DATA_ID_LEN]	= "";
									common_get_node_value( i, elm, data_name, data_val, 0 );
									plc_mgmt_plc_val_compt( elm, data_val, out_val );
									YFGW_Change_thing_event_property_post( 1, buf, c, type, dataname, dataval, out_val );
								}else {
									YFGW_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
								}
							}
#endif
#ifdef HAVE_FF6251100081521B
							else if ( trnspro == TRNS_PROTO_XASN )
							{
								int now_time			= time( 0 ) - 28800;
								unsigned char sysID[128]	= "";
								unsigned char devnam[128]	= "";
								pack_xasn_json_node_head( buf, ret, elm->devname, elm->sysid );
								sprintf( sysID, "\"sysId\":\"%s\"", elm->sysid );
								sprintf( devnam, "\"dev\":\"%s\"", elm->devname );
								numcmp_t *numcmp = NULL;
								numcmp = elm->numcmp;
								if ( numcmp )
								{
									char out_val[32]		= "";
									char data_val[256]		= "";
									char data_name[DATA_ID_LEN]	= "";
									common_get_node_value( idx, elm, data_name, data_val, 0 );
									plc_mgmt_plc_val_compt( elm, data_val, out_val );
									pack_xasn_json_node( 1, buf, type, data_name, dataval, now_time, sysID, devnam, iv, out_val );
								}else {
									pack_xasn_json_node( 0, buf, type, dataname, dataval, now_time, sysID, devnam, iv, "" );
								}
							}
#endif
#ifdef HAVE_FF625410001196A0
							else if ( trnspro == TRNS_PROTO_MIXIOT )
							{
								change_rootObj = cJSON_CreateObject();
								MIXIOT_Calculation_Data( change_rootObj, type, dataname, dataval );
							}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
							else if ( trnspro == TRNS_PROTO_ROMA )
							{
								char value[255] = "";
								common_get_change_node_value( elm, value, &out[0] );
								Roma_Change_Send_Pack( buf, c, elm, value );
							}
#endif
#ifdef HAVE_FF625420001837F4_YK
							else if ( trnspro == TRNS_PROTO_YK_MQTT )
							{
								char value[255] = "";
								common_get_change_node_value( elm, value, out + i );
								yk_pack_data_node( buf, dataname, value, elm->devaddr_str );
							}
#endif
#ifdef HAVE_FF3420220524CD19
							else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
							{
								RUBAN_Change_Device_Data_Message_Reply( c, buf, type, dataname, dataval, elm->databuf );
							}
#endif
#ifdef HAVE_FF62531000190319_MQTT
							else if ( trnspro == TRNS_PROTO_PANDA_MQTT )
							{
								FF62531000190319_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
							}
#endif
#ifdef HAVE_FF8520230417O8CI
							else if ( trnspro == TRNS_PROTO_YSD_MQTT )
							{
								YSD_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
							}
#endif
#ifdef HAVE_FF6253300015819B_AES
							else if ( trnspro == TRNS_PROTO_AES_MQTT )
							{
								FF6253300015819B_AES_Change_thing_event_property_post( 0, buf, c, elm, type, dataname, dataval, "" );
							}
#endif
							else{
#ifdef HAVE_FF7820211207XN78
								FF7820211207XN78_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
#elif HAVE_FF62561000158A92
								FF62561000158A92_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
#elif HAVE_FF6252100019923C_THINGSBOARD
								THINGSBOARD_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
#elif HAVE_FF62544000359005
								FF62544000359005_Change_thing_event_property_post( 0, buf, c, elm->eqpId, type, dataname, dataval, "" );
#elif HAVE_FF3620220217P3WK
								FF3620220217P3WK_Change_thing_event_property_post( elm, 0, buf, c, elm->devaddr_str, type, dataname, dataval, "" );
#else
								ret += pack_ff_json_node_v25( buf + ret, elm->devaddr_str, elm->datatype, dataname, dataval, "", elm->iv );
#endif
							}
						}
						if ( (elm->datatype == DATA_INT16) && (dataval & 0x8000) )
						{
							dataval = ~dataval + 1;
							sprintf( plcval, "-%d", dataval );
						}else {
							sprintf( plcval, "%d", dataval );
						}
						plc_mgmt_plc_val_compt( elm, plcval, outval );

						if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
						{
							ret += FF_MQTT_Pack_Json_Ncp_Node_V25( c, buf + ret, dataid, outval );
						}else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
						{
							Baidu_Iot_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
						}
#ifdef HAVE_MQTT_ONENET
						else if ( trnspro == TRNS_PROTO_ONENET )
						{
							pack_onenet_json_node( buf, "", type, dataname, dataval, o->onenet_reporttype, "" );
						}else if ( trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
						{
							Pack_Onenet_Iot_Json_Node( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_FF62533000243162
						else if ( trnspro == TRNS_PROTO_KANEDA )
						{
							pack_kaneda_json_node( buf, type, dataname, dataval, iv );
						}
#endif
#ifdef HAVE_FF62551000197E1D
						else if ( trnspro == TRNS_PROTO_YYXT )
						{
							pack_yyxt_json_node( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_FF62536000162198_2
						else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
						{
							if ( elm->change )
								if ( p->devtyp != PLC_TRNS )
								{
									unsigned char ADDR[16]	= "";
									int bitidx		= atoi( elm->startaddr ) + i / 2;
									sprintf( ADDR, "%d", bitidx );
									Zhengbangyun_Device_Change_Message_Reply( buf, p, c->idx, type, elm->count, elm->gwSn, dataval, elm->slave_off, elm->devaddr_str, ADDR );
									elm->change = 0;
								}
						}
					}
#endif
#ifdef HAVE_FF625310015053EB
						else if ( trnspro == TRNS_PROTO_CTWING )
						{
							Ctwing_Device_Change_Message_Reply( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_MQTT_DAZK
						else if ( trnspro == TRNS_PROTO_DAZK )
						{
							DAZK_Device_Change_Message_Reply( c, type, dataname, dataval, elm->acq_time );
						}
#endif
#ifdef HAVE_FF6251100081521B
						else if ( trnspro == TRNS_PROTO_XASN )
						{
							int now_time			= time( 0 ) - 28800;
							unsigned char sysID[128]	= "";
							unsigned char devnam[128]	= "";
							pack_xasn_json_node_head( buf, ret, elm->devname, elm->sysid );
							sprintf( sysID, "\"sysId\":\"%s\"", elm->sysid );
							sprintf( devnam, "\"dev\":\"%s\"", elm->devname );
							numcmp_t *numcmp = NULL;
							numcmp = elm->numcmp;
							if ( numcmp )
							{
								pack_xasn_json_node( 1, buf, type, dataname, dataval, now_time, sysID, devnam, iv, outval );
							}else {
								pack_xasn_json_node( 0, buf, type, dataname, dataval, now_time, sysID, devnam, iv, "" );
							}
						}
#endif
#ifdef HAVE_YFGW
						else if ( trnspro == TRNS_PROTO_YFGW )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								YFGW_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, out_val );
							}else {
								YFGW_Change_thing_event_property_post( 0, buf, c, type, dataid, dataval, "" );
							}
						}
#endif
#ifdef HAVE_FF625410001196A0
						else if ( trnspro == TRNS_PROTO_MIXIOT )
						{
							change_rootObj = cJSON_CreateObject();
							MIXIOT_Calculation_Data( change_rootObj, type, dataname, dataval );
						}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
						else if ( trnspro == TRNS_PROTO_ROMA )
						{
							char value[255] = "";
							common_get_change_node_value( elm, value, &out[0] );
							Roma_Change_Send_Pack( buf, c, elm, value );
						}
#endif
#ifdef HAVE_FF625420001837F4_YK
						else if ( trnspro == TRNS_PROTO_YK_MQTT )
						{
							char value[255] = "";
							common_get_change_node_value( elm, value, out + i );
							yk_pack_data_node( buf, dataname, value, elm->devaddr_str );
						}
#endif
#ifdef HAVE_FF62531000190319_MQTT
						if ( trnspro == TRNS_PROTO_PANDA_MQTT )
						{
							FF62531000190319_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
						}
#endif
#ifdef HAVE_FF8520230417O8CI
						else if ( trnspro == TRNS_PROTO_YSD_MQTT )
						{
							YSD_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
						}
#endif
#ifdef HAVE_FF6253300015819B_AES
						else if ( trnspro == TRNS_PROTO_AES_MQTT )
						{
							FF6253300015819B_AES_Change_thing_event_property_post( 1, buf, c, elm, type, dataid, dataval, outval );
						}
#endif
						else{
#ifdef HAVE_FF7820211207XN78
							FF7820211207XN78_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
#elif HAVE_FF62561000158A92
							FF62561000158A92_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
#elif HAVE_FF6252100019923C_THINGSBOARD
							THINGSBOARD_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
#elif HAVE_FF62544000359005
							FF62544000359005_Change_thing_event_property_post( 1, buf, c, elm->eqpId, type, dataid, dataval, outval );
#endif
							ret += pack_ff_json_node_v25( buf + ret, elm->devaddr_str, DATA_STRING, dataid, 0, outval, elm->iv );
				// #endif
						}
#ifdef HAVE_FF3620220217P3WK
			FF3620220217P3WK_data_change_pack_single(c, p, buf,bind_topic,data_addr,devid);
#else
			data_change_pack_single(c, p, buf);
#endif
					}else  {
						if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
						{
							FF_MQTT_Pack_Json_Node_V25( c, buf, elm, dataname, dataval, c->pa.mqtt_s.mutchange, idx - 1 );
						}else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
						{
							Baidu_Iot_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
						}
#ifdef HAVE_MQTT_ONENET
						else if ( trnspro == TRNS_PROTO_ONENET )
						{
							pack_onenet_json_node( buf, "", type, dataname, dataval, o->onenet_reporttype, "" );
						}else if ( trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
						{
							Pack_Onenet_Iot_Json_Node( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_FF62533000243162
						else if ( trnspro == TRNS_PROTO_KANEDA )
						{
							pack_kaneda_json_node( buf, type, dataname, dataval, iv );
						}
#endif
#ifdef HAVE_FF62551000197E1D
						else if ( trnspro == TRNS_PROTO_YYXT )
						{
							pack_yyxt_json_node( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_FF62536000162198_2
						else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
						{
							if ( elm->change )
								if ( p->devtyp != PLC_TRNS )
								{
									unsigned char ADDR[16]	= "";
									int bitidx		= atoi( elm->startaddr ) + i / 2;
									sprintf( ADDR, "%d", bitidx );
									Zhengbangyun_Device_Change_Message_Reply( buf, p, c->idx, type, elm->count, elm->gwSn, dataval, elm->slave_off, elm->devaddr_str, ADDR );
									elm->change = 0;
								}
						}
					}
#endif
#ifdef HAVE_FF625310015053EB
						else if ( trnspro == TRNS_PROTO_CTWING )
						{
							Ctwing_Device_Change_Message_Reply( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_MQTT_DAZK
						else if ( trnspro == TRNS_PROTO_DAZK )
						{
							DAZK_Device_Change_Message_Reply( c, type, dataname, dataval, elm->acq_time );
						}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
						else if ( trnspro == TRNS_PROTO_ALI_YUN )
						{
							if ( nvram_match( connect_type, "1" ) )
							{
								Ali_Iot_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
							}else {
								Ali_Iot_Change_thing_event_property_post( buf, c, type, dataname, dataval );
							}
						}
#endif
#ifdef HAVE_FF62535000239393_FG100
						else if ( trnspro == TRNS_PROTO_YD_MQTT )
						{
							FF62535000239393_FG100_Change_thing_event_property_post( buf, c, type, data_addr, elm->service_name, dataval );
						}
#endif
#ifdef HAVE_FF625310004168A1_AKS
						else if ( trnspro == TRNS_PROTO_AKS_MQTT )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								AKS_Change_thing_event_property_post( 1, buf, c, elm->deviceID, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
							}else {
								AKS_Change_thing_event_property_post( 0, buf, c, elm->deviceID, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
							}
						}
#endif

#ifdef HAVE_FF2220220408RFBP
						else if ( trnspro == TRNS_PROTO_TXY )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								Tengxunyun_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
							}else {
								Tengxunyun_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
							}
						}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
						else if ( trnspro == TRNS_PROTO_JETLINKS )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								FF62532000562275_JETLINK_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
							}else {
								FF62532000562275_JETLINK_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
							}
						}
#endif
#ifdef HAVE_FF9920221027C2KV
						else if ( trnspro == TRNS_PROTO_FZSW )
						{
							FF9920221027C2KV_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, elm->groupID, data_addr, dataval );
						}
#endif
#ifdef HAVE_FF62536000139F7C
						else if ( trnspro == TRNS_PROTO_LKPT )
						{
							FF62536000139F7C_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
						}
#endif
#ifdef HAVE_FF6253300011388E
						else if ( trnspro == TRNS_PROTO_UNILINK )
						{
							if ( nvram_match( connect_type, "1" ) )
							{
								Unilink_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
							}else {
								Unilink_Change_thing_event_property_post( buf, c, type, data_addr, dataval );
							}
						}
#endif
#ifdef HAVE_YFGW
						else if ( trnspro == TRNS_PROTO_YFGW )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								YFGW_Change_thing_event_property_post( 1, buf, c, type, data_addr, dataval, out_val );
							}else {
								YFGW_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
							}
						}
#endif
#ifdef HAVE_FF6251100081521B
						else if ( trnspro == TRNS_PROTO_XASN )
						{
							int now_time			= time( 0 ) - 28800;
							unsigned char sysID[128]	= "";
							unsigned char devnam[128]	= "";
							pack_xasn_json_node_head( buf, ret, elm->devname, elm->sysid );
							sprintf( sysID, "\"sysId\":\"%s\"", elm->sysid );
							sprintf( devnam, "\"dev\":\"%s\"", elm->devname );
							numcmp_t *numcmp = NULL;
							numcmp = elm->numcmp;
							if ( numcmp )
							{
								pack_xasn_json_node( 1, buf, type, dataname, dataval, now_time, sysID, devnam, iv, outval );
							}else {
								pack_xasn_json_node( 0, buf, type, dataname, dataval, now_time, sysID, devnam, iv, "" );
							}
						}
#endif
#ifdef HAVE_FF625410001196A0
						else if ( trnspro == TRNS_PROTO_MIXIOT )
						{
							change_rootObj = cJSON_CreateObject();
							MIXIOT_Calculation_Data( change_rootObj, type, dataname, dataval );
						}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
						else if ( trnspro == TRNS_PROTO_ROMA )
						{
							char value[255] = "";
							common_get_change_node_value( elm, value, &out[0] );
							Roma_Change_Send_Pack( buf, c, elm, value );
						}
#endif
#ifdef HAVE_FF625420001837F4_YK
						else if ( trnspro == TRNS_PROTO_YK_MQTT )
						{
							char value[255] = "";
							common_get_change_node_value( elm, value, out + i );
							yk_pack_data_node( buf, dataname, value, elm->devaddr_str );
						}
#endif
#ifdef HAVE_FF3420220524CD19
						else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
						{
							RUBAN_Change_Device_Data_Message_Reply( c, buf, type, dataname, dataval, elm->databuf );
						}
#endif
#ifdef HAVE_FF62531000190319_MQTT
						if ( trnspro == TRNS_PROTO_PANDA_MQTT )
						{
							FF62531000190319_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
						}
#endif
#ifdef HAVE_FF8520230417O8CI
						else if ( trnspro == TRNS_PROTO_YSD_MQTT )
						{
							YSD_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
						}
#endif
#ifdef HAVE_FF6253300015819B_AES
						else if ( trnspro == TRNS_PROTO_AES_MQTT )
						{
							FF6253300015819B_AES_Change_thing_event_property_post( 0, buf, c, elm, type, data_addr, dataval, "" );
						}
#endif
						else{
#ifdef HAVE_LK
							lk_pack_json_node( buf, devid, type, dataname, dataval, "", iv );
#elif HAVE_FF62544000177E9E
							FF62544000177E9E_pack_json_node( buf, devid, type, dataname, dataval, "", iv );
#elif HAVE_FF9020230208426O
							FF9020230208426O_Change_thing_event_property_post( elm, buf, c, type, dataname, elm->eventyp, dataval );
#elif HAVE_FF3620220217P3WK
							FF3620220217P3WK_Change_thing_event_property_post( elm, 0, buf, c, elm->devaddr_str, type, data_addr, dataval, "" );
#elif HAVE_FF7820211207XN78
							FF7820211207XN78_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
#elif HAVE_FF62561000158A92
							FF62561000158A92_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
#elif HAVE_FF6252100019923C_THINGSBOARD
							THINGSBOARD_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
#elif HAVE_FF62544000359005
							FF62544000359005_Change_thing_event_property_post( 0, buf, c, elm->eqpId, type, data_addr, dataval, "" );
#else
							pack_ff_json_node_v25( buf, devid, type, dataname, dataval, "", iv );
#endif
						}
#ifdef HAVE_FF3620220217P3WK
			FF3620220217P3WK_data_change_pack_single(c, p, buf,bind_topic,data_addr,devid);
#else
		data_change_pack_single(c, p, buf);
#endif
					}
				}else if ( steplen == 8 )
				{
					char plcval[64] = "";
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---" );
					common_get_node_value_2( idx - 1, elm, out, plcval );

					if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
					{
						plc_data_node_t tmpelm;
						memcpy( &tmpelm, elm, sizeof(plc_data_node_t) );
						DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---" );
						strcpy( tmpelm.databuf, plcval );
						tmpelm.datatype = elm->datatype;
						tmpelm.iv	= elm->iv;
						ret		+= FF_MQTT_Pack_Json_Node_V25( c, buf, &tmpelm, dataname, 0, c->pa.mqtt_s.mutchange, idx - 1 );
					}else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
					{
						Baidu_Iot_Change_thing_event_property_post( 0, buf, c, DATA_STRING, dataname, 0, plcval );
					}else {
						pack_ff_json_node_v25( buf, devid, DATA_STRING, dataname, 0, plcval, iv );
					}
#ifdef HAVE_FF3620220217P3WK
			FF3620220217P3WK_data_change_pack_single(c, p, buf,bind_topic,data_addr,devid);
#else
	data_change_pack_single(c, p, buf);
#endif
				}else  {
					unsigned int dataval = 0;
					memcpy( &dataval, out + i, steplen );
					dataval = htonl( dataval );
					memset( buf, 0, sizeof(buf) );
					if ( np )
					{
						if ( np->plcrpt )
						{
							if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
							{
								ret += FF_MQTT_Pack_Json_Node_V25( c, buf, elm, dataname, dataval, c->pa.mqtt_s.mutchange, idx - 1 );
							}else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
							{
								Baidu_Iot_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
							}
#ifdef HAVE_MQTT_ONENET
							else if ( trnspro == TRNS_PROTO_ONENET )
							{
								pack_onenet_json_node( buf, "", type, dataname, dataval, o->onenet_reporttype, "" );
							}else if ( trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
							{
								Pack_Onenet_Iot_Json_Node( buf, type, dataname, dataval );
							}
#endif
#ifdef HAVE_FF62533000243162
							else if ( trnspro == TRNS_PROTO_KANEDA )
							{
								DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "type = %d\n", type );
								ret += pack_kaneda_json_node( buf, type, dataname, dataval, iv );
							}
#endif
#ifdef HAVE_FF62551000197E1D
							else if ( trnspro == TRNS_PROTO_YYXT )
							{
								pack_yyxt_json_node( buf, type, dataname, dataval );
							}
#endif
#ifdef HAVE_FF62536000162198_2
							else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
							{
								if ( elm->change )
									if ( p->devtyp != PLC_TRNS )
									{
										unsigned char ADDR[16]	= "";
										int bitidx		= atoi( elm->startaddr ) + i / 2;
										sprintf( ADDR, "%d", bitidx );
										Zhengbangyun_Device_Change_Message_Reply( buf, p, c->idx, type, elm->count, elm->gwSn, dataval, elm->slave_off, elm->devaddr_str, ADDR );
										elm->change = 0;
									}
							}
						}
#endif
#ifdef HAVE_FF625310015053EB
							else if ( trnspro == TRNS_PROTO_CTWING )
							{
								Ctwing_Device_Change_Message_Reply( buf, type, dataname, dataval );
							}
#endif
#ifdef HAVE_MQTT_DAZK
							else if ( trnspro == TRNS_PROTO_DAZK )
							{
								DAZK_Device_Change_Message_Reply( c, type, dataname, dataval, elm->acq_time );
							}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
							else if ( trnspro == TRNS_PROTO_ALI_YUN )
							{
								if ( nvram_match( connect_type, "1" ) )
								{
									Ali_Iot_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
								}else {
									Ali_Iot_Change_thing_event_property_post( buf, c, type, dataname, dataval );
								}
							}
#endif
#ifdef HAVE_FF62535000239393_FG100
							else if ( trnspro == TRNS_PROTO_YD_MQTT )
							{
								FF62535000239393_FG100_Change_thing_event_property_post( buf, c, type, data_addr, elm->service_name, dataval );
							}
#endif
#ifdef HAVE_FF625310004168A1_AKS
							else if ( trnspro == TRNS_PROTO_AKS_MQTT )
							{
								if ( np )
								{
									uint8_t out_val[32]		= "";
									uint8_t data_val[256]		= "";
									uint8_t data_name[DATA_ID_LEN]	= "";
									common_get_node_value( i, elm, data_name, data_val, 0 );
									plc_mgmt_plc_val_compt( elm, data_val, out_val );
									AKS_Change_thing_event_property_post( 1, buf, c, elm->deviceID, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
								}else {
									AKS_Change_thing_event_property_post( 0, buf, c, elm->deviceID, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
								}
							}
#endif

#ifdef HAVE_FF2220220408RFBP
							else if ( trnspro == TRNS_PROTO_TXY )
							{
								if ( np )
								{
									uint8_t out_val[32]		= "";
									uint8_t data_val[256]		= "";
									uint8_t data_name[DATA_ID_LEN]	= "";
									common_get_node_value( i, elm, data_name, data_val, 0 );
									plc_mgmt_plc_val_compt( elm, data_val, out_val );
									Tengxunyun_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
								}else {
									Tengxunyun_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
								}
							}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
							else if ( trnspro == TRNS_PROTO_JETLINKS )
							{
								if ( np )
								{
									uint8_t out_val[32]		= "";
									uint8_t data_val[256]		= "";
									uint8_t data_name[DATA_ID_LEN]	= "";
									common_get_node_value( i, elm, data_name, data_val, 0 );
									plc_mgmt_plc_val_compt( elm, data_val, out_val );
									FF62532000562275_JETLINK_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
								}else {
									FF62532000562275_JETLINK_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
								}
							}
#endif
#ifdef HAVE_FF9920221027C2KV
							else if ( trnspro == TRNS_PROTO_FZSW )
							{
								FF9920221027C2KV_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, elm->groupID, data_addr, dataval );
							}
#endif
#ifdef HAVE_FF62536000139F7C
							else if ( trnspro == TRNS_PROTO_LKPT )
							{
								FF62536000139F7C_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
							}
#endif
#ifdef HAVE_FF6253300011388E
							else if ( trnspro == TRNS_PROTO_UNILINK )
							{
								if ( nvram_match( connect_type, "1" ) )
								{
									Unilink_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
								}else {
									Unilink_Change_thing_event_property_post( buf, c, type, data_addr, dataval );
								}
							}
#endif
#ifdef HAVE_YFGW
							else if ( trnspro == TRNS_PROTO_YFGW )
							{
								YFGW_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
							}
#endif
#ifdef HAVE_FF6251100081521B
							else if ( trnspro == TRNS_PROTO_XASN )
							{
								int now_time			= time( 0 ) - 28800;
								unsigned char sysID[128]	= "";
								unsigned char devnam[128]	= "";
								pack_xasn_json_node_head( buf, ret, elm->devname, elm->sysid );
								sprintf( sysID, "\"sysId\":\"%s\"", elm->sysid );
								sprintf( devnam, "\"dev\":\"%s\"", elm->devname );
								numcmp_t *numcmp = NULL;
								numcmp = elm->numcmp;
								if ( numcmp )
								{
									pack_xasn_json_node( 1, buf, type, dataname, dataval, now_time, sysID, devnam, iv, outval );
								}else {
									pack_xasn_json_node( 0, buf, type, dataname, dataval, now_time, sysID, devnam, iv, "" );
								}
							}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
							else if ( trnspro == TRNS_PROTO_ROMA )
							{
								char value[255] = "";
								common_get_change_node_value( elm, value, &out[0] );
								Roma_Change_Send_Pack( buf, c, elm, value );
							}
#endif
#ifdef HAVE_FF625410001196A0
							else if ( trnspro == TRNS_PROTO_MIXIOT )
							{
								change_rootObj = cJSON_CreateObject();
								MIXIOT_Calculation_Data( change_rootObj, type, dataname, dataval );
							}
#endif
#ifdef HAVE_FF3420220524CD19
							else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
							{
								RUBAN_Change_Device_Data_Message_Reply( c, buf, type, dataname, dataval, elm->databuf );
							}
#endif
#ifdef HAVE_FF62531000190319_MQTT
							if ( trnspro == TRNS_PROTO_PANDA_MQTT )
							{
								FF62531000190319_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
							}
#endif
#ifdef HAVE_FF8520230417O8CI
							else if ( trnspro == TRNS_PROTO_YSD_MQTT )
							{
								YSD_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
							}
#endif
#ifdef HAVE_FF6253300015819B_AES
							else if ( trnspro == TRNS_PROTO_AES_MQTT )
							{
								FF6253300015819B_AES_Change_thing_event_property_post( 0, buf, c, elm, type, dataname, dataval, "" );
							}
#endif
							else{
#ifdef HAVE_FF7820211207XN78
								FF7820211207XN78_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
#elif HAVE_FF62561000158A92
								FF62561000158A92_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
#elif HAVE_FF6252100019923C_THINGSBOARD
								THINGSBOARD_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, "" );
#elif HAVE_FF62544000359005
								FF62544000359005_Change_thing_event_property_post( 0, buf, c, elm->eqpId, type, dataname, dataval, "" );
#elif HAVE_FF3620220217P3WK
								FF3620220217P3WK_Change_thing_event_property_post( elm, 0, buf, c, elm->devaddr_str, type, dataname, dataval, "" );
#else
								ret += pack_ff_json_node_v25( buf + ret, elm->devaddr_str, elm->datatype, dataname, dataval, "", elm->iv );
#endif
							}
						}
						if ( (elm->datatype == DATA_INT32) && (dataval & 0x80000000) )
						{
							dataval = ~dataval + 1;
							sprintf( plcval, "-%d", dataval );
						}else if ( elm->datatype == DATA_FLOAT )
						{
							float *tmpf = &dataval;
							sprintf( plcval, "%f", *tmpf );
						}else  {
							sprintf( plcval, "%d", dataval );
						}
						plc_mgmt_plc_val_compt( elm, plcval, outval );
						if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
						{
							ret += FF_MQTT_Pack_Json_Ncp_Node_V25( c, buf + ret, dataid, outval );
						}else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
						{
							Baidu_Iot_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
						}
#ifdef HAVE_MQTT_ONENET
						else if ( trnspro == TRNS_PROTO_ONENET )
						{
							pack_onenet_json_node( buf, "", type, dataname, dataval, o->onenet_reporttype, "" );
						}else if ( trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
						{
							Pack_Onenet_Iot_Json_Node( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_FF62533000243162
						else if ( trnspro == TRNS_PROTO_KANEDA )
						{
							pack_kaneda_json_node( buf, type, dataname, dataval, iv );
						}
#endif
#ifdef HAVE_FF62551000197E1D
						else if ( trnspro == TRNS_PROTO_YYXT )
						{
							pack_yyxt_json_node( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_FF62536000162198_2
						else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
						{
							if ( elm->change )
								if ( p->devtyp != PLC_TRNS )
								{
									unsigned char ADDR[16]	= "";
									int bitidx		= atoi( elm->startaddr ) + i / 2;
									sprintf( ADDR, "%d", bitidx );
									Zhengbangyun_Device_Change_Message_Reply( buf, p, c->idx, type, elm->count, elm->gwSn, dataval, elm->slave_off, elm->devaddr_str, ADDR );
									elm->change = 0;
								}
						}
					}
#endif
#ifdef HAVE_FF625310015053EB
						else if ( trnspro == TRNS_PROTO_CTWING )
						{
							Ctwing_Device_Change_Message_Reply( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_MQTT_DAZK
						else if ( trnspro == TRNS_PROTO_DAZK )
						{
							DAZK_Device_Change_Message_Reply( c, type, dataname, dataval, elm->acq_time );
						}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
						else if ( trnspro == TRNS_PROTO_ALI_YUN )
						{
							if ( nvram_match( connect_type, "1" ) )
							{
								Ali_Iot_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
							}else {
								Ali_Iot_Change_thing_event_property_post( buf, c, type, dataname, dataval );
							}
						}
#endif
#ifdef HAVE_FF62535000239393_FG100
						else if ( trnspro == TRNS_PROTO_YD_MQTT )
						{
							FF62535000239393_FG100_Change_thing_event_property_post( buf, c, type, data_addr, elm->service_name, dataval );
						}
#endif
#ifdef HAVE_FF625310004168A1_AKS
						else if ( trnspro == TRNS_PROTO_AKS_MQTT )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								AKS_Change_thing_event_property_post( 1, buf, c, elm->deviceID, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
							}else {
								AKS_Change_thing_event_property_post( 0, buf, c, elm->deviceID, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
							}
						}
#endif

#ifdef HAVE_FF2220220408RFBP
						else if ( trnspro == TRNS_PROTO_TXY )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								Tengxunyun_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
							}else {
								Tengxunyun_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
							}
						}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
						else if ( trnspro == TRNS_PROTO_JETLINKS )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								FF62532000562275_JETLINK_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
							}else {
								FF62532000562275_JETLINK_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
							}
						}
#endif
#ifdef HAVE_FF9920221027C2KV
						else if ( trnspro == TRNS_PROTO_FZSW )
						{
							FF9920221027C2KV_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, elm->groupID, data_addr, dataval );
						}
#endif
#ifdef HAVE_FF62536000139F7C
						else if ( trnspro == TRNS_PROTO_LKPT )
						{
							FF62536000139F7C_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
						}
#endif
#ifdef HAVE_FF6253300011388E
						else if ( trnspro == TRNS_PROTO_UNILINK )
						{
							if ( nvram_match( connect_type, "1" ) )
							{
								Unilink_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
							}else {
								Unilink_Change_thing_event_property_post( buf, c, type, data_addr, dataval );
							}
						}
#endif
#ifdef HAVE_YFGW
						else if ( trnspro == TRNS_PROTO_YFGW )
						{
							YFGW_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
						}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
						else if ( trnspro == TRNS_PROTO_ROMA )
						{
							char value[255] = "";
							common_get_change_node_value( elm, value, &out[0] );
							Roma_Change_Send_Pack( buf, c, elm, value );
						}
#endif
#ifdef HAVE_FF6251100081521B
						else if ( trnspro == TRNS_PROTO_XASN )
						{
							int now_time			= time( 0 ) - 28800;
							unsigned char sysID[128]	= "";
							unsigned char devnam[128]	= "";
							pack_xasn_json_node_head( buf, ret, elm->devname, elm->sysid );
							sprintf( sysID, "\"sysId\":\"%s\"", elm->sysid );
							sprintf( devnam, "\"dev\":\"%s\"", elm->devname );
							numcmp_t *numcmp = NULL;
							numcmp = elm->numcmp;
							if ( numcmp )
							{
								pack_xasn_json_node( 1, buf, type, dataname, dataval, now_time, sysID, devnam, iv, outval );
							}else {
								pack_xasn_json_node( 0, buf, type, dataname, dataval, now_time, sysID, devnam, iv, "" );
							}
						}
#endif
#ifdef HAVE_FF625410001196A0
						else if ( trnspro == TRNS_PROTO_MIXIOT )
						{
							change_rootObj = cJSON_CreateObject();
							MIXIOT_Calculation_Data( change_rootObj, type, dataname, dataval );
						}
#endif
#ifdef HAVE_FF625420001837F4_YK
						else if ( trnspro == TRNS_PROTO_YK_MQTT )
						{
							char value[255] = "";
							common_get_change_node_value( elm, value, out + i );
							yk_pack_data_node( buf, dataname, value, elm->devaddr_str );
						}
#endif
#ifdef HAVE_FF3420220524CD19
						else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
						{
							RUBAN_Change_Device_Data_Message_Reply( c, buf, type, dataname, dataval, elm->databuf );
						}
#endif
#ifdef HAVE_FF62531000190319_MQTT
						if ( trnspro == TRNS_PROTO_PANDA_MQTT )
						{
							FF62531000190319_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
						}
#endif
#ifdef HAVE_FF8520230417O8CI
						else if ( trnspro == TRNS_PROTO_YSD_MQTT )
						{
							YSD_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
						}
#endif
#ifdef HAVE_FF6253300015819B_AES
						else if ( trnspro == TRNS_PROTO_AES_MQTT )
						{
							FF6253300015819B_AES_Change_thing_event_property_post( 1, buf, c, elm, type, dataid, dataval, outval );
						}
#endif
						else
						{
#ifdef HAVE_FF7820211207XN78
							FF7820211207XN78_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
#elif HAVE_FF62561000158A92
							FF62561000158A92_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
#elif HAVE_FF6252100019923C_THINGSBOARD
							THINGSBOARD_Change_thing_event_property_post( 1, buf, c, type, dataid, dataval, outval );
#elif HAVE_FF62544000359005
							FF62544000359005_Change_thing_event_property_post( 1, buf, c, elm->eqpId, type, dataid, dataval, outval );
#elif HAVE_FF3620220217P3WK
							FF3620220217P3WK_Change_thing_event_property_post( elm, 1, buf, c, elm->devaddr_str, type, dataid, dataval, outval );
#else
							ret += pack_ff_json_node_v25( buf + ret, elm->devaddr_str, DATA_STRING, dataid, 0, outval, elm->iv );
#endif
						}
#ifdef HAVE_FF3620220217P3WK
			FF3620220217P3WK_data_change_pack_single(c, p, buf,bind_topic,data_addr,devid);
#else
data_change_pack_single(c, p, buf);
#endif
					}
					else  
					{
						if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
						{
							ret += FF_MQTT_Pack_Json_Node_V25( c, buf, elm, dataname, dataval, c->pa.mqtt_s.mutchange, idx - 1 );
						}else if ( trnspro == TRNS_PROTO_BAIDU_IOT )
						{
							Baidu_Iot_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
						}
#ifdef HAVE_MQTT_ONENET
						else if ( trnspro == TRNS_PROTO_ONENET )
						{
							pack_onenet_json_node( buf, "", type, dataname, dataval, o->onenet_reporttype, "" );
						}else if ( trnspro == TRNS_PROTO_ONENET_IOT || trnspro == TRNS_PROTO_ONENET_STUDIO )
						{
							Pack_Onenet_Iot_Json_Node( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_FF62533000243162
						else if ( trnspro == TRNS_PROTO_KANEDA )
						{
							ret += pack_kaneda_json_node( buf, type, dataname, dataval, iv );
						}
#endif
#ifdef HAVE_FF62551000197E1D
						else if ( trnspro == TRNS_PROTO_YYXT )
						{
							pack_yyxt_json_node( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_FF62536000162198_2
						else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
						{
							if ( elm->change )
							{
								if ( p->devtyp != PLC_TRNS )
								{
									unsigned char ADDR[16]	= "";
									int bitidx		= atoi( elm->startaddr ) + i / 2;
									sprintf( ADDR, "%d", bitidx );
									Zhengbangyun_Device_Change_Message_Reply( buf, p, c->idx, type, elm->count, elm->gwSn, dataval, elm->slave_off, elm->devaddr_str, ADDR );
									elm->change = 0;
								}
							}
						}
#endif
#ifdef HAVE_FF625310015053EB
						else if ( trnspro == TRNS_PROTO_CTWING )
						{
							Ctwing_Device_Change_Message_Reply( buf, type, dataname, dataval );
						}
#endif
#ifdef HAVE_MQTT_DAZK
						else if ( trnspro == TRNS_PROTO_DAZK )
						{
							DAZK_Device_Change_Message_Reply( c, type, dataname, dataval, elm->acq_time );
						}
#endif
#ifdef HAVE_ALI_IOT_MDBS_NEW
						else if ( trnspro == TRNS_PROTO_ALI_YUN )
						{
							if ( nvram_match( connect_type, "1" ) )
							{
								Ali_Iot_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
							}else {
								Ali_Iot_Change_thing_event_property_post( buf, c, type, dataname, dataval );
							}
						}
#endif
#ifdef HAVE_FF62535000239393_FG100
						else if ( trnspro == TRNS_PROTO_YD_MQTT )
						{
							FF62535000239393_FG100_Change_thing_event_property_post( buf, c, type, data_addr, elm->service_name, dataval );
						}
#endif
#ifdef HAVE_FF625310004168A1_AKS
						else if ( trnspro == TRNS_PROTO_AKS_MQTT )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								AKS_Change_thing_event_property_post( 1, buf, c, elm->deviceID, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
							}
							else 
							{
								AKS_Change_thing_event_property_post( 0, buf, c, elm->deviceID, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
							}
						}
#endif

#ifdef HAVE_FF2220220408RFBP
						else if ( trnspro == TRNS_PROTO_TXY )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								Tengxunyun_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
							}
							else 
							{
								Tengxunyun_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
							}
						}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
						else if ( trnspro == TRNS_PROTO_JETLINKS )
						{
							if ( np )
							{
								uint8_t out_val[32]		= "";
								uint8_t data_val[256]		= "";
								uint8_t data_name[DATA_ID_LEN]	= "";
								common_get_node_value( i, elm, data_name, data_val, 0 );
								plc_mgmt_plc_val_compt( elm, data_val, out_val );
								FF62532000562275_JETLINK_Change_thing_event_property_post( 1, buf, c, DATA_STRING, dataname, dataval, atoi( elm->devaddr_str ), out_val );
							}
							else 
							{
								FF62532000562275_JETLINK_Change_thing_event_property_post( 0, buf, c, type, dataname, dataval, atoi( elm->devaddr_str ), "" );
							}
						}
#endif
#ifdef HAVE_FF9920221027C2KV
						else if ( trnspro == TRNS_PROTO_FZSW )
						{
							FF9920221027C2KV_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, elm->groupID, data_addr, dataval );
						}
#endif
#ifdef HAVE_FF62536000139F7C
						else if ( trnspro == TRNS_PROTO_LKPT )
						{
							FF62536000139F7C_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
						}
#endif
#ifdef HAVE_FF6253300011388E
						else if ( trnspro == TRNS_PROTO_UNILINK )
						{
							if ( nvram_match( connect_type, "1" ) )
							{
								Unilink_Change_thing_event_property_pack_post( buf, elm->deviceName, c, type, data_addr, dataval );
							}
							else 
							{
								Unilink_Change_thing_event_property_post( buf, c, type, data_addr, dataval );
							}
						}
#endif
#ifdef HAVE_YFGW
						else if ( trnspro == TRNS_PROTO_YFGW )
						{
							YFGW_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
						}
#endif
#ifdef HAVE_FF6251100081521B
						else if ( trnspro == TRNS_PROTO_XASN )
						{
							int now_time			= time( 0 ) - 28800;
							unsigned char sysID[128]	= "";
							unsigned char devnam[128]	= "";
							pack_xasn_json_node_head( buf, ret, elm->devname, elm->sysid );
							sprintf( sysID, "\"sysId\":\"%s\"", elm->sysid );
							sprintf( devnam, "\"dev\":\"%s\"", elm->devname );
							numcmp_t *numcmp = NULL;
							numcmp = elm->numcmp;
							if ( numcmp )
							{
								pack_xasn_json_node( 1, buf, type, dataname, dataval, now_time, sysID, devnam, iv, outval );
							}else {
								pack_xasn_json_node( 0, buf, type, dataname, dataval, now_time, sysID, devnam, iv, "" );
							}
						}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
						else if ( trnspro == TRNS_PROTO_ROMA )
						{
							char value[255] = "";
							common_get_change_node_value( elm, value, &out[0] );
							Roma_Change_Send_Pack( buf, c, elm, value );
						}
#endif
#ifdef HAVE_FF625410001196A0
						else if ( trnspro == TRNS_PROTO_MIXIOT )
						{
							change_rootObj = cJSON_CreateObject();
							MIXIOT_Calculation_Data( change_rootObj, type, dataname, dataval );
						}
#endif
#ifdef HAVE_FF625420001837F4_YK
						else if ( trnspro == TRNS_PROTO_YK_MQTT )
						{
							char value[255] = "";
							common_get_change_node_value( elm, value, out + i );
							yk_pack_data_node( buf, dataname, value, elm->devaddr_str );
						}
#endif
#ifdef HAVE_FF3420220524CD19
						else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
						{
							RUBAN_Change_Device_Data_Message_Reply( c, buf, type, dataname, dataval, elm->databuf );
						}
#endif
#ifdef HAVE_FF62531000190319_MQTT
						if ( trnspro == TRNS_PROTO_PANDA_MQTT )
						{
							FF62531000190319_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
						}
#endif
#ifdef HAVE_FF8520230417O8CI
						else if ( trnspro == TRNS_PROTO_YSD_MQTT )
						{
							YSD_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
						}
#endif
#ifdef HAVE_FF6253300015819B_AES
						else if ( trnspro == TRNS_PROTO_AES_MQTT )
						{
							FF6253300015819B_AES_Change_thing_event_property_post( 0, buf, c, elm, type, data_addr, dataval, "" );
						}
#endif
						else
						{
#ifdef HAVE_LK
							lk_pack_json_node( buf, devid, type, dataname, dataval, "", iv );
#elif HAVE_FF9020230208426O
							FF9020230208426O_Change_thing_event_property_post( elm, buf, c, type, dataname, elm->eventyp, dataval );
#elif HAVE_FF3620220217P3WK
							FF3620220217P3WK_Change_thing_event_property_post( elm, 0, buf, c, elm->devaddr_str, type, data_addr, dataval, "" );
#elif HAVE_FF7820211207XN78
							FF7820211207XN78_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
#elif HAVE_FF62561000158A92
							FF62561000158A92_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
#elif HAVE_FF6252100019923C_THINGSBOARD
							THINGSBOARD_Change_thing_event_property_post( 0, buf, c, type, data_addr, dataval, "" );
#elif HAVE_FF62544000359005
							FF62544000359005_Change_thing_event_property_post( 0, buf, c, elm->eqpId, type, data_addr, dataval, "" );
#else
							pack_ff_json_node_v25( buf, devid, type, dataname, dataval, "", iv );
#endif
						}
#ifdef HAVE_FF3620220217P3WK
			FF3620220217P3WK_data_change_pack_single(c, p, buf,bind_topic,data_addr,devid);
#else
	data_change_pack_single(c, p, buf);
#endif
					}
				}
			}
			i += steplen;
		}
	}

	return(ret);
}


void mqtt_get_report_attribute( numcmp_t *np, int *rpt_org_data, int *rpt_oper_data )
{
	if ( np )
	{
		if ( np->plcrpt )
		{
			*rpt_org_data = 1;
		}
		*rpt_oper_data = 1;
	}else  {
		*rpt_org_data = 1;
	}
}


int pack_change_data_v25_2( ct_t *c, plc_t *p, plc_data_node_t *elm, int len, unsigned char *out )
{
	int i = 0;
	int idx = 0;

	int ret = 0;

	int type = elm->datatype;
	int iv = elm->iv;
	int cnt = elm->cnt;
	char *data_addr = elm->portid;
	char *devid = elm->devaddr_str;
	char *in = elm->databuf;

	char buf[1024 * 10] = "";
	int bufidx = 0;
	int chn = p->chn;
	numcmp_t *np = elm->numcmp;

	if ( elm->rdwr == 2 )
		return(0);

	int trnspro = c->proto;

	unsigned char timebuf[64];
	GetTimeStamp( timebuf, 0x91 );

	if ( !c->pa.mqtt_s.datachange_report )
		return(0);

	DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "p->usesn:%d, ---------------c->proto:%d", c->pa.mqtt_s.usesn, trnspro );
#ifdef HAVE_FF91202111305171
	if ( trnspro == TRNS_PROTO_MQTT_FF )
	{
		return(0);
	}
#endif
	int steplen = LibGetLenByAddressType( elm->datatype );

	for ( i = 0; i < cnt; i++ )
	{
		char dataname[DATA_ID_LEN] = "";
		if ( cnt == 1 )
			sprintf( dataname, "%s", elm->portid );
		else
			sprintf( dataname, "%s%d", elm->portid, i + 1 );
		if ( elm->datatype == DATA_BIT )
		{
			unsigned char ch0, ch1;
			ch0 = get_bit( in, i );
			ch1 = get_bit( out, i );
			if ( ch0 != ch1 )
			{
				DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "bit %d diff", i );
				char dataval[10] = "";
				sprintf( dataval, "%d", ch1 );
#ifdef HAVE_FF62535000239393
				bufidx += pack_ff_json_node_V25( buf + bufidx, p->chn, elm->devaddr_str, elm->datatype, dataname, ch1, dataval, 0 );
#elif HAVE_FF2620220721BP5V
				bufidx += FF2620220721BP5V_event_pack_ff_json_node_V25( buf + bufidx, elm->devaddr_str, elm->datatype,
											dataname, ch1,
											dataval, 0, elm, p );
#else
				bufidx += pack_ff_json_node_V25( buf + bufidx, elm->devaddr_str, elm->datatype, dataname, ch1, dataval, 0 );
#endif
			}
		}else  {
			int rpt_org_data = 0;
			int rpt_oper_data = 0;

			mqtt_get_report_attribute( np, &rpt_org_data, &rpt_oper_data );

			if ( memcmp( in + i * steplen, out + i * steplen, steplen ) )
			{
				char dataval[256] = "";
				char operval[256] = "";
				char dataid[256] = "";
				common_get_node_value_2( i, elm, out, dataval );
				if ( rpt_oper_data )
				{
					plc_mgmt_plc_val_compt( elm, dataval, operval );
					if ( cnt == 1 )
						sprintf( dataid, "%s", np->dataid );
					else
						sprintf( dataid, "%s%d", np->dataid, i + 1 );
				}
#ifdef HAVE_FF4620220914EY2V
				if ( FF4620220914EY2V_alarm_check( p, elm, out, len ) )
					continue;
#endif

				if ( rpt_org_data )
				{
#ifdef HAVE_FF62535000239393
					bufidx += pack_ff_json_node_V25( buf + bufidx, p->chn, elm->devaddr_str, elm->datatype, dataname, 0, dataval, 0 );
#elif HAVE_FF2620220721BP5V
					bufidx += FF2620220721BP5V_event_pack_ff_json_node_V25( buf + bufidx, elm->devaddr_str, elm->datatype,
												dataname, 0,
												dataval, 0, elm, p );
#else
					bufidx += pack_ff_json_node_V25( buf + bufidx, elm->devaddr_str, elm->datatype, dataname, 0, dataval, 0 );
#endif
				}
				if ( rpt_oper_data )
				{
#ifdef HAVE_FF62535000239393
					bufidx += pack_ff_json_node_V25( buf + bufidx, p->chn, elm->devaddr_str, elm->datatype, dataid, 0, operval, 0 );
#elif HAVE_FF2620220721BP5V
					bufidx += FF2620220721BP5V_event_pack_ff_json_node_V25( buf + bufidx, elm->devaddr_str, elm->datatype,
												dataname, 0,
												operval, 0, elm, p );
#else
					bufidx += pack_ff_json_node_V25( buf + bufidx, elm->devaddr_str, elm->datatype, dataid, 0, operval, 0 );
#endif
				}
			}
		}
	}
	DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "xxx" );
	/* PRINT_APP_TRACE(buf, bufidx); */
#ifdef HAVE_FF2620220721BP5V
	if ( bufidx == 0 )
		return(ret);
#endif
	data_change_pack_single( c, p, buf );

	return(ret);
}


void send_ff_hrt_v25( struct mosquitto *mosq )
{
	char timedate[64] = "";
	GetTimeStamp( timedate, 0x94 );

	unsigned char sendbuf[256] = "";

	int len = sprintf( sendbuf, "{\"date\": \"%s\",\"id\": \"%s\", \"mc\": %d,\"mw\": \"%s\",\"ms\": %s,\"maf\": \"122:100\",\"baf\": \"122:100\"}",
			   timedate, nvram_safe_get( "SN" ), common_get_wan_type(), nvram_safe_get( "network" ), nvram_safe_get( "dbm" ) );
	DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s, payload:%s", len, "heart", sendbuf );

	return(mosquitto_publish( mosq, NULL, "heart", len, sendbuf, 1, false ) );
}


int  mqtt_topics_init_v25( ct_t *ct )
{
	int ret = 0;

	int idx = 0;

	int trnspro = ct->proto;
	int svrchn = ct->idx + 1;

	ct->pa.mqtt_s.args_g[idx] = NULL; idx++;
	ct->pa.mqtt_s.args_g[idx] = "-h"; idx++;
	ct->pa.mqtt_s.args_g[idx] = ct->ip; idx++;
	ct->pa.mqtt_s.args_g[idx] = "-p"; idx++;
	/*DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"ct->pa.mqtt_s.portstr:%s", ct->pa.mqtt_s.portstr); */
	ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.portstr; idx++;

	ct->pa.mqtt_s.args_g[idx] = "-k"; idx++;
#ifdef HAVE_FF6251100081521B
	if ( trnspro == TRNS_PROTO_XASN )
	{
		ct->pa.mqtt_s.args_g[idx] = "20";
	}else {
		ct->pa.mqtt_s.args_g[idx] = "30";
	}
#else
	ct->pa.mqtt_s.args_g[idx] = "30";
#endif
	idx++;


#ifdef HAVE_MQTT_ONENET
	if ( trnspro == TRNS_PROTO_ONENET_STUDIO )
	{
		memset( ct->pa.mqtt_s.clientid, 0, sizeof(ct->pa.mqtt_s.clientid) );
		char registtype[64] = "";
		sprintf( registtype, "registtype%d", svrchn );
		if ( nvram_match( registtype, "1" ) )
		{
			if ( strlen( nvram_safe_get( "imei" ) ) >= 15 )
			{
				strcpy( ct->pa.mqtt_s.clientid, nvram_safe_get( "imei" ) );
			}
		}else {
			char productname[128] = "";
			sprintf( productname, "productname%d", svrchn );
			strcpy( ct->pa.mqtt_s.clientid, nvram_safe_get( productname ) );
		}
	}
#endif
	if ( strlen( ct->pa.mqtt_s.clientid ) > 0 )
	{
		ct->pa.mqtt_s.args_g[idx] = "-i"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.clientid; idx++;
	}
	ct->pa.mqtt_s.args_g[idx] = "-q"; idx++;
	ct->pa.mqtt_s.args_g[idx] = "0"; idx++;
	/*args_g[idx] = "-d";idx++; */
	if ( ct->pa.mqtt_s.mqtt_enc == 1 )
	{
		if ( ct->pa.mqtt_s.sslmode == 1 )
		{
			if ( (strlen( ct->pa.mqtt_s.psk ) > 0) && (strlen( ct->pa.mqtt_s.pskid ) > 0) )
			{
				ct->pa.mqtt_s.args_g[idx] = "--psk-identity"; idx++;
				ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.pskid; idx++;
				ct->pa.mqtt_s.args_g[idx] = "--psk"; idx++;
				ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.psk; idx++;
			}else        {
				ct->pa.mqtt_s.args_g[idx] = "--psk-identity"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "12345"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "--psk"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "88888"; idx++;
			}
		}else {
			common_int_ca_file();
#ifdef HAVE_FF625420001837F4_YK

#else
			if ( ct->pa.mqtt_s.sslmode == 2 )
			{
				ct->pa.mqtt_s.args_g[idx] = "--cafile"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "/tmp/ca.pem"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "--cert"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "/tmp/client.pem"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "--key"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "/tmp/clientKey.pem"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "--insecure"; idx++;
			}else {
				ct->pa.mqtt_s.args_g[idx] = "--cafile"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "/tmp/ca.pem"; idx++;
				ct->pa.mqtt_s.args_g[idx] = "--insecure"; idx++;
			}
#endif
		}
	}


	if ( strlen( ct->pa.mqtt_s.mqtt_username ) > 0 )
	{
		ct->pa.mqtt_s.args_g[idx] = "-u"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.mqtt_username; idx++;
	}
#ifdef HAVE_MQTT_ONENET
	if ( trnspro == TRNS_PROTO_ONENET_STUDIO )
	{
		unsigned char token[256] = "";
		Onenet_Iot_Get_Token( svrchn, trnspro );
		sprintf( token, "%s", nvram_safe_get( "onenet_token" ) );
		memset( ct->pa.mqtt_s.mqtt_pswd, 0, sizeof(ct->pa.mqtt_s.mqtt_pswd) );
		strcpy( ct->pa.mqtt_s.mqtt_pswd, token );
	}

#endif
#ifdef HAVE_FF1220210121KN7Q
	FF1220210121KN7Q_init();
#endif
#ifdef HAVE_FF62511000508AE8
	FF62511000508AE8_init();
#endif

#ifdef HAVE_GEN_YUN_V4
	genyun_v4_client_init( ct );
#endif
	if ( strlen( ct->pa.mqtt_s.mqtt_pswd ) > 0 )
	{
		ct->pa.mqtt_s.args_g[idx] = "-P"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.mqtt_pswd; idx++;
	}

	if ( trnspro == TRNS_PROTO_BAIDU_IOT )
	{
		char *p;
		char devID[128] = "";

		p = strchr( ct->pa.mqtt_s.mqtt_username, '/' );
		if ( p )
		{
			SMTGW_LOG( LOG_LEVEL_DEBUG, "devID = [%s]\n", p + 1 );
			strcpy( devID, p + 1 );
			APP_DUMP_BUFFER( strlen( devID ), devID );
		}else {
			SMTGW_LOG( LOG_LEVEL_DEBUG, "devID Not Found!\n" );
			sprintf( devID, "%s", ct->pa.mqtt_s.mqtt_username );
		}

		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		/* sprintf(ct->pa.mqtt_s.subtopic, "$baidu/iot/shadow/%s/delta", devID); */
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic;
		idx++;
#if 0
		ct->pa.mqtt_s.args_g[idx] = "-i"; idx++;

		memset( ct->pa.mqtt_s.clientid, 0, sizeof(ct->pa.mqtt_s.clientid) );
		sprintf( ct->pa.mqtt_s.clientid, devID );
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.clientid; idx++;
#endif
	}
	else if (trnspro == TRNS_PROTO_MQTT_FF || trnspro == TRNS_PROTO_KANEDA || trnspro == TRNS_PROTO_YYXT || trnspro == TRNS_PROTO_MQTT_TRNS || trnspro == TRNS_PROTO_QLS_MQTT
#if defined(HAVE_FF4020220713DNWO) ||defined(HAVE_FF3620200214HPJL)
			 || trnspro == TRNS_PROTO_CUSTOM_MQTT
#endif
#ifdef HAVE_FF62535000239393_FG100
		     || trnspro == TRNS_PROTO_YD_MQTT
#endif
#ifdef HAVE_FF62531000190319_MQTT
		     || trnspro == TRNS_PROTO_PANDA_MQTT
#endif
#ifdef HAVE_FF6253100011046B
		     || trnspro == TRNS_PROTO_WPG_MQTT
#endif
#ifdef HAVE_FF6253300015819B_MQTT
		     || trnspro == TRNS_PROTO_IOT_MQTT
#endif

		     )
	{
		if ( strlen( ct->pa.mqtt_s.subtopic ) > 0 )
		{
			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic;
			idx++;
#ifdef HAVE_FF0120230811IDRX
			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.writedatatopic;
			idx++;
#endif
		}
#if defined(HAVE_FF682023101371UN) || defined(HAVE_FF682023101371UN_FG100)
		char trans_topic[64] = "";
		sprintf(trans_topic, "mqtt_transtopic%d", svrchn);
		if (strlen(nvram_safe_get(trans_topic)) > 0)
		{
			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = nvram_safe_get(trans_topic);
			idx++;
		}
#endif
#ifdef HAVE_FF62544002080BBC_2
		char mqtt_subtopic_read[64] = "";
		sprintf( mqtt_subtopic_read, "mqtt_subtopic_read%d", ct->idx + 1 );
		if ( strlen( mqtt_subtopic_read ) > 0 )
		{
			static char subtopic_read[64] = "";
			strcpy( subtopic_read, nvram_safe_get( mqtt_subtopic_read ) );

			ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
			ct->pa.mqtt_s.args_g[idx] = subtopic_read; idx++;
		}
#endif
#ifndef HAVE_FF6251100081521B
#ifdef HAVE_SQLITE_HISTORY_DATA
		ct_mqtt_t *p = &ct->pa.mqtt_s;
		if ( p->datastore == 1 && p->store_mode == 3 )
		{
			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = "history";
			idx++;
		}
#endif
#endif
#ifdef HAVE_FF2620201009IRML

		memset( subtopname, 0x00, sizeof(subtopname) );
		sprintf( subtopname[0], "gw/mq/%s/inquire", ct->pa.mqtt_s.clientid );
		sprintf( subtopname[1], "gw/mq/%s/service", ct->pa.mqtt_s.clientid );
		sprintf( subtopname[2], "gw/mq/%s/reboot", ct->pa.mqtt_s.clientid );
		sprintf( subtopname[3], "gw/mq/%s/config", ct->pa.mqtt_s.clientid );
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = subtopname[0]; idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = subtopname[1]; idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = subtopname[2]; idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = subtopname[3]; idx++;
#if 0
		unsigned char mqtt_willtopic[64] = "";
		ct->pa.mqtt_s.args_g[idx] = "--will-topic"; idx++;
		sprintf( mqtt_willtopic, " gw/mq/%s/history", ct->pa.mqtt_s.clientid );
		ct->pa.mqtt_s.args_g[idx] = mqtt_willtopic; idx++;
		ct->pa.mqtt_s.args_g[idx] = "--will-payload"; idx++;
		ct->pa.mqtt_s.args_g[idx] = willpayload; idx++;
#endif
#endif
#ifdef HAVE_FF91202111305171
		FF91202111305171_batch_report_node_init( ct );
#endif
	}
#ifdef HAVE_ALI_IOT_MDBS_NEW
	else if ( trnspro == TRNS_PROTO_ALI_YUN )
	{
		ct_ali_iot_t *ali = ct->pa.mqtt_s.ali;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ali->property_post_reply;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ali->property_set;
		idx++;
		char ali_custom_topic[64] = "";
		sprintf( ali_custom_topic, "ali_custom_topic%d", svrchn );
		if ( nvram_match( ali_custom_topic, "1" ) )
		{
			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->custom_subtopic;
			idx++;
		}
		char connect_type[128] = "";
		sprintf( connect_type, "connect_type%d", svrchn );
		if ( nvram_match( connect_type, "1" ) )
		{
			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->property_pack_post_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->sub_register_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->topo_change;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->topo_get_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->topo_add_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->topo_delete_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->login_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->logout_reply;
			idx++;


			/*ct->pa.mqtt_s.args_g[idx] = "-t";
			 * idx++;
			 * ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.batch_login_reply;
			 * idx++;*/
		}
	}
#endif
#ifdef HAVE_FF2220220408RFBP
	else if ( trnspro == TRNS_PROTO_TXY )
	{
		ct_ali_iot_t *ali = ct->pa.mqtt_s.ali;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ali->property_set;
		idx++;
		char connect_type[128] = "";
		sprintf( connect_type, "connect_type%d", svrchn );
		if ( nvram_match( connect_type, "1" ) )
		{
			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->operation_reply;
			idx++;
		}
	}
#endif
	else if ( trnspro == TRNS_PROTO_FF_MQTT_NEW )
	{
#ifdef HAVE_FF62531000126088
		if ( ct->pa.mqtt_s.usesn == 1 )
		{
			sprintf( ct->pa.mqtt_s.tp_w, "/Topic/ffgw/%s/system/WriteData", ct->pa.mqtt_s.clientid );
			sprintf( ct->pa.mqtt_s.tp_r, "/Topic/ffgw/%s/system/ReadData", ct->pa.mqtt_s.clientid );
			sprintf( ct->pa.mqtt_s.tp_devinfo, "/Topic/ffgw/%s/system/DevinfoRqst", ct->pa.mqtt_s.clientid );
			sprintf( ct->pa.mqtt_s.tp_devRestart, "/Topic/ffgw/%s/system/devRestart", ct->pa.mqtt_s.clientid );
		}else  {
			sprintf( ct->pa.mqtt_s.tp_w, "/Topic/ffgw/%s/system/WriteData", nvram_safe_get( "SN" ) );
			sprintf( ct->pa.mqtt_s.tp_r, "/Topic/ffgw/%s/system/ReadData", nvram_safe_get( "SN" ) );
			sprintf( ct->pa.mqtt_s.tp_devinfo, "/Topic/ffgw/%s/system/DevinfoRqst", nvram_safe_get( "SN" ) );
			sprintf( ct->pa.mqtt_s.tp_devRestart, "/Topic/ffgw/%s/system/devRestart", nvram_safe_get( "SN" ) );
		}
#elif HAVE_AK_MQTT
		if ( ct->pa.mqtt_s.usesn == 1 )
		{
			sprintf( ct->pa.mqtt_s.tp_w, "Topic/AKgw/%s/system/WriteData", ct->pa.mqtt_s.clientid );
			sprintf( ct->pa.mqtt_s.tp_r, "Topic/AKgw/%s/system/ReadData", ct->pa.mqtt_s.clientid );
			sprintf( ct->pa.mqtt_s.tp_devinfo, "Topic/AKgw/%s/system/DevinfoRqst", ct->pa.mqtt_s.clientid );
			sprintf( ct->pa.mqtt_s.tp_devRestart, "Topic/AKgw/%s/system/devRestart", ct->pa.mqtt_s.clientid );
		}else  {
			sprintf( ct->pa.mqtt_s.tp_w, "Topic/AKgw/%s/system/WriteData", nvram_safe_get( "SN" ) );
			sprintf( ct->pa.mqtt_s.tp_r, "Topic/AKgw/%s/system/ReadData", nvram_safe_get( "SN" ) );
			sprintf( ct->pa.mqtt_s.tp_devinfo, "Topic/AKgw/%s/system/DevinfoRqst", nvram_safe_get( "SN" ) );
			sprintf( ct->pa.mqtt_s.tp_devRestart, "Topic/AKgw/%s/system/devRestart", nvram_safe_get( "SN" ) );
		}
#else
		if ( ct->pa.mqtt_s.usesn == 1 )
		{
			sprintf( ct->pa.mqtt_s.tp_w, "Topic/ffgw/%s/system/WriteData", ct->pa.mqtt_s.clientid );
			sprintf( ct->pa.mqtt_s.tp_wr, "Topic/ffgw/%s/system/WriteReply", ct->pa.mqtt_s.clientid );
			sprintf( ct->pa.mqtt_s.tp_r, "Topic/ffgw/%s/system/ReadData", ct->pa.mqtt_s.clientid );
			sprintf( ct->pa.mqtt_s.tp_devinfo, "Topic/ffgw/%s/system/DevinfoRqst", ct->pa.mqtt_s.clientid );
			sprintf( ct->pa.mqtt_s.tp_devRestart, "Topic/ffgw/%s/system/devRestart", ct->pa.mqtt_s.clientid );
		}else  {
			sprintf( ct->pa.mqtt_s.tp_w, "Topic/ffgw/%s/system/WriteData", nvram_safe_get( "SN" ) );
			sprintf( ct->pa.mqtt_s.tp_wr, "Topic/ffgw/%s/system/WriteReply", nvram_safe_get( "SN" ) );
			sprintf( ct->pa.mqtt_s.tp_r, "Topic/ffgw/%s/system/ReadData", nvram_safe_get( "SN" ) );
			sprintf( ct->pa.mqtt_s.tp_devinfo, "Topic/ffgw/%s/system/DevinfoRqst", nvram_safe_get( "SN" ) );
			sprintf( ct->pa.mqtt_s.tp_devRestart, "Topic/ffgw/%s/system/devRestart", nvram_safe_get( "SN" ) );
		}
#endif
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.tp_w; idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.tp_r; idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.tp_devinfo; idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.tp_devRestart; idx++;
	}
#ifdef HAVE_FF62536000162198
	else if ( trnspro == TRNS_PROTO_ZHENG_BANG )
	{
		if ( strlen( ct->pa.mqtt_s.subtopic ) > 0 )
		{
			/*
			 * ct->pa.mqtt_s.args_g[idx] = "-t";idx++;
			 * ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic;idx++;
			 */
		}
		sprintf( ct->pa.mqtt_s.tp_setValue, "dev/server/setValue/%s", ct->pa.mqtt_s.box_name );         /*锟斤拷锟斤拷锟斤拷锟斤拷眉锟截碉拷锟斤拷锟斤拷 */
		sprintf( ct->pa.mqtt_s.tp_getConfig, "dev/server/getConfig/%s", ct->pa.mqtt_s.box_name );       /*锟斤拷锟斤拷锟斤拷锟饺★拷锟斤拷锟斤拷锟斤拷锟斤拷锟较? */
		sprintf( ct->pa.mqtt_s.tp_feedBack, "dev/server/feedBack/%s", ct->pa.mqtt_s.box_name );         /*锟斤拷锟斤拷锟较憋拷锟斤拷息锟斤拷锟秸碉拷锟斤拷锟斤拷说姆锟斤拷锟斤拷锟较? */

		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.tp_setValue; idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.tp_getConfig; idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.tp_feedBack; idx++;
	}
#endif
#ifdef HAVE_FF62536000162198_2
	else if ( trnspro == TRNS_PROTO_ZHENG_BANG_YUN )
	{
#if 1
		sprintf( ct->pa.mqtt_s.tp_ping, "dev/client/ping/%s", ct->pa.mqtt_s.clientid );
		sprintf( ct->pa.mqtt_s.tp_event, "dev/client/event/%s", ct->pa.mqtt_s.clientid );

		sprintf( ct->pa.mqtt_s.ts_ping, "dev/server/ping/reply/%s", ct->pa.mqtt_s.clientid );
		sprintf( ct->pa.mqtt_s.ts_event, "dev/server/event/reply/%s", ct->pa.mqtt_s.clientid );
		sprintf( ct->pa.mqtt_s.ts_write, "dev/server/props/write/%s", ct->pa.mqtt_s.clientid );
#else
		sprintf( ct->pa.mqtt_s.tp_ping, "dev-client-ping-%s", ct->pa.mqtt_s.clientid );
		sprintf( ct->pa.mqtt_s.tp_event, "dev-client-event-%s", ct->pa.mqtt_s.clientid );

		sprintf( ct->pa.mqtt_s.ts_ping, "dev-server-ping-reply-%s", ct->pa.mqtt_s.clientid );
		sprintf( ct->pa.mqtt_s.ts_event, "dev-server-event-reply-%s", ct->pa.mqtt_s.clientid );
		sprintf( ct->pa.mqtt_s.ts_write, "dev-server-props-write-%s", ct->pa.mqtt_s.clientid );
#endif
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.ts_ping; idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.ts_event; idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.ts_write; idx++;
	}
#endif
#ifdef HAVE_FF6253300011388E
	else if ( trnspro == TRNS_PROTO_UNILINK )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic;
		idx++;
	}
#endif
#ifdef HAVE_MQTT_ONENET
	else if ( trnspro == TRNS_PROTO_ONENET )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic;
		idx++;
	}else if ( trnspro == TRNS_PROTO_ONENET_STUDIO )
	{
		memset( ct->pa.mqtt_s.pubtopic, 0, sizeof(ct->pa.mqtt_s.pubtopic) );
		sprintf( ct->pa.mqtt_s.pubtopic, "$sys/%s/%s/thing/property/post", ct->pa.mqtt_s.mqtt_username, ct->pa.mqtt_s.clientid );
		memset( ct->pa.mqtt_s.subtopic, 0, sizeof(ct->pa.mqtt_s.subtopic) );
		sprintf( ct->pa.mqtt_s.subtopic, "$sys/%s/%s/thing/property/post/reply", ct->pa.mqtt_s.mqtt_username, ct->pa.mqtt_s.clientid );
		memset( ct->pa.mqtt_s.settopic, 0, sizeof(ct->pa.mqtt_s.settopic) );
		sprintf( ct->pa.mqtt_s.settopic, "$sys/%s/%s/thing/property/set", ct->pa.mqtt_s.mqtt_username, ct->pa.mqtt_s.clientid );
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.settopic;
		idx++;
		char connect_type[128] = "";
		sprintf( connect_type, "connect_type%d", svrchn );
		if ( nvram_match( connect_type, "1" ) )
		{
			ct_ali_iot_t *ali = ct->pa.mqtt_s.ali;
			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->property_pack_post_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->topo_get_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->topo_add_reply;
			idx++;
#if 0
			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->topo_change;
			idx++;
#endif
			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->topo_delete_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->login_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->logout_reply;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->property_get;
			idx++;

			ct->pa.mqtt_s.args_g[idx] = "-t";
			idx++;
			ct->pa.mqtt_s.args_g[idx] = ali->property_set;
			idx++;
		}
	}
#endif
#ifdef HAVE_FF6251100081521B
	else if ( trnspro == TRNS_PROTO_XASN )
	{
#if 1
		sprintf( ct->pa.mqtt_s.info, "/edge/%s/%s/info", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.status, "/edge/%s/%s/status", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.rtg, "/edge/%s/%s/rtg", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.history, "/edge/%s/%s/history", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.history_cack, "/edge/%s/%s/history/cack", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.timing_cack, "/edge/%s/%s/timing/cack", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.cmd_set_cack, "/edge/%s/%s/cmd/set/cack", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.ntp_request, "/edge/%s/%s/ntp/request", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.ntp_set_ack, "/edge/%s/%s/ntp/set/ack", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.info_call, "/cloud/%s/%s/info/call", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.status_call, "/cloud/%s/%s/status/call", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.history_call, "/cloud/%s/%s/history/call", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.timing_call, "/cloud/%s/%s/timing/call", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.cmd_set, "/cloud/%s/%s/cmd/set", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.ntp_request_ack, "/cloud/%s/%s/ntp/request/ack", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.ntp_set, "/cloud/%s/%s/ntp/set", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
#else
		sprintf( ct->pa.mqtt_s.info, "edge-%s-%s-info", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.status, "edge-%s-%s-status", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.rtg, "edge-%s-%s-rtg", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.history, "edge-%s-%s-history", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.history_cack, "edge-%s-%s-history-cack", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.timing_cack, "edge-%s-%s-timing-cack", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.cmd_set_cack, "edge-%s-%s-cmd-set-cack", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.ntp_request, "edge-%s-%s-ntp-request", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.ntp_set_ack, "edge-%s-%s-ntp-set-ack", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.info_call, "cloud-%s-%s-info-call", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.status_call, "cloud-%s-%s-status-call", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.history_call, "cloud-%s-%s-history-call", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.timing_call, "cloud-%s-%s-timing-call", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.cmd_set, "cloud-%s-%s-cmd-set", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.ntp_request_ack, "cloud-%s-%s-ntp-request-ack", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
		sprintf( ct->pa.mqtt_s.ntp_set, "cloud-%s-%s-ntp-set", ct->pa.mqtt_s.mqtt_pkey, nvram_safe_get( "SN" ) );
#endif
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.info_call;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.status_call;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.history_call;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.timing_call;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.cmd_set;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.ntp_request_ack;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.ntp_set;
		idx++;
	}
#endif
#ifdef HAVE_FF8520200404P0LL_2
	else if ( trnspro == TRNS_PROTO_SANYUN )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.devinfo_rsqt_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.ver_send_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.log_rqst_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = (char *) malloc( 128 );
		memset( ct->pa.mqtt_s.args_g[idx], 0, 128 );
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.arlarm_rqst_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = (char *) malloc( 128 );
		memset( ct->pa.mqtt_s.args_g[idx], 0, 128 );
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.config_rqst_subtopic;
		idx++;
	}
#endif
#ifdef HAVE_FF8520230417O8CI
	else if ( trnspro == TRNS_PROTO_YSD_MQTT )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.moinitor;
		idx++;
	}
#endif
#ifdef HAVE_FF625410001196A0
	else if ( trnspro == TRNS_PROTO_MIXIOT )
	{
		sprintf( ct->pa.mqtt_s.pubtopic, "%s", "r" );
		sprintf( ct->pa.mqtt_s.subtopic, "p2p/%s", ct->pa.mqtt_s.clientid );
		ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic; idx++;
	}
#endif
#ifdef HAVE_ROMA_FF62537000140D17
	else if ( trnspro == TRNS_PROTO_ROMA )
	{
		memset( ct->pa.mqtt_s.pubtopic, 0, sizeof(ct->pa.mqtt_s.pubtopic) );
		sprintf( ct->pa.mqtt_s.pubtopic, "/v1/devices/%s/datas", nvram_get( "SN" ) );
		/*sprintf(ct->pa.mqtt_s.pubtopic, "v1/devices/%s/datas",nvram_get("SN")); //for mqtt test */
	}
#endif
#ifdef HAVE_FF3020210805FDTM
	FF3020210805FDTM_topic_int( ct );
#endif
#ifdef HAVE_FF0420211209DXGL
	FF0420211209DXGL_Init( ct );
#endif
#ifdef HAVE_FF62533000233ACD
	else if ( trnspro == TRNS_PROTO_YUNKE_HAIRONG )
	{
		sprintf( ct->pa.mqtt_s.pubtopic, "%s", "/sys/data/report" );
		sprintf( ct->pa.mqtt_s.subtopic, "%s", "/sys/function/invoke/" );
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic;
		idx++;
	}
#endif
#ifdef HAVE_YFGW
	else if ( trnspro == TRNS_PROTO_YFGW )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.pub_reply;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.batch_reply;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.set;
		idx++;
	}
#endif
#ifdef HAVE_FF3420220524CD19
	else if ( trnspro == TRNS_PROTO_RUBAN_IOT )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic;
		idx++;
	}
#endif
#ifdef HAVE_FF625310015053EB
	else if ( trnspro == TRNS_PROTO_CTWING )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "reboot_cmd";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "get_position_cmd";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "set_dual_sim_switch";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "set_network_mode";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "set_wan_mode";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "wifi_onoff_cmd";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "set_wifi_params";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "dnn_onoff_cmd";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "set_dnn_params";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "dnn_delete_cmd";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "ipv6_onoff_cmd";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "flow_limit_onoff_cmd";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "set_flow_limit_threshold";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "ping_cmd";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "get_ping_result";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "remote_upgrade_cmd";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "sub_surf_onoff_cmd";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "set_params_value";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "get_params_value";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "esim_act_cmd";
		idx++;
	}
#endif
#ifdef HAVE_FF625610001202D2_FNR200
    else if(trnspro==TRNS_PROTO_ZTE_IP_SOLIDIFIED || trnspro==TRNS_PROTO_ZTE_VXLAN)
    {
            ct->pa.mqtt_s.args_g[idx] = "-t";idx++;
            ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.pubtopic;idx++;
            ct->pa.mqtt_s.args_g[idx] = "-t";idx++;
            ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic;idx++;
    }
#endif
#ifdef HAVE_FF625350005989AD_G100
	else if ( trnspro == TRNS_PROTO_QZDX )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.login_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.reboot_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.info_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.limit_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.limit_write_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.binding_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.binding_write_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.apn_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.apn_write_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.wifi_subtopic;
		idx++;
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.wifi_write_subtopic;
		idx++;
	}
#endif
#ifdef HAVE_FF62536000139F7C
	else if ( trnspro == TRNS_PROTO_LKPT )
	{
		if ( strlen( ct->pa.mqtt_s.subtopic ) > 0 )
		{
			ct->pa.mqtt_s.args_g[idx] = "-t"; idx++;
			ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.subtopic; idx++;
		}
	}
#endif
#ifdef HAVE_MQTT_CGY2
	else if ( trnspro == TRNS_PROTO_CGY )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.report;
		idx++;

		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.event;
		idx++;

		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.set;
		idx++;

		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.update;
		idx++;

		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.reboot;
		idx++;
	}
#endif
#ifdef HAVE_FF9020230208426O
	if ( trnspro == TRNS_PROTO_MQTT_FF )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.auth_reply;
		idx++;
	}
#endif
#ifdef HAVE_FF625310004168A1_AKS
	else if ( trnspro == TRNS_PROTO_AKS_MQTT )
	{
		uint8_t totail_topic[256] = "";
		sprintf( totail_topic, "v1/%s/device/control/%s", nvram_safe_get( "SN" ), ct->pa.mqtt_s.subtopic );
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = totail_topic;
		idx++;
	}
#endif
#ifdef HAVE_FF62532000562275_JETLINK
	else if ( trnspro == TRNS_PROTO_JETLINKS )
	{
		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.read_topic;
		idx++;

		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.write_topic;
		idx++;

		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.invoke_topic;
		idx++;

		ct->pa.mqtt_s.args_g[idx] = "-t";
		idx++;
		ct->pa.mqtt_s.args_g[idx] = ct->pa.mqtt_s.firmware_topic;
		idx++;
	}
#endif
	return(idx);
}


int report_puao_yun_msg( ct_t*c )
{
	devlist_node_t *elm;
	struct list_head *list;
	struct list_head *q;

	int i = 0, j = 0;
	for ( i = 0; i < CHNNUM; i++ )
	{
		/*if(fds[i].enable!=1) continue; */
		char en[32] = "";
		sprintf( en, "chn_en%d", i + 1 );
		if ( !nvram_match( en, "1" ) )
			continue;
		char devtyp[32] = "";
		sprintf( devtyp, "devtyp%d", i + 1 );
		/*if(!nvram_match(devtyp, "0")) continue; */
		DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "get chn:%d", i );
		list_for_each_safe( list, q, &dev_list[i] )
		{
			elm = list_entry( list, devlist_node_t, dev_node );
			if ( elm->rdwr == 2 )
				continue;
			unsigned char buf[1450] = "";
			int ret = 0, idx = 0;
			ret = sprintf( buf + idx, "J{\"h\":{\"T\":%d,\"ID\":%u},", 5, 100 ); idx += ret;
			ret = sprintf( buf + idx, "\"b\": {" ); idx += ret;/*body begin */
			ret = sprintf( buf + idx, "\"rf\":6," ); idx += ret;
			ret = sprintf( buf + idx, "\"ts\":\"%s\",", "" ); idx += ret;
			ret = sprintf( buf + idx, "\"dvl\":" ); idx += ret;
			ret = sprintf( buf + idx, "[" ); idx += ret;

			/*-- */
			ret = sprintf( buf + idx, "{" ); idx += ret;
			ret = sprintf( buf + idx, "\"da\":\"%s\",", elm->devaddr_str ); idx += ret;
			ret = sprintf( buf + idx, "\"dl\":", 1 ); idx += ret;

			ret = sprintf( buf + idx, "{" ); idx += ret;    /*dl begin */
			switch ( elm->datatype )
			{
			case 0:
			case 1:                                         /*bool */
			{
				for ( j = 0; j < elm->cnt; j++ )
				{
					if ( j == elm->cnt - 1 )
					{
						ret = sprintf( buf + idx, "\"%s%d\":\"%d\"", elm->portid, j + 1, get_bit( elm->databuf, j ) ); idx += ret;
					} else {
						ret = sprintf( buf + idx, "\"%s%d\":\"%d\",", elm->portid, j + 1, get_bit( elm->databuf, j ) ); idx += ret;
					}
				}
				break;
			}
			case 2:/*short */
			case 3:
			{
				int offset = 0;
				for ( j = 0; j < elm->cnt; j++ )
				{
					unsigned short dataval = 0;
					memcpy( &dataval, &elm->databuf[offset], 2 ); offset += 2;
					dataval = htons( dataval );
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%s%d:%d", elm->portid, j + 1, dataval );
					if ( j == elm->cnt - 1 )
					{
						ret = sprintf( buf + idx, "\"%s%d\":\"%d\"", elm->portid, j + 1, dataval ); idx += ret;
					} else {
						ret = sprintf( buf + idx, "\"%s%d\":\"%d\",", elm->portid, j + 1, dataval ); idx += ret;
					}
				}
				break;
			}
			case 4:/*int32 */
			case 5:
			{
				int offset = 0;
				for ( j = 0; j < elm->cnt; j++ )
				{
					unsigned int dataval = 0;
					dataval = htonl( dataval );
					memcpy( &dataval, &elm->databuf[offset], 4 ); offset += 4;
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%s%d:%d", elm->portid, j, dataval );
					if ( j == elm->cnt /*/2*/ - 1 )
					{
						ret = sprintf( buf + idx, "\"%s%d\":\"%d\"", elm->portid, j + 1, dataval ); idx += ret;
					} else {
						ret = sprintf( buf + idx, "\"%s%d\":\"%d\",", elm->portid, j + 1, dataval ); idx += ret;
					}
				}
				break;
			}
			case 6:/*float */
			{
				int offset = 0;
				for ( j = 0; j < elm->cnt; j++ )
				{
					long int dataval = 0;
					memcpy( &dataval, &elm->databuf[offset], 4 ); offset += 4;
					dataval = htonl( dataval );
					float *tmpf = &dataval;
					float tmpf1 = *tmpf;
					DBGDUMP( LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "%s%d:%f", elm->portid, j, tmpf1 );
					if ( j == elm->cnt /*/2*/ - 1 )
					{
						ret = sprintf( buf + idx, "\"%s%d\":\"%f\"", elm->portid, j + 1, tmpf1 ); idx += ret;
					} else {
						ret = sprintf( buf + idx, "\"%s%d\":\"%f\",", elm->portid, j + 1, tmpf1 ); idx += ret;
					}
				}
				break;
			}
			}
			ret = sprintf( buf + idx, "}" ); idx += ret;    /*dl end */

			ret = sprintf( buf + idx, "}" ); idx += ret;
			/*-- */
			ret = sprintf( buf + idx, "]" ); idx += ret;

			ret = sprintf( buf + idx, "}" ); idx += ret;    /*body end */
			ret = sprintf( buf + idx, "}" ); idx += ret;    /*end */

			mqtt_puao_yun_send( c, "", buf, idx, elm->devaddr );

			usleep( 200000 );
		}
	}
}


static void mosquitto_process_v25( int argc, char  *argv[], ct_t *ct )
{
	struct mosq_config cfg;
	struct mosquitto *mosq = NULL;
	int rc, i;

	ct_mqtt_t *mqtt_pa = &ct->pa.mqtt_s;

	DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "argc=%d\n", argc );
	i = 0;
	for ( i = 0; i < argc; i++ )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "args[%d]=%s\n", i, argv[i] );
	}
	rc = client_config_load( &cfg, CLIENT_SUB, argc, argv );
	if ( rc )
	{
		client_config_cleanup( &cfg );
		if ( rc == 2 )
		{
			/* --help */
			/*print_usage(); */
		}else{
			DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "\nUse 'mosquitto_sub --help' to see usage.\n" );
		}
		return(1);
	}

	mosquitto_lib_init();
	char id[32] = "";
	sprintf( id, "mosqsub%d", ct->idx + 1 );
	if ( client_id_generate( &cfg, id ) )
	{
		return(1);
	}

	mosq = mosquitto_new( cfg.id, cfg.clean_session, &cfg );

	if ( !mosq )
	{
		switch ( errno )
		{
		case ENOMEM:
			if ( !cfg.quiet )
				DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "Error: Out of memory.\n" );
			break;
		case EINVAL:
			if ( !cfg.quiet )
				DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "Error: Invalid id and/or clean_session.\n" );
			break;
		}
		mosquitto_lib_cleanup();
		return(1);
	}

	mqtt_pa->mosq = mosq;

	if ( client_opts_set( mosq, &cfg ) )
	{
		return(1);
	}

	if ( cfg.debug )
	{
		mosquitto_log_callback_set( mosq, log_callback_v25 );
	}
	mosquitto_connect_callback_set( mosq, connect_callback_v25 );
	mosquitto_disconnect_callback_set( mosq, disconnect_callback_v25 );
	mosquitto_publish_callback_set( mosq, publish_callback_v25 );
	mosquitto_message_callback_set( mosq, message_callback_v25 );
	mosquitto_subscribe_callback_set( mosq, subscribe_callback_v25 );
	mosquitto_misc_callback_set( mosq, on_misc_callback_v25 );
	rc = client_connect( mosq, &cfg );
	if ( rc )
	{
		DBGDUMP( LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "client_connect fail!!!" );
		goto cleanup;
	}

#ifdef HAVE_FF625610001202D2_FNR200
	if(ct->proto == TRNS_PROTO_ZTE_VXLAN)
	{
		strcpy(mqtt_pa->cpe_state, "initial");
		system("ff_vxlan stop");
	}
#endif
	rc = mosquitto_loop_forever( mosq, 10, 1 );
	mosquitto_destroy( mosq );
	mosquitto_lib_cleanup();

	if(rc==MOSQ_ERR_INVAL) {
		client_config_cleanup(&cfg);
		DLOG(LOG_LEVEL_NORMAL, "MOSQ_ERR_INVAL!!!");
#ifdef HAVE_FF682023101371UN_FG100
		int svrchn = mosq_match(mosq);
		if (svrchn > 0)
		{
			ct_mqtt_t *p = &ct[svrchn - 1].pa.mqtt_s;
			common_set_svr_conn_stat(svrchn, 0);

			if (p->datastore)
			{
				p->restoremsgflag = 0;
			}
		}else
		{
			SMTGW_LOG(LOG_LEVEL_WARN, "[%s]svrchn no match!!!", __func__);
		}
#endif
		return 1;
	}
	if ( cfg.msg_count > 0 && rc == MOSQ_ERR_NO_CONN )
	{
		rc = 0;
	}
	if ( rc )
	{
		DBGDUMP( LOG_LEVEL_ERR, LOG_LEVEL_ERR, "Error: %s\n", mosquitto_strerror( rc ) );
		exit( 0 );
	}
	return(rc);
cleanup:
	mosquitto_destroy( mosq );
	mosquitto_lib_cleanup();
	client_config_cleanup( &cfg );
	return(1);
}


void *mqtt_thread_hander_v25( void *arg )
{
	prctl( PR_SET_NAME, "mqtt" );
	ct_t *ct = (ct_t *) arg;
	int argc_g = 0;
	int trnspro = ct->proto;
#ifdef HAVE_FF625310012896D7_LIKONG
	if ( ct->proto == TRNS_PROTO_LIKONG )
	{
		lk_http_send( ct );
	}
#endif
	if ( trnspro == TRNS_PROTO_MQTT_PUAOYUN )
	{
		argc_g = mqtt_puao_yun_topics_init( (ct_t *) arg );
	}else {
#ifdef HAVE_MQTT_ONENET
		if ( ct->proto != TRNS_PROTO_ONENET_STUDIO )
		{
			argc_g = mqtt_topics_init_v25( (ct_t *) arg );
		}
#else
		argc_g = mqtt_topics_init_v25( (ct_t *) arg );
#endif
	}

	while ( 1 )
	{
#ifdef HAVE_FF62533000172974
		if ( FF62533000172974_Mqtt_Connect_check( ct ) )
			continue;
#endif
#ifdef HAVE_FF625410001196A0
		MIXIOT_Get_Mqtt_Info( ct );
#endif
#ifdef HAVE_MQTT_ONENET
		if ( ct->proto == TRNS_PROTO_ONENET_STUDIO )
		{
			int svrchn = ct->idx + 1;
			char registtype[64] = "";
			sprintf( registtype, "registtype%d", svrchn );
			if ( nvram_match( registtype, "1" ) )
			{
				if ( strlen( nvram_safe_get( "imei" ) ) >= 15 )
				{
					argc_g = mqtt_topics_init_v25( (ct_t *) arg );
					mosquitto_process_v25( argc_g, ct->pa.mqtt_s.args_g, (ct_t *) arg );
				}
			}else {
				argc_g = mqtt_topics_init_v25( (ct_t *) arg );
				mosquitto_process_v25( argc_g, ct->pa.mqtt_s.args_g, (ct_t *) arg );
			}
		}else {
			mosquitto_process_v25( argc_g, ct->pa.mqtt_s.args_g, (ct_t *) arg );
		}
#else
		mosquitto_process_v25( argc_g, ct->pa.mqtt_s.args_g, (ct_t *) arg );
#endif
		sleep( 5 );
	}
}

