ntpd-configure:
	cd ntpd && ./configure ac_cv_header_md5_h=no ac_cv_lib_rt_sched_setscheduler=no ac_cv_header_dns_sd_h=no hw_cv_func_snprintf_c99=yes hw_cv_func_vsnprintf_c99=yes --disable-all-clocks --enable-NMEA --without-ntpsnmpd  --without-lineeditlibs --enable-SHM --enable-ATOM --enable-LOCAL-CLOCK --disable-linuxcaps --disable-parse-clock --with-yielding-select=yes --without-crypto --host=$(ARCH)-linux CFLAGS="$(COPTS) -DNEED_PRINTF" --prefix=/usr CC=$(CC) LDFLAGS="-ffunction-sections -fdata-sections -Wl,--gc-sections -ldl -lpthread"

ntpd:
	make -j 4 -C ntpd

ntpd-clean:
	make -j 4 -C ntpd clean

ntpd-install:
	install -D ntpd/ntpd/ntpd $(INSTALLDIR)/ntpd/usr/sbin/ntpd
	install -D ntpd/ntpq/ntpq $(INSTALLDIR)/ntpd/usr/sbin/ntpq
#	make   -C ntpd install DESTDIR=$(INSTALLDIR)/ntpd
#	rm -rf $(INSTALLDIR)/ntpd/usr/bin/ntpdate
#	rm -rf $(INSTALLDIR)/ntpd/usr/bin/ntpdc
#	rm -rf $(INSTALLDIR)/ntpd/usr/bin/ntpq
#	rm -rf $(INSTALLDIR)/ntpd/usr/bin/ntp-keygen
#	rm -rf $(INSTALLDIR)/ntpd/usr/bin/sntp
	rm -rf $(INSTALLDIR)/ntpd/usr/man
	rm -rf $(INSTALLDIR)/ntpd/usr/lib

