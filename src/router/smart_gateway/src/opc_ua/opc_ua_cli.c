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
#include <ctype.h>

#include <openssl/x509.h>
#include <openssl/bio.h>

#include "../common.h"
#include "../list.h"
#include "open62541.h"
#include "log.h"

#define MODE_RDWR 0
#define MODE_WRONLY 1
#define MODE_RECONNECT 2

#define  OPCUA_BUF_LEN 1000*1024

typedef struct opc_ua_s{
	struct list_head node;
	UA_NodeId nodeid;
	char dataname[256];
	char portid[DATA_ID_LEN];
	unsigned char identifierType;
	UA_UInt16 nsIndex;
	UA_Client *client;
	UA_UInt16 type;
}opc_ua_t;

typedef struct _ua_security_s{
	char scy_policy[32];			/* security mode None,Basic128Rsa15,Basci256...*/
	char* certificate_name;			/* client certificate nvram name */
	char* privateKey_name;			/* client private Key nvram name */
	char* server_certificate_name;	/* server certificate nvram name */
	char* username;
	char* passwd;
	UA_MessageSecurityMode securityMode;
}ua_security_t;


unsigned char connectonetimes = 0;

char * nvrambuf;
int nvbufidx = 0;
int nvcnt = 0;

static UA_INLINE UA_ByteString loadFile(const char *const path) 
{
    UA_ByteString fileContents = UA_STRING_NULL;

    /* Open the file */
    FILE *fp = fopen(path, "rb");
    if(!fp) {
        errno = 0; /* We read errno also from the tcp layer... */
        return fileContents;
    }

    /* Get the file length, allocate the data and read */
    fseek(fp, 0, SEEK_END);
    fileContents.length = (size_t)ftell(fp);
    fileContents.data = (UA_Byte *)UA_malloc(fileContents.length * sizeof(UA_Byte));
    if(fileContents.data) {
        fseek(fp, 0, SEEK_SET);
        size_t read = fread(fileContents.data, sizeof(UA_Byte), fileContents.length, fp);
        if(read != fileContents.length)
            UA_ByteString_clear(&fileContents);
    } else {
        fileContents.length = 0;
    }
    fclose(fp);

    return fileContents;
}

UA_ByteString loadNvramFile(const char *const path) 
{
    UA_ByteString fileContents = UA_STRING_NULL;
    const char* fp_hex =  nvram_safe_get(path);
    if(!fp_hex) {
        errno = 0; /* We read errno also from the tcp layer... */
        SMTGW_LOG(LOG_LEVEL_ERR,"no file name %s\n",path);
        return fileContents;
    }

    fileContents.length = strlen(fp_hex)/2;
    fileContents.data = (UA_Byte *)UA_malloc(fileContents.length * sizeof(UA_Byte));
    if(fileContents.data) {
	 int i = 0;
        for( i = 0;i<fileContents.length;i++){
            fileContents.data[i] = prvucMBCHAR2BIN(fp_hex[2*i])*0x10 +prvucMBCHAR2BIN(fp_hex[2*i+1]);
        }
    } else {
        fileContents.length = 0;
    }
    return fileContents;
}

char* read_x509_uri(UA_ByteString* file){
    char* lpCertData = file->data;
    int ulDataLen = file->length;
    X509 *m_pX509;
    m_pX509 = d2i_X509(NULL, (unsigned char const **)&lpCertData, ulDataLen);

    if (m_pX509 == NULL) 
    {
        DLOG(LOG_LEVEL_ERR,"read x509 err\n");
        return NULL;
    }

    BIO *mem = BIO_new(BIO_s_mem());
//#if !defined(HAVE_FF625330001260A5) && !defined(HAVE_FF27202011244GQL) && !defined(HAVE_FF6251100140476E)
#if 0
    X509V3_extensions_print(mem, "X509v3 extensions",X509_get0_extensions(m_pX509), X509_FLAG_COMPAT, 8);
#endif

     X509_print(mem,m_pX509);/* Full x509 msg */
     BUF_MEM *bptr;
     BIO_get_mem_ptr(mem, &bptr);
     BIO_set_close(mem, BIO_NOCLOSE); /* BIO_free() 不释放BUF_MEM结构 */
     BIO_free(mem);

    char*head = strstr(bptr->data,"URI:");
    if(head == NULL){
        BUF_MEM_free(bptr);
        return NULL;
    }

    int lim = strlen(bptr->data);
    int i = 0;
    while(head[i]!='\n'&&head[i]!='\r'&&head[i]!=','&&i<lim)
        i++;

    int uri_len = i-4;

    char*uri = malloc(uri_len+ 1);
    memcpy(uri,head + 4,uri_len);
	BUF_MEM_free(bptr);
    uri[uri_len]='\0';
    return uri;
}


int opc_ua_get_connect_state(UA_Client * client)
{
	UA_SecureChannelState  channelState;	
	UA_SessionState  sessionState;
	UA_StatusCode  connectStatus;
	if(client==NULL) {
		SMTGW_LOG(LOG_LEVEL_ERR,"opc ua connect  NULL");
		return 1;
	}
	
	UA_Client_getState(client, &channelState, &sessionState, &connectStatus);
	//APP_TRACE("[%s](%d)UA_StatusCode=%d, sessionState=%d, channelState:%d", __func__, __LINE__, connectStatus, sessionState, channelState);
	if(connectStatus==UA_STATUSCODE_GOOD&&sessionState==UA_SESSIONSTATE_ACTIVATED&&channelState==UA_SECURECHANNELSTATE_OPEN) {
		return UA_STATUSCODE_GOOD;
	}
	else {
		//APP_TRACE("opc ua connect status err");
		return 1;
	}
}

void opc_ua_get_node_value_v25(plc_dev_node_t *dev_elm, opc_ua_t *n, plc_t *plcchn, char *linkaddr)
{
	UA_Variant value;
	UA_Variant_init(&value);
	UA_StatusCode retval ;
	unsigned char uatype;

	int chn = plcchn->chn;

	tcp_dev_node_t *tp = (tcp_dev_node_t *)dev_elm->pa;

	UA_Client *client = (UA_Client *)tp->pa;

	char tmpname[128]="";
	strcpy(tmpname, n->dataname);
	opc_ua_have_special_char_back(tmpname);
	
	if(n->identifierType==UA_NODEIDTYPE_NUMERIC) {
		retval = UA_Client_readValueAttribute(client, n->nodeid, &value);
	}else if(n->identifierType==UA_NODEIDTYPE_STRING) {
		UA_NodeId testvar = UA_NODEID_STRING(n->nsIndex,tmpname);
		retval = UA_Client_readValueAttribute(client, testvar, &value);
		if(retval==UA_STATUSCODE_BADCONNECTIONCLOSED) {
			SMTGW_LOG(LOG_LEVEL_ERR,"recv UA_STATUSCODE_BADCONNECTIONCLOSED");
			exit(0);
		}
	}else {
		SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
		return;
	}
 
    if(retval == UA_STATUSCODE_GOOD) {
        unsigned char  *p = (unsigned char  *)value.data;
		if(!p) {
			SMTGW_LOG(LOG_LEVEL_ERR,"%s null\n", n->dataname);
			//return;
		}else {
			uatype = value.type->typeIndex;
			n->type = uatype;
			
			SMTGW_LOG(LOG_LEVEL_DEBUG,"==========>[%s]type:%d\n",n->dataname, uatype);
			unsigned char type;
			unsigned char tmp[255]="";
			unsigned char f = 0;
			if(uatype==UA_TYPES_BOOLEAN) {
				type = DATA_BIT;
				tmp[0] = p[0];
				f = 1;
			
			}
			else if(uatype==UA_TYPES_BYTE) {
				type = DATA_UINT8;
				tmp[0] = p[0];
				f = 1;
			}
			else if(uatype==UA_TYPES_UINT16||uatype==UA_TYPES_INT16) {
				if(uatype==UA_TYPES_UINT16)
					type = DATA_UINT16;
				else
					type = DATA_INT16;
#ifdef HAVE_QCA9531
				memcpy(tmp,p,2);
#else
				tmp[0] = p[1];
				tmp[1] = p[0];
#endif
				f = 1;
			}
			
			else if(uatype==UA_TYPES_UINT32||uatype==UA_TYPES_INT32||uatype==UA_TYPES_FLOAT) {
				if(uatype==UA_TYPES_UINT32)
					type = DATA_UINT32;
				else if(uatype==UA_TYPES_INT32)
					type = DATA_INT32;
				else
					type = DATA_FLOAT;
#ifdef HAVE_QCA9531
				memcpy(tmp,p,4);
#else
				tmp[0] = p[3];
				tmp[1] = p[2];
				tmp[2] = p[1];
				tmp[3] = p[0];
#endif
				f=1;
			}
			else if(uatype==UA_TYPES_DOUBLE) {
				type = DATA_FLOAT_64;
				SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, 8, p);

				memcpy(tmp, p,8);
				f=1;
			}

			else if(uatype==UA_TYPES_STRING) {
#if 1			
				type = DATA_STRING;
				if(!UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_STRING])) {
					return;
				}
				if(value.data!=NULL) {
					 if(value.type->typeIndex==UA_TYPES_STRING) {
						SMTGW_LOG(LOG_LEVEL_DEBUG,"arrayLength:%d, arrayDimensionsSize:%d\n", value.arrayLength, value.arrayDimensionsSize);
						
						UA_String *str = (UA_String *)value.data;
						SMTGW_LOG(LOG_LEVEL_DEBUG,"str->len:%d", str->length);
						if((str->length>0)&&(str->length<sizeof(tmp))) {
							SMTGW_LOG(LOG_LEVEL_DEBUG,"str:%s",str->data);
							strncpy(tmp,str->data, str->length);
							f = 1;
						}
						
					}
				}
#endif
				
			}else if(uatype==UA_TYPES_DATETIME) {
				UA_DateTime raw_date = *(UA_DateTime *)value.data;
				UA_DateTimeStruct dts = UA_DateTime_toStruct(raw_date);
				type = DATA_STRING;
				sprintf(tmp, "%04u-%02u-%02u %02u:%02u:%02u.%03u", dts.year, dts.month, dts.day, dts.hour, dts.min, dts.sec, dts.milliSec);
				f =1;
				
			}
			
			if(f) {
				int len = LibGetLenByAddressType(type);
				if(type == DATA_STRING) {
					len = strlen(tmp);
					if(len>64) len=64;
				}
				SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)linkaddr:%s, name:%s", __func__, __LINE__, linkaddr, n->portid);
				opcua_t *opc = (opcua_t *)plcchn->pa;
				opc->tmptype = type;
				plc_mgmt_datanode_set(plcchn,linkaddr, "0", n->portid, tmp, len);
				
			}

		}

    }
    else if(retval ==UA_STATUSCODE_BADCONNECTIONCLOSED){
		SMTGW_LOG(LOG_LEVEL_ERR,"UA_STATUSCODE_BADCONNECTIONCLOSED");
		
		
   }else {
		//APP_TRACE("[%s](%d)retval:%d", __func__, __LINE__, retval);
   }
  
}


int opc_ua_get_node_type(UA_Client *client, opc_ua_t *n, int chn, char *linkaddr)
{
	UA_Variant value;
	UA_Variant_init(&value);
	UA_StatusCode retval ;
	unsigned char uatype;
	if(n->identifierType==UA_NODEIDTYPE_NUMERIC) {
		retval = UA_Client_readValueAttribute(client, n->nodeid, &value);
		SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	}else if(n->identifierType==UA_NODEIDTYPE_STRING) {
		UA_NodeId testvar = UA_NODEID_STRING(n->nsIndex,n->dataname);
		SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
		retval = UA_Client_readValueAttribute(client, testvar, &value);
	}else {
		SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
		return DATA_MAX;
	}
 
    if(retval == UA_STATUSCODE_GOOD) {
        unsigned char  *p = (unsigned char  *)value.data;
		if(!p) {
			SMTGW_LOG(LOG_LEVEL_ERR,"%s null\n", n->dataname);
			//return;
		}else {
			uatype = value.type->typeIndex;
			n->type = uatype;
			
			//APP_TRACE("==========>[%s]type:%d, %02x %02x %02x %02x\n",n->dataname, uatype, p[0], p[1], p[2], p[3]);
			SMTGW_LOG(LOG_LEVEL_NORMAL,"==========>[%s]type:%d\n",n->dataname, uatype);
			unsigned char type = DATA_UINT16;
			unsigned char tmp[8]="";
			unsigned char f = 0;
			if(uatype==UA_TYPES_BOOLEAN) {
				type = DATA_BIT;
				f = 1;
			}
			else if(uatype==UA_TYPES_BYTE) {
				type = DATA_UINT8;
				f = 1;
			}
			else if(uatype==UA_TYPES_UINT16) {
				type = DATA_UINT16;
				f = 1;
			}
			else if(uatype==UA_TYPES_INT16) {
				type = DATA_INT16;
				f = 1;
			}
			else if(uatype==UA_TYPES_UINT32) {
				type = DATA_UINT32;
				f = 1;
			}	
			else if(uatype==UA_TYPES_INT32) {
				type = DATA_INT32;
				f = 1;
			}
			else if(uatype==UA_TYPES_FLOAT) {
				type = DATA_FLOAT;
				f = 1;
			}
			else if(uatype==UA_TYPES_STRING) {
				type = DATA_STRING;
				f = 1;
			}
			
			if(f) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)type:%d", __func__, __LINE__, type);
				return type;
			}

		}

    }
    else if(retval ==UA_STATUSCODE_BADCONNECTIONCLOSED){
		SMTGW_LOG(LOG_LEVEL_ERR,"UA_Client_delete ...");
		UA_Client_delete(client);
		client = NULL;
   }else {
		//APP_TRACE("[%s](%d)retval:%d", __func__, __LINE__, retval);
   }

   return DATA_MAX;
}


int opc_ua_set_node_value(opc_ua_t *n, int chn, char *linkaddr, char *value)
{
	unsigned char result = 1;
	
	UA_Variant *myVariant = UA_Variant_new();
	
	UA_NodeId nodeId;
	memset(&nodeId,0,sizeof(UA_NodeId));
	
	if(n->identifierType==UA_NODEIDTYPE_NUMERIC) {
		memcpy(&nodeId,&n->node,sizeof(UA_NodeId));
	}else {
		char tmpname[128]="";
		strcpy(tmpname, n->dataname);
		opc_ua_have_special_char_back(tmpname);
		//UA_NodeId testvar = UA_NODEID_STRING(n->nsIndex,tmpname);
		//nodeId = UA_NODEID_STRING(n->nsIndex,n->dataname);
		nodeId= UA_NODEID_STRING(n->nsIndex,tmpname);
		SMTGW_LOG(LOG_LEVEL_NORMAL,"Identfier:%s, n->type=%d", tmpname, n->type);
	}
	UA_StatusCode code;
	
	if(n->type==UA_TYPES_BOOLEAN||n->type==UA_TYPES_SBYTE||n->type==UA_TYPES_BYTE) {
		unsigned char ch = atoi(value);
		code = UA_Variant_setScalarCopy(myVariant, (void *)&ch, &UA_TYPES[n->type]);
	}else if(n->type==UA_TYPES_INT16||n->type==UA_TYPES_UINT16) {
		unsigned short sh = atoi(value);
		code = UA_Variant_setScalarCopy(myVariant, (void *)&sh, &UA_TYPES[n->type]);
	}else if(n->type==UA_TYPES_INT32||n->type==UA_TYPES_UINT32) {
		unsigned int in = atoi(value);
		SMTGW_LOG(LOG_LEVEL_NORMAL,"set int %08x", in);
		code = UA_Variant_setScalarCopy(myVariant, (void *)&in, &UA_TYPES[n->type]);
	}else if(n->type==UA_TYPES_FLOAT) {
		float flt = atof(value);
		code = UA_Variant_setScalarCopy(myVariant, (void *)&flt, &UA_TYPES[n->type]);
	}else if(n->type==UA_TYPES_STRING) {
		
		code = UA_Variant_setScalarCopy(myVariant, (void *)value, &UA_TYPES[n->type]);
	}
	
	
	if(code != UA_STATUSCODE_GOOD)
	{
		result = 0;
		UA_Variant_delete(myVariant);
		return result;
	}

	code=UA_Client_writeValueAttribute(n->client, nodeId, myVariant);
	if (code != UA_STATUSCODE_GOOD)
	{
		result = 0;
		UA_Variant_delete(myVariant);
		return result;
	}
	UA_Variant_delete(myVariant);
	return result;
}

int opc_ua_have_special_char(char *buf)
{
	int l = strlen(buf);
	int i = 0;
	
	while(i<l) {
		if(buf[i]==',') {
			//buf[i]='!';
			return 1;
		}
		if(buf[i]==' ') {
			//buf[i]='&';
			return 1;
		}
		if(buf[i]=='[') {
			return 1;
		}
		if(buf[i]==']') {
			return 1;
		}
		i++;
	}

	return 0;
}

int opc_ua_have_special_char_back(char *buf)
{
	int l = strlen(buf);
	int i = 0;
	
	while(i<l) {
		if(buf[i]=='!') {
			buf[i]=',';
			//return 1;
		}
		if(buf[i]=='&') {
			buf[i]=' ';
			//return 1;
		}
		if(buf[i]=='[') {
			return 1;
		}
		if(buf[i]==']') {
			return 1;
		}
		i++;
	}

	return 0;
}

int opc_ua_char_chek(unsigned char ch)
{
	if((ch>='a')&&(ch<='z')) return 1;
	if((ch>='A')&&(ch<='Z')) return 1;
	if((ch>='0')&&(ch<='9')) return 1;
	if(ch=='.') return 1;
	if(ch=='_') return 1;

	return 0;
}

int opc_ua_char_string_check(unsigned char *in, unsigned char *out)
{
	
	int i = 0,j=0;
	int len = strlen(in);
	while(i<len) {
		if(opc_ua_char_chek(in[i])) 
			out[j++]=in[i];
		i++;
	}
	
}


void opc_ua_nvram_data_add(char *linkaddr, unsigned char identifierType, UA_UInt16 nsIndex, char *name, char *browsename, unsigned char datatype)
{
	if(nvrambuf==NULL) return;
	if(nvbufidx>=OPCUA_BUF_LEN-1024) return;

	int len = strlen(name);
	
	if(len>256) return;
	if(opc_ua_have_special_char(name)) return;

/*
	if(identifierType==UA_NODEIDTYPE_NUMERIC) {
		nvbufidx+= sprintf(nvrambuf+nvbufidx, "%s,%d,%d,%s,%d,%s,1 ",linkaddr, nsIndex,identifierType,name,datatype, browsename);
	}
	else {
		nvbufidx+= sprintf(nvrambuf+nvbufidx, "%s,%d,%d,%s,%d,%s,1 ",linkaddr, nsIndex,identifierType,name,datatype,name);
	}
*/
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)datatype:%d", __func__, __LINE__,datatype);
	nvbufidx+= sprintf(nvrambuf+nvbufidx, "%s,%d,%d,%d,%s,%s,1 ",linkaddr, datatype, nsIndex,identifierType,name, browsename);

	nvcnt++;
}

void opc_ua_data_add(int chn, char *linkaddr, UA_Client *client, UA_NodeId nodeid, char *dataname, char *browsename, unsigned char identifierType, UA_UInt16 nsIndex)
{
	
	opc_ua_t *elm = (opc_ua_t *)malloc(sizeof(opc_ua_t));
	if(!elm) return;
	
	memset(elm, 0, sizeof(opc_ua_t));
	memset(elm->dataname, 0, 256);
	strcpy(elm->dataname, dataname);
	
	elm->identifierType = identifierType;
	memcpy(&elm->nodeid, &nodeid, sizeof(nodeid));
	
	elm->nsIndex = nsIndex;
	elm->client = client;

	unsigned char datatype=DATA_MAX;
	int  datatype_en  = atoi(nvram_default_get("opcua_datatype_en","1"));
	if(datatype_en) {
		datatype = opc_ua_get_node_type(client, elm,  chn,  linkaddr);
	}
	
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)datatype:%d", __func__, __LINE__,datatype);
	opc_ua_nvram_data_add(linkaddr, identifierType, nsIndex, dataname, browsename, datatype);

	free(elm);

			
}

void opc_ua_data_add_by_dev_v25(plc_t *p, char *linkaddr/*, UA_Client *client*/)
{

	int i,count = 0, chn=p->chn;
	char word[256]="";
	char *next, *wordlist;

	char cmd_buf[32]="";
	sprintf(cmd_buf, "opcua_cmd%d", chn);
	char cmdlist[200000*5] = "";
	strcpy(cmdlist,nvram_safe_get(cmd_buf));

	wordlist = cmdlist;

	UA_Client *client = UA_Client_new();

	foreach(word, wordlist, next) {
		char *port = word;
		smtgw_set_time();
		char devaddr[32]="";
		char IdentfierType[32]="";
		char NsIndex[32]="";
		char datatype[32]="";
		char Identfier[32]="";
		char portid[64]="";
		char nodeclass[24]="";
		char change[10]="";
		
		strcpy(devaddr, strsep(&port, ","));
		if(strcmp(devaddr, linkaddr)) continue;
		strcpy(datatype, strsep(&port, ","));
		strcpy(NsIndex, strsep(&port, ","));
		strcpy(IdentfierType, strsep(&port, ","));
		strcpy(Identfier, strsep(&port, ","));
		//strcpy(nodeclass, strsep(&port, ","));
		strcpy(portid, strsep(&port, ","));
		strcpy(change, strsep(&port, ","));

		opc_ua_t *elm = (opc_ua_t *)malloc(sizeof(opc_ua_t));
		if(!elm) return;
		
		memset(elm, 0, sizeof(opc_ua_t));
		memset(elm->dataname, 0, 256);
		strcpy(elm->dataname, Identfier);
		elm->identifierType = atoi(IdentfierType);
		
		if(elm->identifierType==UA_NODEIDTYPE_NUMERIC) {
			elm->nodeid = UA_NODEID_NUMERIC(atoi(NsIndex), atoi(Identfier));
		}else if(elm->identifierType==UA_NODEIDTYPE_STRING) {
			elm->nodeid = UA_NODEID_STRING(atoi(NsIndex), Identfier);
		}

		strcpy(elm->portid, portid);

		elm->nsIndex = atoi(NsIndex);
		elm->client  = client;
		opcua_t *opc = (opcua_t *)p->pa;
		
		list_add_tail(&elm->node, &opc->opc_data_list);

		plc_data_node_t *dn = (plc_data_node_t *)malloc(sizeof(plc_data_node_t));
#ifdef HAVE_FF9920230928Z1M9
		FF9920230928Z1M9_devid_list_add(p, dn, &port);
#endif
		strcpy(dn->devaddr_str, linkaddr);
		strcpy(dn->portid, portid);
		strcpy(dn->startaddr, "0");
		//strcpy(dn->addrtype, addrtype);
		dn->cnt = 1;
		dn->datatype = 0x80;
		dn->change_report = atoi(change);
		dn->iv = 1;
		dn->datalen = 0;
		memset(dn->databuf, 0, NODE_BUF_LEN);
		dn->rdwr = 1;
		dn->pa = NULL;

		plc_mgmt_datanode_add(dn, p, port);
		//list_add_tail(&dn->node, &p->plc_data_list);
		SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	}
	
		
}

UA_StatusCode opc_ua_enc_username(UA_Client *client, char *endpointUrl, char *usename, char *passwd)
{
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	/* 加载client的证书和私匙 */
	UA_ByteString certificate = loadFile("/lib/client_cert.der");
	UA_ByteString privateKey = loadFile("/lib/client_key.der");

	/* 加载trustList. revocationList目前还不支持 */
	size_t trustListSize = 1;
	
	UA_STACKARRAY(UA_ByteString, trustList, trustListSize);
	size_t trustListCount;
	for ( trustListCount = 0; trustListCount < trustListSize; trustListCount++)
		trustList[trustListCount] = loadFile("/lib/kepserver.der");

	UA_ByteString *revocationList = NULL;
	size_t revocationListSize = 0;

	UA_ClientConfig *cc = UA_Client_getConfig(client);

	cc->securityPolicyUri = UA_STRING_ALLOC("http://opcfoundation.org/UA/SecurityPolicy#None");
	UA_ClientConfig_setDefaultEncryption(cc, certificate, privateKey,
		trustList, trustListSize,
		revocationList, revocationListSize);
	UA_StatusCode retval;
/*
	retval = UA_ClientConfig_setDefault(cc);

	 retval = UA_CertificateVerification_Trustlist(&cc->certificateVerification,
                                                  trustList, trustListSize,
                                                  NULL, 0,
                                                  revocationList, revocationListSize);
    if(retval != UA_STATUSCODE_GOOD) {
	 printf("add trustList fail\n");
        return retval;
    }
*/
	// 给安全策略None添加证书信息，去除运行时不匹配的警告
	UA_SecurityPolicy_None(cc->securityPolicies, certificate, &cc->logger);

	// 填坑的地方，非常重要，URI需要保证和证书里的URI一致
	cc->clientDescription.applicationUri = UA_STRING_ALLOC("urn:open62541.client.application");

	UA_ByteString_clear(&certificate);
	UA_ByteString_clear(&privateKey);
	size_t deleteCount;
	for ( deleteCount = 0; deleteCount < trustListSize; deleteCount++) {
		UA_ByteString_clear(&trustList[deleteCount]);
	}


	cc->securityMode = UA_MESSAGESECURITYMODE_NONE;
	//UA_StatusCode retval = UA_Client_connect(client, endpointUrl);

	 retval = UA_Client_connectUsername(client, endpointUrl, usename, passwd);
	if (retval != UA_STATUSCODE_GOOD) {
		UA_Client_delete(client);
		return EXIT_FAILURE;
	}

	UA_Variant value;
	UA_Variant_init(&value);

	/* NodeId of the variable holding the current time */
	const UA_NodeId nodeId = UA_NODEID_NUMERIC(0, UA_NS0ID_SERVER_SERVERSTATUS_CURRENTTIME);
	retval = UA_Client_readValueAttribute(client, nodeId, &value);

	if (retval == UA_STATUSCODE_GOOD &&
		UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_DATETIME])) {
		UA_DateTime raw_date = *(UA_DateTime *)value.data;
		UA_DateTimeStruct dts = UA_DateTime_toStruct(raw_date);
		UA_LOG_INFO(UA_Log_Stdout, UA_LOGCATEGORY_USERLAND, "date is: %u-%u-%u %u:%u:%u.%03u\n",
			dts.day, dts.month, dts.year, dts.hour, dts.min, dts.sec, dts.milliSec);
	}

	/* Clean up */
	UA_Variant_clear(&value);
	//UA_Client_delete(client);
	return retval == UA_STATUSCODE_GOOD ? EXIT_SUCCESS : EXIT_FAILURE;
}



/**
 * @description: Init opc_ua client and connection to server,support sign & encrype
 * @param {UA_Client} *client
 * @param {char} *endpointUrl opcua url
 * @return {*}
 */
UA_StatusCode opc_ua_enc_cert_v25(UA_Client *client, char *endpointUrl, ua_security_t* us)
{
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);
	UA_StatusCode retval;
	if(us->securityMode == UA_MESSAGESECURITYMODE_NONE  && us->username == NULL){
		UA_ClientConfig_setDefault(UA_Client_getConfig(client));
		retval = UA_Client_connect(client, endpointUrl);
		if(retval != UA_STATUSCODE_GOOD) {
		    UA_Client_delete(client);
		}
		return (int)retval;
	}
   SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	UA_ByteString certificate = loadNvramFile(us->certificate_name);
    UA_ByteString privateKey = loadNvramFile(us->privateKey_name);
	if(certificate.data==NULL) {
		UA_ByteString tmpcertificate = loadFile("/lib/client_cert.der");
	 	certificate.data=tmpcertificate.data;
		certificate.length = tmpcertificate.length;
	}
	if(privateKey.data==NULL) {
		UA_ByteString tmpcertificate = loadFile("/lib/client_key.der");
	 	privateKey.data=tmpcertificate.data;
		privateKey.length = tmpcertificate.length;
	}
	
    char* uri = read_x509_uri(&certificate);
    if(uri == NULL){
        SMTGW_LOG(LOG_LEVEL_ERR,"no a X509v3 certificate\n");
        return EXIT_FAILURE;
    }else
       SMTGW_LOG(LOG_LEVEL_NORMAL,"uri = %s\n",uri);

    /* Loading trustList. revocationList is not supported at this time */
    size_t trustListSize = 1;
    UA_STACKARRAY(UA_ByteString, trustList, trustListSize);
    trustList[0] = loadNvramFile(us->server_certificate_name);

    UA_ByteString *revocationList = NULL;
    size_t revocationListSize = 0;

    UA_ClientConfig *cc = UA_Client_getConfig(client);
    cc->securityMode = UA_MESSAGESECURITYMODE_SIGNANDENCRYPT;
    
	char* scy_policy = us->scy_policy;
    char policy_uri[64];
    if(strcmp(scy_policy,"Auto")){
        sprintf(policy_uri,"http://opcfoundation.org/UA/SecurityPolicy#%s",scy_policy?scy_policy:"None");
        SMTGW_LOG(LOG_LEVEL_NORMAL,"policy_uri = %s\n", policy_uri);
    }else{
       SMTGW_LOG(LOG_LEVEL_NORMAL,"Unset policy_uri\n");
    }
    cc->securityPolicyUri = UA_STRING_ALLOC(policy_uri);//Basic256/Basic128Rsa15/Basic128/None
    UA_ClientConfig_setDefaultEncryption(cc, certificate, privateKey,
        trustList, trustListSize,
        revocationList, revocationListSize);

    // Add certificate information to security policy None to remove runtime mismatch warnings
    UA_SecurityPolicy_None(cc->securityPolicies, certificate, &cc->logger);

    // It is very important to fill the hole. The URI should be consistent with the URI in the certificate
    cc->clientDescription.applicationUri = UA_STRING_ALLOC(uri);
    free(uri);

    UA_ByteString_clear(&certificate);
    UA_ByteString_clear(&privateKey);
    size_t deleteCount = 0;
    for ( deleteCount = 0; deleteCount < trustListSize; deleteCount++) {
        UA_ByteString_clear(&trustList[deleteCount]);
    }
    
    /* Secure client connect */
    cc->securityMode = us->securityMode; /* require encryption */
    if(us->username != NULL){
    	SMTGW_LOG(LOG_LEVEL_NORMAL,"\033[32mSet user=%s,pws=%s\033[0m\n",us->username, us->passwd);
    	retval = UA_Client_connectUsername(client, endpointUrl, us->username, us->passwd);
    }
    else
    	retval = UA_Client_connect(client, endpointUrl);
    if (retval != UA_STATUSCODE_GOOD) {
        UA_Client_delete(client);
        return EXIT_FAILURE;
    }

	UA_Variant value;
	UA_Variant_init(&value);

	/* NodeId of the variable holding the current time */
	const UA_NodeId nodeId = UA_NODEID_NUMERIC(0, UA_NS0ID_SERVER_SERVERSTATUS_CURRENTTIME);
	retval = UA_Client_readValueAttribute(client, nodeId, &value);

	if (retval == UA_STATUSCODE_GOOD &&
		UA_Variant_hasScalarType(&value, &UA_TYPES[UA_TYPES_DATETIME])) {
		UA_DateTime raw_date = *(UA_DateTime *)value.data;
		UA_DateTimeStruct dts = UA_DateTime_toStruct(raw_date);
		UA_LOG_INFO(UA_Log_Stdout, UA_LOGCATEGORY_USERLAND, "date is: %u-%u-%u %u:%u:%u.%03u\n",
			dts.day, dts.month, dts.year, dts.hour, dts.min, dts.sec, dts.milliSec);
	}

	/* Clean up */
	UA_Variant_clear(&value);
	//UA_Client_delete(client);
	return retval == UA_STATUSCODE_GOOD ? EXIT_SUCCESS : EXIT_FAILURE;
}


UA_StatusCode opc_ua_cli_data_init_v25(plc_t *p, char *ip, unsigned short port, char * linkaddr,UA_Client *client)
{
	UA_StatusCode retval ;
	int chn = p->chn;
	opcua_t *opc = (opcua_t *)p->pa;

	char endpointUrl[128]="";
	if((strlen(ip)==0)||port==0) {
		SMTGW_LOG(LOG_LEVEL_ERR,"param error!!!");
		return 0;
	}
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);
	sprintf(endpointUrl, "opc.tcp://%s:%d", ip, port);
	
	char connectmod[32]="";
	char securitymod[32]="";
	sprintf(connectmod, "authset_%d_%s", chn, linkaddr);
	sprintf(securitymod, "scyset_%d_%s", chn, linkaddr);
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)url:%s", __func__, __LINE__, endpointUrl);
	int mode = atoi(nvram_safe_get(connectmod));		/* 1:Anonymous 2:Login */
	int scy_mode = atoi(nvram_safe_get(securitymod));
	ua_security_t us;
	bzero(&us,sizeof(ua_security_t));
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d) mode = %d,scy_mode=%d\n", __func__, __LINE__,mode,scy_mode);
	if(mode == 1){	// Login
		char username[64],password[64];
		sprintf(username, "opc_ua_usr_%d_%s", chn, linkaddr);
		sprintf(password, "opc_ua_pwd_%d_%s", chn, linkaddr);
		us.username = nvram_safe_get(username);
		us.passwd = nvram_safe_get(password);
	}else{
		us.username = NULL;
		us.passwd = NULL;
	}

	char server_certificate_name[64];
	sprintf(server_certificate_name, "opc_ua_ser_cert_%d_%s", chn, linkaddr);
	us.certificate_name = "opc_ua_cert";
	us.privateKey_name = "opc_ua_key";
	us.server_certificate_name = &server_certificate_name;

	switch (scy_mode)
	{
		case 0:
			sprintf(us.scy_policy,"None");
			us.securityMode = UA_MESSAGESECURITYMODE_NONE;
			break;
		case 1:
			sprintf(us.scy_policy,"Basic128Rsa15");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGN;break;
		case 2:
			sprintf(us.scy_policy,"Basic128Rsa15");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGNANDENCRYPT;break;
		case 3:
			sprintf(us.scy_policy,"Basic256");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGN;break;
		case 4:
			sprintf(us.scy_policy,"Basic256");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGNANDENCRYPT;break;
		case 5:
			sprintf(us.scy_policy,"Basic256Sha256");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGN;break;
		case 6:
			sprintf(us.scy_policy,"Basic256Sha256");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGNANDENCRYPT;break;
		default:
			sprintf(us.scy_policy,"None");
			us.securityMode = UA_MESSAGESECURITYMODE_NONE;
			break;
	}
	if((mode == 1)&&(us.securityMode == UA_MESSAGESECURITYMODE_NONE)) {
		char username[64]="";
		char password[64]="";
		sprintf(username, "opc_ua_usr_%d_%s", chn, linkaddr);
		sprintf(password, "opc_ua_pwd_%d_%s", chn, linkaddr);

		SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);
		retval = opc_ua_enc_username(client, endpointUrl,nvram_safe_get(username),nvram_safe_get(password));
	}
	else {
		retval = opc_ua_enc_cert_v25(client, endpointUrl,&us);
	}
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);
	
	return retval;
}


int opc_ua_cli_browse(int chn, char *ip, char *port, char * linkaddr)
{
	UA_StatusCode retval ;
	UA_Client *client = UA_Client_new();
    
	char endpointUrl[128]="";
	if((strlen(ip)==0)||(strlen(port)==0)) {
		SMTGW_LOG(LOG_LEVEL_ERR,"param error!!!");
		return 0;
	}
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);
	sprintf(endpointUrl, "opc.tcp://%s:%s", ip, port);

	char connectmod[32]="";
	char securitymod[32]="";
	sprintf(connectmod, "authset_%d_%s", chn, linkaddr);
	sprintf(securitymod, "scyset_%d_%s", chn, linkaddr);
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)url:%s", __func__, __LINE__, endpointUrl);
	int mode = atoi(nvram_safe_get(connectmod));		/* 1:Anonymous 2:Login */
	int scy_mode = atoi(nvram_safe_get(securitymod));
	ua_security_t us;
	bzero(&us,sizeof(ua_security_t));
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d) mode = %d,scy_mode=%d\n", __func__, __LINE__,mode,scy_mode);
	if(mode == 1){	// Login
		char username[64],password[64];
		sprintf(username, "opc_ua_usr_%d_%s", chn, linkaddr);
		sprintf(password, "opc_ua_pwd_%d_%s", chn, linkaddr);
		us.username = nvram_safe_get(username);
		us.passwd = nvram_safe_get(password);
	}else{
		us.username = NULL;
		us.passwd = NULL;
	}

	char server_certificate_name[64];
	sprintf(server_certificate_name, "opc_ua_ser_cert_%d_%s", chn, linkaddr);
	us.certificate_name = "opc_ua_cert";
	us.privateKey_name = "opc_ua_key";
	us.server_certificate_name = &server_certificate_name;

	switch (scy_mode)
	{
		case 0:
			sprintf(us.scy_policy,"None");
			us.securityMode = UA_MESSAGESECURITYMODE_NONE;
			break;
		case 1:
			sprintf(us.scy_policy,"Basic128Rsa15");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGN;break;
		case 2:
			sprintf(us.scy_policy,"Basic128Rsa15");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGNANDENCRYPT;break;
		case 3:
			sprintf(us.scy_policy,"Basic256");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGN;break;
		case 4:
			sprintf(us.scy_policy,"Basic256");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGNANDENCRYPT;break;
		case 5:
			sprintf(us.scy_policy,"Basic256Sha256");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGN;break;
		case 6:
			sprintf(us.scy_policy,"Basic256Sha256");
			us.securityMode = UA_MESSAGESECURITYMODE_SIGNANDENCRYPT;break;
		default:
			sprintf(us.scy_policy,"None");
			us.securityMode = UA_MESSAGESECURITYMODE_NONE;
			break;
	}
	if((mode == 1)&&(us.securityMode == UA_MESSAGESECURITYMODE_NONE)) {
		char username[64]="";
		char password[64]="";
		sprintf(username, "opc_ua_usr_%d_%s", chn, linkaddr);
		sprintf(password, "opc_ua_pwd_%d_%s", chn, linkaddr);

		SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);
		retval = opc_ua_enc_username(client, endpointUrl,nvram_safe_get(username),nvram_safe_get(password));
	}
	else {
		retval = opc_ua_enc_cert_v25(client, endpointUrl,&us);
	}
	if(EXIT_SUCCESS!=retval) return retval;
	SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);

	SMTGW_LOG(LOG_LEVEL_NORMAL,"Browsing nodes in objects folder:\n");
    	SMTGW_LOG(LOG_LEVEL_NORMAL,"%-9s %-16s %-16s %-16s\n", "NAMESPACE", "NODEID", "BROWSE NAME", "DISPLAY NAME");
	listTreeRecursive(client, UA_NODEID_NUMERIC(0, UA_NS0ID_ROOTFOLDER), linkaddr, chn);
	//listTreeRecursive(client, UA_NODEID_STRING(2, "P01.P01"), linkaddr, chn);
	return 0;
}

void listTreeRecursive(UA_Client *client, UA_NodeId nodeId, char *linkaddr, int chn)
{
    size_t i, j;

	
	if(nodeId.identifierType==UA_NODEIDTYPE_STRING) {
		SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)namespaceIndex:%d, browseName:%s, length:%d", __func__, __LINE__,
			nodeId.namespaceIndex,nodeId.identifier.string.data,nodeId.identifier.string.length);
		//SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_DEBUG, strlen(nodeId.identifier.string.data), nodeId.identifier.string.data);
	}
    /* Browse some objects */
    UA_BrowseRequest bReq;
    UA_BrowseRequest_init(&bReq);
   // bReq.requestedMaxReferencesPerNode = 0;
    bReq.requestedMaxReferencesPerNode = 5000;//限制查到的最大节点数，0 不限制
    bReq.nodesToBrowse = UA_BrowseDescription_new();
    bReq.nodesToBrowseSize = 1;

    UA_NodeId_copy(&nodeId, &bReq.nodesToBrowse[0].nodeId);
    bReq.nodesToBrowse[0].resultMask = UA_BROWSERESULTMASK_ALL; /* return everything */

    UA_BrowseResponse bResp = UA_Client_Service_browse(client, bReq);
    UA_BrowseNextRequest bNextReq;
    UA_BrowseNextRequest_init(&bNextReq);
    // normally is set to 0, to get all the nodes, but we want to test browse next
    bNextReq.releaseContinuationPoints = UA_FALSE;
    bNextReq.continuationPoints = &bResp.results[0].continuationPoint;
    bNextReq.continuationPointsSize = 1;
    UA_BrowseNextResponse bNextResp = UA_Client_Service_browseNext(client, bNextReq);


    for ( i = 0; i < bResp.resultsSize; i++)
    {
        for ( j = 0; j < bResp.results[i].referencesSize; j++)
        {
        	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)bResp.resultsSize:%d, bResp.results[%d].referencesSize:%d", __func__, __LINE__, bResp.resultsSize, i, bResp.results[i].referencesSize);
            UA_ReferenceDescription *ref = &(bResp.results[i].references[j]);
            if ((ref->nodeClass == UA_NODECLASS_OBJECT || ref->nodeClass == UA_NODECLASS_VARIABLE||ref->nodeClass == UA_NODECLASS_METHOD)) {

		  SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)name:%s, ref->nodeId.nodeId.identifierType = %d", __func__, __LINE__, ref->displayName.text.data, ref->nodeId.nodeId.identifierType);
                if (ref->nodeId.nodeId.identifierType == UA_NODEIDTYPE_NUMERIC) {

                    SMTGW_LOG(LOG_LEVEL_DEBUG,"[%d]%-9d %-16d %-16.*s %-16.*s", __LINE__, ref->nodeId.nodeId.namespaceIndex,
                           ref->nodeId.nodeId.identifier.numeric, (int) ref->browseName.name.length,
                           ref->browseName.name.data, (int) ref->displayName.text.length,
                           ref->displayName.text.data);

			if(nvram_match("enable_numeric","1")) {
				if(ref->nodeClass == UA_NODECLASS_VARIABLE) {
					char tmpdata[256]="";
					sprintf(tmpdata, "%d",ref->nodeId.nodeId.identifier.numeric);
					opc_ua_data_add(chn,linkaddr,client, ref->nodeId.nodeId, tmpdata,ref->browseName.name.data,
							UA_NODEIDTYPE_NUMERIC,ref->nodeId.nodeId.namespaceIndex);
				}
			}

                    listTreeRecursive(client, UA_NODEID_NUMERIC(ref->nodeId.nodeId.namespaceIndex,
                                                                ref->nodeId.nodeId.identifier.numeric), linkaddr, chn);

                } else if (ref->nodeId.nodeId.identifierType == UA_NODEIDTYPE_STRING) {
                    SMTGW_LOG(LOG_LEVEL_DEBUG,"[%d]%-9d %-16.*s %-16.*s %-16.*s",__LINE__, ref->nodeId.nodeId.namespaceIndex,
                           (int) ref->nodeId.nodeId.identifier.string.length,
                           ref->nodeId.nodeId.identifier.string.data,
                           (int) ref->browseName.name.length, ref->browseName.name.data,
                           (int) ref->displayName.text.length, ref->displayName.text.data);
				SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)namespaceIndex:%d, identifier:%s", __func__, __LINE__, ref->nodeId.nodeId.namespaceIndex,(char *) ref->nodeId.nodeId.identifier.string.data);
				unsigned  char nodeidstr[256]="";
				unsigned  char nodeidbro[256]="";
				opc_ua_char_string_check(ref->nodeId.nodeId.identifier.string.data, nodeidstr);
				opc_ua_char_string_check(ref->browseName.name.data, nodeidbro);
					
				if(ref->nodeClass == UA_NODECLASS_VARIABLE) {
					char tmpdata[256]="";
					strncpy(tmpdata, ref->nodeId.nodeId.identifier.string.data, ref->nodeId.nodeId.identifier.string.length);
					if(strstr(tmpdata,"_System")||strstr(tmpdata,"_Statistics")||strstr(tmpdata,"_DataLogger")) {
						;
					}
					else {
						opc_ua_data_add(chn,linkaddr, client, ref->nodeId.nodeId,  nodeidstr,nodeidbro,
						UA_NODEIDTYPE_STRING,ref->nodeId.nodeId.namespaceIndex);
					}
					
				}
				//else {
					listTreeRecursive(client, UA_NODEID_STRING(ref->nodeId.nodeId.namespaceIndex,nodeidstr), linkaddr, chn);
				//}
                }
            }
            /* TODO: distinguish further types */
        }
    }
	 
    for ( i = 0; i < bNextResp.resultsSize; i++)
    {
        for ( j = 0; j < bNextResp.results[i].referencesSize; j++)
        {
            UA_ReferenceDescription *ref = &(bNextResp.results[i].references[j]);
            if ((ref->nodeClass == UA_NODECLASS_OBJECT || ref->nodeClass == UA_NODECLASS_VARIABLE||ref->nodeClass == UA_NODECLASS_METHOD)) {

                if (ref->nodeId.nodeId.identifierType == UA_NODEIDTYPE_NUMERIC) {
                    SMTGW_LOG(LOG_LEVEL_DEBUG,"[%d]%-9d %-16d %-16.*s %-16.*s\n", __LINE__, ref->nodeId.nodeId.namespaceIndex,
                           ref->nodeId.nodeId.identifier.numeric, (int) ref->browseName.name.length,
                           ref->browseName.name.data, (int) ref->displayName.text.length,
                           ref->displayName.text.data);
			if(ref->nodeClass == UA_NODECLASS_VARIABLE) {
				char tmpdata[256]="";
				sprintf(tmpdata, "%d",ref->nodeId.nodeId.identifier.numeric);
				opc_ua_data_add(chn,linkaddr,client, ref->nodeId.nodeId, tmpdata,ref->browseName.name.data,
						UA_NODEIDTYPE_NUMERIC,ref->nodeId.nodeId.namespaceIndex);
			}

                    listTreeRecursive(client, UA_NODEID_NUMERIC(ref->nodeId.nodeId.namespaceIndex,
                                                                ref->nodeId.nodeId.identifier.numeric), linkaddr, chn);

                } else if (ref->nodeId.nodeId.identifierType == UA_NODEIDTYPE_STRING) {
                   SMTGW_LOG(LOG_LEVEL_DEBUG,"[%d]%-9d %-16.*s %-16.*s %-16.*s\n", __LINE__, ref->nodeId.nodeId.namespaceIndex,
                           (int) ref->nodeId.nodeId.identifier.string.length,
                           ref->nodeId.nodeId.identifier.string.data,
                           (int) ref->browseName.name.length, ref->browseName.name.data,
                           (int) ref->displayName.text.length, ref->displayName.text.data);

		       unsigned  char nodeidstr[256]="";
			unsigned  char nodeidbro[256]="";
			opc_ua_char_string_check(ref->nodeId.nodeId.identifier.string.data, nodeidstr);
			opc_ua_char_string_check(ref->browseName.name.data, nodeidbro);
			if(ref->nodeClass == UA_NODECLASS_VARIABLE) {
				opc_ua_data_add(chn,linkaddr, client, ref->nodeId.nodeId,  nodeidstr,nodeidbro,
					UA_NODEIDTYPE_STRING,ref->nodeId.nodeId.namespaceIndex);
			}
			
			 listTreeRecursive(client, UA_NODEID_STRING(ref->nodeId.nodeId.namespaceIndex,
                                                               (char *) nodeidstr), linkaddr, chn);
                }
            }
            /* TODO: distinguish further types */
        }
    }

    UA_BrowseRequest_deleteMembers(&bReq);
    UA_BrowseResponse_deleteMembers(&bResp);
}

void  opc_ua_data_proc_v25(unsigned char mode, plc_t *p, plc_dev_node_t *dev_elm)
{
	opc_ua_t *elm;
	struct list_head *list;
	struct list_head *q;

	int chn = p->chn;

	int f = 0;
	opcua_t *opc = (opcua_t *)p->pa;
	
	
	list_for_each_safe(list, q, &opc->opc_data_list) {
		elm = list_entry(list, opc_ua_t, node);
		smtgw_set_time();
#ifdef HAVE_MQTT_ONENET
		onenet_set_timer_time();
#endif
#ifdef HAVE_FF62533000172974
		 FF62533000172974_Acq_Stat_Check(p);
#endif
		
		if(mode==MODE_RDWR) {
			opc_ua_get_node_value_v25(dev_elm, elm, p, dev_elm->devaddr);
		}
			
		if(nvram_match("plc_set_data", "1")) {
			SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);
			char name[48]="";
			char value[24]="";
			strcpy(name, nvram_safe_get("portid"));
			strcpy(value, nvram_safe_get("portval"));
			SMTGW_LOG(LOG_LEVEL_NORMAL,"name:%s, value:%s", name, value);
			if((!strcmp(name, elm->portid))&&(strlen(name)>1)) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"portid %s match", name);
				opc_ua_set_node_value(elm, chn, dev_elm->devaddr, value);
				
			}
		}
		if(nvram_match("batch_setup", "1")) {
			SMTGW_LOG(LOG_LEVEL_NORMAL,"[%s](%d)", __func__, __LINE__);
			char dataval[24]="";
			
			if(writelist_find(elm->portid, dataval)) {
				SMTGW_LOG(LOG_LEVEL_NORMAL,"portid %s match", elm->portid);
				tcp_dev_node_t *tp = (tcp_dev_node_t *)dev_elm->pa;

				elm->client = (UA_Client *)tp->pa;
				opc_ua_set_node_value(elm, chn, dev_elm->devaddr, dataval);
			}
			else {
				f =1;
				continue;
			}
			
		}
		
		f =1;
		
		
		common_acq_process_v25(p);
	}

	opc->initok = 1;
}


void opc_ua_plc_web_proc()
{

	char word[256]="";
	char *next, *wordlist;
	char cmd_buf[32]="";
	int chn = atoi(nvram_safe_get("chn"));
	sprintf(cmd_buf, "tcpdev_list%d", chn);
	char cmdlist[40000] = "";
	smtgw_set_log_level(atoi(nvram_default_get("smtgw_debug","2")));//SET LOG LEVEL NORMAL
	strcpy(cmdlist,nvram_safe_get(cmd_buf));
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)!!!", __func__, __LINE__);

	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	wordlist = cmdlist;

	nvrambuf =(char *)malloc(OPCUA_BUF_LEN);
	nvbufidx = 0;
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);

	foreach(word, wordlist, next) {
		char *port = word;
		char devaddr[64]="";
		char devip[32]="";
		char devport[32]="";
		
		strcpy(devaddr,strsep(&port,","));
		strcpy(devip,strsep(&port,","));
		strcpy(devport,strsep(&port,","));
		SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
		if(strlen(devaddr)&&strlen(devip)&&strlen(devport)) {
			//tcpplc_dev_add(devaddr, chn, -1, devip, atoi(devport));
			SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
			opc_ua_cli_browse(chn, devip, devport, devaddr);
			SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
		}
		
	}
	if((nvrambuf!=NULL)&&(nvcnt>0)) {
		char opcua_cmd[32]="";
		sprintf(opcua_cmd, "opcua_cmd%d", chn);
		char opcua_cnt[32]="";
		sprintf(opcua_cnt, "opcua_cnt%d", chn);
		SMTGW_LOG(LOG_LEVEL_DEBUG,"len:%d, cnt:%d", nvbufidx, nvcnt);
		PRINT_APP_TRACE(nvrambuf, nvbufidx);
		nvram_set(opcua_cmd, nvrambuf);
		char nvcmdcnt[24]="";
		sprintf(nvcmdcnt, "%d", nvcnt);
		nvram_set(opcua_cnt, nvcmdcnt);
		free(nvrambuf);
		nvram_commit();
	}
	
	exit(0);
}

void opc_ua_get_address(int chn, char *linkaddr, char *ip, char *port)
{
	char word[256]="";
	char *next, *wordlist;
	char cmd_buf[32]="";
	sprintf(cmd_buf, "tcpdev_list%d", chn);
	char cmdlist[40000] = "";
	strcpy(cmdlist,nvram_safe_get(cmd_buf));
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)!!!", __func__, __LINE__);
	wordlist = cmdlist;

	foreach(word, wordlist, next) {
		char *port = word;
		char devaddr[64]="";
		char devip[32]="";
		char devport[32]="";
		
		strcpy(devaddr,strsep(&port,","));
		strcpy(devip,strsep(&port,","));
		strcpy(devport,strsep(&port,","));
		if(!strcmp(devaddr, linkaddr)) {
			strcpy(ip, devip);
			strcpy(port, devport);
			return;
		}
		
	}

}

void opc_ua_plc_init_v25(plc_t *p)
{
	char word[256]="";
	char *next, *wordlist;
	char cmd_buf[32]="";
	int chn = p->chn;
	sprintf(cmd_buf, "tcpdev_list%d", chn);
	char cmdlist[40000] = "";
	strcpy(cmdlist,nvram_safe_get(cmd_buf));
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)!!!", __func__, __LINE__);

	opcua_t *opc = (opcua_t *)p->pa;
	opc->connectonetimes = 0;
	INIT_LIST_HEAD(&opc->opc_data_list);
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	wordlist = cmdlist;
	foreach(word, wordlist, next) {
		char *port = word;
		char devaddr[64]="";
		char devip[32]="";
		char devport[32]="";
		
		strcpy(devaddr,strsep(&port,","));
		strcpy(devip,strsep(&port,","));
		strcpy(devport,strsep(&port,","));

		opc_ua_data_add_by_dev_v25(p, devaddr);

		
	}
}

void *opc_ua_hander_v25(void *arg)
{
	plc_t *p = (plc_t *)arg;
	int chn = p->chn;
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s]chn%d enable", __func__, chn);

	char opcua_cnt_str[32]="";
	sprintf(opcua_cnt_str, "opcua_cnt%d", chn);
	int opcua_cnt = atoi(nvram_safe_get(opcua_cnt_str));
	while(opcua_cnt==0) {
		SMTGW_LOG(LOG_LEVEL_DEBUG,"opcua cmd empty");
		opcua_cnt = atoi(nvram_safe_get(opcua_cnt_str));
		sleep(10);
		
	}
#ifdef HAVE_FF62533000172974
	FF62533000172974_Acq_Stat_Check(p);
#endif
	
	opc_ua_plc_init_v25(p);
	SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
	time_t lasttime = 0, cennecttime=0;
	time_t timenow = 0;
	time(&timenow);
	lasttime = cennecttime= timenow;

	plc_dev_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	unsigned int delay_sec = p->acq_intv/1000;
	unsigned int delay_usec = p->acq_intv%1000;

	while(1) {
		list_for_each_safe(list, q, &p->plc_dev_list) {
			dev_elm = list_entry(list, plc_dev_node_t, node);
			tcp_dev_node_t *tp = (tcp_dev_node_t *)dev_elm->pa;
			UA_Client *client = (UA_Client *)tp->pa;
			if(opc_ua_get_connect_state(client) != UA_STATUSCODE_GOOD) {
				SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)MODE_RECONNECT", __func__, __LINE__);
				client  = UA_Client_new();
				tp->pa = (void *)client;
				SMTGW_LOG(LOG_LEVEL_DEBUG,"[%s](%d)", __func__, __LINE__);
				opc_ua_cli_data_init_v25(p,  tp->ip,  tp->port, dev_elm->devaddr, (UA_Client *)tp->pa);
				sleep(10);
				continue;
			}
			
				
			time(&timenow);
			if(abs(timenow-lasttime)>=delay_sec) {
				lasttime = timenow;
				usleep(delay_usec);
				opc_ua_data_proc_v25(MODE_RDWR, p, dev_elm);
			}
			
			opc_ua_data_proc_v25(MODE_WRONLY, p, dev_elm);
			
		}
		opcua_t *opc = (opcua_t *)p->pa;
		if(opc)
			opc->initok = 1;
		usleep(50000); 
	}
}



