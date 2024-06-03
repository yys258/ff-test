fixkc: $(LINUXDIR)/.config
	cp $(LINUXDIR)/.config /tmp/config.$$$$ ; \
  if [ "$(CONFIG_IPSEC_TUNNEL)" = "y" ] ; then \
    sed -e '/^CONFIG_IPSEC_TUNNEL=.*$$/d' \
				-e '/^CONFIG_CRYPTO=.*$$/d' \
        -e '/^CONFIG_CIPHERS=.*$$/d' \
        -e '/^CONFIG_DIGESTS=.*$$/d' \
        -e '/^CONFIG_CIPHER_DES=.*$$/d' \
        -e '/^CONFIG_CIPHER_3DES=.*$$/d' \
        -e '/^CONFIG_CIPHER_AES=.*$$/d' \
        -e '/^CONFIG_DIGEST_MD5=.*$$/d' \
        -e '/^CONFIG_DIGEST_SHA1=.*$$/d' \
        /tmp/config.$$$$ > /tmp/config.n.$$$$ ; \
    mv -f /tmp/config.n.$$$$ /tmp/config.$$$$ ; \
    echo 'CONFIG_IPSEC_TUNNEL=y' >> /tmp/config.$$$$ ; \
    echo 'CONFIG_CRYPTO=y' >> /tmp/config.$$$$ ; \
    echo 'CONFIG_DIGESTS=y' >> /tmp/config.$$$$ ; \
    echo 'CONFIG_CIPHERS=y' >> /tmp/config.$$$$ ; \
    if [ "$(CONFIG_IPSEC_TUNNEL_MD5)" = "y" ] ; then \
      echo 'CONFIG_DIGEST_MD5=y' >> /tmp/config.$$$$ ; \
    fi ; \
    if [ "$(CONFIG_IPSEC_TUNNEL_SHA1)" = "y" ] ; then \
      echo 'CONFIG_DIGEST_SHA1=y' >> /tmp/config.$$$$ ; \
    fi ; \
    if [ "$(CONFIG_IPSEC_TUNNEL_DES)" = "y" ] ; then \
      echo 'CONFIG_CIPHER_DES=y' >> /tmp/config.$$$$ ; \
    fi ; \
    if [ "$(CONFIG_IPSEC_TUNNEL_3DES)" = "y" ] ; then \
      echo 'CONFIG_CIPHER_3DES=y' >> /tmp/config.$$$$ ; \
    fi ; \
    if [ "$(CONFIG_IPSEC_TUNNEL_AES)" = "y" ] ; then \
      echo 'CONFIG_CIPHER_AES=y' >> /tmp/config.$$$$ ; \
    fi ; \
  fi && mv /tmp/config.$$$$ $(LINUXDIR)/.config


conf mconf:
	$(MAKE) -C config
	@./config/$@ ./config/Config
	$(MAKE) fixkc
# Also configure kernel
	$(MAKE) k$@

oldconf: .config
	$(MAKE) -C config
	@./config/conf -o ./config/Config
	$(MAKE) fixkc
# Also configure kernel
	$(MAKE) k$@

kconf:
	$(MAKE) -C $(LINUXDIR) config

kmconf:
	$(MAKE) -C $(LINUXDIR) menuconfig

koldconf: $(LINUXDIR)/.config
	$(MAKE) -C $(LINUXDIR) oldconfig

# Convenience
config: conf

menuconfig: mconf

oldconfig: oldconf


configure: $(obj-configure)

checkout: $(obj-checkout)

update: $(obj-update)

# Default configurations
.config:
	cp config/defconfig $@
	$(MAKE) oldconfig

$(LINUXDIR)/.config:
#	cp $(LINUXDIR)/arch/mips/defconfig-bcm947xx $@

CP:=cp -fpR
INSTALL_BIN:=install -m0755
INSTALL_DIR:=install -d -m0755
INSTALL_DATA:=install -m0644
INSTALL_CONF:=install -m0600

include rules/protobuf.mk
include rules/matrixssl.mk
include rules/ntpd.mk

include rules/oray.mk
include rules/pkgfwd.mk
include rules/enc_sc1161y.mk
include rules/huawei_update.mk
include rules/kone_lift.mk
include rules/commu_mgmt.mk
include rules/dpu100.mk
include rules/gizwits.mk
include rules/dpu100_test.mk
include rules/smtgw.mk
include rules/json-c.mk
include rules/zyb_app.mk
include rules/southern_power_prot.mk
include rules/dnp3.mk
include rules/slapp.mk
include rules/lora_app.mk
include rules/lora_app_bak.mk
include rules/mbus.mk
include rules/tcp_forward.mk
include rules/libxml.mk
include rules/php5.mk
include rules/dialte.mk
#include rules/openssl.mk
ifeq ($(CONFIG_FF6254400033503E),y)
include rules/udp_ctrl_online.mk
endif
ifeq ($(CONFIG_CANCONFIG_APP),y)
include rules/canconfig_app.mk
endif
ifeq ($(CONFIG_NETWORK_APP),y)
include rules/network_app.mk
endif
ifeq ($(CONFIG_SMART_LIGHTPOLE),y)
include rules/smart_lightpole.mk
endif
ifeq ($(CONFIG_OPENSSL_NEW),y)
ifeq ($(CONFIG_FF67202004049FRB),y)
include rules/newopenssl.mk
export OPENSSL_PATH_DDWRT=newopenssl
else ifeq ($(CONFIG_FF78400000025083_LORA),y)
include rules/newopenssl.mk
export OPENSSL_PATH_DDWRT=newopenssl
else ifeq ($(CONFIG_QCA9531),y)
include rules/newopenssl-1.1.2.mk
export OPENSSL_PATH_DDWRT=newopenssl-1.1.2
else ifeq ($(CONFIG_YTBL),y)
include rules/newopenssl-1.1.2.mk
export OPENSSL_PATH_DDWRT=newopenssl
else ifeq ($(CONFIG_WITH_ENC),y)
include rules/newopenssl-1.1.2.mk
export OPENSSL_PATH_DDWRT=newopenssl-1.1.2
else ifeq ($(CONFIG_MOSQUITTO),y)
include rules/newopenssl-1.1.2.mk
export OPENSSL_PATH_DDWRT=newopenssl-1.1.2
else ifeq ($(CONFIG_PYTHON),y)
include rules/newopenssl-1.1.2.mk
export OPENSSL_PATH_DDWRT=newopenssl-1.1.2
else
include rules/newopenssl.mk
export OPENSSL_PATH_DDWRT=newopenssl
endif
else
include rules/openssl.mk
export OPENSSL_PATH_DDWRT=openssl
endif
include rules/rp-l2tp.mk
include rules/libpcap.mk
include rules/eou.mk
include rules/ses.mk
include rules/libnet.mk
include rules/httpd.mk
include rules/jansson.mk
include rules/rc.mk
include rules/www.mk
include rules/bridge.mk
include rules/busybox.mk
include rules/busybox-1.25.1.mk
include rules/busybox-1.28.4.mk
include rules/dnsmasq.mk
include rules/iptables.mk
include rules/iptables-1.4.21.mk
include rules/netconf.mk
include rules/pptpd.mk
include rules/pipsec.mk
include rules/snmp.mk
include rules/wifidog.mk
include rules/wol.mk
include rules/dhcp-forwarder.mk
include rules/rtp-proxy.mk
include rules/shat.mk
include rules/radauth.mk
include rules/samba.mk
include rules/samba3.mk
include rules/ntfs-3g.mk
include rules/mmc.mk
include rules/mmc-fonera.mk
include rules/openser.mk				
include rules/nocat.mk
include rules/http-redirect.mk
include rules/smtp-redirect.mk		
#include rules/chillispot.mk
#include rules/coova_chilli.mk
include rules/frottle.mk
include rules/ebtables.mk
include rules/ntpclient.mk
include rules/pppoe.mk
include rules/udhcpd.mk
include rules/wlconf.mk
include rules/vlan.mk
include rules/brcm_nas.mk
include rules/tftpd.mk
include rules/cron.mk
include rules/pptp-client.mk
include rules/freeradius.mk
include rules/netstatnat.mk
include rules/pppd.mk
include rules/ppp.mk
include rules/ipupdate.mk
include rules/ser_app.mk
include rules/inadyn.mk
include rules/zebra.mk
include rules/bird.mk
include rules/shorewall.mk
include rules/bpalogin.mk
include rules/dropbear.mk
include rules/iproute2.mk
include rules/iproute2-4.0.0.mk
include rules/igmp-proxy.mk
include rules/parprouted.mk

include rules/hostapd.mk
ifeq ($(CONFIG_MADWIFI),y)
include rules/hostapd-wps.mk
#include rules/hostapd2.mk
#include rules/wpa_supplicant2.mk
else
include rules/hostapd2.mk
include rules/wpa_supplicant2.mk
endif
include rules/rsync.mk
include rules/madwifi.mk
include rules/madwifi_mimo.mk
include rules/sputnik.mk
ifeq ($(CONFIG_OPENVPN244),y)
include rules/openvpn_2.4.4.mk
else
include rules/openvpn.mk
endif
include rules/net-tools.mk
include rules/wireless-tools.mk
include rules/olsrd.mk
include rules/c-ares.mk
include rules/opennhrp.mk
include rules/batman-adv.mk
#include rules/libevent.mk
#include rules/redsocks.mk
include rules/tcpdump.mk
include rules/nvram.mk
include rules/fdisk.mk
include rules/moxa.mk
include rules/e2fsprogs.mk
include rules/ncurses.mk
include rules/iftop.mk
include rules/iptraf.mk
include rules/squid.mk
include rules/proftpd.mk
include rules/ippd.mk
include rules/pcmcia.mk
include rules/gcom.mk
include rules/comgt.mk
include rules/setserial.mk
include rules/microcom.mk
include rules/nvtlstatus.mk
include rules/ctorrent.mk
include rules/milkfish.mk
include rules/mc.mk
include rules/readline.mk
include rules/quagga.mk
include rules/bmon.mk
include rules/sercd.mk
include rules/ser2net.mk
include rules/p910nd.mk
include rules/ethtool.mk
include rules/openlldp.mk
include rules/ipsec-tools.mk
include rules/asterisk.mk
include rules/zaptel.mk
include rules/iperf.mk
include rules/wavesat.mk
include rules/libshared.mk
include rules/upnp.mk
include rules/services.mk
include rules/cfota.mk
include rules/jwt_report.mk
include rules/smtp_alarm.mk
include rules/utils.mk
include rules/libutils.mk
#include rules/privoxy.mk
include rules/zlib.mk
include rules/pound.mk
include rules/radvd.mk
include rules/nprobe.mk
include rules/mtr.mk
include rules/snoop.mk
include rules/aoss.mk
include rules/ap-serv.mk
include rules/buffalo-flash.mk
include rules/relayd.mk
include rules/libnltiny.mk
include rules/hotplug2.mk
include rules/dsl_cpe_control.mk
include rules/aiccu.mk
include rules/l2tpv3tun.mk
include rules/rt3062.mk
include rules/usbip.mk
include rules/glib.mk
#include rules/xtables-addons.mk
#snort
include rules/libnfnetlink.mk
#include rules/libnetfilter_queue.mk
include rules/libdnet.mk
include rules/daq.mk
include rules/pcre.mk
include rules/strongswan.mk
include rules/sqlite.mk
#include rules/lighttpd.mk
#include rules/snort.mk
include rules/ddwrtlog.mk
include rules/gmp.mk
include rules/openswan.mk
include rules/ipsec.mk
include rules/webs.mk
include rules/datang.mk
include rules/m2m.mk
include rules/ated.mk
include rules/windo_demo.mk
include rules/check_storage.mk
include rules/speedtest.mk
#include rules/nginx.mk
#include rules/slqsierra.mk
include rules/roam.mk
include rules/keepalived.mk
include rules/dhcpv6.mk
include rules/fengchao.mk
include rules/relay.mk
include rules/telemetri_app.mk
include rules/fastboot_code.mk
include rules/adb.mk
include rules/libqmi.mk
include rules/snmapdemo.mk
include rules/gre_app.mk
include rules/protobuf.mk
include rules/snmp-new.mk
include rules/vtun.mk
include rules/privoxy.mk
include rules/dhcprelay.mk
include rules/lipify-master.mk
include rules/netcwmp.mk
#增加frr的编译脚本
include rules/_cmake.mk
include rules/readline.mk
include rules/json-c.mk
include rules/libyang.mk
include rules/frr.mk
ifeq ($(CONFIG_MTK7621),y)
ifeq ($(CONFIG_BUS_WIFI_V2),y)
include rules/wifi_probe.mk
endif
endif
include rules/softether.mk
include tlog.mk
include tty2tcp.mk
include rules/baidu_iot.mk
include rules/baidu_modbus.mk
include rules/ali_iot.mk
include rules/ali_modbus.mk
include rules/ali_iot_mdbs.mk
include rules/azure_iot.mk
include rules/wgets.mk
include rules/mqtt_sq.mk
include rules/mqtt_unicom.mk
include rules/lftp.mk
include rules/curl.mk
ifeq ($(CONFIG_GCC49),y)
include rules/dosfstools-4.1.mk
endif
include rules/planet_ddns.mk
include rules/modbus_tcp_master.mk
include rules/date_detect.mk
include rules/libiconv.mk
include rules/libxls.mk
include rules/xlslib.mk
#frr-eigrp鍔熻兘
include rules/_cmake.mk
include rules/readline.mk
include rules/json-c.mk
include rules/libyang.mk
include rules/frr.mk
#easycwmp
include rules/libubox.mk
include rules/uci.mk
include rules/ubus.mk
include rules/microxml.mk
include rules/udpecho.mk
include rules/easycwmp.mk
include rules/bc.mk
include rules/udpechoplus.mk
include rules/stund.mk

include rules/QLog.mk
#eogre
include rules/iproute2-new.mk
include rules/nodejs.mk
#ipv6
include rules/dibbler-1.0.2RC1.mk
include rules/haproxy.mk

#VM
include rules/libffi.mk
#python
ifeq ($(CONFIG_PYTHON3.8),y)
include rules/python3.8.mk
endif
ifeq ($(CONFIG_PYTHON3_PACKAGE),y)
include rules/python3-package.mk
endif
ifeq ($(CONFIG_JAVA),y)
include rules/java.mk
include rules/opcda.mk
endif

ifeq ($(CONFIG_FF625450002412FE),y)
include rules/lan_average_qos.mk
endif
