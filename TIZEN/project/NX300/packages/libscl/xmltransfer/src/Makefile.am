MAINTAINERCLEANFILES	= Makefile.in
CLEANFILES		= *.bak

UTOMAKE_OPTIONS = foreign
bin_PROGRAMS = xmltransfer
INCLUDES= -I$(top_srcdir) \
    -I$(top_builddir) \
    -I$(top_srcdir)/include \
    -I$(top_srcdir)/include/ises \
    -I$(top_srcdir)/mcf \
    -I$(top_srcdir)/mcf/include \
    -I$(top_srcdir)/res/ \
    -I/usr/include/ecore-1 \
    -I/usr/include/eina-1 \
    -I/usr/include/eina-1/eina

xmltransfer_SOURCES = \
    $(top_srcdir)/res/mcfresource.cpp \
    main.cpp \
    trans_res.cpp \
    input_mode_configure_transfer.cpp \
    layout_transfer.cpp \
    label_properties_transfer.cpp \
    modifier_decoration_transfer.cpp

AM_CXXFLAGS = @XML_CFLAGS@ @ELM_CFLAGS@ @IMF_CFLAGS@
LIBS = @XML_LIBS@ @ELM_LIBS@ @IMF_LIBS@
