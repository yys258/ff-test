#
# Linux log Makefile
#
# Copyright 2001-2003, Broadcom Corporation
# All Rights Reserved.
#
# THIS SOFTWARE IS OFFERED "AS IS", AND BROADCOM GRANTS NO WARRANTIES OF ANY
# KIND, EXPRESS OR IMPLIED, BY STATUTE, COMMUNICATION OR OTHERWISE. BROADCOM
# SPECIFICALLY DISCLAIMS ANY IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS
# FOR A SPECIFIC PURPOSE OR NONINFRINGEMENT CONCERNING THIS SOFTWARE.
#
# $Id: Makefile,v 1.5 2003/10/29 03:43:55 honor Exp $
#

include $(TOP)/.config

ifeq ($(CONFIG_MSSID),y)
ifeq ($(CONFIG_BUFFALO),y)
CFLAGS	+= -I. -I$(SRCBASE)/include.bcm -Wall
else
CFLAGS	+= -I. -I$(SRCBASE)/include.v24 -Wall 
endif
else
CFLAGS	+= -I. -I$(SRCBASE)/include.v23 -Wall
endif
#CFLAGS	+= -g -DDEBUG
CFLAGS	+= -s $(COPTS) -fPIC
LDFLAGS += -L.
ifeq ($(ARCH),powerpc)
CFLAGS  += -DHAVE_MAGICBOX -fpic
endif
ifeq ($(ARCHITECTURE),gateworx)
CFLAGS  += -DHAVE_GATEWORX
CFLAGS  += -DHAVE_XSCALE
endif

ifeq ($(CONFIG_MADWIFI),y)
CFLAGS += -DHAVE_MADWIFI
endif
ifeq ($(CONFIG_FONERA),y)
CFLAGS += -DHAVE_FONERA
endif
ifeq ($(CONFIG_FF62544000149B8B),y)
CFLAGS += -DHAVE_FF62544000149B8B
endif
ifeq ($(CONFIG_RT2880),y)
CFLAGS += -DHAVE_RT2880
endif
ifeq ($(CONFIG_RT3052),y)
CFLAGS += -DHAVE_RT3052
endif
ifeq ($(CONFIG_STORM),y)
CFLAGS += -DHAVE_STORM
endif
ifeq ($(CONFIG_NAND_FLASH),y)
CFLAGS += -DHAVE_NAND_FLASH
endif
ifeq ($(CONFIG_WHRAG108),y)
CFLAGS += -DHAVE_WHRAG108
endif
ifeq ($(CONFIG_DUALSIM),y)
CFLAGS += -DHAVE_DUALSIM
endif
ifeq ($(CONFIG_GPS_APP),y)
CFLAGS += -DHAVE_GPS_APP
endif
ifeq ($(CONFIG_ZIGBEE_APP),y)
CFLAGS += -DHAVE_ZIGBEE_APP
endif
ifeq ($(CONFIG_TW6600),y)
CFLAGS += -DHAVE_TW6600
endif
ifeq ($(CONFIG_X86),y)
CFLAGS += -DHAVE_X86
endif
ifeq ($(CONFIG_LSX),y)
CFLAGS += -DHAVE_LSX
endif
ifeq ($(CONFIG_OUT_HISTORY_LOG),y)
CFLAGS += -DHAVE_OUT_HISTORY_LOG
endif
ifeq ($(CONFIG_WHRHPGN),y)
CFLAGS += -DHAVE_WHRHPGN
endif
ifeq ($(CONFIG_DIR825),y)
CFLAGS += -DHAVE_DIR825
endif
ifeq ($(CONFIG_WRT400),y)
CFLAGS += -DHAVE_WRT400
endif
ifeq ($(CONFIG_WZRG450),y)
CFLAGS += -DHAVE_WZRG450
endif
ifeq ($(CONFIG_DANUBE),y)
CFLAGS += -DHAVE_DANUBE
endif
ifeq ($(CONFIG_NOWIFI),y)
CFLAGS += -DHAVE_NOWIFI
endif
ifeq ($(CONFIG_DIST),"micro")
CFLAGS += -DHAVE_MICRO
endif
ifeq ($(CONFIG_DIST),"micro-special")
CFLAGS += -DHAVE_MICRO
endif
ifeq ($(CONFIG_WZRG300NH),y)
CFLAGS += -DHAVE_WZRG300NH
endif
ifeq ($(CONFIG_WZRHPAG300NH),y)
CFLAGS += -DHAVE_WZRHPAG300NH
endif
ifeq ($(CONFIG_TEW632BRP),y)
CFLAGS += -DHAVE_TEW632BRP
endif
ifeq ($(CONFIG_TG2521),y)
CFLAGS += -DHAVE_TG2521
endif
ifeq ($(CONFIG_WR1043),y)
CFLAGS += -DHAVE_WR1043
endif
ifeq ($(CONFIG_NVRAM_60K),y)
CFLAGS += -DHAVE_NVRAM_60K
endif
ifeq ($(CONFIG_NVRAM_64K),y)
CFLAGS += -DHAVE_NVRAM_64K
endif
ifeq ($(CONFIG_NVRAM_256K),y)
CFLAGS += -DHAVE_NVRAM_256K
endif
ifeq ($(CONFIG_NVRAM_1M),y)
CFLAGS += -DHAVE_NVRAM_1M
endif

ifeq ($(CONFIG_IPQ8072),y)
CFLAGS += -DHAVE_IPQ8072
endif
ifeq ($(CONFIG_GCC54),y)
CFLAGS += -DHAVE_GCC54
endif
CFLAGS += $(COMMON_CFLAGS)
vpath %.c $(SRCBASE)/shared/log
all: liblog.so

LDFLAGS	+= -L$(TOP)/nvram -L$(INSTALLDIR)/nvram/usr/lib -lnvram -L$(TOP)/libutils -lutils -ldl -lcrypt -lpthread
CFLAGS += -I$(LINUXDIR) -I$(TOP)/shared  -I$(TOP)/libutils

install: all
	install -D liblog.so $(INSTALLDIR)/lib/liblog.so
	$(STRIP) $(INSTALLDIR)/lib/liblog.so

clean:
	rm -f *.o *.a *.so log

ifeq ($(ARCH),mips)
liblog.so: log.o
	$(LD) -shared -o $@ $^
	$(AR) rsc -o liblog.a $^
endif
ifeq ($(ARCH),mipsel)
liblog.so: log.o
	$(LD) -shared -o $@ $^
ifeq ($(CONFIG_LORA_GW),y)
	$(AR) rsc -o liblog.a $^
else ifeq ($(CONFIG_GCC49),y)
	$(AR) rsc -o liblog.a $^
else ifeq ($(CONFIG_GCC54),y)
	$(AR) rsc -o liblog.a $^
else
	$(AR) arc -o liblog.a $^
endif
endif

ifeq ($(ARCH),arm)
liblog.so: log.o
	$(LD) -shared -o $@ $^
ifeq ($(CONFIG_GCC52),y)
	$(AR) rsc -o liblog.a $^
endif
endif

log: log.o
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS) -llog
