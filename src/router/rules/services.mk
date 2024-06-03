services-clean:
	echo "services clean"
	#make -C services clean

services: nvram shared libnet ipsec
	echo "services"
	#make -j 4 -C services

services-install:
	#make -C services install
	mkdir -p $(INSTALLDIR)/services/usr/lib
	mkdir -p $(INSTALLDIR)/services/etc
	mkdir -p $(INSTALLDIR)/services/etc/myconf
	mkdir -p $(INSTALLDIR)/services/etc/myconf_bk
	mkdir -p $(INSTALLDIR)/services/etc/emmc0
	mkdir -p $(INSTALLDIR)/services/etc/emmc1
	mkdir -p $(INSTALLDIR)/services/etc/tf
	mkdir -p $(INSTALLDIR)/services/sbin
	$(TOOLCHAINVERSION4)/bin/$(ARCH)-linux-strip services/services.so
	install services/services.so $(INSTALLDIR)/services/usr/lib
	install services/bin/defaults.bin $(INSTALLDIR)/services/etc
	install services/switch $(INSTALLDIR)/services/sbin
	install services/mii_mgr $(INSTALLDIR)/services/sbin
	install services/reg $(INSTALLDIR)/services/sbin
	install services/config.sh $(INSTALLDIR)/services/sbin
	install services/config-vlan.sh $(INSTALLDIR)/services/sbin
	install services/switch-mtk7620 $(INSTALLDIR)/services/sbin
	install services/do_emmc.sh $(INSTALLDIR)/services/sbin
	install services/add_emmc_par.sh $(INSTALLDIR)/services/sbin
	install services/del_emmc_par.sh $(INSTALLDIR)/services/sbin
	install services/do_fsck.sh $(INSTALLDIR)/services/sbin