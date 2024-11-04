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

mkfs.ext4 -F /dev/mmcblk0

fdisk /dev/mmcblk0 <<FORMAT
d
d
n 
p
1

 
w
FORMAT

mkfs.ext4 -F /dev/mmcblk0p1
exit $?
