#!/bin/sh
fdisk /dev/mmcblk0 <<FORMAT
d
$1
 
w
FORMAT

umount /dev/mmcblk0p$1

mkfs.ext4 -F /dev/mmcblk0p$1



