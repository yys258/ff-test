#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>
#include <bcmnvram.h>
#include <utils.h>
#include <shutils.h>

#include "common.h"

web_config_t web_config;

struct callout *pcallout=NULL;

typedef struct modbus_arg {
	int protocol;
	int chaid;
}modbus_arg_t;

void *modbus_master_hander(void *arg)
{
	modbus_arg_t *modbus_args = (modbus_arg_t *)arg;
	modbus_arg_t modbus_args1;
	modbus_args1.protocol = modbus_args->protocol;
	modbus_args1.chaid = modbus_args->chaid;
	while (1) {
		modbus_master_proc(modbus_args1.protocol, modbus_args1.chaid);
		
		//APP_TRACE("modbus_master_hander:exit");
		sleep(3);
	}
}

pthread_t ModbusTaskId = -1;
pthread_t P101TaskId = -1;

#define MAXCHANNEL 8


void acqsvr_process(web_config_t web_config)
{
	if (ModbusTaskId>0) {
		pthread_cancel(ModbusTaskId);
	}
	char acqsvr_en[32]="";
	sprintf(acqsvr_en, "acqsvr_en");
	if(nvram_match(acqsvr_en,"0")) {
		return ;
	}
	switch (web_config.acq_protocol) 
	{
		case ACQ_PROTOCOL_NONE:
		{
			
			  int proto = atoi(get_nvram_param("portsel"));
			APP_TRACE("[%s](%d)mode=%d", __func__, __LINE__,proto);

			    if(proto == 1) {
				Rtu2tcp_client_proc();
			    } else {
			    	Rtu2Tcp_proc();
			    }
			break;
		}
		case ACQ_PROTOCOL_MODBUS_RTU:
		case ACQ_PROTOCOL_MODBUS_ASCII:
		case ACQ_PROTOCOL_MODBUS_TCP:
		{
			APP_TRACE("Start modbus master!!!");
			modbus_arg_t arg;
			arg.protocol = web_config.acq_protocol;
			modbus_master_hander(&arg);
			//modbus_master_proc(web_config.acq_protocol, web_config.chnid);
			/*ret = pthread_create(&ModbusTaskId, NULL, modbus_master_hander, &arg);
			if (ret != 0) {
			            APP_TRACE("create collection_modbus_data_hander fail.\n");
			}*/
			break;
		}

	}
}

void datasvr_process(web_config_t web_config)
{
	APP_TRACE("[%s--%d]", __func__, __LINE__);
	switch (web_config.data_protocol) {
		case DATA_PROTOCOL_NONE:
		{
			while(1) {
				sleep(5);
			}
			break;
		}
		case DATA_PROTOCOL_MODBUS_RTU:
		case DATA_PROTOCOL_MODBUS_ASCII:
		case DATA_PROTOCOL_MODBUS_TCP:
		{
			APP_TRACE("Start Modbus Slave");
			if(web_config.data_protocol == DATA_PROTOCOL_MODBUS_TCP) {
				modbus_main("tcp");
			}else if(web_config.data_protocol == DATA_PROTOCOL_MODBUS_RTU)
				modbus_main("rtu");
			else if(web_config.data_protocol == DATA_PROTOCOL_MODBUS_ASCII)
				modbus_main("ascii");
			break;
		}
	}
}

int main(int argc, char *argv[])
{
	char work_mode = 2;
	while (1) {	
		get_webconf(&web_config);
		if(work_mode == 1){
			acqsvr_process(web_config);
		}else if(work_mode == 2){
			datasvr_process(web_config);
		}
		sleep(15);
	}

	return 0;
}

