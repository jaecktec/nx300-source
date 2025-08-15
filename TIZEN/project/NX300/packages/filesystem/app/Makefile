#------------------------------------------------------------------------------
#   Make targets & sources
#------------------------------------------------------------------------------

FFS_SRCS	= exfat.c exfat_api.c exfat_blkdev.c exfat_cache.c exfat_data.c \
			  exfat_global.c exfat_nls.c exfat_oal.c exfat_upcase.c
MKFS_SRC	= mkfs.c
FSCK_SRC	= fsck.c
MKIMG_SRC	= mkimg.c

FFS_OBJS	= $(FFS_SRCS:.c=.o)
MKFS_OBJ	= $(MKFS_SRC:.c=.o)
FSCK_OBJ	= $(FSCK_SRC:.c=.o)
MKIMG_OBJ	= $(MKIMG_SRC:.c=.o)

MKFS_SRCS	= $(FFS_SRCS) $(MKFS_SRC)
FSCK_SRCS	= $(FFS_SRCS) $(FSCK_SRC)
MKIMG_SRCS	= $(FFS_SRCS) $(MKIMG_SRC)

MKFS_OBJS	= $(FFS_OBJS) $(MKFS_OBJ)
FSCK_OBJS	= $(FFS_OBJS) $(FSCK_OBJ)
MKIMG_OBJS	= $(FFS_OBJS) $(MKIMG_OBJ)

SRCS		= $(FFS_SRCS) $(MKFS_SRC) $(FSCK_SRC) $(MKIMG_SRC)
OBJS		= $(FFS_OBJS) $(MKFS_OBJ) $(FSCK_OBJ) $(MKIMG_OBJ)

MAKEFILE	= $./Makefile

#------------------------------------------------------------------------------
#   Make utilities
#------------------------------------------------------------------------------

MAKE	= make
#CC              = /home/nandan/arm-2010q1/bin/arm-none-linux-gnueabi-gcc
#LD              = /home/nandan/arm-2010q1/bin/arm-none-linux-gnueabi-ld
CC              = gcc
LD              = ld
AR		= /usr/bin/ar
RANLIB	= /usr/bin/ranlib
RM		= /bin/rm

#------------------------------------------------------------------------------
#   Make options
#------------------------------------------------------------------------------

CFLAGS		= -Wall -D_LARGEFILE64_SOURCE -D_FILE_OFFSET_BITS=64
LFLAGS		=
LIBS		=

#------------------------------------------------------------------------------
#   Make rulesets
#------------------------------------------------------------------------------

all: mkfs.exfat fsck.exfat mkimg.exfat

mkfs.exfat: $(MKFS_OBJS)
	$(CC) -o $@ $(LFLAGS) $(MKFS_OBJS) $(LIBS)

fsck.exfat: $(FSCK_OBJS)
	$(CC) -o $@ $(LFLAGS) $(FSCK_OBJS) $(LIBS)

mkimg.exfat: $(MKIMG_OBJS)
	$(CC) -o $@ $(LFLAGS) $(MKIMG_OBJS) $(LIBS)

$(FFS_OBJS): %.o: %.c
	$(CC) -c $(CFLAGS) $*.c

$(MKFS_OBJ): %.o: %.c
	$(CC) -c $(CFLAGS) $*.c

$(FSCK_OBJ): %.o: %.c
	$(CC) -c $(CFLAGS) $*.c

$(MKIMG_OBJ): %.o: %.c
	$(CC) -c $(CFLAGS) $*.c

clean::
	-$(RM) -f $(OBJS) mkfs.exfat fsck.exfat mkimg.exfat
		 

# DO NOT DELETE
