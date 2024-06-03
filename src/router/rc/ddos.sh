#!/bin/sh

set_iptables(){
	local mode=$(nvram get mtk7622_router_switch)
	local wan_ifname=$(nvram get wan_ifname)
	iptables -F DDOS_RULES >/dev/null 2>/dev/null
	iptables -X DDOS_RULES >/dev/null 2>/dev/null
	iptables -N DDOS_RULES >/dev/null 2>/dev/null
	iptables -D INPUT -i br0 -j DDOS_RULES >/dev/null 2>/dev/null
	iptables -I INPUT -i br0 -j DDOS_RULES >/dev/null 2>/dev/null
	iptables -D DDOS_RULES -i br0 -p tcp --syn -m limit --limit 8/s
	iptables -I DDOS_RULES -i br0 -p tcp --syn -m limit --limit 8/s
	if [ $mode = "1" ];then
		iptables -D INPUT -i $wan_ifname -j DDOS_RULES >/dev/null 2>/dev/null
		iptables -I INPUT -i $wan_ifname -j DDOS_RULES >/dev/null 2>/dev/null
		iptables -D DDOS_RULES -i $wan_ifname -p tcp --syn -m limit --limit 8/s
		iptables -I DDOS_RULES -i $wan_ifname -p tcp --syn -m limit --limit 8/s
	fi
	iptables -D DDOS_RULES -i br0 -p icmp --icmp-type echo-request -m limit --limit 8/s
	iptables -I DDOS_RULES -i br0 -p icmp --icmp-type echo-request -m limit --limit 8/s
}

del_iptables(){
	local wan_ifname=$(nvram get wan_ifname)
	iptables -F DDOS_RULES >/dev/null 2>/dev/null
	iptables -X DDOS_RULES >/dev/null 2>/dev/null
	iptables -D INPUT -i br0 -j DDOS_RULES >/dev/null 2>/dev/null
	iptables -D INPUT -i $wan_ifname -j DDOS_RULES >/dev/null 2>/dev/null
	iptables -D DDOS_RULES -i br0 -p tcp --syn -m limit --limit 8/s 
	iptables -D DDOS_RULES -i $wan_ifname -p tcp --syn -m limit --limit 8/s
	iptables -D DDOS_RULES -i br0 -p icmp --icmp-type echo-request -m limit --limit 8/s
}

get_iptables_info(){
	local var="$1"
	local str=""
	iptables -nvL DDOS_RULES --line > /tmp/ddos_info
	local wan_ifname=$(nvram get wan_ifname)
	while read line
	do
        let count++
	    if [ $count -lt 3 ]; then
        	    continue
	    fi
		if [ "$var" = "syn" ];then
			if echo "$line" | grep "br0" | grep -q "tcp flags:0x17/0x02"; then
		        	byte=`echo $line | awk -F ' ' '{print $2}'`
				echo "$byte"
			else
				continue
			fi
		elif [ "$var" = "syn-wan" ];then
			if echo "$line" | grep -q "$wan_ifname"; then
		        	byte=`echo $line | awk -F ' ' '{print $2}'`
				echo "$byte"
			else
				continue
			fi
		fi
		if [ "$var" = "icmp" ];then
			if echo "$line" | grep -q "icmp type"; then
		        	byte=`echo $line | awk -F ' ' '{print $2}'`
				echo "$byte"
			else
				continue
			fi
		fi
	done < /tmp/ddos_info
}

get_netstat_info()
{
	netstat -n | grep SYN_REC | awk '{print $5}' | awk -F: '{print $1}'
}

start_ddos()
{
	local ip
	local packets=0
	local packets_last=0
	local value=0
	local current_time
	local icmp=0
	local icmp_last=0
	local file_size=0
	local wan_packets=0
	local wan_packets_last=0
	set_iptables	
	while true;
	do
		
		packets_last=$(get_iptables_info syn)	
		#echo "xxxxxxxxxxxxxxxxxx>$packets last:$packets_last"
		value=`expr $packets_last - $packets`
		if [ $value -gt 39 ];then
			ip=$(get_netstat_info)
			current_time=$(date +"%Y-%m-%d %H:%M:%S")
			echo "====>attack:$ip type:syn flood date:$current_time<===" >> /tmp/ddos_info.txt
		fi
		packets=$packets_last
		wan_packets_last=$(get_iptables_info syn-wan)	
		value=`expr $wan_packets_last - $wan_packets`
		if [ $value -gt 39 ];then
			ip=$(get_netstat_info)
			current_time=$(date +"%Y-%m-%d %H:%M:%S")
			echo "====>attack:$ip type:syn flood date:$current_time<===" >> /tmp/ddos_info.txt
		fi
		wan_packets=$wan_packets_last
			
		icmp_last=$(get_iptables_info icmp)	
		#echo "xxxxxxxxxxxxxxxxxx>$icmp last:$icmp_last"
		value=`expr $icmp_last - $icmp`
		if [ $value -gt 39 ];then
			ip=$(get_netstat_info)
			current_time=$(date +"%Y-%m-%d %H:%M:%S")
			echo "====>attack:$ip type:icmp flood date:$current_time<===" >> /tmp/ddos_info.txt
		fi
		icmp=$icmp_last
			
		file_size=`ls -al /tmp/ddos_info.txt | awk '{print $5}'`
		if [ $file_size -gt 2048 ];then
			rm /tmp/ddos_info.txt
		fi
		sleep 5
	done 
}
start_ddos
