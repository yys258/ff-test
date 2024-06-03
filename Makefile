#
# Toplevel Makefile for the Sveasoft Firmware
#
# Copyright 2004, Sveasoft
# All Rights Reserved.
#
# THIS SOFTWARE IS OFFERED "AS IS", AND BROADCOM GRANTS NO WARRANTIES OF ANY
# KIND, EXPRESS OR IMPLIED, BY STATUTE, COMMUNICATION OR OTHERWISE. BROADCOM
# SPECIFICALLY DISCLAIMS ANY IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS
# FOR A SPECIFIC PURPOSE OR NONINFRINGEMENT CONCERNING THIS SOFTWARE.
#
# $Id: Makefile,v 1.2 2004/05/02 14:33:32 rwhitby Exp $
#
#export ROOTFS_IN_RAM=y
export COMIPILE_KERNEL=n
CONFIG_IPSEC=n

include src/router/.config
RELEASEDIR := $(shell pwd)
SRCBASE := src
IMAGEDIR := $(RELEASEDIR)/image
export DDROOT := $(shell pwd)
export HOSTTOOLS:=$(DDROOT)/tools
TCHAIN := /opt/toolchains
ifeq ($(CONFIG_LORA_GW),y)
TOOLCHAINVERSION4:=/opt/4.9.2_0.9.33
else ifeq ($(CONFIG_GCC49),y)
#TOOLCHAINVERSION4:=/opt/gcc-4.9.2
TOOLCHAINVERSION4:=/opt/4.9.2_0.9.33
else ifeq ($(CONFIG_GCC52),y)
export STAGING_DIR
else ifeq ($(PLATFORM),mips)
TOOLCHAINVERSION4:=/opt/gcc-4.9
#TOOLCHAINVERSION4:=/opt/gcc-4.6.3
else ifeq ($(PLATFORM),aarch64)
TOOLCHAINVERSION4:=/opt/gcc-5.4.0
else
TOOLCHAINVERSION4:=/opt/toolchains/4.1.0-uclibc-0.9.28
endif
ifeq ($(CONFIG_OEM_VERSION),y)
pfversion:=-oem
else
pfversion:=-std
endif


ifeq ($(CONFIG_NVRAM_256K),y)
IMAGE_FILE=Image_256k.gz
else
IMAGE_FILE=Image.gz
endif

ifeq ($(CONFIG_XCYLOADSET),y)
xcyloadset:=-loadbalance
else
xcyloadset:=
endif

ifeq ($(CONFIG_IPSEC),y)
xcyipsec:=-ipsec
else
xcyipsec:=
endif

ifeq ($(CONFIG_DUALSIM),y)
pfdualsim:=-F393x
else
pfdualsim:=-F3434
endif

ifeq ($(CONFIG_QUAGGA),y)
xcyquagga:=-zebra
else
xcyquagga:=
endif

all:  sh pre_ready tools   configure src  buildimage
sh:
	rm -rf /bin/sh
	ln -s /bin/dash /bin/sh

tsb: src buildimage

kernel:
	$(MAKE) -C src kernel
clean:
#	rm -rf kernel.src/lib
#	$(MAKE) -C tools $@
	$(MAKE) -C src $@
#	rm -f makeimagehead/makeimagehead
	cd $(IMAGEDIR);rm -rf *
	

MYPATH:=$(PATH)
rflow:
	cd src/router/rflow;make
tools:
	$(MAKE) -C $@
pre_ready:
#ifeq ($(CONFIG_MTK7621),y)
#	cd kernel.src; rm -rf openswan;tar -zxvf openswan-mtk7621.tar.gz
#else
ifeq ($(CONFIG_IPSEC_NEW_STRONGSWAN), y)
else
ifeq ($(CONFIG_IPSEC),y)
ifeq ($(CONFIG_IPSEC_BEFORE),y)
ifeq ($(CONFIG_IPQ4019_OLD),y)
#	cd kernel.src; rm -rf openswan;tar -zxvf openswan-ipq4019.tar.gz
else
	cd kernel.src; rm -rf openswan;tar -zxvf openswan.tar.gz.before
endif
else
	cd kernel.src; rm -rf openswan;tar -zxvf openswan.tar.gz
#endif
endif
endif
endif
# 连接自己选定要编译的kernel
	rm -f $(DDROOT)/src/linux/linux

ifeq ($(CONFIG_MTK7620),y)
	ln -s $(DDROOT)/src/linux/rt2880/linux-2.6.36.x $(DDROOT)/src/linux/linux
else
	ln -s $(DDROOT)/src/linux/rt2880/linux-2.6.23 $(DDROOT)/src/linux/linux
endif
configure:
	cd src/router;make configure
src:
	cd src;make

buildimage:
ifeq ($(ROOTFS_IN_RAM), y)
	$(MAKE) -C src install_ram 
	cp $(DDROOT)/src/router/mipsel-uclibc/uimage.ram $(IMAGEDIR)/
	make -C makeimagehead/
	makeimagehead/makeimagehead image/uimage.ram image/uimage_prefix.ram
	cp -f image/uimage.ram /tftpboot/uimage.ram.bond
	cp -f image/uimage_prefix /tftpboot
	rm -f image/target.squashfs
else
	$(MAKE) -C src install

	cd kernel.src;rm -rf modules;tar -zxvf lib-3.10.14-7621.tar.gz
ifeq ($(CONFIG_MTK7622), y)
	cp -r kernel.src/modules  src/router/$(PLATFORM)/target/lib
else
	cp -r kernel.src/modules  src/router/$(PLATFORM)-uclibc/target/lib
endif
ifeq ($(CONFIG_LIGHTTPD), y)
ifeq ($(CONFIG_GCC49),y)
	cp -rf $(TOOLCHAINVERSION4)/mipsel-buildroot-linux-uclibc/sysroot/lib/libuClibc-0.9.33.2.so src/router/$(PLATFORM)-uclibc/target/lib/libc.so.0
else
	cp -rf $(TOOLCHAINVERSION4)/lib/libuClibc-0.9.28.so  src/router/$(PLATFORM)-uclibc/target/lib/libc.so.0
endif
endif
ifeq ($(CONFIG_GCC540),y)
ifeq ($(CONFIG_MTK7622),y)
	cp -rf $(TOOLCHAINVERSION4)/lib/libc.so*  src/router/$(PLATFORM)/target/lib/
else
	cp -rf $(TOOLCHAINVERSION4)/lib/libc.so*  src/router/$(PLATFORM)-uclibc/target/lib/
endif
endif

ifeq ($(CONFIG_IPSEC_NEW_STRONGSWAN), y)
else
ifeq ($(CONFIG_MTK7621),y)
ifeq ($(CONFIG_IPSEC), n)
	rm -rf src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/ipsec.ko
else
	mkdir -p src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/
	cp kernel.src/ipsec-7621.ko src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/ipsec.ko
endif
else ifeq ($(CONFIG_MTK7628),y)	
	@echo "################ MTK7628, do with ipsec ################"
ifeq ($(CONFIG_IPSEC), n)
	rm -rf src/router/$(PLATFORM)-uclibc/target/lib/modules/3.10.14/kernel/net/ipsec/ipsec.ko
else
	mkdir -p src/router/$(PLATFORM)-uclibc/target/lib/modules/3.10.14/kernel/net/ipsec/
	cp kernel.src/ipsec-7628.ko src/router/$(PLATFORM)-uclibc/target/lib/modules/3.10.14/kernel/net/ipsec/ipsec.ko
endif
else ifeq ($(CONFIG_QCA9531),y)	
	@echo "################ qca9531, do with ipsec ################"
ifeq ($(CONFIG_IPSEC), n)
	rm -rf src/router/$(PLATFORM)-uclibc/target/lib/modules/3.3.8/kernel/net/ipsec/ipsec.ko
else
	mkdir -p src/router/$(PLATFORM)-uclibc/target/lib/modules/3.3.8/kernel/net/ipsec/
	cp kernel.src/ipsec-qca9531.ko src/router/$(PLATFORM)-uclibc/target/lib/modules/3.3.8/kernel/net/ipsec/ipsec.ko
endif
else ifeq ($(CONFIG_IPQ4019_OLD),y)	
	@echo "################ ipq4019, do with ipsec ################"
ifeq ($(CONFIG_IPSEC), n)
	rm -rf src/router/$(PLATFORM)-uclibc/target/lib/modules/ipsec.ko
else
	mkdir -p src/router/$(PLATFORM)-uclibc/target/lib/modules
#	cp kernel.src/ipsec-ipq4019.ko src/router/$(PLATFORM)-uclibc/target/lib/modules/ipsec.ko
endif
else
ifeq ($(CONFIG_MTK7620),y)
ifeq ($(CONFIG_IPSEC), n)
	rm -rf src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/ipsec.ko
else
	mkdir -p src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/
ifeq ($(CONFIG_IPSEC_BEFORE), y)
	cp kernel.src/ipsec.ko.before src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/ipsec.ko
else
	cp kernel.src/ipsec.ko src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/ipsec.ko
endif
endif
else
ifeq ($(CONFIG_IPSEC), n)
	rm -rf  src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/ipsec.ko
else
	mkdir -p  src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/
ifeq ($(CONFIG_IPSEC_BEFORE), y)
	cp kernel.src/ipsec.ko.before  src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/ipsec.ko
else
	cp kernel.src/ipsec.ko  src/router/$(PLATFORM)-uclibc/target/lib/modules/2.6.36/kernel/net/ipsec/ipsec.ko
endif
endif
endif
endif
endif

ifeq ($(CONFIG_CONN_MANAGER),y)
	cp $(DDROOT)/src/router/conn_manager/slqssdk $(DDROOT)/src/router/mipsel-uclibc/target/usr/sbin/slqssdk
endif
ifeq ($(CONFIG_MTK7621),y)
	$(DDROOT)/tools/squashfs4.2/squashfs-tools/mksquashfs  src/router/$(PLATFORM)-uclibc/target $(IMAGEDIR)/target.squashfs -noappend -root-owned
else ifeq ($(CONFIG_MTK7628),y)
	$(DDROOT)/tools/squashfs4.2/squashfs-tools/mksquashfs  src/router/$(PLATFORM)-uclibc/target $(IMAGEDIR)/target.squashfs -noappend -root-owned

else ifeq ($(CONFIG_MTK7622), y)
#	$(DDROOT)/src/router/mt7622_4_14/tools/mksquashfs4	src/router/$(PLATFORM)-uclibc/target $(DDROOT)/src/router/mt7622_4_14/linux-mediatek_mt7622/root.squashfs -nopad -noappend -root-owned -comp xz -Xpreset 9 -Xe -Xlc 0 -Xlp 2 -Xpb 2  -b 512k -p '/dev d 755 0 0' -p '/dev/console c 600 0 0 5 1' -processors 1
	
else ifeq ($(CONFIG_QCA9531),y)	
	@echo "################ qca9531, do with target.squashfs ################"
#	$(DDROOT)/tools/squashfs4.2/squashfs-tools/mksquashfs $(DDROOT)/src/router/mips-uclibc/target $(IMAGEDIR)/target.squashfs -noappend -root-owned
#	/home/wusc/prj/toolchain/staging_dir/host/bin/mksquashfs4 $(DDROOT)/src/router/mips-uclibc/target $(IMAGEDIR)/target.squashfs -noappend -root-owned
#	ln -s $(DDROOT)/src/router/mips-uclibc/target/lib/libm-0.9.33.2.so $(DDROOT)/src/router/mips-uclibc/target/lib/libm.so.6
#	ln -s $(DDROOT)/src/router/mips-uclibc/target/lib/libuClibc-0.9.33.2.so $(DDROOT)/src/router/mips-uclibc/target/lib/libc.so.6
	cd $(DDROOT)/src/router/mips-uclibc/target/lib/;ln -s libm-0.9.33.2.so ./libm.so.6
	cd $(DDROOT)/src/router/mips-uclibc/target/lib/;ln -s libuClibc-0.9.33.2.so ./libc.so.6
	$(DDROOT)/tools/mksquashfs4 $(DDROOT)/src/router/mips-uclibc/target $(IMAGEDIR)/root.squashfs_tmp -nopad -noappend -root-owned -comp xz -Xpreset 9 -Xe -Xlc 0 -Xlp 2 -Xpb 2 -b 256k -processors 1
	cp $(IMAGEDIR)/root.squashfs_tmp $(IMAGEDIR)/root.squashfs_64k
	$(DDROOT)/tools/padjffs2 $(IMAGEDIR)/root.squashfs_64k 64
	dd if=$(IMAGEDIR)/root.squashfs_64k of=$(IMAGEDIR)/target.squashfs bs=128k conv=sync
	
else
ifeq ($(CONFIG_MTK7620),y)
	$(DDROOT)/tools/squashfs4.2/squashfs-tools/mksquashfs  src/router/$(PLATFORM)-uclibc/target $(IMAGEDIR)/target.squashfs -noappend -root-owned

ifeq ($(CONFIG_DUALIMG),y)
	$(DDROOT)/tools/mkimage/mkimage -A mips -O linux -T kernel -C lzma -a 0x80001000 -e 0x80001000 -n 'MIPS Openwrt Rootfs' -d $(IMAGEDIR)/target.squashfs $(IMAGEDIR)/root.squashfs.uimage 
endif
else
	$(DDROOT)/tools/squashfs/mksquashfs-lzma $(DDROOT)/src/router/mipsel-uclibc/target $(IMAGEDIR)/target.squashfs -noappend -root-owned -le
endif
endif

ifeq ($(CONFIG_MTK7621),y)
	$(DDROOT)/tools/build_image-7621 $(DDROOT)/kernel.src/root-mtk7621.uimage $(IMAGEDIR)/target.squashfs
else ifeq ($(CONFIG_QCA9531),y)
ifeq ($(CONFIG_QCA9531_JFFS1M),y)
	(dd if=$(DDROOT)/kernel.src/root-qca9531-1M-jffs2.uimage bs=2097152 conv=sync; dd if=$(IMAGEDIR)/target.squashfs) > uimage.flash
else ifeq ($(CONFIG_L2TP_V3),y)
	(dd if=$(DDROOT)/kernel.src/root-qca9531-l2tpV3.uimage bs=2097152 conv=sync; dd if=$(IMAGEDIR)/target.squashfs) > uimage.flash
else ifeq ($(CONFIG_FF712020031679DU),y)
	(dd if=$(DDROOT)/kernel.src/root-qca9531-1M-jffs2.uimage bs=2097152 conv=sync; dd if=$(IMAGEDIR)/target.squashfs) > uimage.flash
else ifeq ($(CONFIG_EOP_TUNNEL_MTIK),y)
	(dd if=$(DDROOT)/kernel.src/root-qca9531-eoip.uimage bs=2097152 conv=sync; dd if=$(IMAGEDIR)/target.squashfs) > uimage.flash
else
ifeq ($(CONFIG_STRONGSWAN),y)
	(dd if=$(DDROOT)/kernel.src/root-qca9531-strongswan.uimage bs=2097152 conv=sync; dd if=$(IMAGEDIR)/target.squashfs) > uimage.flash
else
	@echo "################ qca9531, do with build_image ################"
	(dd if=$(DDROOT)/kernel.src/root-qca9531.uimage bs=2097152 conv=sync; dd if=$(IMAGEDIR)/target.squashfs) > uimage.flash		##2M kernel
endif
endif
else ifeq ($(CONFIG_MTK7628),y)
ifeq ($(CONFIG_IPSEC_NEW_STRONGSWAN),y)
	$(DDROOT)/tools/build_image-7621 $(DDROOT)/kernel.src/root-mtk7628-strongswan.uimage $(IMAGEDIR)/target.squashfs
else
	$(DDROOT)/tools/build_image-7621 $(DDROOT)/kernel.src/root-mtk7628.uimage $(IMAGEDIR)/target.squashfs
endif
else
	$(DDROOT)/tools/build_image $(DDROOT)/kernel.src/root-mtk7620.uimage $(IMAGEDIR)/target.squashfs
endif
	mv uimage.flash $(DDROOT)/image/
	make -C makeimagehead/
	makeimagehead/makeimagehead image/uimage.flash image/uimage_prefix.flash
	cp -f image/uimage.flash image/uimage$(pfdualsim)$(pfversion)$(xcyipsec)$(xcyloadset).flash
	mv image/uimage_prefix.flash image/uimage_prefix$(pfdualsim)$(pfversion)$(xcyipsec)$(xcyloadset).flash
	rm -f image/target.squashfs
	rm -rf kernel.src/openswan/
	#cp -f image/uimage.flash /mnt/hgfs/share_dir/uimage.flash
endif
%:
	$(MAKE) -C src $@
.PHONY: all clean install pre_ready_check tools configure src buildimage

