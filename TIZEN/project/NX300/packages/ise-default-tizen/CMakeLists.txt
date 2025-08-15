CMAKE_MINIMUM_REQUIRED(VERSION 2.6)
PROJECT(ise-default-tizen CXX)

SET(SRCS
    src/main.cpp
    src/ise.cpp
    src/languages.cpp
    src/xt9.cpp
    src/config.cpp
    src/option.cpp
    src/sdk/sdk.cpp
    src/global/global.cpp
    src/korean/korean.cpp
    src/korean/hangul.cpp
    src/korean/MOAAutomata.cpp
    src/korean/kac/utility/kac-initdb.cpp
    src/korean/kac/kac-core.cpp
    src/korean/kac/datastore/kac-datastore-mgr.cpp
    src/korean/kac/datastore/datastore-file/kac-datastore-file.cpp
    src/korean/kac/datastore/datastore-sqlite3/kac-datastore-sqlite3.cpp
    src/korean/kac/keyboard/kac-keyboard.cpp
    src/korean/kac/keyboard/keyboard-cji/kac-keyboard-cji.cpp
    src/korean/kac/keyboard/kac-keyboard-mgr.cpp
    src/korean/kac/keyboard/keyboard-moa/kac-keyboard-moa.cpp
    src/korean/kac/keyboard/keyboard-qty/kac-keyboard-qty.cpp
)

SET(PACKAGE ${PROJECT_NAME})
SET(PKGNAME ${PACKAGE})
SET(PREFIX ${CMAKE_INSTALL_PREFIX})
SET(LIBDIR "${PREFIX}/lib/scim-1.0/1.4.0/Helper")
SET(RESDIR "${PREFIX}/share/isf/ise/ise-default-tizen/720x1280/default")

IF("${CMAKE_BUILD_TYPE}" STREQUAL "")
    SET(CMAKE_BUILD_TYPE "Release")
ENDIF()
MESSAGE(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

INCLUDE_DIRECTORIES(${CMAKE_SOURCE_DIR}/src/include
    ${CMAKE_SOURCE_DIR}/src )

INCLUDE(FindPkgConfig)
pkg_check_modules(pkgs REQUIRED
        elementary
        svi
        sensor
        dlog
        libscl
        ecore-imf
        isf
        )

FOREACH(flag ${pkgs_CFLAGS})
    SET(EXTRA_CFLAGS "${EXTRA_CFLAGS} ${flag}")
ENDFOREACH(flag)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${EXTRA_CFLAGS} -fpie -Wall")
#SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${EXTRA_CFLAGS} -finstrument-functions")
SET(CMAKE_CXX_FLAGS_DEBUG "-O0 -g")
SET(CMAKE_CXX_FLAGS_RELEASE "-O2 -g")

ADD_DEFINITIONS("-DPACKAGE=\"${PACKAGE}\"")
ADD_DEFINITIONS("-DPACKAGE_NAME=\"${PKGNAME}\"")

#ADD_EXECUTABLE(${PROJECT_NAME} ${SRCS})
ADD_LIBRARY(${PROJECT_NAME} SHARED ${SRCS})

TARGET_LINK_LIBRARIES(${PROJECT_NAME} ${pkgs_LDFLAGS})

set_target_properties(${PROJECT_NAME} PROPERTIES PREFIX "")
INSTALL(TARGETS ${PROJECT_NAME} DESTINATION ${LIBDIR})

INSTALL(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/data/pixmaps/default/sdk/
		DESTINATION ${RESDIR}/sdk/image)
INSTALL(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/data/pixmaps/default/global/
		DESTINATION ${RESDIR}/global/image)
INSTALL(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/data/pixmaps/default/korean/
		DESTINATION ${RESDIR}/korean/image)
INSTALL(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/data/layout/sdk/ DESTINATION
        ${RESDIR}/sdk FILES_MATCHING PATTERN "*.xml")
INSTALL(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/data/layout/global/ DESTINATION
        ${RESDIR}/global FILES_MATCHING PATTERN "*.xml")
INSTALL(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/data/layout/korean/ DESTINATION
        ${RESDIR}/korean FILES_MATCHING PATTERN "*.xml")

ADD_SUBDIRECTORY(po)
