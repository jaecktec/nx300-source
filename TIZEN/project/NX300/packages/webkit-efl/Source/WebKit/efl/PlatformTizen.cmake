LIST(APPEND WebKit_INCLUDE_DIRECTORIES
    "${WEBCORE_DIR}/fileapi"
    "${WEBCORE_DIR}/html/parser"
    "${WEBCORE_DIR}/html/shadow"
    "${WEBCORE_DIR}/loader/appcache"
    "${WEBCORE_DIR}/platform/graphics/efl"
    "${WEBCORE_DIR}/platform/tizen"
    "${WEBCORE_DIR}/xml"
    "${JAVASCRIPTCORE_DIR}/wtf/text"
    ${DERIVED_SOURCES_DIR}
    ${Media-Utils_INCLUDE_DIRS}
    ${VConf_INCLUDE_DIRS}
    ${ELEMENTARY_INCLUDE_DIRS}
)

LIST(APPEND WebKit_SOURCES
    efl/WebCoreSupport/ContextMenuClientEfl.cpp
    efl/WebCoreSupport/InspectorServerEfl.cpp

    efl/ewk/ewk_cache.cpp
    efl/ewk/ewk_policy_decision.cpp
    efl/ewk/ewk_recording_surface_set.cpp
    efl/ewk/ewk_viewport_attributes.cpp
    efl/ewk/ewk_navigation.cpp
)

LIST(APPEND WebKit_LIBRARIES
    ${GLES20_LIBRARIES}
    ${Media-Utils_LIBRARIES}
    ${VConf_LIBRARIES}
    ${ELEMENTARY_LIBRARIES}
)

LIST(APPEND EWebKit_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/efl/ewk/ewk_cache.h
    ${CMAKE_CURRENT_SOURCE_DIR}/efl/ewk/ewk_geolocation.h
)

IF (ENABLE_TIZEN_WEB_AUDIO)
    LIST(APPEND WebKit_INCLUDE_DIRECTORIES
        "${WEBCORE_DIR}/platform/audio"
        "${WEBCORE_DIR}/webaudio"
    )
ENDIF ()

IF (ENABLE_TIZEN_MEDIA_STREAM)
    LIST(APPEND WebKit_INCLUDE_DIRECTORIES
        "${WEBCORE_DIR}/mediastream"
        "${WEBCORE_DIR}/platform/mediastream"
    )
    LIST(APPEND WebKit_SOURCES
        efl/WebCoreSupport/UserMediaClientEfl.cpp
    )
ENDIF ()

IF (ENABLE_DEVICE_ORIENTATION)
    LIST(APPEND WebKit_INCLUDE_DIRECTORIES ${Tizen-Sensor_INCLUDE_DIRS})
    LIST(APPEND WebKit_LIBRARIES ${Tizen-Sensor_LIBRARIES})
ENDIF ()

IF (ENABLE_GEOLOCATION)
    LIST(APPEND WebKit_SOURCES
        efl/ewk/ewk_geolocation.cpp
    )
ENDIF ()

IF (WTF_USE_SOUP)
    LIST(APPEND WebKit_SOURCES
        efl/ewk/ewk_cache_soup.cpp
    )
ENDIF ()

IF (WTF_USE_SKIA)
    LIST(APPEND WebKit_INCLUDE_DIRECTORIES
        "${WEBCORE_DIR}/platform/graphics/skia"
        "${WEBCORE_DIR}/platform/graphics/skia/ext"
        ${Skia_INCLUDE_DIRS}
        ${Harfbuzz_INCLUDE_DIRS}
    )
ENDIF ()
