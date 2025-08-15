LIST(APPEND WebCore_LINK_FLAGS
    ${ECORE_X_LDFLAGS}
    ${EFLDEPS_LDFLAGS}
)

LIST(APPEND WebCore_INCLUDE_DIRECTORIES
  "${JAVASCRIPTCORE_DIR}/wtf/gobject"
  "${WEBCORE_DIR}/accessibility/efl"
  "${WEBCORE_DIR}/page/efl"
  "${WEBCORE_DIR}/platform/efl"
  "${WEBCORE_DIR}/platform/graphics/efl"
  "${WEBCORE_DIR}/platform/text/efl"
  "${WEBCORE_DIR}/plugins/efl"
  "${WEBKIT_DIR}/efl/WebCoreSupport"
  "${WEBKIT_DIR}/efl/ewk"
)

LIST(APPEND WebCore_SOURCES
  accessibility/efl/AccessibilityObjectEfl.cpp
  bindings/js/ScriptControllerEfl.cpp
  page/efl/DragControllerEfl.cpp
  page/efl/EventHandlerEfl.cpp
  platform/Cursor.cpp
  platform/efl/ClipboardEfl.cpp
  platform/efl/ContextMenuEfl.cpp
  platform/efl/ContextMenuItemEfl.cpp
  platform/efl/CursorEfl.cpp
  platform/efl/DragDataEfl.cpp
  platform/efl/DragImageEfl.cpp
  platform/efl/EflKeyboardUtilities.cpp
  platform/efl/EflScreenUtilities.cpp
  platform/efl/EventLoopEfl.cpp
  platform/efl/FileSystemEfl.cpp
  platform/efl/KURLEfl.cpp
  platform/efl/LanguageEfl.cpp
  platform/efl/LocalizedStringsEfl.cpp
  platform/efl/LoggingEfl.cpp
  platform/efl/MIMETypeRegistryEfl.cpp
  platform/efl/PasteboardEfl.cpp
  platform/efl/PlatformKeyboardEventEfl.cpp
  platform/efl/PlatformMouseEventEfl.cpp
  platform/efl/PlatformScreenEfl.cpp
  platform/efl/PlatformTouchEventEfl.cpp
  platform/efl/PlatformTouchPointEfl.cpp
  platform/efl/PlatformWheelEventEfl.cpp
  platform/efl/PopupMenuEfl.cpp
  platform/efl/RefPtrEfl.cpp
  platform/efl/RenderThemeEfl.cpp
  platform/efl/RunLoopEfl.cpp
  platform/efl/ScrollViewEfl.cpp
  platform/efl/ScrollbarEfl.cpp
  platform/efl/ScrollbarThemeEfl.cpp
  platform/efl/SearchPopupMenuEfl.cpp
  platform/efl/SharedBufferEfl.cpp
  platform/efl/SharedTimerEfl.cpp
  platform/efl/SoundEfl.cpp
  platform/efl/SystemTimeEfl.cpp
  platform/efl/TemporaryLinkStubs.cpp
  platform/efl/WidgetEfl.cpp
  platform/graphics/ImageSource.cpp
  platform/graphics/efl/IconEfl.cpp
  platform/graphics/efl/ImageEfl.cpp
  platform/graphics/efl/IntPointEfl.cpp
  platform/graphics/efl/IntRectEfl.cpp
  platform/image-decoders/ImageDecoder.cpp
  platform/image-decoders/bmp/BMPImageDecoder.cpp
  platform/image-decoders/bmp/BMPImageReader.cpp
  platform/image-decoders/gif/GIFImageDecoder.cpp
  platform/image-decoders/gif/GIFImageReader.cpp
  platform/image-decoders/ico/ICOImageDecoder.cpp
  platform/image-decoders/jpeg/JPEGImageDecoder.cpp
  platform/image-decoders/png/PNGImageDecoder.cpp
  platform/image-decoders/webp/WEBPImageDecoder.cpp
  platform/posix/FileSystemPOSIX.cpp
  platform/text/efl/TextBreakIteratorInternalICUEfl.cpp
)

# For Tizen

IF (ENABLE_TIZEN_WEB_AUDIO)
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
        ${GStreamer_INCLUDE_DIRS}
        ${GStreamer-Base_INCLUDE_DIRS}
        ${GStreamer-FFT_INCLUDE_DIRS}
        ${GStreamer-App_INCLUDE_DIRS}
        ${GStreamer-Interfaces_INCLUDE_DIRS}
        ${GStreamer-Pbutils_INCLUDE_DIRS}
        ${GStreamer-Audio_INCLUDE_DIRS}
    )
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
        "${WEBCORE_DIR}/platform/audio/gstreamer"
        "${WEBCORE_DIR}/platform/graphics/gstreamer"
    )
    LIST(APPEND WebCore_SOURCES
        bindings/js/JSAudioBufferSourceNodeCustom.cpp
        bindings/js/JSAudioContextCustom.cpp
        bindings/js/JSConvolverNodeCustom.cpp
        bindings/js/JSJavaScriptAudioNodeCustom.cpp
        bindings/js/JSWaveShaperNodeCustom.cpp

        webaudio/AsyncAudioDecoder.cpp
        webaudio/AudioBasicProcessorNode.cpp
        webaudio/AudioBuffer.cpp
        webaudio/AudioBufferSourceNode.cpp
        webaudio/AudioChannelMerger.cpp
        webaudio/AudioChannelSplitter.cpp
        webaudio/AudioContext.cpp
        webaudio/AudioDestinationNode.cpp
        webaudio/AudioGainNode.cpp
        webaudio/AudioListener.cpp
        webaudio/AudioNode.cpp
        webaudio/AudioNodeInput.cpp
        webaudio/AudioNodeOutput.cpp
        webaudio/AudioPannerNode.cpp
        webaudio/AudioParam.cpp
        webaudio/AudioParamTimeline.cpp
        webaudio/AudioProcessingEvent.cpp
        webaudio/BiquadDSPKernel.cpp
        webaudio/BiquadFilterNode.cpp
        webaudio/BiquadProcessor.cpp
        webaudio/ConvolverNode.cpp
        webaudio/DefaultAudioDestinationNode.cpp
        webaudio/DelayDSPKernel.cpp
        webaudio/DelayNode.cpp
        webaudio/DelayProcessor.cpp
        webaudio/DynamicsCompressorNode.cpp
        webaudio/HighPass2FilterNode.cpp
        webaudio/JavaScriptAudioNode.cpp
        webaudio/LowPass2FilterNode.cpp
        webaudio/MediaElementAudioSourceNode.cpp
        webaudio/OfflineAudioCompletionEvent.cpp
        webaudio/OfflineAudioDestinationNode.cpp
        webaudio/RealtimeAnalyser.cpp
        webaudio/RealtimeAnalyserNode.cpp
        webaudio/WaveShaperDSPKernel.cpp
        webaudio/WaveShaperNode.cpp
        webaudio/WaveShaperProcessor.cpp

        platform/audio/AudioBus.cpp
        platform/audio/AudioChannel.cpp
        platform/audio/AudioDSPKernelProcessor.cpp
        platform/audio/AudioResampler.cpp
        platform/audio/AudioResamplerKernel.cpp
        platform/audio/AudioUtilities.cpp
        platform/audio/Biquad.cpp
        platform/audio/Cone.cpp
        platform/audio/Distance.cpp
        platform/audio/DynamicsCompressor.cpp
        platform/audio/DynamicsCompressorKernel.cpp
        platform/audio/EqualPowerPanner.cpp
        platform/audio/FFTConvolver.cpp
        platform/audio/FFTFrame.cpp
        platform/audio/FFTFrameStub.cpp
        platform/audio/HRTFDatabase.cpp
        platform/audio/HRTFDatabaseLoader.cpp
        platform/audio/HRTFElevation.cpp
        platform/audio/HRTFKernel.cpp
        platform/audio/HRTFPanner.cpp
	platform/audio/MultiChannelResampler.cpp
        platform/audio/Panner.cpp
        platform/audio/ReverbAccumulationBuffer.cpp
        platform/audio/ReverbConvolver.cpp
        platform/audio/ReverbConvolverStage.cpp
        platform/audio/Reverb.cpp
        platform/audio/ReverbInputBuffer.cpp
        platform/audio/SincResampler.cpp
        platform/audio/VectorMath.cpp
        platform/audio/ZeroPole.cpp
        platform/audio/efl/AudioBusEfl.cpp
        platform/audio/gstreamer/FFTFrameGStreamer.cpp
        platform/audio/gstreamer/AudioDestinationGStreamer.cpp
        platform/audio/gstreamer/AudioFileReaderGStreamer.cpp
        platform/audio/gstreamer/WebKitWebAudioSourceGStreamer.cpp
        platform/graphics/gstreamer/GRefPtrGStreamer.cpp
    )
    LIST(APPEND WebCore_LIBRARIES
        ${GStreamer_LIBRARIES}
        ${GStreamer-Base_LIBRARIES}
        ${GStreamer-FFT_LIBRARIES}
        ${GStreamer-App_LIBRARIES}
        ${GStreamer-Interfaces_LIBRARIES}
        ${GStreamer-Pbutils_LIBRARIES}
        ${GStreamer-Audio_LIBRARIES}
    )
    SET(WEB_AUDIO_DIR
    share/${WebKit_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/webaudio)
    ADD_DEFINITIONS(-DWEB_AUDIO_DIR="/usr/${WEB_AUDIO_DIR}")

    IF (NOT ENABLE_WEBKIT2)
        # FIXME: It should be moved to proper position.
        FILE(GLOB WEB_AUDIO_DATA "${WEBCORE_DIR}/platform/audio/resources/*.wav")
        INSTALL(FILES ${WEB_AUDIO_DATA} DESTINATION ${WEB_AUDIO_DIR})
    ENDIF ()
ENDIF ()

IF (ENABLE_TIZEN_FILE_SYSTEM)
  LIST(APPEND WebCore_SOURCES
    platform/efl/AsyncFileSystemCallbacksEfl.cpp
    platform/efl/AsyncFileSystemEfl.cpp
    platform/efl/AsyncFileSystemTaskControllerEfl.cpp
    platform/efl/AsyncFileWriterClientEfl.cpp
    platform/efl/AsyncFileWriterEfl.cpp
  )
ENDIF()

IF (ENABLE_TIZEN_KEYGEN)
  LIST(APPEND WebCore_LIBRARIES
    ${SSL_LIBRARIES}
  )
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${SSL_INCLUDE_DIRS}
  )
  LIST(APPEND WebCore_SOURCES
    platform/efl/SSLKeyGeneratorEfl.cpp
    platform/efl/SSLPrivateKeyStoreEfl.cpp
  )
ENDIF()

IF (ENABLE_GEOLOCATION)
  LIST(APPEND WebCore_SOURCES
    platform/efl/GeolocationServiceEfl.cpp
  )
ENDIF()

IF (ENABLE_TIZEN_MM_PLAYER)
  LIST(APPEND WebCore_SOURCES
    platform/graphics/efl/MediaPlayerPrivateMMFW.cpp
  )
ENDIF()

IF (ENABLE_TIZEN_WAC_CAMERA)
  LIST(APPEND WebCore_SOURCES
    platform/graphics/CameraManager.cpp
    platform/graphics/efl/CameraManagerPrivateMMFW.cpp
  )
ENDIF()

IF (ENABLE_TIZEN_MEDIA_STREAM)
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
        "${WEBCORE_DIR}/platform/mediastream/efl"
    )
    LIST(APPEND WebCore_SOURCES
        platform/mediastream/efl/MediaRecorderPrivateEfl.cpp
        platform/mediastream/efl/MediaStreamPlayer.cpp
        platform/mediastream/efl/PeerConnectionHandler.cpp
    )
ENDIf ()

IF (ENABLE_NETSCAPE_PLUGIN_API)
  LIST(APPEND WebCore_SOURCES
    plugins/PluginDatabase.cpp
    plugins/PluginDebug.cpp
    plugins/PluginPackage.cpp
    plugins/PluginStream.cpp
    plugins/PluginView.cpp

    plugins/efl/PluginDataEfl.cpp
    plugins/efl/PluginPackageEfl.cpp
    plugins/efl/PluginViewEfl.cpp
  )
ELSE ()
  LIST(APPEND WebCore_SOURCES
    plugins/PluginDataNone.cpp
    plugins/PluginPackageNone.cpp
    plugins/PluginViewNone.cpp
  )
ENDIF ()

LIST(APPEND WebCore_USER_AGENT_STYLE_SHEETS
    ${WEBCORE_DIR}/css/mediaControlsEfl.css
)

IF (WTF_USE_CAIRO)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    "${WEBCORE_DIR}/platform/cairo"
    "${WEBCORE_DIR}/platform/graphics/cairo"
  )
  LIST(APPEND WebCore_SOURCES
    platform/cairo/WidgetBackingStoreCairo.cpp
    platform/graphics/cairo/CairoUtilities.cpp
    platform/graphics/cairo/FontCairo.cpp
    platform/graphics/cairo/GradientCairo.cpp
    platform/graphics/cairo/GraphicsContextCairo.cpp
    platform/graphics/cairo/ImageBufferCairo.cpp
    platform/graphics/cairo/ImageCairo.cpp
    platform/graphics/cairo/OwnPtrCairo.cpp
    platform/graphics/cairo/PathCairo.cpp
    platform/graphics/cairo/PatternCairo.cpp
    platform/graphics/cairo/PlatformContextCairo.cpp
    platform/graphics/cairo/PlatformPathCairo.cpp
    platform/graphics/cairo/RefPtrCairo.cpp
    platform/graphics/cairo/TransformationMatrixCairo.cpp

    platform/image-decoders/cairo/ImageDecoderCairo.cpp
  )

  IF (WTF_USE_FREETYPE)
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
      "${WEBCORE_DIR}/platform/graphics/freetype"
    )
    LIST(APPEND WebCore_SOURCES
      platform/graphics/WOFFFileFormat.cpp
      platform/graphics/efl/FontEfl.cpp
      platform/graphics/freetype/FontCacheFreeType.cpp
      platform/graphics/freetype/FontCustomPlatformDataFreeType.cpp
      platform/graphics/freetype/FontPlatformDataFreeType.cpp
      platform/graphics/freetype/GlyphPageTreeNodeFreeType.cpp
      platform/graphics/freetype/SimpleFontDataFreeType.cpp
    )
    LIST(APPEND WebCore_LIBRARIES
      ${ZLIB_LIBRARIES}
    )
  ENDIF ()

  IF (WTF_USE_PANGO)
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
      "${WEBCORE_DIR}/platform/graphics/pango"
      ${Pango_INCLUDE_DIRS}
    )
    LIST(APPEND WebCore_SOURCES
      platform/graphics/pango/FontPango.cpp
      platform/graphics/pango/FontCachePango.cpp
      platform/graphics/pango/FontCustomPlatformDataPango.cpp
      platform/graphics/pango/FontPlatformDataPango.cpp
      platform/graphics/pango/GlyphPageTreeNodePango.cpp
      platform/graphics/pango/SimpleFontDataPango.cpp
      platform/graphics/pango/PangoUtilities.cpp
    )
    LIST(APPEND WebCore_LIBRARIES
      ${Pango_LIBRARY}
      ${Pango_Cairo_LIBRARY}
    )
  ENDIF ()
ENDIF ()
IF (WTF_USE_SKIA)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${Skia_INCLUDE_DIRS}
    ${Harfbuzz_INCLUDE_DIRS}
    "${WEBCORE_DIR}/platform/graphics/skia"
    "${WEBCORE_DIR}/platform/image-encoders/skia"
    "${WEBCORE_DIR}/platform/chromium"
    "${WEBCORE_DIR}/platform/graphics/chromium"
    "${WEBCORE_DIR}/platform/graphics/gpu"
    "${WEBCORE_DIR}/platform/graphics/opentype"
  )
  LIST(APPEND WebCore_SOURCES
    platform/graphics/GraphicsContext3D.cpp
    platform/graphics/chromium/HarfbuzzSkia.cpp
    platform/graphics/chromium/FontLinux.cpp
    platform/graphics/chromium/FontCacheLinux.cpp
    platform/graphics/chromium/SimpleFontDataLinux.cpp
    platform/graphics/chromium/FontPlatformDataLinux.cpp
    platform/graphics/chromium/ImageChromium.cpp
    platform/graphics/chromium/VDMXParser.cpp
    platform/graphics/chromium/VDMXParser.h
    platform/graphics/gpu/DrawingBuffer.cpp
    platform/graphics/gpu/Texture.cpp
    platform/graphics/gpu/TilingData.cpp
    platform/graphics/skia/base/message_pump_glib.cc
    platform/graphics/skia/base/message_pump_libevent.cc
    platform/graphics/skia/base/message_pump.cc
    platform/graphics/skia/base/message_pump_default.cc
    platform/graphics/skia/base/task.cc
    platform/graphics/skia/base/lazy_instance.cc
    platform/graphics/skia/base/thread_local_posix.cc
    platform/graphics/skia/base/non_thread_safe.cc
    platform/graphics/skia/base/thread_checker.cc
    platform/graphics/skia/base/tracked.cc
    platform/graphics/skia/base/weak_ptr.cc
    platform/graphics/skia/base/tracked_objects.cc
    platform/graphics/skia/base/thread_local_storage_posix.cc
    platform/graphics/skia/base/condition_variable_posix.cc
    platform/graphics/skia/base/message_loop.cc
    platform/graphics/skia/base/waitable_event_posix.cc
    platform/graphics/skia/base/file_util_posix.cc
    platform/graphics/skia/base/debug_util_posix.cc
    platform/graphics/skia/base/process_util_posix.cc
    platform/graphics/skia/base/time_posix.cc
    platform/graphics/skia/base/sys_info_posix.cc
    platform/graphics/skia/base/at_exit.cc
    platform/graphics/skia/base/base_switches.cc
    platform/graphics/skia/base/command_line.cc
    platform/graphics/skia/base/debug_util.cc
    platform/graphics/skia/base/file_descriptor_shuffle.cc
    platform/graphics/skia/base/file_path.cc
    platform/graphics/skia/base/file_util.cc
    platform/graphics/skia/base/file_util_linux.cc
    platform/graphics/skia/base/histogram.cc
    platform/graphics/skia/base/lock.cc
    platform/graphics/skia/base/lock_impl_posix.cc
    platform/graphics/skia/base/logging.cc
    platform/graphics/skia/base/pickle.cc
    platform/graphics/skia/base/platform_file_posix.cc
    platform/graphics/skia/base/platform_thread_posix.cc
    platform/graphics/skia/base/process_linux.cc
    platform/graphics/skia/base/process_posix.cc
    platform/graphics/skia/base/process_util.cc
    platform/graphics/skia/base/process_util_linux.cc
    platform/graphics/skia/base/ref_counted.cc
    platform/graphics/skia/base/safe_strerror_posix.cc
    platform/graphics/skia/base/setproctitle_linux.c
    platform/graphics/skia/base/string16.cc
    platform/graphics/skia/base/string_number_conversions.cc
    platform/graphics/skia/base/string_piece.cc
    platform/graphics/skia/base/string_split.cc
    platform/graphics/skia/base/string_util.cc
    platform/graphics/skia/base/stringprintf.cc
    platform/graphics/skia/base/sys_info_linux.cc
    platform/graphics/skia/base/sys_string_conversions_linux.cc
    platform/graphics/skia/base/thread_collision_warner.cc
    platform/graphics/skia/base/time.cc
    platform/graphics/skia/base/unix_domain_socket_posix.cc
    platform/graphics/skia/base/utf_string_conversion_utils.cc
    platform/graphics/skia/base/utf_string_conversions.cc
    platform/graphics/skia/base/vlog.cc
    platform/graphics/skia/base/third_party/dmg_fp/dtoa.cc
    platform/graphics/skia/base/third_party/dmg_fp/g_fmt.cc
    platform/graphics/skia/base/third_party/dynamic_annotations/dynamic_annotations.c
    platform/graphics/skia/base/third_party/icu/icu_utf.cc
    platform/graphics/skia/base/third_party/nspr/prtime.cc
    platform/graphics/skia/ext/SkFontHost_fontconfig.cpp
    platform/graphics/skia/ext/SkFontHost_fontconfig_direct.cpp
    platform/graphics/skia/ext/SkMemory_new_handler.cpp
    platform/graphics/skia/ext/SkThread_chrome.cc
    platform/graphics/skia/ext/SkTypeface_fake.cpp
    platform/graphics/skia/ext/bitmap_platform_device.cc
    platform/graphics/skia/ext/bitmap_platform_device_linux.cc
    platform/graphics/skia/ext/convolver.cc
    platform/graphics/skia/ext/google_logging.cc
    platform/graphics/skia/ext/image_operations.cc
    platform/graphics/skia/ext/platform_canvas.cc
    platform/graphics/skia/ext/platform_canvas_linux.cc
    platform/graphics/skia/ext/platform_device_linux.cc
    platform/graphics/skia/ext/vector_canvas.cc
    platform/graphics/skia/ext/vector_canvas_linux.cc
    platform/graphics/skia/ext/vector_platform_device_linux.cc
    platform/graphics/skia/FontCustomPlatformData.cpp
    platform/graphics/skia/FloatPointSkia.cpp
    platform/graphics/skia/FloatRectSkia.cpp
    platform/graphics/skia/GradientSkia.cpp
    platform/graphics/skia/GraphicsContext3DSkia.cpp
    platform/graphics/skia/GraphicsContextSkia.cpp
    platform/graphics/skia/GlyphPageTreeNodeSkia.cpp
    platform/graphics/skia/ImageBufferSkia.cpp
    platform/graphics/skia/ImageSkia.cpp
    platform/graphics/skia/IntPointSkia.cpp
    platform/graphics/skia/IntRectSkia.cpp
    platform/graphics/skia/NativeImageSkia.cpp
    platform/graphics/skia/PathSkia.cpp
    platform/graphics/skia/PatternSkia.cpp
    platform/graphics/skia/PlatformContextSkia.cpp
    platform/graphics/skia/SkiaUtils.cpp
    platform/graphics/skia/TransformationMatrixSkia.cpp
    platform/graphics/chromium/ComplexTextControllerLinux.cpp
    platform/image-encoders/skia/JPEGImageEncoder.cpp
    platform/image-encoders/skia/PNGImageEncoder.cpp
    platform/image-decoders/skia/ImageDecoderSkia.cpp
  )
    LIST(APPEND WebCore_LIBRARIES
      ${Skia_LIBRARIES}
      ${Harfbuzz_LIBRARIES}
    )
  IF (WTF_USE_FREETYPE)
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
      "${WEBCORE_DIR}/platform/graphics/freetype"
    )
    LIST(APPEND WebCore_SOURCES
      platform/graphics/WOFFFileFormat.cpp
    )
  ENDIF ()
  IF (WTF_USE_PANGO)
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
      "${WEBCORE_DIR}/platform/graphics/pango"
      ${Pango_INCLUDE_DIRS}
    )
    LIST(APPEND WebCore_SOURCES
      platform/graphics/pango/FontPango.cpp
      platform/graphics/pango/FontCachePango.cpp
      platform/graphics/pango/FontCustomPlatformDataPango.cpp
      platform/graphics/pango/FontPlatformDataPango.cpp
      platform/graphics/pango/GlyphPageTreeNodePango.cpp
      platform/graphics/pango/SimpleFontDataPango.cpp
      platform/graphics/pango/PangoUtilities.cpp
    )
    LIST(APPEND WebCore_LIBRARIES
      ${Pango_LIBRARY}
      ${Pango_Cairo_LIBRARY}
    )
  ENDIF ()
ENDIF ()

IF (WTF_USE_SOUP)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    "${WEBCORE_DIR}/platform/network/soup"
#    "${WEBCORE_DIR}/platform/network/soup/cache"
#    "${WEBCORE_DIR}/platform/network/soup/cache/webkit"
  )
  LIST(APPEND WebCore_SOURCES
    platform/network/soup/CookieJarSoup.cpp
    platform/network/soup/CredentialStorageSoup.cpp
    platform/network/soup/GOwnPtrSoup.cpp
    platform/network/soup/ProxyServerSoup.cpp
    platform/network/soup/ResourceHandleSoup.cpp
    platform/network/soup/ResourceRequestSoup.cpp
    platform/network/soup/ResourceResponseSoup.cpp
    platform/network/soup/SocketStreamHandleSoup.cpp
    platform/network/soup/SoupURIUtils.cpp
  )
ENDIF ()

IF (WTF_USE_CURL)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    "${WEBCORE_DIR}/platform/network/curl"
  )
  LIST(APPEND WebCore_SOURCES
    platform/network/curl/CookieJarCurl.cpp
    platform/network/curl/CredentialStorageCurl.cpp
    platform/network/curl/DNSCurl.cpp
    platform/network/curl/FormDataStreamCurl.cpp
    platform/network/curl/ProxyServerCurl.cpp
    platform/network/curl/ResourceHandleCurl.cpp
    platform/network/curl/ResourceHandleManager.cpp
    platform/network/curl/SocketStreamHandleCurl.cpp
  )
ENDIF ()

IF (WTF_USE_ICU_UNICODE)
  LIST(APPEND WebCore_SOURCES
    editing/SmartReplaceICU.cpp
    platform/text/TextEncodingDetectorICU.cpp
    platform/text/TextBreakIteratorICU.cpp
    platform/text/TextCodecICU.cpp
  )
ENDIF ()

IF (ENABLE_GEOLOCATION)
  LIST(APPEND WebCore_SOURCES
    platform/efl/GeolocationServiceEfl.cpp
  )
ENDIF()

IF (NOT ENABLE_TIZEN_MM_PLAYER)
IF (ENABLE_VIDEO)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    "${WEBCORE_DIR}/platform/graphics/gstreamer"
  )
  LIST(APPEND WebCore_SOURCES
    platform/graphics/gstreamer/GRefPtrGStreamer.cpp
    platform/graphics/gstreamer/GStreamerGWorld.cpp
    platform/graphics/gstreamer/ImageGStreamerCairo.cpp
    platform/graphics/gstreamer/MediaPlayerPrivateGStreamer.cpp
    platform/graphics/gstreamer/PlatformVideoWindowEfl.cpp
    platform/graphics/gstreamer/VideoSinkGStreamer.cpp
    platform/graphics/gstreamer/WebKitWebSourceGStreamer.cpp
  )
ENDIF ()
ENDIF ()

LIST(APPEND WebCore_LIBRARIES
  ${Cairo_LIBRARIES}
  ${ECORE_X_LIBRARIES}
  ${EFLDEPS_LIBRARIES}
  ${EVAS_LIBRARIES}
  ${FREETYPE_LIBRARIES}
  ${ICU_LIBRARIES}
  ${LIBXML2_LIBRARIES}
  ${LIBXSLT_LIBRARIES}
  ${SQLITE_LIBRARIES}
)

IF (ENABLE_TIZEN_WAC_CAMERA)
  LIST(APPEND WebCore_LIBRARIES
    ${MM-Camcorder_LIBRARIES}
    ${MMUtil-Imgp_LIBRARIES}
  )
ENDIF()

IF (WTF_USE_SOUP)
  LIST(APPEND WebCore_LIBRARIES
    ${LIBSOUP24_LIBRARIES}
  )
ENDIF ()

IF (WTF_USE_CURL)
  LIST(APPEND WebCore_LIBRARIES
    ${CURL_LIBRARIES}
  )
ENDIF ()

IF (NOT ENABLE_TIZEN_MM_PLAYER)
IF (ENABLE_VIDEO)
  LIST(APPEND WebCore_LIBRARIES
    ${GStreamer-App_LIBRARIES}
    ${GStreamer-Interfaces_LIBRARIES}
    ${GStreamer-Pbutils_LIBRARIES}
    ${GStreamer-Video_LIBRARIES}
  )
ENDIF ()
ENDIF ()

LIST(APPEND WebCore_INCLUDE_DIRECTORIES
  ${Cairo_INCLUDE_DIRS}
  ${ECORE_X_INCLUDE_DIRS}
  ${EFLDEPS_INCLUDE_DIRS}
  ${EVAS_INCLUDE_DIRS}
  ${FREETYPE_INCLUDE_DIRS}
  ${ICU_INCLUDE_DIRS}
  ${LIBXML2_INCLUDE_DIR}
  ${LIBXSLT_INCLUDE_DIR}
  ${SQLITE_INCLUDE_DIR}
)

IF (NOT ENABLE_TIZEN_MM_PLAYER)
IF (ENABLE_VIDEO)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${GStreamer-App_INCLUDE_DIRS}
    ${GStreamer-Interfaces_INCLUDE_DIRS}
    ${GStreamer-Pbutils_INCLUDE_DIRS}
    ${GStreamer-Video_INCLUDE_DIRS}
  )
ENDIF ()
ENDIF ()

# For Tizen
IF (WTF_USE_ACCELERATED_COMPOSITING)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
        "${WEBCORE_DIR}/platform/graphics/gpu"
  )
  IF (WTF_USE_TEXTURE_MAPPER)
    LIST(APPEND WebCore_INCLUDE_DIRECTORIES
      "${WEBCORE_DIR}/platform/graphics/texmap"
      "${WEBCORE_DIR}/platform/graphics/opengl"
    )
    IF (ENABLE_WEBKIT2)
      LIST(APPEND WebCore_SOURCES
        platform/graphics/efl/GraphicsContext3DOffscreen.cpp
        platform/graphics/efl/SharedPixmapEfl.cpp
        platform/graphics/efl/TextureMapperPlatformLayerEfl.cpp
      )
    ELSE ()
      LIST(APPEND WebCore_SOURCES
        platform/graphics/efl/AcceleratedCompositor.cpp
        platform/graphics/efl/GraphicsContext3DOffscreen.cpp
        platform/graphics/efl/GraphicsContext3DOnscreen.cpp
	platform/graphics/efl/TextureMapperEvasGL.cpp
      )
    ENDIF ()
  ELSE ()
    LIST(APPEND WebCore_SOURCES
      platform/graphics/efl/AcceleratedCompositingInspector.cpp
      platform/graphics/efl/AcceleratedCompositor.cpp
      platform/graphics/efl/EflLayer.cpp
      platform/graphics/efl/EflNontiledLayer.cpp
      platform/graphics/efl/EflTiledLayer.cpp
      platform/graphics/efl/GraphicsContext3DOffscreen.cpp
      platform/graphics/efl/GraphicsContext3DOnscreen.cpp
      platform/graphics/efl/GraphicsLayerRenderer.cpp
      platform/graphics/efl/GraphicsLayerTexture.cpp
      platform/graphics/efl/LayerBorderShader.cpp
      platform/graphics/efl/LayerContents.cpp
      platform/graphics/efl/LayerCanvasShader.cpp
      platform/graphics/efl/LayerHTMLContents.cpp
      platform/graphics/efl/LayerImageContents.cpp
      platform/graphics/efl/LayerCanvasContents.cpp
      platform/graphics/efl/LayerPluginContents.cpp
      platform/graphics/efl/LayerManager.cpp
      platform/graphics/efl/LayerQuadManager.cpp
      platform/graphics/efl/LayerShader.cpp
      platform/graphics/efl/LayerShaderManager.cpp
      platform/graphics/efl/LayerMaskShader.cpp
      platform/graphics/efl/LayerTexShader.cpp
      platform/graphics/efl/LayerTextureManager.cpp
      platform/graphics/efl/LayerTextureManagerImpl.cpp
      platform/graphics/efl/LayerTextureManagerSEC.cpp
      platform/graphics/efl/LayerTransformation.cpp
      platform/graphics/efl/LayerVideoContents.cpp
      platform/graphics/efl/LayerVideoShader.cpp
      platform/graphics/efl/LayerWebGLContents.cpp
    )
  ENDIF()
  LIST(APPEND WebCore_SOURCES
    platform/graphics/GraphicsContext3D.cpp
    platform/graphics/efl/Extensions3DEfl.cpp
    platform/graphics/efl/GraphicsContext3DEfl.cpp
    platform/graphics/efl/GraphicsContext3DInternal.cpp
    platform/graphics/gpu/DrawingBuffer.cpp
    platform/graphics/gpu/efl/DrawingBufferEfl.cpp
  )
ENDIF()

# For Tizen
IF (ENABLE_GEOLOCATION)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${Geoclue_INCLUDE_DIRS}
    ${Tizen-Location_INCLUDE_DIRS}
  )
  LIST(APPEND WebCore_LIBRARIES
    ${Geoclue_LIBRARIES}
    ${Tizen-Location_LIBRARIES}
  )
ENDIF()

# For Tizen
IF (ENABLE_TIZEN_MM_PLAYER)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${ELEMENTARY_INCLUDE_DIRS}
    ${MM-Player_INCLUDE_DIRS}
    ${VConf_INCLUDE_DIRS}
  )
  LIST(APPEND WebCore_LIBRARIES
    ${ELEMENTARY_LIBRARIES}
    ${MM-Player_LIBRARIES}
    ${VConf_LIBRARIES}
  )
ENDIF()

IF (ENABLE_TIZEN_DBSPACE_PATH)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${CAPI_INCLUDE_DIRS}
  )
  LIST(APPEND WebCore_LIBRARIES
    ${CAPI_LIBRARIES}
  )
ENDIF()

LIST(APPEND WebCore_LIBRARIES
  ${GLES_LIBRARIES}
)

IF (ENABLE_TIZEN_WAC_CAMERA)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${MM-Camcorder_INCLUDE_DIRS}
    ${MMUtil-Imgp_INCLUDE_DIRS}
  )
ENDIF()

LIST(APPEND WebCore_INCLUDE_DIRECTORIES
  ${GLES_INCLUDE_DIRS}
)

IF (ENABLE_GLIB_SUPPORT)
  LIST(APPEND WebCore_LIBRARIES
    ${Glib_LIBRARIES}
  )
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${Glib_INCLUDE_DIRS}
  )
ENDIF ()

IF (ENABLE_WEBGL)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${OPENGL_INCLUDE_DIR}
  )
  LIST(APPEND WebCore_LIBRARIES
    ${OPENGL_gl_LIBRARY}
  )
ENDIF ()

IF (WTF_USE_SOUP)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${LIBSOUP24_INCLUDE_DIRS}
  )
ENDIF ()

IF (WTF_USE_CURL)
  LIST(APPEND WebCore_INCLUDE_DIRECTORIES
    ${CURL_INCLUDE_DIRS}
  )
ENDIF ()

ADD_DEFINITIONS(-DWTF_USE_CROSS_PLATFORM_CONTEXT_MENUS=0)

IF (ENABLE_TIZEN_SUPPORT)
    INCLUDE_IF_EXISTS(${WEBCORE_DIR}/PlatformTizen.cmake)
ENDIF ()
