iptables-1.4.21-clean:
	$(MAKE) -j 4 -C iptables-1.4.21 DO_MULTI=1 BINDIR=/usr/sbin LIBDIR=/usr/lib KERNEL_DIR=$(LINUXDIR) DO_IPV6=1 clean
ifeq ($(CONFIG_MTK7620),y)
CUR_DIR=$(shell pwd)
endif


ifeq ($(CONFIG_GCC52),y)
HOST_STR="arm"
CC_STR="$(ARCH)-linux-uclibc-gcc"
CC_LD="$(ARCH)-linux-uclibc-ld"
else
HOST_STR="mipsel-linux"
CC_STR="$(ARCH)-linux-gcc"
endif

iptables-1.4.21:
ifeq ($(CONFIG_MTK7620),y)
#	cd iptables-1.4.21 && ./configure --host=$(HOST_STR) CC=$(CC_STR) LD=$(CC_LD) CFLAGS="$(CFLAGS) -llog" --libdir=/opt/gcc-5.2.0/lib  --enable-static=yes --prefix=$(CUR_DIR)/install

ifeq ($(CONFIG_IPV6),y)
	cd iptables-1.4.21 && ./configure --host=$(HOST_STR) CC=$(CC_STR) LD=$(CC_LD) CFLAGS="$(CFLAGS)" LDFLAGS="$(LDFLAGS) -L/opt/gcc-5.2.0/lib -lm"   --prefix=$(CUR_DIR)/install/ipv6 --enable-ipv6=yes --enable-static=yes
else
	cd iptables-1.4.21 && ./configure --host=$(HOST_STR) CC=$(CC_STR) LD=$(CC_LD) CFLAGS="$(CFLAGS)" LDFLAGS="$(LDFLAGS) -L/opt/gcc-5.2.0/lib -lm"   --prefix=$(CUR_DIR)/install
endif
#	$(MAKE) -j 4 -C iptables-1.4.21 -lm 
	$(MAKE) -C iptables-1.4.21
	$(MAKE) -C iptables-1.4.21 install
	cp $(TOP)/iptables-1.4.21/extensions/*.so $(TOP)/install/ipv6/lib -rf	
else
	$(MAKE) -j 4 -C iptables-1.4.21 DO_MULTI=1 BINDIR=/usr/sbin LIBDIR=/usr/lib KERNEL_DIR=$(LINUXDIR) DO_IPV6=1
endif

iptables-1.4.21-devel:
	$(MAKE) -j 4 -C iptables-1.4.21 install-devel LIBDIR=/opt/openwrt/lib/ KERNEL_DIR=$(LINUXDIR)


iptables-1.4.21-install:
ifeq ($(CONFIG_IPTABLES),y)
#	install -d $(INSTALLDIR)/iptables-1.4.21/usr/lib/iptables-1.4.21
#	install iptables-1.4.21/extensions/*.so $(INSTALLDIR)/iptables-1.4.21/usr/lib/iptables-1.4.21
#	$(STRIP) $(INSTALLDIR)/iptables-1.4.21/usr/lib/iptables-1.4.21/*.so
ifeq ($(CONFIG_MTK7620),y)
	install -d $(INSTALLDIR)/iptables-1.4.21/usr/sbin
	install -d $(INSTALLDIR)/iptables-1.4.21/lib
ifeq ($(CONFIG_IPTABLES),y)#1.4.21 static-mode has bug,install whitch(.so exe) the ip6tables needs
	cp -r $(CUR_DIR)/install/ipv6/lib/*.so* $(INSTALLDIR)/iptables-1.4.21/lib
	cp -r $(CUR_DIR)/install/ipv6/sbin/ip6tables* $(INSTALLDIR)/iptables-1.4.21/usr/sbin
	cp -r $(CUR_DIR)/install/ipv6/sbin/xtables-multi $(INSTALLDIR)/iptables-1.4.21/usr/sbin
else
	cp -r $(CUR_DIR)/install/lib/* $(INSTALLDIR)/iptables-1.4.21/lib
	cp -r $(CUR_DIR)/install/sbin/* $(INSTALLDIR)/iptables-1.4.21/usr/sbin
endif	
else
	install -D iptables-1.4.21/iptables-1.4.21 $(INSTALLDIR)/iptables-1.4.21/usr/sbin/iptables-1.4.21
ifeq ($(CONFIG_IPV6),y)
	install -D iptables-1.4.21/ip6tables $(INSTALLDIR)/iptables-1.4.21/usr/sbin/ip6tables
endif
#	$(STRIP) $(INSTALLDIR)/iptables-1.4.21/usr/sbin/iptables-1.4.21
#	install -D iptables-1.4.21/iptables-1.4.21-restore $(INSTALLDIR)/iptables-1.4.21/usr/sbin/iptables-1.4.21-restore
#	$(STRIP) $(INSTALLDIR)/iptables-1.4.21/usr/sbin/iptables-1.4.21-restore
	ln -sf /usr/sbin/iptables-1.4.21 $(INSTALLDIR)/iptables-1.4.21/usr/sbin/iptables-1.4.21-restore
ifeq ($(CONFIG_IPV6),y)
	ln -sf /usr/sbin/ip6tables $(INSTALLDIR)/iptables-1.4.21/usr/sbin/ip6tables-restore
endif
endif
#	ln -sf /usr/sbin/iptables-1.4.21 $(INSTALLDIR)/iptables-1.4.21/usr/sbin/iptables-1.4.21-save

        ifeq ($(CONFIG_L7),y)
		  install -d $(INSTALLDIR)/iptables-1.4.21/etc/l7-protocols
		  cp -rp l7/* $(INSTALLDIR)/iptables-1.4.21/etc/l7-protocols/
		  rm -f $(INSTALLDIR)/iptables-1.4.21/etc/l7-protocols/CHANGELOG
		  rm -f $(INSTALLDIR)/iptables-1.4.21/etc/l7-protocols/LICENSE
		  rm -f $(INSTALLDIR)/iptables-1.4.21/etc/l7-protocols/README
		  rm -f $(INSTALLDIR)/iptables-1.4.21/etc/l7-protocols/HOWTO
        endif
ifneq ($(CONFIG_IPV6),y)
	rm -rf $(INSTALLDIR)/iptables-1.4.21/lib/libip6tc*
	rm -rf $(INSTALLDIR)/iptables-1.4.21/lib/ip6tables*
	rm -rf $(INSTALLDIR)/iptables-1.4.21/usr/sbin/ip6tables*
endif
else
        # So that generic rule does not take precedence
	@true
endif

iptables-1.4.21-clean:
	$(MAKE) -C iptables-1.4.21 KERNEL_DIR=$(LINUXDIR) clean

iptables-1.4.21-distclean:
	-$(MAKE) -C iptables-1.4.21 KERNEL_DIR=$(LINUXDIR) distclean
