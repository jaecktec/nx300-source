AC_PREREQ(2.52)

AC_INIT([alsa-scenario-scn-data-0-codec], [1.0])
AM_INIT_AUTOMAKE([-Wall -Werror foreign])
AC_CONFIG_HEADERS([config.h:config.hin])

AC_CONFIG_MACRO_DIR([m4])

# Checks for programs.
PLATFORM_INIT

AC_ARG_ENABLE(aquila, AC_HELP_STRING([--enable-aquila], [using enable-aquila]),
	[
	 case "${enableval}" in
	  yes) IS_AQUILA=yes ;;
	  no)  IS_AQUILA=no ;;
	  *)   AC_MSG_ERROR(bad value ${enableval} for --enable-aquila) ;;
	 esac
	],
	[IS_AQUILA=yes])
AM_CONDITIONAL([IS_AQUILA], [test "x$IS_AQUILA" = "xyes"])

AC_ARG_ENABLE(sdk, AC_HELP_STRING([--enable-sdk], [sdk build]),
	[
	 case "${enableval}" in
	  yes) IS_SDK=yes ;;
	  no)  IS_SDK=no ;;
	  *)   AC_MSG_ERROR(bad value ${enableval} for --enable-sdk) ;;
	 esac
	],
	[IS_SDK=no])
AM_CONDITIONAL([IS_SDK], [test "x$IS_SDK" = "xyes"])

# Checks for libraries.
#PKG_CHECK_MODULES(ASCN, libascenario)

AC_CONFIG_FILES([
Makefile
files/Makefile
files/default/Makefile
files/wm8994/Makefile
files/mc1n2/Makefile
files/levante/Makefile
files/twl6040/Makefile
files/brcm/Makefile
files/wm1811/Makefile
files/msm/Makefile
files/msm7x27/Makefile
])
AC_OUTPUT
