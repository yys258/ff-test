#this file add by xucaiyi at 2012-4
include $(TOP)/.config
all:libipsec.so  
LDFLAGS := -L$(TOP)/nvram -L$(INSTALLDIR)/nvram/usr/lib -lnvram -L$(TOP)/shared -L$(TOP)/libutils -lutils 
CFLAGS +=  -I$(TOP)/libutils -I$(TOP)/shared -I$(TOP)/utils -I$(SRCBASE)/include.v24 -fPIC
ifeq ($(CONFIG_DDWRTLOG),y)
LDFLAGS += -L$(TOP)/ddwrtlog/ -lddwrtlog
CFLAGS += -I$(TOP)/ddwrtlog/
endif
ifeq ($(CONFIG_DUALSIM), y)
CFLAGS += -DHAVE_DUALSIM
ifeq ($(CONFIG_XCYLOADSET),y)
CFLAGS += -DHAVE_XCYLOADSET
endif
endif
ifeq ($(CONFIG_TIANFU),y)
CFLAGS += -DHAVE_TIANFU
endif
ifeq ($(CONFIG_ALIFF77300000086E5A),y)
CFLAGS += -DHAVE_ALIFF77300000086E5A
endif
ifeq ($(CONFIG_IPSEC_OVER_L2TP),y)
CFLAGS += -DHAVE_IPSEC_OVER_L2TP
endif
ifeq ($(CONFIG_IPSEC_OVER_OPENVPN),y)
CFLAGS += -DHAVE_IPSEC_OVER_OPENVPN
endif
ifeq ($(CONFIG_IKEv2), y)
CFLAGS += -DHAVE_IKEv2
endif
ifeq ($(CONFIG_IPSEC_OVER_GRE), y)
CFLAGS += -DHAVE_IPSEC_OVER_GRE
endif
ifeq ($(CONFIG_FF62542000144EE3),y)
CFLAGS += -DHAVE_FF62542000144EE3
endif
ifeq ($(CONFIG_FF625110008861C1),y)
CFLAGS += -DHAVE_FF625110008861C1
endif
ifeq ($(CONFIG_WICO),y)
CFLAGS += -DHAVE_WICO
endif
ifeq ($(CONFIG_MTK7621),y)
CFLAGS += -DHAVE_MTK7621
endif
ifeq ($(CONFIG_MAXON),y)
CFLAGS += -DHAVE_MAXON
endif
ifeq ($(CONFIG_ZIFF),y)
CFLAGS += -DHAVE_ZIFF
endif
ifeq ($(CONFIG_MEXICO_GENERAL_IPSEC2L2TP),y)
CFLAGS += -DHAVE_MEXICO_GENERAL_IPSEC2L2TP
endif
ifeq ($(CONFIG_FF88200000044AEC),y)
CFLAGS += -DHAVE_FF88200000044AEC
endif
ifeq ($(CONFIG_FF76300000095AB2),y)
CFLAGS += -DHAVE_FF76300000095AB2
endif
ifeq ($(CONFIG_FF78400000024143_F3946),y)
CFLAGS += -DHAVE_FF78400000024143_F3946
endif
ifeq ($(CONFIG_IPSEC_NEW_STRONGSWAN),y)
CFLAGS += -DHAVE_IPSEC_NEW_STRONGSWAN
endif
ifeq ($(CONIFG_FF02202109286),y)
CFLAGS += -DHAVE_FF02202109286
endif
ifeq ($(CONFIG_FF862000000905),y)
CFLAGS += -DHAVE_FF862000000905
endif
ifeq ($(CONFIG_FF73300000002908_ipsec),y)
CFLAGS += -DHAVE_FF73300000002908_ipsec
endif
ifeq ($(CONFIG_FF2820220530I7RW_R100V2),y)
CFLAGS += -DHAVE_FF2820220530I7RW_R100V2
endif
CFLAGS += $(COMMON_CFLAGS)
ipsec.o:
ifeq ($(CONFIG_IPSEC_NEW_STRONGSWAN),y)
	$(CC) -c ipsec_strongswan.c $(CFLAGS) -o ipsec.o -fPIC
else
	$(CC) -c ipsec.c $(CFLAGS) -o ipsec.o -fPIC
endif
	echo ************* $(CC) -c ipsec.c $(CFLAGS) -o ipsec.o -fPIC
ipsec_set:main.c
	$(CC) -o $@ main.c $(LDFLAGS) $(CFLAGS) 
install:
	install -d $(INSTALLDIR)/usr/sbin
	install -d $(INSTALLDIR)/lib/
	install libipsec.so $(INSTALLDIR)/lib/
clean:
	rm -rf ipsec_set libipsec.so *.o 
libipsec.so:ipsec.o  ipsec_x509.o
	$(LD) -shared -fPIC -o $@ $^ $(LDFLAGS)

