# - Try to find MMUtil-Imgp
# Once done, this will define
#
#  MMUtil-Imgp_FOUND - system has mmutil-imgp
#  MMUtil-Imgp_INCLUDE_DIRS - the mmutil-imgp include directories
#  MMUtil-Imgp_LIBRARIES - link these to use mmutil-imgp

include(LibFindMacros)

# Use pkg-config to get hints about paths
libfind_pkg_check_modules(MMUtil-Imgp_PKGCONF mmutil-imgp)

# Include dir
find_path(MMUtil-Imgp_INCLUDE_DIR
  NAMES mm_util_imgp.h
  PATHS ${MMUtil-Imgp_PKGCONF_INCLUDE_DIRS}
  PATH_SUFFIXES mmf
)

# Finally the library itself
find_library(MMUtil-Imgp_LIBRARY
  NAMES mmutil_imgp
  PATHS ${MMUtil-Imgp_PKGCONF_LIBRARY_DIRS}
)

# Set the include dir variables and the libraries and let libfind_process do the rest.
# NOTE: Singular variables for this library, plural for libraries this this lib depends on.
set(MMUtil-Imgp_PROCESS_INCLUDES MMUtil-Imgp_INCLUDE_DIR MMUtil-Imgp_INCLUDE_DIRS)
set(MMUtil-Imgp_PROCESS_LIBS MMUtil-Imgp_LIBRARY MMUtil-Imgp_LIBRARIES)
libfind_process(MMUtil-Imgp)

