# - Try to find CAPI
# Once done, this will define
#
#  CAPI_FOUND - system has capi-appfw-application
#  CAPI_INCLUDE_DIRS - the capi-appfw-application include directories
#  CAPI_LIBRARIES - link these to use capi-appfw-application

include(LibFindMacros)

# Use pkg-config to get hints about paths
libfind_pkg_check_modules(CAPI_PKGCONF capi-appfw-application)

# Include dir
find_path(CAPI_INCLUDE_DIR
  NAMES app.h
  PATHS ${CAPI_PKGCONF_INCLUDE_DIRS}
  PATH_SUFFIXES capi
)

# Finally the library itself
find_library(CAPI_LIBRARY
  NAMES capi-appfw-application
  PATHS ${CAPI_PKGCONF_LIBRARY_DIRS}
)

# Set the include dir variables and the libraries and let libfind_process do the rest.
# NOTE: Singular variables for this library, plural for libraries this this lib depends on.
set(CAPI_PROCESS_INCLUDES CAPI_INCLUDE_DIR CAPI_INCLUDE_DIRS)
set(CAPI_PROCESS_LIBS CAPI_LIBRARY CAPI_LIBRARIES)
libfind_process(CAPI)

