# - Try to find SSL
# Once done, this will define
#
#  SSL_FOUND
#  SSL_INCLUDE_DIRS
#  SSL_LIBRARIES

include(LibFindMacros)

# Use pkg-config to get hints about paths
libfind_pkg_check_modules(SSL_PKGCONF vconf)

# Include dir
find_path(SSL_INCLUDE_DIR
  NAMES openssl/ssl.h
  PATHS ${SSL_PKGCONF_INCLUDE_DIRS}
)

# Finally the library itself
find_library(SSL_LIBRARY
  NAMES ssl
  PATHS ${SSL_PKGCONF_LIBRARY_DIRS}
)

# Set the include dir variables and the libraries and let libfind_process do the rest.
# NOTE: Singular variables for this library, plural for libraries this this lib depends on.
set(SSL_PROCESS_INCLUDES SSL_INCLUDE_DIR SSL_INCLUDE_DIRS)
set(SSL_PROCESS_LIBS SSL_LIBRARY SSL_LIBRARIES)
libfind_process(SSL)

