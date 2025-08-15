# Process this file with autoconf to produce a configure script.
AC_INIT(libscl, 0.0.1, dalton.lee@samsung.com)
AC_CONFIG_SRCDIR([libscl.pc.in])

GETTEXT_PACKAGE=libscl
AC_SUBST(GETTEXT_PACKAGE)
AC_DEFINE_UNQUOTED(GETTEXT_PACKAGE,"$GETTEXT_PACKAGE", [The gettext domain])

AC_CANONICAL_HOST

# Init automake stuff
AM_INIT_AUTOMAKE
AM_CONFIG_HEADER([config.h])

# Init gettext
ALL_LINGUAS="zh_CN zh_TW pa ja de fr it ko"
#AM_GNU_GETTEXT

AC_LIBTOOL_WIN32_DLL
AC_LIBTOOL_DLOPEN
AC_DISABLE_STATIC
AC_PROG_LIBTOOL

AC_SUBST(LIBTOOL_DEPS)

AC_PROG_CXX
AC_PROG_CC
AC_LANG(C++)

AC_C_CONST
AC_C_INLINE
AC_TYPE_SIZE_T

# Check elementary
PKG_CHECK_MODULES(ELM, [elementary >= 0.1.0.0])

# Check SLP-utilX library
PKG_CHECK_MODULES(SLP_UTILX, [utilX >= 0.0.0.1])

# Check glib library
PKG_CHECK_MODULES(GLIB, [glib-2.0 >= 0.0.0.1])

# Check SVI library
PKG_CHECK_MODULES(SVI, [svi >= 0])

# Check dlog library
PKG_CHECK_MODULES(DLOG, [dlog >= 0])

# Check isf library
PKG_CHECK_MODULES(ISF, [isf >= 0])

# Check libxml2 library
PKG_CHECK_MODULES(XML, [libxml-2.0 >= 0])

# Checks for header files.
AC_HEADER_STDC

# libtool option to control which symbols are exported
# right now, symbols starting with _ are not exported
LIBTOOL_EXPORT_OPTIONS='-export-symbols-regex "^[[^_]].*"'
AC_SUBST(LIBTOOL_EXPORT_OPTIONS)

# Check if we have gthread
#PKG_CHECK_MODULES(GTHREAD2,[gthread-2.0 >= 2.0.0],
#			[HAS_GTHREAD2=yes],
#			[HAS_GTHREAD2=no])

case $host_cpu in
  *arm* ) TARGET=ARM;;
      * ) TARGET=X86;;
esac
AM_CONDITIONAL(ARM, test x$TARGET = xARM)

# Extra args.
AC_ARG_ENABLE(debug,
	      [  --enable-debug            Turn on debugging],
       	      enable_debug=yes,
	      enable_debug=no)

if test "$enable_debug" = "yes"; then
  AC_DEFINE(ENABLE_DEBUG,1,[Define this to enable the debug facility])
  CFLAGS="$CFLAGS -g"
  CXXFLAGS="$CXXFLAGS -g"
fi

PREFIX_DIR="${PREFIX}"

AC_SUBST(PREFIX_DIR)

# Extra arg for autoscroll
#AC_ARG_ENABLE(autoscroll-check, [ --enable-autoscroll-check        Turn on autoscroll check], autoscroll_check=yes, autoscroll_check=no)
autoscroll_check="yes"
if test "x${autoscroll_check}" = "xyes"; then
	AC_DEFINE(HAVE_CONFORMANT_AUTOSCROLL,1,[Define this to enable autoscroll checking])
	echo "AUTOSCROLL is enabled!"
else
	echo "AUTOSCROLL is disabled!"
fi
AC_CONFIG_FILES([Makefile src/Makefile xml2binary/Makefile xml2binary/data/Makefile libscl.pc])
AC_OUTPUT
