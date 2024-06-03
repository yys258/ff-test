CC := gcc
OBJECT := build_image build_image-7621 process_langfile strip write3 write4 sstrip 


include ../src/router/.config

ifeq ($(CONFIG_DUALIMG),y)
  CFLAGS += -DHAVE_DUALIMG
endif
ifeq ($(CONFIG_SMTGW),y)
	CFLAGS += -DHAVE_SMTGW
endif
ifeq ($(CONFIG_FFHTTPD),y)
	CFLAGS += -DHAVE_FFHTTPD
endif

ifeq ($(CONFIG_LORA_GW_LITENS_32M),y)
  CFLAGS += -DHAVE_LORA_GW_LITENS_32M
endif

ifeq ($(CONFIG_LORA_GW_PRIVATE),y)
  CFLAGS += -DHAVE_LORA_GW_PRIVATE
endif

ifeq ($(CONFIG_MTK7621),y)
  CFLAGS += -DHAVE_MTK7621
endif

all: jsformat squashfs squashfs4-2 mkimage webcomp $(OBJECT)
	echo Make hostTools Done!
jsformat:
	cd jsformat;$(MAKE)  jsformat
squashfs:
#	$(MAKE) -C squashfs
squashfs4-2:
	$(MAKE) -C squashfs4.2/squashfs-tools/
mkimage:
	cd mkimage;make clean;make

$(OBJECT):%:%.c
	$(CC) $(CFLAGS)  $< -o $@ 
webcomp:webcomp.c
	$(CC) -DUEMF -DWEBS -DLINUX $^ -o $@

clean:
	$(MAKE) -C squashfs clean
	$(MAKE) -C mkimage clean
	cd jsformat; rm -rf jsformat
	rm -rf $(OBJECT)
	rm -rf webcomp
	echo Clean Done!

.PHONY : clean jsformat squashfs squashfs4-2 mkimage
