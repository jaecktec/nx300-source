ADD_DEFINITIONS(-DWTF_USE_CROSS_PLATFORM_CONTEXT_MENUS=0)
ADD_DEFINITIONS(-DENABLE_CONTEXT_MENUS=1)

LIST(APPEND WebKit2_SOURCES
    PluginProcess/PluginCreationParameters.cpp

    PluginProcess/efl/PluginControllerProxyEfl.cpp
    PluginProcess/efl/PluginProcessEfl.cpp

    Shared/API/c/cairo/WKImageCairo.cpp

    Shared/API/c/efl/WKURLRequestEfl.cpp
    Shared/API/c/efl/WKURLResponseEfl.cpp

    Shared/efl/WebURLRequestEfl.cpp
    Shared/efl/WebURLResponseEfl.cpp

    UIProcess/API/efl/GestureClient.cpp
    UIProcess/API/efl/GestureProcessor.cpp
    UIProcess/API/efl/ewk_util.cpp

    UIProcess/API/efl/editor/TextSelection.cpp
    UIProcess/API/efl/editor/TextSelectionHandle.cpp
    UIProcess/API/efl/editor/TextSelectionMagnifier.cpp

    UIProcess/API/efl/tizen/modal_util.c

    UIProcess/API/C/efl/WKIconDatabaseEfl.cpp
    UIProcess/API/C/efl/WKPreferencesEfl.cpp

    UIProcess/API/C/efl/tizen/WKContextTizen.cpp
    UIProcess/API/C/efl/tizen/WKPageTizen.cpp

    UIProcess/efl/LayerTreeHostProxyEfl.cpp
    UIProcess/efl/MainFrameScrollbarEfl.cpp
    UIProcess/efl/TiledDrawingAreaProxyEfl.cpp
    UIProcess/efl/WebContextMenuProxyEfl.cpp
    UIProcess/efl/WebErrorPageEfl.cpp
    UIProcess/efl/WebFullScreenManagerProxyEfl.cpp
    UIProcess/efl/WebPopupMenuProxyEfl.cpp
    UIProcess/efl/WebTizenClient.cpp

    WebProcess/efl/WebAuthDialogEfl.cpp

    WebProcess/FullScreen/efl/WebFullScreenManagerEfl.cpp

    WebProcess/InjectedBundle/InjectedBundlePageFullScreenClient.cpp

    WebProcess/Plugins/Netscape/x11/NetscapePluginX11.cpp

    WebProcess/Plugins/Netscape/efl/PluginProxyEfl.cpp

    WebProcess/WebPage/efl/LayerTreeHostEfl.cpp
    WebProcess/WebPage/efl/TiledBackingStoreRemoteTileEfl.cpp
    WebProcess/WebPage/efl/TilePoolEfl.cpp

    WebProcess/WebPage/cairo/RecordingSurfaceSetCairo.cpp

    Shared/Plugins/Netscape/x11/NetscapePluginModuleX11.cpp

    Shared/efl/RssItemEfl.cpp
)

LIST(APPEND WebKit2_INCLUDE_DIRECTORIES
    ${WEBCORE_DIR}/platform/graphics/efl
    ${WEBCORE_DIR}/platform/tizen
    ${WEBCORE_DIR}/plugins/tizen
    ${WEBKIT2_DIR}/UIProcess/API/C/efl/tizen
    ${WEBKIT2_DIR}/UIProcess/API/efl/editor
    ${WEBKIT2_DIR}/UIProcess/API/efl/tizen
    ${WEBKIT2_DIR}/UIProcess/efl
    ${WEBKIT2_DIR}/Shared/API/c/cairo
    ${WEBKIT2_DIR}/Shared/API/c/efl

    ${ELEMENTARY_INCLUDE_DIRS}
    ${GLES_INCLUDE_DIRS} #FIXME
)

LIST(APPEND WebKit2_LIBRARIES
    ${ELEMENTARY_LIBRARIES}
    ${GLES20_LIBRARIES} #FIXME
)

IF (ENABLE_TOUCH_EVENTS)
    LIST(APPEND WebKit2_SOURCES
        Shared/efl/NativeWebTouchEventEfl.cpp
    )
ENDIF ()

IF (ENABLE_VIDEO)
    LIST(APPEND WebKit2_INCLUDE_DIRECTORIES
        "${WEBCORE_DIR}/platform/graphics/gstreamer"
    )
ENDIF ()

IF (ENABLE_TIZEN_MM_PLAYER)
    LIST(APPEND WebKit2_INCLUDE_DIRECTORIES
        ${ELEMENTARY_INCLUDE_DIRS}
        ${MM-Player_INCLUDE_DIRS}
        ${VConf_INCLUDE_DIRS}
    )
    LIST(APPEND WebKit2_LIBRARIES
        ${ELEMENTARY_LIBRARIES}
        ${MM-Player_LIBRARIES}
        ${VConf_LIBRARIES}
     )
ENDIF()

IF (WTF_USE_TEXTURE_MAPPER)
    LIST(APPEND WebKit2_SOURCES
        UIProcess/efl/LayerBackingStore.cpp
    )
ENDIF ()

IF (ENABLE_PLUGIN_PROCESS)
    ADD_DEFINITIONS(-DENABLE_PLUGIN_PROCESS=1)

SET (PluginProcess_NAME Programs/PluginProcess)

LIST (APPEND PluginProcess_INCLUDE_DIRECTORIES
    ${WEBKIT2_DIR}
    "${WEBKIT2_DIR}/PluginProcess"
    "${WEBKIT2_DIR}/PluginProcess/efl"
    ${DERIVED_SOURCES_WEBKIT2_DIR}
)

INCLUDE_DIRECTORIES(${PluginProcess_INCLUDE_DIRECTORIES})

LIST (APPEND plugin_process_built_sources
    ${DERIVED_SOURCES_WEBKIT2_DIR}/NPObjectMessageReceiverMessageReceiver.cpp
    ${DERIVED_SOURCES_WEBKIT2_DIR}/NPObjectMessageReceiverMessages.h
    ${DERIVED_SOURCES_WEBKIT2_DIR}/PluginControllerProxyMessageReceiver.cpp
    ${DERIVED_SOURCES_WEBKIT2_DIR}/PluginControllerProxyMessages.h
    ${DERIVED_SOURCES_WEBKIT2_DIR}/PluginProcessMessageReceiver.cpp
    ${DERIVED_SOURCES_WEBKIT2_DIR}/PluginProcessMessages.h
    ${DERIVED_SOURCES_WEBKIT2_DIR}/WebProcessConnectionMessageReceiver.cpp
    ${DERIVED_SOURCES_WEBKIT2_DIR}/WebProcessConnectionMessages.h
)

LIST (APPEND PluginProcess_SOURCES
    ${plugin_process_built_sources}
    ${WEBKIT2_DIR}/Platform/CoreIPC/ArgumentCoder.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/ArgumentCoders.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/ArgumentCoders.cpp
    ${WEBKIT2_DIR}/Platform/CoreIPC/ArgumentDecoder.cpp
    ${WEBKIT2_DIR}/Platform/CoreIPC/ArgumentDecoder.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/ArgumentEncoder.cpp
    ${WEBKIT2_DIR}/Platform/CoreIPC/ArgumentEncoder.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/Arguments.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/Attachment.cpp
    ${WEBKIT2_DIR}/Platform/CoreIPC/Attachment.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/BinarySemaphore.cpp
    ${WEBKIT2_DIR}/Platform/CoreIPC/BinarySemaphore.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/Connection.cpp
    ${WEBKIT2_DIR}/Platform/CoreIPC/Connection.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/CoreIPCMessageKinds.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/DataReference.cpp
    ${WEBKIT2_DIR}/Platform/CoreIPC/DataReference.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/HandleMessage.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/MessageID.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/MessageSender.h
    ${WEBKIT2_DIR}/Platform/CoreIPC/unix/AttachmentUnix.cpp
    ${WEBKIT2_DIR}/Platform/CoreIPC/unix/ConnectionUnix.cpp
    ${WEBKIT2_DIR}/Platform/Module.cpp
    ${WEBKIT2_DIR}/Platform/Module.h
    ${WEBKIT2_DIR}/Platform/WorkQueue.cpp
    ${WEBKIT2_DIR}/Platform/WorkQueue.h
    ${WEBKIT2_DIR}/Platform/SharedMemory.h
    ${WEBKIT2_DIR}/Platform/efl/ModuleEfl.cpp
    ${WEBKIT2_DIR}/Platform/efl/WorkQueueEfl.cpp
    ${WEBKIT2_DIR}/Platform/unix/SharedMemoryUnix.cpp
    ${WEBKIT2_DIR}/PluginProcess/PluginControllerProxy.cpp
    ${WEBKIT2_DIR}/PluginProcess/PluginControllerProxy.h
    ${WEBKIT2_DIR}/PluginProcess/PluginCreationParameters.cpp
    ${WEBKIT2_DIR}/PluginProcess/PluginCreationParameters.h
    ${WEBKIT2_DIR}/PluginProcess/PluginProcess.cpp
    ${WEBKIT2_DIR}/PluginProcess/PluginProcess.h
    ${WEBKIT2_DIR}/PluginProcess/PluginProcessMain.h
    ${WEBKIT2_DIR}/PluginProcess/WebProcessConnection.cpp
    ${WEBKIT2_DIR}/PluginProcess/WebProcessConnection.h
    ${WEBKIT2_DIR}/Shared/Plugins/PluginProcessCreationParameters.cpp
    ${WEBKIT2_DIR}/Shared/Plugins/PluginProcessCreationParameters.h
    ${WEBKIT2_DIR}/PluginProcess/efl/PluginControllerProxyEfl.cpp
    ${WEBKIT2_DIR}/PluginProcess/efl/PluginProcessEfl.cpp
    ${WEBKIT2_DIR}/PluginProcess/efl/PluginProcessMainEfl.h
    ${WEBKIT2_DIR}/PluginProcess/efl/PluginProcessMainEfl.cpp
    ${WEBKIT2_DIR}/Shared/ChildProcess.cpp
    ${WEBKIT2_DIR}/Shared/ChildProcess.h
    ${WEBKIT2_DIR}/Shared/Plugins/NPIdentifierData.cpp
    ${WEBKIT2_DIR}/Shared/Plugins/NPIdentifierData.h
    ${WEBKIT2_DIR}/Shared/Plugins/NPObjectMessageReceiver.cpp
    ${WEBKIT2_DIR}/Shared/Plugins/NPObjectMessageReceiver.h
    ${WEBKIT2_DIR}/Shared/Plugins/NPObjectProxy.cpp
    ${WEBKIT2_DIR}/Shared/Plugins/NPObjectProxy.h
    ${WEBKIT2_DIR}/Shared/Plugins/NPRemoteObjectMap.cpp
    ${WEBKIT2_DIR}/Shared/Plugins/NPRemoteObjectMap.h
    ${WEBKIT2_DIR}/Shared/Plugins/NPVariantData.cpp
    ${WEBKIT2_DIR}/Shared/Plugins/NPVariantData.h
    ${WEBKIT2_DIR}/Shared/Plugins/Netscape/NetscapePluginModule.cpp
    ${WEBKIT2_DIR}/Shared/Plugins/Netscape/NetscapePluginModule.h
    ${WEBKIT2_DIR}/Shared/Plugins/Netscape/x11/NetscapePluginModuleX11.cpp
    ${WEBKIT2_DIR}/Shared/ShareableBitmap.cpp
    ${WEBKIT2_DIR}/Shared/ShareableBitmap.h
    ${WEBKIT2_DIR}/Shared/WebCoreArgumentCoders.cpp
    ${WEBKIT2_DIR}/Shared/WebCoreArgumentCoders.h
    ${WEBKIT2_DIR}/Shared/WebEvent.cpp
    ${WEBKIT2_DIR}/Shared/WebEvent.h
    ${WEBKIT2_DIR}/Shared/WebKeyboardEvent.cpp
    ${WEBKIT2_DIR}/Shared/WebMouseEvent.cpp
    ${WEBKIT2_DIR}/Shared/WebPlatformTouchPoint.cpp
    ${WEBKIT2_DIR}/Shared/WebWheelEvent.cpp
    ${WEBKIT2_DIR}/Shared/efl/WebCoreArgumentCodersEfl.cpp
    ${WEBKIT2_DIR}/Shared/efl/NativeWebKeyboardEventEfl.cpp
    ${WEBKIT2_DIR}/Shared/efl/NativeWebWheelEventEfl.cpp
    ${WEBKIT2_DIR}/Shared/efl/NativeWebMouseEventEfl.cpp
    ${WEBKIT2_DIR}/Shared/efl/RssItemEfl.cpp
    ${WEBKIT2_DIR}/Shared/efl/WebEventFactory.cpp
    ${WEBKIT2_DIR}/Shared/cairo/ShareableBitmapCairo.cpp
    ${WEBKIT2_DIR}/WebProcess/Plugins/Plugin.cpp
    ${WEBKIT2_DIR}/WebProcess/Plugins/Plugin.h
    ${WEBKIT2_DIR}/WebProcess/Plugins/Netscape/NPRuntimeUtilities.cpp
    ${WEBKIT2_DIR}/WebProcess/Plugins/Netscape/NPRuntimeUtilities.h
    ${WEBKIT2_DIR}/WebProcess/Plugins/Netscape/NetscapeBrowserFuncs.cpp
    ${WEBKIT2_DIR}/WebProcess/Plugins/Netscape/NetscapeBrowserFuncs.h
    ${WEBKIT2_DIR}/WebProcess/Plugins/Netscape/NetscapePlugin.cpp
    ${WEBKIT2_DIR}/WebProcess/Plugins/Netscape/NetscapePlugin.h
    ${WEBKIT2_DIR}/WebProcess/Plugins/Netscape/NetscapePluginStream.cpp
    ${WEBKIT2_DIR}/WebProcess/Plugins/Netscape/NetscapePluginStream.h
    ${WEBKIT2_DIR}/WebProcess/Plugins/Netscape/x11/NetscapePluginX11.cpp
    ${WEBKIT2_DIR}/efl/PluginMainEfl.cpp
)

#Need to contribute
IF (ENABLE_TOUCH_EVENTS)
    LIST (APPEND PluginProcess_SOURCES
        Shared/WebTouchEvent.cpp
        Shared/efl/NativeWebTouchEventEfl.cpp
    )
ENDIF ()

FIND_PACKAGE (X11 REQUIRED)

SET(PluginProcess_LIBRARIES
     ${WebKit2_LIBRARY_NAME}
     ${X11_LIBRARIES}
)

ADD_EXECUTABLE(${PluginProcess_NAME} ${PluginProcess_SOURCES})
TARGET_LINK_LIBRARIES(${PluginProcess_NAME} ${PluginProcess_LIBRARIES})
SET_TARGET_PROPERTIES(${PluginProcess_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
INSTALL(TARGETS ${PluginProcess_NAME} DESTINATION bin)

ENDIF () # ENABLE_PLUGIN_PROCESS

SET(THEME_DIR ${CMAKE_BINARY_DIR}/theme)
SET(CONTROL_THEME ${THEME_DIR}/control.edj)

FILE(MAKE_DIRECTORY ${THEME_DIR})
ADD_CUSTOM_COMMAND(
    OUTPUT ${CONTROL_THEME}
    COMMAND ${EDJE_CC_EXECUTABLE} -id ${WEBKIT2_DIR}/UIProcess/API/efl/tizen/images ${WEBKIT2_DIR}/UIProcess/API/efl/tizen/control.edc ${CONTROL_THEME}
    DEPENDS
        ${WEBKIT2_DIR}/UIProcess/API/efl/tizen/control.edc
)
LIST(APPEND WebKit2_SOURCES ${CONTROL_THEME})
ADD_DEFINITIONS("-DEDJE_DIR=\"${CMAKE_INSTALL_PREFIX}/share/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/themes\"")

CONFIGURE_FILE(
    efl/ewebkit2.pc.in
    ${CMAKE_BINARY_DIR}/WebKit2/efl/ewebkit2.pc
    @ONLY)
INSTALL(FILES ${CMAKE_BINARY_DIR}/WebKit2/efl/ewebkit2.pc
    DESTINATION lib/pkgconfig)

FILE(GLOB Shared_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/Shared/API/c/*.h")
LIST(APPEND Shared_API_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/Shared/API/c/cairo/WKImageCairo.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Shared/API/c/efl/WKURLRequestEfl.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Shared/API/c/efl/WKURLResponseEfl.h"
)
FILE(GLOB UIProcess_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/UIProcess/API/C/*.h")
LIST(APPEND UIProcess_API_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/UIProcess/API/efl/ewk_view.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/UIProcess/API/efl/WKView.h"

    "${CMAKE_CURRENT_SOURCE_DIR}/UIProcess/API/C/efl/WKIconDatabaseEfl.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/UIProcess/API/C/efl/WKPreferencesEfl.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/UIProcess/API/C/efl/tizen/WKContextTizen.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/UIProcess/API/C/efl/tizen/WKPageTizen.h"
)

INSTALL(FILES ${Shared_API_HEADERS}
    DESTINATION include/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/WebKit2)
INSTALL(FILES ${UIProcess_API_HEADERS}
    DESTINATION include/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/WebKit2)

INSTALL(FILES ${WebKit2_THEME}
        DESTINATION share/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/themes)

INSTALL(FILES ${CONTROL_THEME}
    DESTINATION share/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/themes)
FILE(GLOB InjectedBundle_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/WebProcess/InjectedBundle/API/c/*.h")
INSTALL(FILES ${InjectedBundle_API_HEADERS}
    DESTINATION include/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/WebKit2)

ADD_DEFINITIONS("-DWEBKIT_TEXT_DIR=\"${CMAKE_INSTALL_PREFIX}/share/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/locale\"")
ADD_DEFINITIONS("-DWEBKIT_HTML_DIR=\"${CMAKE_INSTALL_PREFIX}/share/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/html\"")
INCLUDE_IF_EXISTS(${WEBKIT2_DIR}/UIProcess/efl/po_tizen/CMakeLists.txt)
SET(WEBKIT2_EFL_ERROR_PAGE_DIR share/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/html)
INSTALL(FILES ${WEBKIT2_DIR}/UIProcess/efl/htmlfiles/errorPage.html DESTINATION ${WEBKIT2_EFL_ERROR_PAGE_DIR})
