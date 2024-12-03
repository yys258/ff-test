ROOT_DIR := $(shell pwd)
OBJS_DIR := $(ROOT_DIR)/bin

SRC_DIR := $(ROOT_DIR)
SRC_DIR += $(ROOT_DIR)/data_collection
SRC_DIR += $(ROOT_DIR)/onecyber \
           $(ROOT_DIR)/onecyber/common \
           $(ROOT_DIR)/onecyber/thing_model \
           $(ROOT_DIR)/onecyber/platforms/linux \
           $(ROOT_DIR)/onecyber/protocols/mqtt/paho-mqtt \
           $(ROOT_DIR)/onecyber/utils \
           $(ROOT_DIR)/onecyber/security \
           $(ROOT_DIR)/onecyber/tools/cJSON \
           $(ROOT_DIR)/onecyber/tools/wolfssl/wolfssl-3.15.3/src \
           $(ROOT_DIR)/onecyber/tools/wolfssl/wolfssl-3.15.3/wolfcrypt/src
#DIRS = $(shell find $(SRC_DIR) -maxdepth 3 -type d)

SRCS = $(foreach dir, $(SRC_DIR), $(wildcard $(dir)/*.c))
OBJS = $(patsubst %.c, %.o, $(SRCS))

TARGET = $(OBJS_DIR)/onecyber_express

#******************************************************************************#
INCLUDE := -I$(ROOT_DIR)
INCLUDE += -I$(ROOT_DIR)/data_collection
INCLUDE += -I$(ROOT_DIR)/onecyber \
           -I$(ROOT_DIR)/onecyber/common \
           -I$(ROOT_DIR)/onecyber/thing_model \
           -I$(ROOT_DIR)/onecyber/utils \
           -I$(ROOT_DIR)/onecyber/protocols/mqtt \
           -I$(ROOT_DIR)/onecyber/security \
           -I$(ROOT_DIR)/onecyber/platforms/include \
           -I$(ROOT_DIR)/onecyber/tools/cJSON \
           -I$(ROOT_DIR)/onecyber/tools/wolfssl/port \
           -I$(ROOT_DIR)/onecyber/tools/wolfssl/wolfssl-3.15.3
LIBS += -ldl -lm -lpthread

# CC = gcc
CC = /home/zhangy/Workspace/SDK/GW/R10_JCG/staging_dir/toolchain-mipsel_24kec+dsp_gcc-4.8-linaro_uClibc-0.9.33.2/bin/mipsel-openwrt-linux-gcc
STRIP = /home/zhangy/Workspace/SDK/GW/R10_JCG/staging_dir/toolchain-mipsel_24kec+dsp_gcc-4.8-linaro_uClibc-0.9.33.2/bin/mipsel-openwrt-linux-strip

# CFLAGS += -c -Wall -g
CFLAGS += -c -Wall -Wno-pointer-sign -O2
CFLAGS += -std=gnu99 -DCONFIG_HAVE_STDINT=1 -DCONFIG_PLAT_ARCH_64BIT=0

#******************************************************************************#
all: $(TARGET)
	$(STRIP) $(TARGET)
	@echo Create $(TARGET) ok

$(TARGET): $(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS) $(LIBS)

$(OBJS): %.o : %.c
	$(CC) $(CFLAGS) $< -o $@ $(INCLUDE)


.PHONY: clean install
clean:
	@$(RM) $(OBJS)
	@echo Clean all...

install:
	@$(CP) $(ROOT_DIR)/onecyber_express_intf.sh $(OBJS_DIR)/onecyber_express_intf
	@echo Install ok
