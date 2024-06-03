#!/bin/sh

if [ "$(nvram get openvpn_enable2)" = "1" ]; then
PORT=`grep "^management " /tmp/openvpn2/openvpn.conf | awk '{print $3}'`
if [ x${PORT} = x ]
then
	PORT=24
fi
echo -e "Server: "
echo -e "`/bin/echo "state" | /usr/bin/nc 127.0.0.1 ${PORT} |awk -F"," '{ print $2}'` `/bin/echo "state" | /usr/bin/nc 127.0.0.1 ${PORT} |awk -F"," '{print $3}'` <hr/>"
if [ "$(nvram get openvpn_tuntap2)" = "tun" ]; then
	echo -e "Local Address: `/bin/echo "state" | /usr/bin/nc 127.0.0.1 ${PORT} |awk -F"," '{print $4}'` <br>"
	echo -e "Remote Address: `ifconfig tun3 |awk '{print $3}'|grep P-t-P|awk -F ":" '{print $2}'` <br><br><br>"
else # TAP
	echo -e "TAP Mode: Bridged <br>"
	echo -e "MAC Address: `ifconfig tap3 |grep HWaddr|awk '{print $5}'` <br><br><br>"
fi
fi

if [ "$(nvram get openvpncl_enable2)" = "1" ]; then
PORT=`grep "^management " /tmp/openvpncl2/openvpn.conf | awk '{print $3}'`
if [ x${PORT} = x ]
then
	PORT=26
fi
echo -e "Client: "
echo -e "`/bin/echo "state" | /usr/bin/nc 127.0.0.1 ${PORT} |awk -F"," '{ print $2}'` `/bin/echo "state" | /usr/bin/nc 127.0.0.1 ${PORT} |awk -F"," '{print $3}'` <hr/>"
if [ "$(nvram get openvpncl_tuntap)" = "tun" ]; then
	echo -e "Local Address: `/bin/echo "state" | /usr/bin/nc 127.0.0.1 ${PORT} |awk -F"," '{print $4}'` <br>"
	echo -e "Remote Address: `ifconfig tun1 |awk '{print $3}'|grep P-t-P|awk -F ":" '{print $2}'` <br>"
else
	if [ "$(nvram get openvpncl_bridge)" = "1" ]; then
		echo -e "TAP mode: Bridged <br>"
	else
		echo -e "TAP mode: Unbridged <br>"
	fi
	echo -e "MAC Address: `ifconfig tap1 |grep HWaddr|awk '{print $5}'` <br>"
	echo -e "Local IP: `ifconfig tap1 |awk -F ":" '/inet addr/ {print $2}' |awk -F " " '{print $1}'` <br>"
	if [ "$(nvram get openvpncl_nat)" = "1" ]; then
		echo -e "NAT: On <br>"
	fi
	if [ "$(nvram get openvpncl_sec)" = "1" ]; then
		echo -e "Firewall Protection: On <br>"
	fi
fi
fi
