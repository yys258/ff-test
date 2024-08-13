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
//for socket
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
//buffalo add 20070423
#include <netinet/tcp.h>
#include<pthread.h>
//buffalo end
//for webconf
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

#include "../common.h"
#include "../list.h"
#include "open62541.h"
#include "log.h"

extern struct list_head dev_list[CHNNUM];

UA_Boolean running = true;
UA_Server *g_server=NULL;
UA_Boolean opcsvrinit = false;

extern struct list_head plc_list;

static void stopHandler(int sig)
{
    UA_LOG_INFO(UA_Log_Stdout,UA_LOGCATEGORY_USERLAND,"received ctrl c");
    running = false;
}

static void ReadCallBack(UA_Server* server,const UA_NodeId* sessionId, void * sessionContext,
                              const UA_NodeId* nodeid, void * nodeContext,const UA_NumericRange* range,  UA_DataValue * data) {
   		//APP_TRACE("ReadCallBack %s, data->status=%d\n ", nodeid->identifier.string.data, data->status);
		
}

static void WriteCallBack(UA_Server* server,
                           const UA_NodeId* sessionId, void * sessionContext,const UA_NodeId* nodeId, void * nodeContext,
                           const UA_NumericRange* range,  UA_DataValue * data) {

		unsigned char *p =data->value.data;
 		//APP_TRACE("len:%d, value:%02x %02x %02x %02x\n", data->value.arrayLength, p[0], p[1], p[2], p[3]);
}

void Opc_set_data(char *name, unsigned char *data, int datalen, unsigned char type)
{
	char value[256]="";
	
	if(type==UA_TYPES_BOOLEAN) {
		sprintf(value,"%d", data[0]);
	}else if(type==UA_TYPES_SBYTE) {
		sprintf(value,"%d", data[0]);
	}else if(type==UA_TYPES_INT16) {
		UA_Int16 dataval;
		memcpy(&dataval, data, 2);
		sprintf(value,"%d", dataval);
	}else if(type==UA_TYPES_UINT16) {
		UA_UInt16 dataval;
		memcpy(&dataval, data, 2);
		sprintf(value,"%d", dataval);
	}else if(type==UA_TYPES_INT32) {
		UA_Int32 dataval;
		memcpy(&dataval, data, 4);
		sprintf(value,"%d", dataval);
	}else if(type==UA_TYPES_UINT32) {
		UA_UInt32 dataval;
		memcpy(&dataval, data, 4);
		sprintf(value,"%d", dataval);
	}else if(type==UA_TYPES_FLOAT) {
		UA_UInt32 dataval;
		memcpy(&dataval, data, 4);
		float *f = &dataval;
		float flt = *f;
		sprintf(value,"%f", flt);
		
	}
	else if(type==UA_TYPES_INT64) {
		UA_Int64 dataval;
		unsigned  char tmp[8]="";
		SMTGW_APP_DUMP_BUFFER(8, data);
		common_byte_order_switch_bystr(data, tmp, 8,"ABCDEFGH");
		memcpy(&dataval, tmp, 8);
		sprintf(value,"%d", dataval);
	}
	else if(type==UA_TYPES_DOUBLE) {
		UA_Double dataval;
		unsigned  char tmp[8]="";
		SMTGW_APP_DUMP_BUFFER(8, data);
		common_byte_order_switch_bystr(data, tmp, 8,"ABCDEFGH");
		memcpy(&dataval, tmp, 8);
		sprintf(value,"%f", dataval);
	}
	else if(type==UA_TYPES_STRING) {
		strncpy(value, data, datalen);
	}
	APP_TRACE("[%s](%d)set %s=%s", __func__, __LINE__, name, value);
	writelist_insert(name, value);
}


 static void addNodeVariable(UA_Server *server, unsigned char type, char *nodename, UA_NodeId parentNodeId)
{
    /*Define the attribute of the myInteger variable node*/
    UA_VariableAttributes attr = UA_VariableAttributes_default;
	
    unsigned char uatype;
    if(type==DATA_BIT) {
		uatype= UA_TYPES_BOOLEAN;
		UA_Boolean myInteger = 0;
              UA_Variant_setScalar(&attr.value,&myInteger,&UA_TYPES[uatype]);
    }
    else if(type==DATA_UINT8) {
		uatype= UA_TYPES_SBYTE;
		UA_SByte myInteger = 0;
             UA_Variant_setScalar(&attr.value,&myInteger,&UA_TYPES[uatype]);
    }
    else if(type==DATA_INT16) {
	      uatype= UA_TYPES_INT16;
	      UA_Int16 myInteger = 0;
             UA_Variant_setScalar(&attr.value,&myInteger,&UA_TYPES[uatype]);
    }
    else if(type==DATA_UINT16) {
	      uatype= UA_TYPES_UINT16;
	      UA_UInt16 myInteger = 0;
             UA_Variant_setScalar(&attr.value,&myInteger,&UA_TYPES[uatype]);
    }
    else if(type==DATA_INT32) {
	      uatype= UA_TYPES_INT32;
	      UA_Int32 myInteger = 0;
             UA_Variant_setScalar(&attr.value,&myInteger,&UA_TYPES[uatype]);
    }
    else if(type==DATA_UINT32) {
	      uatype= UA_TYPES_UINT32;
	      UA_UInt32 myInteger = 0;
             UA_Variant_setScalar(&attr.value,&myInteger,&UA_TYPES[uatype]);
    }
   else if(type==DATA_INT_64) {
	      uatype= UA_TYPES_INT64;
	      UA_Int64 myInteger = 0;
             UA_Variant_setScalar(&attr.value,&myInteger,&UA_TYPES[uatype]);
    }
    else if(type==DATA_FLOAT) {
		uatype= UA_TYPES_FLOAT;
	      UA_Float myFloat = 0.0;
             UA_Variant_setScalar(&attr.value,&myFloat,&UA_TYPES[uatype]);
    }
   else if(type==DATA_FLOAT_64) {
		uatype= UA_TYPES_DOUBLE;
	      UA_Double myFloat = 0.0;
             UA_Variant_setScalar(&attr.value,&myFloat,&UA_TYPES[uatype]);
    }
		
    else if(type==DATA_STRING) {
		//uatype= UA_TYPES_LOCALIZEDTEXT;
		//UA_LocalizedText mystr = UA_LOCALIZEDTEXT((char*)"", "");
		UA_String mystr = UA_STRING("test");
		uatype= UA_TYPES_STRING;
             UA_Variant_setScalar(&attr.value,&mystr,&UA_TYPES[uatype]);
    }
	
    attr.description = UA_LOCALIZEDTEXT("en-US",nodename);
    attr.displayName = UA_LOCALIZEDTEXT("en-US",nodename);
    attr.dataType = UA_TYPES[uatype].typeId;
    attr.accessLevel = UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE;

    /*Add the variable node to the information model*/
    UA_NodeId myIntegerNodeId = UA_NODEID_STRING(1,nodename);
    UA_QualifiedName myIntegerName = UA_QUALIFIEDNAME(1,nodename);
   // UA_NodeId parentNodeId = UA_NODEID_NUMERIC(0,UA_NS0ID_OBJECTSFOLDER);
    UA_NodeId parentReferenceNodeId = UA_NODEID_NUMERIC(0,UA_NS0ID_ORGANIZES);
    UA_Server_addVariableNode(server,myIntegerNodeId,parentNodeId,\
                              parentReferenceNodeId,myIntegerName,\
                              UA_NODEID_NUMERIC(0,UA_NS0ID_BASEDATAVARIABLETYPE),\
                              attr,NULL,NULL);

   UA_ValueCallback callback ;
   callback.onRead = ReadCallBack;
   callback.onWrite = WriteCallBack;

    UA_Server_setVariableNode_valueCallback(server, myIntegerNodeId, callback);
 
}

UA_StatusCode
writeWithWriteValue_invalid(UA_Server *server, const UA_NodeId *nodeId,
                  const UA_AttributeId attributeId,
                  const UA_DataType *attr_type,
                  const void *attr) {
    UA_LOCK_ASSERT(server->serviceMutex, 1);
    UA_WriteValue wvalue;
    UA_WriteValue_init(&wvalue);
    wvalue.nodeId = *nodeId;
    wvalue.attributeId = attributeId;
    wvalue.value.hasValue = true;
    SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
    if(attr_type == &UA_TYPES[UA_TYPES_VARIANT]) {
        wvalue.value.value = *(const UA_Variant*)attr;
		SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	//wvalue.value.status = UA_STATUSCODE_BADUNEXPECTEDERROR;
	wvalue.value.status = 0x80000000;
	wvalue.value.hasStatus=true;
	wvalue.value.hasValue=false;
    } else if(attr_type == &UA_TYPES[UA_TYPES_DATAVALUE]) {
        wvalue.value = *(const UA_DataValue*)attr;
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)status:%d", __func__, __LINE__,wvalue.value.status);
    } else {
        /* hacked cast. the target WriteValue is used as const anyway */
        UA_Variant_setScalar(&wvalue.value.value,
                             (void*)(uintptr_t)attr, attr_type);
    }

	
    SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)status:%d", __func__, __LINE__,wvalue.value.status);
    return writeAttribute(server, &wvalue);
}

/* Convenience function to be wrapped into inline functions */
UA_StatusCode
__UA_Server_write_invalid(UA_Server *server, const UA_NodeId *nodeId,
                  const UA_AttributeId attributeId,
                  const UA_DataType *attr_type,
                  const void *attr) {
    UA_LOCK(server->serviceMutex);
    UA_StatusCode retval = writeWithWriteValue_invalid(server, nodeId, attributeId, attr_type, attr);
    UA_UNLOCK(server->serviceMutex);
    return retval;
}


static UA_INLINE UA_THREADSAFE UA_StatusCode
UA_Server_writeValue_invalid(UA_Server *server, const UA_NodeId nodeId,
                     const UA_Variant value) {
    return __UA_Server_write_invalid(server, &nodeId, UA_ATTRIBUTEID_VALUE,
                             &UA_TYPES[UA_TYPES_VARIANT], &value);
}

void opc_ua_data_set_null(plc_data_node_t *elm)
{
 	int i = 0;
	unsigned char type = elm->datatype;
	unsigned char uatype;

	if(g_server==NULL) return;
	if(!opcsvrinit) return;
	int bitidx = get_regst_address(elm->startaddr, 0);
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s][%s][%d]---------\n",__FILE__,__FUNCTION__,__LINE__);

	 if(type==DATA_STRING) {
	 	UA_Variant value;
		UA_Variant_init(&value);
		
		SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s][%s][%d]---------\n",__FILE__,__FUNCTION__,__LINE__);
		
		char nodename[64]="";
		sprintf(nodename, "%s", elm->portid);
		UA_NodeId currentNodeId = UA_NODEID_STRING(1, nodename);
		UA_Variant_clear(&value);
		UA_Server_writeValue_invalid(g_server, currentNodeId, value);
	       return;   
	 }		
	 
	for(i=0;i<elm->cnt;i++) {
		char nodename[64]="";
		if(elm->cnt==1) {
			sprintf(nodename, "%s", elm->portid);
		}else {
			sprintf(nodename, "%s%d", elm->portid, i+1);
		}

		UA_Variant value;
		UA_Variant_init(&value);
		UA_Variant_clear(&value);
		//UA_Variant_delete(&value);
		
		UA_NodeId currentNodeId = UA_NODEID_STRING(1, nodename);
		UA_Server_writeValue_invalid(g_server, currentNodeId, value);
	}
 }

void opc_ua_data_set_v25(plc_data_node_t *elm)
 {
 	int i = 0;
	unsigned char type = elm->datatype;
	unsigned char uatype;

	if(g_server==NULL) return;
	if(!opcsvrinit) return;
	int bitidx = get_regst_address(elm->startaddr, 0);
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s][%s][%d]---------\n",__FILE__,__FUNCTION__,__LINE__);

	 if(type==DATA_STRING) {
	 	UA_Variant value;
		UA_Variant_init(&value);
		uatype= UA_TYPES_STRING;
		SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s][%s][%d]---------\n",__FILE__,__FUNCTION__,__LINE__);
		UA_String myString = UA_STRING(elm->databuf);
		UA_Variant_setScalar(&value, &myString, &UA_TYPES[uatype]);
		char nodename[64]="";
		sprintf(nodename, "%s", elm->portid);
		UA_NodeId currentNodeId = UA_NODEID_STRING(1, nodename);
		UA_Server_writeValue(g_server, currentNodeId, value);
	       return;   
	 }		
	 
	for(i=0;i<elm->cnt;i++) {
		char nodename[64]="";
		if(elm->cnt==1) {
			sprintf(nodename, "%s", elm->portid);
		}else {
			sprintf(nodename, "%s%d", elm->portid, i+1);
		}

		UA_Variant value;
		UA_Variant_init(&value);
		
		
		if(type==DATA_BIT) {
			uatype= UA_TYPES_BOOLEAN;
			UA_Boolean myInteger = 0;
			if(elm->cnt==1) {
				myInteger = elm->databuf[0];
			}else {
				myInteger = get_bit(elm->databuf, i+bitidx);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"bitidx=%d, ch=%d", bitidx, myInteger);
			}

			 UA_Variant_setScalar(&value,&myInteger,&UA_TYPES[uatype]);
			
		}
		else if(type==DATA_UINT8) {
			uatype= UA_TYPES_SBYTE;
			UA_SByte myInteger = 0;
			myInteger = elm->databuf[i];
		         UA_Variant_setScalar(&value,&myInteger,&UA_TYPES[uatype]);
		}
		else if(type==DATA_INT16) {
		      uatype= UA_TYPES_INT16;
		      UA_Int16 myInteger = 0;
			UA_Int16  dataval = 0;
			memcpy(&dataval, &elm->databuf[i*2], 2);
			myInteger = htons(dataval);
		         UA_Variant_setScalar(&value,&myInteger,&UA_TYPES[uatype]);
		}
		else if(type==DATA_UINT16) {
		      uatype= UA_TYPES_UINT16;
		      UA_UInt16 myInteger = 0;
			UA_UInt16  dataval = 0;
			memcpy(&dataval, &elm->databuf[i*2], 2);
			myInteger = htons(dataval);
		         UA_Variant_setScalar(&value,&myInteger,&UA_TYPES[uatype]);
		}
		else if(type==DATA_INT32) {
		      uatype= UA_TYPES_INT32;
		      UA_Int32 myInteger = 0;
		      UA_Int32  dataval = 0;
			memcpy(&dataval, &elm->databuf[i*4], 4);
			myInteger = htonl(dataval);
		         UA_Variant_setScalar(&value,&myInteger,&UA_TYPES[uatype]);
		}
		else if(type==DATA_UINT32) {
		      uatype= UA_TYPES_UINT32;
		      UA_UInt32 myInteger = 0;
			UA_UInt32  dataval = 0;
			memcpy(&dataval, &elm->databuf[i*4], 4);
			myInteger = htonl(dataval);
		         UA_Variant_setScalar(&value,&myInteger,&UA_TYPES[uatype]);
		}
		else if(type==DATA_FLOAT) {
			uatype= UA_TYPES_FLOAT;
		       UA_Float myFloat = 0.0;
			long int dataval = 0;
			memcpy(&dataval, &elm->databuf[i*4], 4);
			dataval= htonl(dataval);
			float *tmpf = &dataval;
			myFloat = *tmpf;
		         UA_Variant_setScalar(&value,&myFloat,&UA_TYPES[uatype]);
		}
		else if(type==DATA_INT_64) {
			uatype= UA_TYPES_INT64;
			UA_Int64 d = 0.0;
			unsigned char tmp[8]="";
			common_byte_order_switch_bystr( &elm->databuf[i*8], tmp, 8,"HGFEDCBA");
			memcpy(&d, tmp, 8);
			UA_Variant_setScalar(&value,&d,&UA_TYPES[uatype]);
		}
		else if(type==DATA_FLOAT_64) {
			uatype= UA_TYPES_DOUBLE;
			UA_Double d = 0.0;
			unsigned char tmp[8]="";
			memcpy(tmp, &elm->databuf[i*8], 8);
			memcpy(&d, tmp, 8);
			UA_Variant_setScalar(&value,&d,&UA_TYPES[uatype]);
		}
		
		UA_NodeId currentNodeId = UA_NODEID_STRING(1, nodename);
		UA_Server_writeValue(g_server, currentNodeId, value);
	}
}


int opc_ua_svr_init_v25(UA_Server *server)
{
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;

	UA_NodeId gatewayid; /* get the nodeid assigned by the server */
	UA_ObjectAttributes classAttr = UA_ObjectAttributes_default;
	classAttr.displayName = UA_LOCALIZEDTEXT("en-US", "GateWay ");
	UA_Server_addObjectNode(server, UA_NODEID_NULL,
	                        UA_NODEID_NUMERIC(0, UA_NS0ID_OBJECTSFOLDER),
	                        UA_NODEID_NUMERIC(0, UA_NS0ID_ORGANIZES),
	                        UA_QUALIFIEDNAME(1, "GateWay"), UA_NODEID_NUMERIC(0, UA_NS0ID_BASEOBJECTTYPE),
	                        classAttr, NULL, &gatewayid);

	list_for_each_safe(p_list, p_q, &plc_list) {
		p_elm = list_entry(p_list, plc_t, chn_node);
		plc_data_node_t *elm;
		struct list_head *list;
		struct list_head *q;

		while(!p_elm->state) {
			sleep(1);
			SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s]wait ...", __func__);
		}
		char chnstr[24]="";
		int chn = p_elm->chn;

		if(chn<6) {
			sprintf(chnstr, "COM%d", chn);
		}else {
		 	sprintf(chnstr, "ETH%d", chn-6);
		}

		if(p_elm->devtyp==PLC_OPC_UA) {
			opcua_t *opc = (opcua_t *)p_elm->pa;
			while(!opc->initok) {
				SMTGW_LOG(LOG_LEVEL_NORMAL, "wait opc ua init OK------");
				sleep(1);
			}
		}

		 UA_NodeId chnid;
    		 UA_ObjectAttributes chnAttr = UA_ObjectAttributes_default;
    		 chnAttr.displayName = UA_LOCALIZEDTEXT("en-US", chnstr);
                UA_Server_addObjectNode(server, UA_NODEID_NULL,
                            gatewayid,
                            UA_NODEID_NUMERIC(0, UA_NS0ID_ORGANIZES),
                            UA_QUALIFIEDNAME(1, chnstr), UA_NODEID_NUMERIC(0, UA_NS0ID_BASEOBJECTTYPE),
                            chnAttr, NULL, &chnid);
		

		list_for_each_safe(list, q, &p_elm->plc_data_list) {
			elm = list_entry(list, plc_data_node_t, node);
			if(elm->rdwr == 2) continue;
			char nodename[64]="";
			if(elm->cnt==1) {
				sprintf(nodename, "%s", elm->portid);
				SMTGW_LOG(LOG_LEVEL_NORMAL, "[%s](%d)type:%d", __func__, __LINE__,elm->datatype);
				addNodeVariable(server, elm->datatype, nodename, chnid);
			}else {
				if(elm->datatype==DATA_STRING) {
					sprintf(nodename, "%s", elm->portid);
					addNodeVariable(server, elm->datatype, nodename, chnid);
				}else {
					int j;
					for(j=0;j<elm->cnt;j++) {
						sprintf(nodename, "%s%d", elm->portid,j+1);
						addNodeVariable(server, elm->datatype, nodename, chnid);
					}
				}
			}
			
			
		}
	}

	opcsvrinit = 1;

}


int opc_ua_svr_proc(unsigned short port)
{
   // signal(SIGINT, stopHandler);
   // signal(SIGTERM, stopHandler);
    UA_Server *server = UA_Server_new();
    g_server = server;
    //UA_ServerConfig_setDefault(UA_Server_getConfig(server));

    SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d):use tcp port:%d", __func__, __LINE__, port);
    UA_ServerConfig_setMinimal(UA_Server_getConfig(server), port, NULL);

    opc_ua_svr_init_v25(server);
    
    UA_StatusCode retval = UA_Server_run(g_server, &running);
    
    UA_Server_delete(g_server);
    
    return retval == UA_STATUSCODE_GOOD ? EXIT_SUCCESS : EXIT_FAILURE;
}

void *opc_ua_svr_hander(void *arg)
{
	ct_t *ct  = (ct_t *)arg;
	int chn = ct->idx+1;
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s]svrchn%d enable", __func__, chn);
	char opcport[12]="";
	sprintf(opcport, "opcport%d", chn);
	int port = atoi(nvram_default_get(opcport,"4840"));
	while (1) {
		opc_ua_svr_proc(port);
		sleep(3);
	}
}

