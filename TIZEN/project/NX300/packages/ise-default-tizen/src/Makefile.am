## Makefile.am -- Process this file with automake to produce Makefile.in
## Copyright (C) 2012 SAMSUNG Electronics
##

MAINTAINERCLEANFILES	= Makefile.in
CLEANFILES		= *.bak

INCLUDES		= -I$(top_builddir) \
					-I$(top_srcdir) \
					-I$(top_srcdir)/src/include \
					-I$(top_srcdir)/src \
					-I$(top_srcdir)/intl \
					-I@ISF_INCLUDEDIR@ \
					-DISF_ICONDIR=\"@ISF_ICONDIR@\" \
					-DISF_MOAKEY_DATADIR=\"@ISF_MOAKEY_DATADIR@\" \
					-DFACTORYFS=\"@FACTORYFS_DIR@\" \
					-DPREFIX=\"@PREFIX_DIR@\" \
					-DISE_NAME=\"@ISE_NAME@\" \
					-DDEFAULT_THEME=\"default\"\
					-DLOG_TAG=\"ISE\"\
					-D__EFL__
			  
noinst_HEADERS		=

moduledir		= @ISF_MODULEDIR@/Helper

module_LTLIBRARIES	= ise-default-tizen.la

ise_default_tizen_la_SOURCES	= \
    main.cpp \
    ise.cpp \
    languages.cpp \
    xt9.cpp \
    conf.cpp \
    option.cpp \
    sdk/sdk.cpp \
    global/global.cpp \
    korean/korean.cpp \
    korean/hangul.cpp \
    korean/MOAAutomata.cpp \
    korean/kac/utility/kac-initdb.cpp \
    korean/kac/kac-core.cpp \
    korean/kac/datastore/kac-datastore-mgr.cpp \
    korean/kac/datastore/datastore-file/kac-datastore-file.cpp \
    korean/kac/datastore/datastore-sqlite3/kac-datastore-sqlite3.cpp \
    korean/kac/keyboard/kac-keyboard.cpp \
    korean/kac/keyboard/keyboard-cji/kac-keyboard-cji.cpp \
    korean/kac/keyboard/kac-keyboard-mgr.cpp \
    korean/kac/keyboard/keyboard-moa/kac-keyboard-moa.cpp \
    korean/kac/keyboard/keyboard-qty/kac-keyboard-qty.cpp


ise_default_tizen_la_CXXFLAGS = @ELM_CFLAGS@ @IMF_CFLAGS@ @GLIB_CFLAGS@ @VCONF_CFLAGS@ @SVI_CFLAGS@ @SENSOR_CFLAGS@ @DLOG_CFLAGS@ @SCL_CFLAGS@

ise_default_tizen_la_LDFLAGS	= -avoid-version \
							-rpath $(moduledir) \
							-module 

ise_default_tizen_la_LIBADD	= \
							@ELM_LIBS@ \
							@IMF_LIBS@ \
							@VCONF_LIBS@ \
							@SVI_LIBS@ \
							@SENSOR_LIBS@ \
							@DLOG_LIBS@ \
                            @SCL_LIBS@
		
SETUP_MODULE = ise-default-tizen-setup.la

setupmoduledir           = @ISF_MODULEDIR@/SetupUI
setupmodule_LTLIBRARIES  = $(SETUP_MODULE)

ise_default_tizen_setup_la_SOURCES  = \
    setup_module.cpp \
    option.cpp \
    languages.cpp \
    conf.cpp \
    sdk/sdk_option.cpp \
    global/global_option.cpp \
    korean/korean_option.cpp

ise_default_tizen_setup_la_CXXFLAGS = @ELM_CFLAGS@ @IMF_CFLAGS@ @GLIB_CFLAGS@ @VCONF_CFLAGS@ @SVI_CFLAGS@ @SENSOR_CFLAGS@ @SCL_CFLAGS@

ise_default_tizen_setup_la_LDFLAGS  = -avoid-version \
							-rpath $(setupmoduledir) \
							-module \
							@LIBTOOL_EXPORT_OPTIONS@ \
							@LTLIBINTL@
									   
ise_default_tizen_setup_la_LIBADD  = \
							@ELM_LIBS@ \
							@IMF_LIBS@ \
							@VCONF_LIBS@ \
							@SVI_LIBS@ \
							@SENSOR_LIBS@ \
                            @SCL_LIBS@

