
include $(TOP)/.config

ifneq ($(wildcard $(SRCBASE)/cy_conf.mak),)
  include $(SRCBASE)/cy_conf.mak
endif

MODULE:=serial_app

clean:
	@true
all:
	@true

install:
	install -d $(INSTALLDIR)/etc
	install -d $(INSTALLDIR)/etc/config
	cp $(MODULE)* $(INSTALLDIR)/etc/config
ifeq ($(CONFIG_FIVE_SERIAL_SVR),y)
	mv $(INSTALLDIR)/etc/config/serial_app.webapp-five $(INSTALLDIR)/etc/config/serial_app.webapp
	mv $(INSTALLDIR)/etc/config/serial_app.nvramconfig-five $(INSTALLDIR)/etc/config/serial_app.nvramconfig

else ifeq ($(CONFIG_THREE_CENTER),y)
	mv $(INSTALLDIR)/etc/config/serial_app.webapp-3 $(INSTALLDIR)/etc/config/serial_app.webapp
	mv $(INSTALLDIR)/etc/config/serial_app.nvramconfig-five $(INSTALLDIR)/etc/config/serial_app.nvramconfig
else ifeq ($(CONFIG_FF6254100011129A),y)
	mv $(INSTALLDIR)/etc/config/serial_app.webapp-10 $(INSTALLDIR)/etc/config/serial_app.webapp
	mv $(INSTALLDIR)/etc/config/serial_app.nvramconfig-five $(INSTALLDIR)/etc/config/serial_app.nvramconfig
else ifeq ($(CONFIG_FF6251100086004A),y)
	mv $(INSTALLDIR)/etc/config/serial_app.webapp-8 $(INSTALLDIR)/etc/config/serial_app.webapp
	mv $(INSTALLDIR)/etc/config/serial_app.nvramconfig-8 $(INSTALLDIR)/etc/config/serial_app.nvramconfig
else ifeq ($(CONFIG_FF3720200421ESEJ),y)
	mv $(INSTALLDIR)/etc/config/serial_app.webapp_sim $(INSTALLDIR)/etc/config/serial_app.webapp
else
#	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp-five
#	rm -rf $(INSTALLDIR)/etc/config/serial_app.nvramconfig-five
	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp-3
	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp-10
	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp-8
	rm -rf $(INSTALLDIR)/etc/config/serial_app.nvramconfig-8
	rm -rf $(INSTALLDIR)/etc/config/serial_app.nvramconfig-six
endif
ifneq ($(CONFIG_FF78500000043BF6),y)
	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp2
	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp3
	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp4
endif
ifeq ($(CONFIG_SIX_SERIAL),y)
	mv $(INSTALLDIR)/etc/config/serial_app.webapp-six $(INSTALLDIR)/etc/config/serial_app.webapp
	mv $(INSTALLDIR)/etc/config/serial_app.nvramconfig-six $(INSTALLDIR)/etc/config/serial_app.nvramconfig
endif
	rm -rf $(INSTALLDIR)/etc/config/serial_app.nvramconfig-six
	rm -rf $(INSTALLDIR)/etc/config/serial_app.nvramconfig-8
	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp-five
	rm -rf $(INSTALLDIR)/etc/config/serial_app.nvramconfig-five
	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp-3
	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp-8
	rm -rf $(INSTALLDIR)/etc/config/serial_app.webapp-10
