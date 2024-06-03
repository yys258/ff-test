include $(TOP)/.config
all: OneBox 
LDFLAGS :=  -L$(TOP)/nvram -L$(INSTALLDIR)/nvram/usr/lib -lnvram -L$(TOP)/libutils -lutils -lcrypt -ldl
CFLAGS	= -I. -I$(TOP)/shared -I$(SRCBASE)/include.v24 -Wall -I$(SRCBASE)/

ifeq ($(CONFIG_FF62532000562275_2),y)
CFLAGS += -DHAVE_FF62532000562275_2
objects += timeout.o main.o
endif
ifeq ($(CONFIG_FF62532000562275_PROBE),y)
CFLAGS += -DHAVE_FF62532000562275_PROBE
endif
ifeq ($(CONFIG_DUALSIM),y)
CFLAGS += -DHAVE_DUALSIM
endif
ifeq ($(CONFIG_IPV6),y)
CFLAGS += -DHAVE_DIPV6
endif
ifeq ($(CONFIG_MTK7621),y)
CFLAGS += -DHAVE_MTK7621
endif
ifeq ($(CONFIG_LIBPREALLOC),y)
CFLAGS += -DHAVE_LIBPREALLOC
LDFLAGS += -L$(TOP)/sqlite/.libs/ -lsqlite3
endif

ifeq ($(CONFIG_HUAWEI_AUTH),y)
CFLAGS += -DHAVE_HUAWEI_AUTH
endif

ifeq ($(CONFIG_IPQ4019),y)
CFLAGS += -DHAVE_IPQ4019
endif
ifeq ($(CONFIG_IPQ4019_ENABLE_EXT_MTD),y)
CFLAGS += -DHAVE_IPQ4019_ENABLE_EXT_MTD
endif
ifeq ($(CONFIG_QCA9531),y)
CFLAGS += -DHAVE_QCA9531
endif
ifeq ($(CONFIG_FF62532000562275_JETLINK),y)
CFLAGS += -DHAVE_FF62532000562275_JETLINK
endif
ifeq ($(CONFIG_JFFS2),y)
CFLAGS += -DHAVE_JFFS2
endif
ifeq ($(CONFIG_GCC103),y)
CFLAGS += -DHAVE_GCC103
endif
EXEC = OneBox
all: $(EXEC)

OneBox: $(objects)
ifeq ($(CONFIG_LIBPREALLOC),y)
	$(CC) $(LDFLAGS) $(CFLAGS) -o OneBox $(objects) -L$(TOP)/libprealloc/ -lprealloc -lpthread -ggdb3 -g -rdynamic -fexceptions
else
	$(CC) $(LDFLAGS) $(CFLAGS) -o OneBox $(objects) -lpthread -ggdb3 -g -rdynamic -fexceptions
endif

install:
	chmod a+x $(EXEC)
	install -d $(INSTALLDIR)/usr/sbin
	install $(EXEC)  $(INSTALLDIR)/usr/sbin/
	install -D OneBox.nvramconfig $(INSTALLDIR)/etc/config/OneBox.nvramconfig
#	install -D $(TOP)/OneBox/onecyber_dms $(INSTALLDIR)/usr/sbin
#	install -D $(TOP)/OneBox/onecyber_dms_intf $(INSTALLDIR)/usr/sbin
	install -D $(TOP)/OneBox/onecyber_express $(INSTALLDIR)/usr/sbin
	install -D $(TOP)/OneBox/onecyber_express_intf $(INSTALLDIR)/usr/sbin
clean:
	-rm $(objects) OneBox
