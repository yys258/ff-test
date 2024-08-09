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
CFLAGS	    =  -g -Wall -Iport -I./modbus/rtu \
		-I./modbus/ascii -I./modbus/include -I./modbus/tcp -I ./proj
LDFLAGS     =
ifeq ($(CYGWIN_BUILD),YES)
else
LDFLAGS     += -lpthread 
CFLAGS      += -pthread
endif

LDFLAGS += -L$(TOP)/nvram -L$(INSTALLDIR)/nvram/usr/lib -lnvram  -L$(TOP)/ddwrtlog -L$(INSTALLDIR)/nvram/usr/lib -lddwrtlog -L$(TOP)/libutils -lutils
CFLAGS	+= -I. -I$(TOP)/shared -I$(SRCBASE)/include.v24 -Wall -I$(SRCBASE)/

TGT         = mdbs
OTHER_CSRC  = 
OTHER_ASRC  = 
CSRC        = ./proj/modbus.c ./proj/portother.c ./proj/porttimer.c ./proj/portserial.c \
              ./proj/porteventtcp.c ./proj/portevent.c ./proj/porttcp.c \
              ./modbus/mb.c ./modbus/tcp/mbtcp.c \
              ./modbus/functions/mbfunccoils.c \
              ./modbus/functions/mbfuncdiag.c \
              ./modbus/functions/mbfuncholding.c \
              ./modbus/functions/mbfuncinput.c \
              ./modbus/functions/mbfuncother.c \
              ./modbus/functions/mbfuncdisc.c \
              ./modbus/functions/mbutils.c \
               ./modbus/rtu/mbrtu.c \
               ./modbus/rtu/mbcrc.c \
		./modbus/ascii/mbascii.c \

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
	$(CC)  $(OBJS) $(LDLIBS) -o $@ $(LDFLAGS)

clean:
	rm -f $(DEPS)
	rm -f $(OBJS) $(NOLINK_OBJS)
	rm -f $(BIN)

# ---------------------------------------------------------------------------
# rules for code generation
# ---------------------------------------------------------------------------
%.o:    %.c
	$(CC) $(CFLAGS) -o $@ -c $<

%.o:    %.S
	$(CC) $(ASFLAGS) -o $@ -c $<

# ---------------------------------------------------------------------------
#  # compiler generated dependencies
# ---------------------------------------------------------------------------
-include $(LWOS_DEPS) $(PORT_DEPS) $(APPL_DEPS)

