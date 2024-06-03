#!/bin/sh

if [ "$(nvram get openvpn_yun)" = "1" ]; then
PORT=`grep "^management " /tmp/openvpncl_yun/openvpn.conf | awk '{print $3}'`
if [ x${PORT} = x ]
then
	PORT=17
fi
echo -e "Client: "
echo -e "`/bin/echo "state" | /usr/bin/nc 127.0.0.1 ${PORT} |awk -F"," '{ print $2}'` `/bin/echo "state" | /usr/bin/nc 127.0.0.1 ${PORT} |awk -F"," '{print $3}'` <hr/>"
echo -e "Local Address: `/bin/echo "state" | /usr/bin/nc 127.0.0.1 ${PORT} |awk -F"," '{print $4}'` <br>"
echo -e "Remote Address: `ifconfig tap3 |awk '{print $3}'|grep P-t-P|awk -F ":" '{print $2}'` <br>"
fi
