#
# Makefile for the linux exfat-filesystem routines.
#

obj-m += exfat_core.o exfat_fs.o
EXTRA_CFLAGS += -march=armv7-a

exfat_fs-y	:= exfat_super.o

exfat_core-y	:= exfat.o exfat_api.o exfat_blkdev.o exfat_cache.o \
			   exfat_data.o exfat_global.o exfat_nls.o exfat_oal.o exfat_upcase.o

#CC      := /home/nandan/arm-2010q1/bin/arm-none-linux-gnueabi-gcc
#LD      := /home/nandan/arm-2010q1/bin/arm-none-linux-gnueabi-ld

all:
	make -s -C ../../linux M=$(PWD) CC=gcc LD=ld modules

clean:
	make -s -C ../../linux M=$(PWD) clean

