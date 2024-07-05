#!/bin/sh
IPRANGE=$(/usr/sbin/nvram get l2tp_rip)
LOCALIP=$(/usr/sbin/nvram get l2tp_lip)
AUTH=$(/usr/sbin/nvram get l2tp_auth)
MPPE=$(/usr/sbin/nvram get l2tp_forcemppe)
IFIPSEC=$(/usr/sbin/nvram get l2tp_over_ipsec)
L2TP_SERVER_ENABLE=$(/usr/sbin/nvram get l2tp_server_enable)
L2TP_SVR_TUNNEL_AUTH_PWD=$(/usr/sbin/nvram get l2tp_svr_tunel_auth_pswd)
sleep 30
mkdir /var/run/xl2tpd
mkdir /tmp/xl2tpd
echo  "[global]" > /tmp/xl2tpd/xl2tpd.conf
if [ "$IFIPSEC" == "on" ];
then
echo  "ipsec saref = yes" >> /tmp/xl2tpd/xl2tpd.conf
echo  "force userspace = yes">>/tmp/xl2tpd/xl2tpd.conf
fi
echo  "debug tunnel = yes"  >> /tmp/xl2tpd/xl2tpd.conf
echo  "[lns default]" >> /tmp/xl2tpd/xl2tpd.conf
echo -n "ip range = " >> /tmp/xl2tpd/xl2tpd.conf
echo  "$IPRANGE" >> /tmp/xl2tpd/xl2tpd.conf
echo -n "local ip = " >> /tmp/xl2tpd/xl2tpd.conf
echo  "$LOCALIP" >> /tmp/xl2tpd/xl2tpd.conf
echo  "require chap = yes" >> /tmp/xl2tpd/xl2tpd.conf
echo  "refuse pap = yes" >> /tmp/xl2tpd/xl2tpd.conf
echo  "require authentication = yes" >> /tmp/xl2tpd/xl2tpd.conf
echo  "ppp debug = yes" >> /tmp/xl2tpd/xl2tpd.conf
echo "pppoptfile = /tmp/xl2tpd/options" >> /tmp/xl2tpd/xl2tpd.conf
echo "length bit = yes" >> /tmp/xl2tpd/xl2tpd.conf
cp /etc/config/xl2tpd_server.options /tmp/xl2tpd/options
if [ "$MPPE" == "1" ];
then
	echo "mppe required,stateless" >> /tmp/xl2tpd/options
else
	echo "mppe stateless" >> /tmp/xl2tpd/options
fi
if [ "$L2TP_SERVER_ENABLE" == "1" -a "$L2TP_SVR_TUNNEL_AUTH_PWD" != "" ]; then
	echo "* * $L2TP_SVR_TUNNEL_AUTH_PWD" >> /tmp/xl2tpd/l2tp-secrets
fi
echo "$AUTH" > /tmp/xl2tpd/chap-secrets
echo "$AUTH" > /tmp/xl2tpd/pap-secrets
cp /etc/config/xl2tpd.vpn /tmp/xl2tpd/vpn_server
chmod +x /tmp/xl2tpd/vpn_server
cp /etc/config/xl2tpd_server.ip-up /tmp/xl2tpd/ip-up
chmod +x /tmp/xl2tpd/ip-up
cp /etc/config/xl2tpd_server.ip-down /tmp/xl2tpd/ip-down
chmod +x /tmp/xl2tpd/ip-down
pidof vpn_server || /tmp/xl2tpd/vpn_server start
