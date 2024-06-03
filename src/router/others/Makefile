
include $(TOP)/.config

ifneq ($(wildcard $(SRCBASE)/cy_conf.mak),)
  include $(SRCBASE)/cy_conf.mak
endif

MOTD_ADD:=
ifdef CONFIG_TMK
 MOTD_ADD:=.kmt
endif
ifdef CONFIG_BKM
 MOTD_ADD:=.bkm
endif
install:
	install -d $(INSTALLDIR)/etc
ifndef CONFIG_IPQ4019
	install -d $(INSTALLDIR)/etc/init.d
endif
	install -d $(INSTALLDIR)/usr/local
	install -d $(INSTALLDIR)/sbin
	install -d $(INSTALLDIR)/usr/sbin
	install -d $(INSTALLDIR)/usr/lib
	install -d $(INSTALLDIR)/usr/lib/firmware	
	install -d $(INSTALLDIR)/lib
	install services $(INSTALLDIR)/etc
	install -d $(INSTALLDIR)/etc/config
ifdef CONFIG_FF02202109286
	install igmp_proxy.webservices $(INSTALLDIR)/etc/config/igmp_proxy.webservices 
endif
ifdef CONFIG_RT3052
	install -d $(INSTALLDIR)/etc/wlan
	install rt2880/RT30*.bin $(INSTALLDIR)/etc/wlan
ifeq ($(CONFIG_MTK7621),y)
	install -d $(INSTALLDIR)/etc/wlan
	install rt2880/wlan/*.bin $(INSTALLDIR)/etc/wlan
	install -d $(INSTALLDIR)/etc/Wireless
	cp -rf rt2880/Wireless/* $(INSTALLDIR)/etc/Wireless
endif
else
ifdef CONFIG_RT2880
	install -d $(INSTALLDIR)/etc/wlan
	install rt2880/RT28*.bin $(INSTALLDIR)/etc/wlan
endif
ifeq ($(CONFIG_MTK7621),y)
	install -d $(INSTALLDIR)/etc/wlan
	install rt2880/wlan/*.bin $(INSTALLDIR)/etc/wlan
	install -d $(INSTALLDIR)/etc/Wireless
	cp -rf rt2880/Wireless/* $(INSTALLDIR)/etc/Wireless
endif
endif
ifdef CONFIG_X86
	install -d $(INSTALLDIR)/boot
endif
ifdef CONFIG_SER
	install profile2 $(INSTALLDIR)/etc/profile
else ifeq ($(CONFIG_MBUS_SFTP),y)
	install profile4 $(INSTALLDIR)/etc/profile
else ifeq ($(CONFIG_TianJinYaKong),y)
	install profile3 $(INSTALLDIR)/etc/profile
else ifeq ($(CONFIG_OPKG),y)
	install profile5 $(INSTALLDIR)/etc/profile
else ifeq ($(CONFIG_FF6254400031142C),y)
	install profile5 $(INSTALLDIR)/etc/profile
else
	install profile $(INSTALLDIR)/etc
endif
ifndef CONFIG_MAKSAT
ifndef CONFIG_WIKINGS
ifndef CONFIG_ERC
ifndef CONFIG_NEXTMEDIA
ifdef CONFIG_MSSID
#install motd$(MOTD_ADD) $(INSTALLDIR)/etc/motd
else
	install motd.v23 $(INSTALLDIR)/etc/motd
endif
endif
endif
endif
endif
ifdef CONFIG_FF02202109286
	install reset_ltemanage.sh $(INSTALLDIR)/usr/sbin
endif
ifdef CONFIG_FF67202004049FRB
	install aiot/libs/libcurl.so $(INSTALLDIR)/usr/lib
	install aiot/libs/libcurl.so.4 $(INSTALLDIR)/usr/lib
	install aiot/libs/libcurl.so.4.6.0 $(INSTALLDIR)/usr/lib
	install aiot/libs/libmosquitto.so $(INSTALLDIR)/usr/lib
	install aiot/libs/libmosquitto.so.1 $(INSTALLDIR)/usr/lib
	install aiot/libs/libsqlite3.so $(INSTALLDIR)/usr/lib
	install aiot/libs/libsqlite3.so.0 $(INSTALLDIR)/usr/lib
	install aiot/libs/libsqlite3.so.0.8.6 $(INSTALLDIR)/usr/lib
	install aiot/skills/skill_pjlink.so $(INSTALLDIR)/usr/lib
	install aiot/aiot.sh $(INSTALLDIR)/usr/lib
	install aiot/ca.crt $(INSTALLDIR)/usr/lib
	install aiot/client.crt $(INSTALLDIR)/usr/lib
	install aiot/client.key $(INSTALLDIR)/usr/lib
	install aiot/Daemon $(INSTALLDIR)/usr/sbin
	install aiot/Main $(INSTALLDIR)/usr/sbin
	install aiot/OTA $(INSTALLDIR)/usr/sbin
endif
ifdef CONFIG_REMOTE_MANAGER_SSL
	install -d $(INSTALLDIR)/usr/secp
	install secp/sscep.conf $(INSTALLDIR)/usr/secp/sscep.conf
	install secp/sscep $(INSTALLDIR)/usr/secp/sscep
	install secp/mkrequest $(INSTALLDIR)/usr/secp/mkrequest
	install secp/local.key $(INSTALLDIR)/usr/secp/local.key
	install secp/local.csr $(INSTALLDIR)/usr/secp/local.csr
	install secp/local.crt $(INSTALLDIR)/usr/secp/local.crt
	install secp/ca.crt-2 $(INSTALLDIR)/usr/secp/ca.crt-2
	install secp/ca.crt-1 $(INSTALLDIR)/usr/secp/ca.crt-1
	install secp/ca.crt-0 $(INSTALLDIR)/usr/secp/ca.crt-0
	install secp/ssecp.sh $(INSTALLDIR)/usr/secp/ssecp.sh
endif
ifdef CONFIG_XSCALE
	install convert $(INSTALLDIR)/etc
	install kendin $(INSTALLDIR)/etc
#	cp firmware/*.dat $(INSTALLDIR)/usr/lib/firmware
ifndef CONFIG_WP18
ifndef CONFIG_WG302
ifndef CONFIG_NOP8670
ifndef CONFIG_CAMBRIA
#	cp firmware/redboot.tg7 $(INSTALLDIR)/usr/lib/firmware
else
#	cp firmware/redboot_cambria.tg7 $(INSTALLDIR)/usr/lib/firmware/redboot.tg7
endif
ifdef CONFIG_WRT300NV2
#	rm -f $(INSTALLDIR)/usr/lib/firmware/*.tg7
endif
endif
endif
endif
endif
ifdef CONFIG_SNMP
ifndef CONFIG_MADWIFI
ifndef CONFIG_RT2880
	install wl_snmpd.sh $(INSTALLDIR)/etc/wl_snmpd.sh
else
	install wl_snmpd_rt2880.sh $(INSTALLDIR)/etc/wl_snmpd.sh
endif
else
	install wl_snmpd_ath.sh $(INSTALLDIR)/etc/wl_snmpd.sh
endif
endif
ifdef CONFIG_FF5520200415Z3N7
	install jffs_app.sh $(INSTALLDIR)/etc/app.sh
endif
ifdef CONFIG_NCURSES
	install -d $(INSTALLDIR)/etc/terminfo
	cp -r terminfo $(INSTALLDIR)/etc/
endif
	install -d $(INSTALLDIR)/etc/config
ifdef CONFIG_WICO
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF625220001233A4
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF9320200420GJKR
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF62532000191162_BAND
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF9020230308Y3QV
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF6020200404NS8E
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF79100000045C8A
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF625330001182D4
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FLOW_THRESHOLD
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF62544000426FFA
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF88200000087535
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF821000000825BB
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF5520200421E8IZ
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF7980000005880C_DUAL_USER
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_OneCommerce_FF62500000010E6F
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF85900000004011
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF62511000823060
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_ENCSC1161Y
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF74400000088073
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF62537000613CF1
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_JEAPtyLtd
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF62581000698C
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF62535000286645
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF62533000172974
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF02202109286
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
ifdef CONFIG_FF3820200404SQQ4_IPQ4019
	cp -r other.nvramconfig $(INSTALLDIR)/etc/config/
endif
	install fstab $(INSTALLDIR)/etc
	install ethertypes $(INSTALLDIR)/etc
	install protocols $(INSTALLDIR)/etc
ifndef CONFIG_MSSID
	install txackset.sh $(INSTALLDIR)/etc
else
#	install patchtable.bin $(INSTALLDIR)/etc
endif
ifndef CONFIG_IPQ4019
	install init.d/rcS $(INSTALLDIR)/etc/init.d
	install init.d/S01dummy $(INSTALLDIR)/etc/init.d
endif
	install cache_guard  $(INSTALLDIR)/etc/cache_guard
	install auto_upgrade  $(INSTALLDIR)/etc/auto_upgrade
#install nvram/nvram $(INSTALLDIR)/etc/nvram
	ln -sf /tmp/resolv.conf $(INSTALLDIR)/etc/resolv.conf
	ln -sf /tmp/hosts $(INSTALLDIR)/etc/hosts
	ln -sf /tmp/cron.d $(INSTALLDIR)/etc/cron.d
	ln -sf /tmp/etc/passwd $(INSTALLDIR)/etc/passwd
	ln -sf /tmp/etc/group $(INSTALLDIR)/etc/group
ifndef CONFIG_GATEWORX
	ln -sf /usr/local/nvram $(INSTALLDIR)/etc/nvram	
else
	mkdir -p $(INSTALLDIR)/etc/nvram
endif
clean:

