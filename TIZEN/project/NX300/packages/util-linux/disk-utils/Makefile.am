include $(top_srcdir)/config/include-Makefile.am

utils_common = ../lib/blkdev.c
if LINUX
utils_common += ../lib/linux_version.c
endif

dist_man_MANS = mkswap.8 

sbin_PROGRAMS = mkswap
mkswap_SOURCES = mkswap.c $(utils_common) ../lib/wholedisk.c ../lib/pttype.c
mkswap_LDADD =
mkswap_CFLAGS =

if HAVE_UUID
if BUILD_LIBUUID
mkswap_LDADD += $(ul_libuuid_la)
mkswap_CFLAGS += -I$(ul_libuuid_srcdir)
else
mkswap_LDADD += $(UUID_LIBS)
mkswap_CFLAGS += $(UUID_CFLAGS)
endif
endif

if HAVE_SELINUX
mkswap_LDADD += -lselinux
endif

