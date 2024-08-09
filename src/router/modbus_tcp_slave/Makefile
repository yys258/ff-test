#
# 	    Makefile for tcp freemodbus
#
#	 	Copyright (c) 2007 Steven Guo <gotop167@163.com>
#
# ---------------------------------------------------------------------------

# ---------------------------------------------------------------------------
# platform dependencies
# ---------------------------------------------------------------------------
ifneq ($(strip $(shell gcc -v 2>&1 |grep "cygwin")),)
	CYGWIN_BUILD = YES
endif
CC	        = mipsel-linux-gcc
CXX	        = mipsel-linux-g++
OBJCOPY	    = objcopy
INSIGHT     = /opt/insight-x86/bin/insight

# ---------------------------------------------------------------------------
# project specifics
# ---------------------------------------------------------------------------

include ../.config
CFLAGS	    =  -g -Wall -Iport -I./freemodbus-v1.5.0/modbus/rtu \
		-I./freemodbus-v1.5.0/modbus/ascii -I./freemodbus-v1.5.0/modbus/include -I./freemodbus-v1.5.0/modbus/tcp -I ./freemodbus-v1.5.0/proj 
LDFLAGS     =
ifeq ($(CYGWIN_BUILD),YES)
else
LDFLAGS     += -lpthread 
CFLAGS      += -pthread
endif

LDFLAGS += -L$(TOP)/nvram -L$(INSTALLDIR)/nvram/usr/lib -lnvram  -L$(TOP)/ddwrtlog -L$(INSTALLDIR)/nvram/usr/lib -lddwrtlog -L$(TOP)/libutils -lutils 
CFLAGS	+= -I. -I$(TOP)/shared -I$(SRCBASE)/include.v24 -Wall -I$(SRCBASE)/ 
CFLAGS	+= $(INCLUDES)
TGT         = modbus_tcp_slave
OTHER_CSRC  = 
OTHER_ASRC  = 
CSRC        = main.c common.c modbus_master.c timeout.c ./freemodbus-v1.5.0/proj/modbus.c ./freemodbus-v1.5.0/proj/portother.c ./freemodbus-v1.5.0/proj/porttimer.c ./freemodbus-v1.5.0/proj/portserial.c \
             ./freemodbus-v1.5.0/proj/porteventtcp.c ./freemodbus-v1.5.0/proj/portevent.c ./freemodbus-v1.5.0/proj/porttcp.c \
              ./freemodbus-v1.5.0/modbus/mb.c ./freemodbus-v1.5.0/modbus/tcp/mbtcp.c \
              ./freemodbus-v1.5.0/modbus/functions/mbfunccoils.c \
              ./freemodbus-v1.5.0/modbus/functions/mbfuncdiag.c \
              ./freemodbus-v1.5.0/modbus/functions/mbfuncholding.c \
              ./freemodbus-v1.5.0/modbus/functions/mbfuncinput.c \
              ./freemodbus-v1.5.0/modbus/functions/mbfuncother.c \
             ./freemodbus-v1.5.0/modbus/functions/mbfuncdisc.c \
              ./freemodbus-v1.5.0/modbus/functions/mbutils.c \
              ./freemodbus-v1.5.0/modbus/rtu/mbrtu.c \
              ./freemodbus-v1.5.0/modbus/rtu/mbcrc.c \
	      ./freemodbus-v1.5.0/modbus/ascii/mbascii.c
	
ifeq ($(CONFIG_SPABUS),y)
CSRC+=spabus.c
CSRC+=modbus_slave.c
CFLAGS += -DHAVE_SPABUS
endif

ASRC        = 
OBJS        = $(CSRC:.c=.o) $(ASRC:.S=.o)
NOLINK_OBJS = $(OTHER_CSRC:.c=.o) $(OTHER_ASRC:.S=.o)
DEPS        = $(OBJS:.o=.d) $(NOLINK_OBJS:.o=.d)
BIN         = $(TGT)

.PHONY: clean all

all: $(BIN)

debug:
	$(INSIGHT) --se=$(TGT)

$(BIN): $(OBJS) $(NOLINK_OBJS)
	$(CC)  $(OBJS) ${CFLAGS} $(LDLIBS) -o $@ $(LDFLAGS)

clean:
	rm -f $(DEPS)
	rm -f $(OBJS) $(NOLINK_OBJS)
	rm -rf modbus_tcp_slave
clean_obj:
	rm -f $(DEPS)
	rm -f $(OBJS) $(NOLINK_OBJS)

%.o:    %.c
	$(CC) $(CFLAGS) -o $@ -c $<

%.o:    %.S
	$(CC) $(ASFLAGS) -o $@ -c $<

# ---------------------------------------------------------------------------
#  # compiler generated dependencies
# ---------------------------------------------------------------------------
-include $(LWOS_DEPS) $(PORT_DEPS) $(APPL_DEPS)

