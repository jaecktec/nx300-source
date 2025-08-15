#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ([2.67])
AC_INIT(xmltransfer, 0.1, yanjie.hu@samsung.com)
AM_INIT_AUTOMAKE(xmltransfer, 0.1)
AC_CONFIG_SRCDIR([config.h.in])
AC_CONFIG_HEADERS([config.h])

# Checks for programs.
AC_PROG_CXX
AC_PROG_CC

# Checks for libraries.

# Checks for header files.
AC_CHECK_HEADERS([stdlib.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_HEADER_STDBOOL

# Check elementary
PKG_CHECK_MODULES(ELM, [elementary >= 0.1.0.0])

# Checks for library functions.
PKG_CHECK_MODULES(XML, [libxml-2.0 >= 0])

# Check ecore_imf
PKG_CHECK_MODULES(IMF, [ecore-imf >= 0.0.0.1])
ise_moakey_korean="yes"
if test "x${ise_moakey_korean}" = "xyes"; then
AC_DEFINE(__ISE_MOAKEY_KOREAN,1,[Define this to enable ise-moakey-korean])
fi

ise_multilingual="no"
if test "x${ise_multilingual}" = "xyes"; then
AC_DEFINE(__ISE_MULTI,1,[Define this to enable ise-multilingual])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_UNITED_STATES,1,[Define this to enable English (US) language])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_UNITED_KINGDOM,1,[Define this to enable English (UK) language])
AC_DEFINE(INCLUDE_LANGUAGE_FRENCH_STANDARD,1,[Define this to enable French language])
AC_DEFINE(INCLUDE_LANGUAGE_GERMAN_STANDARD,1,[Define this to enable German language])
AC_DEFINE(INCLUDE_LANGUAGE_ITALIAN_STANDARD,1,[Define this to enable Italian language])
AC_DEFINE(INCLUDE_LANGUAGE_PORTUGUESE_STANDARD,1,[Define this to enable Portugese language])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH,1,[Define this to enable Spanish language])
AC_DEFINE(INCLUDE_LANGUAGE_RUSSIAN,1,[Define this to enable Russian language])
AC_DEFINE(INCLUDE_LANGUAGE_ARABIC,1,[Define this to enable Arabic language])
AC_DEFINE(INCLUDE_LANGUAGE_URDU,1,[Define this to enable Urdu language])
AC_DEFINE(INCLUDE_LANGUAGE_HEBREW,1,[Define this to enable Hebrew language])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_AUSTRALIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_CANADIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_NEW_ZEALAND,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_IRISH,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_SOUTH_AFRICA,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_JAMAICA,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_BELIZE,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_TRINIDAD,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_ZIMBABWE,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ENGLISH_PHILIPPINES,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_FRENCH_BELGIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_FRENCH_CANADIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_FRENCH_SWISS,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_FRENCH_LUXEMBOURG,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_FRENCH_MONACO,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_GERMAN_SWISS,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_GERMAN_AUSTRIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_GERMAN_LUXEMBOURG,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_GERMAN_LIECHTENSTEIN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ITALIAN_SWISS,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_PORTUGUESE_BRAZILIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_MEXICAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_GUATEMALA,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_COSTA_RICA,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_PANAMA,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_DOMINICAN_REPUBLIC,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_VENEZUELA,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_COLOMBIA,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_PERU,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_ARGENTINA,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_ECUADOR,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_CHILE,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_URUGUAY,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_PARAGUAY,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_BOLIVIA,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_EL_SALVADOR,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_HONDURAS,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_NICARAGUA,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SPANISH_PUERTO_RICO,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_BULGARIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_CATALAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_CZECH,1,[Define this to enable development checking])
#AC_DEFINE(INCLUDE_LANGUAGE_DANISH,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ESTONIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_FINNISH,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_GALICIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_GEORGIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_HUNGARIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_LATVIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_LITHUANIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_MALAY,1,[Define this to enable development checking])
#AC_DEFINE(INCLUDE_LANGUAGE_NORWEGIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_POLISH,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_ROMANIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SERBIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SLOVAK,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SLOVENIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_SWEDISH,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_UKRAINIAN,1,[Define this to enable development checking])
AC_DEFINE(INCLUDE_LANGUAGE_VIETNAMESE,1,[Define this to enable development checking])
fi

AC_CONFIG_FILES([Makefile
            src/Makefile])
AC_OUTPUT
