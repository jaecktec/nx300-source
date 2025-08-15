# - Try to find MM-Player
# Once done, this will define
#
#  MM-Player_FOUND - system has libmm-player
#  MM-Player_INCLUDE_DIRS - the libmm-player include directories
#  MM-Player_LIBRARIES - link these to use libmm-player

include(LibFindMacros)

# Use pkg-config to get hints about paths
libfind_pkg_check_modules(MM-Player_PKGCONF mm-player)

# Include dir
find_path(MM-Player_INCLUDE_DIR
  NAMES mm_player.h
  PATHS ${MM-Player_PKGCONF_INCLUDE_DIRS}
  PATH_SUFFIXES mmf
)

# Finally the library itself
find_library(MM-Player_PLAYER_LIBRARY
  NAMES mmfplayer
  PATHS ${MM-Player_PKGCONF_LIBRARY_DIRS}
)

find_library(MM-Player_SESSION_LIBRARY
  NAMES mmfsession
  PATHS ${MM-Player_PKGCONF_LIBRARY_DIRS}
)

set(MM-Player_LIBRARY
  ${MM-Player_PLAYER_LIBRARY}
  ${MM-Player_SESSION_LIBRARY}
)

# Set the include dir variables and the libraries and let libfind_process do the rest.
# NOTE: Singular variables for this library, plural for libraries this this lib depends on.
set(MM-Player_PROCESS_INCLUDES MM-Player_INCLUDE_DIR MM-Player_INCLUDE_DIRS)
set(MM-Player_PROCESS_LIBS MM-Player_LIBRARY MM-Player_LIBRARIES)
libfind_process(MM-Player)
