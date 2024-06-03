#include "MR880.h"

#include<stdio.h>
#include<string.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>
#include <stdlib.h>

extern struct sLTEStatus g_LTEStatus ;
extern int if_bkup;
#define MAX_BUF_SIZE 2048

static int check_reg_state(int fd,int count);
extern void delEndChar(char *value);

//lte频段
band_tab LTE_band_MR880[]={
	{"LTE_B1",	1},
	{"LTE_B3",	3},
	{"LTE_B5",	5},
	{"LTE_B8",	8},
	{"LTE_B34",	34},
	{"LTE_B38",	38},
	{"LTE_B39",	39},
	{"LTE_B40",	40},
	{"LTE_B41",	41},
	{NULL,		0},
};

//NR频段
band_tab NR_band_MR880[]={
	{"N1",	1},
	{"N3",	3},
	{"N5",	5},
	{"N8",	8},	
	{"N28",	28},
	{"N41",	41},
	{"N77",	77},
	{"N78",	78},
	{"N79",	79},
	{"N125",125}, 
	{NULL,	0},
};

/*
 *  函数功能: 检测注册状态
 *  参数: 串口文件描述符,次数
*/

static int check_reg_state(int fd,int count)
{
	int i=0,reg_stat=0;
	char tmpbuf[MAX_BUF_SIZE]={0},tmpbuf2[MAX_BUF_SIZE]={0};
	
	for(i=0;i!=count;i++)
	{
		memset(tmpbuf, 0, MAX_BUF_SIZE);
		memset(tmpbuf2, 0, MAX_BUF_SIZE);
		at_handle(fd, "AT+CEREG?\r", tmpbuf, 2);//+CGREG: 2,1,"59E7","06761B29",7
		at_handle(fd, "AT+C5GREG?\r", tmpbuf2, 2);//+C5GREG: 2,1
		if(strstr(tmpbuf, "+CEREG: 1,1") || strstr(tmpbuf, "+CEREG: 0,1") || strstr(tmpbuf, "+CEREG: 2,1") || 
			strstr(tmpbuf2, "+C5GREG: 0,1") || strstr(tmpbuf2, "+C5GREG: 1,1") || strstr(tmpbuf2, "+C5GREG: 2,1"))
		{
			reg_stat = 1;
			break;
		}
		else
			sleep(2);
	}

	return reg_stat;
}

/*
 *  函数功能: 初始化模块(根据页面配置的参数设置网络制式/apn/用户名/密码等)
 *  参数: 串口文件描述符
*/

int init_MR880(int fd)
{
	int status = 0;
	
	char tmpbuf[2048]={0};
	char szCmdBuf[256]={0};
	char rf_freq[3]={0};
	//int pdp_type = 0;

	char ip_str[10]={"IP"};
	
	
	char apn[100]={0},username[30]={0},passwd[30]={0};
	char pap_nv_name[30]={0},chap_nv_name[30]={0};
	

	if(nvram_match("ipv6_enable","1"))
	{
		strcpy(ip_str,"IPV4V6");
		//pdp_type = 2;
	}

	if (if_bkup)
	{
		strcpy(rf_freq, (char *)nvram_safe_get("bkup_wan_conmode"));
		strcpy(apn,(char *)nvram_safe_get("bkup_wan_apn"));
		strcpy(username,(char *)nvram_safe_get("bkup_ppp_username"));
		strcpy(passwd,(char *)nvram_safe_get("bkup_ppp_passwd"));
		strcpy(pap_nv_name,"bkup_pap_allowed");
		strcpy(chap_nv_name,"bkup_chap_allowed");
	}
	else
	{
		strcpy(rf_freq, (char *)nvram_safe_get("wan_conmode"));
		strcpy(apn,(char *)nvram_safe_get("wan_apn"));
		strcpy(username,(char *)nvram_safe_get("ppp_username"));
		strcpy(passwd,(char *)nvram_safe_get("ppp_passwd"));
		strcpy(pap_nv_name,"pap_allowed");
		strcpy(chap_nv_name,"chap_allowed");
	}

	at_handle(fd, "AT+MPSRAT?\r",  tmpbuf, 5);
	
	switch(rf_freq[0])
	{
		case '0'://AUTO
			if(!strstr(tmpbuf,"\"NR\",\"LTE\""))
				at_handle(fd, "AT+MPSRAT=\"NR\",\"LTE\"\r",  tmpbuf, 5);
			break;
		case '6'://Force 4G
			if(strstr(tmpbuf,"\"NR\""))
				at_handle(fd, "AT+MPSRAT=\"LTE\"\r",  tmpbuf, 5);
			break;
		case 'c'://sa only
			if(strstr(tmpbuf,"\"LTE\""))
				at_handle(fd, "AT+MPSRAT=\"NR\"\r",  tmpbuf, 5);
			break;
		default://AUTO
			if(!strstr(tmpbuf,"\"NR\",\"LTE\""))
				at_handle(fd, "AT+MPSRAT=\"NR\",\"LTE\"\r",  tmpbuf, 5);
			break;
	}
	
	check_MR880_NRFLock(fd);
	
	at_handle(fd, "AT+CREG=1\r", tmpbuf, 1);
	at_handle(fd, "AT+CEREG=1\r", tmpbuf, 1);
	at_handle(fd, "AT+CGREG=1\r", tmpbuf, 1);
	at_handle(fd, "AT+C5GREG=1\r", tmpbuf, 1);
	
	if(!check_reg_state( fd, 6))
	{
		at_handle(fd, "AT+CFUN=0\r",  tmpbuf, 5);
		sleep(3);
		at_handle(fd, "AT+CFUN=1\r",  tmpbuf, 5);
		sleep(3);
	}
	
	at_handle(fd, "AT+MDIALUPCFG?\r",  tmpbuf, 5);
	
	at_handle(fd, "AT+MDIALUPCFG=\"mode\"\r",  tmpbuf,2);

	int net_mode = 0;
	
	if(strstr(tmpbuf,"+MDIALUPCFG: \"mode\""))
	{
		if(strstr(tmpbuf,"\"mode\",2"))//NCM
			net_mode=2;
		else if(strstr(tmpbuf,"\"mode\",1"))//ECM
			net_mode=1;
		else if(strstr(tmpbuf,"\"mode\",0"))//RNDIS
			net_mode=0;
	}
	
	int num_of_entries = atoi(nvram_safe_get("num_of_entries"));
	int flag = 0;


	if(num_of_entries>=1)
	{
		APP_TRACE("init_MR880_5GLAN\n");
	}
	else
	{
#if 1		
		sprintf(szCmdBuf,"AT+CGDCONT=1,\"%s\",\"%s\"\r",ip_str, apn);
		char auth_cid[5]={"1"};
		at_handle(fd,szCmdBuf, tmpbuf, 1);

		
		if(strlen(passwd) > 0 || strlen(username) > 0)
		{
			if(nvram_match(pap_nv_name, "1") && !nvram_match(chap_nv_name,"1"))
			{
				sprintf(szCmdBuf,"AT+CGAUTH=%s,1,\"%s\",\"%s\"\r", auth_cid, passwd, username);
			}
			else if(!nvram_match(pap_nv_name, "1") && nvram_match(chap_nv_name,"1"))
			{
				sprintf(szCmdBuf,"AT+CGAUTH=%s,2,\"%s\",\"%s\"\r", auth_cid, passwd, username);
			}
			else if(nvram_match(pap_nv_name, "1") && !nvram_match(chap_nv_name,"1"))
			{
				sprintf(szCmdBuf,"AT+CGAUTH=%s,1,\"%s\",\"%s\"\r", auth_cid, passwd, username);
			}
			else{
				sprintf(szCmdBuf,"AT+CGAUTH=%s,1,\"%s\",\"%s\"\r", auth_cid, passwd, username);
			}
		}
		else{
			sprintf(szCmdBuf,"AT+CGAUTH=%s,0\r", auth_cid);
		}
		
		at_handle(fd,szCmdBuf, tmpbuf, 1);

		sleep(1);
#endif	
		status = at_handle(fd,"AT+CGDCONT?\r", tmpbuf, 1);

		
		at_handle(fd,"AT+MDIALUP=1,1\r", tmpbuf, 10);
	}

	if(flag)
	{
		if(flag==1)
			at_handle(fd, "AT+CFUN=1,1\r",  tmpbuf,2);
		nvram_set("need_to_redial","1");
		APP_TRACE("now wait about 30s ...\n",num_of_entries);
		sleep(30);
		return 1;
	}

	return 0;
}

#define LED_R	30
#define LED_G	31

/*
 *  函数功能: 根据信号值设置指示灯颜色
 *  参数: 信号值
*/

void set_NR_RGB_LED(int nr_rsrp)
{
	if(nr_rsrp<-105)//bad-->red light
	{
		set_gpio(LED_R, 0);//on
		set_gpio(LED_G, 1);//ff
	}
	else if(nr_rsrp>-95 && nr_rsrp<0)//good-->green light
	{
		set_gpio(LED_R, 1);//off
		set_gpio(LED_G, 0);//on
	}
	else if(nr_rsrp>=-105 && nr_rsrp<=-95)//normal-->yellow light
	{
		set_gpio(LED_R, 0);//on
		set_gpio(LED_G, 0);//off
	}
	else
	{
		set_gpio(LED_R, 1);//off
		set_gpio(LED_G, 1);//off
	}
}
void set_LTE_RGB_LED(int lte_dbm)
{
	if(lte_dbm<-79)
	{
		set_gpio(LED_R, 0);//on
		set_gpio(LED_G, 1);//off
	}
	else if(lte_dbm>-67 && lte_dbm<0)
	{
		set_gpio(LED_R, 1);//off
		set_gpio(LED_G, 0);//on
	}
	else if(lte_dbm>=-79 && lte_dbm<=-67)
	{
		set_gpio(LED_R, 0);//on
		set_gpio(LED_G, 0);//on
	}
	else
	{
		set_gpio(LED_R, 1);//off
		set_gpio(LED_G, 1);//off
	}
}

/*
 *  函数功能: 查询信号,并解析
 *  参数: 串口文件描述符
*/

int MR880_get_signal_and_network(int fd)
{
	char tmpbuf[2048]={0};
	char hcsq_rsp[2048]={0};
	char cellinfo_rsp[2048]={0};

	char network[30]={"Unknown"};
	char omi[512]={0};
	int count = 0;
	//int sys_mode = 0;

	char buf[100]={0};

	char *p_rsp=NULL;

	//char sysmode[5]={0},submode_name[20]={0};

	char lte_rssi[50]={0}, lte_rsrp[50]={0}, lte_sinr[50]={0}, lte_rsrq[50]={0},lte_band[10]={0},lte_pci[20]={0};
	char nr5g_rsrq[50]={0}, nr5g_rsrp[50]={0}, nr5g_rssi[50]={0}, nr5g_sinr[50]={0},nr5g_band[10]={0}, nr5g_pci[20]={0};

	char szPCI[20]={0},szTac[20]={0},dl_channel[20]={0},mcc[10]={0},mnc[10]={0};

	char cellid[20]={0},band[30]={0};

	char szArfcn[20]={0};

	float f_val=0;


	char tmp_band[20]={0};

	//+MUESTATS: "sband",78

	at_handle(fd,"AT+CEREG?\r", tmpbuf, 10);
	char szCi[32] = "";
	int num = sscanf(tmpbuf,"%*[^','],%*[^','],%[^','],%[^',']",
						szTac, szCi);
	if(num == 2)
	{
		if(szCi != NULL)
		{
			nvram_set("onenet_sliceID", szCi);
		}
	}
	at_handle(fd,"AT+C5GREG?\r", tmpbuf, 10);
	num = sscanf(tmpbuf,"%*[^','],%*[^','],%[^','],%[^',']",
						szTac, szCi);
	if(num == 2)
	{
		if(szCi != NULL)
		{
			nvram_set("onenet_sliceID", szCi);
		}
	}
	//if(nvram_match("enable_check_temp","1"))
		at_handle(fd,"AT+MCHIPINFO=\"temp\"\r", tmpbuf, 10);
	
	at_handle(fd,"AT+MUESTATS=\"sband\"\r", tmpbuf, 10);
	
	if(strstr(tmpbuf,"+MUESTATS:"))
	{
		int ret = sscanf(tmpbuf,"%[^','],%[^',']",omi,tmp_band);
		if(ret==2)
			delEndChar(tmp_band);

		//APP_TRACE("BAND %s\n",tmp_band);
	}
	
	at_handle(fd,"AT+MUESTATS=\"radio\"\r", tmpbuf, 10);
	int index = 0;
	clear_signal_info(0);

	if((p_rsp=strstr(tmpbuf,"\"radio\",4")) || (p_rsp=strstr(tmpbuf,"\"radio\",11"))) // LTE
	{
		char *ptr = p_rsp;
    	char *start = p_rsp;

		char tmp_rsrp[20]={0},tmp_rssi[20]={0},tmp_sinr[20]={0},tmp_rsrq[20]={0};

		while (*ptr != '\0') 
		{
	        if (*ptr == ',') 
			{
	            if (start == ptr) 
				{
	                //printf("idx %d: <empty>\n", index);
	            } 
				else 
				{
	                sprintf(buf,"%.*s",(int)(ptr - start), start);
	                switch(index)
					{
						case 2: 	strcpy(tmp_rsrp,buf);		  break;
						case 3: 	strcpy(tmp_rssi,buf);		  break;
						case 7: 	strcpy(cellid,buf);			  break;
						case 9: 	strcpy(tmp_sinr,buf);		  break;
						case 10:    strcpy(szArfcn,buf);          break;
						case 11:    strcpy(szPCI,buf);         break;
						case 12:    strcpy(tmp_rsrq,buf);        break;
					}
	            }
	            index++;
	            start = ptr + 1;
	        }
	        ptr++;
	    }
    
	     // last value
	    if (start == ptr) {
	        //printf("Value %d: <empty>\n", index);
	    } else {
	        //printf("Value %d: %.*s\n", index, (int)(ptr - start), start);
	        sprintf(buf,"%.*s",(int)(ptr - start), start);
	        
	        if(index==12)
				strcpy(tmp_rsrq,buf); 
	    }

		delEndChar(tmp_rsrq);

		f_val = atoi(tmp_rsrp);
		f_val/=10;
		sprintf(tmp_rsrp,"%.1f",f_val);
		
		f_val = atoi(tmp_rssi);
		f_val/=10;
		sprintf(tmp_rssi,"%.1f",f_val);
		
		f_val = atoi(tmp_sinr);
		f_val/=10;
		sprintf(tmp_sinr,"%.1f",f_val);
		
		f_val = atoi(tmp_rsrq);
		f_val/=10;
		sprintf(tmp_rsrq,"%.1f",f_val);
		
		if(p_rsp=strstr(tmpbuf,"\"radio\",4"))//LTE
		{
			strcpy(network,"LTE");
			strcpy(lte_rsrp,tmp_rsrp);
			strcpy(lte_rssi,tmp_rssi);
			strcpy(lte_sinr,tmp_sinr);
			strcpy(lte_rsrq,tmp_rsrq);
			set_NR_RGB_LED(atoi(lte_rsrp));
			set_signal_strength_rsrp(atoi(lte_rsrp));
			if(strlen(tmp_band)>0)
				sprintf(band,"LTE BAND %s",tmp_band);
		}
		else//SA
		{
			strcpy(network,"NR5G-SA");
			strcpy(nr5g_rsrp,tmp_rsrp);
			strcpy(nr5g_rssi,tmp_rssi);
			strcpy(nr5g_sinr,tmp_sinr);
			strcpy(nr5g_rsrq,tmp_rsrq);
			if(strlen(tmp_band)>0)
				sprintf(band,"NR N%s",tmp_band);
			
			set_NR_RGB_LED(atoi(nr5g_rsrp));
			set_signal_strength_rsrp(atoi(nr5g_rsrp));
		}
	}
	else
	{
		strcpy(network,"No Service");
		set_NR_RGB_LED(0);
	}
	
	#ifdef HAVE_DUALSIM
	if(if_bkup){
		nvram_set("bkup_Pacific_MonscPCI", szPCI);
		nvram_set("bkup_Pacific_MonscTAC", szTac);
		nvram_set("bkup_Pacific_arfcn", dl_channel);
		nvram_set("bkup_5g_rsrp", nr5g_rsrp);
		nvram_set("bkup_5grsrp", nr5g_rsrp);
		nvram_set("bkup_Pacific_arfcn", szArfcn);
		nvram_set("bkup_5grsrq", nr5g_rsrq);
		nvram_set("bkup_5gsinr", nr5g_sinr);
		nvram_set("bkup_rsrq", lte_rsrq);
		nvram_set("bkup_lte_rsrp", lte_rsrp);
		nvram_set("bkup_rsrp", lte_rsrp);
		nvram_set("bkup_rssi", lte_rssi);
		nvram_set("bkup_sinr", lte_sinr);
		nvram_set("bkup_Pacific_cell_id", cellid);
		nvram_set("bkup_network", network);
		nvram_set("bkup_band",band);
	}else
	#endif
	{
		nvram_set("Pacific_MonscPCI", szPCI);
		nvram_set("PCI", szPCI);
		nvram_set("Pacific_MonscTAC", szTac);
		nvram_set("Pacific_arfcn", dl_channel);
		nvram_set("Pacific_arfcn", szArfcn);
		nvram_set("5grsrp", nr5g_rsrp);
		nvram_set("5g_rsrp", nr5g_rsrp);
		nvram_set("5grsrq", nr5g_rsrq);
		nvram_set("5gsinr", nr5g_sinr);
		nvram_set("rsrq", lte_rsrq);
		nvram_set("lte_rsrp", lte_rsrp);
		nvram_set("rsrp", lte_rsrp);
		nvram_set("rssi", lte_rssi);
		nvram_set("sinr", lte_sinr);
		nvram_set("Pacific_cell_id", cellid);
		nvram_set("network", network);
		nvram_set("band",band);
	}
	
	return 0;
}

/*
 *  函数功能: 查询/设置 锁频、频点等相关配置
 *  参数: 串口文件描述符
*/
void check_MR880_NRFLock(int fd)
{
	char tmpbuf[4096]={0};
	char szCmdBuf[512]={0};
	char szForceBand[32]="", szMode[32]="";
	char lockCellID_en[64]="", lockEarfcn[64]="", lockPCI[64]="";

	int need_send_CFUN=0;
	int i = 0;
	int found_band = 0;
	band_tab *pband_tab=NULL;

	int is_lte_band = 0;

	#ifdef HAVE_DUALSIM
	if(if_bkup)
	{
		strcpy(szForceBand, "bkup_wan_force_band");
		strcpy(lockCellID_en, "bkup_lockCellID_en");
		strcpy(lockEarfcn, (char *)nvram_safe_get("bkup_lockEarfcn"));
		strcpy(lockPCI, (char *)nvram_safe_get("bkup_lockCellID"));//pci
	}else
	#endif
	{
		strcpy(szForceBand, "wan_force_band");
		strcpy(lockCellID_en, "lockCellID_en");
		strcpy(lockEarfcn, (char *)nvram_safe_get("lockEarfcn"));
		strcpy(lockPCI, (char *)nvram_safe_get("lockCellID"));
	}
	
	char nr_nrf_rsp[2048]={0},lte_nrf_rsp[2048]={0};

	at_handle(fd,"AT+MBAND?\r", tmpbuf, 10);

	if(nvram_match(szForceBand, "AUTO"))
	{
		//+MBAND: LTE,0
		//+MBAND: NR,0

		if(!strstr(tmpbuf,"MBAND: \"LTE\",0") && !strstr(tmpbuf,"MBAND: LTE,0"))
		{
			at_handle(fd,"AT+MBAND=\"LTE\",0\r", tmpbuf, 10);
			need_send_CFUN = 1;
		}
		
		if(!strstr(tmpbuf,"+MBAND: \"NR\",0") || !strstr(tmpbuf,"+MBAND: NR,0"))
		{
			at_handle(fd,"AT+MBAND=\"NR\",0\r", tmpbuf, 10);
			need_send_CFUN = 1;
		}
	}
	else
	{
		i = 0;
		found_band = 0;
		pband_tab = NR_band_MR880;
			
		while(pband_tab[i].band_nv_name)
		{
			if(nvram_match(szForceBand, pband_tab[i].band_nv_name))
			{
				sprintf(szCmdBuf, "AT+MBAND=\"NR\",%d\r",pband_tab[i].band);
				found_band = 1;
				need_send_CFUN = 1;
				break;
			}
			i++;
		}

		if(!found_band)
		{
			i = 0;
			pband_tab = LTE_band_MR880;
			while(pband_tab[i].band_nv_name)
			{
				if(nvram_match(szForceBand, pband_tab[i].band_nv_name))
				{
					sprintf(szCmdBuf, "AT+MBAND=\"LTE\",%d\r",pband_tab[i].band);
					need_send_CFUN = 1;
					is_lte_band = 1;
					break;
				}
				i++;
			}
		}

		if(strlen(szCmdBuf) > 0)
		{
			at_handle(fd, szCmdBuf, tmpbuf, 2);
			memset(szCmdBuf,0,sizeof(szCmdBuf));
		}
		
		if(nvram_match(lockCellID_en, "1"))
		{
			i = 0;
			found_band = 0;
			pband_tab = NR_band_MR880;

			if(strlen(lockPCI)>0 && strlen(lockEarfcn)>0)
			{
				//AT+MLOCKFREQ=<mode>[,<earfcn>,[<pci>]
				//mode 0 unlock, 1 lock,2 earfcn
				at_handle(fd,"AT+MLOCKFREQ?\r", tmpbuf, 10);
				if(is_lte_band)
					sprintf(szCmdBuf, "AT+MLOCKFREQ=\"LTE\",1,%s,%s,%s\r",lockEarfcn,lockPCI,nvram_default_get("scs", "1"));
				else
					sprintf(szCmdBuf, "AT+MLOCKFREQ=\"NR\",1,%s,%s,%s\r",lockEarfcn,lockPCI,nvram_default_get("scs", "1"));
				
				need_send_CFUN = 1;
			}
		}
	}

	if(need_send_CFUN)
	{
		at_handle(fd,"AT+CFUN=0\r", tmpbuf, 15);
		sleep(3);

		if(strlen(szCmdBuf) > 0)
		{
			at_handle(fd, szCmdBuf, tmpbuf, 2);
			memset(szCmdBuf,0,sizeof(szCmdBuf));
		}
		
		at_handle(fd,"AT+CFUN=1\r", tmpbuf, 15);
		sleep(2);
	}

	at_handle(fd,"AT+MBAND?\r", tmpbuf, 10);
	at_handle(fd,"AT+MLOCKFREQ?\r", tmpbuf, 10);
}




