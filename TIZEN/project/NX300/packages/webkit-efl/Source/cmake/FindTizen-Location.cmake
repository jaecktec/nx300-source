# - Try to find Tizen-Location
# Once done, this will define
#
#  Tizen-Location_FOUND - system has location
#  Tizen-Location_INCLUDE_DIRS - the location include directories
#  Tizen-Location_LIBRARIES - link these to use location

include(LibFindMacros)

# Use pkg-config to get hints about paths
libfind_pkg_check_modules(Tizen-Location_PKGCONF location)

# Include dir
find_path(Tizen-Location_INCLUDE_DIR
  NAMES location.h
  PATHS ${Tizen-Location_PKGCONF_INCLUDE_DIRS}
  PATH_SUFFIXES location
)

# Finally the library itself
find_library(Tizen-Location_LIBRARY
  NAMES SLP-location
  PATHS ${Tizen-Location_PKGCONF_LIBRARY_DIRS}
)

# Set the include dir variables and the libraries and let libfind_process do the rest.
# NOTE: Singular variables for this library, plural for libraries this this lib depends on.
set(Tizen-Location_PROCESS_INCLUDES Tizen-Location_INCLUDE_DIR Tizen-Location_INCLUDE_DIRS)
set(Tizen-Location_PROCESS_LIBS Tizen-Location_LIBRARY Tizen-Location_LIBRARIES)
libfind_process(Tizen-Location)
