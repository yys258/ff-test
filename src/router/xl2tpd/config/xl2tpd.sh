#!/bin/sh
USER=$(/usr/sbin/nvram get l2tp_username)
PASS=$(/usr/sbin/nvram get l2tp_passwd)
SERV=$(/usr/sbin/nvram get l2tp_client_servername)
CHAP=$(/usr/sbin/nvram get l2tp_req_chap)
PAP=$(/usr/sbin/nvram get l2tp_req_pap)
AUTH=$(/usr/sbin/nvram get l2tp_req_auth)
SEC=$(/usr/sbin/nvram get l2tp_client_srvsec)
MTU=$(/usr/sbin/nvram get l2tp_client_srvmtu)
MRU=$(/usr/sbin/nvram get l2tp_client_srvmru)
ASSIGN=$(/usr/sbin/nvram get l2tp_client_assign)
ASSIGNIP=$(/usr/sbin/nvram get l2tp_client_assignip)
HOSTNAME=$(/usr/sbin/nvram get l2tp_hostname)
IFIPSEC=$(/usr/sbin/nvram get l2tp_over_ipsec)
L2TP_CLIENT_ENABLE=$(/usr/sbin/nvram get l2tp_client_enable)
L2TP_CLI_TUNNEL_AUTH_PWD=$(/usr/sbin/nvram get l2tp_cli_tunel_auth_pswd)
sleep 30
if [ "$PAP" != "yes" ]
then
        PAP="no"
fi
if [ "$CHAP" != "yes" ]
then
        CHAP="no"
fi
if [ "$AUTH" != "yes" ]
then
        AUTH="no"
fi
mkdir /var/run/xl2tpd
mkdir /tmp/xl2tpd
echo  "[global]" > /tmp/xl2tpd/xl2tpd.conf
echo  "[global]" > /tmp/xl2tpd/xl2tpd.conf
echo  "port = 1701"  >> /tmp/xl2tpd/xl2tpd.conf
echo  "[lac l2tp_client]" >> /tmp/xl2tpd/xl2tpd.conf
echo -n "lns = "  >> /tmp/xl2tpd/xl2tpd.conf
echo "$SERV"  >> /tmp/xl2tpd/xl2tpd.conf
echo -n "require chap = " >> /tmp/xl2tpd/xl2tpd.conf
echo "$CHAP"  >> /tmp/xl2tpd/xl2tpd.conf
echo -n "refuse pap = " >> /tmp/xl2tpd/xl2tpd.conf
echo "$PAP "  >> /tmp/xl2tpd/xl2tpd.conf
echo "redial = yes" >> /tmp/xl2tpd/xl2tpd.conf
echo "redial timeout = 15" >> /tmp/xl2tpd/xl2tpd.conf
echo "autodial = yes" >> /tmp/xl2tpd/xl2tpd.conf
echo -n "require authentication = " >> /tmp/xl2tpd/xl2tpd.conf
echo "$AUTH" >> /tmp/xl2tpd/xl2tpd.conf
if [ "$ASSIGN" == "1" ]; then
	echo -n "local ip = " >> /tmp/xl2tpd/xl2tpd.conf
	echo "$ASSIGNIP" >> /tmp/xl2tpd/xl2tpd.conf
fi
if [ "$L2TP_CLIENT_ENABLE" == "1" -a "$L2TP_CLI_TUNNEL_AUTH_PWD" != "" ]; then
	echo "* * $L2TP_CLI_TUNNEL_AUTH_PWD" >> /tmp/xl2tpd/l2tp-secrets
fi
echo -n "hostname = " >> /tmp/xl2tpd/xl2tpd.conf
echo  "$HOSTNAME" >> /tmp/xl2tpd/xl2tpd.conf
echo -n "name = " >> /tmp/xl2tpd/xl2tpd.conf
echo "$USER" >> /tmp/xl2tpd/xl2tpd.conf
echo "pppoptfile = /tmp/xl2tpd/options" >> /tmp/xl2tpd/xl2tpd.conf
echo "length bit = yes" >> /tmp/xl2tpd/xl2tpd.conf
cp /etc/config/xl2tpd.options /tmp/xl2tpd/options
echo "$SEC" >> /tmp/xl2tpd/options
echo -n "user " >> /tmp/xl2tpd/options
echo "$USER" >> /tmp/xl2tpd/options
echo -n "mtu " >> /tmp/xl2tpd/options
echo "$MTU" >> /tmp/xl2tpd/options
echo -n "mru " >> /tmp/xl2tpd/options
echo "$MRU" >> /tmp/xl2tpd/options
echo "\"$USER\" * \"$PASS\" *" > /tmp/xl2tpd/chap-secrets
echo "\"$USER\" * \"$PASS\" *" > /tmp/xl2tpd/pap-secrets
iptables -t nat -I PREROUTING -d 192.168.9.223 -p udp --dport 500 -j DNAT --to-destination 19.89.2.29:500
iptables -t nat -I PREROUTING -d 192.168.9.223 -p udp --dport 4500 -j DNAT --to-destination 19.89.2.29:4500
cp /etc/config/xl2tpd.vpn /tmp/xl2tpd/vpn
chmod +x /tmp/xl2tpd/vpn
cp /etc/config/xl2tpd.ip-up /tmp/xl2tpd/ip-up
chmod +x /tmp/xl2tpd/ip-up
cp /etc/config/xl2tpd.ip-down /tmp/xl2tpd/ip-down
chmod +x /tmp/xl2tpd/ip-down
pidof vpn || /tmp/xl2tpd/vpn start
