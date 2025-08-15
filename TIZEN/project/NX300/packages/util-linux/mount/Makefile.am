include $(top_srcdir)/config/include-Makefile.am

bin_PROGRAMS = 
sbin_PROGRAMS = swapon
dist_man_MANS = swapoff.8 swapon.8

# generic sources for all programs (mount, umount, losetup)
#srcs_common = sundries.c xmalloc.c ../lib/canonicalize.c sundries.h xmalloc.h rmd160.c

# generic flags for all programs (except losetup)
# -- note that pkg-config autoconf macros (pkg.m4) does not differentiate
#    between CFLAGS and CPPFLAGS, we follow this behaviour and use CFLAGS only.
ldadd_common =
ldadd_static =
cflags_common =

# generic libtool options for all static programs
ldflags_static ="-all-static"

swapon_SOURCES = swapon.c swap_constants.h ../lib/linux_version.c \
	../lib/blkdev.c ../lib/fsprobe.c ../lib/canonicalize.c
swapon_CFLAGS = $(cflags_common)
swapon_LDADD = $(ldadd_common)

if BUILD_LIBBLKID
ldadd_common += $(ul_libblkid_la)
ldadd_static += $(ul_libblkid_la)
cflags_common += -I$(ul_libblkid_srcdir)
else
ldadd_common += $(BLKID_LIBS)
ldadd_static += $(BLKID_LIBS_STATIC)
cflags_common += $(BLKID_CFLAGS)
endif

install-exec-hook:
	cd $(DESTDIR)$(sbindir) && ln -sf swapon swapoff
