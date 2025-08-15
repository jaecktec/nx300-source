SET(MiniBrowser_DIR "${TOOLS_DIR}/MiniBrowser/efl")

SET(MiniBrowser_SOURCES
    ${MiniBrowser_DIR}/main.c
    ${MiniBrowser_DIR}/webview.c
)

IF (ENABLE_WK2_PROFILING)
    LIST(APPEND MiniBrowser_SOURCES
        ${MINIBROWSER_DIR}/fake_touch.c
        ${MINIBROWSER_DIR}/auto_load.c
    )
    LIST(APPEND MiniBrowser_LIBRARIES Xtst X11)
ENDIF ()


SET(MiniBrowser_INCLUDE_DIRECTORIES
    ${Cairo_INCLUDE_DIRS}
    ${ECORE_X_INCLUDE_DIRS}
    ${EDJE_INCLUDE_DIRS}
    ${EFLDEPS_INCLUDE_DIRS}
    ${EVAS_INCLUDE_DIRS}
    ${WEBKIT2_DIR}/UIProcess/API/efl
    ${WEBKIT2_DIR}
    ${DERIVED_SOURCES_WEBKIT2_DIR}/include
    ${CMAKE_SOURCE_DIR}/Source # SLP_DAILY_UPVERSIONING
)

IF (ENABLE_GLIB_SUPPORT)
    LIST(APPEND MiniBrowser_LIBRARIES
        ${Gdk_LIBRARIES}
        ${Glib_LIBRARIES}
        ${Gthread_LIBRARIES}
    )
ENDIF ()

SET(MiniBrowser_LINK_FLAGS
    ${ECORE_X_LDFLAGS}
    ${EDJE_LDFLAGS}
    ${EFLDEPS_LDFLAGS}
    ${EVAS_LDFLAGS}
)

IF (WTF_USE_SOUP)
    LIST(APPEND MiniBrowser_LIBRARIES ${LIBSOUP24_LIBRARIES})
    LIST(APPEND MiniBrowser_LINK_FLAGS ${LIBSOUP24_LDFLAGS})
ENDIF ()

IF (WTF_USE_CURL)
    LIST(APPEND MiniBrowser_LIBRARIES ${CURL_LIBRARIES})
    LIST(APPEND MiniBrowser_LINK_FLAGS ${CURL_LDFLAGS})
ENDIF ()

SET(MiniBrowser_LIBRARIES
    ${JavaScriptCore_LIBRARY_NAME}
    ${WebCore_LIBRARY_NAME}
    ${WebKit2_LIBRARY_NAME}
    ${Cairo_LIBRARIES}
    ${ECORE_X_LIBRARIES}
    ${EDJE_LIBRARIES}
    ${EFLDEPS_LIBRARIES}
    ${EVAS_LIBRARIES}
    ${LIBXML2_LIBRARIES}
    ${LIBXSLT_LIBRARIES}
    ${SQLITE_LIBRARIES}
)

ADD_CUSTOM_TARGET(forwarding-headerMiniBrowserEfl
    COMMAND ${PERL_EXECUTABLE} ${WEBKIT2_DIR}/Scripts/generate-forwarding-headers.pl ${MiniBrowser_DIR} ${DERIVED_SOURCES_WEBKIT2_DIR}/include efl
)

IF (WTF_USE_SOUP)
    ADD_CUSTOM_TARGET(forwarding-headerMiniBrowserSoup
        COMMAND ${PERL_EXECUTABLE} ${WEBKIT2_DIR}/Scripts/generate-forwarding-headers.pl ${MiniBrowser_DIR} ${DERIVED_SOURCES_WEBKIT2_DIR}/include soup
    )
ENDIF ()

INCLUDE_DIRECTORIES(${MiniBrowser_INCLUDE_DIRECTORIES})
ADD_EXECUTABLE(Programs/MiniBrowser ${MiniBrowser_SOURCES})
TARGET_LINK_LIBRARIES(Programs/MiniBrowser ${MiniBrowser_LIBRARIES})

ADD_DEPENDENCIES(Programs/MiniBrowser forwarding-headerMiniBrowserEfl)

IF (WTF_USE_SOUP)
    ADD_DEPENDENCIES(Programs/MiniBrowser forwarding-headerMiniBrowserSoup)
ENDIF ()

ADD_TARGET_PROPERTIES(Programs/MiniBrowser LINK_FLAGS "${MiniBrowser_LINK_FLAGS}")
SET_TARGET_PROPERTIES(Programs/MiniBrowser PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
