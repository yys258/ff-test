include $(TOP)/.config

ifndef CFLAGS
CFLAGS = -02 -Wall -g
endif

CFLAGS  = -I. -I$(TOP)/shared -I$(SRCBASE)/include.bcm -Wall -I$(SRCBASE)/ -I$(TOP)/log

LDFLAGS += -L$(TOP)/nvram -I$(LINUXDIR) -L$(INSTALLDIR)/nvram/usr/lib -lnvram -L$(TOP)/libutils -lutils -ldl -lcrypt 
#ifeq ($(CONFIG_MQTT_SQ),y)
LDFLAGS+= -lpthread
#endif

CXX=$(ARCH)-linux-g++

ifeq ($(CONFIG_SER_IHDC),y)
CFLAGS += -DHAVE_SER_IHDC
endif
ifeq ($(CONFIG_FIVE_DCUDP),y)
CFLAGS += -DHAVE_FIVE_DCUDP
endif
ifeq ($(CONFIG_PKGFWD),y)
CFLAGS += -DHAVE_PKGFWD
endif
ifeq ($(CONFIG_DUALSIM),y)
CFLAGS += -DHAVE_DUALSIM
endif
ifeq ($(CONFIG_ITRON),y)
CFLAGS += -DHAVE_ITRON
endif
ifeq ($(CONFIG_FF62544002080BBC),y)
CFLAGS += -DHAVE_FF62544002080BBC
endif
ifeq ($(CONFIG_OUT_HISTORY_LOG),y)
CFLAGS += -DHAVE_OUT_HISTORY_LOG
LDFLAGS	+= -L$(TOP)/log/ -llog
endif
ifeq ($(CONFIG_FF625320001689D8),y)
CFLAGS += -DHAVE_FF625320001689D8
endif
ifeq ($(CONFIG_FF6251100145016B),y)
CFLAGS += -DHAVE_FF6251100145016B
endif
ifeq ($(CONFIG_FF625440004619FD_F3946),y)
CFLAGS += -DHAVE_FF625440004619FD_F3946
endif
ifeq ($(CONFIG_FF62532000191162_GPS),y)
CFLAGS += -DHAVE_FF62532000191162_GPS
endif
ifeq ($(CONFIG_DUAL_CENTER_SER),y)
CFLAGS += -DHAVE_DUAL_CENTER_SER
endif
ifeq ($(CONFIG_DUAL_CENTER_SER_DCUDP),y)
CFLAGS += -DHAVE_DUAL_CENTER_SER_DCUDP
endif
ifeq ($(CONFIG_FF91202004048UBM),y)
CFLAGS += -DHAVE_FF91202004048UBM
endif
ifeq ($(CONFIG_FF7910000009822A),y)
CFLAGS += -DHAVE_FF7910000009822A
endif
ifeq ($(CONFIG_FF9020230308Y3QV),y)
CFLAGS += -DHAVE_FF9020230308Y3QV
endif
ifeq ($(CONFIG_FF62511000882AE7),y)
CFLAGS += -DHAVE_FF62511000882AE7
endif
ifeq ($(CONFIG_FF7370000009062B),y)
CFLAGS += -DHAVE_FF7370000009062B
endif
ifeq ($(CONFIG_FF0220220922DZ16),y)
CFLAGS += -DHAVE_FF0220220922DZ16
endif
ifeq ($(CONFIG_FF62511000886142),y)
CFLAGS += -DHAVE_FF62511000886142
endif
ifeq ($(CONFIG_FF3720200421ESEJ_R200),y)
CFLAGS += -DHAVE_FF3720200421ESEJ_R200
endif
ifeq ($(CONFIG_FF62535000259BEA_FNR120),y)
CFLAGS += -DHAVE_FF62535000259BEA_FNR120
endif
ifeq ($(CONFIG_SHJYKJ),y)
CFLAGS += -DHAVE_SHJYKJ
endif
ifeq ($(CONFIG_JSYG),y)
CFLAGS += -DHAVE_JSYG
endif
ifeq ($(CONFIG_FF62511000882A4E),y)
CFLAGS += -DHAVE_FF62511000882A4E
endif
ifeq ($(CONFIG_FF88200000087535_ATE1),y)
CFLAGS += -DHAVE_FF88200000087535_ATE1
endif
ifeq ($(CONFIG_FIVE_SERIAL_SVR),y)
CFLAGS += -DHAVE_FIVE_SERIAL_SVR
endif
ifeq ($(CONFIG_SHANGHAI_HANPING),y)
CFLAGS += -DHAVE_SHANGHAI_HANPING
endif
ifeq ($(CONFIG_MAXON_MODBUS),y)
CFLAGS += -DHAVE_MAXON_MODBUS
endif
ifeq ($(CONFIG_MTK7621),y)
CFLAGS += -DHAVE_MTK7621
endif
ifeq ($(CONFIG_SHHWXT),y)
CFLAGS += -DHAVE_SHHWXT
endif
ifeq ($(CONFIG_PANDA),y)
CFLAGS += -DHAVE_PANDA
endif
ifeq ($(CONFIG_KDX),y)
CFLAGS += -DHAVE_KDX
endif
ifeq ($(CONFIG_SIX_SERIAL),y)
CFLAGS += -DHAVE_SIX_SERIAL
endif
ifeq ($(CONFIG_BJXWJL),y)
CFLAGS += -DHAVE_BJXWJL
endif
ifeq ($(CONFIG_FF9020200429WBA7),y)
CFLAGS += -DHAVE_FF9020200429WBA7
endif
ifeq ($(CONFIG_JYLX),y)
CFLAGS += -DHAVE_JYLX
endif
ifeq ($(CONFIG_HUAWEI),y)
CFLAGS += -DHAVE_HUAWEI
endif
ifeq ($(CONFIG_EM770_FOR_COMTEST),y)
CFLAGS += -DHAVE_XM_HAN_LIN_DA
endif
ifeq ($(CONFIG_SER_SMS),y)
CFLAGS += -DHAVE_SER_SMS
endif
ifeq ($(CONFIG_YG_SMS_CUSTOMIZED),y)
CFLAGS += -DHAVE_YG_SMS_CUSTOMIZED
endif
ifeq ($(CONFIG_FF8520220408MM9T),y)
CFLAGS += -DHAVE_FF8520220408MM9T
endif
ifeq ($(CONFIG_FF88200000087535_tcp_sms),y)
CFLAGS += -DHAVE_FF88200000087535_tcp_sms
endif
ifeq ($(CONFIG_ZHGL),y)
CFLAGS += -DHAVE_ZHGL
endif
ifeq ($(CONFIG_HZZY),y)
CFLAGS += -DHAVE_HZZY
endif
ifeq ($(CONFIG_LNDDJY),y)
CFLAGS += -DHAVE_LNDDJY
endif
ifeq ($(CONFIG_TJYK_DCTCP),y)
CFLAGS += -DHAVE_TJYK_DCTCP
endif
ifeq ($(CONFIG_OVERSEA),y)
CFLAGS += -DHAVE_OVERSEA
endif
ifeq ($(CONFIG_OVERSEA2),y)
CFLAGS += -DHAVE_OVERSEA2
endif
ifeq ($(CONFIG_FF625350002344A8),y)
CFLAGS += -DHAVE_FF625350002344A8
endif
ifeq ($(CONFIG_FF62543000115AD4),y)
CFLAGS += -DHAVE_FF62543000115AD4
endif
ifeq ($(CONFIG_GHT_FM150_GPS),y)
CFLAGS += -DHAVE_GHT_FM150_GPS
endif

ifeq ($(CONFIG_FF7300000002836A),y)
CFLAGS += -DHAVE_FF7300000002836A
OBJS += custom_fun.o
endif
ifeq ($(CONFIG_FF62533000132C9B_26Q),y)
CFLAGS += -DHAVE_FF62533000132C9B_26Q
endif
ifeq ($(CONFIG_F3X26TB_MUDBUS_TCP),y)
CFLAGS += -DHAVE_F3X26TB_MUDBUS_TCP
endif

ifeq ($(CONFIG_FF4020211203ZE2B),y)
CFLAGS += -DHAVE_FF4020211203ZE2B
endif

ifeq ($(CONFIG_FF88200000087535_tcp_sms),y)
CFLAGS += -DHAVE_FF88200000087535_tcp_sms
endif

ifeq ($(CONFIG_FF62511000863034),y)
CFLAGS += -DHAVE_FF62511000863034
endif

ifeq ($(CONFIG_FF80200000060EF7),y)
CFLAGS += -DHAVE_FF80200000060EF7
endif
ifeq ($(CONFIG_FF78500000043BF6),y)
CFLAGS += -DHAVE_FF78500000043BF6
endif
ifeq ($(CONFIG_FF74400000065A4F_Double),y)
CFLAGS += -DHAVE_FF74400000065A4F_Double
endif
ifeq ($(CONFIG_FF62537000139403),y)
CFLAGS += -DHAVE_FF62537000139403
endif
ifeq ($(CONFIG_FF62535000274F2B),y)
CFLAGS += -DHAVE_FF62535000274F2B
endif
ifeq ($(CONFIG_FF62537000613CF1),y)
CFLAGS += -DHAVE_FF62537000613CF1
endif
ifeq ($(CONFIG_FF2320220124GCMV),y)
CFLAGS += -DHAVE_FF2320220124GCMV
endif
ifeq ($(CONFIG_FF62535000274F2B_WATER_PUMP),y)
CFLAGS += -DHAVE_FF62535000274F2B_WATER_PUMP
endif
ifeq ($(CONFIG_FF625350001323CD),y)
CFLAGS += -DHAVE_FF625350001323CD
endif
ifeq ($(CONFIG_GSWS),y)
CFLAGS += -DHAVE_GSWS
endif
ifeq ($(CONFIG_QCA9531),y)
CFLAGS += -DHAVE_QCA9531
endif
ifeq ($(CONFIG_IPQ4019),y)
CFLAGS += -DHAVE_IPQ4019
endif
ifeq ($(CONFIG_FNR400),y)
CFLAGS += -DHAVE_FNR400
endif
ifeq ($(CONFIG_FF82100000040098),y)
CFLAGS += -DHAVE_FF82100000040098
endif
ifeq ($(CONFIG_MODBUS_IOCTRL),y)
CFLAGS += -DHAVE_OVERSEA
endif
ifeq ($(CONFIG_INDIA_MASSHITECH),y)
CFLAGS += -DHAVE_INDIA_MASSHITECH
endif
ifeq ($(CONFIG_TURKISH),y)
CFLAGS += -DHAVE_TURKISH
endif
ifeq ($(CONFIG_SUZHOUDIANXIN),y)
CFLAGS += -DHAVE_SUZHOUDIANXIN
endif
ifeq ($(CONFIG_SHLY),y)
CFLAGS += -DHAVE_SHLY
endif
ifeq ($(CONFIG_ZTELEMETRY),y)
CFLAGS += -DHAVE_ZTELEMETRY
endif
ifeq ($(CONFIG_TYZG),y)
CFLAGS += -DHAVE_TYZG
endif
ifeq ($(CONFIG_ROTODA),y)
CFLAGS += -DHAVE_ROTODA
endif
ifeq ($(CONFIG_MALAYSIA_PEGASUS),y)
CFLAGS += -DHAVE_MALAYSIA_PEGASUS
endif
ifeq ($(CONFIG_DAIMLER_TECHNICAL),y)
CFLAGS += -DHAVE_DAIMLER_TECHNICAL
endif
ifeq ($(CONFIG_SER_HTTP),y)
CFLAGS += -DHAVE_SER_HTTP
endif
ifeq ($(CONFIG_ZGKT),y)
CFLAGS += -DHAVE_ZGKT
endif
ifeq ($(CONFIG_ZGKT_NEW),y)
CFLAGS += -DHAVE_ZGKT_NEW
endif
ifeq ($(CONFIG_BeiJingXinShiKong),y)
CFLAGS += -DHAVE_BeiJingXinShiKong
endif
ifeq ($(CONFIG_PvtLtd),y)
CFLAGS += -DHAVE_PvtLtd
endif
ifeq ($(CONFIG_HangZhouZongSheng),y)
CFLAGS += -DHAVE_HangZhouZongSheng
endif
ifeq ($(CONFIG_BEIJING_ELITEL),y)
CFLAGS += -DHAVE_BEIJING_ELITEL
endif
ifeq ($(CONFIG_HangTianWuYuan),y)
CFLAGS += -DHAVE_HangTianWuYuan
endif
ifeq ($(CONFIG_PACEMAKER),y)
CFLAGS += -DHAVE_PACEMAKER
endif
ifeq ($(CONFIG_GuangZhouAiXin),y)
CFLAGS += -DHAVE_GuangZhouAiXin
endif
ifeq ($(CONFIG_BeiJingShengZhe),y)
CFLAGS += -DHAVE_BeiJingShengZhe
endif
ifeq ($(CONFIG_THIRD_LINK),y)
CFLAGS += -DHAVE_THIRD_LINK
endif
ifeq ($(CONFIG_Singapore_SnmpModbus),y)
CFLAGS += -DHAVE_Singapore_SnmpModbus
endif
ifeq ($(CONFIG_THREE_CENTER),y)
CFLAGS += -DHAVE_THREE_CENTER
endif
ifeq ($(CONFIG_PRINT_LOG),y)
CFLAGS += -DHAVE_PRINT_LOG
endif
ifeq ($(CONFIG_F3x26TB_SER),y)
CFLAGS += -DHAVE_F3x26TB_SER
endif
ifeq ($(CONFIG_ELEC_MULTICENTER),y)
CFLAGS += -DHAVE_ELEC_MULTICENTER
endif
ifeq ($(CONFIG_F3x26TB),y)
CFLAGS += -DHAVE_F3x26TB
endif
ifeq ($(CONFIG_F3X14_D),y)
CFLAGS += -DHAVE_F3X14_D
endif
ifeq ($(CONFIG_FF62543000158E9D),y)
CFLAGS += -DHAVE_FF62543000158E9D
endif

ifeq ($(CONFIG_FF78400000024143_India),y)
CFLAGS += -DHAVE_FF78400000024143_India
endif

ifeq ($(CONFIG_FF3120210329RC00_FNR120),y)
CFLAGS += -DHAVE_FF3120210329RC00_FNR120
endif

ifeq ($(CONFIG_FF6251100086004A),y)
CFLAGS += -DHAVE_FF6251100086004A
endif

ifeq ($(CONFIG_FF62543000115AD4),y)
CFLAGS += -DHAVE_FF62543000115AD4
endif
ifeq ($(CONFIG_FF86000000039C74),y)
CFLAGS += -DHAVE_FF86000000039C74
endif
ifeq ($(CONFIG_MQTT_SQ),y)
CFLAGS += -DHAVE_MQTT_SQ
endif
ifeq ($(CONFIG_CHECK_SMS_ALARM),y)
CFLAGS += -DHAVE_CHECK_SMS_ALARM
endif
ifeq ($(CONFIG_HFSX),y)
CFLAGS += -DHAVE_HFSX
endif
ifeq ($(CONFIG_FF62533000199781_26Q),y)
CFLAGS += -DHAVE_FF62533000199781_26Q
endif
ifeq ($(CONFIG_MUT_SVR_ENC),y)
CFLAGS += -DHAVE_MUT_SVR_ENC
endif
ifeq ($(CONFIG_USE_TTYHSL),y)
CFLAGS += -DHAVE_USE_TTYHSL
endif
ifeq ($(CONFIG_FF62532000529267),y)
CFLAGS += -DHAVE_FF62532000529267
endif
ifeq ($(CONFIG_FF91100000011F44),y)
CFLAGS += -DHAVE_FF91100000011F44
endif
CFLAGS += $(COMMON_CFLAGS)


EXEC = ser_app
ifeq ($(CONFIG_FIVE_SERIAL_SVR),y)
#ifeq ($(CONFIG_BEIJING_ELITEL),y)
#OBJS = serial_five_svr_elitel.o timeout.o loop_queue.o udp_client_five_svr.o
#else
ifeq ($(CONFIG_FF62535000259BEA_FNR120),y)
OBJS = serial_five_svr_FF62535000259BEA_FNR120.o timeout.o loop_queue.o udp_client_five_svr.o udp_client_xjdq.o IHDC.o
else
OBJS = serial_five_svr.o timeout.o loop_queue.o udp_client_five_svr.o
endif
#endif
else ifeq ($(CONFIG_HOLDLUCK_ZYT),y)
CFLAGS += -DHAVE_HOLDLUCK_ZYT
OBJS = serial_five_svr.o timeout.o loop_queue.o udp_client.o
else ifeq ($(CONFIG_SHLY),y)
#OBJS = serial.o timeout.o loop_queue.o udp_client.o IHDC.o shanghailianying.o
OBJS = serial.o timeout.o loop_queue.o udp_client.o udp_client_xjdq.o IHDC.o shanghailianying.o
else ifeq ($(CONFIG_TYZG),y)
OBJS = serial.o timeout.o loop_queue.o udp_client.o taiyuanzhonggong.o
else
ifeq ($(CONFIG_SER_IHDC),y)
ifeq ($(CONFIG_F3X14_D),y)
ifeq ($(CONFIG_ELEC_MULTICENTER),y)
OBJS = serial_F3x14_D.o timeout.o loop_queue.o udp_client_xjdq.o IHDC_f3x14multicenter.o udp_client.o ff_stream.o data_proc.o data_proc_55AA.o
else
OBJS = serial_F3x14_D.o timeout.o loop_queue.o udp_client_xjdq.o IHDC.o udp_client.o ff_stream.o data_proc.o
endif
else
ifeq ($(CONFIG_FF6251100086004A),y)
OBJS = serial.o timeout.o loop_queue.o udp_client_xjdq.o IHDC.o udp_client.o ping_proc_FF6251100086004A.o cztcp_proc.o
else
ifeq ($(CONFIG_DUAL_CENTER_SER),y)
OBJS = serial.o timeout.o loop_queue.o udp_client_xjdq_FF62532000112A25.o IHDC.o udp_client.o
#OBJS = serial.o timeout.o loop_queue.o udp_client_xjdq.o IHDC.o udp_client.o
else
OBJS = serial.o timeout.o loop_queue.o udp_client_xjdq.o IHDC.o udp_client.o  
endif
endif
endif
else
OBJS = serial.o timeout.o loop_queue.o udp_client.o
endif
endif
OBJS += custom_fun.o
ifeq ($(CONFIG_FF6253700033620B),y)
OBJS += double_socket.o
endif
ifeq ($(CONFIG_DUAL_CENTER_SER),y)
OBJS += double_socket_FF62532000112A25.o
endif
ifeq ($(CONFIG_FF62532000112A25),y)
OBJS += double_socket.o
endif
ifeq ($(CONFIG_FF62511000869964),y)
CFLAGS += -DHAVE_FF62511000869964
OBJS +=rdp.o librdp.o
endif

ifeq ($(CONFIG_FF6251300011055F),y)
OBJS += serial_dtu_gps.o
endif
ifeq ($(CONFIG_FF62531000190319),y)
CFLAGS += -DHAVE_FF62531000190319
OBJS += FF62531000190319/FF62531000190319.o
endif
ifeq ($(CONFIG_FF62511000865170),y)
CFLAGS += -DHAVE_FF62511000865170
OBJS += FF62511000865170/FF62511000865170.o
endif

ifeq ($(CONFIG_FF62543000158E9D),y)
CFLAGS += -DHAVE_FF62543000158E9D
OBJS += FTPAPI.o
endif

ifeq ($(CONFIG_FF6420210914NLM1_FNR100),y)
CFLAGS += -DHAVE_FF6420210914NLM1_FNR100 -I$(TOP)/cJSON/
OBJS +=$(TOP)/cJSON/cJSON.o
endif

ifeq ($(CONFIG_FF9920200616IXVV),y)
CFLAGS += -DHAVE_FF9920200616IXVV -I$(TOP)/cJSON/
OBJS +=$(TOP)/cJSON/cJSON.o
endif

ifeq ($(CONFIG_FF62535000286645_MQTT),y)
CFLAGS += -DHAVE_FF62535000286645_MQTT
MQTT_DIR = mqtt
MQTT_OBJS = cloud_data.o $(MQTT_DIR)/mosquitto.o $(MQTT_DIR)/logging_mosq.o $(MQTT_DIR)/memory_mosq.o $(MQTT_DIR)/messages_mosq.o mqtt/net_mosq.o \
        $(MQTT_DIR)/read_handle.o $(MQTT_DIR)/read_handle_client.o $(MQTT_DIR)/read_handle_shared.o $(MQTT_DIR)/send_mosq.o $(MQTT_DIR)/send_client_mosq.o $(MQTT_DIR)/thread_mosq.o $(MQTT_DIR)/util_mosq.o $(MQTT_DIR)/will_mosq.o \
        $(MQTT_DIR)/time_mosq.o $(MQTT_DIR)/client_shared.o

OBJS +=$(MQTT_OBJS)
CFLAGS +=-I$(MQTT_DIR)
endif
ifeq ($(CONFIG_SER_MQTT),y)
CFLAGS += -DHAVE_SER_MQTT
MQTT_DIR = mqtt
MQTT_OBJS = cloud_data.o $(MQTT_DIR)/mosquitto.o $(MQTT_DIR)/logging_mosq.o $(MQTT_DIR)/memory_mosq.o $(MQTT_DIR)/messages_mosq.o mqtt/net_mosq.o \
        $(MQTT_DIR)/read_handle.o $(MQTT_DIR)/read_handle_client.o $(MQTT_DIR)/read_handle_shared.o $(MQTT_DIR)/send_mosq.o $(MQTT_DIR)/send_client_mosq.o $(MQTT_DIR)/thread_mosq.o $(MQTT_DIR)/util_mosq.o $(MQTT_DIR)/will_mosq.o \
        $(MQTT_DIR)/time_mosq.o $(MQTT_DIR)/client_shared.o

OBJS +=$(MQTT_OBJS)
CFLAGS +=-I$(MQTT_DIR)
endif
ifeq ($(CONFIG_FF625440003813BC),y)
CFLAGS += -DHAVE_FF625440003813BC
MQTT_DIR = mqtt
MQTT_OBJS = cloud_data.o $(MQTT_DIR)/mosquitto.o $(MQTT_DIR)/logging_mosq.o $(MQTT_DIR)/memory_mosq.o $(MQTT_DIR)/messages_mosq.o mqtt/net_mosq.o \
        $(MQTT_DIR)/read_handle.o $(MQTT_DIR)/read_handle_client.o $(MQTT_DIR)/read_handle_shared.o $(MQTT_DIR)/send_mosq.o $(MQTT_DIR)/send_client_mosq.o $(MQTT_DIR)/thread_mosq.o $(MQTT_DIR)/util_mosq.o $(MQTT_DIR)/will_mosq.o \
        $(MQTT_DIR)/time_mosq.o $(MQTT_DIR)/client_shared.o

OBJS +=$(MQTT_OBJS)
CFLAGS +=-I$(MQTT_DIR)
else ifeq ($(CONFIG_FF882000000356D0),y)
MQTT_DIR = mqtt
MQTT_OBJS = mdbs2mqtt.o cloud_data.o $(MQTT_DIR)/mosquitto.o $(MQTT_DIR)/logging_mosq.o $(MQTT_DIR)/memory_mosq.o $(MQTT_DIR)/messages_mosq.o mqtt/net_mosq.o \
    $(MQTT_DIR)/read_handle.o $(MQTT_DIR)/read_handle_client.o $(MQTT_DIR)/read_handle_shared.o $(MQTT_DIR)/send_mosq.o $(MQTT_DIR)/send_client_mosq.o $(MQTT_DIR)/thread_mosq.o $(MQTT_DIR)/util_mosq.o $(MQTT_DIR)/will_mosq.o \
    $(MQTT_DIR)/time_mosq.o $(MQTT_DIR)/client_shared.o
OBJS +=$(MQTT_OBJS)
CFLAGS +=-I$(MQTT_DIR)
endif
ifeq ($(CONFIG_FF625440003757B4),y)
CFLAGS += -DHAVE_FF625440003757B4
CFLAGS += -DWITH_TLS
CFLAGS += -DWITH_TLS_PSK
CFLAGS += -DFINAL_WITH_TLS_PSK
LDFLAGS += -lpthread
CFLAGS  += -pthread

MQTT_DIR = $(TOP)/smart_gateway/mqtt
MQTT_SRC_DIR = $(TOP)/smart_gateway/mosquitto-1.6.4
MQTT_LIB_SRC = $(shell find $(MQTT_SRC_DIR)/lib -name '*.c')
MQTT_LIB_OBJ = $(subst .c,.o, $(MQTT_LIB_SRC))
MQTT_OBJS =  $(MQTT_LIB_OBJ)


OBJS += cloud_data.o $(MQTT_DIR)/client_shared.o $(MQTT_OBJS)
LDFLAGS += -L$(TOP)/$(OPENSSL_PATH_DDWRT) -lcrypto -L$(TOP)/$(OPENSSL_PATH_DDWRT) -lssl -lm
CFLAGS += -I$(MQTT_SRC_DIR) -I$(MQTT_SRC_DIR)/lib -I$(MQTT_DIR) -I$(TOP)/$(OPENSSL_PATH_DDWRT)/include
CFLAGS += -I$(TOP)/smart_gateway/mosquitto-1.6.4/src/deps
endif
ifeq ($(CONFIG_ZTELEMETRY),y)
OBJS += modmgmt.o
endif
ifeq ($(CONFIG_DAIMLER_TECHNICAL),y)
OBJS += sms.o
endif
ifeq ($(CONFIG_ZHGL),y)
OBJS +=  mdbs.o
endif
ifeq ($(CONFIG_TJYK_DCTCP),y)
ifeq ($(CONFIG_ELEC_MULTICENTER),y)
OBJS += dctcp_f3x14multicenter.c
else
OBJS += dctcp.c
endif
endif
ifeq ($(CONFIG_GSWS),y)
OBJS += scnbf.c
endif
ifeq ($(CONFIG_THREE_CENTER),y)
OBJS += three_sockets.o
endif
ifeq ($(CONFIG_DUAL_SMS),y)
CFLAGS += -DHAVE_DUAL_SMS
OBJS += dualsms.o
endif
ifeq ($(CONFIG_SIX_SERIAL),y)
OBJS += six_sockets.o 
endif
ifeq ($(CONFIG_F3x26TB_SER),y)
ifeq ($(CONFIG_FF62537000613CF1),y)
OBJS +=f3x26tb-FF62537000613CF1.o
else
OBJS +=f3x26tb.o
ifeq ($(CONFIG_MULT_SVR),y)
OBJS +=multsvr.o lib_dcudp.o
CFLAGS += -DHAVE_MULT_SVR
endif
endif
endif
ifeq ($(CONFIG_FNR130),y)
OBJS +=f3x26tb.o
ifeq ($(CONFIG_MULT_SVR),y)
OBJS +=multsvr.o lib_dcudp.o
CFLAGS += -DHAVE_MULT_SVR
endif
endif

ifeq ($(CONFIG_F7X26_FIVE_SER),y)
OBJS +=f3x26tb.o
ifeq ($(CONFIG_MULT_SVR),y)
OBJS +=multsvr.o lib_dcudp.o
CFLAGS += -DHAVE_MULT_SVR
endif
endif

ifeq ($(CONFIG_FNR200_V1),y)
ifeq ($(CONFIG_MULT_SVR),y)
OBJS +=multsvr.o lib_dcudp.o
CFLAGS += -DHAVE_MULT_SVR
endif
OBJS +=f3x26tb.o
endif

ifeq ($(CONFIG_ELEC_MULTICENTER),y)
OBJS +=f3x14multicenter_proc.o
endif
ifeq ($(CONFIG_CHECK_SMS_ALARM),y)
OBJS +=check_sms.o
endif
ifeq ($(CONFIG_FF73800000096F94),y)
CFLAGS += -DHAVE_FF73800000096F94
#OBJS += SMS_Demo.o
#LDFLAGS += -L$(TOP)/libiconv-1.14/lib/.libs -liconv
#OBJS += pdu_sms/ff_smsAppSnd.o pdu_sms/sms.o pdu_sms/chgcode.o
endif
ifeq ($(CONFIG_FF62544000314B91),y)
CFLAGS += -DHAVE_FF62544000314B91
endif
ifeq ($(CONFIG_FF0520200506OJGI),y)
CFLAGS += -DHAVE_FF0520200506OJGI
OBJS += tcst.o
endif
ifeq ($(CONFIG_FF6254100011129A),y)
CFLAGS += -DHAVE_FF6254100011129A
OBJS += FF6254100011129A.o
endif

ifeq ($(CONFIG_GPS101),y)
CFLAGS += -DHAVE_GPS101
OBJS += $(TOP)/gps_app/gpsto101.o
endif

ifeq ($(CONFIG_F3X14_D_V2),y)
CFLAGS += -DHAVE_F3X14_D_V2
endif

ifeq ($(CONFIG_FF62537000659E5D), y)
CFLAGS += -DHAVE_FF62537000659E5D
endif
ifeq ($(CONFIG_FF47202107143SSC),y)
CFLAGS += -DHAVE_FF47202107143SSC
endif
ifeq ($(CONFIG_FF62511000191349),y)
CFLAGS += -DHAVE_FF62511000191349
endif

ifeq ($(CONFIG_FF76300000095AB2),y)
CFLAGS += -DHAVE_FF76300000095AB2
endif
ifeq ($(CONFIG_JEAPtyLtd),y)
CFLAGS += -DHAVE_JEAPtyLtd
endif
ifeq ($(CONFIG_FF787000000909B3_IEC101104),y)
CFLAGS += -DHAVE_FF787000000909B3_IEC101104
OBJS += iec/process_iec.o iec/iec104_slave.o iec/p101_master.o
LDFLAGS+= -lpthread
endif
ifeq ($(CONFIG_SER_AT),y)
CFLAGS += -DHAVE_SER_AT
OBJS +=at.o
endif
ifeq ($(CONFIG_NORWAY_EMIT),y)
CFLAGS += -DHAVE_NORWAY_EMIT
endif
ifeq ($(CONFIG_FF62513000121c13),y)
CFLAGS += -DHAVE_FF62513000121c13
endif
ifeq ($(CONFIG_1012104),y)
CFLAGS += -DHAVE_1012104
endif

ifeq ($(CONFIG_FNR130),y)
CFLAGS += -DHAVE_FNR130
endif

ifeq ($(CONFIG_F7X26_FIVE_SER),y)
CFLAGS += -DHAVE_F7X26_FIVE_SER
endif

ifeq ($(CONFIG_FNR200_V1),y)
CFLAGS += -DHAVE_FNR200_V1
endif

ifeq ($(CONFIG_FG300),y)
CFLAGS += -DHAVE_FG300
endif
ifeq ($(CONFIG_FG310),y)
CFLAGS += -DHAVE_FG310
endif
ifeq ($(CONFIG_FG310_MJZH),y)
CFLAGS += -DHAVE_FG310_MJZH
endif
ifeq ($(CONFIG_FG320),y)
CFLAGS += -DHAVE_FG320
endif
ifeq ($(CONFIG_FNR400),y)
CFLAGS += -DHAVE_FNR400
endif
ifeq ($(CONFIG_FV400),y)
CFLAGS += -DHAVE_FV400
endif


ifeq ($(CONFIG_1042101),y)
CFLAGS += -DHAVE_1042101
OBJS +=iec/p104_master.o
OBJS +=iec/iec101_slave.o
OBJS += iec/process_iec104.o
LDFLAGS+= -lpthread 
endif
ifeq ($(CONFIG_FF62544000426FFA),y)
CFLAGS += -DHAVE_FF62544000426FFA
endif
ifeq ($(CONFIG_FF78400000011F5A),y)
CFLAGS += -DHAVE_FF78400000011F5A
endif
ifeq ($(CONFIG_UPLOAD_NR_INFO),y)
CFLAGS += -DHAVE_UPLOAD_NR_INFO
endif
ifeq ($(CONFIG_SER_MQTT_STD),y)
CFLAGS += -DHAVE_SER_MQTT_STD
endif
ifeq ($(CONFIG_FF6251100145016B),y)
CFLAGS += -DHAVE_FF6251100145016B
OBJS +=tcp_forward.o
endif
ifeq ($(CONFIG_FF62542000174F86),y)
CFLAGS += -DHAVE_FF62542000174F86
endif

all: $(EXEC)
FLTFLAGS += -s 10192

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJS)

ifeq ($(CONFIG_SER_DEAMON),y)
ser_deamon: deamon.o
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ deamon.o
endif

install:
	chmod a+x $(EXEC)
	install -d $(INSTALLDIR)/usr/sbin
	install ser_app $(INSTALLDIR)/usr/sbin/
ifeq ($(CONFIG_BeiJingShengZhe),y)
	mkdir $(INSTALLDIR)/etc/
	install ser_app_reset.sh $(INSTALLDIR)/etc/
endif
ifeq ($(CONFIG_FF625440003757B4),y)
#	install -d -m 0755 $(INSTALLDIR)/usr/lib
#	install -m 0755 ./openssl111-26q/libcrypto.so.1.1 $(INSTALLDIR)/usr/lib
#	install -m 0755 ./openssl111-26q/libssl.so.1.1 $(INSTALLDIR)/usr/lib
endif
clean:
	rm -f $(EXEC) *.elf *.gdb *.o $(MQTT_OBJS)


