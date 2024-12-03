cmake_minimum_required(VERSION 3.9)

project(onecyber_express C ASM)

set(TARGET ${CMAKE_PROJECT_NAME})
set(CMAKE_INSTALL_PREFIX ${CMAKE_SOURCE_DIR})

# set(CMAKE_C_COMPILER "gcc")

# For A04/A06/A07/B01
set(CMAKE_C_COMPILER "/home/zhangy/Workspace/WORK/Tools/gcc-5.2/bin/arm-openwrt-linux-gcc")
# For A08
# set(CMAKE_C_COMPILER "/home/zhangy/Workspace/WORK/Tools/gcc-5.4/bin/mipsel-openwrt-linux-gcc")
# For A51
# set(CMAKE_C_COMPILER "/home/zhangy/Workspace/WORK/Tools/gcc-4.9.2_0.9.33/bin/mipsel-buildroot-linux-uclibc-gcc")
# For A07(RK)
# set(CMAKE_C_COMPILER "/home/zhangy/Workspace/WORK/Tools/gcc-10.3/bin/aarch64-openwrt-linux-gcc")
# For R10
# set(CMAKE_C_COMPILER "/home/zhangy/Workspace/SDK/GW/R10_JCG/staging_dir/toolchain-mipsel_24kec+dsp_gcc-4.8-linaro_uClibc-0.9.33.2/bin/mipsel-openwrt-linux-gcc")

set(CMAKE_BUILD_TYPE "Release")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -s -O2")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=gnu99 -DCONFIG_HAVE_STDINT=1 -DCONFIG_PLAT_ARCH_64BIT=1")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wno-pointer-sign -g")
# set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall")

include_directories(
    .
    onecyber/
    onecyber/common
    onecyber/thing_model
    onecyber/utils
    onecyber/protocols/mqtt
    onecyber/security
    onecyber/platforms/include
    onecyber/tools/cJSON
    onecyber/tools/wolfssl/port
    onecyber/tools/wolfssl/wolfssl-3.15.3
    data_collection
)

file(GLOB src
    onecyber/*.c
    onecyber/common/*.c
    onecyber/thing_model/*.c
    onecyber/platforms/linux/*.c
    onecyber/protocols/mqtt/paho-mqtt/*.c
    onecyber/utils/*.c
    onecyber/security/*.c
    onecyber/tools/cJSON/cJSON.c
    onecyber/tools/wolfssl/wolfssl-3.15.3/src/*.c
    onecyber/tools/wolfssl/wolfssl-3.15.3/wolfcrypt/src/*.c
    data_collection/*.c
    main.c
)

add_executable(${TARGET} ${src})

target_link_libraries(${TARGET} pthread m dl)

# 安装可执行文件和脚本
install(TARGETS ${TARGET} RUNTIME DESTINATION bin)
install(PROGRAMS ${CMAKE_SOURCE_DIR}/onecyber_express_intf.sh DESTINATION bin RENAME onecyber_express_intf)
