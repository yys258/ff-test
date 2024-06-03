#!/bin/sh
fdisk /dev/mmcblk0 <<FORMAT
n
l
 
+$1
 
w
FORMAT

umount /dev/mmcblk0p$2

mkfs.ext4 -F /dev/mmcblk0p$2

mkdir -p $3

mount /dev/mmcblk0p$2 $3

