/*
 * Automatically generated C config: don't edit
 */

/*
 * Base Features
 */
#define __CONFIG_RC__ 1
#define __CONFIG_NVRAM__ 1
#define __CONFIG_SHARED__ 1
#define __CONFIG_BUSYBOX__ 1
#define __CONFIG_LIBBCM__ 1
#define __CONFIG_WLCONF__ 1
#define __CONFIG_BRIDGE__ 1
#undef __CONFIG_VLAN__
#define __CONFIG_HTTPD__ 1
#define __CONFIG_WWW__ 1
#undef __CONFIG_OPENSSL__
#define __CONFIG_MATRIXSSL__ 1
#undef __CONFIG_NOSSL__
#define __CONFIG_EBTABLES__ 1
#define __CONFIG_NOCAT__ 1
#undef __CONFIG_HOTSPOT__
#define __CONFIG_VPND__ 1
#define __CONFIG_PPTPD__ 1

/*
 * IPSec
 */
#define __CONFIG_IPSEC__ 1
#define __CONFIG_IPSEC_TUNNEL__ 1
#define __CONFIG_IPSEC_TUNNEL_MD5__ 1
#define __CONFIG_IPSEC_TUNNEL_SHA1__ 1
#undef __CONFIG_IPSEC_TUNNEL_DES__
#define __CONFIG_IPSEC_TUNNEL_3DES__ 1
#undef __CONFIG_IPSEC_TUNNEL_AES__
#undef __CONFIG_PIPSEC__
#undef __CONFIG_IPSEC_IPSECADM__
#undef __CONFIG_IPSEC_ISAKMP__
#undef __CONFIG_RADIUSPLUGIN__
#undef __CONFIG_PPPSTATS__
#undef __CONFIG_L7__
#undef __CONFIG_ZEBRA__
#define __CONFIG_BIRD__ 1
#undef __CONFIG_WSHAPER__
#define __CONFIG_SVQOS__ 1
#undef __CONFIG_FROTTLE__
#undef __CONFIG_PARPROUTED__
#define __CONFIG_WOL__ 1
#undef __CONFIG_SNMP__
#define __CONFIG_RADVD__ 1
#undef __CONFIG_RFLOW__
#undef __CONFIG_NETCONF__
#undef __CONFIG_IPTABLES__
#define __CONFIG_LIBIPT__ 1
#undef __CONFIG_GLIBC__
#define __CONFIG_UCLIBC__ 1
#define __CONFIG_LIBOPT__ 1
#define __CONFIG_ADM6996__ 1

/*
 * GUI Styles
 */
#define __CONFIG_KROMO__ 1
#undef __CONFIG_XIRIAN__
#define __CONFIG_BRAINSLAYER__ 1
#define __CONFIG_WIKAR__ 1
#undef __CONFIG_FREEBIRD__
#undef __CONFIG_DLS__
#undef __CONFIG_OMNI__
#undef __CONFIG_WTS__
#undef __CONFIG_FBN__

/*
 * Special FF Features
 */
#define __CONFIG_MSSID__ 1
#undef __CONFIG_MADWIFI__
#undef __CONFIG_E2FSPROGS__
#undef __CONFIG_NOTRANS__
#undef __CONFIG_AQOS__
#undef __CONFIG_ROBOCFG__
#define __CONFIG_OPENVPN__ 1
#define __CONFIG_TELNET__ 1
#undef __CONFIG_MASKMAC__
#define __CONFIG_MMC__ 1
#define __CONFIG_SAMBA__ 1
#define __CONFIG_KAID__ 1
#undef __CONFIG_ZEROIP__
#define __CONFIG_RADAUTH__ 1
#define __CONFIG_DHCPFORWARD__ 1
#undef __CONFIG_DHCPRELAY__

/*
 * SIPATH
 */
#undef __CONFIG_RTPPROXY__
#undef __CONFIG_SER__

/*
 * Options
 */
#define __CONFIG_VENDOR__ "broadcom"
#define __CONFIG_UDHCPD__ 1
#define __CONFIG_PPP__ 1
#undef __CONFIG_PPPOESERVER__
#undef __CONFIG_PPPOERELAY__
#undef __CONFIG_PPPOESNIFF__
#define __CONFIG_NAS__ 1
#undef __CONFIG_SES__
#define __CONFIG_DROPBEAR_SSHD__ 1
#define __CONFIG_BOOT_WAIT_ON__ 1
#define __CONFIG_IPROUTE2__ 1
#define __CONFIG_NTP__ 1
#define __CONFIG_DNSMASQ__ 1
#define __CONFIG_UTILS__ 1
#undef __CONFIG_ETC__
#define __CONFIG_SPUTNIK_APD__ 1
#define __CONFIG_BCMWPA2__ 1
#undef __CONFIG_KISMETDRONE__

/*
 * Additional C libraries
 */
#define __CONFIG_LIBCRYPT__ 1
#define __CONFIG_LIBPCAP__ 1
#define __CONFIG_LIBDL__ 1
#define __CONFIG_LIBM__ 1
#define __CONFIG_LIBNSL__ 1
#define __CONFIG_LIBPTHREAD__ 1
#define __CONFIG_LIBRESOLV__ 1
#define __CONFIG_LIBUTIL__ 1

/*
 * Environment
 */
#define __PLATFORM__ "mipsel"
#define __LINUXDIR__ "$(SRCBASE)/linux/rt2880/linux-2.6.36.x"
#define __LIBDIR__ "$(TOOLCHAIN)/lib"
#define __USRLIBDIR__ "$(TOOLCHAIN)/usr/lib"

/*
 * Internal Options
 */
