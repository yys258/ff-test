#
# Toplevel Makefile for the BCM947xx Linux Router release
#
# Copyright 2001-2003, Broadcom Corporation
# All Rights Reserved.
#
# THIS SOFTWARE IS OFFERED "AS IS", AND BROADCOM GRANTS NO WARRANTIES OF ANY
# KIND, EXPRESS OR IMPLIED, BY STATUTE, COMMUNICATION OR OTHERWISE. BROADCOM
# SPECIFICALLY DISCLAIMS ANY IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS
# FOR A SPECIFIC PURPOSE OR NONINFRINGEMENT CONCERNING THIS SOFTWARE.
#
# $Id: Makefile,v 1.35 2004/02/16 03:55:59 honor Exp $
#

SRCBASE := $(shell pwd)
RELEASEDIR := $(shell (cd $(SRCBASE)/.. && pwd -P))
export PATH := $(RELEASEDIR)/tools:$(PATH)

all:
	$(MAKE) -C router $@
kernel:
	$(MAKE) -C router $@
install_ram:
	$(MAKE) -C router install 
	$(MAKE) -C router kernel BUILD_IMAGE=y

install: cytools  
	install -d $(RELEASEDIR)/image
	$(MAKE) -C router install
clean:
	$(MAKE) -C router $@
ifeq ($(COMIPILE_KERNEL), y)
	$(MAKE) -C linux/linux $@
endif
cytools:


%:
	$(MAKE) -C router $@

.PHONY: all clean distclean install
