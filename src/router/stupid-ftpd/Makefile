
#
#
# Makefile for the linux version of stupid-ftpd
#
#
#
-include ../.config


OBJS=ftpcommand.o ftpdconfig.o command.o ls.o stupid-ftpd.o
DOBJS=ftpcommand.do ftpdconfig.do command.do ls.do stupid-ftpd.do
POBJS=ftpcommand.po ftpdconfig.po command.po ls.po stupid-ftpd.po
LIBS=
CFLAGS=-O2 -Wall -Wstrict-prototypes
CFLAGS  += -I. -I$(TOP)/shared -I$(SRCBASE)/include.bcm -Wall -I$(SRCBASE)/
LDFLAGS += -L$(TOP)/nvram -I$(LINUXDIR) -L$(INSTALLDIR)/nvram/usr/lib -lnvram -L$(TOP)/libutils -lutils -ldl
DCFLAGS=-g -Wall -Wstrict-prototypes
PCFLAGS=-g -Wall -Wstrict-prototypes -Wcast-align -Wwrite-strings -Wconversion -Waggregate-return -Wmissing-prototypes -Wmissing-declarations -Wredundant-decls -Wnested-externs
EXEC=stupid-ftpd

.SUFFIXES: .c .o .do .po

all: $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(EXEC) $(OBJS) $(LIBS)

debug: $(DOBJS)
	$(CC) $(DCFLAGS) $(LDFLAGS) -o $(EXEC) $(DOBJS) $(LIBS)

pedantic: $(POBJS)
	$(CC) $(PCFLAGS) $(LDFLAGS) -o $(EXEC) $(POBJS) $(LIBS)

clean:
	rm -f $(OBJS) $(DOBJS) $(POBJS) $(EXEC) *~

.c.o:
	$(CC) $(CFLAGS) $(LDFLAGS) -c -o $@ $<

.c.do:
	$(CC) $(DCFLAGS) $(LDFLAGS) -c -o $@ $<

.c.po:
	$(CC) $(PCFLAGS) $(LDFLAGS) -c -o $@ $<


install:
	chmod a+x stupid-ftpd
	chmod a+x stupid-ftpd-common.sh
	chmod a+x stupid-ftpd-user.sh
	install -d $(INSTALLDIR)/usr/sbin
	install stupid-ftpd $(INSTALLDIR)/usr/sbin
	install stupid-ftpd-acl.sh $(INSTALLDIR)/usr/sbin/stupid-ftpd-acl.sh  
	install stupid-ftpd-common.sh $(INSTALLDIR)/usr/sbin/stupid-ftpd-common.sh
	install stupid-ftpd-user.sh $(INSTALLDIR)/usr/sbin/stupid-ftpd-user.sh
	install -d $(INSTALLDIR)/etc/config
	install ftp.webnas $(INSTALLDIR)/etc/config
	install ftp.nvramconfig $(INSTALLDIR)/etc/config
	install ftpd.startup $(INSTALLDIR)/usr/sbin
