#!/bin/sh

sdk_version="v1.3.8"

moduleIntf="usb0"

GetOneBoxInfo01()
{
    productName=$(grep 'product_name' /tmp/third_party/data/infodate/OneBox_Info01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    manufacturer=$(grep 'manufacturer' /tmp/third_party/data/infodate/OneBox_Info01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    moduleManufacturer=$(grep 'moduleManufacturer' /tmp/third_party/data/infodate/OneBox_Info01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    moduleType=$(grep 'moduleType' /tmp/third_party/data/infodate/OneBox_Info01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    moduleVersion=$(grep 'moduleVersion' /tmp/third_party/data/infodate/OneBox_Info01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    cpuModel=$(grep 'cpuModel' /tmp/third_party/data/infodate/OneBox_Info01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    ramSize=$(grep 'ramSize' /tmp/third_party/data/infodate/OneBox_Info01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    flashSize=$(grep 'flashSize' /tmp/third_party/data/infodate/OneBox_Info01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    moduleMAC=$(grep 'mac' /tmp/third_party/data/infodate/OneBox_Info01 | awk -F ':' '{print substr($0, length($1)+2)}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    moduleIP=$(grep 'moduleIP' /tmp/third_party/data/infodate/OneBox_Info01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')

    # printf "%s|%s|%s|%s|%s|%s|%ld|%ld|%s|%s%s\n"    \
    #        "$productName" "$manufacturer" "$moduleManufacturer" "$moduleType" \
    #        "$moduleVersion" "$cpuModel" "$ramSize" "$flashSize" "$moduleMAC" "$moduleIPV4" "$moduleIPV6"
    echo -n "$productName|$manufacturer|$moduleManufacturer|$moduleType|$moduleVersion|"
    echo "$cpuModel|$ramSize|$flashSize|$moduleMAC|$moduleIP"

    exit 0
}

GetOneBoxInfo02()
{
    hardwareVersion=$(grep 'hardwareVersion' /tmp/third_party/data/infodate/OneBox_Info02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    softwareVersion=$(grep 'softwareVersion' /tmp/third_party/data/infodate/OneBox_Info02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    imei=$(grep 'imei' /tmp/third_party/data/infodate/OneBox_Info02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    imsi=$(grep 'imsi' /tmp/third_party/data/infodate/OneBox_Info02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    iccid=$(grep 'iccid' /tmp/third_party/data/infodate/OneBox_Info02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    sn=$(nvram get SN)

    # 没有物联卡时无法自动注册，可在/tmp/third_party/data/test_simcard中写入模拟IMSI和ICCID，恢复出厂设置时会自动删除此文件
    if [ -f "/tmp/third_party/data/test_simcard" ]; then
        imsi=$(awk '{print $1}' /tmp/third_party/data/test_simcard)
        iccid=$(awk '{print $2}' /tmp/third_party/data/test_simcard)
    fi

    # printf "%s|%s|%s|%s|%s|%s\n"  \
    #        "$hardwareVersion" "$softwareVersion" "$imei" "$imsi" "$iccid" "$sn"
    echo "$hardwareVersion|$softwareVersion|$imei|$imsi|$iccid|$sn"

    exit 0
}

GetOneBoxStatus()
{
    localTime=$(grep 'localTime' /tmp/third_party/data/infodate/OneBox_Status | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    runTime=$(grep 'runTime' /tmp/third_party/data/infodate/OneBox_Status | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    CPU=$(grep 'CPU' /tmp/third_party/data/infodate/OneBox_Status | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    RAM=$(grep 'RAM' /tmp/third_party/data/infodate/OneBox_Status | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    Flash=$(grep 'Flash' /tmp/third_party/data/infodate/OneBox_Status | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    temperature=$(grep 'temperature' /tmp/third_party/data/infodate/OneBox_Status | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')

    # printf "%s|%s|%.2f|%d|%d|%.2f\n"  \
    #         "$localTime" "$runTime" "$CPU" "$RAM" "$Flash" "$temperature"
    echo "$localTime|$runTime|$CPU|$RAM|$Flash|$temperature"

    exit 0
}

GetOneBoxNetInfo01()
{
    downlinkSINR=$(grep 'downlinkSINR' /tmp/third_party/data/infodate/OneBox_NetInfo01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    downlinkCQI=$(grep 'downlinkCQI' /tmp/third_party/data/infodate/OneBox_NetInfo01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    uplinkMCS=$(grep 'uplinkMCS' /tmp/third_party/data/infodate/OneBox_NetInfo01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    downlinkMCS=$(grep 'downlinkMCS' /tmp/third_party/data/infodate/OneBox_NetInfo01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    downlinkBLER=$(grep 'downlinkBLER' /tmp/third_party/data/infodate/OneBox_NetInfo01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    DevTransPower=$(grep 'DevTransPower' /tmp/third_party/data/infodate/OneBox_NetInfo01 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    uplinkPeakRate=
    downlinkPeakRate=
    uplinkAverageRate=
    downlinkAverageRate=

    # printf "%d|%d|%d|%d|%d|%s|%.2f|%.2f|%.2f|%.2f\n"  \
    #         "$downlinkSINR" "$downlinkCQI" "$uplinkMCS" "$downlinkMCS" "$downlinkBLER" "$DevTransPower"  \
    #         "$uplinkPeakRate" "$downlinkPeakRate" "$uplinkAverageRate" "$downlinkAverageRate"
    echo -n "$downlinkSINR|$downlinkCQI|$uplinkMCS|$downlinkMCS|$downlinkBLER|$DevTransPower|"
    echo "$uplinkPeakRate|$downlinkPeakRate|$uplinkAverageRate|$downlinkAverageRate"

    exit 0
}

GetOneBoxNetInfo02()
{
    cellID=$(grep 'cellID' /tmp/third_party/data/infodate/OneBox_NetInfo02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    sliceID=
    pci=$(grep 'PCI' /tmp/third_party/data/infodate/OneBox_NetInfo02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    sysmode=$(grep 'sysmode' /tmp/third_party/data/infodate/OneBox_NetInfo02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    CellEARFCN=$(grep 'CellEARFCN' /tmp/third_party/data/infodate/OneBox_NetInfo02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    cellBandwidth=$(grep 'cellBandwidth' /tmp/third_party/data/infodate/OneBox_NetInfo02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    APN_DNN=$(grep 'APN_DNN' /tmp/third_party/data/infodate/OneBox_NetInfo02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')


    # printf "%ld|%ld|%ld|%s|%ld|%ld|%s\n"    \
    #         "$cellID" "$sliceID" "$pci" "$sysmode" \
    #         "$CellEARFCN" "$cellBandwidth" "$APN_DNN"
    echo "$cellID|$sliceID|$pci|$sysmode|$CellEARFCN|$cellBandwidth|$APN_DNN"
    
    exit 0
}

GetOneNETLBS()
{
    mnc=$(grep 'mnc' /tmp/third_party/data/infodate/OneNET_LBS | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    mcc=$(grep 'mcc' /tmp/third_party/data/infodate/OneNET_LBS | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    lac=$(grep 'lac' /tmp/third_party/data/infodate/OneNET_LBS | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    cid=$(grep 'cid' /tmp/third_party/data/infodate/OneNET_LBS | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    networkType=$(grep 'networkType' /tmp/third_party/data/infodate/OneNET_LBS | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    ss=$(grep 'ss' /tmp/third_party/data/infodate/OneNET_LBS | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    signalLength=$(grep 'signalLength' /tmp/third_party/data/infodate/OneNET_LBS | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    ta=$(grep 'ta' /tmp/third_party/data/infodate/OneNET_LBS | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    flag=$(grep 'flag' /tmp/third_party/data/infodate/OneNET_LBS | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')

    # printf "%d|%d|%d|%d|%d|%d|%d|%d|%d\n"   \
    #         "$mnc" "$mcc" "$lac" "$cid" "$networkType" \
    #         "$ss" "$signalLength" "$ta" "$flag"
    echo -n "1;"
    echo -n "$mnc|$mcc|$lac|$cid|$networkType|"
    echo "$ss|$signalLength|$ta|$flag"

    exit 0
}

GetOneBoxRSRP()
{
    cmcc=$(grep 'cmcc' /tmp/third_party/data/infodate/downlinkRSRP | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    cucc=$(grep 'cucc' /tmp/third_party/data/infodate/downlinkRSRP | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    ctcc=$(grep 'ctcc' /tmp/third_party/data/infodate/downlinkRSRP | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')

    echo "$cmcc|$cucc|$ctcc"

    exit 0
}

GetOneBoxRSSI()
{
    cmcc=$(grep 'cmcc' /tmp/third_party/data/infodate/downlinkRSSI | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    cucc=$(grep 'cucc' /tmp/third_party/data/infodate/downlinkRSSI | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    ctcc=$(grep 'ctcc' /tmp/third_party/data/infodate/downlinkRSSI | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')

    echo "$cmcc|$cucc|$ctcc"

    exit 0
}

GetOneBoxWanFlow()
{
    flow_type=$1    #rx tx
    get_type=$2     #0:start 1:period 2:once

    if [ "$flow_type" = "rx" ]; then
        curr_flow=$(grep "$moduleIntf" /proc/net/dev | awk '{print $2}')

        if [ -f "/tmp/wan_flow_rx" ]; then
            prev_flow=$(sed -n '1p' /tmp/wan_flow_rx | sed 's/\n//g')
            flow=$(sed -n '2p' /tmp/wan_flow_rx | sed 's/\n//g')

            if [ "$get_type" -eq 0 ]; then
                flow=$curr_flow
            else
                flow=$((flow + curr_flow - prev_flow))
            fi

            sed -i "1c $curr_flow" /tmp/wan_flow_rx
            if [ "$get_type" -eq 1 ]; then
                sed -i "2c 0" /tmp/wan_flow_rx
            else
                sed -i "2c $flow" /tmp/wan_flow_rx
            fi
        else
            echo "$curr_flow" > /tmp/wan_flow_rx
            echo "$curr_flow" >> /tmp/wan_flow_rx
        fi
    elif [ "$flow_type" = "tx" ]; then
        curr_flow=$(grep "$moduleIntf" /proc/net/dev | awk '{print $10}')

        if [ -f "/tmp/wan_flow_tx" ]; then
            prev_flow=$(sed -n '1p' /tmp/wan_flow_tx | sed 's/\n//g')
            flow=$(sed -n '2p' /tmp/wan_flow_tx | sed 's/\n//g')

            if [ "$get_type" -eq 0 ]; then
                flow=$curr_flow
            else
                flow=$((flow + curr_flow - prev_flow))
            fi

            sed -i "1c $curr_flow" /tmp/wan_flow_tx
            if [ "$get_type" -eq 1 ]; then
                sed -i "2c 0" /tmp/wan_flow_tx
            else
                sed -i "2c $flow" /tmp/wan_flow_tx
            fi
        else
            echo "$curr_flow" > /tmp/wan_flow_tx
            echo "$curr_flow" >> /tmp/wan_flow_tx
        fi
    fi

    echo "$flow"

    exit 0
}

GetOneBoxAccessDevice()
{
    subDevsNum=$(grep -r "br0" /proc/net/arp | wc -l)
    echo -n "$subDevsNum;"

    if [ "$subDevsNum" -gt 0 ]; then
        grep -r "br0" /proc/net/arp | while read -r subDev; do
            ip=$(echo "$subDev" | awk '{print $1}')
            mac=$(echo "$subDev" | awk '{print $4}')
            name=$(grep -i "$mac" /tmp/dnsmasq.leases | awk '{print $4}')

            flags=$(echo "$subDev" | awk '{print $3}')
            if [ "$flags" = "0x2" ]; then
                online=1
            elif [ "$flags" = "0x0" ]; then
                online=0
            fi

            wifi_24G_on=$(nvram get wl0_net_mode)
            wifi_58G_on=$(nvram get wl0_5G_net_mode)

            if [ -n "$wifi_24G_on" ] && [ "$wifi_24G_on" != "disabled" ]; then
                iwinfo_24G_exist=$(wlanconfig ath0 list sta | grep -i "$mac")
            fi

            if [ -n "$wifi_58G_on" ] && [ "$wifi_58G_on" != "disabled" ]; then
                iwinfo_58G_exist=$(wlanconfig ath1 list sta | grep -i "$mac")
            fi

            if [ -n "$iwinfo_24G_exist" ] || [ -n "$iwinfo_58G_exist" ]; then
                wirelessconnet=1
            else
                wirelessconnet=0
            fi

            uplinkRate=
            downlinkRate=
            uplink5minsum=
            downlink5minsum=


            echo -n "$wirelessconnet|$name|$online|$ip|$mac|"
            echo -n "$uplinkRate|$downlinkRate|$uplink5minsum|$downlink5minsum;"
        done
    fi

    # printf "\n"
    echo -e "\n"

    exit 0
}

GetOneBoxWifiInfo()
{
    if [ "$1" = "2.4G" ]; then
        wifiIntf=wl0
    elif [ "$1" = "5.8G" ]; then
        wifiIntf=wl0_5G
    else
        logger -t "$0" "input parameter error:$1"
        exit 1
    fi

    on=$(nvram get ${wifiIntf}_net_mode)
    broadcast=$(nvram get ${wifiIntf}_closed)
    ssid=$(nvram get ${wifiIntf}_ssid)
    password=$(nvram get ${wifiIntf}_wpa_psk)
    encryption=$(nvram get ${wifiIntf}_security_mode)
    algorithm=$(nvram get ${wifiIntf}_crypto)

    if [ "$on" = "disabled" ]; then
        on=2
    else
        on=1
    fi

    if [ "$broadcast" = "0" ]; then
        broadcast=1
    elif [ "$broadcast" = "1" ]; then
        broadcast=2
    fi

    if [ -n "$encryption" ]; then
        case $encryption in
            "psk" | "wpa") encryption="WPA";;
            "psk2" | "wpa2") encryption="WPA2";;
            "psk psk2" | "wpa wpa2") encryption="WPA2/WPA";;
            "psk3") encryption="WPA3";;
            "disabled") encryption="none";;
        esac
    fi

    if [ -n "$algorithm" ]; then
        case $algorithm in
            "tkip+aes") algorithm=1;;
            "tkip") algorithm=2;;
            "aes") algorithm=3;;
            "off") algorithm=0;;
        esac
    fi

    echo "$on|$broadcast|$ssid|$algorithm|$encryption|$password"

    exit 0
}

SetOneBoxWifiInfo()
{
    type=$(echo "$@" | awk -F ',' '{print $1}' | sed 's/,//g')
    on=$(echo "$@" | awk -F ',' '{print $2}' | sed 's/,//g')
    broadcast=$(echo "$@" | awk -F ',' '{print $3}' | sed 's/,//g')
    ssid=$(echo "$@" | awk -F ',' '{print $4}' | sed 's/,//g')
    algorithm=$(echo "$@" | awk -F ',' '{print $5}' | sed 's/,//g')
    encryption=$(echo "$@" | awk -F ',' '{print $6}' | sed 's/,//g')
    password=$(echo "$@" | awk -F ',' '{print $7}' | sed 's/,//g')

    if [ "$type" = "2.4G" ]; then
        wifiIntf=wl0
        netMode=mixed
    elif [ "$type" = "5.8G" ]; then
        wifiIntf=wl0_5G
        netMode=ac
    else
        logger -t "$0" "input parameter error: type($type)"
        exit 1
    fi

    if [ "$on" = "1" ]; then
        nvram set ${wifiIntf}_net_mode="$netMode"
    elif [ "$on" = "2" ]; then
        nvram set ${wifiIntf}_net_mode=disabled
    else
        logger -t "$0" "input parameter error: on($on)"
        exit 1
    fi

    if [ "$broadcast" = "1" ]; then
        nvram set ${wifiIntf}_closed=0
    elif [ "$broadcast" = "2" ]; then
        nvram set ${wifiIntf}_closed=1
    else
        logger -t "$0" "input parameter error: broadcast($broadcast)"
        exit 1
    fi

    if [ -n "$ssid" ]; then
        nvram set ${wifiIntf}_ssid="$ssid"
    else
        logger -t "$0" "input parameter error: ssid is null"
        exit 1
    fi

    if [ -n "$password" ]; then
        nvram set ${wifiIntf}_wpa_psk="$password"
    else
        nvram set ${wifiIntf}_wpa_psk=""
    fi

    if [ -n "$encryption" ] && [ -n "$algorithm" ]; then
        if [ "$algorithm" = "0" ] && [ "$encryption" != "none" ]; then
            logger -t "$0" "input parameter error: algorithm($algorithm) encryption($encryption)"
            exit 2
        fi

        if [ "$algorithm" != "0" ] && [ "$encryption" = "none" ]; then
            logger -t "$0" "input parameter error: algorithm($algorithm) encryption($encryption)"
            exit 2
        fi

        case "$encryption" in
            "none")
                nvram set ${wifiIntf}_security_mode="disabled"
                ;;
            "WPA")
                nvram set ${wifiIntf}_security_mode="psk"
                ;;
            "WPA2")
                nvram set ${wifiIntf}_security_mode="psk2"
                ;;
            "WPA2/WPA")
                nvram set ${wifiIntf}_security_mode="psk psk2"
                ;;
            "WPA3")
                nvram set ${wifiIntf}_security_mode="psk3"
                ;;
            *)
                logger -t "$0" "input parameter error: encryption($encryption)"
                exit 2
        esac

        if [ "$encryption" != "none" ]; then
            case "$algorithm" in
                1)
                    nvram set ${wifiIntf}_crypto=tkip+aes
                    ;;
                2)
                    nvram set ${wifiIntf}_crypto=tkip
                    ;;
                3)
                    nvram set ${wifiIntf}_crypto=aes
                    ;;
                *)
                    logger -t "$0" "input parameter error: algorithm($algorithm)"
                    exit 2
            esac
        fi
    fi

    # 设置默认值 #
    #nvram set ${wifi_intf}_mode=ap
    #nvram set ${wifi_intf}_channel=0
    #nvram set ${wifi_intf}_nbw=Auto

    # nvram commit

    # {
    #     sleep 3
    #     startservice configurewifi
    # } &

    exit 0
}

GetOneBoxBlackWhite()
{
    macfilter=$(nvram get macfilter_enable)

    if [ "$macfilter" = "0" ]; then
        BlackWhite=1
        mac_amount=0
    else
        BlackWhitePolicy=$(nvram get macfilter_policy)
        if [ "$BlackWhitePolicy" = "DROP" ]; then
            BlackWhite=2
        elif [ "$BlackWhitePolicy" = "ACCEPT" ]; then
            BlackWhite=3
        fi

        mac_amount=$(nvram get macfilter_amount)
        # mac_lists=$(nvram get macfilter_entries | awk -F '|' '{for (i=1; i<=NF; i++) {gsub(/^ +| +$/, "", $i); print $i}}')
        mac_lists=$(nvram get macfilter_entries | tr -s '\n' ' ' | awk -F '|' '{for (i=1; i<=NF; i++) {gsub(/^ +| +$/, "", $i);if (length($i) > 0) print $i}}')
    fi

    echo -n "$BlackWhite;$mac_amount;"

    if [ -n "$mac_lists" ]; then
        echo "$mac_lists" | while read -r mac; do
            enableRule=1

            echo -n "$mac,$enableRule;"
        done
    fi

    echo -e "\n"

    exit 0
}

SetOneBoxBlackWhite()
{
    BlackWhite="$1"
    shift 1
    mac_amount=$(echo "$@" | awk -F ',' '{print NF-1}')
    mac_lists=$(echo "$@" | sed -e 's/,$//' -e 's/,/ | /')

    if [ "$BlackWhite" = "1" ]; then
        nvram set macfilter_enable=0
    elif [ "$BlackWhite" = "2" ] && [ "$mac_amount" -gt 0 ]; then
        nvram set macfilter_enable=1
        nvram set macfilter_policy=DROP
    elif [ "$BlackWhite" = "3" ] && [ "$mac_amount" -gt 0 ]; then
        nvram set macfilter_enable=1
        nvram set macfilter_policy=ACCEPT
    else
        logger -t "$0" "input parameter error: BlackWhite($BlackWhite)"
        exit 1
    fi

    nvram set macfilter_amount="$mac_amount"
    nvram set macfilter_amount_temp="$mac_amount"
    nvram set macfilter_entries="$mac_lists"
    nvram set macfilter_entries_temp="$mac_lists"

    # nvram commit

    # {
    #     sleep 3

    #     startservice macfilter
    #     startservice wan_done
    # } &

    exit 0
}

GetOneBoxEnableLAN()
{
    enableLANChain=$(iptables -L -t mangle | grep 'Chain enableLAN')
    if [ -n "$enableLANChain" ]; then
        policy=$(iptables -t mangle -L enableLAN --line-numbers | awk 'NR==3 {print $2}')
        if [ "$policy" = "ACCEPT" ]; then
            enableLAN="true"
        elif [ "$policy" = "DROP" ]; then
            enableLAN="false"
        fi
    else
        enableLAN="true"
    fi

    echo "$enableLAN"

    exit 0
}

SetOneBoxEnableLAN()
{
    enableLANChain=$(iptables -L -t mangle | grep 'Chain enableLAN')
    if [ -z "$enableLANChain" ]; then
        iptables -t mangle -N enableLAN
        iptables -t mangle -I enableLAN -j ACCEPT
        iptables -t mangle -A FORWARD -j enableLAN

        ip6tables -t mangle -N enableLAN
        ip6tables -t mangle -I enableLAN -j ACCEPT
        ip6tables -t mangle -A FORWARD -j enableLAN
    fi

    if [ "$1" = "true" ]; then
        iptables -t mangle -R enableLAN 1 -j ACCEPT
        ip6tables -t mangle -R enableLAN 1 -j ACCEPT
    else
        iptables -t mangle -R enableLAN 1 -j DROP
        ip6tables -t mangle -R enableLAN 1 -j DROP
    fi

    exit 0
}

GetOneBoxOtaUpgrade()
{
    version=$(grep 'softwareVersion' /tmp/third_party/data/infodate/OneBox_Info02 | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/^[ ]*//g' -e 's/[ ]*$//g')
    module="default"

    # version="V1.2.2"
    # module="default"

    echo "$version|$module"
}

SetOneBoxOtaUpgrade()
{
    if [ -z "$1" ] || [ -z "$2" ]; then
        logger -t "$0" "Input parameter error: url($1), md5CheckSum($2)"
        exit 1
    fi

    url=$1
    md5Check=$2
    saveFile="/tmp/upgrade.bin"

    [ -n "$url" ] && ret=$(wget -O "$saveFile" "$url" -q 2>&1)
    if [ ! -f "$saveFile" ]; then
        logger -t "$0" "download firmware failed: $ret"
        exit 2
    fi

    [ -n "$md5Check" ] && ret=$(md5sum "$saveFile" | awk '{print $1}')
    if [ "$ret" != "$md5Check" ]; then
        logger -t "$0" "checkSum failed: checked($ret), needed($md5Check)"
        exit 3
    fi

    sleep 1

    ret=$(/usr/sbin/sysupgrade.sh "$saveFile" | grep 'Upgrade completed!')
    if [ -z "$ret" ]; then
        logger -t "$0" "upgrade failed: $ret"
        exit 1
    fi

    exit 0
}

SetOneBoxPing()
{
    type=$1
    cnt=$2
    timeOut=$3
    addr=$4

    if [ "$type" = "4" ]; then
        result=$(ping -c "$cnt" -W "$timeOut" "$addr" 2>&1)
    elif [ "$type" = "6" ]; then
        result=$(ping6 -c "$cnt" -W "$timeOut" "$addr" 2>&1)
    fi

    ret=$(echo "$result" | grep 'transmitted')
    if [ -z "$ret" ]; then
        logger -t "$0" "No transmitted"
        exit 1;
    fi

    toatl=$(echo "$result" | grep 'transmitted' | awk -F ',' '{print $1}' | awk '{print $1}')
    success=$(echo "$result" | grep 'transmitted' | awk -F ',' '{print $2}' | awk '{print $1}')
    failure=$((toatl - success))

    min=$(echo "$result" | grep 'min' | awk -F '=' '{print $2}' | sed 's/\s*ms$//' | awk -F '/' '{print $1}')
    avg=$(echo "$result" | grep 'max' | awk -F '=' '{print $2}' | sed 's/\s*ms$//' | awk -F '/' '{print $2}')
    max=$(echo "$result" | grep 'avg' | awk -F '=' '{print $2}' | sed 's/\s*ms$//' | awk -F '/' '{print $3}')

    [ -z "$min" ] && min=-1
    [ -z "$avg" ] && avg=-1
    [ -z "$max" ] && max=-1

    echo "$min|$max|$avg|$success|$failure"

    exit 0
}

SetOneBoxTracert()
{
    timeOut=$1
    maxHop=$2
    addr=$3

    result=$(traceroute -I -n -q 1 -w "$timeOut" -m "$maxHop" "$addr" 2>&1)

    ret=$(echo "$result" | grep 'hops max')
    if [ -z "$ret" ]; then
        logger -t "$0" "No hops max"
        exit 1;
    fi

    path=$(echo "$result" | tail -n +2)

    cnt=$(echo "$path" | wc -l)
    echo -n "$cnt;"

    echo "$path" | while read -r node; do
        addr=$(echo "$node" | awk '{print $2}')
        delay=$(echo "$node" | awk '{print $3}')

        [ -z "$delay" ] && delay="*"

        echo -n "$addr|$delay;"
    done

    echo -e "\n"

    exit 0
}


GetOneCyberConnPara()
{
    registerAddr=$(nvram get OneBox_register_addr | awk -F ':' '{print $1}' | sed 's/ //g')
    registerPort=$(nvram get OneBox_register_addr | awk -F ':' '{print $2}' | sed 's/ //g')
    connectAddr=$(nvram get OneBox_access_addr | awk -F ':' '{print $1}' | sed 's/ //g')
    connectPort=$(nvram get OneBox_access_addr | awk -F ':' '{print $2}' | sed 's/ //g')
    connectType=$(grep 'ConnectType' /tmp/third_party/data/app | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/ //g')
    reportPeriod=$(grep 'ReportPeriod' /tmp/third_party/data/app | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/ //g')
    reportEnable="$(grep 'RemoteManage' /tmp/third_party/data/app | awk -F ':' '{print $2}' | sed -e 's/\r//g' -e 's/ //g')"
    autoReg=1

    [ -z "$registerAddr" ] && registerAddr="www.open.onecyber.cn"
    [ -z "$registerPort" ] && registerPort=8128
    [ -z "$connectAddr" ] && connectAddr="www.onecyber.cn"
    [ -z "$connectPort" ] && connectPort=31080
    [ -z "$connectType" ] && connectType="mqtt"
    [ -z "$reportPeriod" ] && reportPeriod=5
    [ -z "$reportEnable" ] && reportEnable="on"
    [ -z "$autoReg" ] && autoReg=1  #1：5G快线模式  0：设备管理模式
    echo "$registerAddr|$registerPort|$connectAddr|$connectPort|$connectType|$reportPeriod|$reportEnable|$autoReg"

    exit 0
}

GetOneCyberMqttPara()
{
    product_id=$(nvram get OneCyberMqtt_product)
    device_id=$(nvram get OneCyberMqtt_device)
    access_key=$(nvram get OneCyberMqtt_access)

    echo "$product_id|$device_id|$access_key"

    exit 0
}

SetOneCyberMqttPara()
{
    product_id="$1"
    device_id="$2"
    access_key="$3"

    nvram set OneCyberMqtt_product "$product_id"
    nvram set OneCyberMqtt_device "$device_id"
    nvram set OneCyberMqtt_access "$access_key"
    nvram commit

    exit 0
}

GetOneCyberVersion()
{
    echo "$sdk_version"

    exit 0
}

GetOneCyberStatus()
{
    result=$(route | grep 'default')
    if [ -z "$result" ]; then
        status="网络不可达"
    else
        registerAddr=$(nvram get OneBox_register_addr)
        connectAddr=$(nvram get OneBox_access_addr)
        [ -z "$registerAddr" ] && registerAddr="www.open.onecyber.cn:8128"
        [ -z "$connectAddr" ] && connectAddr="www.onecyber.cn:31080"
        imei=$(awk '{print $0}' /tmp/module_platform/imei)

        result=$(curl --connect-timeout 3 -X POST -k --location "https://$registerAddr")
        if [ -z "$result" ]; then
            status="自动注册失败"
        else
            result=$(curl --connect-timeout 3 -X POST --location "http://$connectAddr")
            if [ -z "$result" ]; then
                status="MQTT连接失败"
            else
                # result=$(logread | grep 'onecyber' | tail -n 100 | grep 'keep alive ok')
                # if [ -z "$result" ]; then
                #     status="MQTT通讯失败"
                # else
                #     status="连接正常"
                # fi
                status="MQTT已连接"
            fi
        fi

        # log=$(logread | grep 'onecyber' | tail -n 100)
        # result=$(echo "$log" | grep 'keep alive ok')
        # if [ -n "$result" ]; then
        #     status="连接正常"
        # else
        #     result=$(echo "$log" | grep 'plat_conn_info failed')
        #     if [ -n "$result" ]; then
        #         status="自动注册失败"
        #     else
        #         result=$(echo "$log" | grep 'mqtt connect error')
        #         if [ -n "$result" ]; then
        #             status="MQTT连接失败"
        #         fi
        #     fi
        # fi
    fi

    echo "$status"
}

################################################################################
if [ $# = 0 ]; then
    logger -t "$0" "Need input parameters"
else
    if [ "$1" = "GetInfo01" ]; then
        GetOneBoxInfo01
    elif [ "$1" = "GetInfo02" ]; then
        GetOneBoxInfo02
    elif [ "$1" = "GetStatus" ]; then
        GetOneBoxStatus
    elif [ "$1" = "GetNetInfo01" ]; then
        GetOneBoxNetInfo01
    elif [ "$1" = "GetNetInfo02" ]; then
        GetOneBoxNetInfo02
    elif [ "$1" = "GetLBS" ]; then
        GetOneNETLBS
    elif [ "$1" = "GetRSRP" ]; then
        GetOneBoxRSRP
    elif [ "$1" = "GetRSSI" ]; then
        GetOneBoxRSSI
    elif [ "$1" = "GetWanFlow" ]; then
        shift 1
        GetOneBoxWanFlow "$@"
    elif [ "$1" = "GetAccessDev" ]; then
        GetOneBoxAccessDevice
    elif [ "$1" = "GetWifiInfo" ]; then
        shift 1
        GetOneBoxWifiInfo "$@"
    elif [ "$1" = "SetWifiInfo" ]; then
        shift 1
        SetOneBoxWifiInfo "$@"
    elif [ "$1" = "GetBlackWhite" ]; then
        GetOneBoxBlackWhite
    elif [ "$1" = "SetBlackWhite" ]; then
        shift 1
        SetOneBoxBlackWhite "$@"
    elif [ "$1" = "GetEnableLAN" ]; then
        GetOneBoxEnableLAN
    elif [ "$1" = "SetEnableLAN" ]; then
        shift 1
        SetOneBoxEnableLAN "$@"
    elif [ "$1" = "GetOtaUpgrade" ]; then
        GetOneBoxOtaUpgrade
    elif [ "$1" = "SetOtaUpgrade" ]; then
        shift 1
        SetOneBoxOtaUpgrade "$@"
    elif [ "$1" = "SetPing" ]; then
        shift 1
        SetOneBoxPing "$@"
    elif [ "$1" = "SetTracert" ]; then
        shift 1
        SetOneBoxTracert "$@"
    elif [ "$1" = "GetConnPara" ]; then
        GetOneCyberConnPara
    elif [ "$1" = "GetMqttPara" ]; then
        GetOneCyberMqttPara
    elif [ "$1" = "SetMqttPara" ]; then
        shift 1
        SetOneCyberMqttPara "$@"
    elif [ "$1" = "GetSdkVersion" ]; then
        GetOneCyberVersion
    elif [ "$1" = "GetSdkStatus" ]; then
        GetOneCyberStatus
    fi
fi
