AUTOMAKE_OPTIONS = foreign

bin_PROGRAMS=xml2binary
SUBDIRS = data

INCLUDES = \
        -I$(top_srcdir)/xml2binary/include \
        -I$(top_srcdir)/xmlresource/include \
        -I$(top_srcdir)/scl/include \
        -I$(top_srcdir)/res \
        -I$(top_srcdir)/sclres
xml2binary_SOURCES = \
                     $(top_srcdir)/xmlresource/autopopup_configure_parser.cpp \
                     $(top_srcdir)/xmlresource/default_configure_parser.cpp \
                     $(top_srcdir)/xmlresource/input_mode_configure_parser.cpp \
                     $(top_srcdir)/xmlresource/label_properties_parser.cpp \
                     $(top_srcdir)/xmlresource/layout_parser.cpp \
                     $(top_srcdir)/xmlresource/layout_parser_helper.cpp \
                     $(top_srcdir)/xmlresource/magnifier_configure_parser.cpp \
                     $(top_srcdir)/xmlresource/main_entry_parser.cpp \
                     $(top_srcdir)/xmlresource/modifier_decoration_parser.cpp \
                     $(top_srcdir)/xmlresource/nine_patch_file_list_parser.cpp \
                     $(top_srcdir)/xmlresource/xml_parser_utils.cpp \
                     $(top_srcdir)/xmlresource/xmlresource.cpp \
                     $(top_srcdir)/xml2binary/encode_metadata.cpp\
                     $(top_srcdir)/xml2binary/encode_input_mode_configure.cpp\
                     $(top_srcdir)/xml2binary/encode_layout.cpp\
                     $(top_srcdir)/xml2binary/encode_key_coordinate_frame.cpp\
                     $(top_srcdir)/xml2binary/encode_label_properties_frame.cpp\
                     $(top_srcdir)/xml2binary/encode_default_configure.cpp\
                     $(top_srcdir)/xml2binary/encode_autopopup_configure.cpp\
                     $(top_srcdir)/xml2binary/encode_magnifier_configure.cpp\
                     $(top_srcdir)/xml2binary/encode_modifier_decoration.cpp\
                     $(top_srcdir)/xml2binary/encode_nine_patch.cpp\
                     $(top_srcdir)/xml2binary/metadata_handler.cpp\
                     $(top_srcdir)/xml2binary/xml2dat.cpp \
                     $(top_srcdir)/sclres/sclres.cpp \
                     $(top_srcdir)/res/timer.cpp

AM_CXXFLAGS = @XML_CFLAGS@ @ELM_CFLAGS@
LIBS = @XML_LIBS@ @ELM_LIBS@
