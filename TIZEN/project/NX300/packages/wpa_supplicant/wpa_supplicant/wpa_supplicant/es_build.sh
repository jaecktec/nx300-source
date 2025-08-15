#!/bin/sh

echo "cross compile"
make ARCH=arm CROSS_COMPILE=/opt/arm-2010q1/bin/arm-none-linux-gnueabi- -j16

