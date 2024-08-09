include $(TOP)/.config

ifndef CFLAGS
CFLAGS = -02 -Wall -g
endif

CFLAGS  = -I. -I$(TOP)/shared -I$(SRCBASE)/include.bcm -Wall -I$(SRCBASE)/

LDFLAGS += -L$(TOP)/nvram -I$(LINUXDIR) -L$(INSTALLDIR)/nvram/usr/lib -lnvram -L$(TOP)/libutils -lutils -ldl -lcrypt -lm

ifeq ($(CONFIG_QCA9531),y)
CFLAGS += -DHAVE_QCA9531
endif
ifeq ($(CONFIG_ModbusTcpMaster_PLC),y)
CFLAGS += -DHAVE_ModbusTcpMaster_PLC
endif
EXEC = modbus_tcp_master
OBJS = main.o timeout.o timer_def.o dev_mgr_pack_v2.o common.o cmd_proc.o provider.o
all: $(EXEC)
FLTFLAGS += -s 8192

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJS)


install:
	chmod a+x $(EXEC)
	install -d $(INSTALLDIR)/usr/sbin
	install modbus_tcp_master $(INSTALLDIR)/usr/sbin/
	install -d $(INSTALLDIR)/etc
	install -d $(INSTALLDIR)/etc/config
	install config/modbus_tcp_master.nvramconfig $(INSTALLDIR)/etc/config/modbus_tcp_master.nvramconfig
clean:
	rm -f $(EXEC) *.elf *.gdb *.o

