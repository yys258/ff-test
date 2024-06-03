matrixssl:
ifeq ($(CONFIG_MEXICO_ONLINE_SERVICE),y)
	$(MAKE) -C matrixssl_new-3.8 all
else ifeq ($(CONFIG_DA_TANG_DIAN_XIN),y)
	$(MAKE) -C matrixssl_new all
else
	$(MAKE) -C matrixssl/src all
endif

matrixssl-install:
	echo "nischt"
ifeq ($(CONFIG_MEXICO_ONLINE_SERVICE),y)
	install -D matrixssl_new-3.8/matrixssl/libssl_s.a $(INSTALLDIR)/matrixssl/usr/lib/libssl_s.a
	install -D matrixssl_new-3.8/core/libcore_s.a $(INSTALLDIR)/matrixssl/usr/lib/libcore_s.a
	install -D matrixssl_new-3.8/crypto/libcrypt_s.a $(INSTALLDIR)/matrixssl/usr/lib/libcrypt_s.a
else ifeq ($(CONFIG_DA_TANG_DIAN_XIN),y)
	install -D matrixssl_new/libmatrixssl.so $(INSTALLDIR)/matrixssl/usr/lib/libmatrixssl.so
	install -D matrixssl_new/libmatrixssl.a $(INSTALLDIR)/matrixssl/usr/lib/libmatrixssl.a
endif
#	$(STRIP) $(INSTALLDIR)/matrixssl/usr/lib/libmatrixssl.so

matrixssl-clean:
ifeq ($(CONFIG_MEXICO_ONLINE_SERVICE),y)
	$(MAKE) -C matrixssl_new-3.8 clean
else ifeq ($(CONFIG_DA_TANG_DIAN_XIN),y)
	$(MAKE) -C matrixssl_new clean
else
	$(MAKE) -C matrixssl/src clean
endif

