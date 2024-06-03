include $(TOP)/.config

ifndef CFLAGS
CFLAGS = -02 -Wall -g
endif
DES_OBJS = public_json
CFLAGS  = -I. -I$(TOP)/shared -I$(SRCBASE)/include.bcm -Wall -I$(SRCBASE)/ -I./public_json -I./queue
LDFLAGS = -L$(TOP)/nvram -L$(INSTALLDIR)/nvram/usr/lib -lpthread -lnvram  -L$(TOP)/ddwrtlog -L$(INSTALLDIR)/nvram/usr/lib -lddwrtlog -L$(TOP)/libutils -lutils -lcrypt -ldl -g

ifeq ($(CONFIG_SER_IHDC),y)
CFLAGS += -DHAVE_SER_IHDC
endif
ifeq ($(CONFIG_DUALSIM),y)
CFLAGS += -DHAVE_DUALSIM
endif
ifeq ($(CONFIG_ITRON),y)
CFLAGS += -DHAVE_ITRON
endif
ifeq ($(CONFIG_JSYG),y)
CFLAGS += -DHAVE_JSYG
endif
ifeq ($(CONFIG_FIVE_SERIAL_SVR),y)
CFLAGS += -DHAVE_FIVE_SERIAL_SVR
endif
ifeq ($(CONFIG_SHANGHAI_HANPING),y)
CFLAGS += -DHAVE_SHANGHAI_HANPING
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

ifeq ($(CONFIG_YG_SMS_CUSTOMIZED),y)
CFLAGS += -DHAVE_YG_SMS_CUSTOMIZED
endif

ifeq ($(CONFIG_OVERSEA),y)
CFLAGS += -DHAVE_OVERSEA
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

ifeq ($(CONFIG_QCA9531),y)
CFLAGS += -DHAVE_QCA9531
endif

ifeq ($(CONFIG_MTK7620),y)
CFLAGS += -DHAVE_MTK7621
endif

ifeq ($(CONFIG_MTK7621),y)
CFLAGS += -DHAVE_MTK7621
endif

ifeq ($(CONFIG_MQTT_ONECYBER),y)
CFLAGS += -DHAVE_MQTT_ONECYBER
endif

ifeq ($(CONFIG_HUAWEI_AUTH),y)
CFLAGS += -DHAVE_HUAWEI_AUTH
endif

ifeq ($(CONFIG_FF62532000562275_2),y)
CFLAGS += -DHAVE_FF62532000562275_2
endif

ifeq ($(CONFIG_JFFS2),y)
CFLAGS += -DHAVE_JFFS2
endif

EXEC = mqtt_onecyber

SRC		:= $(wildcard *.c)
OBJS    := $(patsubst %.c, %.o, $(SRC))
OBJS    += $(TOP)/cJSON/cJSON.o public_json/md5.o public_json/sha1.o public_json/sha256.o queue/lin_msgqueue.o
CFLAGS  += -I$(TOP)/cJSON/ 

all: $(EXEC)
FLTFLAGS += -s 8192

$(EXEC): $(OBJS) 
	@echo "*********** build mqtt+cjson *************"
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJS)

install:
	chmod a+x $(EXEC)
	install -d 		$(INSTALLDIR)/mqtt_onecyber/usr/sbin
	install $(EXEC) $(INSTALLDIR)/mqtt_onecyber/usr/sbin/
clean:
	rm -f $(EXEC) *.elf *.gdb *.o public_json/*.o queue/*.o $(TOP)/cJSON/*.o

