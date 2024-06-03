# Broadcom Linux Router Makefile
#
# Copyright 2001-2003, Broadcom Corporation
# All Rights Reserved.
#
# THIS SOFTWARE IS OFFERED "AS IS", AND BROADCOM GRANTS NO WARRANTIES OF ANY
# KIND, EXPRESS OR IMPLIED, BY STATUTE, COMMUNICATION OR OTHERWISE. BROADCOM
# SPECIFICALLY DISCLAIMS ANY IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS
# FOR A SPECIFIC PURPOSE OR NONINFRINGEMENT CONCERNING THIS SOFTWARE.
#
# $Id: Makefile,v 1.2 2005/09/26 11:06:58 seg Exp $
#

include .config
include make.common
include Makefile.common
ifneq ($(wildcard ../cy_conf.mak),)
  include ../cy_conf.mak
endif
MYPATH:=$(PATH)
PATH:=$(MYPATH):$(TOOLCHAINVERSION4)/bin/
#
# Paths
#
OPENSER_MODULES := sl tm rr maxfwd usrloc registrar dbtext textops exec auth auth_db nathelper
OPENSER_MODULE_FILES := $(foreach module,$(OPENSER_MODULES),openser/modules/$(module)/$(module).so)

#
# Configuration
#
include rules/configs.mk

obj-clean := $(foreach obj,$(obj-y) $(obj-n),$(obj)-clean)
obj-install := $(foreach obj,$(obj-y),$(obj)-install)
obj-distclean := $(foreach obj,$(obj-y) $(obj-n),$(obj)-distclean)

app_dirs:=$(shell ls  $(INSTALLDIR)/ )

#
# Basic rules
#
ifeq ($(ROOTFS_IN_RAM),y)
all: $(obj-y) $(LINUXDIR)/.config 
ifneq ($(CONFIG_TIANBANG),y)
ifeq ($(CONFIG_DUALSIM),y)
	cp kromo/dd-wrt/QoS.asp_dual kromo/dd-wrt/QoS.asp
else                                                                                                                                                           
	cp kromo/dd-wrt/QoS.asp_one kromo/dd-wrt/QoS.asp
endif
endif
else
ifeq ($(COMIPILE_KERNEL),y)
all:  $(LINUXDIR)/.config kernel $(obj-y) 
else
all:  $(obj-y) install
endif
ifneq ($(CONFIG_TIANBANG),y)
ifeq ($(CONFIG_DUALSIM),y)
	cp kromo/dd-wrt/QoS.asp_dual kromo/dd-wrt/QoS.asp
else                                                                                                                                                           
	cp kromo/dd-wrt/QoS.asp_one kromo/dd-wrt/QoS.asp
endif
endif
endif


kernel: 
	echo YYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYY
ifeq ($(ROOTFS_IN_RAM), y)
	cp $(LINUXDIR)/.config_rootfs_in_ram $(LINUXDIR)/.config
else
ifeq ($(CONFIG_XCYCUT),y)
	cp $(LINUXDIR)/config_rootfs_in_flash_cut $(LINUXDIR)/.config
else
	cp $(LINUXDIR)/.config_rootfs_in_flash $(LINUXDIR)/.config
endif
endif
	# Also build kernel
	@$(MAKE) -C $(LINUXDIR) oldconfig	
#ifneq ($(BUILD_IMAGE),y)
	if grep  "CONFIG_MODULES=y" $(LINUXDIR)/.config ; then \
            $(MAKE) -C $(LINUXDIR) modules ; \
	    $(MAKE) -C $(LINUXDIR) modules_install DEPMOD=/bin/true INSTALL_MOD_PATH=$(TOP)/../../kernel.src ; \
        fi
#endif

	if ! grep  "CONFIG_EMBEDDED_RAMDISK=y" $(LINUXDIR)/.config ; then \
	    $(MAKE) -C $(LINUXDIR) zImage ; \
	fi
ifeq ($(ROOTFS_IN_RAM), y)
	$(Q)$(TOOLCHAINVERSION3)/bin/$(ARCH)-linux-uclibc-objcopy -O binary -R .note -R .comment -S $(LINUXDIR)/vmlinux $(TOP)/../../kernel.src/vmlinus
	$(Q)lzma -9 -f -S .lzma $(TOP)/../../kernel.src/vmlinus
	$(Q)cd $(TOP)/../../kernel.src/ ; $(HOSTTOOLS)/mkimage/mkimage -A mips -O linux -T kernel -C lzma -a 80000000 -e `readelf -h $(LINUXDIR)/vmlinux | grep "Entry" | gawk '{print $$4}'` -n "Router Linux Kernel Image"  -d vmlinus.lzma uimage.ram
else
	$(Q)$(TOOLCHAINVERSION3)/bin/$(ARCH)-linux-uclibc-objcopy -O binary -R .note -R .comment -S $(LINUXDIR)/vmlinux $(TOP)/../../kernel.src/vmlinus
	$(Q)$(HOSTTOOLS)/loader-0.02/lzma e -lc1 -lp2 -pb2 $(TOP)/../../kernel.src/vmlinus $(TOP)/../../kernel.src/vmlinus.lzma
	$(Q)cd $(TOP)/../../kernel.src/  ; $(HOSTTOOLS)/mkimage/mkimage -A mips -O linux -T kernel -C lzma -a 80000000 -e `readelf -h $(LINUXDIR)/vmlinux | grep "Entry" | gawk '{print $$4}'` -n "Router Linux Kernel Image"  -d vmlinus.lzma root.uimage
endif
	
bootloader:
	$(MAKE) -C $(LINUXDIR) oldconfig	
	if ! grep -q "CONFIG_EMBEDDED_RAMDISK=y" $(LINUXDIR)/.config ; then \
	    $(MAKE) -j 4 -C $(LINUXDIR) zImage ; \
	fi
	if grep -q "CONFIG_MODULES=y" $(LINUXDIR)/.config ; then \
	    $(MAKE) -j 4 -C $(LINUXDIR) modules ; \
	fi
	/opt/3.3.4/bin/$(ARCH)-linux-objcopy -O binary $(LINUXDIR)/vmlinux $(ARCH)-uclibc/vmlinus 
	make -C lzma-loader/broadcom clean
	make -C lzma-loader/broadcom 
	cp lzma-loader/broadcom/lzma.elf $(ARCH)-uclibc/lzma_vmlinux
	/opt/3.3.4/bin/$(ARCH)-linux-objcopy -O binary $(ARCH)-uclibc/lzma_vmlinux $(ARCH)-uclibc/lzma_vmlinus 

CLEAN-TARGET:=$(foreach obj,$(obj-y) $(obj-n), $(obj)-clean)
clean: $(CLEAN-TARGET)	clean_target
	rm -f .config.old .config.cmd

clean_target:
	@echo "clean_target================="
	rm -rf $(PLATFORMDIR)/install
	rm -rf $(PLATFORMDIR)/target
	tar -zxvf ../../fs.src/mipsel-uclibc-install.tar.gz -C $(PLATFORMDIR)/
	#pppd


distclean mrproper: $(obj-distclean) clean_target
	rm -rf $(INSTALLDIR)
	$(MAKE) -C $(LINUXDIR) distclean
	$(MAKE) -C $(LINUXDIR)/arch/mips/bcm947xx/compressed clean
	$(MAKE) -C config clean
	rm -f .config $(LINUXDIR)/.config
	rm -f .config.old .config.cmd

optimize-lib:
	$(HOSTTOOLS)/optimize_lib.sh lib/ libpthread.so libpthread.a libphread_min.so $(TARGETDIR) $(TARGETDIR)/lib/libpthread.so.0
openswan-install:
ifeq ($(CONFIG_IPSEC_NEW_STRONGSWAN), y)
	echo  "dddddd"
else
	cp -r $(TOP)/../../kernel.src/openswan $(PLATFORMDIR)/install 
endif
ifeq ($(CONFIG_QCA9531), y)
install: clean_target  $(filter-out lib.mips-install,$(obj-install)) 
else ifeq ($(CONFIG_GCC52), y)
install: clean_target  $(filter-out lib.arm-install,$(obj-install))
else
install: clean_target  $(filter-out lib.mipsel.brcm24-install,$(obj-install)) 
endif
	echo XXXXXXXXXXXXXXXXXXXXXXXXX
#	rm -rf /home/xucaiyi/vpn/ramips_dd/src/router/mipsel-uclibc/install/openswan/etc
	rm -rf $(INSTALLDIR)/openswan/var
#	rm -rf /home/xucaiyi/vpn/ramips_dd/src/router/mipsel-uclibc/install/openswan/usr
#	rm -rf $(PLATFORMDIR)/install/openswan/usr/share/doc/openswan/ipsec.conf-sample
#	rm -rf $(PLATFORMDIR)/install/openswan/usr/man

	install -d $(TARGETDIR)
	for dir in $(wildcard $(patsubst %,$(INSTALLDIR)/%,$(app_dirs))) ; do \
	   (cd $${dir} && tar cpf - .) | (cd $(TARGETDIR) && tar xpf -) \
	done
ifeq ($(CONFIG_QCA9531), y)
	$(MAKE) lib.mips-install
else ifeq ($(CONFIG_GCC52), y)
	$(MAKE) lib.arm-install
else
	$(MAKE) lib.mipsel.brcm24-install
endif
	$(MAKE) optimize-lib
	rm -f $(TARGETDIR)/usr/lib/libpcap.so
ifeq ($(CONFIG_IPSEC),y)
ifeq ($(COMIPILE_KERNEL),y)
	$(MAKE) -C openswan minstall
endif
endif

# Prepare filesystem
ifeq ($(CONFIG_DIST),"micro")
	cd $(TARGETDIR) && $(TOP)/misc/rootprep_micro.sh
else
ifeq ($(CONFIG_DIST),"micro-special")
	cd $(TARGETDIR) && $(TOP)/misc/rootprep_micro.sh
else
	cd $(TARGETDIR) && $(TOP)/misc/rootprep.sh
endif
endif
        # Make sure mksquashfs-2.0 is used
	cd $(TARGETDIR)  &&  find . -iname "CVS" | xargs rm -rf
	cd $(TARGETDIR)  &&  find . -iname ".svn" | xargs rm -rf
	mv $(TARGETDIR)/usr/lib/services.so $(TARGETDIR)/lib
ifeq ($(CONFIG_LORA_GW), y)
	cp -rf $(TOOLCHAINVERSION4)/mipsel-buildroot-linux-uclibc/sysroot/lib/* $(TARGETDIR)/lib
else ifeq ($(CONFIG_GCC49),y)
	cp -rf $(TOOLCHAINVERSION4)/mipsel-buildroot-linux-uclibc/sysroot/lib/* $(TARGETDIR)/lib
else ifeq ($(CONFIG_GCC52),y)
	cp -rf $(TOOLCHAINVERSION4)/lib/lib*.so* $(TARGETDIR)/lib/
endif

ifeq ($(CONFIG_PYTHON),y)
	ln -sf /tmp/sda1/Python2.7.12/bin/python2.7 $(TARGETDIR)/bin/python
endif

ifeq ($(CONFIG_AZURE), y)
	#rm -f  $(TARGETDIR)/lib/libcrypt-0.9.33.2.so
	#rm -f  $(TARGETDIR)/lib/libcrypt.so.0
#	cp -rf $(TOOLCHAINVERSION4)/azurelib/extlib/* $(TARGETDIR)/lib
#	mkdir -p $(TARGETDIR)/etc/ssl/certs
	#cp -f  $(TOOLCHAINVERSION4)/azurelib/ca-certificates.crt $(TARGETDIR)/etc/ssl/certs/
#	ln -sf /tmp/sda1/azurelib/ca-certificates.crt $(TARGETDIR)/etc/ssl/certs/ca-certificates.crt
#	ln -sf /tmp/sda1/Python2.7.12/bin/python2.7 $(TARGETDIR)/usr/sbin/python
#	ln -sf /tmp/sda1/azurelib/localtime $(TARGETDIR)/etc/localtime
#	ln -sf /tmp/sda1/azurelib/timezone $(TARGETDIR)/etc/timezone
	
	#cd $(TARGETDIR)/lib
	#ln -s libcrypto.so.1.0.0 libcrypt.so.0
	#cd -
	#cp -rf $(TOOLCHAINVERSION4)/mipsel-buildroot-linux-uclibc
endif


ifeq ($(CONFIG_IPQ4019_ENABLE_EXT_MTD),y)
	ln -sf /tmp/third_party $(TARGETDIR)/third_party
endif

ifeq ($(CONFIG_IPQ4019_OLD),y)
	cp -rf $(TOOLCHAINVERSION4)/lib/* $(TARGETDIR)/lib
	cp -rf ipq_4019/ext_files/usr/sbin/* $(TARGETDIR)/usr/sbin/
	cp -rf ipq_4019/ext_files/usr/bin/* $(TARGETDIR)/usr/bin/

ifeq ($(CONFIG_EASYCWMP),y)
	cp -rf ipq_4019/ext_files/usr/lib/art_def_* $(TARGETDIR)/usr/lib/
	cp -rf ipq_4019/ext_files/usr/lib/norplusnand-system-partition-ipq40xx_128_ext_mtd.bin $(TARGETDIR)/usr/lib/
	cp -rf ipq_4019/ext_files/usr/lib/libintl.so* $(TARGETDIR)/usr/lib/
	cp -rf ipq_4019/ext_files/usr/lib/libnl-tiny.so $(TARGETDIR)/usr/lib/
else
	cp -rf ipq_4019/ext_files/usr/lib/* $(TARGETDIR)/usr/lib/
endif
	cp -rf ipq_4019/ext_files/upgrade.sh $(TARGETDIR)/lib/
	cp -rf ipq_4019/ext_files/sysupgrade.sh $(TARGETDIR)/usr/sbin/
	cp -rf ipq_4019/ext_files/mount_ext_data.sh $(TARGETDIR)/usr/sbin/
	cp -rf ipq_4019/ext_files/lib/firmware  $(TARGETDIR)/lib/
	cp -rf ipq_4019/ext_files/lib/lib* $(TARGETDIR)/lib/
	mkdir -p $(TARGETDIR)/etc/ssl/certs
#	cp -rf ipq_4019/ext_files/etc/*.* $(TARGETDIR)/etc/
	cp -rf ipq_4019/ext_files/etc/ssl/certs/* $(TARGETDIR)/etc/ssl/certs
ifeq ($(CONFIG_PYTHON3.8),y)
	#cp -rf python_tmp/python3.8.4/* $(TARGETDIR)/ #可以集成到版本中
	#python3.8以及一些情景使用newopenssl-1.1.2，但是wifi中wpa_supplicant固定加载libssl.so.1.0.0和libcrypt.so.1.0.0
	cp -rf python/ipq4019_libs/* $(TARGETDIR)/lib/
endif

else ifeq ($(CONFIG_IPQ4019),y)
	cp -rf $(TOOLCHAINVERSION4)/lib/* $(TARGETDIR)/lib
	cp -rf ipq4019/ext_files/usr/sbin/* $(TARGETDIR)/usr/sbin/
	cp -rf ipq4019/ext_files/usr/bin/* $(TARGETDIR)/usr/bin/
ifeq ($(CONFIG_EASYCWMP),y)
	cp -rf ipq4019/ext_files/usr/lib/art_def_* $(TARGETDIR)/usr/lib/
	cp -rf ipq4019/ext_files/usr/lib/norplusnand-system-partition-ipq40xx_128_ext_mtd.bin $(TARGETDIR)/usr/lib/
	cp -rf ipq4019/ext_files/usr/lib/libintl.so* $(TARGETDIR)/usr/lib/
	cp -rf ipq4019/ext_files/usr/lib/libnl-tiny.so $(TARGETDIR)/usr/lib/
else
	cp -rf ipq4019/ext_files/usr/lib/* $(TARGETDIR)/usr/lib/
endif
	cp -rf ipq4019/ext_files/upgrade.sh $(TARGETDIR)/lib/
	cp -rf ipq4019/ext_files/sysupgrade.sh $(TARGETDIR)/usr/sbin/
	cp -rf ipq4019/ext_files/lib/firmware  $(TARGETDIR)/lib/
	cp -rf ipq4019/ext_files/lib/lib* $(TARGETDIR)/lib/
else ifeq ($(CONFIG_IPQ8072),y)
	cp -rf $(TOOLCHAINVERSION4)/lib/* $(TARGETDIR)/lib
	cp -rf ipq_4019/ext_files/usr/sbin/* $(TARGETDIR)/usr/sbin/
	cp -rf ipq_4019/ext_files/usr/bin/* $(TARGETDIR)/usr/bin/
	cp -rf ipq_8072/ext_files/usr/lib/* $(TARGETDIR)/usr/lib/
	cp -rf ipq_4019/ext_files/upgrade.sh $(TARGETDIR)/lib/
	cp -rf ipq_4019/ext_files/sysupgrade.sh $(TARGETDIR)/usr/sbin/
	cp -rf ipq_8072/ext_files/lib/firmware  $(TARGETDIR)/lib/
	cp -rf ipq_8072/ext_files/ini/  $(TARGETDIR)/
	cp -rf ipq_8072/ext_files/cfg/  $(TARGETDIR)/
	cp -rf ipq_8072/ext_files/lib/wifi  $(TARGETDIR)/lib/
	cp -rf ipq_4019/ext_files/lib/lib* $(TARGETDIR)/lib/
	cp -rf ipq_8072/ext_files/usr/sbin/* $(TARGETDIR)/usr/sbin/
	mkdir -p $(TARGETDIR)/etc/config
	#cp -rf ipq_8072/ext_files/etc/config/network $(TARGETDIR)/etc/config/
endif

ifeq ($(CONFIG_TELIT),y)
	mkdir -p $(TARGETDIR)/etc/ssl/certs
	cp -rf /etc/ssl/certs/ca-certificates.crt $(TARGETDIR)/etc/ssl/certs/ca-certificates.crt
	#ln -sf /tmp/sda1/telit/etc/ssl/certs/ca-certificates.crt $(TARGETDIR)/etc/ssl/certs/ca-certificates.crt
	ln -sf libiot.so.18 $(TARGETDIR)/lib/libiot.so
	#ln -sf /tmp/sda1/ext_libs/libiot.so.18.11.08 $(TARGETDIR)/lib/libiot.so.18
	#ln -sf /tmp/sda1/ext_libs/ $(TARGETDIR)/lib/
	#ln -sf /tmp/sda1/ext_libs/
	ln -sf /tmp/sda1/telit/etc/iot $(TARGETDIR)/etc/iot
	#mkdir -p $(TARGETDIR)/var/lib/iot
	#ln -sf /tmp/

	cp -rf /home/hong/sde/telit/telit_lib/lib* $(TARGETDIR)/lib/

ifeq ($(CONFIG_SMTGW),y)
	ln -sf /tmp/sda1/ext_libs/libz.so.1.2.11 $(TARGETDIR)/lib/libz.so.1
	ln -sf /tmp/sda1/ext_libs/libidn.so.11.6.11 $(TARGETDIR)/lib/libidn.so.11
	ln -sf /tmp/sda1/ext_libs/libcurl.so.4.4.0 $(TARGETDIR)/lib/libcurl.so.4
	ln -sf /tmp/sda1/ext_libs/libarchive.so.15 $(TARGETDIR)/lib/libarchive.so.15
	ln -sf /tmp/sda1/ext_libs/libcrypto.so.1.0.0 $(TARGETDIR)/lib/libcrypto.so.1.0.0
	ln -sf /tmp/sda1/ext_libs/liblzo2.so.2.0.0  $(TARGETDIR)/lib/liblzo2.so.2
	ln -sf /tmp/sda1/ext_libs/libssl.so.1.0.0  $(TARGETDIR)/lib/libssl.so.1.0.0
else
	cp -rf /home/hong/sde/telit/telit_lib/base_lib/* $(TARGETDIR)/lib/
	/opt/4.9.2_0.9.33/bin/mipsel-linux-strip $(TARGETDIR)/lib/libgcc_s.so.1
endif
	#debug 
	#rm -rf $(TARGETDIR)/lib/libiot.so.18.11.08

	mkdir -p $(TARGETDIR)/usr/sbin
	cp -rf /home/hong/sde/telit/telit_app/* $(TARGETDIR)/usr/sbin/
	@echo "ttttttttttttttttttttttttttt"
	rm -f /$(TARGETDIR)/lib/*.a
	rm -f /$(TARGETDIR)/lib/*.la
endif

ifeq ($(CONFIG_QCA9531), y)
	cp -rf $(TOOLCHAINVERSION4)/mips-buildroot-linux-uclibc/sysroot/lib/* $(TARGETDIR)/lib
#	cp -rf /home/_install/* $(TARGETDIR)/lib
endif
ifeq ($(CONFIG_COOVA_CHILLI), y)
ifeq ($(CONFIG_GCC49),y)
	cp -rf $(TOOLCHAINVERSION4)/lib/librt-0.9.33.2.so $(TARGETDIR)/lib
else
ifeq ($(CONFIG_QCA9531),y)
	cp -rf $(TOOLCHAINVERSION4)/mips-buildroot-linux-uclibc/sysroot/lib/librt-0.9.33.2.so $(TARGETDIR)/lib
else
	cp -rf $(TOOLCHAINVERSION4)/lib/librt-0.9.28.so $(TARGETDIR)/lib
endif
endif
ifeq ($(CONFIG_QCA9531),y)
	cp -rf $(TOOLCHAINVERSION4)/mips-buildroot-linux-uclibc/sysroot/lib/librt.so.0 $(TARGETDIR)/lib
else
	cp -rf $(TOOLCHAINVERSION4)/lib/librt.so.0 $(TARGETDIR)/lib
	cp -rf $(TOOLCHAINVERSION4)/lib/librt.so $(TARGETDIR)/lib
endif
endif
ifeq ($(CONFIG_FASTBOOTCODE), y)
	cp -rf $(TOOLCHAINVERSION4)/lib/librt-0.9.28.so $(TARGETDIR)/lib
	cp -rf $(TOOLCHAINVERSION4)/lib/librt.so.0 $(TARGETDIR)/lib
	cp -rf $(TOOLCHAINVERSION4)/lib/librt.so $(TARGETDIR)/lib
endif
ifeq ($(CONFIG_NGINX), y)
	cp -rf $(TOOLCHAINVERSION4)/lib/librt-0.9.28.so $(TARGETDIR)/lib
	cp -rf $(TOOLCHAINVERSION4)/lib/librt.so.0 $(TARGETDIR)/lib
	cp -rf $(TOOLCHAINVERSION4)/lib/librt.so $(TARGETDIR)/lib
endif

ifeq ($(CONFIG_QIAGGRAB), y)
	cp -rf $(TOOLCHAINVERSION4)/lib/libstdc++.so $(TARGETDIR)/lib
	cp -rf $(TOOLCHAINVERSION4)/lib/libstdc++.so.6 $(TARGETDIR)/lib
	cp -rf $(TOOLCHAINVERSION4)/lib/libstdc++.so.6.0.7 $(TARGETDIR)/lib
endif
ifeq ($(CONFIG_WICO),y)
	cp -rf $(TOOLCHAINVERSION4)/mipsel-buildroot-linux-uclibc/lib/libstdc++.so* $(TARGETDIR)/lib
endif
ifeq ($(CONFIG_FF821000000825BB),y)
	cp -rf $(TOOLCHAINVERSION4)/mipsel-buildroot-linux-uclibc/lib/libstdc++.so* $(TARGETDIR)/lib
endif
ifeq ($(CONFIG_QLOG), y)
	cp -rf $(TOOLCHAINVERSION4)/lib/libstdc++.so $(TARGETDIR)/lib
	cp -rf $(TOOLCHAINVERSION4)/lib/libstdc++.so.6 $(TARGETDIR)/lib
	cp -rf $(TOOLCHAINVERSION4)/lib/libstdc++.so.6.0.7 $(TARGETDIR)/lib
endif
	mkdir -p $(TARGETDIR)/etc/config
	-$(HOSTTOOLS)/sstrip $(TARGETDIR)/bin/*
	-$(HOSTTOOLS)/sstrip $(TARGETDIR)/sbin/rc
	-$(HOSTTOOLS)/sstrip $(TARGETDIR)/usr/sbin/*
	cp $(FSSRC)/bin/ipkg $(TARGETDIR)/bin
ifneq ($(CONFIG_GCC49),y)
ifneq ($(CONFIG_LORA_GW), y)
ifneq ($(CONFIG_QCA9531), y)
ifneq ($(CONFIG_GCC52),y))
	cd $(TARGETDIR)/lib;ln -s libgcc_s.so.1 libgcc_s.so
endif
endif
endif
endif
	chmod +x $(FSSRC)/etc/preinit
	chmod +x $(FSSRC)/etc/postinit
	chmod +x $(FSSRC)/etc/mdev.conf
	cp $(FSSRC)/etc/preinit $(TARGETDIR)/etc
	cp $(FSSRC)/etc/postinit $(TARGETDIR)/etc
	cp $(FSSRC)/etc/mdev.conf $(TARGETDIR)/etc
	cp $(FSSRC)/etc/ipkg.conf $(TARGETDIR)/etc
ifeq ($(CONFIG_TIANBANG), y)
ifeq ($(CONFIG_DUALSIM), y)
	cp $(FSSRC)/etc/config_tianbangdual/* $(TARGETDIR)/etc/config
else
	cp $(FSSRC)/etc/config_tianbang/* $(TARGETDIR)/etc/config
endif
else ifeq ($(CONFIG_FF62542000147A90),y)
	cp $(FSSRC)/etc/config_FF62542000147A90/* $(TARGETDIR)/etc/config
else
	cp $(FSSRC)/etc/config/* $(TARGETDIR)/etc/config
endif
ifeq ($(CONFIG_SAMBA3),y)
	cp $(FSSRC)/usr/lib/smb.conf $(TARGETDIR)/usr/lib
endif
	chmod +x $(TARGETDIR)/etc/config/*
	#knod $(TARGETDIR)/dev/console c 5 1
ifeq ($(ROOTFS_IN_RAM), y)
	ln -s sbin/init $(TARGETDIR)/init
	./mknod_dev.sh
else
	./mknod_dev.sh
endif
ifeq ($(CONFIG_XCYCUT),y)
ifneq ($(CONFIG_FREERADIUS),y)
ifeq ($(CONFIG_EASYCWMP),y)
	#rm -rf  $(PLATFORMDIR)/target/usr/share
	rm -rf  $(PLATFORMDIR)/target/usr/share/doc
	rm -rf  $(PLATFORMDIR)/target/usr/share/man
else ifeq ($(CONFIG_JAVA),y)
	rm -rf  $(PLATFORMDIR)/target/usr/share/doc
	rm -rf  $(PLATFORMDIR)/target/usr/share/man
else
	rm -rf  $(PLATFORMDIR)/target/usr/share
endif
else
	rm -rf  $(PLATFORMDIR)/target/usr/share/doc
	rm -rf  $(PLATFORMDIR)/target/usr/share/man
endif
	rm -rf  $(PLATFORMDIR)/target/usr/man
	rm -rf  $(PLATFORMDIR)/target/share/
#       rm -rf  $(DDROOT)/src/router/mipsel-uclibc/target/tmp/*
	rm -rf  $(PLATFORMDIR)/target/usr/libexec/ipsec/verify
	rm -rf  $(PLATFORMDIR)/target/usr/libexec/ipsec/showhostkey
#	rm -rf  $(DDROOT)/src/router/mipsel-uclibc/target/usr/libexec/ipsec/klipsdebug
	rm -rf  $(PLATFORMDIR)/target/usr/libexec/ipsec/ranbits
#rm -rf  $(DDROOT)/src/router/mipsel-uclibc/target/usr/libexec/ipsec/tncfg can not deleted
	rm -rf $(PLATFORMDIR)/target/usr/libexec/ipsec/rsasigkey
	rm -rf $(PLATFORMDIR)/target/usr/libexec/ipsec/ikeping
	rm -rf $(PLATFORMDIR)/target/usr/libexec/ipsec/showdefaults
	rm -rf $(PLATFORMDIR)/target/usr/libexec/ipsec/newhostkey
	rm -rf $(PLATFORMDIR)/target/usr/libexec/ipsec/spigrp
#       rm -rf $(DDROOT)/src/router/mipsel-uclibc/target/etc/l7-protocols
	rm -rf $(PLATFORMDIR)/target/usr/sbin/vqos_port
#	rm -rf $(DDROOT)/src/router/mipsel-uclibc/target/usr/libexec/ipsec/eroute
	rm -rf $(PLATFORMDIR)/target/usr/lib/ipsec/_secretcensor
	rm -rf $(PLATFORMDIR)/target/usr/lib/ipsec/_copyright
	rm -rf $(PLATFORMDIR)/target/usr/lib/ipsec/_confread
	rm -rf $(PLATFORMDIR)/target/usr/lib/ipsec/_keycensor
	rm -rf $(PLATFORMDIR)/target/usr/lib/ipsec/_include
ifeq ($(CONFIG_FRR),y)
	#frr拷贝
	cp $(INSTALLDIR)/ncurses/usr/lib/* $(PLATFORMDIR)/target/usr/lib
endif
endif


#
# Configuration rules
#
include rules/all.mk
#
# Generic rules
#

%:
	@echo "\033[32m compile the $@ module \033[0m";
	[ ! -d $* ] || $(MAKE) -C $* 

%-distclean:
	[ ! -d $* ] || $(MAKE) -C $* clean

%-clean:
	echo ZZZZZZZZZZZZZZZZZ
	[ ! -d $* ] || $(MAKE) -C $* clean

%-install:
	echo UUUUUUUUUUU$*
	[ ! -d $* ] || $(MAKE) -C $* install INSTALLDIR=$(INSTALLDIR)/$*

$(obj-y) $(obj-n) $(obj-clean) $(obj-install): dummy

.PHONY: all clean distclean mrproper install package
.PHONY: conf mconf oldconf kconf kmconf config menuconfig oldconfig
.PHONY: dummy fixkc libnet libpcap openssl openswan gmp ipsec
