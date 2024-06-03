
include $(TOP)/.config
all: loglevel libddwrtlog.so
OBJS = loglevel.o logging.o
LDFLAGS :=  -L$(TOP)/nvram -L$(INSTALLDIR)/nvram/usr/lib -lnvram -fPIC
CDFLAGS :=  -fPIC
install: all
	install -d $(INSTALLDIR)/usr/sbin
	install -d $(INSTALLDIR)/lib/
	install libddwrtlog.so $(INSTALLDIR)/lib/
	install  loglevel $(INSTALLDIR)/usr/sbin/
	
libddwrtlog.so:
	$(LD) -shared -o $@ $^ $(LDFLAGS)
ifeq ($(CONFIG_LORA_GW),y)
	$(AR) rsc -o libddwrtlog.a $^
else ifeq ($(CONFIG_GCC540),y)
	$(AR) rsc -o libddwrtlog.a $^
else ifeq ($(CONFIG_GCC49),y)
	$(AR) rsc -o libddwrtlog.a $^
else ifeq ($(CONFIG_GCC52),y)
	$(AR) rsc -o libddwrtlog.a $^
else ifeq ($(CONFIG_GCC54),y)
	$(AR) rsc -o libddwrtlog.a $^
else ifeq ($(PLATFORM),mips)
	$(AR) rsc -o libddwrtlog.a $^
else
	$(AR) arc -o libddwrtlog.a $^
endif
loglevel:$(OBJS)
	$(CC)  -o $@ $(OBJS) $(LDFLAGS)
clean:
	rm -rf *.o libddwrtlog.a libddwrtlog.so loglevel
