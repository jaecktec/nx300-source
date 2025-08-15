# - Try to find Tizen-Sensor
# Once done, this will define
#
#  Tizen-Sensor_FOUND - system has sensor
#  Tizen-Sensor_INCLUDE_DIRS - the sensor include directories
#  Tizen-Sensor_LIBRARIES - link these to use sensor

include(LibFindMacros)

# Use pkg-config to get hints about paths
libfind_pkg_check_modules(Tizen-Sensor_PKGCONF sensor)

# Include dir
find_path(Tizen-Sensor_INCLUDE_DIR
    NAMES sensor.h
    PATHS ${Tizen-Sensor_PKGCONF_INCLUDE_DIRS}
)

# Finally the library itself
find_library(Tizen-Sensor_LIBRARY
    NAMES sensor
    PATHS ${Tizen-Sensor_PKGCONF_LIBRARY_DIRS}
)

SET(Tizen-Sensor_LIBRARY
    ${Tizen-Sensor_LIBRARY}
)

# Set the include dir variables and the libraries and let libfind_process do the rest.
# NOTE: Singular variables for this library, plural for libraries this this lib depends on.
set(Tizen-Sensor_PROCESS_INCLUDES Tizen-Sensor_INCLUDE_DIR Tizen-Sensor_INCLUDE_DIRS)
set(Tizen-Sensor_PROCESS_LIBS Tizen-Sensor_LIBRARY Tizen-Sensor_LIBRARIES)
libfind_process(Tizen-Sensor)
