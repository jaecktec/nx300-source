LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    "${JAVASCRIPTCORE_DIR}/wtf/efl"

    "${WEBCORE_DIR}/platform/tizen/"
    "${WEBCORE_DIR}/plugins/slp/"
    "${WEBCORE_DIR}/plugins/tizen/"
)

LIST(APPEND WebCore_SOURCES
    platform/efl/PlatformTouchEventEfl.cpp
    platform/efl/PlatformTouchPointEfl.cpp

    platform/tizen/Reader.cpp
    platform/tizen/SmartFocus.cpp
    platform/tizen/SmartSelection.cpp    # TIZEN_DAILY_UPVERSIONING

    plugins/PluginPackage.cpp
)

IF (ENABLE_NETSCAPE_PLUGIN_API)
    LIST(APPEND WebCore_SOURCES
        plugins/efl/X11Window.cpp
        plugins/efl/X11EmbedContainer.cpp
    )
ELSE ()
    # Remove XP_UNIX macro when netscape plugin api is off.
    # This is because of redefinition of determineQuirks function
    # in PluginPackage.cpp and PluginPackageNone.cpp with disabled NETSCAPE_PLUGIN_API macro.
    # XP_UNIX is added to definitions in OptionsCommon.cmake which is included by top level CMakeLists.txt file
    # Qt port uses its own building system, and enables XP_UNIX only when NETSCAPE_PLUGIN_API is on
    # Gtk port can't be build without npapi support from script
    REMOVE_DEFINITIONS(-DXP_UNIX)
ENDIF ()

IF (ENABLE_DEVICE_ORIENTATION)
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES ${Tizen-Sensor_INCLUDE_DIRS})
    LIST(APPEND WebCore_SOURCES
        platform/tizen/SensorEventProvider.cpp
        platform/tizen/SensorItem.cpp
        platform/tizen/SensorManager.cpp
    )
    LIST(APPEND WebCore_LIBRARIES ${Tizen-Sensor_LIBRARIES})
ENDIF ()

IF (WTF_USE_TEXTURE_MAPPER)
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
        "${WEBCORE_DIR}/platform/graphics/opengl"
        "${WEBCORE_DIR}/platform/graphics/texmap"
    )
    LIST(APPEND WebCore_SOURCES
        platform/graphics/texmap/TextureMapperGL.cpp
        platform/graphics/texmap/TextureMapperShaderManager.cpp
        platform/graphics/texmap/GraphicsLayerTextureMapper.cpp
        platform/graphics/texmap/LayerTransform.cpp
        platform/graphics/texmap/TextureMapper.cpp
        platform/graphics/texmap/TextureMapperAnimation.cpp
        platform/graphics/texmap/TextureMapperBackingStore.cpp
        platform/graphics/texmap/TextureMapperImageBuffer.cpp
        platform/graphics/texmap/TextureMapperLayer.cpp
    )
ENDIF ()

IF (WTF_USE_FREETYPE)
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
        ${Pango_INCLUDE_DIRS}
    )
    LIST(REMOVE_ITEM WebCore_SOURCES
        platform/graphics/efl/FontEfl.cpp
    )
    LIST(APPEND WebCore_SOURCES
        platform/graphics/pango/FontPango.cpp
        platform/graphics/pango/PangoUtilities.cpp
    )
    LIST(APPEND WebCore_LIBRARIES
        ${Pango_LIBRARY}
        ${Pango_Cairo_LIBRARY}
    )
ENDIF ()

IF (WTF_USE_LEVELDB)
    LIST(APPEND WebCore_LIBRARIES
        ${LevelDB_LIBRARIES}
        ${LevelDB-MemEnv_LIBRARIES}
    )
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
        ${LevelDB_INCLUDE_DIRS}
        ${LevelDB-MemEnv_INCLUDE_DIRS}
    )
ENDIF ()

IF (WTF_USE_SKIA)
    LIST(REMOVE_ITEM WebCore_SOURCES platform/graphics/efl/FontEfl.cpp)
ENDIF ()

IF (ENABLE_WEBKIT2)
    LIST(APPEND WebCore_SOURCES
        platform/graphics/efl/SharedPixmapEfl.cpp
    )
    LIST(APPEND WebCore_LIBRARIES
        ${ZLIB_LIBRARIES}
        ${Pango_Ft2_LIBRARY}
    )
ELSE ()
    LIST(APPEND EWebCore_HEADERS
      "${CMAKE_CURRENT_SOURCE_DIR}/plugins/npapi.h"
      "${CMAKE_CURRENT_SOURCE_DIR}/plugins/npfunctions.h"
      "${CMAKE_CURRENT_SOURCE_DIR}/plugins/npruntime.h"
      "${CMAKE_CURRENT_SOURCE_DIR}/plugins/nptypes.h"
      "${CMAKE_CURRENT_SOURCE_DIR}/plugins/slp/slp_npapi.h"
      "${CMAKE_CURRENT_SOURCE_DIR}/plugins/tizen/tizen_npapi.h"
    )
    INSTALL(FILES ${EWebCore_HEADERS}
        DESTINATION include/${WebKit_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR})
ENDIF ()

IF (ENABLE_TIZEN_PROFILE)
    LIST(APPEND WebCore_SOURCES platform/tizen/TizenProfiler.cpp)
ENDIF ()
