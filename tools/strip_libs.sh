
export ARCH=$1
# strip executables
$HOSTTOOLS/sstrip $ARCH-uclibc/target/bin/*
$HOSTTOOLS/sstrip $ARCH-uclibc/target/sbin/rc
$HOSTTOOLS/sstrip $ARCH-uclibc/target/usr/sbin/*
$HOSTTOOLS/sstrip $ARCH-uclibc/target/usr/bin/*
$HOSTTOOLS/sstrip $ARCH-uclibc/target/sbin/*
# strip libraries
$HOSTTOOLS/sstrip $ARCH-uclibc/target/usr/lib/*
$HOSTTOOLS/sstrip $ARCH-uclibc/target/usr/lib/iptables/*
$HOSTTOOLS/sstrip $ARCH-uclibc/target/usr/lib/l2tp/*
$HOSTTOOLS/sstrip $ARCH-uclibc/target/usr/lib/ser/modules/*
$HOSTTOOLS/sstrip $ARCH-uclibc/target/usr/lib/openser/modules/*
$HOSTTOOLS/sstrip $ARCH-uclibc/target/usr/lib/asterisk/modules/*
$HOSTTOOLS/sstrip $ARCH-uclibc/target/usr/lib/l2tp/*
$HOSTTOOLS/sstrip $ARCH-uclibc/target/lib/*.so
$HOSTTOOLS/sstrip $ARCH-uclibc/target/lib/*.so.1
$HOSTTOOLS/sstrip $ARCH-uclibc/target/lib/*.so.0
$HOSTTOOLS/sstrip $ARCH-uclibc/target/lib/*.so.6
$HOSTTOOLS/sstrip $ARCH-uclibc/target/lib/*.so.29
