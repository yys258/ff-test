obj-$(CONFIG_HTTPD) += httpd
obj-$(CONFIG_RC) += rc services 
obj-$(CONFIG_WWW) += www
obj-$(CONFIG_GPS_APP) += gps_app
obj-$(CONFIG_NETWORK_APP) += network_app
obj-$(CONFIG_SER_APP) += ser_app
obj-$(CONFIG_STATUS_MANAGE) += status_manage

obj-configure := $(foreach obj,$(obj-y) $(obj-n),$(obj)-configure)
obj-checkout := $(foreach obj,$(obj-y) $(obj-n),$(obj)-checkout)
obj-update := $(foreach obj,$(obj-y) $(obj-n),$(obj)-update)

all:

configs-checkout:
	rm -rf $(TOP)/private
	svn co svn://svn.dd-wrt.com/private $(TOP)/private
	$(TOP)/private/symlinks.sh $(TOP)
		

configs-update:
#	svn commit -m "automatic repository sync" $(LINUXDIR)
	svn update $(LINUXDIR)
	svn update $(TOP)/private
	$(TOP)/private/symlinks.sh $(TOP)

configs-clean:
	@true

configs-install:
	@true

configs:
	@true
