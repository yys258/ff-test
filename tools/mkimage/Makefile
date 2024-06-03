#
# (C) Copyright 2000-2003
# Wolfgang Denk, DENX Software Engineering, wd@denx.de.
#
# See file CREDITS for list of people who contributed to this
# project.
#
# This program is free software; you can redistribute it and/or
# modify it under the terms of the GNU General Public License as
# published by the Free Software Foundation; either version 2 of
# the License, or (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software
# Foundation, Inc., 59 Temple Place, Suite 330, Boston,
# MA 02111-1307 USA
#

include ../../src/router/.config
BINS	= mkimage
#
# Use native tools and options
#
CFLAGS     = -idirafter ./include -DTEXT_BASE= -DUSE_HOSTCC -O
ifeq ($(CONFIG_OneCommerce_FF62500000010E6F),y)
CFLAGS += -DHAVE_OneCommerce_FF62500000010E6F
endif
CC	   = gcc
STRIP	   = strip

all:	 $(BINS) 

mkimage:mkimage.o crc32.o
	$(CC) $(CFLAGS) $(HOST_LDFLAGS) -o $@ $^
	$(STRIP) $@

crc32.o: crc32.c	
	$(CC) $(CFLAGS) -c $<

mkimage.o: mkimage.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o mkimage

install:
	@true

