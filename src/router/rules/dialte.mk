dialte-clean:


dialte:


dialte-install:
	mkdir -p $(INSTALLDIR)/dialte/etc
	mkdir -p $(INSTALLDIR)/dialte/usr/sbin
	install -m 0755 dialte/default_apn.json  $(INSTALLDIR)/dialte/etc/default_apn.json
	install -m 0755 dialte/ltemanage  $(INSTALLDIR)/dialte/usr/sbin/ltemanage


