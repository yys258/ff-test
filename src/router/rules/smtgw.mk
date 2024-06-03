smart_gateway-clean:
	echo "smart_gateway clean"

smart_gateway:
	echo "smart_gateway"


smart_gateway-install:
	mkdir -p $(INSTALLDIR)/smart_gateway/usr/sbin
	mkdir -p $(INSTALLDIR)/smart_gateway/usr/lib
	mkdir -p $(INSTALLDIR)/smart_gateway/lib
	install -m 0755 smart_gateway/smtgw  $(INSTALLDIR)/smart_gateway/usr/sbin/smtgw 
	install -m 0755 smart_gateway/smtgw_deamon  $(INSTALLDIR)/smart_gateway/usr/sbin/smtgw_deamon
	install -m 0755 smart_gateway/src/opc_ua/*.der $(INSTALLDIR)/smart_gateway/lib 
	install -m 0755 smart_gateway/gwlib/MTK7621/libsmtgw.so  $(INSTALLDIR)/smart_gateway/usr/lib
	install -m 0755 smart_gateway/xls_write  $(INSTALLDIR)/smart_gateway/usr/sbin
	install -m 0755 smart_gateway/xls_read  $(INSTALLDIR)/smart_gateway/usr/sbin 
	install -m 0755 /opt/4.9.2_0.9.33/mipsel-buildroot-linux-uclibc/sysroot/usr/lib/libstdc++.so.6  $(INSTALLDIR)/smart_gateway/usr/lib 
	install -m 0755 smart_gateway/libs/xls_libs_7621/libiconv.so.2  $(INSTALLDIR)/smart_gateway/usr/lib 
	install -D smart_gateway/src/config/ieccfg.webiecasp $(INSTALLDIR)/smart_gateway/etc/config/ieccfg.webiecasp
	install -D smart_gateway/src/config/plccfg.webplccfg $(INSTALLDIR)/smart_gateway/etc/config/plccfg.webplccfg
	install -D smart_gateway/src/config/dnp3_std.webdnp3asp $(INSTALLDIR)/smart_gateway/etc/config/dnp3.webdnp3asp
	install -D smart_gateway/src/config/mutlcent.webmultasp $(INSTALLDIR)/smart_gateway/etc/config/mutlcent.webmultasp
	install -D smart_gateway/src/config/ioctrl.webioasp $(INSTALLDIR)/smart_gateway/etc/config/ioctrl.webioasp
	install -D smart_gateway/src/config/smart_lightpole.weblightpoleasp $(INSTALLDIR)/smart_gateway/etc/config/smart_lightpole.weblightpoleasp
	install -m 0755 smart_gateway/libs/openssl111/libcrypto.so.1.1 $(INSTALLDIR)/smart_gateway/usr/lib
	install -m 0755 smart_gateway/libs/openssl111/libssl.so.1.1 $(INSTALLDIR)/smart_gateway/usr/lib