#!/bin/sh

log_file=/tmp/clat.log
echo "shell test"
#echo "$tundev" >> /tmp/clat.log

lan_ip=$(nvram get lan_ipaddr)



proto_464xlat_setup () {

echo "shell test func proto_464xlat_setup"
	cfg="$1"
#	local iface="$2"
#	link="464-$cfg"
	link="464-clatd"
	ip6prefix="64:ff9b::/96"
	tundev=$(nvram get wan_ifname)
	ifconfig $link down
#	[ "$zone" = "-" ] && zone=""


######  主要目的就是获取tundev这个接口名称，即ipv6的接口 ################
#	( proto_add_host_dependency "$cfg" "::" "$tunlink" )#添加对端IP地址的路由

#	if [ -z "$tunlink" ] && ! network_find_wan6 tunlink; then     #获取ipv6的接口
	#	proto_notify_error "$cfg" "NO_WAN_LINK"
#		echo "$cfg NO_WAN_LINK"
#		return
#	fi
#	network_get_device tundev "$tunlink"
	#tundev=$(nvram get ipv6_ifname)
	echo "$tundev" >> /tmp/clat.log
	echo "$tundev "
#########################################################################
	echo " link =$link  tundev=$tundev ip6prefix=$ip6prefix ip6addr=$ip6addr "
	echo "464xlatcfg "$link" "$tundev" "$ip6prefix" 192.0.0.1 $ip6addr"
	ip6addr=$(464xlatcfg "$link" "$tundev" "$ip6prefix" 192.0.0.1 $ip6addr)
	ifconfig $link 192.0.0.1 up
#	ifconfig $link up
	echo "464xlatcfg get ipv6 = $ip6addr ">> /tmp/clat.log

	
	if [ -z "$ip6addr" ]; then
	#	proto_notify_error "$cfg" "CLAT_CONFIG_FAILED"
		echo "$cfg CLAT_CONFIG_FAILED">> /tmp/clat.log
		return
	fi
	
	ip -6 rule del from all lookup local
	ip -6 rule add from all lookup local pref 1
#	ip -6 rule add to $ip6addr lookup prelocal pref 0
	ip -6 rule add to $ip6addr lookup local pref 0
	echo "$ip6addr" > /tmp/464-$cfg-anycast



	
	echo "test add route " >> /tmp/clat.log

	ip route del default dev 464-clatd metric 2048
	ip -6 route del $ip6addr dev 464-clatd proto static metric 1024
	ip route add default dev 464-clatd metric 2048
	ip -6 route add $ip6addr dev 464-clatd proto static metric 1024
	#ip route add 0.0.0.0 via 192.0.0.1  mertic 2048
	#ip -6 route add default via $ip6addr mertic 128
	#proto_add_ipv4_route "0.0.0.0" 0 "" "" 2048    //添加Ipv默认网关
	#proto_add_ipv6_route $ip6addr 128 "" "" "" "" 128  //添加ipv6

#proto_add_data
#[ -n "$zone" ] && json_add_string zone "$zone"

#json_add_array firewall
#[ -z "$zone" ] && zone=$(fw3 -q network $iface 2>/dev/null)

	echo "test add iptables " >> /tmp/clat.log
		iptables -t nat -D POSTROUTING -o 464-clatd -m comment --comment "!fw3: ubus:clatd[464xlat]nat 0" -j SNAT --to-source 192.0.0.1
		iptables -t nat -A POSTROUTING -o 464-clatd -m comment --comment "!fw3: ubus:clatd[464xlat]nat 0" -j SNAT --to-source 192.0.0.1

}

proto_464xlat_teardown() {
echo "shell test proto_464xlat_teardown del" >> $log_file
	local cfg="$1"
	local link="464-$cfg"

	[ -f /tmp/464-$cfg-anycast ] || return
	local ip6addr=$(cat /tmp/464-$cfg-anycast)

	464xlatcfg "$link"

	rm -rf /tmp/464-$cfg-anycast
	[ -n "$ip6addr" ] &&  ip -6 route del $ip6addr dev 464-clatd proto static metric 1024
	
	ip -6 route del fe80::/64 dev 464-clatd  metric 256
	ip -6 route del ff00::/8 dev 464-clatd  metric 256
	ip route del default dev 464-clatd
	#ip -6 rule del to $ip6addr lookup prelocal

	if [ -z "$(ls /tmp/464-*-anycast 2>&-)" ]; then
		ip -6 rule del from all lookup main
		ip -6 rule add from all lookup main pref 0
	fi
}
echo "shell test end" >> $log_file
echo "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ both shunt and bond, 1221 0958 @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" >> $log_file
proto_464xlat_teardown
proto_464xlat_setup
echo "------------------------------------------------------------------------------------------------------ " >>$log_file
echo "shell test finsh" >> $log_file
