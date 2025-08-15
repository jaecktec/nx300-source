LIST(APPEND JavaScriptCore_SOURCES
    jit/ExecutableAllocatorFixedVMPool.cpp
    jit/ExecutableAllocator.cpp
)

LIST(APPEND JavaScriptCore_LIBRARIES
    ${ICU_I18N_LIBRARIES}
)

IF (ENABLE_GLIB_SUPPORT)
  LIST(APPEND JavaScriptCore_INCLUDE_DIRECTORIES
    ${JAVASCRIPTCORE_DIR}/wtf/gobject
  )
ENDIF ()

LIST(APPEND JavaScriptCore_LINK_FLAGS
    ${ECORE_LDFLAGS}
)

IF (ENABLE_DFG_JIT)
    LIST(APPEND JavaScriptCore_INCLUDE_DIRECTORIES
      ${JAVASCRIPTCORE_DIR}/dfg
    )
    LIST(APPEND JavaScriptCore_SOURCES
        dfg/DFGAbstractState.cpp
        dfg/DFGByteCodeParser.cpp
        dfg/DFGCapabilities.cpp
        dfg/DFGDriver.cpp
        dfg/DFGGraph.cpp
        dfg/DFGJITCodeGenerator.cpp
        dfg/DFGJITCodeGenerator32_64.cpp
        dfg/DFGJITCompiler.cpp
        dfg/DFGJITCompiler32_64.cpp
        dfg/DFGOperations.cpp
        dfg/DFGOSREntry.cpp
        dfg/DFGPropagator.cpp
        dfg/DFGRepatch.cpp
        dfg/DFGSpeculativeJIT.cpp
        dfg/DFGSpeculativeJIT32_64.cpp
    )
ENDIF ()

IF (ENABLE_TIZEN_SUPPORT)
# Install JS APIs for WRT.
SET(JavaScriptCore_API_HEADERS )

LIST(APPEND JavaScriptCore_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/API/JSBase.h")
LIST(APPEND JavaScriptCore_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/API/JSContextRef.h")
LIST(APPEND JavaScriptCore_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/API/JSObjectRef.h")
LIST(APPEND JavaScriptCore_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/API/JSStringRef.h")
LIST(APPEND JavaScriptCore_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/API/JSStringRefBSTR.h")
LIST(APPEND JavaScriptCore_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/API/JSStringRefCF.h")
LIST(APPEND JavaScriptCore_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/API/JSValueRef.h")
LIST(APPEND JavaScriptCore_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/API/JavaScript.h")
LIST(APPEND JavaScriptCore_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/API/JavaScriptCore.h")
LIST(APPEND JavaScriptCore_API_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/API/WebKitAvailability.h")

IF (ENABLE_WEBKIT2)
INSTALL(FILES ${JavaScriptCore_API_HEADERS}
        DESTINATION include/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/JavaScriptCore)
ELSE ()
INSTALL(FILES ${JavaScriptCore_API_HEADERS}
        DESTINATION include/${WebKit_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/JavaScriptCore)
ENDIF ()
ENDIF ()
