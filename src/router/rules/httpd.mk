httpd: 
#	$(MAKE) -C httpd/axTLS
#	$(MAKE) www
	tar -zxvf $(TOP)/httpd/httpd.tar.gz -C $(TOP)/httpd
ifeq ($(CONFIG_TURKISH),y)
	$(MAKE) -j 4 -C httpd-tur
else
	$(MAKE) -j 4 -C httpd
endif
	rm -rf $(TOP)/httpd/*.o
httpd-clean:
	rm -rf $(TOP)/httpd/main.o
	rm -f $(TOP)/httpd/httpd
	echo "httpd clean"

	
httpd-install:
	mkdir -p $(INSTALLDIR)/httpd/etc
	mkdir -p $(INSTALLDIR)/httpd/user/sbin
	mkdir -p $(INSTALLDIR)/httpd/user/lib
#	mkdir -p $(INSTALLDIR)/httpd/www
#	install -m 0755 httpd/www  $(INSTALLDIR)/httpd/etc/www
#	install -m 0755 httpd/*.pem  $(INSTALLDIR)/httpd/etc/
	install -m 0755 httpd/httpd  $(INSTALLDIR)/httpd/usr/sbin/httpd
#	install -m 0755 httpd/validate.so  $(INSTALLDIR)/httpd/usr/lib/validate.so
#	install -m 0755 httpd/visuals.so  $(INSTALLDIR)/httpd/usr/lib/visuals.so
#	install -m 0755 httpd/Success_u_s.asp  $(INSTALLDIR)/httpd/www/

