## Makefile.am -- Process this file with automake to produce Makefile.in
## Copyright (C) 2012 SAMSUNG Electronics
##

MAINTAINERCLEANFILES	= Makefile.in
CLEANFILES		= *.bak

sclincdir = $(includedir)/scl
sclinc_HEADERS = ../scl/include/scl.h \
                 ../scl/include/sclui.h \
                 ../scl/include/sclcore.h \
				 ../scl/include/scltypes.h \
				 ../scl/include/sclconfig.h \
				 ../scl/include/sclstructs.h \
				 ../scl/include/scleventcallback.h

INCLUDES		= -I$(top_builddir) \
					-I$(top_srcdir) \
					-I$(top_srcdir)/include \
					-I$(top_srcdir)/src \
					-I$(top_srcdir)/scl \
					-I$(top_srcdir)/scl/include \
					-I$(top_srcdir)/xmlresource/include \
					-I$(top_srcdir)/binary_xmlresource/include \
					-I$(top_srcdir)/binary_xmlresource/include/interface \
					-I$(top_srcdir)/sclres \
					-I$(top_srcdir)/scl/gwes \
					-I$(top_srcdir)/scl/gwes/gtk \
					-I$(top_srcdir)/scl/gwes/win32 \
					-I$(top_srcdir)/scl/gwes/efl \
					-I$(top_srcdir)/res \
					-DPREFIX=\"@PREFIX_DIR@\" \
					-DLOG_TAG=\"SCL\"\
					-DDEFAULT_THEME=\"default\"\
					-DIMG_PATH_PREFIX=\"image\"\
					-DXML_PATH_PREFIX=\"layout\"\
					-D__EFL__

noinst_HEADERS		=

moduledir		= @PREFIX_DIR@/lib

module_LTLIBRARIES	= libscl.la

libscl_la_SOURCES	= ../sclres/sclres_manager.cpp \
                    ../sclres/sclres.cpp \
                    ../xmlresource/main_entry_parser.cpp \
                    ../xmlresource/input_mode_configure_parser.cpp \
                    ../xmlresource/layout_parser.cpp \
                    ../xmlresource/layout_parser_helper.cpp \
                    ../xmlresource/modifier_decoration_parser.cpp \
                    ../xmlresource/label_properties_parser.cpp \
                    ../xmlresource/default_configure_parser.cpp \
                    ../xmlresource/autopopup_configure_parser.cpp \
                    ../xmlresource/magnifier_configure_parser.cpp \
                    ../xmlresource/nine_patch_file_list_parser.cpp \
                    ../xmlresource/xmlresource.cpp \
                    ../xmlresource/xml_parser_utils.cpp \
    \
                    ../binary_xmlresource/string_bin_parser.cpp \
                    ../binary_xmlresource/metadata_bin_parser.cpp \
                    ../binary_xmlresource/input_mode_configure_bin_parser.cpp \
                    ../binary_xmlresource/layout_bin_parser.cpp \
                    ../binary_xmlresource/key_coordinate_frame_bin_parser.cpp \
                    ../binary_xmlresource/modifier_decoration_bin_parser.cpp \
                    ../binary_xmlresource/label_properties_bin_parser.cpp \
                    ../binary_xmlresource/default_configure_bin_parser.cpp \
                    ../binary_xmlresource/autopopup_configure_bin_parser.cpp \
                    ../binary_xmlresource/magnifier_configure_bin_parser.cpp \
                    ../binary_xmlresource/nine_patch_file_list_bin_parser.cpp \
                    ../binary_xmlresource/binary_xmlresource.cpp \
                    ../binary_xmlresource/file_storage.cpp \
    \
					../scl/sclerroradjustment.cpp \
					../scl/utils/win32/sclutils-win32.cpp \
					../scl/utils/linux/sclutils-linux.cpp \
					../scl/scldebug.cpp \
					../scl/sclutils.cpp \
					../scl/sclcontroller.cpp \
					../scl/sclgwes.cpp \
					../scl/sclevents.cpp \
					../scl/gwes/win32/sclgraphics-win32.cpp \
					../scl/gwes/efl/sclwindows-efl.cpp \
					../scl/gwes/efl/sclgraphics-efl.cpp \
					../scl/gwes/efl/sclevents-efl.cpp \
					../scl/gwes/win32/sclevents-win32.cpp \
					../scl/sclfeedback.cpp \
					../scl/scluibuilder.cpp \
					../scl/sclcoreimpl.cpp \
					../scl/sclcore.cpp \
					../scl/scluiimpl.cpp \
					../scl/sclui.cpp \
					../scl/scleffect.cpp \
					../scl/scleventhandler.cpp \
					../scl/sclwindows.cpp \
					../scl/sclgraphics.cpp \
					../scl/sclimageproxy.cpp \
					../scl/sclfontproxy.cpp \
					../scl/sclcontext.cpp \
					../scl/sclactionstate.cpp \
					../scl/sclresourcecache.cpp \
					../res/sclresource.cpp \
					../res/timer.cpp


libscl_la_CXXFLAGS = @ELM_CFLAGS@ @SLP_UTILX_CFLAGS@ @GLIB_CFLAGS@ @SVI_CFLAGS@ @DLOG_CFLAGS@ @XML_CFLAGS@ @ISF_CFLAGS@

libscl_la_LDFLAGS	= -avoid-version \
							-rpath $(moduledir) \
							-module

libscl_la_LIBADD	= \
							@ELM_LIBS@ \
							@SLP_UTILX_LIBS@ \
							@SVI_LIBS@ \
							@DLOG_LIBS@ \
							@XML_LIBS@ \
							@ISF_LIBS@

