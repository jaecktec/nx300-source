# - Try to find MM-Camcorder
# Once done, this will define
#
#  MM-Camcorder_FOUND - system has libmm-camcorder
#  MM-Camcorder_INCLUDE_DIRS - the libmm-camcorder include directories
#  MM-Camcorder_LIBRARIES - link these to use libmm-camcorder

include(LibFindMacros)

# Use pkg-config to get hints about paths
libfind_pkg_check_modules(MM-Camcorder_PKGCONF mm-camcorder)

# Include dir
find_path(MM-Camcorder_INCLUDE_DIR
  NAMES mm_camcorder.h
  PATHS ${MM-Camcorder_PKGCONF_INCLUDE_DIRS}
  PATH_SUFFIXES mmf
)

# Finally the library itself
find_library(MM-Camcorder_LIBRARY
  NAMES mmfcamcorder
  PATHS ${MM-Camcorder_PKGCONF_LIBRARY_DIRS}
)

# Set the include dir variables and the libraries and let libfind_process do the rest.
# NOTE: Singular variables for this library, plural for libraries this this lib depends on.
set(MM-Camcorder_PROCESS_INCLUDES MM-Camcorder_INCLUDE_DIR MM-Camcorder_INCLUDE_DIRS)
set(MM-Camcorder_PROCESS_LIBS MM-Camcorder_LIBRARY MM-Camcorder_LIBRARIES)
libfind_process(MM-Camcorder)

