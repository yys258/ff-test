
ser_app: 
	echo "ser_app"
ser_app-clean:
	echo "ser_app clean"
	
ser_app-install:
	mkdir -p $(INSTALLDIR)/ser_app/usr/sbin
	install -m 0755 ser_app/ser_app  $(INSTALLDIR)/ser_app/usr/sbin/ser_app 