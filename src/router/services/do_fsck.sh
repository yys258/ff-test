#!/bin/sh

rmmod mtk_sd.ko
sleep 1

insmod jbd.ko
insmod jbd2.ko
insmod mbcache.ko
insmod ext4.ko
insmod ext3.ko
insmod mtk_sd.ko

sleep 3

umount -v /tmp/sda1
fsck.ext4 -p /dev/mmcblk0p1
