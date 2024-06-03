#!/bin/sh
while true
ifstat -niS br0 > /tmp/root/.ifstat_info-br0&
ifstat -niS usb0 > /tmp/root/.ifstat_info-usb0&
ifstat -niS vlan2 > /tmp/root/.ifstat_info-vlan2&
ifstat -niS tun1 > /tmp/root/.ifstat_info-tun1&
ifstat -niS ra0 > /tmp/root/.ifstat_info-ra0&
ifstat -niS rai0 > /tmp/root/.ifstat_info-rai0&
sleep 2
do
killall ifstat
done

