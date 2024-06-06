#ifdef WIN32
#error Not support Windows now.
#endif // WIN32

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/epoll.h>

#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>

#include <getopt.h>
#include "common.h"
#include "mqtt_ont.h"
#include "mosquitto.h"
#include "mosquitto_internal.h"
#include <sys/time.h>
#include "log.h"

#define MAXLEN 4*1024
#define  WRITEUINT16(A,V) \
{\
    *(A) = (uint8_t)(((V) & 0xFF00) >> 8);      \
    *(A+1) = (uint8_t)((V) & 0x00FF);              \
}
#define  WRITEFLOAT(A, V) \
{\
    memcpy(A, &V, sizeof(float));\
}

//struct epoll_event events[2];
static int onenet_msgId = 1;
int listenfd = -1;
int connfd = -1;
int c_sockfd = -1;
time_t onenet_last_time=0;
time_t onenet_report_last_time=0;
extern int onenetskfd;
struct sockaddr_in client_addr;	
int clilen;
struct MqttSampleContext ctx0;
struct MqttSampleContext *ctx_bak = &ctx0;

extern struct list_head plc_list;
extern struct mosquitto *mosq_g;


struct MqttSampleContext
{
    int epfd;
    int mqttfd;
    uint32_t sendedbytes;
    struct MqttContext mqttctx[1];
    struct MqttBuffer mqttbuf[1];

    const char *host;
    unsigned short port;

    const char *proid;
    const char *devid;
    const char *apikey;

    int dup;
    enum MqttQosLevel qos;
    int retain;

    uint16_t pkt_to_ack;
    char cmdid[1024];
};

struct Command
{
    const char *cmd;
    int (*func)(struct MqttSampleContext *ctx);
    const char *desc;
};

#define buf_size 1024
#define STRLEN 64
char buf[buf_size];
char g_cmdid[STRLEN];
char* prjid = "306909"; //project_id
char* auth_info = "123456"; //authoriz info
char* o_devid = "578314912";  //device_id
#define MAX_TOPICS_NUMB 100
char* topics[MAX_TOPICS_NUMB+1];
int g_pkt_id = 1;
extern struct mosquitto *mosq_g;

static int MqttSample_CmdConnect(struct MqttSampleContext *ctx);
static int MqttSample_CmdPing(struct MqttSampleContext *ctx);
static int MqttSample_RespCmdPublish(struct MqttSampleContext *ctx);
static int MqttSample_CmdPushDp(struct MqttSampleContext *ctx);
static int MqttSample_CmdSubscribe(struct MqttSampleContext *ctx);
static int MqttSample_CmdUnsubscribe(struct MqttSampleContext *ctx);
static int MqttSample_CmdDisconnect(struct MqttSampleContext *ctx);
static int MqttSample_CmdExit(struct MqttSampleContext *ctx);
static int MqttSample_CmdHelp(struct MqttSampleContext *ctx);
static int MqttSample_CmdPublishString(struct MqttSampleContext *ctx, int qos);
static int MqttSample_CmdPublishStringWithTime(struct MqttSampleContext *ctx, int qos);
static int MqttSample_CmdPublishFloat(struct MqttSampleContext *ctx, int  qos);


static const struct Command commands[] = 
{
    {"connect", MqttSample_CmdConnect, "Establish the connection."},
    {"ping", MqttSample_CmdPing, "Send ping packet."},
    {"push_dp",MqttSample_CmdPushDp,"push data points"},
    {"cmdret",MqttSample_RespCmdPublish,"reponse cmd to server, support parameter -q 0/1/2 (Qos0/Qos1/Qos2)"},
    {"subscribe", MqttSample_CmdSubscribe, "Subscribe the data streams."},
    {"unsubscribe", MqttSample_CmdUnsubscribe, "Unsubscribe the data streams."},
    {"disconnect", MqttSample_CmdDisconnect, "Close the connection."},
    {"exit", MqttSample_CmdExit, "Exit the sample."},
    {"help", MqttSample_CmdHelp, "Print the usage of the commands."}
};

unsigned char mdbs_list_getval1(int chn, unsigned char devaddr, unsigned char *portid)
{
	devlist_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"chn=%d", chn);

	list_for_each_safe(list, q, &dev_list[chn-1]) 
	{
		dev_elm = list_entry(list, devlist_node_t, dev_node);
		if(dev_elm->rdwr==2) continue;
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"dev_elm->devaddr:%d, portid:%s", dev_elm->devaddr, dev_elm->portid);
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"devaddr:%d, portid:%s", devaddr, portid);
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"dev_elm->datatype = %d", dev_elm->datatype);
		if((dev_elm->devaddr==devaddr)&&(!strcmp(dev_elm->portid, portid))) 
		{
			//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"get porid:%s", portid);
			//APP_DUMP_BUFFER(4, dev_elm->databuf);
			if(dev_elm->datatype == 0||dev_elm->datatype == 1) 
			{
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"return %02x", dev_elm->databuf[0]);
				return dev_elm->databuf[0];
			}
			else if(dev_elm->datatype == 2||dev_elm->datatype == 3) 
			{
				;
			}
			else if(dev_elm->datatype == 4||dev_elm->datatype == 5||dev_elm->datatype == 6) 
			{
				;
			}
			break;
			//return 1;
		}
		
	}
	
	return 0;
	
}

char * mdbs_list_getval2(int chn, unsigned char devaddr, unsigned char *portid)
{
	devlist_node_t *dev_elm;
	struct list_head *list;
	struct list_head *q;

	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"chn=%d", chn);

	list_for_each_safe(list, q, &dev_list[chn-1]) 
	{
		dev_elm = list_entry(list, devlist_node_t, dev_node);
		if(dev_elm->rdwr==2) continue;
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"dev_elm->devaddr:%d, portid:%s", dev_elm->devaddr, dev_elm->portid);
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"devaddr:%d, portid:%s", devaddr, portid);
		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"dev_elm->datatype = %d", dev_elm->datatype);
		if((dev_elm->devaddr==devaddr)&&(!strcmp(dev_elm->portid, portid))) 
		{
			//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"get porid:%s", portid);
			//APP_DUMP_BUFFER(4, dev_elm->databuf);
			return dev_elm->databuf;
		}
		
	}
	
	return 0;
	
}
float ByteToFloat(unsigned char* byteArry)
{
	return *((float*)byteArry);
}

char** str_split(char* buf, size_t* topics_len)
{
    char** result = 0;
    result = topics;
    int len = strlen(buf);
    int i=0;
    *topics_len = 0;
    for(i = 0; i < len; ++i)
	{
		//�ո���0x00
        while(buf[i]=='\x20' && i<len)
		{
            buf[i] = '\x00';
            ++i;
        }
        if(len == i)
		{
            return result;
        }
        if(buf[i] != '\x20')
		{
            topics[*topics_len] = buf + i;
            *topics_len += 1;

            while( buf[i] != '\x20' && i<len)
			{
                ++i;
            }
            if(len == i)
			{
                return result;
            }
            if(buf[i] == '\x20')
			{
                buf[i] = '\x00';
                continue;
            }
        }
    }
    return result;
}

static int MqttSample_CreateTcpConnect(int *sockfd,int iRetryTimes,int iRetryInterval,char *szDst,unsigned int uiRemPort)
{
	int i; 
	int iRet;
	int status;
	struct hostent *hp;
	struct sockaddr_in host;
	int	err; 
    int errlen; 
	struct timeval timeout={3,0};
    fd_set mask;

	iRet=0;
	status=-1;
	*sockfd=-1;
	if((iRetryTimes<1) || (iRetryInterval<1) || (0==uiRemPort) || 0==strlen(szDst))
	{
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"invalid param");
		return 0;
	}
	host.sin_family=AF_INET; 
	host.sin_port=htons(uiRemPort); 
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Connect %s:%u",szDst,uiRemPort);
	if(inet_aton(szDst,&host.sin_addr))
	{
		//dot notation ip string,  do nothing
		;
	}
	else
	{
		hp = gethostbyname(szDst);
		if (!hp) 
		{
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"unknown host %s", szDst);
			return 0;
		}
		host.sin_family = hp->h_addrtype;
		if (hp->h_length > (int)sizeof(host.sin_addr)) 
		{
			hp->h_length = sizeof(host.sin_addr);
		}
		memcpy(&host.sin_addr, hp->h_addr, hp->h_length);
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Resolved: %s[%s]",szDst,inet_ntoa(*(struct in_addr *)&host.sin_addr.s_addr));
	}

	if ( (*sockfd=socket(AF_INET,SOCK_STREAM,0))<0 ) 
	{ 
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"create sock err"); 
		iRet=0;
		goto connect_out; 
	}
	/* O_NDELAY = FNDELAY = O_NONBLOCK */ 
	/*if(fcntl(*sockfd,F_SETFL,O_NDELAY) < 0 )
	{ 
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"set sock non_block error"); 
		iRet=0;
		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"fcntl err");
		goto connect_out; 
	} */
	nvram_set("ser_tcpstatus","1");
	for(i=0;i<iRetryTimes;i++) 
	{ 	
        errno=0;
		usleep(20000);
		status=connect(*sockfd,(struct sockaddr *)&host,sizeof(host)); 
		if(-1==status)
		{
			if(EINPROGRESS!=errno)
			{
				iRet=0;
				continue;
			}
		}

		timeout.tv_sec=iRetryInterval; 
		timeout.tv_usec=0; 		/* timeout value*/ 
		FD_ZERO( &mask); 
		FD_SET(*sockfd, &mask);
		status=select(*sockfd+1,(fd_set *)0, &mask, (fd_set *)0, &timeout); 

		switch(status) 
		{ 
			case -1: 
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"select err"); 
				iRet=0;
				break;				
				
			case 0: 				
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"connect tmout"); 
				iRet=0;
				break;				

			default: 			
				if(FD_ISSET(*sockfd,&mask)) 
				{ 
					err=1; 
#ifdef HAVE_QCA9531
					socklen_t len;
					len = sizeof (err);
					getsockopt(*sockfd,SOL_SOCKET,SO_ERROR,(void *)&err,&len);
#else
					errlen=1; 
					getsockopt(*sockfd,SOL_SOCKET,SO_ERROR,(char*)&err,(socklen_t *)&errlen); 
#endif
					if(err==0)
					{
						iRet=1;
						nvram_set("ser_tcpstatus","2");
						struct tm *ptm;
						time_t t;
						char  last_online[20];
						t = time(NULL);
						ptm = localtime(&t); 
						sprintf(last_online,"%04d-%02d-%02d %02d:%02d:%02d",1900+ptm->tm_year, ptm->tm_mon+1,ptm->tm_mday,ptm->tm_hour,ptm->tm_min,ptm->tm_sec);
						nvram_set("ser_lastonlinetime",last_online);

						memset(last_online, 0, 20);
						sprintf(last_online, "%lu", t);
						nvram_set("sertcp_online_time",last_online);
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"connected");
						goto connect_out;
					}
					else
						iRet=0;
				} 
                break;
		} 
	}
connect_out:
	if((iRet==0)&&(*sockfd>0))
	{
		close(*sockfd);
		*sockfd=-1;
	} 
	return (iRet);
}

static int MqttSample_RecvPkt(void *arg, void *buf, uint32_t count)
{
    int bytes = read((int)(size_t)arg, buf, count);
	APP_DUMP_BUFFER(bytes, buf);
	recv_count = bytes;
	memset(recv_message, 0, sizeof(recv_message));
	memcpy(recv_message, buf, bytes);
    return bytes;
}

static int MqttSample_SendPkt(void *arg, const struct iovec *iov, int iovcnt)
{
    int bytes;
    struct msghdr msg;
    memset(&msg, 0, sizeof(msg));
    msg.msg_iov = (struct iovec*)iov;
    msg.msg_iovlen = (size_t)iovcnt;

    /*int i=0,j=0;
    for(i=0; i<iovcnt; ++i)
	{
        char *pkg = (char*)iov[i].iov_base;
        if(iov[i].iov_len > 1024)
		{
            DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"length:%d\n", (int)iov[i].iov_len);
        }
		else
		{
            for(j=0; j<iov[i].iov_len; ++j)
                DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%02X ", pkg[j]&0xFF);
            DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"\n");
        }
    }*/
	//int iLen = msg.msg_iov[0].iov_len+msg.msg_iov[1].iov_len+msg.msg_iov[2].iov_len;
	//for(i = 0; i < msg.msg_iovlen; i++)
	{
		//APP_DUMP_BUFFER(msg.msg_iov[i].iov_len, msg.msg_iov[i].iov_base);
	}
	errno = 0;
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"-------iovcnt = %d- msg.msg_iovlen = %d\n", iovcnt, msg.msg_iovlen);
    //bytes = sendmsg((int)(size_t)arg, &msg, 0);
	bytes = sendmsg(c_sockfd, &msg, 0);
	if(bytes < 0)
	{
		if(errno != 0 && errno != 11)
		{
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"bytes = %d---c_sockfd = %d------errno = %d[%s]\n",bytes,c_sockfd,errno,strerror(errno));
			close(c_sockfd);
			c_sockfd = -1;
			nvram_unset("centerstat");
		}
	}
    return bytes;
}
//------------------------------- packet handlers -------------------------------------------
static int MqttSample_HandleConnAck(void *arg, char flags, char ret_code)
{
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Success to connect to the server, flags(%0x), code(%d).\n", flags, ret_code);
    return 0;
}

static int MqttSample_HandlePingResp(void *arg)
{
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Recv the ping response.\n");
    return 0;
}

static int MqttSample_HandlePublish(void *arg, uint16_t pkt_id, const char *topic,
                                    const char *payload, uint32_t payloadsize,
                                    int dup, enum MqttQosLevel qos)
{
    struct MqttSampleContext *ctx = (struct MqttSampleContext*)arg;
    ctx->pkt_to_ack = pkt_id;
    ctx->dup = dup;
    ctx->qos = qos;
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"dup=%d, qos=%d, id=%d\ntopic: %s\npayloadsize=%d\n", dup, qos, pkt_id, topic, payloadsize);

    //get cmdid
    //$creq/topic_name/cmdid
    memset(g_cmdid, STRLEN, 0);
    if('$' == topic[0] &&
        'c' == topic[1] &&
        'r' == topic[2] &&
        'e' == topic[3] &&
        'q' == topic[4] &&
        '/' == topic[5])
   {
        int i=6;
        while(topic[i]!='/' && i<strlen(topic))
		{
            ++i;
        }
        if(i<strlen(topic))
            memcpy(g_cmdid, topic+i+1, strlen(topic+i+1));
    }
    return 0;
}

static int MqttSample_HandlePubAck(void *arg, uint16_t pkt_id)
{
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Recv the publish ack, packet id is %d.\n", pkt_id);
    return 0;
}

static int MqttSample_HandlePubRec(void *arg, uint16_t pkt_id)
{
    struct MqttSampleContext *ctx = (struct MqttSampleContext*)arg;
    ctx->pkt_to_ack = pkt_id;
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Recv the publish rec, packet id is %d.\n", pkt_id);
    return 0;
}

static int MqttSample_HandlePubRel(void *arg, uint16_t pkt_id)
{
    struct MqttSampleContext *ctx = (struct MqttSampleContext*)arg;
    ctx->pkt_to_ack = pkt_id;
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Recv the publish rel, packet id is %d.\n", pkt_id);
    return 0;
}

static int MqttSample_HandlePubComp(void *arg, uint16_t pkt_id)
{
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Recv the publish comp, packet id is %d.\n", pkt_id);
    return 0;
}

static int MqttSample_HandleSubAck(void *arg, uint16_t pkt_id, const char *codes, uint32_t count)
{
    uint32_t i;
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Recv the subscribe ack, packet id is %d, return code count is %d:.\n", pkt_id, count);
    for(i = 0; i < count; ++i) 
	{
        unsigned int code = ((unsigned char*)codes)[i];
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"   code%d=%02x\n", i, code);
    }

    return 0;
}

static int MqttSample_HandleUnsubAck(void *arg, uint16_t pkt_id)
{
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Recv the unsubscribe ack, packet id is %d.\n", pkt_id);
    return 0;
}

static int MqttSample_HandleCmd(void *arg, uint16_t pkt_id, const char *cmdid,
                                int64_t timestamp, const char *desc, const char *cmdarg,
                                uint32_t cmdarg_len, int dup, enum MqttQosLevel qos)
{
    uint32_t i;
    struct MqttSampleContext *ctx = (struct MqttSampleContext*)arg;
    ctx->pkt_to_ack = pkt_id;
    strcpy(ctx->cmdid, cmdid);
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Recv the command, packet id is %d, cmduuid is %s, qos=%d, dup=%d.\n", pkt_id, cmdid, qos, dup);

    if(0 != timestamp) 
	{
        time_t seconds = timestamp / 1000;
        struct tm *st = localtime(&seconds);

        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"    The timestampe is %04d-%02d-%02dT%02d:%02d:%02d.%03d.\n",
               st->tm_year + 1900, st->tm_mon + 1, st->tm_mday,
               st->tm_hour, st->tm_min, st->tm_sec, (int)(timestamp % 1000));
    }
    else 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"    There is no timestamp.\n");
    }

    if(NULL != desc) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"    The description is: %s.\n", desc);
    }
    else 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"    There is no description.\n");
    }

    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"    The length of the command argument is %d, the argument is:", cmdarg_len);

    for(i = 0; i < cmdarg_len; ++i) 
	{
        const char c = cmdarg[i];
        if(0 == i % 16) 
		{
            DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"\n        ");
        }
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%02X'%c' ", c, c);
    }
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"\n");

    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"send the cmd resp with Qos=1\n");
    int err = Mqtt_PackCmdRetPkt(ctx->mqttbuf, 1, ctx->cmdid, "hello MQTT", 11, MQTT_QOS_LEVEL1,1);
    if(MQTTERR_NOERROR != err) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Critical bug: failed to pack the cmd ret packet.\n");
        return -1;
    }

    return 0;
}

//-------------------------------- Commands ------------------------------------------------------
static int MqttSample_CmdConnect(struct MqttSampleContext *ctx)
{
    int err, flags,iRet;
    struct epoll_event event;

    if(ctx->mqttfd >= 0) 
	{
        close(ctx->mqttfd);
        epoll_ctl(ctx->epfd, EPOLL_CTL_DEL, ctx->mqttfd, NULL);
    }
	//ctx->mqttfd = Onenet_Get_Mqtt_Sockfd(mosq_g);
    
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------ctx->mqttfd = %d\n",ctx->mqttfd);
    if(ctx->mqttfd < 0) 
	{
        return -1;
    }
    ctx->mqttctx->read_func_arg = (void*)(size_t)ctx->mqttfd;
    ctx->mqttctx->writev_func_arg = (void*)(size_t)ctx->mqttfd;
	c_sockfd = ctx->mqttfd;

    return 0;
}

static int MqttSample_CmdPing(struct MqttSampleContext *ctx)
{
    int err;
    err = Mqtt_PackPingReqPkt(ctx->mqttbuf);
    if(MQTTERR_NOERROR != err) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Critical bug: failed to pack the ping request packet.\n");
        return -1;
    }
    return 0;
}  
int pack_onenet_json_node(unsigned char *buf, unsigned char *devid, unsigned char type, unsigned char *data_addr, int dataval, int reptype, unsigned char *datastr)
{
	int ret = 0;
	
	unsigned char valstr[48]="";
	if(type==0)
	{
		if(dataval == 0)
		{
			sprintf(valstr, "%s", "false");
		}
		else if(dataval == 1)
		{
			sprintf(valstr, "%s", "true");
		}
		else
		{
			return 0;
		}
	}
	else if(type==1||type==2||type==3||type==4||type==5) 
	{
		sprintf(valstr, "%d", dataval);
	}
	else if(type==6) 
	{
		unsigned int a = dataval;
		float *f = &a;
		sprintf(valstr, "%f", *f);
	}
	if(reptype == kTypeFullJson)
	{
		if(strlen(devid) > 0)
		{
			if(type == 7)
			{
				ret = sprintf(buf, "{\"id\":\"%s_%s\", \"datapoints\":[{\"value\":\"%s\"}]},", devid, data_addr, datastr);
			}
			else
			{
				ret = sprintf(buf, "{\"id\":\"%s_%s\", \"datapoints\":[{\"value\":%s}]},", devid, data_addr, valstr);
			}
		}
		else
		{
			if(type == 7)
			{
				ret = sprintf(buf, "{\"id\":\"%s\", \"datapoints\":[{\"value\":\"%s\"}]},", data_addr, datastr);
			}
			else
			{
				ret = sprintf(buf, "{\"id\":\"%s\", \"datapoints\":[{\"value\":%s}]},", data_addr, valstr);
			}
		}
	}
	else if(reptype == kTypeSimpleJsonWithoutTime)
	{
		if(strlen(devid) > 0)
		{
			if(type == 7)
			{
				ret = sprintf(buf, "\"%s_%s\":\"%s\",", devid, data_addr, datastr);
			}
			else
			{
				ret = sprintf(buf, "\"%s_%s\":%s,", devid, data_addr, valstr);
			}
		}
		else
		{
			if(type == 7)
			{
				ret = sprintf(buf, "\"%s\":\"%s\",", data_addr, datastr);
			}
			else
			{
				ret = sprintf(buf, "\"%s\":%s,", data_addr, valstr);
			}
		}
	}
	else if(reptype == kTypeSimpleJsonWithTime)
	{
		time_t t;
		struct tm * lt;
		unsigned char nowtime[64]="";
		time(&t);
		lt = localtime (&t);
		memset(nowtime, 0 ,sizeof(nowtime));
		sprintf(nowtime, "%04d-%02d-%02d %02d:%02d:%02d\n",lt->tm_year+1900, lt->tm_mon+1, lt->tm_mday, lt->tm_hour, lt->tm_min, lt->tm_sec);    
		if(strlen(devid) > 0)
		{
			if(type == 7)
			{
				ret = sprintf(buf, "\"%s_%s\":{\"%s\":\"%s\"},", devid, data_addr, nowtime, datastr);
			}
			else
			{
				ret = sprintf(buf, "\"%s_%s\":{\"%s\":%s},", devid, data_addr, nowtime, valstr);
			}
		}
		else
		{
			if(type == 7)
			{
				ret = sprintf(buf, "\"%s\":{\"%s\":\"%s\"},", data_addr, nowtime, datastr);
			}
			else
			{
				ret = sprintf(buf, "\"%s\":{\"%s\":%s},", data_addr, nowtime, valstr);
			}
		}
	}

	return ret;
}
int pack_onenet_json_node_l(int reptype, char *buf)
{
	int ret = 0;
	char temp[60*10000] = "";
	char buf_bak[60*10000] = "";
	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	memcpy(buf_bak, buf, strlen(buf)-1);
	if(reptype == kTypeFullJson)
	{
		sprintf(temp, "{\"datastreams\":[%s]}", buf_bak);
	}
	else if(reptype == kTypeSimpleJsonWithoutTime)
	{
		sprintf(temp, "{%s}", buf_bak);
	}
	else if(reptype == kTypeSimpleJsonWithTime)
	{
		sprintf(temp, "{%s}", buf_bak);
	}
	memset(buf, 0, sizeof(buf));
	sprintf(buf, "%s", temp);
	ret = strlen(buf);
	//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	return ret;
}
int pack_onenet_json_node_str(unsigned char *buf, unsigned char *name, unsigned char *valstr, int reptype)
{
	int ret = 0;
	
	if(reptype == kTypeFullJson)
	{
		ret = sprintf(buf, "{\"id\":\"%s\", \"datapoints\":[{\"value\":\"%s\"}]},", name, valstr);
	}
	else if(reptype == kTypeSimpleJsonWithoutTime)
	{
		ret = sprintf(buf, "\"%s\":\"%s\",", name, valstr);
	}
	else if(reptype == kTypeSimpleJsonWithTime)
	{
		time_t t;
		struct tm * lt;
		unsigned char nowtime[64]="";
		time(&t);
		lt = localtime (&t);
		memset(nowtime, 0 ,sizeof(nowtime));
		sprintf(nowtime, "%04d-%02d-%02d %02d:%02d:%02d\n",lt->tm_year+1900, lt->tm_mon+1, lt->tm_mday, lt->tm_hour, lt->tm_min, lt->tm_sec);	 
		ret = sprintf(buf, "\"%s\":{\"%s\":\"%s\"},", name, nowtime, valstr);
	}
	return ret;
}

int Pack_Onenet_Iot_Json_Node(unsigned char *buf, int type, unsigned char *name, unsigned int val)
{
	struct timeval    tv;  
	struct timezone tz;  
	int ret = 0;
	int now_time = time(0) - 28800 - 300;
	//localtime(&tv.tv_sec); 
	unsigned char SystemTime[64] = "";
	gettimeofday(&tv, &tz);  
	sprintf(SystemTime, "%ld%03d", now_time, (tv.tv_usec/1000));
	unsigned char valstr[48]="";
	if(type==0)
	{
		if(val == 0)
		{
			sprintf(valstr, "%s", "false");
		}
		else if(val == 1)
		{
			sprintf(valstr, "%s", "true");
		}
		else
		{
			return 0;
		}
	}
	else if(type==1||type==2||type==3||type==4||type==5) 
	{
		sprintf(valstr, "%d", val);
	}
	else if(type==6) 
	{
		unsigned int a = val;
		float *f = &a;
		sprintf(valstr, "%f", *f);
	}
	ret = sprintf(buf, "\"%s\":{\"value\":%s,\"time\":%s}", name, valstr, SystemTime);

	return ret;
}

int Pack_Onenet_Iot_Json_Node_L(char *buf)
{
	int ret = 0;
	char temp[33*1000] = "";
	char buf_bak[33*1000] = "";
	if(onenet_msgId == 2147483647)
	{
		onenet_msgId = 1;
	}
	
	memcpy(buf_bak, buf, strlen(buf));
	sprintf(temp, "{\"id\":\"%ld\",\"version\":\"1.0\",\"params\":{%s}}", onenet_msgId, buf_bak);
	onenet_msgId++;
	memset(buf, 0, sizeof(buf));
	sprintf(buf, "%s", temp);
	ret = strlen(buf);
	return ret;
}
int Pack_Onenet_Studio_Json_Node_L(char *buf)
{
	int ret = 0;
	char temp[33*1000] = "";
	int now_time = time(0) - 28800 - 300;
	struct timeval    tv; 
	struct timezone tz; 
	gettimeofday(&tv, &tz); 
	
	sprintf(temp, "{\"id\":\"%ld%03d\",\"version\":\"1.0\",\"params\":{%s}}", now_time, (tv.tv_usec/1000), buf);
	memset(buf, 0, sizeof(buf));
	sprintf(buf, "%s", temp);
	ret = strlen(buf);
	return ret;
}

int mqtt_onenet_send(int aliskfd, char *buf, int len)
{
	if(aliskfd<0)
	{
		return 0;
	}
	unsigned char sendbuf[33*1000] = "";
	int sendlen = 0;
	sendbuf[sendlen++] = '(';
	memcpy(sendbuf+sendlen, buf, len-1);
	sendlen+=len;
	sendbuf[sendlen++] = ')';
	sendlen+=1;
	return send(aliskfd, sendbuf, sendlen, 0);
}
int Onenet_Iot_Mqtt_Send_v25(ct_t *ct, char *buf, int len)
{
	int ret = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	char connstat[48]="";
	sprintf(connstat, "connstat%d", ct->idx+1);
	if(ct->proto == TRNS_PROTO_ONENET_IOT)
	{
		ret = Pack_Onenet_Iot_Json_Node_L(buf);
	}
	else if(ct->proto == TRNS_PROTO_ONENET_STUDIO)
	{
        ret = Pack_Onenet_Studio_Json_Node_L(buf);
	}
	memset(p->pubtopic, 0, sizeof(p->pubtopic));
	sprintf(p->pubtopic, "$sys/%s/%s/thing/property/post", p->mqtt_username, p->clientid);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"==>len:%d, topic:%s\n",ret, p->pubtopic);
	PRINT_APP_TRACE(buf, ret);
	if(0==atoi(nvram_safe_get(connstat))) 
	{
		if(p->datastore==1) 
		{
			common_history_msg_store(ct, buf);
		}
	}
	else 
	{
		mosquitto_publish(p->mosq, NULL, p->pubtopic, ret, buf, 1, false);
	}
}
int Report_Onenet_Msg_v25(ct_t *ct, char *buf)
{
	int i = 0,j = 0,k = 0,cnum = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
#define MAXLEN 1024*99
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;
	int nodecnt=0, ret=0, maxnode = atoi(nvram_default_get("maxnode", "20"));
	ret = strlen(buf);
	list_for_each_safe(p_list, p_q, &plc_list) 
	{
		p_elm = list_entry(p_list, plc_t, chn_node);

		plc_data_node_t *elm;
		struct list_head *list;
		struct list_head *q;
		if(!(p_elm->bindcenter==0||p_elm->bindcenter==(ct->idx+1))) continue;
		list_for_each_safe(list, q, &p_elm->plc_data_list) 
		{
			elm = list_entry(list, plc_data_node_t, node);
            if(elm->iv) continue;
			if(elm->rdwr == 2) continue;
			switch(elm->datatype)
			{
				case DATA_BIT:
				{
					if(elm->cnt==1) 
					{		
						unsigned char ch = elm->databuf[0];
						unsigned char addr_num[DATA_ID_LEN+8]="";
						sprintf(addr_num ,"%s", elm->portid);
						ret+=pack_onenet_json_node(buf+ret, "", elm->datatype, addr_num, ch, p->onenet_reporttype, "");
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						nodecnt++;
					}
					else
					{
						int bitidx = get_regst_address(elm->startaddr, 0);
						int address = get_regst_address(elm->startaddr, 1);
						int addrcnt = 0;
						int bit = 0;
								
						for(j=bitidx;j<elm->cnt+bitidx;j++) 
						{
							unsigned char ch = get_bit(elm->databuf, j);
							unsigned char addr_num[DATA_ID_LEN+8]="";
									
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
							ret+=pack_onenet_json_node(buf+ret, "", elm->datatype, addr_num, ch, p->onenet_reporttype, "");
							if((nodecnt>=maxnode)||ret>=MAXLEN) 
							{
								Onenet_Mqtt_Send_v25(ct, buf, ret);
								ret = 0;
								nodecnt = 0;
								usleep(200000);
								memset(buf, 0, sizeof(buf));
							}
							nodecnt++;
						}	
					}
					break;
				}
				case DATA_UINT8:
				{
							
					for(j=0;j<elm->cnt;j++) 
					{
							unsigned char ch = elm->databuf[j];
							unsigned char addr_num[DATA_ID_LEN+8]="";
							if(elm->cnt!=1) 
							{
								sprintf(addr_num ,"%s%d", elm->portid, j+1);
							}
							else 
							{
								sprintf(addr_num ,"%s", elm->portid);
							}
							ret+=pack_onenet_json_node(buf+ret, "", elm->datatype, addr_num, ch, p->onenet_reporttype, "");
							if((nodecnt>=maxnode)||ret>=MAXLEN) 
							{
								Onenet_Mqtt_Send_v25(ct, buf, ret);
								ret = 0;
								nodecnt = 0;
								usleep(200000);
								memset(buf, 0, sizeof(buf));
							}
							nodecnt++;
					}
					break;
				}
				case DATA_INT16:
				{
					int offset = 0;
						//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"elm->cnt:%d",  elm->cnt);
					for(j=0;j<elm->cnt;j++) 
					{
						short dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 2);offset+=2;
						dataval = htons(dataval);	
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
							
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						ret+=pack_onenet_json_node(buf+ret, "", elm->datatype, addr_num, dataval, p->onenet_reporttype, "");
						if((nodecnt>=maxnode)||ret>=MAXLEN)
						{
								Onenet_Mqtt_Send_v25(ct, buf, ret);
								ret = 0;
								nodecnt = 0;
								usleep(200000);
								memset(buf, 0, sizeof(buf));
						}
						nodecnt++;
					}
					break;
				}
				case DATA_UINT16:
				{
						int offset = 0;
							//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"elm->cnt:%d",  elm->cnt);
						for(j=0;j<elm->cnt;j++) 
						{
							unsigned short dataval = 0;
							memcpy(&dataval, &elm->databuf[offset], 2);offset+=2;
							dataval = htons(dataval);	
							unsigned char addr_num[DATA_ID_LEN+8]="";
							if(elm->cnt!=1) 
							{
								sprintf(addr_num ,"%s%d", elm->portid, j+1);
								
							}
							else 
							{
								sprintf(addr_num ,"%s", elm->portid);
							}
							ret+=pack_onenet_json_node(buf+ret, "", elm->datatype, addr_num, dataval, p->onenet_reporttype, "");
							if((nodecnt>=maxnode)||ret>=MAXLEN)
							{
									Onenet_Mqtt_Send_v25(ct, buf, ret);
									ret = 0;
									nodecnt = 0;
									usleep(200000);
									memset(buf, 0, sizeof(buf));
							}
							nodecnt++;
						}
						break;
				}
				case DATA_INT32:
				{
					int offset = 0;
					for(j=0;j<elm->cnt;j++) 
					{
						int dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 4);offset+=4;
						dataval= htonl(dataval);
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						ret+=pack_onenet_json_node(buf+ret, "", elm->datatype, addr_num, dataval, p->onenet_reporttype, "");
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						nodecnt++;
					}
					break;
				}
				case DATA_UINT32:
				{
					int offset = 0;
					for(j=0;j<elm->cnt;j++) 
					{
						unsigned int dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 4);offset+=4;
						dataval= htonl(dataval);
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						ret+=pack_onenet_json_node(buf+ret, "", elm->datatype, addr_num, dataval, p->onenet_reporttype, "");
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						nodecnt++;
					}
					break;
				}
				case DATA_FLOAT:
				{
					int offset = 0;
					for(j=0;j<elm->cnt;j++) 
					{
						long int dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 4);offset+=4;
						dataval= htonl(dataval);
						float *tmpf = &dataval;
						float tmpf1 = *tmpf;
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						ret+=pack_onenet_json_node(buf+ret, "", elm->datatype, addr_num, dataval, p->onenet_reporttype, "");
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						nodecnt++;
					}
					break;
				}
				case DATA_STRING:
				{
					int offset = 0;
					uint8_t addr_num[DATA_ID_LEN+8]="", value[1024] = "";
					sprintf(addr_num ,"%s", elm->portid);
					memcpy(value, &elm->databuf[offset], elm->datalen);
					APP_DUMP_BUFFER(elm->datalen, value);
					ret+=pack_onenet_json_node(buf+ret, "", elm->datatype, addr_num, 0, p->onenet_reporttype, value);
					if((nodecnt>=maxnode)||ret>=MAXLEN) 
					{
						Onenet_Mqtt_Send_v25(ct, buf, ret);
						ret = 0;
						nodecnt = 0;
						usleep(200000);
						memset(buf, 0, sizeof(buf));
					}
					nodecnt++;
					break;
				}
			}
		}
	}
	return ret;
}

int Report_Onenet_Iot_Msg_v25(ct_t *ct, char *buf)
{
	int i = 0,j = 0,k = 0,cnum = 0;
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");

#define MAXLEN 1024*99
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;
	int nodecnt=0, ret=0, maxnode = atoi(nvram_default_get("maxnode", "20"));
	ret = strlen(buf);
	list_for_each_safe(p_list, p_q, &plc_list) 
	{
		p_elm = list_entry(p_list, plc_t, chn_node);

		plc_data_node_t *elm;
		struct list_head *list;
		struct list_head *q;
		if(!(p_elm->bindcenter==0||p_elm->bindcenter==(ct->idx+1))) continue;
		list_for_each_safe(list, q, &p_elm->plc_data_list) 
		{
			elm = list_entry(list, plc_data_node_t, node);
            if(elm->iv) continue;
			if(elm->rdwr == 2) continue;
			switch(elm->datatype)
			{
				case DATA_BIT:
				{
					if(elm->cnt==1) 
					{		
						unsigned char ch = elm->databuf[0];
						unsigned char addr_num[DATA_ID_LEN+8]="";
						sprintf(addr_num ,"%s", elm->portid);
						ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, ch);
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---");
							Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						nodecnt++;
					}
					else
					{
						int bitidx = get_regst_address(elm->startaddr, 0);
						int address = get_regst_address(elm->startaddr, 1);
						int addrcnt = 0;
						int bit = 0;
								
						for(j=bitidx;j<elm->cnt+bitidx;j++) 
						{
							unsigned char ch = get_bit(elm->databuf, j);
							DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"bitidx=%d, ch=%d", bitidx, ch);
							unsigned char addr_num[DATA_ID_LEN+8]="";
									
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
							ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, ch);
							if((nodecnt>=maxnode)||ret>=MAXLEN) 
							{
								DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---");
								Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
								ret = 0;
								nodecnt = 0;
								usleep(200000);
								memset(buf, 0, sizeof(buf));
							}
							nodecnt++;
						}	
					}
					break;
				}
				case DATA_UINT8:
				{
							
					for(j=0;j<elm->cnt;j++) 
					{
							unsigned char ch = elm->databuf[j];
							DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"ch=%d", ch);
							unsigned char addr_num[DATA_ID_LEN+8]="";
							if(elm->cnt!=1) 
							{
								sprintf(addr_num ,"%s%d", elm->portid, j+1);
							}
							else 
							{
								sprintf(addr_num ,"%s", elm->portid);
							}
							ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, ch);
							if((nodecnt>=maxnode)||ret>=MAXLEN) 
							{
								DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---");
								Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
								ret = 0;
								nodecnt = 0;
								usleep(200000);
								memset(buf, 0, sizeof(buf));
							}
							nodecnt++;
					}
					break;
				}
				case DATA_INT16:
				{
					int offset = 0;
						//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"elm->cnt:%d",  elm->cnt);
					for(j=0;j<elm->cnt;j++) 
					{
						short dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 2);offset+=2;
						dataval = htons(dataval);	
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
							
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s:%d", elm->portid, dataval);
						ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, dataval);
						if((nodecnt>=maxnode)||ret>=MAXLEN)
						{
								DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---");
								Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
								ret = 0;
								nodecnt = 0;
								usleep(200000);
								memset(buf, 0, sizeof(buf));
						}
						nodecnt++;
					}
					break;
				}
				case DATA_UINT16:
				{
						int offset = 0;
							//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"elm->cnt:%d",  elm->cnt);
						for(j=0;j<elm->cnt;j++) 
						{
							unsigned short dataval = 0;
							memcpy(&dataval, &elm->databuf[offset], 2);offset+=2;
							dataval = htons(dataval);	
							unsigned char addr_num[DATA_ID_LEN+8]="";
							if(elm->cnt!=1) 
							{
								sprintf(addr_num ,"%s%d", elm->portid, j+1);
								
							}
							else 
							{
								sprintf(addr_num ,"%s", elm->portid);
							}
							DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s:%d", elm->portid, dataval);
							ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, dataval);
							if((nodecnt>=maxnode)||ret>=MAXLEN)
							{
									DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---");
									Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
									ret = 0;
									nodecnt = 0;
									usleep(200000);
									memset(buf, 0, sizeof(buf));
							}
							nodecnt++;
						}
						break;
				}
				case DATA_INT32:
				{
					int offset = 0;
					for(j=0;j<elm->cnt;j++) 
					{
						int dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 4);offset+=4;
						dataval= htonl(dataval);
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s%d:%d", elm->portid, j, dataval);
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, dataval);
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						nodecnt++;
					}
					break;
				}
				case DATA_UINT32:
				{
					int offset = 0;
					for(j=0;j<elm->cnt;j++) 
					{
						unsigned int dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 4);offset+=4;
						dataval= htonl(dataval);
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s%d:%d", elm->portid, j, dataval);
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, dataval);
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						nodecnt++;
					}
					break;
				}
				case DATA_FLOAT:
				{
					int offset = 0;
					for(j=0;j<elm->cnt;j++) 
					{
						long int dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 4);offset+=4;
						dataval= htonl(dataval);
						float *tmpf = &dataval;
						float tmpf1 = *tmpf;
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"%s%d:%f", elm->portid, j, tmpf1);
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, dataval);
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						nodecnt++;
					}
					break;
				}
				case DATA_STRING:
				{
					int offset = 0;
					uint8_t addr_num[DATA_ID_LEN+8]="", value[1024] = "";
					sprintf(addr_num ,"%s", elm->portid);
					memcpy(value, &elm->databuf[offset], elm->datalen);
					APP_DUMP_BUFFER(elm->datalen, value);
					ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, 0);
					if((nodecnt>=maxnode)||ret>=MAXLEN) 
					{
						Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
						ret = 0;
						nodecnt = 0;
						usleep(200000);
						memset(buf, 0, sizeof(buf));
					}
					nodecnt++;
					break;
				}
			}
		}
	}
	//strcat(buf, "}}");
	//ret+=sprintf(buf+ret-1,"}}");
	PRINT_APP_TRACE(buf, ret);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG,"---");
	return ret;
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------buf = %s\n",buf);
}

int Onenet_Iot_Change_Send_v25(ct_t *ct, char *buf, int len)
{
	int ret = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
    ct_ali_iot_t *ali = ct->pa.mqtt_s.ali;
    char connstat[48]="";
	sprintf(connstat, "connstat%d", ct->idx+1);
    char connect_type[128] = "";
	sprintf(connect_type, "connect_type%d", ct->idx+1);
    if(nvram_match(connect_type, "1"))
	{
        ret = Pack_Onenet_Suvdev_Json_Node_L(ct, buf);
	}
    else
    {
	    ret = Pack_Onenet_Iot_Json_Node_L(buf);
    }
	PRINT_APP_TRACE(buf, ret);

	if(0==atoi(nvram_safe_get(connstat))) 
	{
		if(p->datastore==1) 
		{
			common_history_msg_store(ct, buf);
		}
	}
	else 
	{
        if(ret > 0)
        {
            if(nvram_match(connect_type, "1"))
    	    {
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n",ret, ali->property_pack_post);
        		mosquitto_publish(p->mosq, NULL, ali->property_pack_post, ret, buf, 1, false);
            }
            else
            {
                DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n",ret, p->pubtopic);
        		mosquitto_publish(p->mosq, NULL, p->pubtopic, ret, buf, 1, false);
            }
        }
	}
}
float Onenet_get_CPU_Utilizationrate()
{
	FILE *fp;
    char buf[128];
    char cpu[5];
    long int user,nice,sys,idle,iowait,irq,softirq;
    long int all1,all2,idle1,idle2;
    float usage;

    //while(1)
    {
        fp = fopen("/proc/stat","r");
        if(fp == NULL)
        {
            DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"fopen:/proc/stat fail!");
        }
        fgets(buf,sizeof(buf),fp);
        sscanf(buf,"%s%d%d%d%d%d%d%d",cpu,&user,&nice,&sys,&idle,&iowait,&irq,&softirq);
        all1 = user+nice+sys+idle+iowait+irq+softirq;
        idle1 = idle;
        rewind(fp);
        /*第二次取数据*/
        sleep(1);
        memset(buf,0,sizeof(buf));
        cpu[0] = '\0';
        user=nice=sys=idle=iowait=irq=softirq=0;
        fgets(buf,sizeof(buf),fp);

        sscanf(buf,"%s%d%d%d%d%d%d%d",cpu,&user,&nice,&sys,&idle,&iowait,&irq,&softirq);

        all2 = user+nice+sys+idle+iowait+irq+softirq;
        idle2 = idle;

        usage = (float)(all2-all1-(idle2-idle1)) / (all2-all1)*10000;

        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"all=%d\n",all2-all1);
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"ilde=%d\n",all2-all1-(idle2-idle1));
		usage /= 100;
        //DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"cpu use = %.2f\%\n",usage);
        if(usage > 100)
    	{
    		usage = 100.00;
    	}
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"=======================\n");

        fclose(fp);
    }
	return usage;
}
int Onenet_get_MEM_Utilizationrate()
{
	FILE *fp;
    char buf[128];
    char mem[5];
	char mem_free[32] = "";
	char *num = NULL;
	int ret = 0;
    //while(1)
    {
        fp = fopen("/proc/meminfo","r");
        if(fp == NULL)
        {
            DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"fopen:/proc/meminfo fail!");
        }
		while(fgets(buf, sizeof(buf), fp)) 
		{
			num = strstr(buf, "MemFree");
			if(num != NULL)
			{
				memcpy(mem_free, buf+18, 6);
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------mem_free = %s\n",mem_free);
				ret = atoi(mem_free);
				break;
			}
		}
		//free(num);
        fclose(fp);
    }
	return ret;
}
int Onenet_get_Flash_Utilizationrate()
{
	FILE *fp;
    char buf[128];
    char mem[5];
	char mem_free[32] = "";
	char *num = NULL;
	int ret = 0;
	const char * split = " ";
	char * p;
	int i = 0;
	system("df /tmp > /tmp/root/flash");
    //while(1)
    {
        fp = fopen("/tmp/root/flash","r");
        if(fp == NULL)
        {
            DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"fopen:/tmp/root/flash fail!,[errno = %d:%s]", errno, strerror(errno));
        }
		while(fgets(buf, sizeof(buf), fp)) 
		{
			num = strstr(buf, "tmpfs");
			if(num != NULL)
			{
				p = strtok (num, split);
				while(p!=NULL) 
				{
					DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL, "%s\n",p);
					if( i == 3)
					{
						ret = atoi(p);
						break;
					}
					p = strtok(NULL,split);
					i++;
				}
			}
		}
		//free(num);
        fclose(fp);
    }
	return ret;
}
long long Onenet_c2i(char ch)  
{  
        // 如果是数字，则用数字的ASCII码减�?8, 如果ch = '2' ,�?'2' - 48 = 2  
        if(isdigit(ch))  
                return ch - 48;  
  
        // 如果是字母，但不是A~F,a~f则返�? 
        if( ch < 'A' || (ch > 'F' && ch < 'a') || ch > 'z' )  
                return -1;  
  
        // 如果是大写字母，则用数字的ASCII码减�?5, 如果ch = 'A' ,�?'A' - 55 = 10  
        // 如果是小写字母，则用数字的ASCII码减�?7, 如果ch = 'a' ,�?'a' - 87 = 10  
        if(isalpha(ch))  
                return isupper(ch) ? ch - 55 : ch - 87;  
  
        return -1;  
}  
long long Onenet_hex2dec2(char *hex)  
{  
        int len;  
        long long num = 0;  
        long long temp;  
        int bits;  
        int i;  
          
        // 此例�?hex = "1de" 长度�?, hex是main函数传递的  
        len = strlen(hex);  
  
        for (i=0, temp=0; i<len; i++, temp=0)  
        {  
                // 第一次：i=0, *(hex + i) = *(hex + 0) = '1', 即temp = 1  
                // 第二次：i=1, *(hex + i) = *(hex + 1) = 'd', 即temp = 13  
                // 第三次：i=2, *(hex + i) = *(hex + 2) = 'd', 即temp = 14  
                temp = Onenet_c2i( *(hex + i) );  
                // 总共3位，一�?6进制位用 4 bit保存  
                // 第一次：'1'为最高位，所以temp左移 (len - i -1) * 4 = 2 * 4 = 8 �? 
                // 第二次：'d'为次高位，所以temp左移 (len - i -1) * 4 = 1 * 4 = 4 �? 
                // 第三次：'e'为最低位，所以temp左移 (len - i -1) * 4 = 0 * 4 = 0 �? 
                bits = (len - i - 1) * 4;  
                temp = temp << bits;  
  
                // 此处也可以用 num += temp;进行累加  
                num = num | temp;  
        }  
  
        // 返回结果  
        return num;  
} 
void Onenet_replace(char *oldstr, char *newstr, char *oldsubstr, char *newsubstr)
{
	int i, j;
	int nLen = strlen(oldstr);
	int nLenSub = strlen(oldsubstr);
	for(i=0, j=0; i<nLen;)
	{
		if(0 == strncmp(oldstr+i, oldsubstr, nLenSub))
		{
			strcat(newstr+j, newsubstr);
			j += strlen(newsubstr);
			i += nLenSub;
		}
		else
		{
			newstr[j++] = oldstr[i++];
		}
	}
}
void Onenet_remove_char(char *ch)
{
	char *c;
	while (*ch != '\"')
	{
		if (*ch == '\0')
		{
			return;
		}
		ch++;
	}

	c = ch + 1;
	while (c == '\"')
	{
		c++;
	}
	while (*c != '\0')
	{
		if (*c != '\"')
		{
			*ch = *c;
			*c = '\"';
			ch++;
		}
		c++;
	}
	*ch = '\0';
	return;
}

int Pack_OneNET_LBS(char *buf)
{
	int ret = 0;
	long long lac = 0;
	char onenet_lac[16] = "";
	char lac_str[5] = "";
	sprintf(onenet_lac, "%s", nvram_safe_get("onenet_lac"));
	Onenet_remove_char(onenet_lac);
	sprintf(lac_str, "%s", onenet_lac);
	lac = Onenet_hex2dec2(lac_str);
	char cid_str[32] = "", cid_s[8] = "";
	sprintf(cid_str, "%s", nvram_safe_get("onenet_cell_id"));
	memcpy(cid_s, cid_str, 4);
	long long cid = Onenet_hex2dec2(cid_s);
	int dbm = 0;
	int i = atoi(nvram_default_get("dbm", "99"));
	if( i >= 0 && i <= 31)
		dbm = 51 + (31 - i) * 2;
	else if(i < 99)
		dbm = 51;
	else if(i == 99)
		dbm = 113;
	else if(i >= 100 && i <= 191)
	{
		dbm= 116 - i + 100;
	}
	else 
	{
		dbm = 116;
	}
	ret = sprintf(buf, "\"$OneNET_LBS\":{\"value\":[{\"mnc\":%d,\"mcc\":%d,\"lac\":%lld,\"cid\":%lld,\"networkType\":%s,\"ss\":%d,\"signalLength\":%d,\"ta\":%s,\"flag\":%s}]}", 
		atoi(nvram_default_get("onenet_mnc", "0")),
		atoi(nvram_default_get("onenet_mcc", "0")),
		lac,
		cid,
		nvram_default_get("networkType", "0"),
		dbm,
		dbm,
		nvram_default_get("ta", "1"),
		nvram_default_get("flag", "10"));
	/*nvram_unset("onenet_lac");
	nvram_unset("onenet_cell_id");
	nvram_unset("onenet_mnc");
	nvram_unset("onenet_mcc");
	nvram_unset("networkType");*/
	return ret;
}
int OneBox_Info01(char *buf)
{
	int ret = 0;
	ret = sprintf(buf, "\"OneBox_Info01\":{\"value\":{\"product_name\":\"%s\",\"manufacturer\":\"%s\",\"moduleManufacturer\":\"%s\",\"moduleType\":\"%s\",\"moduleVersion\":\"%s\",\"cpuModel\":\"%s\",\"ramSize\":%s,\"flashSize\":%s,\"mac\":\"%s\"}}", 
#ifdef HAVE_FNR100
		"G5000-B01",
#elif HAVE_FNR200
		"G5000-A04",
#elif HAVE_FNR120
		"G5000-A06",
#else
		"G100",
#endif
		"Four-Faith",
		nvram_safe_get("moduleManufacturer"),
		nvram_safe_get("moduleType"),
		nvram_safe_get("moduleVersion"),
#ifdef HAVE_FNR100
		"ARMv7 Processor rev 5 (v7l)",
		"506196",
		"253096",
#elif HAVE_FNR120
		"ARMv7 Processor rev 5 (v7l)",
		"506288",
		"253144",
#elif HAVE_FNR200
		"ARMv7 Processor rev 5 (v7l)",
		"506196",
		"253096",
#else
		"MIPS 1004Kc V2.15",
		"513180",
		"256588",	
#endif
		nvram_safe_get("5g_mac"));
	return ret;
}
int OneBox_Info02(char *buf)
{
	int ret = 0;
	ret = sprintf(buf, "\"OneBox_Info02\":{\"value\":{\"hardwareVersion\":\"%s\",\"softwareVersion\":\"%s\",\"imei\":\"%s\",\"imsi\":\"%s\",\"iccid\":\"%s\"}}", 
#ifdef HAVE_FNR100
		"5G-NR100 V1.1",
#elif HAVE_FNR120
		"5G-NR120 V1.1",
#elif HAVE_FNR200
		"5G-NR200 V1.1",
#else
		"FG100 V1.0",
#endif
		nvram_default_get("softwareVersion", "V1.0"),
		nvram_default_get("imei", "0"),
		nvram_default_get("imsi", "0"),
		nvram_default_get("iccid", "0"));
	return ret;
}
long long OneBox_NetInfo01(char *buf)
{
	int ret = 0;
    char *pNetwork;
    if(nvram_match("dobkupwan" ,"1"))
    {
        pNetwork = nvram_safe_get("bkup_network");
    }
    else
    {
        pNetwork = nvram_safe_get("network");
    }
    #if 0
    float sinr = 0;
    if(pNetwork && (strstr(pNetwork, "NR") || strstr(pNetwork, "SA")))
    {
        char *ptmpVal;
        if(nvram_match("dobkupwan" ,"1"))
        {
            ptmpVal = nvram_safe_get("bkup_5gsinr");
            if(strlen(ptmpVal) > 0)
            {
                if(nvram_match("current_module_name","FM150"))
                {
                    sinr = (atoi(ptmpVal) - 1) / 2 - 23;
                }
                else if(nvram_match("current_module_name","MH5000-32") || nvram_match("current_module_name","MH5000"))
                {
                    sinr = (atoi(ptmpVal) - 1) / 5 - 20;
                }
                else if(nvram_match("current_module_name","RM500Q"))
                {
                    sinr = atoi(ptmpVal);
                }
            }
        }
        else
        {
            ptmpVal = nvram_safe_get("5gsinr");
            if(nvram_match("current_module_name","FM150"))
            {
                sinr = (atoi(ptmpVal) - 1) / 2 - 23;
            }
            else if(nvram_match("current_module_name","MH5000-32") || nvram_match("current_module_name","MH5000"))
            {
                sinr = (atoi(ptmpVal) - 1) / 5 - 20;
            }
            else if(nvram_match("current_module_name","RM500Q"))
            {
                sinr = atoi(ptmpVal);
            }
        }
    }
    else if(pNetwork && strstr(pNetwork, "LTE"))
    {
        char *ptmpVal;
        if(nvram_match("dobkupwan" ,"1"))
        {
            ptmpVal = nvram_safe_get("bkup_sinr");
            if(strlen(ptmpVal) > 0)
            {
                if(nvram_match("current_module_name","FM150"))
                {
                    sinr = atoi(ptmpVal) / 2;
                }
                else if(nvram_match("current_module_name","MH5000-32") || nvram_match("current_module_name","MH5000"))
                {
                    sinr = (atoi(ptmpVal) - 1) / 5 - 20;
                }
                else if(nvram_match("current_module_name","RM500Q"))
                {
                    sinr = atoi(ptmpVal) * 2 - 20;
                }
            }
        }
        else
        {
            ptmpVal = nvram_safe_get("sinr");
            if(nvram_match("current_module_name","FM150"))
            {
                sinr = atoi(ptmpVal) / 2;
            }
            else if(nvram_match("current_module_name","MH5000-32") || nvram_match("current_module_name","MH5000"))
            {
                sinr = (atoi(ptmpVal) - 1) / 5 - 20;
            }
            else if(nvram_match("current_module_name","RM500Q"))
            {
                sinr = atoi(ptmpVal) * 2 - 20;
            }
        }
    }
    #endif
	ret = sprintf(buf, "\"OneBox_NetInfo01\":{\"value\":{\"downlinkSINR\":%s}}", 
		nvram_default_get("onenet_sinr", "0"));
	/*ret = sprintf(buf, "\"OneBox_NetInfo01\":{\"value\":{\"downlinkSINR\":%s,\"downlinkCQI\":%s,\"uplinkMCS\":%s,\"downlinkMCS\":%s,\"downlinkBLER\":%s,\"DevTransPower\":%s,\"uplinkPeakRate\":%s,\"downlinkPeakRate\":%s,\"uplinkAverageRate\":%s,\"downlinkAverageRate\":%s}}", 
		nvram_safe_get("downlinkSINR"),
		nvram_safe_get("downlinkCQI"),
		nvram_safe_get("uplinkMCS"),
		nvram_safe_get("downlinkMCS"),
		nvram_safe_get("downlinkBLER"),
		nvram_safe_get("DevTransPower"),
		nvram_safe_get("uplinkPeakRate"),
		nvram_safe_get("downlinkPeakRate"),
		nvram_safe_get("uplinkAverageRate"),
		nvram_safe_get("downlinkAverageRate"));*/
	return ret;
}
long long OneBox_NetInfo02(char *buf)
{
	int ret = 0;
	long long Pacific_cell_id = Onenet_hex2dec2(nvram_default_get("onenet_cell_id", "0"));
	long long Pacific_MonscPCI = Onenet_hex2dec2(nvram_default_get("onenet_MonscPCI", "0"));
	long long Pacific_arfcn = Onenet_hex2dec2(nvram_default_get("onenet_arfcn", "0"));
	char APN_DNN[256] = "";
	char APN_old[256] = "";
	char APN_new[256] = "";
	sprintf(APN_old, "%s", nvram_default_get("APN_DNN", "0"));
	Onenet_replace(APN_old, APN_new, "+", ";");
	Onenet_remove_char(APN_new);
	memcpy(APN_DNN, APN_new, strlen(APN_new)-1);
	ret = sprintf(buf, "\"OneBox_NetInfo02\":{\"value\":{\"cellID\":%lld,\"sliceID\":%s,\"PCI\":%lld,\"sysmode\":\"%s\",\"CellEARFCN\":%lld,\"cellBandwidth\":%s,\"APN_DNN\":\"%s\"}}", 
		Pacific_cell_id,
		nvram_default_get("onenet_sliceID", "0"),
		Pacific_MonscPCI,
		nvram_default_get("onenet_rat", "NR"),
		Pacific_arfcn,
		nvram_default_get("onenet_bandwidth", "0"),
		APN_DNN);
	nvram_unset("onenet_rat");
	return ret;
}
int OneBox_Services01(char *buf)
{
	int ret = 0;
	ret = sprintf(buf, "\"OneBox_Services01\":{\"value\":{\"serviceID\":\"%s\",\"avgNwkDelay\":\"%s\",\"maxNwkDelay\":\"%s\",\"businessRate\":\"%s\",\"packetLostNumber\":\"%s\",\"avgNwkPackLostRate\":\"%s\",\"tcpConnectCnt\":\"%s\",\"tcpConnectReachCnt\":\"%s\",\"avgTcpConnectCost\":\"%s\",\"TCPPacketLostRate\":\"%s\"}}", 
		nvram_safe_get("serviceID"),
		nvram_safe_get("avgNwkDelay"),
		nvram_safe_get("maxNwkDelay"),
		nvram_safe_get("businessRate"),
		nvram_safe_get("packetLostNumber"),
		nvram_safe_get("avgNwkPackLostRate"),
		nvram_safe_get("tcpConnectCnt"),
		nvram_safe_get("tcpConnectReachCnt"),
		nvram_safe_get("avgTcpConnectCost"),
		nvram_safe_get("TCPPacketLostRate"));
	return ret;
}
int OneBox_Services02(char *buf)
{
	int ret = 0;
	ret = sprintf(buf, "\"OneBox_Services02\":{\"value\":{\"avgTcpDownloadThroughput\":\"%s\",\"maxTcpDownloadThroughput\":\"%s\",\"minTcpDownloadThroughput\":\"%s\",\"avgTcpRetranRate\":\"%s\",\"maxTcpRetranRate\":\"%s\",\"avgTcpOutoforderRate\":\"%s\",\"maxTcpOutoforderRate\":\"%s\",\"avgUdpDownloadThroughput\":\"%s\",\"maxUdpDownloadThroughput\":\"%s\",\"minUdpDownloadThroughput\":\"%s\"}}", 
		nvram_safe_get("avgTcpDownloadThroughput"),
		nvram_safe_get("maxTcpDownloadThroughput"),
		nvram_safe_get("minTcpDownloadThroughput"),
		nvram_safe_get("avgTcpRetranRate"),
		nvram_safe_get("maxTcpRetranRate"),
		nvram_safe_get("avgTcpOutoforderRate"),
		nvram_safe_get("maxTcpOutoforderRate"),
		nvram_safe_get("avgUdpDownloadThroughput"),
		nvram_safe_get("maxUdpDownloadThroughput"),
		nvram_safe_get("minUdpDownloadThroughput"));
	return ret;
}
int OneBox_Services03(char *buf)
{
	int ret = 0;
	ret = sprintf(buf, "\"OneBox_Services03\":{\"value\":{\"rtpCnt\":\"%s\",\"maxRtpJitter\":\"%s\",\"rtpDuplicationCnt\":\"%s\",\"rtpDuplicationRatio\":\"%s\",\"rtpDisorderCnt\":\"%s\",\"rtpDisorderRatio\":\"%s\",\"rtpContinuityLossCnt\":\"%s\",\"minRtpNoLossTime\":\"%s\",\"avgHttpSessionCost\":\"%s\",\"httpReqTimeoutCnt\":\"%s\"}}", 
		nvram_safe_get("rtpCnt"),
		nvram_safe_get("maxRtpJitter"),
		nvram_safe_get("rtpDuplicationCnt"),
		nvram_safe_get("rtpDuplicationRatio"),
		nvram_safe_get("rtpDisorderCnt"),
		nvram_safe_get("rtpDisorderCnt"),
		nvram_safe_get("rtpDisorderRatio"),
		nvram_safe_get("rtpContinuityLossCnt"),
		nvram_safe_get("minRtpNoLossTime"),
		nvram_safe_get("avgHttpSessionCost"),
		nvram_safe_get("httpReqTimeoutCnt"));
	return ret;
}
int OneBox_Services04(char *buf)
{
	int ret = 0;
	ret = sprintf(buf, "\"OneBox_Services04\":{\"value\":{\"httpReqErrCnt\":\"%s\",\"httpReqNonResponseCnt\":\"%s\"}}", 
		nvram_safe_get("httpReqErrCnt"),
		nvram_safe_get("httpReqNonResponseCnt"));
	return ret;
}
int OneBox_Status(char *buf)
{
	int ret = 0;
	int RAM = 0, Flash = 0;
	unsigned char localTime[128] = "";
	struct tm *t;
	time_t tt;
	time(&tt);
	t = localtime(&tt);
	sprintf(localTime, "%4d-%02d-%02d-%02d-%02d-%02d", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec);
	char cmd[512] = "cat /proc/uptime| awk -F. '{run_days=$1 / 86400;run_hour=($1 % 86400)/3600;run_minute=($1 % 3600)/60;run_second=$1 % 60;DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,\"%02dd%02dh%02dm%02ds\",run_days,run_hour,run_minute,run_second)}' > /tmp/root/runTime";
	system(cmd);
	char runTime[128]="";
	FILE *fp = fopen("/tmp/root/runTime","r");
	if(!fp)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "/tmp/root/runTime open fail[errno = %d:%s]\n",errno, strerror(errno));
		sprintf(runTime , "%s", "xxdxxhxxmxxs");
	}
	else
	{
		fgets(runTime,sizeof(runTime),fp);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "runTime = %s\n",runTime);
		fclose(fp);
		//unlink("/tmp/root/runTime");
	}
	RAM = Onenet_get_MEM_Utilizationrate();
	Flash = Onenet_get_Flash_Utilizationrate();
	ret = sprintf(buf, "\"OneBox_Status\":{\"value\":{\"localTime\":\"%s\",\"runTime\":\"%s\",\"CPU\":%.2f,\"RAM\":%ld,\"Flash\":%ld}}", 
		localTime,
		runTime,
		Onenet_get_CPU_Utilizationrate(),
		RAM,
		Flash);
	return ret;
}
int downlinkRSRP(char *buf)
{
	int ret = 0;
	int cmcc = 0;
	int cucc = 0;
	int ctcc = 0;
    #if 0
    char *pNetwork;
    if(nvram_match("dobkupwan" ,"1"))
    {
        pNetwork = nvram_safe_get("bkup_network");
    }
    else
    {
        pNetwork = nvram_safe_get("network");
    }
    float rsrp = 0;
    if(pNetwork && (strstr(pNetwork, "NR") || strstr(pNetwork, "SA")))
    {
        char *ptmpVal;
        if(nvram_match("dobkupwan" ,"1"))
        {
            ptmpVal = nvram_safe_get("bkup_5grsrp");
            if(strlen(ptmpVal) > 0)
            {
                if(nvram_match("current_module_name","FM150"))
                {
                    rsrp = atoi(ptmpVal) - 157;
                }
                else if(nvram_match("current_module_name","MH5000-32") || nvram_match("current_module_name","MH5000"))
                {
                    rsrp = atoi(ptmpVal) - 141;
                }
                else if(nvram_match("current_module_name","RM500Q"))
                {
                    rsrp = atoi(ptmpVal);
                }
            }
        }
        else
        {
            ptmpVal = nvram_safe_get("5grsrp");
            if(nvram_match("current_module_name","FM150"))
            {
                rsrp = atoi(ptmpVal) - 157;
            }
            else if(nvram_match("current_module_name","MH5000-32") || nvram_match("current_module_name","MH5000"))
            {
                rsrp = atoi(ptmpVal) - 141;
            }
            else if(nvram_match("current_module_name","RM500Q"))
            {
                rsrp = atoi(ptmpVal);
            }
        }
    }
    else if(pNetwork && strstr(pNetwork, "LTE"))
    {
        char *ptmpVal;
        if(nvram_match("dobkupwan" ,"1"))
        {
            ptmpVal = nvram_safe_get("bkup_rsrp");
            if(strlen(ptmpVal) > 0)
            {
                if(nvram_match("current_module_name","FM150"))
                {
                    rsrp = atoi(ptmpVal) - 141;
                }
                else if(nvram_match("current_module_name","MH5000-32") || nvram_match("current_module_name","MH5000"))
                {
                    rsrp = atoi(ptmpVal) - 141;
                }
                else if(nvram_match("current_module_name","RM500Q"))
                {
                    rsrp = atoi(ptmpVal);
                }
            }
        }
        else
        {
            ptmpVal = nvram_safe_get("rsrp");
            if(nvram_match("current_module_name","FM150"))
            {
                rsrp = atoi(ptmpVal) - 141;
            }
            else if(nvram_match("current_module_name","MH5000-32") || nvram_match("current_module_name","MH5000"))
            {
                rsrp = atoi(ptmpVal) - 141;
            }
            else if(nvram_match("current_module_name","RM500Q"))
            {
                rsrp = atoi(ptmpVal);
            }
        }
    }
    #endif
	if(nvram_match("oper_mode", "1"))
	{
		cmcc = atoi(nvram_default_get("onenet_rsrp", "0"));
	}
	else if(nvram_match("oper_mode", "2"))
	{
		cucc = atoi(nvram_default_get("onenet_rsrp", "0"));
	}
	else if(nvram_match("oper_mode", "3"))
	{
		ctcc = atoi(nvram_default_get("onenet_rsrp", "0"));
	}
	else
	{
		cmcc = atoi(nvram_default_get("onenet_rsrp", "0"));
		cucc = atoi(nvram_default_get("onenet_rsrp", "0"));
		ctcc = atoi(nvram_default_get("onenet_rsrp", "0"));
	}
	ret = sprintf(buf, "\"downlinkRSRP\":{\"value\":{\"cmcc\":%ld,\"cucc\":%ld,\"ctcc\":%ld}}", 
		cmcc,
		cucc,
		ctcc);
		/*nvram_safe_get("cmcc"),
		nvram_safe_get("cucc"),
		nvram_safe_get("ctcc"));*/
	return ret;
}
int downlinkRSSI(char *buf)
{
	int ret = 0;
	int cmcc = 0;
	int cucc = 0;
	int ctcc = 0;
	if(nvram_match("oper_mode", "1"))
	{
		cmcc = atoi(nvram_default_get("onenet_rssi", "0"));
	}
	else if(nvram_match("oper_mode", "2"))
	{
		cucc = atoi(nvram_default_get("onenet_rssi", "0"));
	}
	else if(nvram_match("oper_mode", "3"))
	{
		ctcc = atoi(nvram_default_get("onenet_rssi", "0"));
	}
	else
	{
		cmcc = atoi(nvram_default_get("onenet_rssi", "0"));
		cucc = atoi(nvram_default_get("onenet_rssi", "0"));
		ctcc = atoi(nvram_default_get("onenet_rssi", "0"));
	}
	ret = sprintf(buf, "\"downlinkRSSI\":{\"value\":{\"cmcc\":%ld,\"cucc\":%ld,\"ctcc\":%ld}}", 
		cmcc,
		cucc,
		ctcc);
		/*nvram_safe_get("cmcc"),
		nvram_safe_get("cucc"),
		nvram_safe_get("ctcc"));*/
	return ret;
}
int geoLocation(char *buf)
{
	int ret = 0;
	ret = sprintf(buf, "\"geoLocation\":{\"value\":{\"longitude\":%s,\"latitude\":%s,\"altitude\":%s,\"coordinateSystem\":%s}}", 
		nvram_safe_get("longitude"),
		nvram_safe_get("latitude"),
		nvram_safe_get("altitude"),
		nvram_safe_get("coordinateSystem"));
	return ret;
}
int warningFailure(char *buf)
{
	int ret = 0;
	ret = sprintf(buf, "\"warningFailure\":{\"value\":{\"time\":\"%s\",\"desc\":\"%s\"}}", 
		nvram_safe_get("time"),
		nvram_safe_get("desc"));
	return ret;
}

int Report_Onenet_Studio_InfoMsg_v25(ct_t *ct, char *buf)
{
	int ret = 0;
	ret = Pack_OneNET_LBS(buf);
	strcat(buf, ",");
	ret++;
	ret += OneBox_Info01(buf+ret);
	strcat(buf, ",");
	ret++;
	ret += OneBox_Info02(buf+ret);
	strcat(buf, ",");
	ret++;
	ret += OneBox_NetInfo01(buf+ret);
	strcat(buf, ",");
	ret++;
	ret += OneBox_NetInfo02(buf+ret);
	/*strcat(buf, ",");
	ret++;
	ret += OneBox_Services01(buf+ret);
	strcat(buf, ",");
	ret++;
	ret += OneBox_Services02(buf+ret);
	strcat(buf, ",");
	ret++;
	ret += OneBox_Services03(buf+ret);
	strcat(buf, ",");
	ret++;
	ret += OneBox_Services04(buf+ret);*/
	strcat(buf, ",");
	ret++;
	ret += OneBox_Status(buf+ret);
	strcat(buf, ",");
	ret++;
	ret += downlinkRSRP(buf+ret);
	strcat(buf, ",");
	ret++;
	ret += downlinkRSSI(buf+ret);
	/*strcat(buf, ",");
	ret++;
	ret += geoLocation(buf+ret);
	strcat(buf, ",");
	ret++;
	ret += warningFailure(buf+ret);*/
	return ret;
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"ret = %d, buf = \n", ret);
	//PRINT_APP_TRACE(buf, ret);
}
int Report_Onenet_Studio_Msg_v25(ct_t *ct, char *buf)
{
	int i = 0,j = 0,k = 0,cnum = 0;
	
#define MAXLEN 1024*99
	plc_t *p_elm;
	struct list_head *p_list;
	struct list_head *p_q;
	int nodecnt=0, ret=0;
	ret = strlen(buf);
	char maxnode_str[48]="";
	sprintf(maxnode_str, "maxnode%d", ct->idx+1);
	int maxnode = atoi(nvram_default_get(maxnode_str, "200"));
	list_for_each_safe(p_list, p_q, &plc_list) 
	{
		p_elm = list_entry(p_list, plc_t, chn_node);

		plc_data_node_t *elm;
		struct list_head *list;
		struct list_head *q;
		if(!(p_elm->bindcenter==0||p_elm->bindcenter==(ct->idx+1))) continue;
		list_for_each_safe(list, q, &p_elm->plc_data_list) 
		{
			elm = list_entry(list, plc_data_node_t, node);
            //if(elm->iv) continue;
			if(elm->rdwr == 2) continue;
			switch(elm->datatype)
			{
				case DATA_BIT:
				{
					if(elm->cnt==1) 
					{		
						unsigned char ch = elm->databuf[0];
						unsigned char addr_num[DATA_ID_LEN+8]="";
						sprintf(addr_num ,"%s", elm->portid);
						ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, ch);
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nodecnt = %d, maxnode = %d, ret = %d, MAXLEN = %d\n", nodecnt, maxnode, ret, MAXLEN);
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						else
						{
							strcat(buf, ",");
							ret++;
						}
						nodecnt++;
					}
					else
					{
						int bitidx = get_regst_address(elm->startaddr, 0);
						int address = get_regst_address(elm->startaddr, 1);
						int addrcnt = 0;
						int bit = 0;
								
						for(j=bitidx;j<elm->cnt+bitidx;j++) 
						{
							unsigned char ch = get_bit(elm->databuf, j);
							unsigned char addr_num[DATA_ID_LEN+8]="";
									
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
							DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nodecnt = %d, maxnode = %d, ret = %d, MAXLEN = %d\n", nodecnt, maxnode, ret, MAXLEN);
							ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, ch);
							if((nodecnt>=maxnode)||ret>=MAXLEN) 
							{
								Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
								ret = 0;
								nodecnt = 0;
								usleep(200000);
								memset(buf, 0, sizeof(buf));
							}
							else
							{
								strcat(buf, ",");
								ret++;
							}
							nodecnt++;
						}	
					}
					break;
				}
				case DATA_UINT8:
				{
							
					for(j=0;j<elm->cnt;j++) 
					{
							unsigned char ch = elm->databuf[j];
							unsigned char addr_num[DATA_ID_LEN+8]="";
							if(elm->cnt!=1) 
							{
								sprintf(addr_num ,"%s%d", elm->portid, j+1);
							}
							else 
							{
								sprintf(addr_num ,"%s", elm->portid);
							}
							DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nodecnt = %d, maxnode = %d, ret = %d, MAXLEN = %d\n", nodecnt, maxnode, ret, MAXLEN);
							ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, ch);
							if((nodecnt>=maxnode)||ret>=MAXLEN) 
							{
								Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
								ret = 0;
								nodecnt = 0;
								usleep(200000);
								memset(buf, 0, sizeof(buf));
							}
							else
							{
								strcat(buf, ",");
								ret++;
							}
							nodecnt++;
					}
					break;
				}
				case DATA_INT16:
				{
					int offset = 0;
						//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"elm->cnt:%d",  elm->cnt);
					for(j=0;j<elm->cnt;j++) 
					{
						short dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 2);offset+=2;
						dataval = htons(dataval);	
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
							
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nodecnt = %d, maxnode = %d, ret = %d, MAXLEN = %d\n", nodecnt, maxnode, ret, MAXLEN);
						ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, dataval);
						if((nodecnt>=maxnode)||ret>=MAXLEN)
						{
							Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						else
						{
							strcat(buf, ",");
							ret++;
						}
						nodecnt++;
					}
					break;
				}
				case DATA_UINT16:
				{
						int offset = 0;
							//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"elm->cnt:%d",  elm->cnt);
						for(j=0;j<elm->cnt;j++) 
						{
							unsigned short dataval = 0;
							memcpy(&dataval, &elm->databuf[offset], 2);offset+=2;
							dataval = htons(dataval);	
							unsigned char addr_num[DATA_ID_LEN+8]="";
							if(elm->cnt!=1) 
							{
								sprintf(addr_num ,"%s%d", elm->portid, j+1);
								
							}
							else 
							{
								sprintf(addr_num ,"%s", elm->portid);
							}
							DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nodecnt = %d, maxnode = %d, ret = %d, MAXLEN = %d\n", nodecnt, maxnode, ret, MAXLEN);
							ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, dataval);
							if((nodecnt>=maxnode)||ret>=MAXLEN)
							{
								Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
								ret = 0;
								nodecnt = 0;
								usleep(200000);
								memset(buf, 0, sizeof(buf));
							}
							else
							{
								strcat(buf, ",");
								ret++;
							}
							nodecnt++;
						}
						break;
				}
				case DATA_INT32:
				{
					int offset = 0;
					for(j=0;j<elm->cnt;j++) 
					{
						int dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 4);offset+=4;
						dataval= htonl(dataval);
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nodecnt = %d, maxnode = %d, ret = %d, MAXLEN = %d\n", nodecnt, maxnode, ret, MAXLEN);
						ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, dataval);
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						else
						{
							strcat(buf, ",");
							ret++;
						}
						nodecnt++;
					}
					break;
				}
				case DATA_UINT32:
				{
					int offset = 0;
					for(j=0;j<elm->cnt;j++) 
					{
						unsigned int dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 4);offset+=4;
						dataval= htonl(dataval);
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nodecnt = %d, maxnode = %d, ret = %d, MAXLEN = %d\n", nodecnt, maxnode, ret, MAXLEN);
						ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, dataval);
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						else
						{
							strcat(buf, ",");
							ret++;
						}
						nodecnt++;
					}
					break;
				}
				case DATA_FLOAT:
				{
					int offset = 0;
					for(j=0;j<elm->cnt;j++) 
					{
						long int dataval = 0;
						memcpy(&dataval, &elm->databuf[offset], 4);offset+=4;
						dataval= htonl(dataval);
						float *tmpf = &dataval;
						float tmpf1 = *tmpf;
						unsigned char addr_num[DATA_ID_LEN+8]="";
						if(elm->cnt!=1) 
						{
							sprintf(addr_num ,"%s%d", elm->portid, j+1);
						}
						else 
						{
							sprintf(addr_num ,"%s", elm->portid);
						}
						DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"nodecnt = %d, maxnode = %d, ret = %d, MAXLEN = %d\n", nodecnt, maxnode, ret, MAXLEN);
						ret+=Pack_Onenet_Iot_Json_Node(buf+ret, elm->datatype, addr_num, dataval);
						if((nodecnt>=maxnode)||ret>=MAXLEN) 
						{
							Onenet_Iot_Mqtt_Send_v25(ct, buf, ret);
							ret = 0;
							nodecnt = 0;
							usleep(200000);
							memset(buf, 0, sizeof(buf));
						}
						else
						{
							strcat(buf, ",");
							ret++;
						}
						nodecnt++;
					}
					break;
				}
			}
		}
	}
	//strcat(buf, "}}");
	//ret+=sprintf(buf+ret-1,"}}");
	PRINT_APP_TRACE(buf, ret);
	return ret;
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------buf = %s\n",buf);
}

void Onenet_Report_All_v25(int trnspro, ct_t *ct)
{
	int ret = 0;
	if(trnspro == TRNS_PROTO_ONENET)
	{
        unsigned char temp[1024*100]="";
		ret = Report_Onenet_Msg_v25(ct, temp);
		if(ret > 0)
		{
			Onenet_Mqtt_Send_v25(ct, temp,  ret);
		}
	}
	else if(trnspro == TRNS_PROTO_ONENET_IOT)
	{
        unsigned char temp[1024*100]="";
		ret = Report_Onenet_Iot_Msg_v25(ct, temp);
		if(ret > 0)
		{
			Onenet_Iot_Mqtt_Send_v25(ct, temp,  ret);
		}
	}
	else if(trnspro == TRNS_PROTO_ONENET_STUDIO)
	{
		uint8_t connect_type[128] = "";
		sprintf(connect_type, "connect_type%d", ct->idx+1);
		if(nvram_match(connect_type, "1"))
		{
			time_t timenow;
			time(&timenow);
			//if(timenow - last_time_test >= atoi(nvram_default_get("onenet_sleep_time", "300")))
			{
	        	Onenet_Periodic_Reporting(ct);
			}
		}
		else
		{
			Onenet_Periodic_Reporting(ct);
		}
	}
}

static int MqttSample_CmdPublishString(struct MqttSampleContext *ctx, int qos)
{
    const char *str = ",;temperature,2015-03-22 22:31:12,22.5;102;pm2.5,89;10";
    uint32_t size = strlen(str);
    int retain = 0;
    int own = 1;
    int err = MQTTERR_NOERROR;

    MqttBuffer_Init(ctx->mqttbuf);
    err = Mqtt_PackDataPointByString(ctx->mqttbuf, g_pkt_id++, 0, kTypeString, str, size, qos, retain, own);

    return err;
}
static int MqttSample_CmdPublishStringWithTime(struct MqttSampleContext *ctx, int qos)
{
    const char *str = ",;temperature,2015-03-22 22:31:12,22.5;102;pm2.5,89;10";
    uint32_t size = strlen(str);
    int retain = 0;
    int own = 1;
    int err = MQTTERR_NOERROR;
    
    MqttBuffer_Init(ctx->mqttbuf);
    err = Mqtt_PackDataPointByString(ctx->mqttbuf, g_pkt_id++, 0, PAYLOADWITHOUTTIME(kTypeStringWithTime), str, size, qos, retain, own);
    
    return err;
}
static int MqttSample_CmdPublishFloat(struct MqttSampleContext *ctx, int  qos)
{
    int retain = 0;
    int own = 1;
    int err = MQTTERR_NOERROR;
    float dps[2] = {34.0, -20.3};
    int16_t ds_name = 0;
    char float_points[1024];

    MqttBuffer_Init(ctx->mqttbuf);

    WRITEUINT16(float_points, ds_name);
    WRITEUINT16(float_points+2, 2);
    WRITEFLOAT(float_points+4, dps[0]);
    WRITEFLOAT(float_points+8, dps[1]);

    err = Mqtt_PackDataPointByString(ctx->mqttbuf, g_pkt_id++, 0, PAYLOADWITHTIME(kTypeFloat), float_points, 12, qos, retain, own);
    if(err) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"assemble publish package(type=Float,Qos= %d) error\n", qos);
    }
    return 0;
}

static int MqttSample_CmdPushDp(struct MqttSampleContext *ctx)
{
    int err;
    char **topics;
    size_t topics_len = 0;
    int i=0;

/*去掉最后回车键
 */
    for(i=strlen(buf); i>0; --i){
        if(buf[i-1] == 0x0a)
            buf[i-1] = 0x00;
    }

    topics = str_split(buf, &topics_len);

    if(4 != topics_len)
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"usage:push_dp topicname payload pkg_id\n");
        return 0;
    }

    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"topic anme:%s\n", *(topics+1));
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"payload:%s\n", *(topics+2));
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"pkg_id:%s\n", *(topics+3));
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"\n");

    if(ctx->mqttbuf->first_ext) 
	{
        return MQTTERR_INVALID_PARAMETER;
    }

    int pkg_id = atoi(*(topics+3));
    err = Mqtt_PackPublishPkt(ctx->mqttbuf, pkg_id, *(topics+1), *(topics+2), strlen(*(topics+2)), MQTT_QOS_LEVEL1, 0, 1);

    if(err != MQTTERR_NOERROR) 
	{
        return err;
    }

    return 0;
}

static int MqttSample_RespCmdPublish(struct MqttSampleContext *ctx){

    int Qos=1;
    int i = 0;

    /*-q 0/1   ----> Qos0/Qos1
    */
    for(i=0; i<strlen(buf); ++i)
	{
        if(('-' == buf[i])&&('q'== buf[i+1]))
		{
            Qos = atoi(buf+i+2);
        }
    }

    int err = 0;
    if(0==Qos)
	{
         err = Mqtt_PackCmdRetPkt(ctx->mqttbuf, g_pkt_id++, ctx->cmdid,"hello MQTT Qos0", 11, MQTT_QOS_LEVEL0, 1);
    }
	else if(1==Qos)
	{
        err = Mqtt_PackCmdRetPkt(ctx->mqttbuf, g_pkt_id++, ctx->cmdid,"hello MQTT Qos1", 11, MQTT_QOS_LEVEL1,1);
    }
	else if(2 == Qos)
	{
        err = Mqtt_PackCmdRetPkt(ctx->mqttbuf, g_pkt_id++, ctx->cmdid, "hello MQTT Qos2", 11, MQTT_QOS_LEVEL2, 1);
    }

    if(MQTTERR_NOERROR != err) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Critical bug: failed to pack the cmd ret packet.\n");
        return -1;
    }

    return 0;
}

static int MqttSample_CmdSubscribe(struct MqttSampleContext *ctx)
{
    int err;
    char topics[1280] = "";
    size_t topics_len = 0;
    int i = 0;
	//去掉最后回车键
 	strcpy(buf, nvram_safe_get("mqtt_subtopic"));
    for(i = strlen(buf); i > 0; --i)
	{
        if(buf[i-1] == 0x0a)
            buf[i-1] = 0x00;
    }
    strcpy(topics, buf);
	topics_len = 1;

    err = Mqtt_PackSubscribePkt(ctx->mqttbuf, 11, MQTT_QOS_LEVEL1, topics, topics_len);
    if(err != MQTTERR_NOERROR) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Critical bug: failed to pack the subscribe packet.\n");
        return -1;
    }

    return 0;
}

static int MqttSample_CmdUnsubscribe(struct MqttSampleContext *ctx)
{
    int err;
    char **topics;
    size_t topics_len = 0;
    int i = 0;

/*去掉最后回车键
 */
    for(i=strlen(buf); i>0; --i)
	{
        if(buf[i-1] == 0x0a)
            buf[i-1] = 0x00;
    }

    topics = str_split(buf, &topics_len);

    for(i=1;i<topics_len;++i)
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"unsubscribe topic name:%s\n", *(topics + i));
    }
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"\n");
    
    err = Mqtt_PackUnsubscribePkt(ctx->mqttbuf, 11, topics+1, topics_len-1);
    if(err != MQTTERR_NOERROR) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Critical bug: failed to pack the unsubscribe packet.\n");
        return -1;
    }

    return 0;
}

static int MqttSample_CmdDisconnect(struct MqttSampleContext *ctx)
{
    int err;
    err = Mqtt_PackDisconnectPkt(ctx->mqttbuf);
    if(MQTTERR_NOERROR != err) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Critical bug: failed to pack the disconnect packet.\n");
        return -1;
    }
	else
	{
		nvram_unset("centerstat");
	}

    return 1;
}
/*
static int MqttSample_CmdCmdRet(struct MqttSampleContext *ctx)
{
    int err;
    err = Mqtt_PackCmdRetPkt(ctx->mqttbuf, 1, ctx->cmdid,
                             "hello MQTT", 11, MQTT_QOS_LEVEL1, 1);
    if(MQTTERR_NOERROR != err) {
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Critical bug: failed to pack the cmd ret packet.\n");
        return -1;
    }

    return 0;
}
*/
static int MqttSample_CmdExit(struct MqttSampleContext *ctx)
{
    (void)ctx;
    return -1;
}

static int MqttSample_CmdHelp(struct MqttSampleContext *ctx)
{
    int i;
    (void)ctx;
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Commands: \n");
    for(i = 0; i < sizeof(commands) / sizeof(*commands); ++i) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"  %-12s    %s\n", commands[i].cmd, commands[i].desc);
    }
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"\n");

    return 0;
}

static int MqttSample_HandleStdin(struct MqttSampleContext *ctx, uint32_t events)
{
    int bytes, i, ret = 0;
    if(-1 != ctx->sendedbytes) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"There are something to be send, please wait a moment to retry.\n");
        return 0;
    }
    memset(buf, buf_size, 0);
    bytes = Mqtt_SendPkt(ctx->mqttctx, ctx->mqttbuf, 0);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------bytes = %d\n",bytes);
    if(bytes < 0) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Failed to send the packet to the server.\n");
        return -1;
    }
    else if(bytes != ctx->mqttbuf->buffered_bytes) 
	{
        struct epoll_event evt[1];
        ctx->sendedbytes = bytes;
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"There are some data not sended(%d bytes).\n", ctx->mqttbuf->buffered_bytes - bytes);

        evt->data.fd = ctx->mqttfd;
        evt->events = EPOLLIN | EPOLLOUT | EPOLLONESHOT | EPOLLET;
        epoll_ctl(ctx->epfd, EPOLL_CTL_MOD, ctx->mqttfd, evt);
        return 0;
    }

    MqttBuffer_Reset(ctx->mqttbuf);
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------ret = %d\n",ret);
    if(ret > 0) 
	{
        close(ctx->mqttfd);
        epoll_ctl(ctx->epfd, EPOLL_CTL_DEL, ctx->mqttfd, NULL);
        ctx->mqttfd = -1;
    }

    return 0;
}

static int MqttSample_HandleMessage(struct MqttSampleContext *ctx)
{
	int msg_type;
	
	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------recs_count = %d\n",recv_count);
	APP_DUMP_BUFFER(recv_count, recv_message);
	msg_type = (recv_message[0] >> 4);

	switch(msg_type)
	{
		case MQTT_PKT_CONNACK:
		{
			ctx_bak = ctx;
			DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------ctx_bak->epfd = %d\n",ctx_bak->epfd);
			break;
		}
		case MQTT_PKT_PUBACK:
		{
			break;
		}
		case MQTT_PKT_SUBACK:
		{
			break;
		}
		default:
		{
			break;
		}
	}
}

static int MqttSample_HandleSocket(struct MqttSampleContext *ctx, uint32_t events)
{
    struct epoll_event evt[1];
    evt->data.fd = ctx->mqttfd;
    //evt->events = EPOLLIN;
    while(1) 
	{
        int err;
        err = Mqtt_RecvPkt(ctx->mqttctx);
        if(MQTTERR_ENDOFFILE == err) 
		{
            DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"The connection is disconnected.\n");
            close(ctx->mqttfd);
            epoll_ctl(ctx->epfd, EPOLL_CTL_DEL, ctx->mqttfd, NULL);
            ctx->mqttfd = -1;
            return 0;
        }
        else if(MQTTERR_IO == err) 
		{
            if((EAGAIN == errno) || (EWOULDBLOCK == errno)) 
			{
                break;
            }
            DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Send TCP data error: %s.\n", strerror(errno));
            return -1;
        }
        else if(MQTTERR_NOERROR == err) 
		{
			MqttSample_HandleMessage(ctx);
            break;
        }
    }
    //epoll_ctl(ctx->epfd, EPOLL_CTL_MOD, ctx->mqttfd, evt);
    return 0;
}

static int MqttSample_Init(struct MqttSampleContext *ctx)
{
    struct epoll_event event;
    int err;

    ctx->sendedbytes = -1;
    ctx->mqttfd = -1;

    err = Mqtt_InitContext(ctx->mqttctx, 1 << 20);
    if(MQTTERR_NOERROR != err) 
	{
        DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Failed to init MQTT context errcode is %d", err);
        return -1;
    }

    ctx->mqttctx->read_func = MqttSample_RecvPkt;
    ctx->mqttctx->read_func_arg =  (void*)(size_t)ctx->mqttfd;
    ctx->mqttctx->writev_func_arg =  (void*)(size_t)ctx->mqttfd;
    ctx->mqttctx->writev_func = MqttSample_SendPkt;

    ctx->mqttctx->handle_conn_ack = MqttSample_HandleConnAck;
    ctx->mqttctx->handle_conn_ack_arg = ctx;
    ctx->mqttctx->handle_ping_resp = MqttSample_HandlePingResp;
    ctx->mqttctx->handle_ping_resp_arg = ctx;
    ctx->mqttctx->handle_publish = MqttSample_HandlePublish;
    ctx->mqttctx->handle_publish_arg = ctx;
    ctx->mqttctx->handle_pub_ack = MqttSample_HandlePubAck;
    ctx->mqttctx->handle_pub_ack_arg = ctx;
    ctx->mqttctx->handle_pub_rec = MqttSample_HandlePubRec;
    ctx->mqttctx->handle_pub_rec_arg = ctx;
    ctx->mqttctx->handle_pub_rel = MqttSample_HandlePubRel;
    ctx->mqttctx->handle_pub_rel_arg = ctx;
    ctx->mqttctx->handle_pub_comp = MqttSample_HandlePubComp;
    ctx->mqttctx->handle_pub_comp_arg = ctx;
    ctx->mqttctx->handle_sub_ack = MqttSample_HandleSubAck;
    ctx->mqttctx->handle_sub_ack_arg = ctx;
    ctx->mqttctx->handle_unsub_ack = MqttSample_HandleUnsubAck;
    ctx->mqttctx->handle_unsub_ack_arg = ctx;
    ctx->mqttctx->handle_cmd = MqttSample_HandleCmd;
    ctx->mqttctx->handle_cmd_arg = ctx;

    ctx->cmdid[0] = '\0';
    MqttBuffer_Init(ctx->mqttbuf);
	MqttSample_CmdConnect(ctx);
	ctx_bak = ctx;

    //MqttSample_CmdSubscribe(ctx);
    return 0;
}

void useage(char *argv)
{
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"-i ip\n");
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"-p port\n");
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"-j project id\n");
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"-a auth-info\n");
    DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"-d devid\n");
    exit(1);
}


int last_di0 = 0;
int last_di1 = 0;
#if 0
static void *Onenet_DIDO_Change_Hander(void *arg)
{
	int err = MQTTERR_NOERROR;
	int bytes = 0;
	int ret = 0;
	unsigned char buf[256] = "";
	
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------ctx_bak->mqttfd = %d\n",ctx_bak->mqttfd);
	int type = atoi(nvram_get("reporttype"));
	int trnspro = atoi(nvram_get("trnspro"));
	while(1) 
	{
		if(nvram_match("chn_en10","1") && nvram_match("ioaplpro","0")) 
		{
			if(trnspro == TRNS_PROTO_ONENET)
			{
				if(get_gpio(17) != last_di0)
				{
					//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------DI0 change\n");
					ret += pack_onenet_json_node(buf+ret, "IO", DATA_BIT, nvram_safe_get("io_in1_id"), get_gpio(17), type, "");
					last_di0 = get_gpio(17);
					ret = pack_onenet_json_node_l(type, buf);
					//PRINT_APP_TRACE(buf, strlen(buf));
				    if(0==atoi(nvram_safe_get("centerstat"))) 
					{
						if(nvram_match("datastore","1")) 
						{
							lk_msg_store(atoi(nvram_safe_get("store_mode")), buf);				
						}
					}
					else
					{
						MqttBuffer_Init(ctx_bak->mqttbuf);
					    err = Mqtt_PackDataPointByString(ctx_bak->mqttbuf, g_pkt_id++, 0, type, buf, strlen(buf), 0, 0, 1);
						int bytes = Mqtt_SendPkt(ctx_bak->mqttctx, ctx_bak->mqttbuf, 0);
						if(bytes < 0) 
						{
							DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Failed to send the packet to the server.\n");
							return -1;
						}
					}
					memset(buf, 0, sizeof(buf));
					ret = 0;
				}
				if(get_gpio(29) != last_di1)
				{
					//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------DI1 change\n");
					ret += pack_onenet_json_node(buf+ret, "IO", DATA_BIT, nvram_safe_get("io_in2_id"), get_gpio(29), type, "");
					last_di1 = get_gpio(29);
					ret = pack_onenet_json_node_l(type, buf);
					//PRINT_APP_TRACE(buf, strlen(buf));
				    if(0==atoi(nvram_safe_get("centerstat"))) 
					{
						if(nvram_match("datastore","1")) 
						{
							lk_msg_store(atoi(nvram_safe_get("store_mode")), buf);				
						}
					}
					else
					{
						MqttBuffer_Init(ctx_bak->mqttbuf);
					    err = Mqtt_PackDataPointByString(ctx_bak->mqttbuf, g_pkt_id++, 0, type, buf, strlen(buf), 0, 0, 1);
						int bytes = Mqtt_SendPkt(ctx_bak->mqttctx, ctx_bak->mqttbuf, 0);
						if(bytes < 0) 
						{
							DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Failed to send the packet to the server.\n");
							return -1;
						}
					}
					memset(buf, 0, sizeof(buf));
					ret = 0;
				}
			}
			else if(trnspro == TRNS_PROTO_ONENET_IOT)
			{
				//Report_Onenet_Iot_Msg_By_Chn(mosq_g, nvram_safe_get("mqtt_pubtopic"), 0);
			}
		}
	}
}
#endif
int onenet_report_change_data_str(struct MqttSampleContext *ctx, unsigned char *in, unsigned char type, char *dataid, char *devaddr, int reptype)
{
	int ret = 0;
	unsigned char buf[2048]="";
//	DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------ctx->mqttfd = %d\n",ctx->mqttfd);
	if(ctx_bak->mqttfd  > 0)
	{
		ret +=pack_onenet_json_node_str(buf+ret, dataid, in, reptype);
		ret = pack_onenet_json_node_l(reptype, buf);
//		DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------buf = %s\n",buf);
		if(ret > 0)
		{
			//MqttBuffer_Init(ctx->mqttbuf);
	    	Mqtt_PackDataPointByString(ctx_bak->mqttbuf, g_pkt_id++, 0, reptype, buf, strlen(buf), 0, 0, 1);
			
			ret = Mqtt_SendPkt(ctx_bak->mqttctx, ctx_bak->mqttbuf, 0);
			if(ret < 0) 
			{
				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Failed to send the packet to the server.\n");
				return -1;
			}
		}
		usleep(500000);
	}
}

int Report_Onenet_Change_Data(struct MqttSampleContext *ctx, unsigned char *in, unsigned char *out, int len, char *dataid, unsigned char type, int cnt, int reptype)
{
	int i = 0;
	int idx = 0;
	int steplen = 2;
	int ret = 0;
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------c_sockfd = %d\n",c_sockfd);
	if(type==0) 
	{
		while(i<cnt) 
		{
			unsigned char buf[512]="";
			unsigned char ch0, ch1;
			ch0 = get_bit(in, i);
			ch1 = get_bit(out, i);
			if(ch0!=ch1) 
			{
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "bit %d diff", i);
				char dataname[64]="";
				if(cnt!=1) 
				{
					sprintf(dataname, "%s%d", dataid, i+1);
				}
				else 
				{
					sprintf(dataname, "%s", dataid);
				}
				if(c_sockfd  > 0)
				{
					ret +=pack_onenet_json_node(buf+ret, "", type, dataname, ch1, reptype, "");
					ret = pack_onenet_json_node_l(reptype, buf);
					if(ret > 0)
					{
						MqttBuffer_Init(ctx->mqttbuf);
				    	Mqtt_PackDataPointByString(ctx->mqttbuf, g_pkt_id++, 0, reptype, buf, strlen(buf), 0, 0, 1);
						ret = Mqtt_SendPkt(ctx->mqttctx, ctx->mqttbuf, 0);
						if(ret < 0) 
						{
							DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Failed to send the packet to the server.\n");
							return -1;
						}
						memset(buf, 0, sizeof(buf));
						ret = 0;
					}
				}
			}
			i++;
		}
	}
	else 
	{
		steplen = LibGetLenByAddressType(type);
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------data = \n");
		APP_DUMP_BUFFER(len, in);
		while(i<len) 
		{
			idx++;
			if(memcmp(in+i, out+i,steplen)) 
			{
				unsigned char buf[512]="";
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "diff:");
				APP_DUMP_BUFFER(steplen, out+i);
				char dataname[64]="";
				if(len==steplen) 
				{
					sprintf(dataname, "%s", dataid);
				}
				else 
				{
					sprintf(dataname, "%s%d", dataid, idx);
				}
				DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------type = %d\n",type);
				if(steplen==4) 
				{
					if(type == 4)
					{
						int dataval = 0;
						memcpy(&dataval, out+i, steplen);
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------dataval = %X\n",dataval);
						dataval = htonl(dataval);
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------dataval = %X\n",dataval);
						ret +=pack_onenet_json_node(buf+ret, "", type, dataname, dataval, reptype, "");
						ret = pack_onenet_json_node_l(reptype, buf);
						if(ret > 0)
						{
							MqttBuffer_Init(ctx->mqttbuf);
					    	Mqtt_PackDataPointByString(ctx->mqttbuf, g_pkt_id++, 0, reptype, buf, strlen(buf), 0, 0, 1);
						}
					}
					else if(type == 5 || type == 6)
					{
						unsigned int dataval = 0;
						memcpy(&dataval, out+i, steplen);
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------dataval = %X\n",dataval);
						dataval = htonl(dataval);
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------dataval = %X\n",dataval);
						ret +=pack_onenet_json_node(buf+ret, "", type, dataname, dataval, reptype, "");
						ret = pack_onenet_json_node_l(reptype, buf);
						if(ret > 0)
						{
							MqttBuffer_Init(ctx->mqttbuf);
					    	Mqtt_PackDataPointByString(ctx->mqttbuf, g_pkt_id++, 0, reptype, buf, strlen(buf), 0, 0, 1);
						}
					}
				}
				else 
				{
					if(type == 2)
					{
						short dataval = 0;
						memcpy(&dataval, out+i, steplen);
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------dataval = %X\n",dataval);
						dataval = htons(dataval);
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------dataval = %X\n",dataval);
						ret +=pack_onenet_json_node(buf+ret, "", type, dataname, dataval, reptype, "");
						ret = pack_onenet_json_node_l(reptype, buf);
						if(ret > 0)
						{
							MqttBuffer_Init(ctx->mqttbuf);
					    	Mqtt_PackDataPointByString(ctx->mqttbuf, g_pkt_id++, 0, reptype, buf, strlen(buf), 0, 0, 1);
						}
					}
					else if(type == 3)
					{
						unsigned short dataval = 0;
						memcpy(&dataval, out+i, steplen);
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------dataval = %X\n",dataval);
						dataval = htons(dataval);
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------dataval = %X\n",dataval);
						ret +=pack_onenet_json_node(buf+ret, "", type, dataname, dataval, reptype, "");
						ret = pack_onenet_json_node_l(reptype, buf);
						if(ret > 0)
						{
							MqttBuffer_Init(ctx->mqttbuf);
					    	Mqtt_PackDataPointByString(ctx->mqttbuf, g_pkt_id++, 0, reptype, buf, strlen(buf), 0, 0, 1);
						}
					}
				}
				if(c_sockfd  > 0)
				{
					DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------buf = %s,g_pkt_id = %d\n",buf, g_pkt_id);
					ret = Mqtt_SendPkt(ctx->mqttctx, ctx->mqttbuf, 0);
					if(ret < 0) 
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Failed to send the packet to the server.\n");
						return -1;
					}
					memset(buf, 0, sizeof(buf));
					ret = 0;
				}
			}
			i+=steplen;
		}
	}

	return ret;
}

void my_onenet_get_msg(char *buf, char uuid[256], char identifier[32])
{
	unsigned char value[64]="";
	char devid[32] = "";
	int size = 0;
	//getval_by_portid(identifier, value, devid);
	if(value == NULL)
	{
		strcpy(value, "0");
	}
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Get cur value:%s", value);
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------uuid = %s\n",uuid);
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------identifier = %s\n",identifier);
	sprintf(buf, "{\"value\":%s,\"identifier\":\"%s\",\"uuid\":\"%s\"}", value, identifier, uuid);
	size = strlen(buf);
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------str = %s,size = %d\n",buf,size);
    //nvram_set("onenet_resp", "1");
	//mosquitto_publish(mosq_g, NULL, "standard/resp/pid/100836/devkey/10012300", size, buf, 1, false);
}
void my_onenet_set_msg_reply(char *buf, char uuid[128])
{
	if(nvram_match("trnspro", "15"))
	{
		sprintf(buf, "{\"uuid\": \"%s\"}", uuid);
	}
	else if(nvram_match("trnspro", "26"))
	{
		sprintf(buf, "{\"id\": \"%s\",\"Code\":0,\"Msg\":\"OK\"}", uuid);
	}
}
unsigned char write_temp[2048] = "";
void *ONENET_STUDIO_Multi_Data_Write(cJSON * control)
{
    for(int i = 0; i < cJSON_GetArraySize(control); i++) 
    {
        cJSON *item = cJSON_GetArrayItem(control, i);        
        if(cJSON_Object == item->type)    
        {
           	ONENET_STUDIO_Multi_Data_Write(item);
        }
        else                           
        {
			if(strcmp(item->string, "id") && strcmp(item->string, "version"))
			{
				unsigned char val[64] = "";
				get_json_value_by_name(write_temp, item->string, 1, val);
				if(strstr(val, "true"))
				{
					writelist_insert(item->string, "1");
					nvram_set("batch_setup", "1");
				}
				else if(strstr(val, "false"))
				{
					writelist_insert(item->string, "0");
					nvram_set("batch_setup", "1");
				}
				else
				{
					if(!writelist_insert(item->string, val)) 
					{
						DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "mqtt set %s fail\n", item->string);
					}
					nvram_set("batch_setup", "1");
				}
			}
        }
    }
}
void my_onenet_studio_set_msg_reply(ct_t *ct, unsigned char *id)
{
	unsigned char buf[256] = "";
	unsigned char topic[256] = "";
	int ret = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	sprintf(topic, "$sys/%s/%s/thing/property/set_reply", ct->pa.mqtt_s.mqtt_username, ct->pa.mqtt_s.clientid);
	ret = sprintf(buf, "{\"id\": \"%s\", \"code\": 200, \"msg\": \"success\"}", id);
	mosquitto_publish(p->mosq, NULL, topic, ret, buf, 1, false);
}

void my_onenet_studio_message_hander_v25(ct_t *ct, struct mosquitto *mosq, const struct mosquitto_message *message)
{
	unsigned char id[128]="",code[128]= "",msg[256] = "", params[256] = "", val[256] = "";
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------message->payload = %s\n",message->payload);
	get_json_value_by_name(message->payload, "code", 1, code);
	if(atoi(code) == 2402)
	{
		return;
	}
	get_json_value_by_name(message->payload, "id", 0, id);
	get_json_value_by_name(message->payload, "params", 0, params);
	//get_json_value_by_name(message->payload, "msg", 0, msg);
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------msg = %s\n",msg);
	if(strlen(params) > 0)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------params = %s\n",params);
		my_onenet_studio_set_msg_reply(ct, id);
		if(!strcmp(params, "controlReboot"))
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------system reboot\n");
			system("reboot");
		}
		else
		{
			cJSON* root = cJSON_Parse(message->payload);
			memset(write_temp, 0 , sizeof(write_temp));
			sprintf(write_temp, "%s", message->payload);
			ONENET_STUDIO_Multi_Data_Write(root);
			memset(write_temp, 0 , sizeof(write_temp));
		}
	}
	

}
extern fds_t fds[5];
void my_onenet_message_hander_v25(ct_t *ct, struct mosquitto *mosq, const struct mosquitto_message *message)
{
	unsigned char id[128]="",uuid[128]= "",functionType[32] = "",identifierValue[32]="",identifier[32]="";
	unsigned char rst_bak[32]="rtc_tm ss ";
	unsigned char buf[1024*200] = "";
	unsigned char cmdResult[1024*200] = "";
	unsigned char mqtt_pubtopic[128] = "";
	int ret = 0;
	int trnspro = ct->proto;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
    DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "message->topic = %s\n",message->topic);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "message->payload =\n",message->payload);
    SMTGW_LOG_DUMP_BUFFER(LOG_LEVEL_NORMAL, message->payloadlen, message->payload);
	get_json_value_by_name(message->payload, "functionType", 0, functionType);
    if(trnspro == TRNS_PROTO_ONENET)
    {
        if(strstr(message->topic, "creq"))
        {
            if(strstr(functionType, "propertySet"))
    	    {
                get_json_value_by_name(message->payload, "uuid", 0, uuid);
    			get_json_value_by_name(message->payload, "identifier", 0, identifier);
    			get_json_value_by_name(message->payload, "identifierValue", 1, identifierValue);
    			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------identifier = %s\n",identifier);
    			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------identifierValue = %s\n",identifierValue);
                my_onenet_set_msg_reply(cmdResult, uuid);
                ret = strlen(cmdResult);
        		if(ret > 0)
        		{
        			char topic_set_reply[128] = "";
        			sprintf(topic_set_reply, "$sys/%s/%s/thing/property/set_reply", nvram_safe_get("onenet_productid"),nvram_safe_get("onenet_deviceid"));
        			//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------topic_set_reply = %s\n",topic_set_reply);
        			mosquitto_publish(p->mosq, NULL, topic_set_reply, ret, cmdResult, 1, false);
        		}
    		}
            else
            {
                //DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------fds[0].rs485fd = %d\n",fds[0].rs485fd);
                ret = write(fds[0].rs485fd, message->payload, message->payloadlen);
            }
        }
    }
    else
    {
    	if(strstr(functionType, "propertyGet"))
    	{
    		my_onenet_get_msg(cmdResult, uuid, identifier);
    		//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------cmdResult = %s\n",cmdResult);
    		ret = strlen(cmdResult);
    		if(ret > 0)
    		{
    			//replace(nvram_safe_get("mqtt_subtopic"), mqtt_pubtopic, "cmd", "resp");
    			mosquitto_publish(p->mosq, NULL, mqtt_pubtopic, ret, cmdResult, 1, false);
    		}
    	}
	    else if(strstr(functionType, "propertySet"))
    	{
    		if(trnspro == TRNS_PROTO_ONENET_IOT)
    		{
    			get_json_value_by_name(message->payload, "id", 0, id);
    			get_json_value_by_name(message->payload, "params", 0, identifier);
    			get_json_value_by_name(message->payload, identifier, 1, identifierValue);
    		}
    		if(strstr(identifierValue, "true"))
    		{
    			writelist_insert(identifier, "1");
    			nvram_set("batch_setup", "1");
    		}
    		else if(strstr(identifierValue, "false"))
    		{
    			writelist_insert(identifier, "0");
    			nvram_set("batch_setup", "1");
    		}
    		else
    		{
    			if(!writelist_insert(identifier, identifierValue)) 
    			{
    				DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"mqtt set data fail");
    			}
    			nvram_set("batch_setup", "1");
    		}
    		if(trnspro == TRNS_PROTO_ONENET_IOT)
    		{
    			my_onenet_set_msg_reply(cmdResult, id);
    		}
    		//DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------cmdResult = %s\n",cmdResult);
    		ret = strlen(cmdResult);
    		if(ret > 0)
    		{
    			char topic_set_reply[128] = "";
    			sprintf(topic_set_reply, "$sys/%s/%s/thing/property/set_reply", nvram_safe_get("onenet_productid"),nvram_safe_get("onenet_deviceid"));
    			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------topic_set_reply = %s\n",topic_set_reply);
    			mosquitto_publish(p->mosq, NULL, topic_set_reply, ret, cmdResult, 1, false);
    		}
    	}    
    }
}

/*static void *onenet_subtopic_hander(void *arg)
{
	int bytes = 0;
	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------ctx_bak->mqttfd = %d\n",ctx_bak->mqttfd);
	while(1) 
	{
		if(nvram_match("onenet_tls_connect","1"))
		{
			if (nvram_match("propertyGet","1"))
			{
				char value[128]="";
				char devid[32] = "";
				char identifier[128] = "";
				memset(value, 0 ,sizeof(value));
				memset(devid, 0 ,sizeof(devid));
				memset(identifier, 0 ,sizeof(identifier));
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------identifier = %s\n",nvram_safe_get("identifier"));
				sprintf(identifier, "%s", nvram_safe_get("identifier"));
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------identifier = %s\n",identifier);
				getval_by_portid(identifier, value, devid);
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------value = %s\n",value);
				nvram_set("property_value", value);
				//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"---------property_value = %s\n",nvram_safe_get("property_value"));
				nvram_unset("propertyGet");
			}
			if (nvram_match("propertySet","1"))
			{
				unsigned char value[128]="";
				char identifier[128] = "";
				memset(value, 0 ,sizeof(value));
				memset(identifier, 0 ,sizeof(identifier));
				sprintf(value, "%s", nvram_safe_get("property_value"));
				sprintf(identifier, "%s", nvram_safe_get("identifier"));
				//mqtt_set_data_by_portid(identifier, value);
				writelist_insert(identifier, value);
				nvram_set("batch_setup", "1");
				nvram_unset("propertySet");
			}
		}
		else
		{
			if(nvram_match("onenet_reconnect","1"))
			{
				system("killall onenestandardapp");
				system("onenestandardapp &");
				nvram_unset("onenet_reconnect");
			}
		}
	}
}*/


int Onenet_Iot_Mktime(int year, int mon, int day, int hour, int min, int sec)
{
  time_t timep;
  struct tm *p, pp;
  p = &pp;

  pp.tm_year = year - 1900;
  pp.tm_mon = mon - 1;
  pp.tm_mday = day;
  pp.tm_hour = hour;
  pp.tm_min = min;
  pp.tm_sec = sec;
  timep = mktime(p);
  DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "timep = %d\r\n", timep);
  return timep;
}

unsigned char* Onenet_Iot_Get_Token(int chn, int pro)
{
	//char *version = "V1.0";
	char *version = "";
	char *method = "sha1";
	char res[50] = {0};
	unsigned char *base64decodekey = NULL;
	int et = 1609344000;
	char onenet_encytype[64]="";
	sprintf(onenet_encytype,"onenet_encytype%d", chn);
	if(pro == TRNS_PROTO_ONENET_IOT)
	{
		version= "V1.0";
	}
	else if(pro == TRNS_PROTO_ONENET_STUDIO)
	{
		version= "2018-10-31";
	}
		
	char onenet_year[64]="";
	sprintf(onenet_year, "onenet_year%d", chn);
	char onenet_mon[64]="";
	sprintf(onenet_mon, "onenet_mon%d", chn);
	char onenet_day[64]="";
	sprintf(onenet_day, "onenet_day%d", chn);
	char onenet_hour[64]="";
	sprintf(onenet_hour, "onenet_hour%d", chn);
	char onenet_min[64]="";
	sprintf(onenet_min, "onenet_min%d", chn);
	char onenet_sec[64]="";
	sprintf(onenet_sec, "onenet_sec%d", chn);
	et = Onenet_Iot_Mktime(atoi(nvram_safe_get(onenet_year)), 
		atoi(nvram_safe_get(onenet_mon)), 
		atoi(nvram_safe_get(onenet_day)), 
		atoi(nvram_safe_get(onenet_hour)), 
		atoi(nvram_safe_get(onenet_min)), 
		atoi(nvram_safe_get(onenet_sec)));	
	char onenet_productid[64]="";
	sprintf(onenet_productid,"onenet_productid%d", chn);
	char onenet_authinfo[256]="";
	sprintf(onenet_authinfo,"onenet_authinfo%d", chn);
	if(pro == TRNS_PROTO_ONENET_STUDIO)
	{
		char registtype[64]="";
		sprintf(registtype,"registtype%d", chn);
		if(nvram_match(registtype, "1"))
		{
			sprintf(res,"products/%s/devices/%s", nvram_safe_get(onenet_productid), nvram_safe_get("imei"));
		}
		else
		{
			char productname[128]="";
			sprintf(productname, "productname%d", chn);
			sprintf(res,"products/%s/devices/%s", nvram_safe_get(onenet_productid), nvram_safe_get(productname));
		}
	}
	else
	{
		char onenet_deviceid[64]="";
		sprintf(onenet_deviceid,"onenet_deviceid%d", chn);
		sprintf(res,"products/%s/devices/%s", nvram_safe_get(onenet_productid), nvram_safe_get(onenet_deviceid));
	}
	base64decodekey = base64_decode(nvram_safe_get(onenet_authinfo));
	
	if(base64decodekey == NULL)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "error:base64decodekey == NULL\r\n");
	}
	else
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "base64decodekey == ");
		SMTGW_APP_DUMP_BUFFER(strlen(base64decodekey), base64decodekey);
	}

    char StringForSignature[200] = {0};
	char hmacsharesult[100] = { 0 };
    unsigned char *base64encodebuf = NULL;
	if(atoi(nvram_safe_get(onenet_encytype)) == 1)
	{
		method = "md5";
        snprintf(StringForSignature, sizeof(StringForSignature), "%d\n%s\n%s\n%s", et, method, res, version);
		utils_hmac_md5(TRNS_PROTO_ONENET_STUDIO, StringForSignature, strlen(StringForSignature), hmacsharesult, base64decodekey, strlen(base64decodekey));
        base64encodebuf = base64_encode(hmacsharesult, 16);
    }
	else if(atoi(nvram_safe_get(onenet_encytype)) == 2)
	{
		method = "sha1";
        snprintf(StringForSignature, sizeof(StringForSignature), "%d\n%s\n%s\n%s", et, method, res, version);
		utils_hmac_sha1(TRNS_PROTO_ONENET_STUDIO, StringForSignature, strlen(StringForSignature), hmacsharesult, base64decodekey, strlen(base64decodekey));
        base64encodebuf = base64_encode(hmacsharesult, 20);
    }
	else if(atoi(nvram_safe_get(onenet_encytype)) == 3)
	{
		method = "sha256";
        snprintf(StringForSignature, sizeof(StringForSignature), "%d\n%s\n%s\n%s", et, method, res, version);
		utils_hmac_sha256(TRNS_PROTO_ONENET_STUDIO, StringForSignature, strlen(StringForSignature), hmacsharesult, base64decodekey, strlen(base64decodekey));
        base64encodebuf = base64_encode(hmacsharesult, 32);
    }
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "---------method = %s\n", method);
	
	if(base64encodebuf == NULL)
	{
		DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "error:base64encodebuf == NULL\r\n");
	}
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "sign:%s\r\n",base64encodebuf);

	free(base64decodekey);
	
	char token[200] = {0};
	char urlcodebuf[200] = {0};
	strcat(token,"version=");
	strcpy(urlcodebuf,version);
	if(pro == TRNS_PROTO_ONENET_IOT)
	{
		urlencode(urlcodebuf);
	}
	strcat(token,urlcodebuf);
	memset(urlcodebuf,0,sizeof(urlcodebuf));

	strcat(token,"&res=");
	strcpy(urlcodebuf,res);
	urlencode(urlcodebuf);
	strcat(token,urlcodebuf);
	memset(urlcodebuf,0,sizeof(urlcodebuf));

	strcat(token,"&et=");
	sprintf(urlcodebuf,"%d",et);
	if(pro == TRNS_PROTO_ONENET_IOT)
	{
		urlencode(urlcodebuf);
	}
	strcat(token,urlcodebuf);
	memset(urlcodebuf,0,sizeof(urlcodebuf));
	
	strcat(token,"&method=");
	strcpy(urlcodebuf,method);
	urlencode(urlcodebuf);
	strcat(token,urlcodebuf);
	memset(urlcodebuf,0,sizeof(urlcodebuf));

	strcat(token,"&sign=");
	strcpy(urlcodebuf,base64encodebuf);
	urlencode(urlcodebuf);
	strcat(token,urlcodebuf);
	memset(urlcodebuf,0,sizeof(urlcodebuf));

	//DBGDUMP(LOG_LEVEL_NORMAL, LOG_LEVEL_NORMAL,"Token: [%s]\r\n",token);
	free(base64encodebuf);
	nvram_set("onenet_token", token);
	return token;
}


int Onenet_Mqtt_Send_v25(ct_t *ct, char *buf, int len)
{
	int ret = 0;
	int err = MQTTERR_NOERROR;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	char connstat[48]="";
	sprintf(connstat, "connstat%d", ct->idx+1);
	ret = pack_onenet_json_node_l(p->onenet_reporttype, buf);
	//report_ack_timeout++;
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n",ret, p->pubtopic);
	PRINT_APP_TRACE(buf, ret);

	if(0==atoi(nvram_safe_get(connstat))) 
	{
		if(p->datastore==1) 
		{
			common_history_msg_store(ct, buf);
		}
	}
	else 
	{
		struct MqttSampleContext ctx;
		MqttBuffer_Init(ctx.mqttbuf);
		ctx.mqttfd = ct->sockfd;
		if(p->onenet_id > 65535)
		{
			p->onenet_id = 0;
		}
	    err = Mqtt_PackDataPointByString(ctx.mqttbuf, p->onenet_id++, 0, p->onenet_reporttype, buf, strlen(buf), 0, 0, 1);
		int bytes = Mqtt_SendPkt_v25(ct, ctx.mqttctx, ctx.mqttbuf, 0);
		if(bytes < 0) 
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Failed to send the packet to the server.\n");
			return -1;
		}
	}
}
int Onenet_Get_Mqtt_Sockfd(struct mosquitto *mosq)
{
	return mosq->sock;
}

int Onenet_Change_Send_v25(ct_t *ct, char *buf, int len)
{
	int err = MQTTERR_NOERROR;
	int ret = 0;
	ct_mqtt_t *p = &ct->pa.mqtt_s;
	char connstat[48]="";
	sprintf(connstat, "connstat%d", ct->idx+1);
	ret = pack_onenet_json_node_l(p->onenet_reporttype, buf);
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "==>len:%d, topic:%s\n",ret, p->pubtopic);
	PRINT_APP_TRACE(buf, ret);

	if(0==atoi(nvram_safe_get(connstat))) 
	{
		if(p->datastore==1) 
		{
			common_history_msg_store(ct, buf);
		}
	}
	else 
	{
		struct MqttSampleContext ctx;
		MqttBuffer_Init(ctx.mqttbuf);
		ctx.mqttfd = ct->sockfd;
		if(p->onenet_id > 65535)
		{
			p->onenet_id = 0;
		}
	    err = Mqtt_PackDataPointByString(ctx.mqttbuf, p->onenet_id++, 0, p->onenet_reporttype, buf, strlen(buf), 0, 0, 1);
		int bytes = Mqtt_SendPkt_v25(ct, ctx.mqttctx, ctx.mqttbuf, 0);
		if(bytes < 0) 
		{
			DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "Failed to send the packet to the server.\n");
			return -1;
		}
	}
}

int Onenet_Proc()
{
	while(1) 
	{
		if(g_pkt_id > 65535)
		{
			g_pkt_id = 0;
		}
    }
	DBGDUMP(LOG_LEVEL_DEBUG, LOG_LEVEL_DEBUG, "exit Onenet_Proc!\n");
    return 0;
}


