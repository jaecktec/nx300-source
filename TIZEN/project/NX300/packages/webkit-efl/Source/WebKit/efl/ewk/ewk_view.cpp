/*
    Copyright (C) 2009-2010 ProFUSION embedded systems
    Copyright (C) 2009-2012 Samsung Electronics

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Library General Public
    License as published by the Free Software Foundation; either
    version 2 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Library General Public License for more details.

    You should have received a copy of the GNU Library General Public License
    along with this library; see the file COPYING.LIB.  If not, write to
    the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
    Boston, MA 02110-1301, USA.
*/
#define __STDC_FORMAT_MACROS
#include "config.h"
#include "ewk_view.h"

#include "BackForwardListImpl.h"
#include "Bridge.h"
#include "Chrome.h"
#include "ChromeClientEfl.h"
#include "ContextMenuController.h"
#include "DocumentLoader.h"
#include "DragClientEfl.h"
#include "EditorClientEfl.h"
#include "EflScreenUtilities.h"
#include "EventHandler.h"
#include "FocusController.h"
#include "FrameLoaderClientEfl.h"
#include "FrameView.h"
#include "GraphicsContext.h"
#include "HTMLElement.h"
#include "HTMLInputElement.h"
#include "HTMLNames.h"
#if ENABLE(TIZEN_PAGE_CACHE)
#include "HistoryItem.h"
#endif
#include "InspectorClientEfl.h"
#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
#include "InspectorController.h"
#include "InspectorServerEfl.h"
#endif
#include "IntSize.h"
#include "JSDOMBinding.h"
#include "JSDOMWindow.h"
#include "JSLock.h"
#include "LayoutTypes.h"
#include "PlatformMouseEvent.h"
#include "PopupMenuClient.h"
#include "ProgressTracker.h"
#include "RefPtrCairo.h"
#include "RenderTheme.h"
#include "Settings.h"
#include "c_instance.h"
#include "ewk_logging.h"
#include "ewk_private.h"
#include "ewk_tiled_backing_store.h"
#include <Ecore.h>
#include <Eina.h>
#include <Evas.h>
#include <eina_safety_checks.h>
#include <inttypes.h>
#include <limits>
#include <math.h>
#include <sys/time.h>

#if ENABLE(DEVICE_ORIENTATION)
#include "DeviceMotionClientEfl.h"
#include "DeviceOrientationClientEfl.h"
#endif

#if ENABLE(TIZEN_DYNAMIC_LOADED_PLUGINS) || ENABLE(TIZEN_ON_OFF_SPECIFIED_PLUGINS)
#include "PluginDatabase.h"
#include "PluginPackage.h"
#endif

#if ENABLE(TIZEN_JS_EXT_API)
#include "JSStringRef.h"
#include <wtf/Vector.h>
#endif

#if ENABLE(TIZEN_EFL_EXT_API)
#include "CachedImage.h"
#include "HTMLCollection.h"
#include "HTMLImageElement.h"
#include "HTMLOptionElement.h"
#include "HTMLOptionsCollection.h"
#include "HTMLSelectElement.h"
#include "HitTestRequest.h"
#include "HitTestResult.h"
#include "Image.h"
#include "KURL.h"
#include "MemoryCache.h" // needed by ewk_webcore_cache_clean function
#include "MouseEventWithHitTestResults.h"
#include "SharedBuffer.h"
#endif

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
#include "HTMLObjectElement.h"
#include "HTMLPlugInElement.h"
#include "PluginView.h"
#define FLASH_CLASS_ID "clsid:d27cdb6e-ae6d-11cf-96b8-444553540000"
#endif

#if ENABLE(TIZEN_PASSWORD_MANAGER)
#include "HTMLFormElement.h"
#endif

#if ENABLE(TIZEN_PAUSE_NETWORK)
#include "HTMLMediaElement.h"
#include "HTMLVideoElement.h"
#include "MainResourceLoader.h"
#include "MediaPlayer.h"
#include "NodeList.h"
#include "ResourceHandleInternal.h"
#endif

#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING)
#include "IntRect.h"
#endif

#if ENABLE(TIZEN_SMART_ZOOM)
#include "NodeRenderStyle.h"
#include "SmartSelection.h"
#endif

#if ENABLE(TIZEN_READER)
#include "Reader.h"
#endif

#if ENABLE(TIZEN_SMART_FOCUSING)
#include "SmartFocus.h"
#endif

#if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)
#include "HTMLAllCollection.h"
#include "HTMLLinkElement.h"
#endif

#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
#include "CameraManager.h"
#endif

#if USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    #include "AcceleratedCompositor.h"

    #if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
    #include "GraphicsContext3D.h"
    #include <cairo.h>
    #include <cairo-gl.h>
    #include <Ecore_X.h>
    #endif
#endif

#if ENABLE(TIZEN_INSTALL_CONTENT)
#include "InstallContentClientEfl.h"
#endif

#if ENABLE(TIZEN_ISF_PORT)
#include <Ecore_IMF_Evas.h>
#endif

#if ENABLE(TIZEN_DROPDOWN_SUPPORT)
#include "KeyboardEvent.h"
#endif

#if ENABLE(TIZEN_CONTEXT_MENU)
#include "ContextMenuClientEfl.h"
#endif

#if ENABLE(TIZEN_IMAGE_PASTE)
#include "Base64.h"
#endif

#if USE(SKIA)
#include "PlatformContextSkia.h"
#include "SkBitmap.h"
#include "SkImageEncoder.h"

#include "platform_canvas.h"
#endif

#if ENABLE(TIZEN_RENDERING_PROFILE_TEST)
#include "SlpProfiler.h"
#endif // ENABLE(TIZEN_RENDERING_PROFILE_TEST)

#if ENABLE(TIZEN_RECORDING_SURFACE)
#include "ewk_recording_surface_set.h"
#endif

#if ENABLE(TIZEN_NOTIFICATION)
#if ENABLE(NOTIFICATIONS)
#include "NotificationController.h"
#include "NotificationPresenterClientEfl.h"
#endif
#endif

#if ENABLE(TIZEN_VIBRATION)
#include "VibratorClientEfl.h"
#endif

static const float zoomMinimum = 0.05;
static const float zoomMaximum = 4.0;

static const float devicePixelRatio = 1.0;

#define CENTI_PER_INCH 2.54

#if ENABLE(TIZEN_BG_RECT_SUPPORT)
#define ZOOM_BOUNCE_LIMIT_RATIO (0.25f)
#endif

#if ENABLE(CDOM_BINDINGS)
#include "WebKitDOM_Defines.h"
#include "WebKitDOM_Object.h"
#include "WebKitDOM_Document.h"
#include "WebKitDOM_Document_Private.h"
#endif

#if ENABLE(TIZEN_PARAGRAPH_SELECTION)
#include "RenderThemeEfl.h"
#endif

#if ENABLE(TIZEN_PLUGIN_PARENT_WINDOW)
#include <Ecore_Evas.h>
#endif

#if ENABLE(TIZEN_MEDIA_STREAM)
#include "UserMediaClientEfl.h"
#endif

#if ENABLE(TIZEN_SUPPORT_WEBAPP_META_TAG)
#include "HTMLLinkElement.h"
#include "HTMLMetaElement.h"
#endif

static const char ewkViewTypeString[] = "EWK_View";

static const size_t ewkViewRepaintsSizeInitial = 32;
static const size_t ewkViewRepaintsSizeStep = 8;
static const size_t ewkViewRepaintsSizeMaximumFree = 64;

static const size_t ewkViewScrollsSizeInitial = 8;
static const size_t ewkViewScrollsSizeStep = 2;
static const size_t ewkViewScrollsSizeMaximumFree = 32;
#if !ENABLE(TIZEN_DAILY_UPVERSIONING)
static const Evas_Smart_Cb_Description _ewk_view_callback_names[] = {
    { "download,request", "p" },
    { "editorclient,contents,changed", "" },
    { "editorclient,selection,changed", "" },
    { "frame,created", "p" },
    { "icon,received", "" },
    { "inputmethod,changed", "b" },
    { "js,windowobject,clear", "" },
    { "link,hover,in", "p" },
    { "link,hover,out", "" },
    { "load,document,finished", "p" },
    { "load,error", "p" },
    { "load,finished", "p" },
    { "load,newwindow,show", "" },
    { "load,progress", "d" },
    { "load,provisional", "" },
    { "load,started", "" },
    { "menubar,visible,get", "b" },
    { "menubar,visible,set", "b" },
    { "popup,created", "p" },
    { "popup,willdelete", "p" },
    { "ready", "" },
    { "scrollbars,visible,get", "b" },
    { "scrollbars,visible,set", "b" },
    { "statusbar,text,set", "s" },
    { "statusbar,visible,get", "b" },
    { "statusbar,visible,set", "b" },
    { "title,changed", "s" },
    { "toolbars,visible,get", "b" },
    { "toolbars,visible,set", "b" },
    { "tooltip,text,set", "s" },
    { "uri,changed", "s" },
    { "view,resized", "" },
    { "zoom,animated,end", "" },
    { 0, 0 }
};
#endif
/**
 * @brief Private data that is used internally by EFL Port Page Cache
 * and should never be modified from outside.
 *
 * @internal
 */
#if ENABLE(TIZEN_PAGE_CACHE)
struct Ewk_View_Pagecache_Data {
    Eina_Bool isRestored;
    float zoomLevel;
    WebCore::IntPoint scrollPos;
};
#endif
/**
 * @brief Private data that is used internally by EFL WebKit
 * and should never be modified from outside.
 *
 * @internal
 */
struct _Ewk_View_Private_Data {
    WebCore::Page* page;
    WebCore::Settings* pageSettings;
    WebCore::Frame* main_frame;
    WebCore::ViewportArguments viewportArguments;
#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
    Ewk_Viewport_Attributes viewportAttributes;
#endif
#if ENABLE(TIZEN_ISF_PORT)
    Ecore_IMF_Context* imContext;
#endif
    Ewk_History* history;
    struct {
        Ewk_Menu menu;
        WebCore::PopupMenuClient* menuClient;
    } popup;
#if USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    OwnPtr<WebCore::AcceleratedCompositor> compositor;
    Evas_Object* compositingSurface;
    bool compositingActive;
#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
    cairo_device_t *sharedCairoDevice;
    void* sharedCairoContext;
#endif
#endif
    struct {
        Eina_Rectangle* array;
        size_t count;
        size_t allocated;
    } repaints;
    struct {
        Ewk_Scroll_Request* array;
        size_t count;
        size_t allocated;
    } scrolls;
    unsigned int imh; /**< input method hints */
    struct {
        bool viewCleared : 1;
#if ENABLE(TIZEN_VIEW_ACTIVE_SET)
        bool active:1;
#endif
        bool needTouchEvents : 1;
        bool hasDisplayedMixedContent : 1;
        bool hasRunMixedContent : 1;
    } flags;
    struct {
        const char* userAgent;
        const char* userStylesheet;
        const char* encodingDefault;
        const char* encodingCustom;
        const char* theme;
        const char* localStorageDatabasePath;
        int fontMinimumSize;
        int fontMinimumLogicalSize;
        int fontDefaultSize;
        int fontMonospaceSize;
        const char* fontStandard;
        const char* fontCursive;
        const char* fontMonospace;
        const char* fontFantasy;
        const char* fontSerif;
        const char* fontSansSerif;
        bool autoLoadImages : 1;
        bool autoShrinkImages : 1;
        bool enableAutoResizeWindow : 1;
        bool enableDeveloperExtras : 1;
        bool enableScripts : 1;
        bool enablePlugins : 1;
        bool enableFrameFlattening : 1;
        bool encodingDetector : 1;
        bool scriptsCanOpenWindows : 1;
        bool scriptsCanCloseWindows : 1;
        bool resizableTextareas : 1;
        bool privateBrowsing : 1;
        bool caretBrowsing : 1;
        bool spatialNavigation : 1;
        bool localStorage : 1;
#if ENABLE(TIZEN_WEB_AUDIO)
        bool webAudio:1;
#endif
        bool offlineAppCache : 1;
        bool pageCache : 1;
#if ENABLE(TIZEN_ONSCROLL_EVENT_SUPPRESSION)
        Eina_Bool enableOnscrollEventSuppression : 1;
#endif
#if ENABLE(TIZEN_WEBKIT_EFL_DRT)
        Eina_Bool scriptsWindowClose : 1;
#endif
        struct {
            float minScale;
            float maxScale;
            Eina_Bool userScalable : 1;
        } zoomRange;
        float devicePixelRatio;
        double domTimerInterval;
#if ENABLE(TIZEN_CUSTOM_HEADERS)
        WebCore::HTTPHeaderMap customHeaders;
#endif
#if ENABLE(TIZEN_GEOLOCATION)
        Eina_Bool geolocation:1;
#endif
#if ENABLE(TIZEN_READER)
        Eina_Bool enableReader: 1;
#endif
#if ENABLE(TIZEN_EDITABLE_LINK_ACTIVE_SET)
        Eina_Bool editableLinkBehavior:1;
#endif
#if ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS)
        Eina_Bool blockPanning: 1;
#endif
#if ENABLE(TIZEN_PLUGIN_PARENT_WINDOW)
      Evas_Object* parentWindow; /**< application's window used by flash engine to popups and ui gadgets */
#endif
#if ENABLE(TIZEN_CSS_FIXED_AS_ABSOLUTE)
        Eina_Bool fixedAsAbsolute: 1;
#endif
#if ENABLE(TIZEN_CSS_FIXED_FAST_PATH)
        Eina_Bool fixedFastPath: 1;
#endif
#if ENABLE(TIZEN_AUTOFOCUS_BLOCK)
        Eina_Bool showImeOnAutofocus: 1;
#endif
#if ENABLE(TIZEN_FOCUS_RING)
        Eina_Bool enableFocusRing: 1;
#endif
    } settings;
    struct {
        struct {
            double start;
            double end;
            double duration;
        } time;
        struct {
            float start;
            float end;
            float range;
        } zoom;
        struct {
            Evas_Coord x, y;
        } center;
        Ecore_Animator* animator;
    } animatedZoom;
#if ENABLE(TIZEN_DROPDOWN_SUPPORT)
    WebCore::Node* currentSelectedNode;
#endif
#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
    Evas_Object* formWindow;
    const char* frameName;
#endif
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING)
    Eina_Bool ignoreCairoScale;
#endif
#endif
#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING)
    Eina_Bool delaysHeavyTiles;
#endif
#if ENABLE(TIZEN_PAGE_CACHE)
    Ewk_View_Pagecache_Data cachedPageData;
#endif
#if ENABLE(TIZEN_RECORDING_SURFACE)
    Eina_Bool callOnceAfterLoadFinished;
    Eina_Bool recordingSurfaceEnable;
    Eina_List * recordingSurfaceSetList;
    int recordingSurfaceSetState;
    Eina_Bool recordingSurfaceSetLoadFinished;
    Eina_Bool recordingSurfaceSetScrollState;
#endif
};

#if ENABLE(TIZEN_SMART_CLASS_TYPE_STR)

#ifndef EWK_TYPE_CHECK
#define EWK_VIEW_TYPE_CHECK(ewkView, ...) do { } while (0)
#else
#define EWK_VIEW_TYPE_CHECK(ewkView, ...)                                     \
    do {                                                                \
        const char *_tmp_otype = evas_object_type_get(ewkView);               \
        const Evas_Smart *_tmp_s = evas_object_smart_smart_get(ewkView);      \
        if (EINA_UNLIKELY(!_tmp_s)) {                                   \
            EINA_LOG_CRIT                                               \
                ("%p (%s) is not a smart object!", ewkView,                   \
                 _tmp_otype ? _tmp_otype : "(null)");                   \
            return __VA_ARGS__;                                         \
        }                                                               \
        const Evas_Smart_Class *_tmp_sc = evas_smart_class_get(_tmp_s); \
        if (EINA_UNLIKELY(!_tmp_sc)) {                                  \
            EINA_LOG_CRIT                                               \
                ("%p (%s) is not a smart object!", ewkView,                   \
                 _tmp_otype ? _tmp_otype : "(null)");                   \
            return __VA_ARGS__;                                         \
        }                                                               \
        if (EINA_UNLIKELY(!_tmp_sc->data)) {                            \
            EINA_LOG_CRIT("%p (null) is not of an ewk_view", ewkView);        \
            return __VA_ARGS__;                                         \
        }                                                               \
        if (EINA_UNLIKELY(strncmp((char*)_tmp_sc->data, ewkViewTypeString, strlen(ewkViewTypeString)))) {        \
            EINA_LOG_CRIT                                               \
                ("%p (%s) is not of an ewk_view (need %p, got %p)!",    \
                 ewkView, _tmp_otype ? _tmp_otype : "(null)",                 \
                 ewkViewTypeString, _tmp_sc->data);                     \
            return __VA_ARGS__;                                         \
        }                                                               \
    } while (0)
#endif

#else //ENABLE(TIZEN_SMART_CLASS_TYPE_STR)

#ifndef EWK_TYPE_CHECK
#define EWK_VIEW_TYPE_CHECK(ewkView, ...) do { } while (0)
#else
#define EWK_VIEW_TYPE_CHECK(ewkView, ...)                                     \
    do {                                                                \
        const char* _tmp_otype = evas_object_type_get(ewkView);               \
        const Evas_Smart* _tmp_s = evas_object_smart_smart_get(ewkView);      \
        if (EINA_UNLIKELY(!_tmp_s)) {                                   \
            EINA_LOG_CRIT                                               \
                ("%p (%s) is not a smart object!", ewkView,                   \
                _tmp_otype ? _tmp_otype : "(null)");                   \
            return __VA_ARGS__;                                         \
        }                                                               \
        const Evas_Smart_Class* _tmp_sc = evas_smart_class_get(_tmp_s); \
        if (EINA_UNLIKELY(!_tmp_sc)) {                                  \
            EINA_LOG_CRIT                                               \
                ("%p (%s) is not a smart object!", ewkView,                   \
                _tmp_otype ? _tmp_otype : "(null)");                   \
            return __VA_ARGS__;                                         \
        }                                                               \
        if (EINA_UNLIKELY(_tmp_sc->data != ewkViewTypeString)) {        \
            EINA_LOG_CRIT                                               \
                ("%p (%s) is not of an ewk_view (need %p, got %p)!",    \
                ewkView, _tmp_otype ? _tmp_otype : "(null)",                 \
                ewkViewTypeString, _tmp_sc->data);                     \
            return __VA_ARGS__;                                         \
        }                                                               \
    } while (0)
#endif

#endif

#define EWK_VIEW_SD_GET(ewkView, ptr)                                 \
    Ewk_View_Smart_Data* ptr = static_cast<Ewk_View_Smart_Data*>(evas_object_smart_data_get(ewkView))

#define EWK_VIEW_SD_GET_OR_RETURN(ewkView, ptr, ...)          \
    EWK_VIEW_TYPE_CHECK(ewkView, __VA_ARGS__);                \
    EWK_VIEW_SD_GET(ewkView, ptr);                            \
    if (!ptr) {                                         \
        const char* _tmp_otype = evas_object_type_get(ewkView); \
        CRITICAL("no smart data for object %p (%s)",            \
                 ewkView, _tmp_otype ? _tmp_otype : "(null)");  \
        return __VA_ARGS__;                             \
    }

#define EWK_VIEW_PRIV_GET(smartData, ptr)              \
    Ewk_View_Private_Data* ptr = smartData->_priv

#define EWK_VIEW_PRIV_GET_OR_RETURN(smartData, ptr, ...)               \
    EWK_VIEW_PRIV_GET(smartData, ptr);                                 \
    if (!ptr) {                                                 \
        const char* _tmp_otype = evas_object_type_get(smartData->self); \
        CRITICAL("no private data for object %p (%s)",                  \
                 smartData->self, _tmp_otype ? _tmp_otype : "(null)");  \
        return __VA_ARGS__;                                     \
    }

#define EWK_VIEW_TILED_TYPE_CHECK_OR_RETURN(ewkView, ...) \
    if (!evas_object_smart_type_check(ewkView, "Ewk_View_Tiled")) { \
        INF("object is not a instance of Ewk_View_Tiled"); \
        return __VA_ARGS__; \
    }

/**
 * Iterating through frame tree. For each node in frame tree, delivered function is invoked
 *
 * @param [in] frame which will be iterated
 * @param [in] pointer to function which will be invoked
 * @param [in] data which will be passed to fun
 */
void _iterate_frames(WebCore::Frame* frameIt, void (*fun)(WebCore::Frame* frame, void* data), void* data)
{
    WebCore::FrameTree* frameTree = frameIt->tree();
    for (unsigned int i = 0; i < frameTree->childCount(); ++i) {
         WebCore::Frame* child = frameTree->child(i);
         _iterate_frames(child, fun, data);
    }
    fun(frameIt, data);
}

#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING)
static Eina_Bool _ewk_view_update_delayed_updates(Ewk_View_Smart_Data* smartData)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    WebCore::FrameView* view = priv->main_frame->view();
    Eina_Bool old = priv->delaysHeavyTiles;
    priv->delaysHeavyTiles = false;

    view->paintDelayedUpdateRegions();
    priv->delaysHeavyTiles = old;

    return true;
}
#endif

static void _ewk_view_smart_changed(Ewk_View_Smart_Data* smartData)
{
    if (smartData->changed.any)
        return;
    smartData->changed.any = true;
    evas_object_smart_changed(smartData->self);
}

static Eina_Bool _ewk_view_repaints_resize(Ewk_View_Private_Data* priv, size_t size)
{
    void* tmp = realloc(priv->repaints.array, size * sizeof(Eina_Rectangle));
    if (!tmp) {
        CRITICAL("could not realloc repaints array to %zu elements.", size);
        return false;
    }
    priv->repaints.allocated = size;
    priv->repaints.array = static_cast<Eina_Rectangle*>(tmp);
    return true;
}

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
static void _ewk_view_repaint_add(Ewk_View_Private_Data* priv, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height, Evas_Coord sx, Evas_Coord sy, float scale)
#else
static void _ewk_view_repaint_add(Ewk_View_Private_Data* priv, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height)
#endif
{
    size_t newSize = 0;

    if (priv->repaints.allocated == priv->repaints.count)
        newSize = priv->repaints.allocated + ewkViewRepaintsSizeStep;
    else if (!priv->repaints.count && priv->repaints.allocated > ewkViewRepaintsSizeInitial)
        newSize = ewkViewRepaintsSizeInitial;

    if (newSize) {
        if (!_ewk_view_repaints_resize(priv, newSize))
            return;
    }

    Eina_Rectangle* rect = priv->repaints.array + priv->repaints.count;
    priv->repaints.count++;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    rect->x = x + (sx / scale);
    rect->y = y + (sy / scale);
    rect->w = width;
    rect->h = height;
#else
    rect->x = x;
    rect->y = y;
    rect->w = width;
    rect->h = height;
#endif

    DBG("add repaint %d, %d+%dx%d", x, y, width, height);
}

static void _ewk_view_repaints_flush(Ewk_View_Private_Data* priv)
{
    priv->repaints.count = 0;
    if (priv->repaints.allocated <= ewkViewRepaintsSizeMaximumFree)
        return;
    _ewk_view_repaints_resize(priv, ewkViewRepaintsSizeMaximumFree);
}

static Eina_Bool _ewk_view_scrolls_resize(Ewk_View_Private_Data* priv, size_t size)
{
    void* tmp = realloc(priv->scrolls.array, size * sizeof(Ewk_Scroll_Request));
    if (!tmp) {
        CRITICAL("could not realloc scrolls array to %zu elements.", size);
        return false;
    }
    priv->scrolls.allocated = size;
    priv->scrolls.array = static_cast<Ewk_Scroll_Request*>(tmp);
    return true;
}

static void _ewk_view_scroll_add(Ewk_View_Private_Data* priv, Evas_Coord deltaX, Evas_Coord deltaY, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height)
{
    Ewk_Scroll_Request* rect;
    Ewk_Scroll_Request* rect_end;
    Evas_Coord x2 = x + width, y2 = y + height;

    rect = priv->scrolls.array;
    rect_end = rect + priv->scrolls.count;
    for (; rect < rect_end; rect++) {
        if (rect->x == x && rect->y == y && rect->w == width && rect->h == height) {
            DBG("region already scrolled %d,%d+%dx%d %+03d,%+03d add "
                "%+03d,%+03d",
                rect->x, rect->y, rect->w, rect->h, rect->dx, rect->dy, deltaX, deltaY);
            rect->dx += deltaX;
            rect->dy += deltaY;
            return;
        }
        if ((x <= rect->x && x2 >= rect->x2) && (y <= rect->y && y2 >= rect->y2)) {
            DBG("old viewport (%d,%d+%dx%d %+03d,%+03d) was scrolled itself, "
                "add %+03d,%+03d",
                rect->x, rect->y, rect->w, rect->h, rect->dx, rect->dy, deltaX, deltaY);
            rect->x += deltaX;
            rect->y += deltaY;
        }
    }

    if (priv->scrolls.allocated == priv->scrolls.count) {
        size_t size;
        if (!priv->scrolls.allocated)
            size = ewkViewScrollsSizeInitial;
        else
            size = priv->scrolls.allocated + ewkViewScrollsSizeStep;
        if (!_ewk_view_scrolls_resize(priv, size))
            return;
    }

    rect = priv->scrolls.array + priv->scrolls.count;
    priv->scrolls.count++;

    rect->x = x;
    rect->y = y;
    rect->w = width;
    rect->h = height;
    rect->x2 = x2;
    rect->y2 = y2;
    rect->dx = deltaX;
    rect->dy = deltaY;
    DBG("add scroll in region: %d, %d+%dx%d %+03d, %+03d", x, y, width, height, deltaX, deltaY);

#if !ENABLE(TIZEN_SCROLL_ADDING_FIX)
    Eina_Rectangle* pr;
    Eina_Rectangle* pr_end;
    size_t count;
    pr = priv->repaints.array;
    count = priv->repaints.count;
    pr_end = pr + count;
    for (; pr < pr_end; pr++) {
        pr->x += deltaX;
        pr->y += deltaY;
    }
#endif
}

static void _ewk_view_scrolls_flush(Ewk_View_Private_Data* priv)
{
    priv->scrolls.count = 0;
    if (priv->scrolls.allocated <= ewkViewScrollsSizeMaximumFree)
        return;
    _ewk_view_scrolls_resize(priv, ewkViewScrollsSizeMaximumFree);
}

// Default Event Handling //////////////////////////////////////////////
static Eina_Bool _ewk_view_smart_focus_in(Ewk_View_Smart_Data* smartData)
{
    EWK_VIEW_PRIV_GET(smartData, priv);
    WebCore::FocusController* focusController = priv->page->focusController();
    DBG("ewkView=%p, fc=%p", smartData->self, focusController);
    EINA_SAFETY_ON_NULL_RETURN_VAL(focusController, false);

    focusController->setActive(true);
    focusController->setFocused(true);
    return true;
}

static Eina_Bool _ewk_view_smart_focus_out(Ewk_View_Smart_Data* smartData)
{
    EWK_VIEW_PRIV_GET(smartData, priv);
#if ENABLE(TIZEN_ISF_PORT)
    // input panel should be hided when webview is focused out.
    // actually, it is the normal operation and input panel should be hided without this patch.
    // However, we do not show/hide ime when we are not click the any area,
    // because of html5demos.com/contenteditable issue in the EditClientEfl.cpp.
    // so, we have to hide input panel explicitly here.
    if (priv && priv->imContext) {
        ecore_imf_context_input_panel_hide(priv->imContext);
        ecore_imf_context_focus_out(priv->imContext);
    }
#endif
    WebCore::FocusController* focusController = priv->page->focusController();
    DBG("ewkView=%p, fc=%p", smartData->self, focusController);
    EINA_SAFETY_ON_NULL_RETURN_VAL(focusController, false);

    focusController->setActive(false);
    focusController->setFocused(false);
    return true;
}

static Eina_Bool _ewk_view_smart_mouse_wheel(Ewk_View_Smart_Data* smartData, const Evas_Event_Mouse_Wheel* wheelEvent)
{
    return ewk_frame_feed_mouse_wheel(smartData->main_frame, wheelEvent);
}

static Eina_Bool _ewk_view_smart_mouse_down(Ewk_View_Smart_Data* smartData, const Evas_Event_Mouse_Down* downEvent)
{
    return ewk_frame_feed_mouse_down(smartData->main_frame, downEvent);
}

static Eina_Bool _ewk_view_smart_mouse_up(Ewk_View_Smart_Data* smartData, const Evas_Event_Mouse_Up* upEvent)
{
    return ewk_frame_feed_mouse_up(smartData->main_frame, upEvent);
}

static Eina_Bool _ewk_view_smart_mouse_move(Ewk_View_Smart_Data* smartData, const Evas_Event_Mouse_Move* moveEvent)
{
    return ewk_frame_feed_mouse_move(smartData->main_frame, moveEvent);
}

static Eina_Bool _ewk_view_smart_key_down(Ewk_View_Smart_Data* smartData, const Evas_Event_Key_Down* downEvent)
{
    Evas_Object* frame = ewk_view_frame_focused_get(smartData->self);

    if (!frame)
        frame = smartData->main_frame;

    return ewk_frame_feed_key_down(frame, downEvent);
}

static Eina_Bool _ewk_view_smart_key_up(Ewk_View_Smart_Data* smartData, const Evas_Event_Key_Up* upEvent)
{
    Evas_Object* frame = ewk_view_frame_focused_get(smartData->self);

    if (!frame)
        frame = smartData->main_frame;

    return ewk_frame_feed_key_up(frame, upEvent);
}

static void _ewk_view_smart_add_console_message(Ewk_View_Smart_Data* smartData, const char* message, unsigned int lineNumber, const char* sourceID)
{
    INF("console message: %s @%d: %s\n", sourceID, lineNumber, message);
}

static void _ewk_view_smart_run_javascript_alert(Ewk_View_Smart_Data* smartData, Evas_Object* frame, const char* message)
{
    INF("javascript alert: %s\n", message);
}

static Eina_Bool _ewk_view_smart_run_javascript_confirm(Ewk_View_Smart_Data* smartData, Evas_Object* frame, const char* message)
{
    INF("javascript confirm: %s", message);
    INF("javascript confirm (HARD CODED)? YES");
    return true;
}

static Eina_Bool _ewk_view_smart_should_interrupt_javascript(Ewk_View_Smart_Data* smartData)
{
    INF("should interrupt javascript?\n"
        "\t(HARD CODED) NO");
    return false;
}

static Eina_Bool _ewk_view_smart_run_javascript_prompt(Ewk_View_Smart_Data* smartData, Evas_Object* frame, const char* message, const char* defaultValue, char** value)
{
    *value = strdup("test");
    Eina_Bool result = true;
    INF("javascript prompt:\n"
        "\t      message: %s\n"
        "\tdefault value: %s\n"
        "\tgiving answer: %s\n"
        "\t       button: %s", message, defaultValue, *value, result ? "ok" : "cancel");

    return result;
}

// Event Handling //////////////////////////////////////////////////////
static void _ewk_view_on_focus_in(void* data, Evas*, Evas_Object*, void*)
{
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->focus_in);
    smartData->api->focus_in(smartData);
}

static void _ewk_view_on_focus_out(void* data, Evas*, Evas_Object*, void*)
{
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->focus_out);
    smartData->api->focus_out(smartData);
}

static void _ewk_view_on_mouse_wheel(void* data, Evas*, Evas_Object*, void* eventInfo)
{
    Evas_Event_Mouse_Wheel* wheelEvent = static_cast<Evas_Event_Mouse_Wheel*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->mouse_wheel);
    smartData->api->mouse_wheel(smartData, wheelEvent);
}

static void _ewk_view_on_mouse_down(void* data, Evas*, Evas_Object*, void* eventInfo)
{ 
    Evas_Event_Mouse_Down* downEvent = static_cast<Evas_Event_Mouse_Down*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->mouse_down);
    smartData->api->mouse_down(smartData, downEvent);
}

static void _ewk_view_on_mouse_up(void* data, Evas*, Evas_Object*, void* eventInfo)
{
    Evas_Event_Mouse_Up* upEvent = static_cast<Evas_Event_Mouse_Up*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->mouse_up);
    smartData->api->mouse_up(smartData, upEvent);
}

static void _ewk_view_on_mouse_move(void* data, Evas*, Evas_Object*, void* eventInfo)
{
    Evas_Event_Mouse_Move* moveEvent = static_cast<Evas_Event_Mouse_Move*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->mouse_move);
    smartData->api->mouse_move(smartData, moveEvent);
}

static void _ewk_view_on_key_down(void* data, Evas*, Evas_Object*, void* eventInfo)
{
    Evas_Event_Key_Down* downEvent = static_cast<Evas_Event_Key_Down*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->key_down);
#if ENABLE(TIZEN_ISF_PORT)
    EWK_VIEW_PRIV_GET(smartData, priv);
    Ecore_IMF_Event_Key_Down ecore_ev;
    ecore_imf_evas_event_key_down_wrap(downEvent, &ecore_ev);
    if (ecore_imf_context_filter_event(priv->imContext, ECORE_IMF_EVENT_KEY_DOWN, (Ecore_IMF_Event*)&ecore_ev))
        return;
#endif
    smartData->api->key_down(smartData, downEvent);
}

static void _ewk_view_on_key_up(void* data, Evas*, Evas_Object*, void* eventInfo)
{
    Evas_Event_Key_Up* upEvent = static_cast<Evas_Event_Key_Up*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->key_up);
    smartData->api->key_up(smartData, upEvent);
}

#if ENABLE(TIZEN_PRE_RENDERING_ENABLE)
static void _ewk_view_on_pan_end(void* data, Evas_Object* ewkView, void*)
{
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->pre_render_start);

    smartData->api->pre_render_start(smartData, false);
}
#endif

static WTF::PassRefPtr<WebCore::Frame> _ewk_view_core_frame_new(Ewk_View_Smart_Data* smartData, Ewk_View_Private_Data* priv, WebCore::HTMLFrameOwnerElement* owner)
{
    WebCore::FrameLoaderClientEfl* frameLoaderClient = new WebCore::FrameLoaderClientEfl(smartData->self);
    if (!frameLoaderClient) {
        CRITICAL("Could not create frame loader client.");
        return 0;
    }
    frameLoaderClient->setCustomUserAgent(String::fromUTF8(priv->settings.userAgent));
#if ENABLE(TIZEN_CUSTOM_HEADERS)
    frameLoaderClient->setCustomHeaders(priv->settings.customHeaders);
#endif
    return WebCore::Frame::create(priv->page, owner, frameLoaderClient);
}

static Evas_Smart_Class _parent_sc = EVAS_SMART_CLASS_INIT_NULL;

static Ewk_View_Private_Data* _ewk_view_priv_new(Ewk_View_Smart_Data* smartData)
{
    Ewk_View_Private_Data* priv =
        static_cast<Ewk_View_Private_Data*>(calloc(1, sizeof(Ewk_View_Private_Data)));
    AtomicString string;
    WebCore::KURL url;

    if (!priv) {
        CRITICAL("could not allocate Ewk_View_Private_Data");
        return 0;
    }

#if ENABLE(TIZEN_ISF_PORT) 
    ecore_imf_init();

    const char* ctx_id = ecore_imf_context_default_id_get();
    if (ctx_id)
        priv->imContext = ecore_imf_context_add(ctx_id);

    smartData->_priv = priv;
#endif

    WebCore::Page::PageClients pageClients;
    pageClients.chromeClient = static_cast<WebCore::ChromeClient*>(new WebCore::ChromeClientEfl(smartData->self));
#if ENABLE(TIZEN_CONTEXT_MENU)
    pageClients.contextMenuClient = static_cast<WebCore::ContextMenuClient*>(new WebCore::ContextMenuClientEfl(smartData->self));
#endif
    pageClients.editorClient = static_cast<WebCore::EditorClient*>(new WebCore::EditorClientEfl(smartData->self));
    pageClients.dragClient = static_cast<WebCore::DragClient*>(new WebCore::DragClientEfl);

#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
    pageClients.inspectorClient = new WebCore::InspectorClientEfl(smartData->self);
#else
    pageClients.inspectorClient = static_cast<WebCore::InspectorClient*>(new WebCore::InspectorClientEfl);
#endif

#if ENABLE(DEVICE_ORIENTATION)
    pageClients.deviceMotionClient = static_cast<WebCore::DeviceMotionClient*>(new WebCore::DeviceMotionClientEfl);
    pageClients.deviceOrientationClient = static_cast<WebCore::DeviceOrientationClient*>(new WebCore::DeviceOrientationClientEfl);
#endif

#if ENABLE(TIZEN_MEDIA_STREAM)
    pageClients.userMediaClient = new WebCore::UserMediaClientEfl;
#endif

#if ENABLE(TIZEN_NOTIFICATION)
#if ENABLE(NOTIFICATIONS)
    pageClients.notificationClient = static_cast<WebCore::NotificationPresenter*>(new WebCore::NotificationPresenterClientEfl(smartData->self));
#endif
#endif
#if ENABLE(TIZEN_VIBRATION)
    pageClients.vibratorClient = static_cast<WebCore::VibratorClient*>(new WebCore::VibratorClientEfl(smartData->self));
#endif
#if ENABLE(TIZEN_INSTALL_CONTENT)
    pageClients.installContentClient = static_cast<WebCore::InstallContentClient*>(new WebCore::InstallContentClientEfl(smartData->self));
#endif
    priv->page = new WebCore::Page(pageClients);
    if (!priv->page) {
        CRITICAL("Could not create WebKit Page");
        goto error_page;
    }
#if ENABLE(TIZEN_VIEW_MODE)
    priv->page->setViewMode(WebCore::Page::ViewModeMaximized);
#endif

    priv->pageSettings = priv->page->settings();
    if (!priv->pageSettings) {
        CRITICAL("Could not get page settings.");
        goto error_settings;
    }

    priv->viewportArguments.width = WebCore::ViewportArguments::ValueAuto;
    priv->viewportArguments.height = WebCore::ViewportArguments::ValueAuto;
    priv->viewportArguments.initialScale = WebCore::ViewportArguments::ValueAuto;
    priv->viewportArguments.minimumScale = WebCore::ViewportArguments::ValueAuto;
    priv->viewportArguments.maximumScale = WebCore::ViewportArguments::ValueAuto;
    priv->viewportArguments.targetDensityDpi = WebCore::ViewportArguments::ValueAuto;
    priv->viewportArguments.userScalable = true;

#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
    priv->viewportAttributes.width = WebCore::ViewportArguments::ValueAuto;
    priv->viewportAttributes.height = WebCore::ViewportArguments::ValueAuto;
    priv->viewportAttributes.initial_scale = WebCore::ViewportArguments::ValueAuto;
    priv->viewportAttributes.minimum_scale = WebCore::ViewportArguments::ValueAuto;
    priv->viewportAttributes.maximum_scale = WebCore::ViewportArguments::ValueAuto;
    priv->viewportAttributes.device_pixel_ratio = devicePixelRatio;
    priv->viewportAttributes.user_scalable = true;
#if ENABLE(TIZEN_VIEWPORT_ORIENTATION)
    priv->viewportAttributes.orientation = EWK_VIEWPORT_ORIENTATION_AUTO;
#endif
#endif

    priv->pageSettings->setLoadsImagesAutomatically(true);
    priv->pageSettings->setDefaultFixedFontSize(12);
    priv->pageSettings->setDefaultFontSize(16);
    priv->pageSettings->setSerifFontFamily("serif");
    priv->pageSettings->setFixedFontFamily("monotype");
    priv->pageSettings->setSansSerifFontFamily("sans");
    priv->pageSettings->setStandardFontFamily("sans");
    priv->pageSettings->setScriptEnabled(true);
    priv->pageSettings->setPluginsEnabled(true);
    priv->pageSettings->setLocalStorageEnabled(true);
#if ENABLE(TIZEN_WEB_AUDIO)
    priv->pageSettings->setWebAudioEnabled(true);
#endif
    priv->pageSettings->setOfflineWebApplicationCacheEnabled(true);
    priv->pageSettings->setUsesPageCache(true);
#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
    priv->pageSettings->setDeveloperExtrasEnabled(true);
#endif
#if ENABLE(TIZEN_ENCODING_DETECTOR_TRUE)
    priv->pageSettings->setUsesEncodingDetector(true);
#else
    priv->pageSettings->setUsesEncodingDetector(false);
#endif
#if ENABLE(TIZEN_PASSWORD_SHOW_PATCH)
    priv->pageSettings->setPasswordEchoEnabled(true);
    priv->pageSettings->setPasswordEchoDurationInSeconds(1);
#endif

    url = priv->pageSettings->userStyleSheetLocation();
    priv->settings.userStylesheet = eina_stringshare_add(url.string().utf8().data());

    priv->settings.encodingDefault = eina_stringshare_add
                                          (priv->pageSettings->defaultTextEncodingName().utf8().data());
    priv->settings.encodingCustom = 0;

    string = priv->pageSettings->localStorageDatabasePath();
    priv->settings.localStorageDatabasePath = eina_stringshare_add(string.string().utf8().data());

    priv->settings.fontMinimumSize = priv->pageSettings->minimumFontSize();
    priv->settings.fontMinimumLogicalSize = priv->pageSettings->minimumLogicalFontSize();
    priv->settings.fontDefaultSize = priv->pageSettings->defaultFontSize();
    priv->settings.fontMonospaceSize = priv->pageSettings->defaultFixedFontSize();

    string = priv->pageSettings->standardFontFamily();
    priv->settings.fontStandard = eina_stringshare_add(string.string().utf8().data());
    string = priv->pageSettings->cursiveFontFamily();
    priv->settings.fontCursive = eina_stringshare_add(string.string().utf8().data());
    string = priv->pageSettings->fixedFontFamily();
    priv->settings.fontMonospace = eina_stringshare_add(string.string().utf8().data());
    string = priv->pageSettings->fantasyFontFamily();
    priv->settings.fontFantasy = eina_stringshare_add(string.string().utf8().data());
    string = priv->pageSettings->serifFontFamily();
    priv->settings.fontSerif = eina_stringshare_add(string.string().utf8().data());
    string = priv->pageSettings->sansSerifFontFamily();
    priv->settings.fontSansSerif = eina_stringshare_add(string.string().utf8().data());

    priv->settings.autoLoadImages = priv->pageSettings->loadsImagesAutomatically();
    priv->settings.autoShrinkImages = priv->pageSettings->shrinksStandaloneImagesToFit();
    priv->settings.enableAutoResizeWindow = true;
    priv->settings.enableDeveloperExtras = priv->pageSettings->developerExtrasEnabled();
    priv->settings.enableScripts = priv->pageSettings->isScriptEnabled();
    priv->settings.enablePlugins = priv->pageSettings->arePluginsEnabled();
    priv->settings.enableFrameFlattening = priv->pageSettings->frameFlatteningEnabled();
#if ENABLE(TIZEN_ONSCROLL_EVENT_SUPPRESSION)
    priv->settings.enableOnscrollEventSuppression = priv->pageSettings->onscrollEventSuppressionEnabled();
#endif
#if !ENABLE(TIZEN_DAILY_UPVERSIONING)
    priv->settings.scriptsWindowOpen = priv->pageSettings->allowScriptsToCloseWindows();
#endif
    priv->settings.scriptsCanOpenWindows = priv->pageSettings->javaScriptCanOpenWindowsAutomatically();
#if ENABLE(TIZEN_WEBKIT_EFL_DRT)
    priv->settings.scriptsWindowClose = priv->pageSettings->allowScriptsToCloseWindows();
#endif
#if ENABLE(TIZEN_ONSCROLL_EVENT_SUPPRESSION)
    priv->settings.enableOnscrollEventSuppression = priv->pageSettings->onscrollEventSuppressionEnabled();
#endif
    priv->settings.scriptsCanCloseWindows = priv->pageSettings->allowScriptsToCloseWindows();
    priv->settings.resizableTextareas = priv->pageSettings->textAreasAreResizable();
    priv->settings.privateBrowsing = priv->pageSettings->privateBrowsingEnabled();
    priv->settings.caretBrowsing = priv->pageSettings->caretBrowsingEnabled();
    priv->settings.spatialNavigation = priv->pageSettings->isSpatialNavigationEnabled();
    priv->settings.localStorage = priv->pageSettings->localStorageEnabled();
#if ENABLE(TIZEN_WEB_AUDIO)
    priv->settings.webAudio = priv->pageSettings->webAudioEnabled();
#endif
    priv->settings.offlineAppCache = true; // XXX no function to read setting; this keeps the original setting
    priv->settings.pageCache = priv->pageSettings->usesPageCache();
    priv->settings.encodingDetector = priv->pageSettings->usesEncodingDetector();

    priv->settings.userAgent = ewk_settings_default_user_agent_get();

    // Since there's no scale separated from zooming in webkit-efl, this functionality of
    // viewport meta tag is implemented using zoom. When scale zoom is supported by webkit-efl,
    // this functionality will be modified by the scale zoom patch.
    priv->settings.zoomRange.minScale = zoomMinimum;
    priv->settings.zoomRange.maxScale = zoomMaximum;
    priv->settings.zoomRange.userScalable = true;
    priv->settings.devicePixelRatio = devicePixelRatio;

    priv->settings.domTimerInterval = priv->pageSettings->defaultMinDOMTimerInterval();

#if ENABLE(TIZEN_READER)
    priv->settings.enableReader = true;
#endif
#if ENABLE(TIZEN_PLUGIN_PARENT_WINDOW)
    priv->settings.parentWindow = 0;
#endif
#if ENABLE(TIZEN_CSS_FIXED_AS_ABSOLUTE)
    priv->settings.fixedAsAbsolute = false;
    priv->pageSettings->setFixedAsAbsoluteEnabled(false);
#endif
#if ENABLE(TIZEN_CSS_FIXED_FAST_PATH)
    priv->settings.fixedFastPath = true;
    priv->pageSettings->setFixedFastPathImprovementsEnabled(true);
#endif
#if ENABLE(TIZEN_AUTOFOCUS_BLOCK)
    priv->settings.showImeOnAutofocus = true;
#endif
#if ENABLE(TIZEN_GEOLOCATION)
    priv->settings.geolocation = 0;
    priv->pageSettings->setGeolocationEnabled(false);
#endif
#if ENABLE(TIZEN_FOCUS_RING)
    priv->settings.enableFocusRing = priv->pageSettings->isFocusRingEnabled();
#endif
    priv->settings.domTimerInterval = priv->pageSettings->defaultMinDOMTimerInterval();

    priv->main_frame = _ewk_view_core_frame_new(smartData, priv, 0).get();
    if (!priv->main_frame) {
        CRITICAL("Could not create main frame.");
        goto error_main_frame;
    }

    priv->history = ewk_history_new(static_cast<WebCore::BackForwardListImpl*>(priv->page->backForwardList()));
    if (!priv->history) {
        CRITICAL("Could not create history instance for view.");
        goto error_history;
    }

#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
    // ewk_view_inspector_server_start(9222);
#endif

#if USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    priv->compositingSurface = 0;
    priv->compositingActive = false;
    priv->compositor = nullptr;
#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
    priv->sharedCairoDevice = 0;
    priv->sharedCairoContext = 0;
#endif
    priv->pageSettings->setAcceleratedCompositingEnabled(true);
    priv->pageSettings->setAcceleratedCompositingFor3DTransformsEnabled(true);
    priv->pageSettings->setAcceleratedCompositingForAnimationEnabled(false);
    priv->pageSettings->setAcceleratedCompositingForVideoEnabled(true);
    priv->pageSettings->setAcceleratedCompositingForCanvasEnabled(true);
    priv->pageSettings->setAcceleratedCompositingForPluginsEnabled(false);
    priv->pageSettings->setWebGLEnabled(true);
#endif

#if ENABLE(TIZEN_FULLSCREEN_API)
    priv->pageSettings->setFullScreenEnabled(true);
#endif

    return priv;

error_history:
    // delete priv->main_frame; /* do not delete priv->main_frame */
error_main_frame:
error_settings:
    delete priv->page;
error_page:
    free(priv);
    return 0;
}

static void _ewk_view_priv_del(Ewk_View_Private_Data* priv)
{
    if (!priv)
        return;

#if ENABLE(TIZEN_ISF_PORT) 
    ecore_imf_shutdown();
#endif    

    /* do not delete priv->main_frame */

    free(priv->repaints.array);
    free(priv->scrolls.array);

    eina_stringshare_del(priv->settings.userAgent);
    eina_stringshare_del(priv->settings.userStylesheet);
    eina_stringshare_del(priv->settings.encodingDefault);
    eina_stringshare_del(priv->settings.encodingCustom);
    eina_stringshare_del(priv->settings.fontStandard);
    eina_stringshare_del(priv->settings.fontCursive);
    eina_stringshare_del(priv->settings.fontMonospace);
    eina_stringshare_del(priv->settings.fontFantasy);
    eina_stringshare_del(priv->settings.fontSerif);
    eina_stringshare_del(priv->settings.fontSansSerif);
    eina_stringshare_del(priv->settings.localStorageDatabasePath);

    if (priv->animatedZoom.animator)
        ecore_animator_del(priv->animatedZoom.animator);

    ewk_history_free(priv->history);

    delete priv->page;
#if USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    priv->compositor.clear();
    evas_object_del(priv->compositingSurface);
    priv->compositingSurface = 0;
    priv->compositingActive = false;
#endif
    free(priv);
}

/**
 * Checking specified HTMLPlugInElement if it is proper running plugin
 *
 * @param [in]  HTMLPlugInElement to check
 *
 * @return      PluginView's pointer representing running plugin, or 0 otherwise
 */
WebCore::PluginView* _check_for_running_plugin(WebCore::HTMLPlugInElement* pluginElement)
{
    if (!pluginElement)
        return 0;

    WebCore::Widget* widget  = pluginElement->pluginWidget();
    if (!widget || !widget->isPluginView())
        return 0;
    WebCore::PluginView* pluginView = static_cast<WebCore::PluginView*>(widget);
    if (pluginView && pluginView->isPluginStarted())
        return pluginView;
    return 0;
}

#if ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_NPAPI)
/**
 * Send TNPEvent to all plugins in specified Frame
 *
 * @param [in] frame
 * @param [in] pointer to TNPEvent which will be send to plugins
 */
void _send_event_to_all_plugins(WebCore::Frame* frame, void* data)
{
    // plugins can be created as object tag with data attribute or embed tag with src
    RefPtr<WebCore::HTMLCollection> objects = frame->document()->objects(); // /< getting all objects from current frame
    for (unsigned int i = 0; i < objects->length(); ++i) {
        WebCore::Node* node = objects->item(i);
        if (node) {
            WebCore::HTMLPlugInElement* pluginElement = static_cast<WebCore::HTMLPlugInElement*>(node);

            WebCore::PluginView* pluginView = _check_for_running_plugin(pluginElement);
            if (pluginView)
                pluginView->dispatchTNPEvent(static_cast<TNPEvent*>(data));
        }
    }

    RefPtr<WebCore::HTMLCollection> plugins = frame->document()->plugins();
    for (unsigned int i = 0; i < plugins->length(); ++i) {
        WebCore::Node* node = plugins->item(i);
        if (node) {
            WebCore::HTMLPlugInElement* pluginElement = static_cast<WebCore::HTMLPlugInElement*>(node);

            WebCore::PluginView* pluginView = _check_for_running_plugin(pluginElement);
            if (pluginView)
                pluginView->dispatchTNPEvent(static_cast<TNPEvent*>(data));
        }
    }
}
#endif // ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_NPAPI)

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
Evas_Object* ewk_plugin_store_add(Evas* e);

static Evas_Object* _ewk_view_plugin_store_add(Ewk_View_Smart_Data* smartData)
{
    Evas_Object* bs = ewk_plugin_store_add(smartData->base.evas);
    return bs;
}

Evas_Object* ewk_plugin_store_add(Evas* e)
{
    static Evas_Smart* smart = 0;

    if (!smart) {
#if ENABLE(TIZEN_SMART_CLASS_TYPE_STR)
        static Evas_Smart_Class sc = EVAS_SMART_CLASS_INIT_VERSION;
        const char* name = eina_stringshare_add("Ewk_Plugin_Store");
        sc.name = name;
#else
        static Evas_Smart_Class sc =
        EVAS_SMART_CLASS_INIT_NAME_VERSION("Ewk_Plugin_Store");
#endif
        evas_object_smart_clipped_smart_set(&sc);
        smart = evas_smart_class_new(&sc);
    }

    return evas_object_smart_add(e, smart);
}
#endif

static void _ewk_view_smart_add(Evas_Object* ewkView)
{
    const Evas_Smart* smart = evas_object_smart_smart_get(ewkView);
    const Evas_Smart_Class* smartClass = evas_smart_class_get(smart);
    const Ewk_View_Smart_Class* api = reinterpret_cast<const Ewk_View_Smart_Class*>(smartClass);
    EINA_SAFETY_ON_NULL_RETURN(api->backing_store_add);
    EWK_VIEW_SD_GET(ewkView, smartData);

    if (!smartData) {
        smartData = static_cast<Ewk_View_Smart_Data*>(calloc(1, sizeof(Ewk_View_Smart_Data)));
        if (!smartData) {
            CRITICAL("could not allocate Ewk_View_Smart_Data");
            return;
        }
        evas_object_smart_data_set(ewkView, smartData);
    }

    smartData->bg_color.r = 255;
    smartData->bg_color.g = 255;
    smartData->bg_color.b = 255;
    smartData->bg_color.a = 255;

    smartData->self = ewkView;
    smartData->_priv = _ewk_view_priv_new(smartData);
    smartData->api = api;

    _parent_sc.add(ewkView);

    if (!smartData->_priv)
        return;

    EWK_VIEW_PRIV_GET(smartData, priv);

    smartData->backing_store = api->backing_store_add(smartData);
    if (!smartData->backing_store) {
        ERR("Could not create backing store object.");
        return;
    }

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
    smartData->plugin_store = _ewk_view_plugin_store_add(smartData);
    if (!smartData->plugin_store) {
        ERR("Could not create plugin store object.");
        return;
    }
#endif

#if ENABLE(TIZEN_BG_RECT_SUPPORT)
    smartData->bg_rect.bg_rect = evas_object_rectangle_add(smartData->base.evas);
    ewk_view_bg_rect_color_set(ewkView, 255, 255, 255, 255);
    evas_object_smart_member_add(smartData->bg_rect.bg_rect, ewkView);
    evas_object_show(smartData->bg_rect.bg_rect);
#endif

    evas_object_smart_member_add(smartData->backing_store, ewkView);
    evas_object_show(smartData->backing_store);
    evas_object_pass_events_set(smartData->backing_store, true);

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
    evas_object_smart_member_add(smartData->plugin_store, ewkView);
    evas_object_show(smartData->plugin_store);
    // evas_object_pass_events_set(smartData->plugin_store, true);
#endif

    smartData->events_rect = evas_object_rectangle_add(smartData->base.evas);
    evas_object_color_set(smartData->events_rect, 0, 0, 0, 0);
    evas_object_smart_member_add(smartData->events_rect, ewkView);
    evas_object_show(smartData->events_rect);

    smartData->main_frame = ewk_frame_add(smartData->base.evas);
    if (!smartData->main_frame) {
        ERR("Could not create main frame object.");
        return;
    }

    if (!ewk_frame_init(smartData->main_frame, ewkView, priv->main_frame)) {
        ERR("Could not initialize main frme object.");
        evas_object_del(smartData->main_frame);
        smartData->main_frame = 0;

        delete priv->main_frame;
        priv->main_frame = 0;
        return;
    }

    evas_object_name_set(smartData->main_frame, "EWK_Frame:main");
    evas_object_smart_member_add(smartData->main_frame, ewkView);
    evas_object_show(smartData->main_frame);

#define CONNECT(s, c) evas_object_event_callback_add(ewkView, s, c, smartData)
    CONNECT(EVAS_CALLBACK_FOCUS_IN, _ewk_view_on_focus_in);
    CONNECT(EVAS_CALLBACK_FOCUS_OUT, _ewk_view_on_focus_out);
    CONNECT(EVAS_CALLBACK_MOUSE_WHEEL, _ewk_view_on_mouse_wheel);
    CONNECT(EVAS_CALLBACK_MOUSE_DOWN, _ewk_view_on_mouse_down);
    CONNECT(EVAS_CALLBACK_MOUSE_UP, _ewk_view_on_mouse_up);
    CONNECT(EVAS_CALLBACK_MOUSE_MOVE, _ewk_view_on_mouse_move);
    CONNECT(EVAS_CALLBACK_KEY_DOWN, _ewk_view_on_key_down);
    CONNECT(EVAS_CALLBACK_KEY_UP, _ewk_view_on_key_up);
#undef CONNECT
#if ENABLE(TIZEN_PRE_RENDERING_ENABLE)
    evas_object_smart_callback_add(ewkView, "pan,end", _ewk_view_on_pan_end, smartData);
#endif
}

static void _ewk_view_smart_del(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    Ewk_View_Private_Data* priv = smartData ? smartData->_priv : 0;

#if ENABLE(TIZEN_RECORDING_SURFACE)
    if (smartData->_priv->recordingSurfaceEnable) {
        smartData->_priv->recordingSurfaceSetState = RECORDING_SURFACE_SET_STATE_INIT;
        smartData->_priv->recordingSurfaceSetList = ewk_recording_surface_set_free(smartData->_priv->recordingSurfaceSetList);
        smartData->_priv->recordingSurfaceSetScrollState = false;
        smartData->_priv->recordingSurfaceSetLoadFinished = false;
    }
#endif

    ewk_view_stop(ewkView);
#if ENABLE(TIZEN_ISF_PORT)
    if (priv && priv->imContext) {
        ecore_imf_context_input_panel_hide(priv->imContext);
        ecore_imf_context_del(priv->imContext);
        priv->imContext = 0;
    }
#endif
#if ENABLE(TIZEN_INSTALL_CONTENT)
    WebCore::Page* page = EWKPrivate::corePage(ewkView);
    if (page) {
        WebCore::InstallContentClient* installContentClient = page->installContentClient();
        installContentClient->removeTempDir();
    }
#endif
#if !ENABLE(TIZEN_DESTROY_FIX)
    _parent_sc.del(ewkView);
#else
    evas_object_del(smartData->main_frame);
#endif
    if (priv)
        _ewk_view_priv_del(priv);
#if ENABLE(TIZEN_DESTROY_FIX)
    _parent_sc.del(ewkView);
#endif
}

static void _ewk_view_smart_resize(Evas_Object* ewkView, Evas_Coord w, Evas_Coord h)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
#endif
    // these should be queued and processed in calculate as well!
    evas_object_resize(smartData->backing_store, w, h);

    smartData->changed.size = true;

    _ewk_view_smart_changed(smartData);
}

static void _ewk_view_smart_move(Evas_Object* ewkView, Evas_Coord x, Evas_Coord y)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    smartData->changed.position = true;
    _ewk_view_smart_changed(smartData);
}

static void _ewk_view_smart_calculate(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->contents_resize);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->scrolls_process);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->repaints_process);
    Evas_Coord x, y, width, height;

    smartData->changed.any = false;

    if (!smartData->main_frame || !priv->main_frame)
        return;

    evas_object_geometry_get(ewkView, &x, &y, &width, &height);

    DBG("ewkView=%p geo=[%d, %d + %dx%d], changed: size=%hhu, "
        "scrolls=%zu, repaints=%zu",
        ewkView, x, y, width, height, smartData->changed.size,
        priv->scrolls.count, priv->repaints.count);

    if (smartData->changed.size && ((width != smartData->view.w) || (height != smartData->view.h))) {
        WebCore::FrameView* view = priv->main_frame->view();
        if (view) {
            view->resize(width, height);
            view->forceLayout();
            view->adjustViewSize();
        }
        evas_object_resize(smartData->main_frame, width, height);
        evas_object_resize(smartData->events_rect, width, height);
#if ENABLE(TIZEN_BG_RECT_SUPPORT)
        evas_object_resize(smartData->bg_rect.bg_rect, width, height);
#endif
        smartData->changed.frame_rect = true;
        smartData->view.w = width;
        smartData->view.h = height;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
#if ENABLE(TIZEN_BACKING_STORE_ROTATION_WITH_ZOOM_CHANGED_ISSUE)
        if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame)) {
            float scale = ewk_view_zoom_get(ewkView);
            ewk_view_repaint_add(ewkView, 0, 0, width / scale, height / scale);
        } else
#endif
        ewk_view_repaint_add(ewkView, 0, 0, width, height);
#else
        _ewk_view_repaint_add(priv, 0, 0, width, height);
#endif
#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
        if (priv->compositingActive) {
            evas_object_image_native_surface_set(priv->compositingSurface, 0);
            evas_object_image_size_set(priv->compositingSurface, width, height);

            priv->compositor->resize(priv->compositingSurface);

            evas_object_resize(priv->compositingSurface, width, height);

            ewk_view_mark_for_sync(ewkView, false);
        }
#endif
        // This callback is a good place e.g. to change fixed layout size (ewk_view_fixed_layout_size_set).
        evas_object_smart_callback_call(ewkView, "view,resized", 0);
    }
    smartData->changed.size = false;

    if (smartData->changed.position && ((x != smartData->view.x) || (y != smartData->view.y))) {
        evas_object_move(smartData->main_frame, x, y);
        evas_object_move(smartData->backing_store, x, y);
        evas_object_move(smartData->events_rect, x, y);
#if ENABLE(TIZEN_BG_RECT_SUPPORT)
        evas_object_move(smartData->bg_rect.bg_rect, x, y);
#endif
#if USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)
        if (priv->compositingSurface)
            evas_object_move(priv->compositingSurface, x, y);
#endif
        smartData->changed.frame_rect = true;
        smartData->view.x = x;
        smartData->view.y = y;
    }
    smartData->changed.position = false;

    if (!smartData->api->scrolls_process(smartData))
        ERR("failed to process scrolls.");
    _ewk_view_scrolls_flush(priv);

    if (!smartData->api->repaints_process(smartData))
        ERR("failed to process repaints.");

    if (smartData->changed.frame_rect) {
        WebCore::FrameView* view = priv->main_frame->view();
        view->frameRectsChanged(); /* force tree to get position from root */
        smartData->changed.frame_rect = false;
    }
}

static void _ewk_view_smart_show(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);

#if ENABLE(TIZEN_RECORDING_SURFACE)
    if (smartData->_priv->recordingSurfaceEnable) {
        unsigned int cnt = eina_list_count(smartData->_priv->recordingSurfaceSetList);

        if (smartData->_priv->recordingSurfaceSetLoadFinished && !cnt) {
            float zoom = ewk_view_zoom_get(ewkView);
            smartData->_priv->recordingSurfaceSetState =  RECORDING_SURFACE_SET_STATE_INIT;
            smartData->_priv->recordingSurfaceSetList = ewk_recording_surface_set_free(smartData->_priv->recordingSurfaceSetList);
            smartData->_priv->recordingSurfaceSetList = ewk_recording_surface_set_base_record(smartData->_priv->recordingSurfaceSetList, ewkView, zoom);
            smartData->_priv->recordingSurfaceSetState = RECORDING_SURFACE_SET_STATE_COMPLETE;
        }
    }
#endif

#if ENABLE(TIZEN_VIEW_ACTIVE_SET)
    ewk_view_active_set(ewkView, true);
#endif

    if (evas_object_clipees_get(smartData->base.clipper))
        evas_object_show(smartData->base.clipper);
    evas_object_show(smartData->backing_store);
}

static void _ewk_view_smart_hide(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);

#if ENABLE(TIZEN_RECORDING_SURFACE)
    if (smartData->_priv->recordingSurfaceEnable) {
        smartData->_priv->recordingSurfaceSetState = RECORDING_SURFACE_SET_STATE_INIT;
        smartData->_priv->recordingSurfaceSetList = ewk_recording_surface_set_free(smartData->_priv->recordingSurfaceSetList);
        smartData->_priv->recordingSurfaceSetScrollState = false;
        smartData->_priv->recordingSurfaceSetLoadFinished = false;
    }
#endif

    evas_object_hide(smartData->base.clipper);
    evas_object_hide(smartData->backing_store);

#if ENABLE(TIZEN_VIEW_ACTIVE_SET)
    ewk_view_active_set(ewkView, false);
#endif
}

static Eina_Bool _ewk_view_smart_contents_resize(Ewk_View_Smart_Data* smartData, int width, int height)
{
    return true;
}

static Eina_Bool _ewk_view_smart_zoom_set(Ewk_View_Smart_Data* smartData, float zoom, Evas_Coord centerX, Evas_Coord centerY)
{
#if ENABLE(TIZEN_SCALEPAGE_SUPPORT)
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (!ewk_frame_zoom_cairo_scaling_get(smartData->main_frame)) {

        float currentScaleFactor = ewk_view_scale_get(smartData->self);
        if (currentScaleFactor == -1)
            return false;

        int x, y;
        ewk_frame_scroll_pos_get(smartData->main_frame, &x, &y);

        x = static_cast<int>(((x + centerX) / currentScaleFactor) * zoom) - centerX;
        y = static_cast<int>(((y + centerY) / currentScaleFactor) * zoom) - centerY;

        priv->page->setPageScaleFactor(zoom, WebCore::LayoutPoint(x, y));

#if ENABLE(TIZEN_PLUGIN_EXT)
        /* update plugins position after weak zoom even if view's size and position were not changed
           to enusure plugins position after zoom bounce */
        smartData->changed.frame_rect = true;
        _ewk_view_smart_changed(smartData);
#endif

        return true;
    }
#endif

    double px, py;
    Evas_Coord x, y, width, height;
    Eina_Bool result;

    ewk_frame_scroll_size_get(smartData->main_frame, &width, &height);
    ewk_frame_scroll_pos_get(smartData->main_frame, &x, &y);

    if (width + smartData->view.w > 0)
        px = static_cast<double>(x + centerX) / (width + smartData->view.w);
    else
        px = 0.0;

    if (height + smartData->view.h > 0)
        py = static_cast<double>(y + centerY) / (height + smartData->view.h);
    else
        py = 0.0;

//#if ENABLE(TIZEN_REDUCES_REPAINTS_ON_ZOOM_SETTING)
//    bool needsRepaint = false;
//    float currentZoom = ewk_view_zoom_get(smartData->self);

//    if (fabs(zoom - currentZoom) >= zoomStepMinimum) {
//        needsRepaint = true;
//        result = ewk_frame_page_zoom_set(smartData->main_frame, zoom);
//    }
//#else
     result = ewk_frame_page_zoom_set(smartData->main_frame, zoom);
//#endif

    ewk_frame_scroll_size_get(smartData->main_frame, &width, &height);
    x = (width + smartData->view.w) * px - centerX;
    y = (height + smartData->view.h) * py - centerY;
#if ENABLE(TIZEN_SINGLE_BACKINGSTORE_ISSUE_WITH_ZOOM)
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
#endif

    ewk_frame_scroll_set(smartData->main_frame, x, y);
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame)) {
// #if ENABLE(TIZEN_REDUCES_REPAINTS_ON_ZOOM_SETTING)
//        if (needsRepaint)
// #endif
        _ewk_view_repaint_add(smartData->_priv, 0, 0, smartData->view.w / zoom, smartData->view.h / zoom,
                              x, y, zoom);
        smartData->changed.frame_rect = true;
        _ewk_view_smart_changed(smartData);
    }
#endif
    return result;
}

static void _ewk_view_smart_flush(Ewk_View_Smart_Data* smartData)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    _ewk_view_repaints_flush(priv);
    _ewk_view_scrolls_flush(priv);
}

static Eina_Bool _ewk_view_smart_pre_render_region(Ewk_View_Smart_Data* smartData, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height, float zoom)
{
    WRN("not supported by engine. smartData=%p area=%d,%d+%dx%d, zoom=%f",
        smartData, x, y, width, height, zoom);
    return false;
}

static Eina_Bool _ewk_view_smart_pre_render_relative_radius(Ewk_View_Smart_Data* smartData, unsigned int number, float zoom)
{
    WRN("not supported by engine. smartData=%p, n=%u zoom=%f",
        smartData, number, zoom);
    return false;
}

#if ENABLE(TIZEN_PRE_RENDERING_ENABLE)
static Eina_Bool _ewk_view_smart_pre_render_start(Ewk_View_Smart_Data* smartData, Eina_Bool forceToPrerender)
#else
static Eina_Bool _ewk_view_smart_pre_render_start(Ewk_View_Smart_Data* smartData)
#endif
{
    WRN("not supported by engine. smartData=%p", smartData);
    return false;
}

static void _ewk_view_smart_pre_render_cancel(Ewk_View_Smart_Data* smartData)
{
    WRN("not supported by engine. smartData=%p", smartData);
}

static void _ewk_view_zoom_animated_mark_stop(Ewk_View_Smart_Data* smartData)
{
    smartData->animated_zoom.zoom.start = 0.0;
    smartData->animated_zoom.zoom.end = 0.0;
    smartData->animated_zoom.zoom.current = 0.0;
}

static void _ewk_view_zoom_animated_finish(Ewk_View_Smart_Data* smartData)
{
    EWK_VIEW_PRIV_GET(smartData, priv);
    ecore_animator_del(priv->animatedZoom.animator);
    priv->animatedZoom.animator = 0;
    _ewk_view_zoom_animated_mark_stop(smartData);
    evas_object_smart_callback_call(smartData->self, "zoom,animated,end", 0);
}

static float _ewk_view_zoom_animated_current(Ewk_View_Private_Data* priv)
{
    double now = ecore_loop_time_get();
    double delta = now - priv->animatedZoom.time.start;

    if (delta > priv->animatedZoom.time.duration)
        delta = priv->animatedZoom.time.duration;
    if (delta < 0.0) // time went back, clock adjusted?
        delta = 0.0;

    delta /= priv->animatedZoom.time.duration;

    return ((priv->animatedZoom.zoom.range * delta)
            + priv->animatedZoom.zoom.start);
}

static Eina_Bool _ewk_view_zoom_animator_cb(void* data)
{
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    Evas_Coord centerX, centerY;
    EWK_VIEW_PRIV_GET(smartData, priv);
    double now = ecore_loop_time_get();

    centerX = priv->animatedZoom.center.x;
    centerY = priv->animatedZoom.center.y;

    // TODO: progressively center (cx, cy) -> (view.x + view.h/2, view.y + view.h/2)
    if (centerX >= smartData->view.w)
        centerX = smartData->view.w - 1;
    if (centerY >= smartData->view.h)
        centerY = smartData->view.h - 1;

    if ((now >= priv->animatedZoom.time.end)
        || (now < priv->animatedZoom.time.start)) {
        _ewk_view_zoom_animated_finish(smartData);
        ewk_view_zoom_set(smartData->self, priv->animatedZoom.zoom.end, centerX, centerY);
        smartData->api->sc.calculate(smartData->self);
        return false;
    }

    smartData->animated_zoom.zoom.current = _ewk_view_zoom_animated_current(priv);
    smartData->api->zoom_weak_set(smartData, smartData->animated_zoom.zoom.current, centerX, centerY);
    return true;
}

static void _ewk_view_zoom_animation_start(Ewk_View_Smart_Data* smartData)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    if (priv->animatedZoom.animator)
        return;
    priv->animatedZoom.animator = ecore_animator_add
                                       (_ewk_view_zoom_animator_cb, smartData);
}

static WebCore::ViewportAttributes _ewk_view_viewport_attributes_compute(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET(ewkView, smartData); // how to notify about failure?
    EWK_VIEW_PRIV_GET(smartData, priv);

    int desktop_width = 980;
    int device_dpi = WebCore::getDPI();

    WebCore::IntRect available_rect = enclosingIntRect(priv->page->chrome()->client()->pageRect());
    WebCore::IntRect device_rect = enclosingIntRect(priv->page->chrome()->client()->windowRect());

#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
    device_dpi = WebCore::getMobileDPI();
#endif

#if ENABLE(TIZEN_SUPPORT_VIEWPORT_FOR_NX300)
    device_dpi = 240; // NX300 needs to use 240 dpi in order to set mobile page.
#endif

    WebCore::ViewportAttributes attributes = WebCore::computeViewportAttributes(priv->viewportArguments, desktop_width, device_rect.width(), device_rect.height(), device_dpi, available_rect.size());
    WebCore::restrictMinimumScaleFactorToViewportSize(attributes, available_rect.size());
    WebCore::restrictScaleFactorToInitialScaleIfNotUserScalable(attributes);

#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
    const char* url = ewk_view_uri_get(ewkView);
    String problem_url(url);
    // FIXME: Emberwind is developed on fixed position value.
    // Therefore, if we do not revert dPR on it, game screen is to small to show full contents.
    if (problem_url.startsWith("http://operasoftware.github.com/Emberwind/")) {
        // revert applied devicePixelRatio
        attributes.layoutSize.setWidth((int)(attributes.layoutSize.width() * attributes.devicePixelRatio));
        attributes.layoutSize.setHeight((int)(attributes.layoutSize.height() * attributes.devicePixelRatio));
    }

    float device_width, device_height;
    ewk_view_device_size_get(ewkView, &device_width, &device_height);
    WebCore::ViewportAttributes opt_attributes = ewk_viewport_attributes_optimize(attributes, device_rect.width(), device_rect.height(), device_width, device_height);

    // FIXME : This code should be removed after finishing scale page patch.
    // Adjust zoom of tiled backing store to initialScale for now.
    Evas_Coord tw = defaultTileWidth;
#if ENABLE(TIZEN_TILE_SIZE_GET)
    ewk_view_tiled_tile_size_get(ewkView, &tw, 0);
#endif
    opt_attributes.initialScale = ROUNDED_ZOOM(tw, opt_attributes.initialScale);
    opt_attributes.minimumScale = ROUNDED_ZOOM(tw, opt_attributes.minimumScale);
    opt_attributes.maximumScale = ROUNDED_ZOOM(tw, opt_attributes.maximumScale);
    opt_attributes.devicePixelRatio = ROUNDED_ZOOM(tw, opt_attributes.devicePixelRatio);

    return opt_attributes;
#endif

    return attributes;
}

static Eina_Bool _ewk_view_smart_disable_render(Ewk_View_Smart_Data* smartData)
{
    WRN("not supported by engine. smartData=%p", smartData);
    return false;
}

static Eina_Bool _ewk_view_smart_enable_render(Ewk_View_Smart_Data* smartData)
{
    WRN("not supported by engine. smartData=%p", smartData);
    return false;
}

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
static Eina_Bool _ewk_view_smart_zoom_cairo_scaling_set(Ewk_View_Smart_Data* smartData, Eina_Bool value)
{
    return ewk_frame_zoom_cairo_scaling_set(smartData->main_frame, value);
}
#endif

#if ENABLE(TIZEN_WINDOW_CLOSE)
static void _ewk_view_smart_window_close(Ewk_View_Smart_Data* smartData)
{
    evas_object_smart_callback_call(smartData->self, "window,close", 0);
}
#endif

#if ENABLE(TIZEN_DYNAMIC_LOADED_PLUGINS) || ENABLE(TIZEN_ON_OFF_SPECIFIED_PLUGINS)
WebCore::PluginPackage* _ewk_view_plugin_for_mime_type(const Vector<WebCore::PluginPackage*> &pluginsDB, const char* mimeType)
{
    if (mimeType) {
        WTF::String key = WTF::String(mimeType).lower();

        Vector<WebCore::PluginPackage*, 2> pluginChoices;

        for (unsigned int i = 0; i < pluginsDB.size(); i++) {
            WebCore::PluginPackage* plugin = pluginsDB[i];

            if (plugin->mimeToDescriptions().contains(key))
                pluginChoices.append(plugin);
        }

        if (!pluginChoices.isEmpty()) {
            qsort(pluginChoices.data(), pluginChoices.size(), sizeof(WebCore::PluginPackage*), WebCore::PluginDatabase::preferredPluginCompare);
            return pluginChoices[0];
        }
    }
    return 0;
}

Eina_Bool _ewk_view_setting_enable_plugins_set(Eina_Bool enable)
{
    static Eina_Bool startApplication = true;

    // If we have disabled option "Run flash/enable plugins" on start an application we don't want to scan the directories to find plugins
    if (!enable) {
        if (startApplication)
            WebCore::PluginDatabase::installedPlugins(false); // do installedPlugins without scanning directories
        else // if we've disabled option "Run flash/enable plugins" in runtime of application
            // Plugins aren't being destroyed now. Plugins will be destroyed by Browser if any tab/pages won't have any flash elements
            return false;
    } else { // enables reading plugins from default directories
        WebCore::PluginDatabase* pluginDatabase = WebCore::PluginDatabase::installedPlugins(false);
        if (pluginDatabase && pluginDatabase->pluginDirectories().isEmpty())
            pluginDatabase->setPluginDirectories(WebCore::PluginDatabase::defaultPluginDirectories());
    }

    if (startApplication)
        startApplication = false;

    return true;
}

Eina_Bool _ewk_view_setting_enable_specified_plugin_set(Eina_Bool enable, const char* mimeType)
{
    if (!mimeType)
        return false;

    enable = !!enable;

    WebCore::PluginDatabase* pluginDatabase = WebCore::PluginDatabase::installedPlugins(false); // don't do scan

    if (!pluginDatabase)
        return false;

    if (!pluginDatabase->plugins().isEmpty()) { // this means that there are plugins working
        const Vector<WebCore::PluginPackage*> pluginsDB = pluginDatabase->plugins();
        WebCore::PluginPackage* pluginForMime = _ewk_view_plugin_for_mime_type(pluginsDB, mimeType);
        if (pluginForMime)
            pluginForMime->setEnabled(enable);
    }

#if ENABLE(TIZEN_DYNAMIC_LOADED_PLUGINS) && ENABLE(TIZEN_ON_OFF_SPECIFIED_PLUGINS)
    // store info in hash map for situation that plugins will be unloaded and loaded again
    pluginDatabase->setSpecifiedPluginEnabled(WTF::String(mimeType), enable);
#endif
    return true;
}
#endif

#if ENABLE(TIZEN_FIRST_PAINT_NOTI)
static void _ewk_view_first_paint_noti(void* data, Evas_Object* ewkView, void* ev)
{
    Ewk_View_Smart_Data* smartData = (Ewk_View_Smart_Data*) data;
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    /* dispatchDidFirstVisuallyNonEmptyLayout will set priv->flags.viewCleared to TRUE */
    if (priv->flags.viewCleared) {
        evas_object_smart_callback_call(smartData->self, "paint,first", 0);
        evas_object_smart_callback_del(ewkView, "paint,first", _ewk_view_first_paint_noti);
    }
}
#endif

#if ENABLE(TIZEN_VIEW_ACTIVE_SET)
static Eina_Bool _ewk_view_smart_active_set(Ewk_View_Smart_Data* smartData, Eina_Bool value)
{
    WRN("not supported by engine. smartData=%p", smartData);
    return false;
}
#endif

/**
 * Sending document loaded event to all plugins in specified view
 *
 * @param [in] view object
 */
void _ewk_view_send_document_loaded_to_plugins(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN) && ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_NPAPI)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    TNPEvent tnpevent;
    tnpevent.type = TNPDocumentLoaded;

    _iterate_frames(priv->main_frame, _send_event_to_all_plugins, &tnpevent);
#else
    LOG_ERROR("TIZEN_EVAS_OBJECT_PLUGIN or netscape api or tizen npapi are disabled. \n");
#endif
}

////////////////////////////////////

Eina_Bool ewk_view_base_smart_set(Ewk_View_Smart_Class* api)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(api, false);

    if (api->version != EWK_VIEW_SMART_CLASS_VERSION) {
        EINA_LOG_CRIT
            ("Ewk_View_Smart_Class %p is version %lu while %lu was expected.",
            api, api->version, EWK_VIEW_SMART_CLASS_VERSION);
        return false;
    }

    if (EINA_UNLIKELY(!_parent_sc.add))
        evas_object_smart_clipped_smart_set(&_parent_sc);

    evas_object_smart_clipped_smart_set(&api->sc);
    api->sc.add = _ewk_view_smart_add;
    api->sc.del = _ewk_view_smart_del;
    api->sc.resize = _ewk_view_smart_resize;
    api->sc.move = _ewk_view_smart_move;
    api->sc.calculate = _ewk_view_smart_calculate;
    api->sc.show = _ewk_view_smart_show;
    api->sc.hide = _ewk_view_smart_hide;
#if ENABLE(TIZEN_SMART_CLASS_TYPE_STR)
    api->sc.data = eina_stringshare_add("EWK_View"); /* used by type checking */
#else
    api->sc.data = ewkViewTypeString; /* used by type checking */
#endif
#if !ENABLE(TIZEN_DAILY_UPVERSIONING)
    api->sc.callbacks = _ewk_view_callback_names;
#endif
    api->contents_resize = _ewk_view_smart_contents_resize;
    api->zoom_set = _ewk_view_smart_zoom_set;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    api->zoom_cairo_scaling_set = _ewk_view_smart_zoom_cairo_scaling_set;
#endif
    api->flush = _ewk_view_smart_flush;
    api->pre_render_region = _ewk_view_smart_pre_render_region;
    api->pre_render_relative_radius = _ewk_view_smart_pre_render_relative_radius;
    api->pre_render_start = _ewk_view_smart_pre_render_start;
    api->pre_render_cancel = _ewk_view_smart_pre_render_cancel;
    api->disable_render = _ewk_view_smart_disable_render;
    api->enable_render = _ewk_view_smart_enable_render;
#if ENABLE(TIZEN_VIEW_ACTIVE_SET)
    api->active_set = _ewk_view_smart_active_set;
#endif

    api->focus_in = _ewk_view_smart_focus_in;
    api->focus_out = _ewk_view_smart_focus_out;
    api->mouse_wheel = _ewk_view_smart_mouse_wheel;
    api->mouse_down = _ewk_view_smart_mouse_down;
    api->mouse_up = _ewk_view_smart_mouse_up;
    api->mouse_move = _ewk_view_smart_mouse_move;
    api->key_down = _ewk_view_smart_key_down;
    api->key_up = _ewk_view_smart_key_up;

    api->add_console_message = _ewk_view_smart_add_console_message;
    api->run_javascript_alert = _ewk_view_smart_run_javascript_alert;
    api->run_javascript_confirm = _ewk_view_smart_run_javascript_confirm;
    api->run_javascript_prompt = _ewk_view_smart_run_javascript_prompt;
    api->should_interrupt_javascript = _ewk_view_smart_should_interrupt_javascript;

#if ENABLE(TIZEN_WINDOW_CLOSE)
    api->window_close = _ewk_view_smart_window_close;
#endif
    return true;
}

void ewk_view_fixed_layout_size_set(Evas_Object* ewkView, Evas_Coord width, Evas_Coord height)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    WebCore::FrameView* view = priv->main_frame->view();
    if (!view)
        return;

    WebCore::IntSize layoutSize(width, height);
#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
    if (priv->viewportAttributes.width != width || priv->viewportAttributes.height != height) {
        priv->viewportAttributes.width = width;
        priv->viewportAttributes.height = height;
    }
#endif
    if (layoutSize.width() <= 0 && layoutSize.height() <= 0) {
        if (!view->useFixedLayout())
            return;
        view->setUseFixedLayout(false);
    } else {
        WebCore::IntSize fixedLayoutSize = view->fixedLayoutSize();
        if (fixedLayoutSize == layoutSize)
            return;
        view->setFixedLayoutSize(layoutSize);
        view->setUseFixedLayout(true);
    }

    view->setNeedsLayout();
}

void ewk_view_fixed_layout_size_get(const Evas_Object* ewkView, Evas_Coord* width, Evas_Coord* height)
{
    if (width)
        *width = 0;
    if (height)
        *height = 0;
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    WebCore::FrameView* view = priv->main_frame->view();
    if (view->useFixedLayout()) {
        WebCore::IntSize size = view->fixedLayoutSize();
        if (width)
            *width = size.width();
        if (height)
            *height = size.height();
    }
}

void ewk_view_theme_set(Evas_Object* ewkView, const char* path)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    if (!eina_stringshare_replace(&priv->settings.theme, path))
        return;

    WebCore::FrameView* view = priv->main_frame->view();
    if (view) {
        view->setEdjeTheme(WTF::String(path));
        priv->page->theme()->themeChanged();
    }

}

const char* ewk_view_theme_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->settings.theme;
}

Evas_Object* ewk_view_frame_main_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    return smartData->main_frame;
}

Evas_Object* ewk_view_frame_focused_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    WebCore::Frame* core = priv->page->focusController()->focusedFrame();
    if (!core)
        return 0;

    WebCore::FrameLoaderClientEfl* client = static_cast<WebCore::FrameLoaderClientEfl*>(core->loader()->client());
    if (!client)
        return 0;
    return client->webFrame();
}

Eina_Bool ewk_view_uri_set(Evas_Object* ewkView, const char* uri)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_uri_set(smartData->main_frame, uri);
}

const char* ewk_view_uri_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    return ewk_frame_uri_get(smartData->main_frame);
}

const char* ewk_view_title_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    return ewk_frame_title_get(smartData->main_frame);
}

Eina_Bool ewk_view_editable_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_editable_get(smartData->main_frame);
}

void ewk_view_bg_color_set(Evas_Object* ewkView, int red, int green, int blue, int alpha)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->bg_color_set);

    if (alpha < 0) {
        WRN("Alpha less than zero (%d).", alpha);
        alpha = 0;
    } else if (alpha > 255) {
        WRN("Alpha is larger than 255 (%d).", alpha);
        alpha = 255;
    }

#define CHECK_PREMUL_COLOR(color, alpha)                                        \
    if (color < 0) {                                                        \
        WRN("Color component " #color " is less than zero (%d).", color);         \
        color = 0;                                                          \
    } else if (color > alpha) {                                                 \
        WRN("Color component " #color " is greater than alpha (%d, alpha=%d).", \
            color, alpha);                                                      \
        color = alpha;                                                          \
    }
    CHECK_PREMUL_COLOR(red, alpha);
    CHECK_PREMUL_COLOR(green, alpha);
    CHECK_PREMUL_COLOR(blue, alpha);
#undef CHECK_PREMUL_COLOR

    smartData->bg_color.r = red;
    smartData->bg_color.g = green;
    smartData->bg_color.b = blue;
    smartData->bg_color.a = alpha;

    smartData->api->bg_color_set(smartData, red, green, blue, alpha);

    WebCore::FrameView* view = smartData->_priv->main_frame->view();
    if (view) {
        WebCore::Color color;

        if (!alpha)
            color = WebCore::Color(0, 0, 0, 0);
        else if (alpha == 255)
            color = WebCore::Color(red, green, blue, alpha);
        else
            color = WebCore::Color(red * 255 / alpha, green * 255 / alpha, blue * 255 / alpha, alpha);

        view->updateBackgroundRecursively(color, !alpha);
    }
}

void ewk_view_bg_color_get(const Evas_Object* ewkView, int* red, int* green, int* blue, int* alpha)
{
    if (red)
        *red = 0;
    if (green)
        *green = 0;
    if (blue)
        *blue = 0;
    if (alpha)
        *alpha = 0;
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    if (red)
        *red = smartData->bg_color.r;
    if (green)
        *green = smartData->bg_color.g;
    if (blue)
        *blue = smartData->bg_color.b;
    if (alpha)
        *alpha = smartData->bg_color.a;
}

#if ENABLE(TIZEN_BG_RECT_SUPPORT)
/**
 * Set view's background rect color
 *
 * This is used for setting the color of the rectangle behind the view. Unlike
 * what is done in ewk_view_bg_color_set(), this color is not passed to WebCore.
 * It's sole purpose is instead to put a rectangle behind the view in order to
 * be possible to have different backgrounds for bouncer effects and for areas
 * not rendered yet.
 *
 * Just as in Evas, colors are pre-multiplied, so 50% red is
 * (128, 0, 0, 128) and not (255, 0, 0, 128)!
 *
 * @param ewkView view object to change.
 * @param r red component.
 * @param g green component.
 * @param b blue component.
 * @param a transparency.
 */
void ewk_view_bg_rect_color_set(Evas_Object* ewkView, int r, int g, int b, int a)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->bg_rect.bg_rect);

    if (a < 0) {
        WRN("Alpha less than zero (%d).", a);
        a = 0;
    } else if (a > 255) {
        WRN("Alpha is larger than 255 (%d).", a);
        a = 255;
    }

#define CHECK_PREMUL_COLOR(c, a)                                        \
    if (c < 0) {                                                        \
        WRN("Color component "#c" is less than zero (%d).", c);         \
        c = 0;                                                          \
    } else if (c > a) {                                                 \
        WRN("Color component "#c" is greater than alpha (%d, alpha=%d).", \
            c, a);                                                      \
        c = a;                                                          \
    }
    CHECK_PREMUL_COLOR(r, a);
    CHECK_PREMUL_COLOR(g, a);
    CHECK_PREMUL_COLOR(b, a);
#undef CHECK_PREMUL_COLOR

    smartData->bg_rect.color.r = r;
    smartData->bg_rect.color.g = g;
    smartData->bg_rect.color.b = b;
    smartData->bg_rect.color.a = a;
    evas_object_color_set(smartData->bg_rect.bg_rect, smartData->bg_rect.color.r, smartData->bg_rect.color.g,
            smartData->bg_rect.color.b, smartData->bg_rect.color.a);
}

/**
 * Get view's background rect color
 *
 * This is used for getting the color of the rectangle behind the view. Unlike
 * what is done in ewk_view_bg_color_get(), this color is not passed to WebCore.
 * It's sole purpose is instead to put a rectangle behind the view in order to
 * be possible to have different backgrounds for bouncer effects and for areas
 * not rendered yet.
 *
 * Just as in Evas, colors are pre-multiplied, so 50% red is
 * (128, 0, 0, 128) and not (255, 0, 0, 128)!
 *
 * @param ewkView view object to query.
 * @param r where to return red color component.
 * @param g where to return green color component.
 * @param b where to return blue color component.
 * @param a where to return alpha value.
 */
void ewk_view_bg_rect_color_get(const Evas_Object* ewkView, int* r, int* g, int* b, int* a)
{
    if (r)
        *r = 0;
    if (g)
        *g = 0;
    if (b)
        *b = 0;
    if (a)
        *a = 0;
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    if (r)
        *r = smartData->bg_rect.color.r;
    if (g)
        *g = smartData->bg_rect.color.g;
    if (b)
        *b = smartData->bg_rect.color.b;
    if (a)
        *a = smartData->bg_rect.color.a;
}
#endif

/**
 * Search the given text string in document.
 *
 * @param ewkView view object where to search text.
 * @param string reference string to search.
 * @param case_sensitive if search should be case sensitive or not.
 * @param forward if search is from cursor and on or backwards.
 * @param wrap if search should wrap at end.
 *
 * @return @c true if found, @c false if not or failure.
 */
Eina_Bool ewk_view_text_search(const Evas_Object* ewkView, const char* string, Eina_Bool caseSensitive, Eina_Bool forward, Eina_Bool wrap)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(string, false);
    WTF::TextCaseSensitivity sensitive;
    WebCore::FindDirection direction;

    if (caseSensitive)
        sensitive = WTF::TextCaseSensitive;
    else
        sensitive = WTF::TextCaseInsensitive;

    if (forward)
        direction = WebCore::FindDirectionForward;
    else
        direction = WebCore::FindDirectionBackward;

    return priv->page->findString(String::fromUTF8(string), sensitive, direction, wrap);
}

/**
 * Mark matches the given text string in document.
 *
 * @param ewkView view object where to search text.
 * @param string reference string to match.
 * @param caseSensitive if match should be case sensitive or not.
 * @param heightighlight if matches should be highlighted.
 * @param limit maximum amount of matches, or zero to unlimited.
 *
 * @return number of matches.
 */
unsigned int ewk_view_text_matches_mark(Evas_Object* ewkView, const char* string, Eina_Bool caseSensitive, Eina_Bool highlight, unsigned int limit)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(string, 0);
    WTF::TextCaseSensitivity sensitive;

    if (caseSensitive)
        sensitive = WTF::TextCaseSensitive;
    else
        sensitive = WTF::TextCaseInsensitive;

    return priv->page->markAllMatchesForText(String::fromUTF8(string), sensitive, highlight, limit);
}

Eina_Bool ewk_view_text_matches_unmark_all(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    priv->page->unmarkAllTextMatches();
    return true;
}

Eina_Bool ewk_view_text_matches_highlight_set(Evas_Object* ewkView, Eina_Bool highlight)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_text_matches_highlight_set(smartData->main_frame, highlight);
}

Eina_Bool ewk_view_text_matches_highlight_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_text_matches_highlight_get(smartData->main_frame);
}

Eina_Bool ewk_view_editable_set(Evas_Object* ewkView, Eina_Bool editable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_editable_set(smartData->main_frame, editable);
}

char* ewk_view_selection_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    CString selectedString = priv->page->focusController()->focusedOrMainFrame()->editor()->selectedText().utf8();
    if (selectedString.isNull())
        return 0;
    return strdup(selectedString.data());
}

static Eina_Bool _ewk_view_editor_command(Ewk_View_Private_Data* priv, const char* command, const char* value = 0)
{
    return priv->page->focusController()->focusedOrMainFrame()->editor()->command(WTF::String::fromUTF8(command)).execute(WTF::String::fromUTF8(value));
}

Eina_Bool ewk_view_execute_editor_command(Evas_Object* ewkView, const Ewk_Editor_Command command, const char* value)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    switch (command) {
    case EWK_EDITOR_COMMAND_INSERT_IMAGE:
        return _ewk_view_editor_command(priv, "InsertImage", value);
    case EWK_EDITOR_COMMAND_INSERT_TEXT:
        return _ewk_view_editor_command(priv, "InsertText", value);
    case EWK_EDITOR_COMMAND_SELECT_NONE:
        return _ewk_view_editor_command(priv, "Unselect");
    case EWK_EDITOR_COMMAND_SELECT_ALL:
        return _ewk_view_editor_command(priv, "SelectAll");
    case EWK_EDITOR_COMMAND_SELECT_PARAGRAPH:
        return _ewk_view_editor_command(priv, "SelectParagraph");
    case EWK_EDITOR_COMMAND_SELECT_SENTENCE:
        return _ewk_view_editor_command(priv, "SelectSentence");
    case EWK_EDITOR_COMMAND_SELECT_LINE:
        return _ewk_view_editor_command(priv, "SelectLine");
    case EWK_EDITOR_COMMAND_SELECT_WORD:
        return _ewk_view_editor_command(priv, "SelectWord");
#if ENABLE(TIZEN_EDITOR_COMMAND)
    case EWK_EDITOR_COMMAND_TOGGLE_BOLD:
        return _ewk_view_editor_command(priv, "ToggleBold");
    case EWK_EDITOR_COMMAND_TOGGLE_ITALIC:
        return _ewk_view_editor_command(priv, "ToggleItalic");
    case EWK_EDITOR_COMMAND_TOGGLE_UNDERLINE:
        return _ewk_view_editor_command(priv, "ToggleUnderline");
    case EWK_EDITOR_COMMAND_UNDO:
        return _ewk_view_editor_command(priv, "Undo");
    case EWK_EDITOR_COMMAND_REDO:
        return _ewk_view_editor_command(priv, "Redo");
    case EWK_EDITOR_COMMAND_INDENT:
        return _ewk_view_editor_command(priv, "Indent");
    case EWK_EDITOR_COMMAND_OUTDENT:
        return _ewk_view_editor_command(priv, "Outdent");
    case EWK_EDITOR_COMMAND_INSERT_ORDEREDLIST:
        return _ewk_view_editor_command(priv, "InsertOrderedList");
    case EWK_EDITOR_COMMAND_INSERT_UNORDEREDLIST:
        return _ewk_view_editor_command(priv, "InsertUnorderedList");
    case EWK_EDITOR_COMMAND_INSERT_PARAGRAPH:
        return _ewk_view_editor_command(priv, "InsertParagraph");
    case EWK_EDITOR_COMMAND_ALIGN_CENTER:
        return _ewk_view_editor_command(priv, "AlignCenter");
    case EWK_EDITOR_COMMAND_ALIGN_JUSTIFIED:
        return _ewk_view_editor_command(priv, "AlignJustified");
    case EWK_EDITOR_COMMAND_ALIGN_LEFT:
        return _ewk_view_editor_command(priv, "AlignLeft");
    case EWK_EDITOR_COMMAND_ALIGN_RIGHT:
        return _ewk_view_editor_command(priv, "AlignRight");
    case EWK_EDITOR_COMMAND_BACKCOLOR:
        return _ewk_view_editor_command(priv, "BackColor", value);
    case EWK_EDITOR_COMMAND_FORECOLOR:
        return _ewk_view_editor_command(priv, "ForeColor", value);
    case EWK_EDITOR_COMMAND_FONTSIZE:
        return _ewk_view_editor_command(priv, "FontSize", value);
    case EWK_EDITOR_COMMAND_INSERT_HTML:
        return _ewk_view_editor_command(priv, "InsertHTML", value);
    case EWK_EDITOR_COMMAND_MOVE_TO_BEGINNING_OF_DOCUMENT:
        return _ewk_view_editor_command(priv, "MoveToBeginningOfDocument");
#endif // ENABLE(TIZEN_EDITOR_COMMAND)
    default:
        return false;
    }
}

Eina_Bool ewk_view_context_menu_forward_event(Evas_Object* ewkView, const Evas_Event_Mouse_Down* downEvent)
{
#if ENABLE(CONTEXT_MENUS)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    Eina_Bool mouse_press_handled = false;

    priv->page->contextMenuController()->clearContextMenu();
    WebCore::Frame* mainFrame = priv->page->mainFrame();
    Evas_Coord x, y;
    evas_object_geometry_get(smartData->self, &x, &y, 0, 0);

#if ENABLE(TIZEN_SMART_FOCUSING)
    float zoom = 1.0;
    if (ewk_view_zoom_cairo_scaling_get(ewkView))
        zoom = ewk_view_zoom_get(ewkView);

    Evas_Event_Mouse_Down ev1 = *downEvent;
    ev1.canvas.x = ev1.canvas.x / zoom;
    ev1.canvas.y = ev1.canvas.y / zoom;
    WebCore::PlatformMouseEvent event(&ev1, WebCore::IntPoint(x / zoom, y / zoom));

    WebCore::CSmartFocus smartFocus(mainFrame->view());
    WebCore::IntPoint wndPoint(ev1.canvas.x - x / zoom, ev1.canvas.y - y / zoom);
    WebCore::IntPoint smart_point = smartFocus.getSmartTouchLocation(wndPoint);
    smart_point.move(x / zoom, y / zoom);

    ev1.canvas.x = smart_point.x();
    ev1.canvas.y = smart_point.y();
#else // ENABLE(TIZEN_SMART_FOCUSING)
    WebCore::PlatformMouseEvent event(downEvent, WebCore::IntPoint(x, y));
#endif

#if !ENABLE(TIZEN_LABEL_OVER_INPUTFIELD_FIX)
    if (mainFrame->view()) {
        mouse_press_handled =
            mainFrame->eventHandler()->handleMousePressEvent(event);
    }
#endif

    if (mainFrame->eventHandler()->sendContextMenuEvent(event))
        return false;

    WebCore::ContextMenu* coreMenu =
        priv->page->contextMenuController()->contextMenu();
    if (!coreMenu) {
        // WebCore decided not to create a context menu, return true if event
        // was handled by handleMouseReleaseEvent
#if ENABLE(TIZEN_LABEL_OVER_INPUTFIELD_FIX)
        if (mainFrame->view())
            mouse_press_handled = mainFrame->eventHandler()->handleMousePressEvent(event);
#endif
        return mouse_press_handled;
    }

    return true;
#else
    return false;
#endif
}

double ewk_view_load_progress_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, -1.0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, -1.0);
    return priv->page->progress()->estimatedProgress();
}

Eina_Bool ewk_view_stop(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    evas_object_smart_callback_call(ewkView, "load,stop", 0);
    return ewk_frame_stop(smartData->main_frame);
}

Eina_Bool ewk_view_reload(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_reload(smartData->main_frame);
}

Eina_Bool ewk_view_reload_full(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_reload_full(smartData->main_frame);
}

Eina_Bool ewk_view_back(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_back(smartData->main_frame);
}

Eina_Bool ewk_view_forward(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_forward(smartData->main_frame);
}

Eina_Bool ewk_view_load_in_progress(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_LOADING_STATE_CHECK)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_load_in_progress(smartData->main_frame);
#else
    LOG_ERROR("TIZEN_LOADING_STATE_CHECK is disabled. \n");
    return false;
#endif
}

Eina_Bool ewk_view_contents_set(Evas_Object* ewkView, const char* contents, size_t contents_size, const char* mime_type, const char* encoding, const char* base_uri)
{
#if ENABLE(TIZEN_CONTENTS_SET)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_contents_set(smartData->main_frame, (char*)contents, contents_size, mime_type, encoding, base_uri);
#else
    LOG_ERROR("TIZEN_CONTENTS_SET is disabled. \n");
    return false;
#endif
}

Eina_Bool ewk_view_navigate(Evas_Object* ewkView, int steps)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_navigate(smartData->main_frame, steps);
}

Eina_Bool ewk_view_back_possible(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_back_possible(smartData->main_frame);
}

Eina_Bool ewk_view_forward_possible(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_forward_possible(smartData->main_frame);
}

Eina_Bool ewk_view_navigate_possible(Evas_Object* ewkView, int steps)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_navigate_possible(smartData->main_frame, steps);
}

Eina_Bool ewk_view_history_enable_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return static_cast<WebCore::BackForwardListImpl*>(priv->page->backForwardList())->enabled();
}

Eina_Bool ewk_view_history_enable_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    static_cast<WebCore::BackForwardListImpl*>(priv->page->backForwardList())->setEnabled(enable);
    return true;
}

Ewk_History* ewk_view_history_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    if (!static_cast<WebCore::BackForwardListImpl*>(priv->page->backForwardList())->enabled()) {
        ERR("asked history, but it's disabled! Returning 0!");
        return 0;
    }
    return priv->history;
}

float ewk_view_zoom_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, -1.0);

#if ENABLE(TIZEN_SCALEPAGE_SUPPORT)
    if (!ewk_frame_zoom_cairo_scaling_get(smartData->main_frame))
        return ewk_view_scale_get(ewkView);
#endif
    return ewk_frame_page_zoom_get(smartData->main_frame);
}

Eina_Bool ewk_view_zoom_set(Evas_Object* ewkView, float zoom, Evas_Coord centerX, Evas_Coord centerY)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET(smartData, priv);

    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->zoom_set, false);

    Eina_Bool ret = true;
#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING)
    WebCore::FrameView* view = priv->main_frame->view();
    view->clearDelayedUpdateRegions();
#endif
    if (!priv->settings.zoomRange.userScalable) {
        WRN("userScalable is false");
        return false;
    }

    if (zoom < priv->settings.zoomRange.minScale) {
        WRN("zoom level is < %f : %f", (double)priv->settings.zoomRange.minScale, (double)zoom);
#if ENABLE(TIZEN_FIX_MESH_TILE_ISSUE)
        zoom = priv->settings.zoomRange.minScale;
        ret = false;
#else
        return false;
#endif
    }
    if (zoom > priv->settings.zoomRange.maxScale) {
        WRN("zoom level is > %f : %f", (double)priv->settings.zoomRange.maxScale, (double)zoom);
#if ENABLE(TIZEN_FIX_MESH_TILE_ISSUE)
        zoom = priv->settings.zoomRange.maxScale;
        ret = false;
#else
        return false;
#endif
    }

#if USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    if (priv->compositingActive) {
        priv->compositor->setZoom(zoom);
        ewk_view_mark_for_sync(ewkView, false);
    }
#endif // USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    _ewk_view_zoom_animated_mark_stop(smartData);

#if ENABLE(TIZEN_RECORDING_SURFACE)
    if (priv->recordingSurfaceEnable && priv->recordingSurfaceSetLoadFinished) {
        priv->recordingSurfaceSetState = RECORDING_SURFACE_SET_STATE_INIT;
        priv->recordingSurfaceSetList = ewk_recording_surface_set_free(priv->recordingSurfaceSetList);
        priv->recordingSurfaceSetList = ewk_recording_surface_set_base_record(priv->recordingSurfaceSetList, ewkView, zoom);
        priv->recordingSurfaceSetState = RECORDING_SURFACE_SET_STATE_COMPLETE;
        return smartData->api->zoom_set(smartData, zoom, centerX, centerY);
    }
#if ENABLE(TIZEN_FIX_MESH_TILE_ISSUE)
        return ret & smartData->api->zoom_set(smartData, zoom, centerX, centerY);
#else
        return smartData->api->zoom_set(smartData, zoom, centerX, centerY);
#endif
#else
#if ENABLE(TIZEN_FIX_MESH_TILE_ISSUE)
    ret = ret & smartData->api->zoom_set(smartData, zoom, centerX, centerY);
#if ENABLE(TIZEN_PRE_RENDERING_ENABLE)
    ewk_view_pre_render_start(ewkView);
#endif
#if ENABLE(TIZEN_RECORDING_SURFACE)
    ewk_view_recording_surface_start(ewkView);
#endif
    return ret;
#else
    return smartData->api->zoom_set(smartData, zoom, centerX, centerY);
#endif
#endif // ENABLE(TIZEN_RECORDING_SURFACE)
}

float ewk_view_page_zoom_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, -1.0);
    return ewk_frame_page_zoom_get(smartData->main_frame);
}

Eina_Bool ewk_view_page_zoom_set(Evas_Object* ewkView, float pageZoomFactor)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_page_zoom_set(smartData->main_frame, pageZoomFactor);
}

float ewk_view_scale_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, -1.0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, -1.0);
    return priv->page->pageScaleFactor();
}

Eina_Bool ewk_view_scale_set(Evas_Object* ewkView, float scaleFactor, Evas_Coord scrollX, Evas_Coord scrollY)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    float currentScaleFactor = ewk_view_scale_get(ewkView);
    if (currentScaleFactor == -1)
        return false;

    priv->page->setPageScaleFactor(scaleFactor, WebCore::LayoutPoint(scrollX, scrollY));
    return true;
}

float ewk_view_text_zoom_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, -1.0);
    return ewk_frame_text_zoom_get(smartData->main_frame);
}

Eina_Bool ewk_view_text_zoom_set(Evas_Object* ewkView, float textZoomFactor)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return ewk_frame_text_zoom_set(smartData->main_frame, textZoomFactor);
}

Eina_Bool ewk_view_zoom_weak_smooth_scale_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    return smartData->zoom_weak_smooth_scale;
}

void ewk_view_zoom_weak_smooth_scale_set(Evas_Object* ewkView, Eina_Bool smoothScale)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    smoothScale = !!smoothScale;
    if (smartData->zoom_weak_smooth_scale == smoothScale)
        return;
    smartData->zoom_weak_smooth_scale = smoothScale;
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->zoom_weak_smooth_scale_set);
    smartData->api->zoom_weak_smooth_scale_set(smartData, smoothScale);
}

Eina_Bool ewk_view_zoom_weak_set(Evas_Object* ewkView, float zoom, Evas_Coord centerX, Evas_Coord centerY)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET(smartData, priv);

    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, EINA_FALSE);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->zoom_weak_set, EINA_FALSE);

#if ENABLE(TIZEN_WEAK_ZOOM_POSITION)
    zoom = ROUNDED_ZOOM(defaultTileWidth, zoom);
#endif

#if ENABLE(TIZEN_BG_RECT_SUPPORT)
    double limit_max_zoom_level = priv->settings.zoomRange.maxScale * (1.0f + ZOOM_BOUNCE_LIMIT_RATIO);
    double limit_min_zoom_level = priv->settings.zoomRange.minScale * (1.0f - ZOOM_BOUNCE_LIMIT_RATIO);

    if (limit_min_zoom_level < 0)
        limit_min_zoom_level = 0;
#endif

    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->zoom_weak_set, false);

    if (!priv->settings.zoomRange.userScalable) {
        WRN("userScalable is false");
        return false;
    }

#if ENABLE(TIZEN_BG_RECT_SUPPORT)
    if (zoom < limit_min_zoom_level) {
        WRN("zoom level is < %f : %f", (double)limit_min_zoom_level, (double)zoom);
        return false;
    }
    if (zoom > limit_max_zoom_level) {
        WRN("zoom level is > %f : %f", (double) limit_max_zoom_level, (double)zoom);
        return false;
    }
#else
    if (zoom < priv->settings.zoomRange.minScale) {
        WRN("zoom level is < %f : %f", priv->settings.zoomRange.minScale, zoom);
        return false;
    }
    if (zoom > priv->settings.zoomRange.maxScale) {
        WRN("zoom level is > %f : %f", priv->settings.zoomRange.maxScale, zoom);
        return false;
    }
#endif

    smartData->animated_zoom.zoom.start = ewk_frame_page_zoom_get(smartData->main_frame);
    smartData->animated_zoom.zoom.end = zoom;
    smartData->animated_zoom.zoom.current = zoom;

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN) && ENABLE(TIZEN_PLUGIN_EXT) && ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_NPAPI)
    TNPEvent tnpevent;
    tnpevent.type = TNPWeakZoom;
    // add view's location to (centerX, centerY)
    // because (centerX, centerY)'s basis is webview's left-top
    tnpevent.zoom.position.x = centerX + smartData->view.x;
    tnpevent.zoom.position.y = centerY + smartData->view.y;
    tnpevent.zoom.zoomFactor = zoom / smartData->animated_zoom.zoom.start;

    _iterate_frames(priv->main_frame, _send_event_to_all_plugins, &tnpevent);
#endif // ENABLE(TIZEN_EVAS_OBJECT_PLUGIN) && ENABLE(TIZEN_PLUGIN_EXT) && ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_NPAPI)

#if USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    if (priv->compositingActive) {
        priv->compositor->setWeakZoom(smartData->animated_zoom.zoom.start, zoom, centerX, centerY);
        ewk_view_mark_for_sync(ewkView, false);
    }
#endif // USE(ACCELERATED_COMPOSITING) & ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    return smartData->api->zoom_weak_set(smartData, zoom, centerX, centerY);
}

Eina_Bool ewk_view_zoom_animated_mark_start(Evas_Object* ewkView, float zoom)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    smartData->animated_zoom.zoom.start = zoom;
    return true;
}

Eina_Bool ewk_view_zoom_animated_mark_end(Evas_Object* ewkView, float zoom)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    smartData->animated_zoom.zoom.end = zoom;
    return true;
}

Eina_Bool ewk_view_zoom_animated_mark_current(Evas_Object* ewkView, float zoom)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    smartData->animated_zoom.zoom.current = zoom;
    return true;
}

Eina_Bool ewk_view_zoom_animated_mark_stop(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    _ewk_view_zoom_animated_mark_stop(smartData);
    return true;
}

Eina_Bool ewk_view_zoom_animated_set(Evas_Object* ewkView, float zoom, float duration, Evas_Coord centerX, Evas_Coord centerY)
{
    double now;
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->zoom_weak_set, false);

    if (!priv->settings.zoomRange.userScalable) {
        WRN("userScalable is false");
        return false;
    }

    if (zoom < priv->settings.zoomRange.minScale) {
        WRN("zoom level is < %f : %f", priv->settings.zoomRange.minScale, zoom);
        return false;
    }
    if (zoom > priv->settings.zoomRange.maxScale) {
        WRN("zoom level is > %f : %f", priv->settings.zoomRange.maxScale, zoom);
        return false;
    }

    if (priv->animatedZoom.animator)
        priv->animatedZoom.zoom.start = _ewk_view_zoom_animated_current(priv);
    else {
        priv->animatedZoom.zoom.start = ewk_frame_page_zoom_get(smartData->main_frame);
        _ewk_view_zoom_animation_start(smartData);
    }

    if (centerX < 0)
        centerX = 0;
    if (centerY < 0)
        centerY = 0;

    now = ecore_loop_time_get();
    priv->animatedZoom.time.start = now;
    priv->animatedZoom.time.end = now + duration;
    priv->animatedZoom.time.duration = duration;
    priv->animatedZoom.zoom.end = zoom;
    priv->animatedZoom.zoom.range = (priv->animatedZoom.zoom.end - priv->animatedZoom.zoom.start);
    priv->animatedZoom.center.x = centerX;
    priv->animatedZoom.center.y = centerY;
    smartData->animated_zoom.zoom.current = priv->animatedZoom.zoom.start;
    smartData->animated_zoom.zoom.start = priv->animatedZoom.zoom.start;
    smartData->animated_zoom.zoom.end = priv->animatedZoom.zoom.end;

    return true;
}

Eina_Bool ewk_view_pre_render_region(Evas_Object* ewkView, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height, float zoom)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->pre_render_region, false);
    float currentZoom;
    Evas_Coord contentsWidth, contentsHeight;

    /* When doing animated zoom it's not possible to call pre-render since it
     * would screw up parameters that animation is currently using
     */
    if (priv->animatedZoom.animator)
        return false;

    currentZoom = ewk_frame_page_zoom_get(smartData->main_frame);

    if (currentZoom < 0.00001)
        return false;
    if (!ewk_frame_contents_size_get(smartData->main_frame, &contentsWidth, &contentsHeight))
        return false;

    contentsWidth *= zoom / currentZoom;
    contentsHeight *= zoom / currentZoom;
    DBG("region %d,%d+%dx%d @ %f contents=%dx%d", x, y, width, height, zoom, contentsWidth, contentsHeight);

    if (x + width > contentsWidth)
        width = contentsWidth - x;

    if (y + height > contentsHeight)
        height = contentsHeight - y;

    if (x < 0) {
        width += x;
        x = 0;
    }
    if (y < 0) {
        height += y;
        y = 0;
    }

    return smartData->api->pre_render_region(smartData, x, y, width, height, zoom);
}

#if ENABLE(TIZEN_RECORDING_SURFACE)
Eina_Bool ewk_view_recording_surface_start(Evas_Object* object)
{
#if ENABLE(TIZEN_VIEW_TYPE_CHECK)
    EWK_VIEW_TILED_TYPE_CHECK_OR_RETURN(object, EINA_FALSE);
#endif

    EWK_VIEW_SD_GET_OR_RETURN(object, smartData, EINA_FALSE);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, EINA_FALSE);

    if (priv->recordingSurfaceEnable)
        ewk_view_recording_surface_set_base_if_needed(object);
    return EINA_TRUE;
}
#endif

/**
 * Hint engine to pre-render region, given n extra cols/rows
 *
 * This is an alternative method to ewk_view_pre_render_region(). It does not
 * make sense in all engines and therefore it might not be implemented at all.
 *
 * It's only useful if engine divide the area being rendered in smaller tiles,
 * forming a grid. Then, browser could call this function to pre-render @param n
 * rows/cols involving the current viewport.
 *
 * @param ewkView view to ask pre-render on.
 * @param n number of cols/rows that must be part of the region pre-rendered
 *
 * @see ewk_view_pre_render_region()
 */
Eina_Bool ewk_view_pre_render_relative_radius(Evas_Object* ewkView, unsigned int number)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->pre_render_relative_radius, false);
    float currentZoom;

    if (priv->animatedZoom.animator)
        return false;

    currentZoom = ewk_frame_page_zoom_get(smartData->main_frame);
    return smartData->api->pre_render_relative_radius(smartData, number, currentZoom);
}

Eina_Bool ewk_view_pre_render_start(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->pre_render_start, false);

#if ENABLE(TIZEN_PRE_RENDERING_ENABLE)
    return smartData->api->pre_render_start(smartData, true);
#else
    return smartData->api->pre_render_start(smartData);
#endif
}

unsigned int ewk_view_imh_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->imh;
}

/**
 * Cancel (clear) previous pre-render requests.
 *
 * @param ewkView view to clear pre-render requests.
 */
void ewk_view_pre_render_cancel(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->pre_render_cancel);
    smartData->api->pre_render_cancel(smartData);
}

Eina_Bool ewk_view_enable_render(const Evas_Object* ewkView)
{
#if ENABLE(TIZEN_RENDERING_PROFILE_TEST)
    return false;
#endif
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->enable_render, false);

#if ENABLE(TIZEN_RECORDING_SURFACE)
    if (smartData->_priv->recordingSurfaceEnable)
        smartData->_priv->recordingSurfaceSetScrollState = false;
#endif

    return smartData->api->enable_render(smartData);
}

Eina_Bool ewk_view_disable_render(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->disable_render, false);

#if ENABLE(TIZEN_RECORDING_SURFACE)
    if (smartData->_priv->recordingSurfaceEnable)
        smartData->_priv->recordingSurfaceSetScrollState = true;
#endif

    return smartData->api->disable_render(smartData);
}

const char* ewk_view_setting_user_agent_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->settings.userAgent;
}

Eina_Bool ewk_view_setting_user_agent_set(Evas_Object* ewkView, const char* userAgent)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (eina_stringshare_replace(&priv->settings.userAgent, userAgent)) {
        WebCore::FrameLoaderClientEfl* client = static_cast<WebCore::FrameLoaderClientEfl*>(priv->main_frame->loader()->client());
        client->setCustomUserAgent(String::fromUTF8(userAgent));
    }
    return true;
}

const char* ewk_view_setting_user_stylesheet_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->settings.userStylesheet;
}

Eina_Bool ewk_view_setting_user_stylesheet_set(Evas_Object* ewkView, const char* uri)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (eina_stringshare_replace(&priv->settings.userStylesheet, uri)) {
        WebCore::KURL kurl(WebCore::KURL(), String::fromUTF8(uri));
        priv->pageSettings->setUserStyleSheetLocation(kurl);
    }
    return true;
}

Eina_Bool ewk_view_setting_auto_load_images_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.autoLoadImages;
}

Eina_Bool ewk_view_setting_auto_load_images_set(Evas_Object* ewkView, Eina_Bool automatic)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    automatic = !!automatic;
    if (priv->settings.autoLoadImages != automatic) {
        priv->pageSettings->setLoadsImagesAutomatically(automatic);
        priv->settings.autoLoadImages = automatic;
    }
    return true;
}

Eina_Bool ewk_view_setting_auto_shrink_images_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.autoShrinkImages;
}

Eina_Bool ewk_view_setting_auto_shrink_images_set(Evas_Object* ewkView, Eina_Bool automatic)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    automatic = !!automatic;
    if (priv->settings.autoShrinkImages != automatic) {
        priv->pageSettings->setShrinksStandaloneImagesToFit(automatic);
        priv->settings.autoShrinkImages = automatic;
    }
    return true;
}

Eina_Bool ewk_view_setting_enable_auto_resize_window_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.enableAutoResizeWindow;
}

Eina_Bool ewk_view_setting_enable_auto_resize_window_set(Evas_Object* ewkView, Eina_Bool resizable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    priv->settings.enableAutoResizeWindow = resizable;
    return true;
}

Eina_Bool ewk_view_setting_enable_scripts_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.enableScripts;
}

Eina_Bool ewk_view_setting_enable_scripts_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.enableScripts != enable) {
        priv->pageSettings->setScriptEnabled(enable);
        priv->settings.enableScripts = enable;
    }
    return true;
}

Eina_Bool ewk_view_setting_enable_plugins_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.enablePlugins;
}

Eina_Bool ewk_view_setting_enable_plugins_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
#if ENABLE(TIZEN_DYNAMIC_LOADED_PLUGINS)
    Eina_Bool pluginsStatus = _ewk_view_setting_enable_plugins_set(enable);
#endif
    if (priv->settings.enablePlugins != enable) {
        priv->pageSettings->setPluginsEnabled(enable);
        priv->settings.enablePlugins = enable;
    }
#if ENABLE(TIZEN_DYNAMIC_LOADED_PLUGINS)
    return pluginsStatus;
#else
    return true;
#endif
}

Eina_Bool ewk_view_setting_enable_frame_flattening_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.enableFrameFlattening;
}

Eina_Bool ewk_view_setting_enable_frame_flattening_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.enableFrameFlattening != enable) {
        priv->pageSettings->setFrameFlatteningEnabled(enable);
        priv->settings.enableFrameFlattening = enable;
    }
    return true;
}
#if ENABLE(TIZEN_DAILY_UPVERSIONING)
Eina_Bool ewk_view_setting_scripts_window_open_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.scriptsCanOpenWindows;
}
Eina_Bool ewk_view_setting_scripts_window_open_set(Evas_Object* ewkView, Eina_Bool allow)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    allow = !!allow;
    if (priv->settings.scriptsCanOpenWindows != allow) {
        priv->pageSettings->setJavaScriptCanOpenWindowsAutomatically(allow);
        priv->settings.scriptsCanOpenWindows = allow;
    }
    return true;
}
#else
Eina_Bool ewk_view_setting_scripts_can_open_windows_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.scriptsCanOpenWindows;
}

Eina_Bool ewk_view_setting_scripts_can_open_windows_set(Evas_Object* ewkView, Eina_Bool allow)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    allow = !!allow;
    if (priv->settings.scriptsCanOpenWindows != allow) {
        priv->pageSettings->setJavaScriptCanOpenWindowsAutomatically(allow);
        priv->settings.scriptsCanOpenWindows = allow;
    }
    return true;
}
#endif
Eina_Bool ewk_view_setting_scripts_can_close_windows_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.scriptsCanCloseWindows;
}

Eina_Bool ewk_view_setting_scripts_can_close_windows_set(Evas_Object* ewkView, Eina_Bool allow)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    allow = !!allow;
    if (priv->settings.scriptsCanCloseWindows != allow) {
        priv->pageSettings->setAllowScriptsToCloseWindows(allow);
        priv->settings.scriptsCanCloseWindows = allow;
    }
    return true;
}

#if ENABLE(TIZEN_WEBKIT_EFL_DRT)
/**
 * Returns whether scripts can close windows automatically.
 *
 * @param ewkView View whose settings to check.
 *
 * @return @c true if scripts can close windows, @c false otherwise.
 */
Eina_Bool ewk_view_setting_scripts_window_close_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.scriptsWindowClose;
}

/**
 * Sets whether scripts are allowed to close windows automatically.
 *
 * @param ewkView View whose settings to change.
 * @param allow @c true to allow scripts to close windows,
 *              @c false otherwise.
 *
 * @return @c true if the setting could be changed successfully,
 *         @c false in case an error occurred.
 */
Eina_Bool ewk_view_setting_scripts_window_close_set(Evas_Object* ewkView, Eina_Bool allow)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    allow = !!allow;
    if (priv->settings.scriptsWindowClose != allow) {
        priv->pageSettings->setAllowScriptsToCloseWindows(allow);
        priv->settings.scriptsWindowClose = allow;
    }
    return true;
}

/**
 * @internal
 */
void ewk_view_page_scale(const Evas_Object* ewkView, float scaleFactor, float x, float y)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);

#if ENABLE(TIZEN_DAILY_UPVERSIONING)
    if (WebCore::Page* page = priv->main_frame->page())
        page->setPageScaleFactor(scaleFactor, WebCore::IntPoint(x, y));
#else
    priv->main_frame->scalePage(scaleFactor, WebCore::IntPoint(x, y));
#endif
}

Eina_Bool ewk_view_text_search_with_options(const Evas_Object* ewkView, const char* string, WebCore::FindOptions options)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(string, false);

    return priv->page->findString(String::fromUTF8(string), options);
}
#endif

Eina_Bool ewk_view_setting_resizable_textareas_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.resizableTextareas;
}

Eina_Bool ewk_view_setting_resizable_textareas_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.resizableTextareas != enable) {
        priv->pageSettings->setTextAreasAreResizable(enable);
        priv->settings.resizableTextareas = enable;
    }
    return true;
}

Eina_Bool ewk_view_setting_private_browsing_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.privateBrowsing;
}

Eina_Bool ewk_view_setting_private_browsing_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.privateBrowsing != enable) {
        priv->pageSettings->setPrivateBrowsingEnabled(enable);
        priv->settings.privateBrowsing = enable;
    }
    return true;
}

Eina_Bool ewk_view_setting_application_cache_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.offlineAppCache;
}

Eina_Bool ewk_view_setting_application_cache_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.offlineAppCache != enable) {
        priv->pageSettings->setOfflineWebApplicationCacheEnabled(enable);
        priv->settings.offlineAppCache = enable;
    }
    return true;
}

Eina_Bool ewk_view_setting_caret_browsing_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.caretBrowsing;
}

Eina_Bool ewk_view_setting_caret_browsing_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.caretBrowsing != enable) {
        priv->pageSettings->setCaretBrowsingEnabled(enable);
        priv->settings.caretBrowsing = enable;
    }
    return true;
}

const char* ewk_view_setting_encoding_custom_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    Evas_Object* main_frame = ewk_view_frame_main_get(ewkView);
    WebCore::Frame* core_frame = EWKPrivate::coreFrame(main_frame);

    String overrideEncoding = core_frame->loader()->documentLoader()->overrideEncoding();

    if (overrideEncoding.isEmpty())
        return 0;

    eina_stringshare_replace(&priv->settings.encodingCustom, overrideEncoding.utf8().data());
    return priv->settings.encodingCustom;
}

Eina_Bool ewk_view_setting_encoding_custom_set(Evas_Object* ewkView, const char* encoding)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    Evas_Object* main_frame = ewk_view_frame_main_get(ewkView);
    WebCore::Frame* coreFrame = EWKPrivate::coreFrame(main_frame);
    DBG("%s", encoding);
    if (eina_stringshare_replace(&priv->settings.encodingCustom, encoding))
        coreFrame->loader()->reloadWithOverrideEncoding(String::fromUTF8(encoding));
    return true;
}

const char* ewk_view_setting_encoding_default_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->settings.encodingDefault;
}

Eina_Bool ewk_view_setting_encoding_default_set(Evas_Object* ewkView, const char* encoding)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (eina_stringshare_replace(&priv->settings.encodingDefault, encoding))
        priv->pageSettings->setDefaultTextEncodingName(String::fromUTF8(encoding));

#if ENABLE(TIZEN_SET_DEFAULT_ENCODING)
    Evas_Object* main_frame = ewk_view_frame_main_get(ewkView);
    WebCore::Frame* core_frame = ewk_frame_core_get(main_frame);
    core_frame->loader()->documentLoader()->setOverrideEncoding(String::fromUTF8(encoding));
#endif

    return true;
}

Eina_Bool ewk_view_setting_encoding_detector_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.encodingDetector != enable) {
        priv->pageSettings->setUsesEncodingDetector(enable);
        priv->settings.encodingDetector = enable;
    }
    return true;
}

Eina_Bool ewk_view_setting_encoding_detector_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.encodingDetector;
}

Eina_Bool ewk_view_setting_enable_developer_extras_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.enableDeveloperExtras;
}

Eina_Bool ewk_view_setting_enable_developer_extras_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.enableDeveloperExtras != enable) {
        priv->pageSettings->setDeveloperExtrasEnabled(enable);
        priv->settings.enableDeveloperExtras = enable;
    }
    return true;
}

int ewk_view_setting_font_minimum_size_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->settings.fontMinimumSize;
}

Eina_Bool ewk_view_setting_font_minimum_size_set(Evas_Object* ewkView, int size)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (priv->settings.fontMinimumSize != size) {
        priv->pageSettings->setMinimumFontSize(size);
        priv->settings.fontMinimumSize = size;
    }
    return true;
}

int ewk_view_setting_font_minimum_logical_size_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->settings.fontMinimumLogicalSize;
}

Eina_Bool ewk_view_setting_font_minimum_logical_size_set(Evas_Object* ewkView, int size)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (priv->settings.fontMinimumLogicalSize != size) {
        priv->pageSettings->setMinimumLogicalFontSize(size);
        priv->settings.fontMinimumLogicalSize = size;
    }
    return true;
}

int ewk_view_setting_font_default_size_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->settings.fontDefaultSize;
}

Eina_Bool ewk_view_setting_font_default_size_set(Evas_Object* ewkView, int size)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (priv->settings.fontDefaultSize != size) {
        priv->pageSettings->setDefaultFontSize(size);
        priv->settings.fontDefaultSize = size;
    }
    return true;
}

int ewk_view_setting_font_monospace_size_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->settings.fontMonospaceSize;
}

Eina_Bool ewk_view_setting_font_monospace_size_set(Evas_Object* ewkView, int size)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (priv->settings.fontMonospaceSize != size) {
        priv->pageSettings->setDefaultFixedFontSize(size);
        priv->settings.fontMonospaceSize = size;
    }
    return true;
}

const char* ewk_view_font_family_name_get(const Evas_Object* ewkView, Ewk_Font_Family fontFamily)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    switch (fontFamily) {
    case EWK_FONT_FAMILY_STANDARD:
        return priv->settings.fontStandard;
    case EWK_FONT_FAMILY_CURSIVE:
        return priv->settings.fontCursive;
    case EWK_FONT_FAMILY_FANTASY:
        return priv->settings.fontFantasy;
    case EWK_FONT_FAMILY_MONOSPACE:
        return priv->settings.fontMonospace;
    case EWK_FONT_FAMILY_SERIF:
        return priv->settings.fontSerif;
    case EWK_FONT_FAMILY_SANS_SERIF:
        return priv->settings.fontSansSerif;
    }
    return 0;
}

Eina_Bool ewk_view_font_family_name_set(Evas_Object* ewkView, Ewk_Font_Family fontFamily, const char* name)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    switch (fontFamily) {
    case EWK_FONT_FAMILY_STANDARD:
        if (eina_stringshare_replace(&priv->settings.fontStandard, name))
            priv->pageSettings->setStandardFontFamily(AtomicString::fromUTF8(name));
        break;
    case EWK_FONT_FAMILY_CURSIVE:
        if (eina_stringshare_replace(&priv->settings.fontCursive, name))
            priv->pageSettings->setCursiveFontFamily(AtomicString::fromUTF8(name));
        break;
    case EWK_FONT_FAMILY_FANTASY:
        if (eina_stringshare_replace(&priv->settings.fontFantasy, name))
            priv->pageSettings->setFantasyFontFamily(AtomicString::fromUTF8(name));
        break;
    case EWK_FONT_FAMILY_MONOSPACE:
        if (eina_stringshare_replace(&priv->settings.fontMonospace, name))
            priv->pageSettings->setFixedFontFamily(AtomicString::fromUTF8(name));
        break;
    case EWK_FONT_FAMILY_SERIF:
        if (eina_stringshare_replace(&priv->settings.fontSerif, name))
            priv->pageSettings->setSerifFontFamily(AtomicString::fromUTF8(name));
        break;
    case EWK_FONT_FAMILY_SANS_SERIF:
        if (eina_stringshare_replace(&priv->settings.fontSansSerif, name))
            priv->pageSettings->setSansSerifFontFamily(AtomicString::fromUTF8(name));
        break;
    default:
        return false;
    }

    return true;
}

Eina_Bool ewk_view_setting_spatial_navigation_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.spatialNavigation;
}

Eina_Bool ewk_view_setting_spatial_navigation_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.spatialNavigation != enable) {
        priv->pageSettings->setSpatialNavigationEnabled(enable);
        priv->settings.spatialNavigation = enable;
    }
    return true;
}

Eina_Bool ewk_view_setting_local_storage_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.localStorage;
}

Eina_Bool ewk_view_setting_local_storage_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.localStorage != enable) {
        priv->pageSettings->setLocalStorageEnabled(enable);
        priv->settings.localStorage = enable;
    }
    return true;
}

Eina_Bool ewk_view_setting_web_audio_get(const Evas_Object* ewkView)
{
#if ENABLE(TIZEN_WEB_AUDIO)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, EINA_FALSE);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, EINA_FALSE);
    return priv->settings.webAudio;
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_web_audio_set(Evas_Object* ewkView, Eina_Bool enable)
{
#if ENABLE(TIZEN_WEB_AUDIO)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, EINA_FALSE);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, EINA_FALSE);
    enable = !!enable;
    if (priv->settings.webAudio != enable) {
        priv->pageSettings->setWebAudioEnabled(enable);
        priv->settings.webAudio = enable;
    }
    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_page_cache_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.pageCache;
}

Eina_Bool ewk_view_setting_page_cache_set(Evas_Object* ewkView, Eina_Bool enable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.pageCache != enable) {
        priv->pageSettings->setUsesPageCache(enable);
        priv->settings.pageCache = enable;
    }
    return true;
}

const char* ewk_view_setting_local_storage_database_path_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->settings.localStorageDatabasePath;
}

Eina_Bool ewk_view_setting_local_storage_database_path_set(Evas_Object* ewkView, const char* path)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (eina_stringshare_replace(&priv->settings.localStorageDatabasePath, path))
        priv->pageSettings->setLocalStorageDatabasePath(String::fromUTF8(path));
    return true;
}

Eina_Bool ewk_view_setting_minimum_timer_interval_set(Evas_Object* ewkView, double interval)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (fabs(priv->settings.domTimerInterval - interval) >= std::numeric_limits<double>::epsilon()) {
        priv->pageSettings->setMinDOMTimerInterval(interval);
        priv->settings.domTimerInterval = interval;
    }
    return true;
}

double ewk_view_setting_minimum_timer_interval_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.domTimerInterval;
}

Eina_Bool ewk_view_setting_enable_focus_ring_get(const Evas_Object* ewkView)
{
#if ENABLE(TIZEN_FOCUS_RING)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.enableFocusRing;
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_enable_focus_ring_set(Evas_Object* ewkView, Eina_Bool enable)
{
#if ENABLE(TIZEN_FOCUS_RING)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.enableFocusRing != enable) {
        priv->pageSettings->setFocusRingEnabled(enable);
        priv->settings.enableFocusRing = enable;
    }
    return true;
#else
    return false;
#endif
}

/**
 * Get status of onscroll event suppression.
 *
 * @param ewkView view to check status
 *
 * @return true if suppression is enabled, false
 *         otherwise (errors, suppression disabled).
 */

Eina_Bool ewk_view_setting_enable_onscroll_event_suppression_get(const Evas_Object* ewkView)
{
#if ENABLE(TIZEN_ONSCROLL_EVENT_SUPPRESSION)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.enableOnscrollEventSuppression;
#else
    LOG_ERROR("TIZEN_ONSCROLL_EVENT_SUPPRESSION is disabled. \n");
    return false;
#endif
}

/**
 * Set onscroll event suppression.
 *
 * @param ewkView view to set suppression
 *
 * @return true if suppression status set, false
 *         otherwise (errors).
 */
Eina_Bool ewk_view_setting_enable_onscroll_event_suppression_set(Evas_Object* ewkView, Eina_Bool enable)
{
#if ENABLE(TIZEN_ONSCROLL_EVENT_SUPPRESSION)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.enableOnscrollEventSuppression != enable) {
        priv->pageSettings->setOnscrollEventSuppressionEnabled(enable);
        priv->settings.enableOnscrollEventSuppression = enable;
    }
    return true;
#else
    LOG_ERROR("TIZEN_ONSCROLL_EVENT_SUPPRESSION is disabled. \n");
    return false;
#endif
}

/**
 * Function sets selection visibility.
 *
 * @param [in] ewkView view
 * @param [in] flag @c true if selection should be visibile, @c false if not
 *
 * @return true If setting visibility succeeds, false if setting visibility was not possible
 */
Eina_Bool ewk_view_selection_visibility_set(Evas_Object* ewkView, Eina_Bool flag)
{
#if ENABLE(TIZEN_PARAGRAPH_SELECTION)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    WebCore::Page* page = priv->page;

    if (!flag) {
         // Invisible background and black text for selection.
         ((WebCore::RenderThemeEfl*)page->theme())->setActiveSelectionColor(0, 0, 0, 255, 255, 255, 255, 0);
         ((WebCore::RenderThemeEfl*)page->theme())->setInactiveSelectionColor(0, 0, 0, 255, 255, 255, 255, 0);
    } else {
         // Not really changing theme but I want to use defined colors again.
         ((WebCore::RenderThemeEfl*)page->theme())->themeChanged();
    }
    return true;
#else
    LOG_ERROR("TIZEN_PARAGRAPH_SELECTION is disabled. \n");
    return false;
#endif
}

Ewk_View_Smart_Data* ewk_view_smart_data_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    return smartData;
}

/**
 * Gets the internal array of repaint requests.
 *
 * This array should not be modified anyhow. It should be processed
 * immediately as any further ewk_view call might change it, like
 * those that add repaints or flush them, so be sure that your code
 * does not call any of those while you process the repaints,
 * otherwise copy the array.
 *
 * @param priv private handle pointer of the view to get repaints.
 * @param count where to return the number of elements of returned array, may be @c 0.
 *
 * @return reference to array of requested repaints.
 *
 * @note this is not for general use but just for subclasses that want
 *       to define their own backing store.
 */
const Eina_Rectangle* ewk_view_repaints_pop(Ewk_View_Private_Data* priv, size_t* count)
{
    if (count)
        *count = 0;
    EINA_SAFETY_ON_NULL_RETURN_VAL(priv, 0);
    if (count)
        *count = priv->repaints.count;

    priv->repaints.count = 0;

    return priv->repaints.array;
}

/**
 * Gets the internal array of scroll requests.
 *
 * This array should not be modified anyhow. It should be processed
 * immediately as any further ewk_view call might change it, like
 * those that add scrolls or flush them, so be sure that your code
 * does not call any of those while you process the scrolls,
 * otherwise copy the array.
 *
 * @param priv private handle pointer of the view to get scrolls.
 * @param count where to return the number of elements of returned array, may be @c 0.
 *
 * @return reference to array of requested scrolls.
 *
 * @note this is not for general use but just for subclasses that want
 *       to define their own backing store.
 */
const Ewk_Scroll_Request* ewk_view_scroll_requests_get(const Ewk_View_Private_Data* priv, size_t* count)
{
    if (count)
        *count = 0;
    EINA_SAFETY_ON_NULL_RETURN_VAL(priv, 0);
    if (count)
        *count = priv->scrolls.count;
    return priv->scrolls.array;
}

/**
 * Add a new repaint request to queue.
 *
 * The repaints are assumed to be relative to current viewport.
 *
 * @param priv private handle pointer of the view to add repaint request.
 * @param x horizontal position relative to current view port (scrolled).
 * @param y vertical position relative to current view port (scrolled).
 * @param width width of area to be repainted
 * @param height height of area to be repainted
 *
 * @note this is not for general use but just for subclasses that want
 *       to define their own backing store.
 */
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
void ewk_view_repaint_add(Evas_Object* ewkView, Evas_Coord x, Evas_Coord y, Evas_Coord w, Evas_Coord h)
#else
void ewk_view_repaint_add(Ewk_View_Private_Data* priv, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height)
#endif
{
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    Evas_Coord sx, sy;
    ewk_frame_scroll_pos_get(smartData->main_frame, &sx, &sy);
    float scale = 1.0f;
    if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame))
        scale = ewk_view_zoom_get(ewkView);
    _ewk_view_repaint_add(priv, x, y, w, h, sx, sy, scale);
#else
    EINA_SAFETY_ON_NULL_RETURN(priv);
    _ewk_view_repaint_add(priv, x, y, width, height);
#endif
}

/**
 * Do layout if required, applied recursively.
 *
 * @param priv private handle pointer of the view to layout.
 *
 * @note this is not for general use but just for subclasses that want
 *       to define their own backing store.
 */
void ewk_view_layout_if_needed_recursive(Ewk_View_Private_Data* priv)
{
    EINA_SAFETY_ON_NULL_RETURN(priv);

    WebCore::FrameView* view = priv->main_frame->view();
    if (!view) {
        ERR("no main frame view");
        return;
    }
    view->updateLayoutAndStyleIfNeededRecursive();
}

void ewk_view_scrolls_process(Ewk_View_Smart_Data* smartData)
{
    EINA_SAFETY_ON_NULL_RETURN(smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    if (!smartData->api->scrolls_process(smartData))
        ERR("failed to process scrolls.");
    _ewk_view_scrolls_flush(priv);
}

/**
 * @brief Structure that keeps the paint context.
 *
 * @internal
 *
 * @note This is not for general use but just for subclasses that want
 *       to define their own backing store.
 */
struct _Ewk_View_Paint_Context {
    WebCore::FrameView* view;
    OwnPtr<WebCore::GraphicsContext> graphicContext;
    RefPtr<cairo_t> cairo;
};

Ewk_View_Paint_Context* ewk_view_paint_context_new(Ewk_View_Private_Data* priv, cairo_t* cairo)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(priv, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(cairo, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(priv->main_frame, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(priv->main_frame->view(), 0);

    Ewk_View_Paint_Context* context = new Ewk_View_Paint_Context;
    context->view = priv->main_frame->view();
    context->graphicContext = adoptPtr(new WebCore::GraphicsContext(cairo));
    context->cairo = adoptRef(cairo_reference(cairo));
    return context;
}

void ewk_view_paint_context_free(Ewk_View_Paint_Context* context)
{
    EINA_SAFETY_ON_NULL_RETURN(context);

    delete context;
}

void ewk_view_paint_context_save(Ewk_View_Paint_Context* context)
{
    EINA_SAFETY_ON_NULL_RETURN(context);

    cairo_save(context->cairo.get());
    context->graphicContext->save();
}

void ewk_view_paint_context_restore(Ewk_View_Paint_Context* context)
{
    EINA_SAFETY_ON_NULL_RETURN(context);

    context->graphicContext->restore();
    cairo_restore(context->cairo.get());
}

void ewk_view_paint_context_clip(Ewk_View_Paint_Context* context, const Eina_Rectangle* area)
{
    EINA_SAFETY_ON_NULL_RETURN(context);
    EINA_SAFETY_ON_NULL_RETURN(area);
    context->graphicContext->clip(WebCore::IntRect(*area));
}

void ewk_view_paint_context_paint(Ewk_View_Paint_Context* context, const Eina_Rectangle* area)
{
    EINA_SAFETY_ON_NULL_RETURN(context);
    EINA_SAFETY_ON_NULL_RETURN(area);

    WebCore::IntRect rect(*area);

    if (context->view->isTransparent())
        context->graphicContext->clearRect(rect);
    context->view->paint(context->graphicContext.get(), rect);
}

void ewk_view_paint_context_paint_contents(Ewk_View_Paint_Context* context, const Eina_Rectangle* area)
{
    EINA_SAFETY_ON_NULL_RETURN(context);
    EINA_SAFETY_ON_NULL_RETURN(area);

    WebCore::IntRect rect(*area);

    if (context->view->isTransparent())
        context->graphicContext->clearRect(rect);

    context->view->paintContents(context->graphicContext.get(), rect);
}

void ewk_view_paint_context_scale(Ewk_View_Paint_Context* context, float scaleX, float scaleY)
{
    EINA_SAFETY_ON_NULL_RETURN(context);

    context->graphicContext->scale(WebCore::FloatSize(scaleX, scaleY));
}

void ewk_view_paint_context_translate(Ewk_View_Paint_Context* context, float x, float y)
{
    EINA_SAFETY_ON_NULL_RETURN(context);

    context->graphicContext->translate(x, y);
}

Eina_Bool ewk_view_paint(Ewk_View_Private_Data* priv, cairo_t* cr, const Eina_Rectangle* area)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(cr, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(area, false);
    WebCore::FrameView* view = priv->main_frame->view();
    EINA_SAFETY_ON_NULL_RETURN_VAL(view, false);

    if (view->needsLayout())
        view->forceLayout();
#if USE(CAIRO)
    WebCore::GraphicsContext graphicsContext(cr);
    WebCore::IntRect rect(*area);

    cairo_save(cr);
    graphicsContext.save();
    graphicsContext.clip(rect);
    if (view->isTransparent())
        graphicsContext.clearRect(rect);
    view->paint(&graphicsContext, rect);
    graphicsContext.restore();
    cairo_restore(cr);
#endif

    return true;
}

#if ENABLE(TIZEN_SKIA_FOR_PROFILE)
#ifdef __cplusplus
extern "C" {
#endif
Eina_Bool ewk_view_paint_contents_for_profile(Ewk_View_Private_Data* priv, uint8_t* pixels, float zoom, const Eina_Rectangle* dst_area,  const Eina_Rectangle* area);
#ifdef __cplusplus
}
#endif
Eina_Bool ewk_view_paint_contents_for_profile(Ewk_View_Private_Data* priv, uint8_t* pixels, float zoom, const Eina_Rectangle* dst_area,  const Eina_Rectangle* area)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(pixels, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(area, false);
    WebCore::FrameView* view = priv->main_frame->view();
    EINA_SAFETY_ON_NULL_RETURN_VAL(view, false);
#if USE(CAIRO)
    cairo_status_t status;
#endif
    Eina_Bool result = true;
#if USE(CAIRO)
    cairo_t* cr;
    cairo_surface_t* surface;
    surface = cairo_image_surface_create_for_data(pixels, CAIRO_FORMAT_ARGB32, dst_area->w, dst_area->h, dst_area->w * 4);
    cr = cairo_create(surface);
    cairo_scale(cr, zoom, zoom);
    cairo_translate(cr, -dst_area->x, -dst_area->y);
    cairo_set_antialias(cairo, CAIRO_ANTIALIAS_NONE);
    WebCore::GraphicsContext gc(cr);
#elif USE(SKIA)
    skia::PlatformCanvas canvas(dst_area->w, dst_area->h, 1, pixels);
    WebCore::PlatformContextSkia sContext(&canvas);
    WebCore::GraphicsContext gc(&sContext);
    gc.scale(WebCore::FloatSize(zoom, zoom));
    gc.translate(-dst_area->x, -dst_area->y);
#endif
    WebCore::IntRect rect(area->x, area->y, area->w, area->h);
#if USE(CAIRO)
    cairo_save(cr);
#endif
    gc.save();
    gc.clip(rect);
    if (view->isTransparent())
        gc.clearRect(rect);
    view->paintContents(&gc, rect);

#if USE(CAIRO)
    status = cairo_status(cr);
    if (status != CAIRO_STATUS_SUCCESS) {
        ERR("Invalid status of cario context: %s", cairo_status_to_string(status));
        result = false;
    }
#endif
    gc.restore();
#if USE(CAIRO)
    cairo_restore(cr);
    cairo_identity_matrix(cr);
    cairo_surface_destroy(surface);
    cairo_destroy(cr);
#endif
    return result;
}
#endif

Eina_Bool ewk_view_paint_contents(Ewk_View_Private_Data* priv, cairo_t* cr, const Eina_Rectangle* area)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(cr, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(area, false);
    WebCore::FrameView* view = priv->main_frame->view();
    EINA_SAFETY_ON_NULL_RETURN_VAL(view, false);

    WebCore::GraphicsContext graphicsContext(cr);
    WebCore::IntRect rect(*area);

    cairo_save(cr);
    graphicsContext.save();
    graphicsContext.clip(rect);
    if (view->isTransparent())
        graphicsContext.clearRect(rect);

#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING)
    view->paintContents(&graphicsContext, rect, priv->delaysHeavyTiles);
#else
    view->paintContents(&graphicsContext, rect);
#endif

#if ENABLE(INSPECTOR) && ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
    WebCore::InspectorController* controller = priv->page->inspectorController();
    if (controller && controller->highlightedNode())
        controller->drawHighlight(graphicsContext);
#endif

    graphicsContext.restore();
    cairo_restore(cr);

    return true;
}


/* internal methods ****************************************************/
/**
 * @internal
 * Reports the view is ready to be displayed as all elements are aready.
 *
 * Emits signal: "ready" with no parameters.
 */
void ewk_view_ready(Evas_Object* ewkView)
{
    DBG("ewkView=%p", ewkView);
    evas_object_smart_callback_call(ewkView, "ready", 0);
}

/**
 * @internal
 * Reports the state of input method changed. This is triggered, for example
 * when a input field received/lost focus
 *
 * Emits signal: "inputmethod,changed" with a boolean indicating whether it's
 * enabled or not.
 */
void ewk_view_input_method_state_set(Evas_Object* ewkView, bool active)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);
    WebCore::Frame* focusedFrame = priv->page->focusController()->focusedOrMainFrame();

    priv->imh = 0;
    if (focusedFrame
        && focusedFrame->document()
        && focusedFrame->document()->focusedNode()
        && focusedFrame->document()->focusedNode()->hasTagName(WebCore::HTMLNames::inputTag)) {
        WebCore::HTMLInputElement* inputElement;

        inputElement = static_cast<WebCore::HTMLInputElement*>(focusedFrame->document()->focusedNode());
        if (inputElement) {
            // for password fields, active == false
            if (!active) {
                active = inputElement->isPasswordField();
                priv->imh = inputElement->isPasswordField() * EWK_IMH_PASSWORD;
            } else {
                // Set input method hints for "number", "tel", "email", and "url" input elements.
                priv->imh |= inputElement->isTelephoneField() * EWK_IMH_TELEPHONE;
                priv->imh |= inputElement->isNumberField() * EWK_IMH_NUMBER;
                priv->imh |= inputElement->isEmailField() * EWK_IMH_EMAIL;
                priv->imh |= inputElement->isURLField() * EWK_IMH_URL;
#if ENABLE(TIZEN_INPUT_TAG_SUPPORT)
                priv->imh |= inputElement->isColorField() * EWK_IMH_COLOR;
                priv->imh |= inputElement->isDateField() * EWK_IMH_DATE;
                priv->imh |= inputElement->isDateTimeField() * EWK_IMH_DATETIME;
                priv->imh |= inputElement->isDateTimeLocalField() * EWK_IMH_DATETIMELOCAL;
                priv->imh |= inputElement->isMonthField() * EWK_IMH_MONTH;
                priv->imh |= inputElement->isTimeField() * EWK_IMH_TIME;
                priv->imh |= inputElement->isWeekField() * EWK_IMH_WEEK;
#endif
            }
        }
    }
#if ENABLE(TIZEN_ISF_PORT)
    // pass the focused input element's rect as a event-info.
    if (active
        && focusedFrame
        && focusedFrame->document()) {
        if (focusedFrame->document()->focusedNode()) {
            WebCore::IntRect focusedRect = focusedFrame->document()->focusedNode()->getRect();

            // add for inner frame
            WebCore::Frame* main_frame = priv->page->mainFrame();
            WebCore::Frame* innerFrame = focusedFrame;
            while (innerFrame && innerFrame != main_frame) {
                WebCore::Node* owner = innerFrame->ownerElement();
                if (owner) {
                    focusedRect.move(owner->getRect().x(), owner->getRect().y());
                    innerFrame = owner->document()->frame();
                } else
                    break;
            }

            // we have to apply cairo zoom to the focusedRect.
            if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame))
                focusedRect.scale(ewk_view_zoom_get(ewkView));

            // pass rect with inputmethod,changed event
            Eina_Rectangle rect = {focusedRect.x(), focusedRect.y(), focusedRect.width(), focusedRect.height()};
            evas_object_smart_callback_call(ewkView, "inputmethod,changed", (void*)&rect);
        } else {
            // if we get an input method state true without focused node we pass 0 but we do not clear selection
            // zoom will not work but a keyboard will remain shown
            evas_object_smart_callback_call(ewkView, "inputmethod,changed", 0);
        }
    } else {
        // if there is no focused inputElement, the inputmethod,changed's data will be null.
        evas_object_smart_callback_call(ewkView, "inputmethod,changed", 0);
    }
#else
    evas_object_smart_callback_call(ewkView, "inputmethod,changed", (void*)active);
#endif
}

/**
 * @internal
 * The view title was changed by the frame loader.
 *
 * Emits signal: "title,changed" with pointer to new title string.
 */
void ewk_view_title_set(Evas_Object* ewkView, const char* title)
{
    DBG("ewkView=%p, title=%s", ewkView, title ? title : "(null)");
    evas_object_smart_callback_call(ewkView, "title,changed", (void*)title);
}

/**
 * @internal
 * Reports that main frame's uri changed.
 *
 * Emits signal: "uri,changed" with pointer to the new uri string.
 */
void ewk_view_uri_changed(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    const char* uri = ewk_frame_uri_get(smartData->main_frame);
    DBG("ewkView=%p, uri=%s", ewkView, uri ? uri : "(null)");
    evas_object_smart_callback_call(ewkView, "uri,changed", (void*)uri);
}

/**
 * @internal
 * Reports that a DOM document object has finished loading for @p frame.
 *
 * @param ewkView View which contains the frame.
 * @param frame The frame whose load has triggered the event.
 *
 * Emits signal: "load,document,finished" with @p frame as the parameter.
 */
void ewk_view_load_document_finished(Evas_Object* ewkView, Evas_Object* frame)
{
    evas_object_smart_callback_call(ewkView, "load,document,finished", frame);
}

/**
 * @internal
 * Reports the view started loading something.
 *
 * @param ewkView View.
 *
 * Emits signal: "load,started" with no parameters.
 */
void ewk_view_load_started(Evas_Object* ewkView)
{
    DBG("ewkView=%p", ewkView);
#if ENABLE(TIZEN_ISF_PORT) || ENABLE(TIZEN_FIRST_PAINT_NOTI)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
#endif
    evas_object_smart_callback_call(ewkView, "load,started", 0);

#if ENABLE(TIZEN_RECORDING_SURFACE)
    if (priv->recordingSurfaceEnable) {
        priv->recordingSurfaceSetLoadFinished = false;
        priv->recordingSurfaceSetState = RECORDING_SURFACE_SET_STATE_INIT;
        priv->recordingSurfaceSetList = ewk_recording_surface_set_free(priv->recordingSurfaceSetList);
    }
#endif

#if ENABLE(TIZEN_FIRST_PAINT_NOTI)
    evas_object_smart_callback_del(smartData->backing_store, "paint,first", _ewk_view_first_paint_noti); // in order to prevent duplicated registration
    evas_object_smart_callback_add(smartData->backing_store, "paint,first", _ewk_view_first_paint_noti, smartData);
#endif

#if ENABLE(TIZEN_SMART_ZOOM)
    (WebCore::SmartSelection::getInstance())->clearHistory();
#endif
#if ENABLE(TIZEN_ISF_PORT)
    if (priv->imContext
        && (ecore_imf_context_input_panel_state_get(priv->imContext) == ECORE_IMF_INPUT_PANEL_STATE_SHOW)) {
        ecore_imf_context_input_panel_hide(priv->imContext);
        ecore_imf_context_focus_out(priv->imContext);
    }
#endif
}

/**
 * Reports the frame started loading something.
 *
 * @param ewkView View.
 *
 * Emits signal: "load,started" on main frame with no parameters.
 */
void ewk_view_frame_main_load_started(Evas_Object* ewkView)
{
    DBG("ewkView=%p", ewkView);
    Evas_Object* frame = ewk_view_frame_main_get(ewkView);
    evas_object_smart_callback_call(frame, "load,started", 0);
}

/**
 * @internal
 * Reports the main frame started provisional load.
 *
 * @param ewkView View.
 *
 * Emits signal: "load,provisional" on View with no parameters.
 */
void ewk_view_load_provisional(Evas_Object* ewkView)
{
    DBG("ewkView=%p", ewkView);
    evas_object_smart_callback_call(ewkView, "load,provisional", 0);
}

/**
 * @internal
 * Reports view can be shown after a new window is created.
 *
 * @param ewkView Frame.
 *
 * Emits signal: "load,newwindow,show" on view with no parameters.
 */
void ewk_view_load_show(Evas_Object* ewkView)
{
    DBG("ewkView=%p", ewkView);
    evas_object_smart_callback_call(ewkView, "load,newwindow,show", 0);
}


/**
 * @internal
 * Reports the main frame was cleared.
 *
 * @param ewkView View.
 */
void ewk_view_frame_main_cleared(Evas_Object* ewkView)
{
    DBG("ewkView=%p", ewkView);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->flush);
    smartData->api->flush(smartData);

    ewk_view_mixed_content_displayed_set(ewkView, false);
    ewk_view_mixed_content_run_set(ewkView, false);
}

/**
 * @internal
 * Reports the main frame received an icon.
 *
 * @param ewkView View.
 *
 * Emits signal: "icon,received" with no parameters.
 */
void ewk_view_frame_main_icon_received(Evas_Object* ewkView)
{
    DBG("ewkView=%p", ewkView);
    Evas_Object* frame = ewk_view_frame_main_get(ewkView);
    evas_object_smart_callback_call(frame, "icon,received", 0);
}

/**
 * @internal
 * Reports load finished, optionally with error information.
 *
 * Emits signal: "load,finished" with pointer to #Ewk_Frame_Load_Error
 * if any error, or @c 0 if successful load.
 *
 * @note there should not be any error stuff here, but trying to be
 *       compatible with previous WebKit.
 */
void ewk_view_load_finished(Evas_Object* ewkView, const Ewk_Frame_Load_Error* error)
{
    DBG("ewkView=%p, error=%p", ewkView, error);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
#if ENABLE(TIZEN_WHITE_LOADING_FIX)
    /* If we reach this point and rendering is still disabled, WebCore will not
     * trigger the didFirstVisuallyNonEmptyLayout signal anymore. So, we
     * forcefully re-enable the rendering.
     * This is needed e.g. for standalone svg loading
     */
    ewk_view_enable_render(ewkView);
#endif

#if ENABLE(TIZEN_RECORDING_SURFACE)
    priv->callOnceAfterLoadFinished = true;
#if !ENABLE(TIZEN_PRE_RENDERING_ENABLE)
    if (priv->recordingSurfaceEnable) {
        float zoom = ewk_view_zoom_get(ewkView);
        priv->recordingSurfaceSetState =  RECORDING_SURFACE_SET_STATE_INIT;
        priv->recordingSurfaceSetList = ewk_recording_surface_set_free(priv->recordingSurfaceSetList);
        priv->recordingSurfaceSetList = ewk_recording_surface_set_base_record(priv->recordingSurfaceSetList, ewkView, zoom);
        priv->recordingSurfaceSetState= RECORDING_SURFACE_SET_STATE_COMPLETE;
        priv->recordingSurfaceSetLoadFinished = true;
    }
#endif
#endif

#if ENABLE(TIZEN_PRE_RENDERING_ENABLE) && ENABLE(TIZEN_PRE_RENDERING_ACTIVATED)
    evas_object_smart_callback_call(ewkView, "pre,rendering,activated", 0);
#endif
    evas_object_smart_callback_call(ewkView, "load,finished", (void*)error);

#if ENABLE(TIZEN_PAGE_CACHE)
    if (priv->cachedPageData.isRestored) {
        priv->cachedPageData.isRestored = false;
        ewk_view_zoom_set(ewkView, priv->cachedPageData.zoomLevel, 0, 0);
        ewk_frame_scroll_set(smartData->main_frame, priv->cachedPageData.scrollPos.x(), priv->cachedPageData.scrollPos.y());
    }
#endif
#if ENABLE(TIZEN_PRE_RENDERING_ENABLE)
    // when load finished, it need to pre-render forcely.
    ewk_view_pre_render_start(ewkView);
#endif
#if ENABLE(TIZEN_RECORDING_SURFACE)
    ewk_view_recording_surface_start(ewkView);
#endif
}

/**
 * @internal
 * Reports load failed with error information.
 *
 * Emits signal: "load,error" with pointer to Ewk_Frame_Load_Error.
 */
void ewk_view_load_error(Evas_Object* ewkView, const Ewk_Frame_Load_Error* error)
{
    DBG("ewkView=%p, error=%p", ewkView, error);
    evas_object_smart_callback_call(ewkView, "load,error", (void*)error);
}

/**
 * @internal
 * Reports load progress changed.
 *
 * Emits signal: "load,progress" with pointer to a double from 0.0 to 1.0.
 */
void ewk_view_load_progress_changed(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    // Evas_Coord width, height;
    double progress = priv->page->progress()->estimatedProgress();

    DBG("ewkView=%p (p=%0.3f)", ewkView, progress);

    evas_object_smart_callback_call(ewkView, "load,progress", &progress);
}

/**
 * @internal
 * Reports view @param ewkView should be restored to default conditions
 *
 * @param ewkView View.
 * @param frame Frame that originated restore.
 *
 * Emits signal: "restore" with frame.
 */
void ewk_view_restore_state(Evas_Object* ewkView, Evas_Object* frame)
{
    evas_object_smart_callback_call(ewkView, "restore", frame);
}

/**
 * @internal
 * Delegates to browser the creation of a new window. If it is not implemented,
 * current view is returned, so navigation might continue in same window. If
 * browser supports the creation of new windows, a new Ewk_Window_Features is
 * created and passed to browser. If it intends to keep the request for opening
 * the window later it must increments the Ewk_Winwdow_Features ref count by
 * calling ewk_window_features_ref(window_features). Otherwise this struct will
 * be freed after returning to this function.
 *
 * @param ewkView Current view.
 * @param javascript @c true if the new window is originated from javascript,
 * @c false otherwise
 * @param window_features Features of the new window being created. If it's @c
 * 0, it will be created a window with default features.
 *
 * @return New view, in case smart class implements the creation of new windows;
 * else, current view @param ewkView or @c 0 on failure.
 *
 * @see ewk_window_features_ref().
 */
#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
Evas_Object* ewk_view_window_create(Evas_Object* ewkView, bool javascript, bool isMobile, const WebCore::WindowFeatures* coreFeatures, const WebCore::NavigationAction& action, const WTF::String& frameName)
#else
Evas_Object* ewk_view_window_create(Evas_Object* ewkView, bool javascript, const WebCore::WindowFeatures* coreFeatures)
#endif
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    if (!smartData->api->window_create)
        return ewkView;

    if (javascript) {
        if (!frameName.isEmpty())
            priv->frameName = eina_stringshare_add(frameName.utf8().data());
        else
            priv->frameName = 0;
    }

    Ewk_Window_Features* window_features = ewk_window_features_new_from_core(coreFeatures);
    Evas_Object* view = smartData->api->window_create(smartData, javascript, isMobile, window_features, action.type(), priv->frameName);

    if (javascript)
        priv->formWindow = view;

    ewk_window_features_unref(window_features);
#else
    if (!smartData->api->window_create)
        return ewkView;

    Ewk_Window_Features* windowFeatures = ewk_window_features_new_from_core(coreFeatures);
    if (!windowFeatures)
        return 0;

    Evas_Object* view = smartData->api->window_create(smartData, javascript, windowFeatures);
    ewk_window_features_unref(windowFeatures);

#endif
    return view;
}

#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
Evas_Object* ewk_view_form_window_get(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->formWindow;
}
#endif

/**
 * @internal
 * Reports a window should be closed. It's client responsibility to decide if
 * the window should in fact be closed. So, if only windows created by javascript
 * are allowed to be closed by this call, browser needs to save the javascript
 * flag when the window is created. Since a window can close itself (for example
 * with a 'self.close()' in Javascript) browser must postpone the deletion to an
 * idler.
 *
 * @param ewkView View to be closed.
 */
void ewk_view_window_close(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
#endif

    ewk_view_stop(ewkView);
    if (!smartData->api->window_close)
        return;
    smartData->api->window_close(smartData);
}

/**
 * @internal
 * Reports mouse has moved over a link.
 *
 * Emits signal: "link,hover,in"
 */
void ewk_view_mouse_link_hover_in(Evas_Object* ewkView, void* data)
{
    evas_object_smart_callback_call(ewkView, "link,hover,in", data);
}

/**
 * @internal
 * Reports mouse is not over a link anymore.
 *
 * Emits signal: "link,hover,out"
 */
void ewk_view_mouse_link_hover_out(Evas_Object* ewkView)
{
    evas_object_smart_callback_call(ewkView, "link,hover,out", 0);
}

/**
 * @internal
 * Set toolbar visible.
 *
 * Emits signal: "toolbars,visible,set" with a pointer to a boolean.
 */
void ewk_view_toolbars_visible_set(Evas_Object* ewkView, bool visible)
{
    DBG("ewkView=%p (visible=%d)", ewkView, !!visible);
    evas_object_smart_callback_call(ewkView, "toolbars,visible,set", &visible);
}

/**
 * @internal
 * Get toolbar visibility.
 *
 * @param ewkView View.
 * @param visible boolean pointer in which to save the result. It defaults
 * to @c FALSE, i.e. if browser does no listen to emitted signal, it means
 * there are no toolbars and therefore they are not visible.
 *
 * Emits signal: "toolbars,visible,get" with a pointer to a boolean.
 */
void ewk_view_toolbars_visible_get(Evas_Object* ewkView, bool* visible)
{
    DBG("%s, ewkView=%p", __func__, ewkView);
    *visible = false;
    evas_object_smart_callback_call(ewkView, "toolbars,visible,get", visible);
}

/**
 * @internal
 * Set statusbar visible.
 *
 * @param ewkView View.
 * @param visible @c TRUE if statusbar are visible, @c FALSE otherwise.
 *
 * Emits signal: "statusbar,visible,set" with a pointer to a boolean.
 */
void ewk_view_statusbar_visible_set(Evas_Object* ewkView, bool  visible)
{
    DBG("ewkView=%p (visible=%d)", ewkView, !!visible);
    evas_object_smart_callback_call(ewkView, "statusbar,visible,set", &visible);
}

/**
 * @internal
 * Get statusbar visibility.
 *
 * @param ewkView View.
 * @param visible boolean pointer in which to save the result. It defaults
 * to @c FALSE, i.e. if browser does no listen to emitted signal, it means
 * there is no statusbar and therefore it is not visible.
 *
 * Emits signal: "statusbar,visible,get" with a pointer to a boolean.
 */
void ewk_view_statusbar_visible_get(Evas_Object* ewkView, bool* visible)
{
    DBG("%s, ewkView=%p", __func__, ewkView);
    *visible = false;
    evas_object_smart_callback_call(ewkView, "statusbar,visible,get", visible);
}

/**
 * @internal
 * Set text of statusbar
 *
 * @param ewkView View.
 * @param text New text to put on statusbar.
 *
 * Emits signal: "statusbar,text,set" with a string.
 */
void ewk_view_statusbar_text_set(Evas_Object* ewkView, const char* text)
{
    DBG("ewkView=%p (text=%s)", ewkView, text);
    INF("status bar text set: %s", text);
    evas_object_smart_callback_call(ewkView, "statusbar,text,set", (void*)text);
}

/**
 * @internal
 * Set scrollbars visible.
 *
 * @param ewkView View.
 * @param visible @c TRUE if scrollbars are visible, @c FALSE otherwise.
 *
 * Emits signal: "scrollbars,visible,set" with a pointer to a boolean.
 */
void ewk_view_scrollbars_visible_set(Evas_Object* ewkView, bool visible)
{
    DBG("ewkView=%p (visible=%d)", ewkView, !!visible);
    evas_object_smart_callback_call(ewkView, "scrollbars,visible,set", &visible);
}

/**
 * @internal
 * Get scrollbars visibility.
 *
 * @param ewkView View.
 * @param visible boolean pointer in which to save the result. It defaults
 * to @c FALSE, i.e. if browser does no listen to emitted signal, it means
 * there are no scrollbars and therefore they are not visible.
 *
 * Emits signal: "scrollbars,visible,get" with a pointer to a boolean.
 */
void ewk_view_scrollbars_visible_get(Evas_Object* ewkView, bool* visible)
{
    DBG("%s, ewkView=%p", __func__, ewkView);
    *visible = false;
    evas_object_smart_callback_call(ewkView, "scrollbars,visible,get", visible);
}

/**
 * @internal
 * Set menubar visible.
 *
 * @param ewkView View.
 * @param visible @c TRUE if menubar is visible, @c FALSE otherwise.
 *
 * Emits signal: "menubar,visible,set" with a pointer to a boolean.
 */
void ewk_view_menubar_visible_set(Evas_Object* ewkView, bool visible)
{
    DBG("ewkView=%p (visible=%d)", ewkView, !!visible);
    evas_object_smart_callback_call(ewkView, "menubar,visible,set", &visible);
}

/**
 * @internal
 * Get menubar visibility.
 *
 * @param ewkView View.
 * @param visible boolean pointer in which to save the result. It defaults
 * to @c FALSE, i.e. if browser does no listen to emitted signal, it means
 * there is no menubar and therefore it is not visible.
 *
 * Emits signal: "menubar,visible,get" with a pointer to a boolean.
 */
void ewk_view_menubar_visible_get(Evas_Object* ewkView, bool* visible)
{
    DBG("%s, ewkView=%p", __func__, ewkView);
    *visible = false;
    evas_object_smart_callback_call(ewkView, "menubar,visible,get", visible);
}

/**
 * @internal
 * Set tooltip text and display if it is currently hidden.
 *
 * @param ewkView View.
 * @param text Text to set tooltip to.
 *
 * Emits signal: "tooltip,text,set" with a string. If tooltip must be actually
 * removed, text will be 0 or '\0'
 */
void ewk_view_tooltip_text_set(Evas_Object* ewkView, const char* text)
{
    DBG("ewkView=%p text=%s", ewkView, text);
    evas_object_smart_callback_call(ewkView, "tooltip,text,set", (void*)text);
}

/**
 * @internal
 *
 * @param ewkView View.
 * @param message String to show on console.
 * @param lineNumber Line number.
 * @sourceID Source id.
 *
 */
void ewk_view_add_console_message(Evas_Object* ewkView, const char* message, unsigned int lineNumber, const char* sourceID)
{
    DBG("ewkView=%p message=%s lineNumber=%u sourceID=%s", ewkView, message, lineNumber, sourceID);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->add_console_message);
    smartData->api->add_console_message(smartData, message, lineNumber, sourceID);
}

/**
 * @internal
 *
 * Reports that FrameView object has been created.
 * Allows to repaint the frame completely even if the areas are out of the screen
 * when @ewkView is an instance of ewk_view_tiled.
 *
 * @param ewkView view object
 */
void ewk_view_frame_view_creation_notify(Evas_Object* ewkView)
{
    EWK_VIEW_TILED_TYPE_CHECK_OR_RETURN(ewkView);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    ewk_frame_paint_full_set(smartData->main_frame, true);
}

bool ewk_view_focus_can_cycle(Evas_Object* ewkView, Ewk_Focus_Direction direction)
{
    DBG("ewkView=%p direction=%d", ewkView, direction);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, false);

    if (!smartData->api->focus_can_cycle)
        return false;

    return smartData->api->focus_can_cycle(smartData, direction);
}

void ewk_view_run_javascript_alert(Evas_Object* ewkView, Evas_Object* frame, const char* message)
{
    DBG("ewkView=%p frame=%p message=%s", ewkView, frame, message);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);

    if (!smartData->api->run_javascript_alert)
        return;

    smartData->api->run_javascript_alert(smartData, frame, message);
}

bool ewk_view_run_javascript_confirm(Evas_Object* ewkView, Evas_Object* frame, const char* message)
{
    DBG("ewkView=%p frame=%p message=%s", ewkView, frame, message);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, false);

    if (!smartData->api->run_javascript_confirm)
        return false;

    return smartData->api->run_javascript_confirm(smartData, frame, message);
}

bool ewk_view_run_javascript_prompt(Evas_Object* ewkView, Evas_Object* frame, const char* message, const char* defaultValue, char** value)
{
    DBG("ewkView=%p frame=%p message=%s", ewkView, frame, message);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, false);

    if (!smartData->api->run_javascript_prompt)
        return false;

    return smartData->api->run_javascript_prompt(smartData, frame, message, defaultValue, value);
}

/**
 * @internal
 * Delegates to client to decide whether a script must be stopped because it's
 * running for too long. If client does not implement it, it goes to default
 * implementation, which logs and returns false. Client may remove log by
 * setting this function 0, which will just return false.
 *
 * @param ewkView View.
 *
 * @return @c true if script should be stopped; @c false otherwise
 */
bool ewk_view_should_interrupt_javascript(Evas_Object* ewkView)
{
    DBG("ewkView=%p", ewkView);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, false);

    if (!smartData->api->should_interrupt_javascript)
        return false;

    return smartData->api->should_interrupt_javascript(smartData);
}

/**
 * @internal
 * This is called whenever the web site shown in @param frame is asking to store data
 * to the database @param databaseName and the quota allocated to that web site
 * is exceeded. Browser may use this to increase the size of quota before the
 * originating operationa fails.
 *
 * @param ewkView View.
 * @param frame The frame whose web page exceeded its database quota.
 * @param databaseName Database name.
 * @param currentSize Current size of this database
 * @param expectedSize The expected size of this database in order to fulfill
 * site's requirement.
 */
uint64_t ewk_view_exceeded_database_quota(Evas_Object* ewkView, Evas_Object* frame, const char* databaseName, uint64_t currentSize, uint64_t expectedSize)
{
    DBG("ewkView=%p", ewkView);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, 0);
    if (!smartData->api->exceeded_database_quota)
        return 0;

    INF("currentSize=%" PRIu64 " expectedSize=%" PRIu64, currentSize, expectedSize);
    return smartData->api->exceeded_database_quota(smartData, frame, databaseName, currentSize, expectedSize);
}

/**
 * @internal
 * Open panel to choose a file.
 *
 * @param ewkView View.
 * @param frame Frame in which operation is required.
 * @param allowsMultipleFiles @c true when more than one file may be selected, @c false otherwise.
 * @param acceptMIMETypes List of accepted mime types. It is passed to child objects as an Eina_List of char pointers that is freed automatically.
 * @param selectedFilenames List of files selected.
 *
 * @return @false if user canceled file selection; @true if confirmed.
 */
bool ewk_view_run_open_panel(Evas_Object* ewkView, Evas_Object* frame, bool allowsMultipleFiles, const WTF::Vector<WTF::String>& acceptMIMETypes, Eina_List** selectedFilenames)
{
    DBG("ewkView=%p frame=%p allows_multiple_files=%d", ewkView, frame, allowsMultipleFiles);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, false);

    if (!smartData->api->run_open_panel)
        return false;

    *selectedFilenames = 0;

    Eina_List* cAcceptMIMETypes = 0;
    for (WTF::Vector<WTF::String>::const_iterator iterator = acceptMIMETypes.begin(); iterator != acceptMIMETypes.end(); ++iterator)
        cAcceptMIMETypes = eina_list_append(cAcceptMIMETypes, strdup((*iterator).utf8().data()));

    bool confirm = smartData->api->run_open_panel(smartData, frame, allowsMultipleFiles, cAcceptMIMETypes, selectedFilenames);
    if (!confirm && *selectedFilenames)
        ERR("Canceled file selection, but selected filenames != 0. Free names before return.");

    void* item = 0;
    EINA_LIST_FREE(cAcceptMIMETypes, item)
        free(item);

    return confirm;
}

void ewk_view_repaint(Evas_Object* ewkView, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height)
{
    DBG("ewkView=%p, region=%d,%d + %dx%d", ewkView, x, y, width, height);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (!priv->main_frame->contentRenderer()) {
        ERR("no main frame content renderer.");
        return;
    }

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    Evas_Coord sx = 0, sy = 0;
    float scale = 1.0f;

#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING)
    if (!priv->ignoreCairoScale) {
#endif
        ewk_frame_scroll_pos_get(smartData->main_frame, &sx, &sy);
        if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame))
            scale = ewk_view_zoom_get(ewkView);
#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING)
    }

    if (smartData->api->selective_rendering_is_enabled(smartData)) {
        /* invalidate an old update after relayout durring scrolling */
        WebCore::FrameView* view = priv->main_frame->view();
        view->removeDelayedUpdateRegionsInArea(WebCore::IntRect(x, y, width, height));
    }
#endif
    _ewk_view_repaint_add(priv, x, y, width, height, sx, sy, scale);
#else
    _ewk_view_repaint_add(priv, x, y, width, height);
#endif
    _ewk_view_smart_changed(smartData);
}

void ewk_view_scroll(Evas_Object* ewkView, Evas_Coord deltaX, Evas_Coord deltaY, Evas_Coord scrollX, Evas_Coord scrollY, Evas_Coord scrollWidth, Evas_Coord scrollHeight, Evas_Coord centerX, Evas_Coord centerY, Evas_Coord centerWidth, Evas_Coord centerHeight)
{
    DBG("ewkView=%p, delta: %d,%d, scroll: %d,%d+%dx%d, clip: %d,%d+%dx%d",
        ewkView, deltaX, deltaY, scrollX, scrollY, scrollWidth, scrollHeight, centerX, centerY, centerWidth, centerHeight);

    if ((scrollX != centerX) || (scrollY != centerY) || (scrollWidth != centerWidth) || (scrollHeight != centerHeight))
        WRN("scroll region and clip are different! %d,%d+%dx%d and %d,%d+%dx%d",
            scrollX, scrollY, scrollWidth, scrollHeight, centerX, centerY, centerWidth, centerHeight);

    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);

#if ENABLE(TIZEN_WEAK_SCROLL)
    if (!ewk_frame_weak_scroll_moving_viewport_get(smartData->main_frame))
        return;
#endif

    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    EINA_SAFETY_ON_TRUE_RETURN(!deltaX && !deltaY);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    float zoom = 1.0f;
    if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame))
        zoom = ewk_view_zoom_get(ewkView);
    _ewk_view_scroll_add(priv, deltaX, deltaY, scrollX * zoom, scrollY * zoom, scrollWidth * zoom, scrollHeight * zoom);
#else
    _ewk_view_scroll_add(priv, deltaX, deltaY, scrollX, scrollY, scrollWidth, scrollHeight);
#endif

    _ewk_view_smart_changed(smartData);
}

WebCore::Page* ewk_view_core_page_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->page;
}

/**
 * Creates a new frame for given url and owner element.
 *
 * Emits "frame,created" with the new frame object on success.
 */
WTF::PassRefPtr<WebCore::Frame> ewk_view_frame_create(Evas_Object* ewkView, Evas_Object* frame, const WTF::String& name, WebCore::HTMLFrameOwnerElement* ownerElement, const WebCore::KURL& url, const WTF::String& referrer)
{
    DBG("ewkView=%p, frame=%p, name=%s, ownerElement=%p, url=%s, referrer=%s",
        ewkView, frame, name.utf8().data(), ownerElement,
        url.string().utf8().data(), referrer.utf8().data());

    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    WTF::RefPtr<WebCore::Frame> coreFrame = _ewk_view_core_frame_new
                                         (smartData, priv, ownerElement);
    if (!coreFrame) {
        ERR("Could not create child core frame '%s'", name.utf8().data());
        return 0;
    }

    if (!ewk_frame_child_add(frame, coreFrame, name, url, referrer)) {
        ERR("Could not create child frame object '%s'", name.utf8().data());
        return 0;
    }

    // The creation of the frame may have removed itself already.
    if (!coreFrame->page() || !coreFrame->tree() || !coreFrame->tree()->parent())
        return 0;

    smartData->changed.frame_rect = true;
    _ewk_view_smart_changed(smartData);

    return coreFrame.release();
}

WTF::PassRefPtr<WebCore::Widget> ewk_view_plugin_create(Evas_Object* ewkView, Evas_Object* frame, const WebCore::IntSize& pluginSize, WebCore::HTMLPlugInElement* element, const WebCore::KURL& url, const WTF::Vector<WTF::String>& paramNames, const WTF::Vector<WTF::String>& paramValues, const WTF::String& mimeType, bool loadManually)
{
    DBG("ewkView=%p, frame=%p, size=%dx%d, element=%p, url=%s, mimeType=%s",
        ewkView, frame, pluginSize.width(), pluginSize.height(), element,
        url.string().utf8().data(), mimeType.utf8().data());

    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    smartData->changed.frame_rect = true;
    _ewk_view_smart_changed(smartData);

    return ewk_frame_plugin_create
               (frame, pluginSize, element, url, paramNames, paramValues,
               mimeType, loadManually);
}

/**
 * @internal
 *
 * Creates a new popup with options when a select widget was clicked.
 *
 * @param client PopupMenuClient instance that allows communication with webkit.
 * @param selected Selected item.
 * @param rect Menu's position.
 *
 * Emits: "popup,create" with a list of Ewk_Menu containing each item's data
 */
void ewk_view_popup_new(Evas_Object* ewkView, WebCore::PopupMenuClient* client, int selected, const WebCore::IntRect& rect)
{
    INF("ewkView=%p", ewkView);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (priv->popup.menuClient)
        ewk_view_popup_destroy(ewkView);

    priv->popup.menuClient = client;

    // populate items
    const int size = client->listSize();
    for (int i = 0; i < size; ++i) {
        Ewk_Menu_Item* item = static_cast<Ewk_Menu_Item*>(malloc(sizeof(*item)));
        if (client->itemIsSeparator(i))
            item->type = EWK_MENU_SEPARATOR;
        else if (client->itemIsLabel(i))
            item->type = EWK_MENU_GROUP;
        else
            item->type = EWK_MENU_OPTION;
        item->text = eina_stringshare_add(client->itemText(i).utf8().data());

        priv->popup.menu.items = eina_list_append(priv->popup.menu.items, item);
    }

    priv->popup.menu.x = rect.x();
    priv->popup.menu.y = rect.y();
    priv->popup.menu.width = rect.width();
    priv->popup.menu.height = rect.height();
    evas_object_smart_callback_call(ewkView, "popup,create", &priv->popup.menu);
}

Eina_Bool ewk_view_popup_destroy(Evas_Object* ewkView)
{
    INF("ewkView=%p", ewkView);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (!priv->popup.menuClient)
        return false;

    evas_object_smart_callback_call(ewkView, "popup,willdelete", &priv->popup.menu);

    void* itemv;
    EINA_LIST_FREE(priv->popup.menu.items, itemv) {
        Ewk_Menu_Item* item = static_cast<Ewk_Menu_Item*>(itemv);
        eina_stringshare_del(item->text);
        free(item);
    }
    priv->popup.menuClient->popupDidHide();
    priv->popup.menuClient = 0;

    return true;
}

void ewk_view_popup_selected_set(Evas_Object* ewkView, int index)
{
    INF("ewkView=%p", ewkView);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    EINA_SAFETY_ON_NULL_RETURN(priv->popup.menuClient);

    priv->popup.menuClient->valueChanged(index);
}

/**
 * @internal
 * Request a download to user.
 *
 * @param ewkView View.
 * @oaram download Ewk_Download struct to be sent.
 *
 * Emits: "download,request" with an Ewk_Download containing the details of the
 * requested download. The download per se must be handled outside of webkit.
 */
void ewk_view_download_request(Evas_Object* ewkView, Ewk_Download* download)
{
    DBG("ewkView=%p", ewkView);
    evas_object_smart_callback_call(ewkView, "download,request", download);
}

/**
 * @internal
 * Reports the JS window object was cleared.
 *
 * @param ewkView view.
 * @param frame the frame.
 */
void ewk_view_js_window_object_clear(Evas_Object* ewkView, Evas_Object* frame)
{
    evas_object_smart_callback_call(ewkView, "js,windowobject,clear", frame);
}

/**
 * @internal
 * Reports the viewport has changed.
 *
 * @param arguments viewport argument.
 *
 * Emits signal: "viewport,changed" with no parameters.
 */
void ewk_view_viewport_attributes_set(Evas_Object* ewkView, const WebCore::ViewportArguments& arguments)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);

    priv->viewportArguments = arguments;
    bool isViewportArgumentExist = 0;
#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
    // bool isViewportArgumentExist = !(arguments == WebCore::ViewportArguments());
    // evas_object_smart_callback_call(ewkView, "viewport,changed", &isViewportArgumentExist);
    // return;
    isViewportArgumentExist = !(arguments == WebCore::ViewportArguments());
#endif
    evas_object_smart_callback_call(ewkView, "viewport,changed", &isViewportArgumentExist);
}

void ewk_view_viewport_attributes_get(const Evas_Object* ewkView, int* width, int* height, float* initScale, float* maxScale, float* minScale, float* devicePixelRatio, Eina_Bool* userScalable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    WebCore::ViewportAttributes attributes = _ewk_view_viewport_attributes_compute(ewkView);

    if (width)
        *width = attributes.layoutSize.width();
    if (height)
        *height = attributes.layoutSize.height();
    if (initScale)
        *initScale = attributes.initialScale;
    if (maxScale)
        *maxScale = attributes.maximumScale;
    if (minScale)
        *minScale = attributes.minimumScale;
    if (devicePixelRatio)
        *devicePixelRatio = attributes.devicePixelRatio;
    if (userScalable)
        *userScalable = static_cast<bool>(attributes.userScalable);
}

Eina_Bool ewk_view_zoom_range_set(Evas_Object* ewkView, float minScale, float maxScale)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (maxScale < minScale) {
        WRN("minScale is larger than maxScale");
        return false;
    }

#if ENABLE(TIZEN_WEAK_ZOOM_POSITION)
    minScale = ROUNDED_ZOOM(defaultTileWidth, minScale);
    maxScale = ROUNDED_ZOOM(defaultTileWidth, maxScale);
#endif

    priv->settings.zoomRange.minScale = minScale;
    priv->settings.zoomRange.maxScale = maxScale;

    return true;
}

float ewk_view_zoom_range_min_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, -1.0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, -1.0);

    return priv->settings.zoomRange.minScale;
}

float ewk_view_zoom_range_max_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, -1.0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, -1.0);

    return priv->settings.zoomRange.maxScale;
}

Eina_Bool ewk_view_user_scalable_set(Evas_Object* ewkView, Eina_Bool userScalable)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    priv->settings.zoomRange.userScalable = userScalable;

    return true;
}

Eina_Bool ewk_view_user_scalable_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    return priv->settings.zoomRange.userScalable;
}

float ewk_view_device_pixel_ratio_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, -1.0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, -1.0);

    return priv->settings.devicePixelRatio;
}

void ewk_view_did_first_visually_nonempty_layout(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    if (!priv->flags.viewCleared) {
        ewk_view_frame_main_cleared(ewkView);
        ewk_view_enable_render(ewkView);
        priv->flags.viewCleared = true;

#if ENABLE(TIZEN_CONTENTS_SIZE_SET_ON_FLUSH)
        //Prevent loss of content size after backing store flush.
        int width, height;
        ewk_frame_contents_size_get(smartData->main_frame, &width, &height);
        ewk_tiled_backing_store_contents_resize(smartData->backing_store, width, height);
#endif

    }
}

/**
 * @internal
 * Dispatch finished loading.
 *
 * @param ewkView view.
 */
void ewk_view_dispatch_did_finish_loading(Evas_Object* ewkView)
{
#if !ENABLE(TIZEN_WHITE_LOADING_FIX)
    /* If we reach this point and rendering is still disabled, WebCore will not
     * trigger the didFirstVisuallyNonEmptyLayout signal anymore. So, we
     * forcefully re-enable the rendering.
     */
    ewk_view_did_first_visually_nonempty_layout(ewkView);
#endif
}

void ewk_view_transition_to_commited_for_newpage(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    ewk_view_disable_render(ewkView);
    priv->flags.viewCleared = false;
}


/**
 * @internal
 * Reports a requeset will be loaded. It's client responsibility to decide if
 * request would be used. If @return is true, loader will try to load. Else,
 * Loader ignore action of request.
 *
 * @param ewkView View to load
 * @param request Request which contain url to navigate
 */
bool ewk_view_navigation_policy_decision(Evas_Object* ewkView, Ewk_Frame_Resource_Request* request)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, true);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, true);

    if (!smartData->api->navigation_policy_decision)
        return true;

    return smartData->api->navigation_policy_decision(smartData, request);
}

Eina_Bool ewk_view_js_object_add(Evas_Object* ewkView, Ewk_JS_Object* object, const char* objectName)
{
#if ENABLE(NETSCAPE_PLUGIN_API)
#if ENABLE(TIZEN_JS_API_FIX)
    EINA_SAFETY_ON_NULL_RETURN_VAL(object, false);
#endif // ENABLE_TIZEN_JS_API_FIX
    if (object->view) // object has already been added to another ewk_view
        return false;
    object->name = eina_stringshare_add(objectName);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    JSC::JSLock lock(JSC::SilenceAssertionsOnly);
    WebCore::JSDOMWindow* window = toJSDOMWindow(priv->main_frame, WebCore::mainThreadNormalWorld());
    JSC::Bindings::RootObject* root;
    root = priv->main_frame->script()->bindingRootObject();

    if (!window) {
        ERR("Warning: couldn't get window object");
        return false;
    }

    JSC::ExecState* executeState = window->globalExec();

    object->view = ewkView;
    JSC::JSObject* runtimeObject = (JSC::JSObject*)JSC::Bindings::CInstance::create((NPObject*)object, root)->createRuntimeObject(executeState);
    JSC::Identifier id = JSC::Identifier(executeState, objectName);

    JSC::PutPropertySlot slot;
    window->methodTable()->put(window, executeState, id, runtimeObject, slot);
    return true;
#else
    return false;
#endif // ENABLE(NETSCAPE_PLUGIN_API)
}

#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
/**
 * @internal
 * Reports that the contents will be resized. This function decidess whether
 * to allow the resize.
 *
 * @param ewkView view.
 * @param w new content width.
 * @param h new content height.
 */
Eina_Bool ewk_view_contents_size_change_possible(Evas_Object* ewkView, int w, int h)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, true);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, true);

    const char* url = ewk_view_uri_get(ewkView);
    String problem_url(url);

    int viewportWidth = priv->viewportAttributes.width;

#if ENABLE(TIZEN_SCALEPAGE_SUPPORT)
    if (!ewk_view_zoom_cairo_scaling_get(ewkView))
        viewportWidth *= ewk_view_zoom_get(ewkView);
#endif

    return true;
}
#endif

/**
 * @internal
 * Reports that the contents have resized. The ewk_view calls contents_resize,
 * which can be reimplemented as needed.
 *
 * @param ewkView view.
 * @param width new content width.
 * @param height new content height.
 */
void ewk_view_contents_size_changed(Evas_Object* ewkView, int width, int height)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->contents_resize);

#if ENABLE(TIZEN_RECORDING_SURFACE)
    if (smartData->_priv->recordingSurfaceEnable && smartData->_priv->recordingSurfaceSetLoadFinished) {
        float zoom = ewk_view_zoom_get(ewkView);

        smartData->_priv->recordingSurfaceSetState = RECORDING_SURFACE_SET_STATE_INIT;
        smartData->_priv->recordingSurfaceSetList = ewk_recording_surface_set_free(smartData->_priv->recordingSurfaceSetList);
        smartData->_priv->recordingSurfaceSetList = ewk_recording_surface_set_base_record(smartData->_priv->recordingSurfaceSetList, ewkView, zoom);
        smartData->_priv->recordingSurfaceSetState = RECORDING_SURFACE_SET_STATE_COMPLETE;
    }
#endif

    if (!smartData->api->contents_resize(smartData, width, height))
        ERR("failed to resize contents to %dx%d", width, height);
}

/**
 * @internal
 * Gets page size from frameview.
 *
 * @param ewkView view.
 *
 * @return page size.
 */
WebCore::FloatRect ewk_view_page_rect_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);

    WebCore::Frame* main_frame = priv->page->mainFrame();
    return main_frame->view()->frameRect();
}

#if ENABLE(TOUCH_EVENTS)
void ewk_view_need_touch_events_set(Evas_Object* ewkView, bool needed)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);

    priv->flags.needTouchEvents = needed;
}

bool ewk_view_need_touch_events_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->flags.needTouchEvents;
}
#endif

Eina_Bool ewk_view_mode_set(Evas_Object* ewkView, Ewk_View_Mode viewMode)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    priv->page->setViewMode(static_cast<WebCore::Page::ViewMode>(viewMode));
    return true;
}

Ewk_View_Mode ewk_view_mode_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, EWK_VIEW_MODE_INVALID);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, EWK_VIEW_MODE_INVALID);

    return static_cast<Ewk_View_Mode>(priv->page->viewMode());
}

Eina_Bool ewk_view_mixed_content_displayed_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->flags.hasDisplayedMixedContent;
}

Eina_Bool ewk_view_mixed_content_run_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->flags.hasRunMixedContent;
}

/**
 * @internal
 * Reports the view that editor client selection has changed.
 *
 * @param ewkView View.
 *
 * Emits signal: "editorclient,selection,changed" with no parameters.
 */
void ewk_view_editor_client_selection_changed(Evas_Object* ewkView)
{
    evas_object_smart_callback_call(ewkView, "editorclient,selection,changed", 0);
}

/** TIZEN_ APIs */

void ewk_view_device_size_get(const Evas_Object* ewkView, float* w, float* h)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);

    float device_dpi = WebCore::getDPI();

    int device_width_resolution = (int) priv->page->chrome()->client()->windowRect().width();
    int device_height_resolution = (int) priv->page->chrome()->client()->windowRect().height();

    float aspect_ratio = (float)(device_height_resolution) / (float)(device_width_resolution);

    float width_size = (device_width_resolution + device_height_resolution) / (device_dpi * (1 + aspect_ratio));
    float height_size = width_size * aspect_ratio;

    *w = width_size * CENTI_PER_INCH;
    *h = height_size * CENTI_PER_INCH;
}

#if ENABLE(TIZEN_ISF_PORT) 
Ecore_IMF_Context* getImContextFromeView(Evas_Object* webview)
{
    if (!webview)
        return 0;

    EWK_VIEW_SD_GET_OR_RETURN(webview, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->imContext; /* 'priv' can not be 0 */
}
#endif

#if ENABLE(TIZEN_PLUGIN_PARENT_WINDOW)
static Evas_Object* _ewk_view_parent_window_get(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    Evas_Object* window = priv->settings.parentWindow;
    if (!window && smartData->base.evas) {
        Ecore_Evas* ee = ecore_evas_ecore_evas_get(smartData->base.evas);
        if (ee)
            window = ecore_evas_object_associate_get(ee);
    }
    return window;
}
#endif // ENABLE(TIZEN_PLUGIN_PARENT_WINDOW)

#if ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
void ewk_view_events_repeat_to_plugin(Evas_Object* ewkView, Eina_Bool enabled)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    evas_object_repeat_events_set(smartData->events_rect, enabled);
}

void ewk_view_events_handled_by_plugin_changed(Evas_Object* ewkView, Eina_Bool newState)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->events_handled_by_plugin_changed);

    smartData->api->events_handled_by_plugin_changed(smartData, newState);
}
#endif

void ewk_view_events_invalidate_on_plugin(Evas_Object* ewkView, Eina_Bool enabled)
{
#if ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    if (WebCore::PluginView::currentPluginHandlingEvents()) {
        if (enabled)
            evas_object_data_set(WebCore::PluginView::currentPluginHandlingEvents()->getPluginCanvas(), "ev",
                reinterpret_cast<void*>(static_cast<intptr_t>(0x01)));
        else
            evas_object_data_del(WebCore::PluginView::currentPluginHandlingEvents()->getPluginCanvas(), "ev");
    }
#else
    ERR("NETSCAPE_PLUGIN_API && TIZEN_SUPPORT_PLUGINS && TIZEN_DONT_PAN_OVER_SOME_PLUGINS && TIZEN_EVAS_OBJECT_PLUGIN not enabled!");
#endif
}

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
void ewk_view_get_plugin_storage(Evas_Object* ewkView , PluginStorage* pluginStorage)
{
    pluginStorage->pluginCanvas = 0;
    pluginStorage->pluginClipper = 0;
    pluginStorage->parentWindow = 0;
    pluginStorage->webview = 0;

    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    Evas_Object* pluginCanvas = evas_object_image_add(smartData->base.evas);
    if (!pluginCanvas)
        return;
        
    evas_object_image_colorspace_set(pluginCanvas, EVAS_COLORSPACE_ARGB8888);
    evas_object_image_alpha_set(pluginCanvas, false);
    evas_object_image_filled_set(pluginCanvas, true);
    evas_object_show(pluginCanvas);

    pluginStorage->pluginCanvas = pluginCanvas;

    evas_object_smart_member_add(pluginCanvas, smartData->plugin_store);

    Evas_Object* pluginEvasObjectClipper = evas_object_rectangle_add(smartData->base.evas);
    if (pluginEvasObjectClipper) {
        evas_object_smart_member_add(pluginEvasObjectClipper, smartData->plugin_store);
        evas_object_show(pluginEvasObjectClipper);
        pluginStorage->pluginClipper = pluginEvasObjectClipper;
    }

#if ENABLE(TIZEN_PLUGIN_PARENT_WINDOW)
    pluginStorage->parentWindow = _ewk_view_parent_window_get(ewkView);
#else
    pluginStorage->parentWindow = 0;
#endif // ENABLE(TIZEN_PLUGIN_PARENT_WINDOW)
    pluginStorage->webview = ewkView;
    return;
}
#endif // ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)


#if ENABLE(TIZEN_RENDER_SUSPEND)
static void _ewk_view_smart_disable_render(Ewk_View_Smart_Data* smartData)
{
    WRN("not supported by engine. smartData=%p", smartData);
}

static void _ewk_view_smart_enable_render(Ewk_View_Smart_Data* smartData)
{
    WRN("not supported by engine. smartData=%p", smartData);
}
#endif

Eina_Bool ewk_view_selective_rendering_is_enabled(const Evas_Object* ewkView)
{
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->selective_rendering_is_enabled, false);

    return smartData->api->selective_rendering_is_enabled(smartData);
#else
    return false;
#endif
}

Eina_Bool ewk_view_selective_rendering_set(const Evas_Object* ewkView, Eina_Bool value)
{
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->selective_rendering_set, false);

    Eina_Bool result = smartData->api->selective_rendering_set(smartData, value);
#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING)
    priv->delaysHeavyTiles = value;

    if (value == false) {
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        priv->ignoreCairoScale = true;
#endif
        _ewk_view_update_delayed_updates(smartData);
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        priv->ignoreCairoScale = false;
#endif
    }
#endif
    return result;
#else
    return false;
#endif
}

/**
 * @internal
 * Reports to the view that editor client's contents were changed.
 *
 * @param ewkView View.
 *
 * Emits signal: "editorclient,contents,changed" with no parameters.
 */
void ewk_view_editor_client_contents_changed(Evas_Object* ewkView)
{
    evas_object_smart_callback_call(ewkView, "editorclient,contents,changed", 0);
}

/**
 * @internal
 * Defines whether the view has displayed mixed content.
 *
 * When a view has displayed mixed content, any of its frames has loaded an HTTPS URI
 * which has itself loaded and displayed a resource (such as an image) from an insecure,
 * that is, non-HTTPS, URI.
 *
 * @param hasDisplayed Do or do not clear the flag from the view.
 *
 * Emits signal: "mixedcontent,displayed" with no parameters when @p hasDisplayed is @c true.
 */
void ewk_view_mixed_content_displayed_set(Evas_Object* ewkView, bool hasDisplayed)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    priv->flags.hasDisplayedMixedContent = hasDisplayed;

    if (hasDisplayed)
        evas_object_smart_callback_call(ewkView, "mixedcontent,displayed", 0);
}

/**
 * @internal
 * Defines whether the view has run mixed content.
 *
 * When a view has run mixed content, any of its frames has loaded an HTTPS URI
 * which has itself loaded and run a resource (such as a script) from an insecure,
 * that is, non-HTTPS, URI.
 *
 * @param hasRun Do or do not clear the flag from the view.
 *
 * Emits signal: "mixedcontent,run" with no parameters when @p hasRun is @c true.
 */
void ewk_view_mixed_content_run_set(Evas_Object* ewkView, bool hasRun)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    priv->flags.hasRunMixedContent = hasRun;

    if (hasRun)
        evas_object_smart_callback_call(ewkView, "mixedcontent,run", 0);
}

Eina_Bool ewk_view_visibility_state_set(Evas_Object* ewkView, Ewk_Page_Visibility_State pageVisibilityState, Eina_Bool initialState)
{
#if ENABLE(PAGE_VISIBILITY_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    priv->page->setVisibilityState(static_cast<WebCore::PageVisibilityState>(pageVisibilityState), initialState);

    return true;
#else
    DBG("PAGE_VISIBILITY_API is disabled.");
    return false;
#endif
}
Ewk_Page_Visibility_State ewk_view_visibility_state_get(const Evas_Object* ewkView)
{
#if ENABLE(PAGE_VISIBILITY_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, EWK_PAGE_VISIBILITY_STATE_VISIBLE);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, EWK_PAGE_VISIBILITY_STATE_VISIBLE);

    return static_cast<Ewk_Page_Visibility_State>(priv->page->visibilityState());
#else
    DBG("PAGE_VISIBILITY_API is disabled.");
    return EWK_PAGE_VISIBILITY_STATE_VISIBLE;
#endif
}

Eina_Bool ewk_view_zoom_cairo_scaling_get(const Evas_Object* ewkView)
{
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    return ewk_frame_zoom_cairo_scaling_get(smartData->main_frame);
#else
    return false;
#endif
}

Eina_Bool ewk_view_zoom_cairo_scaling_set(Evas_Object* ewkView, Eina_Bool value)
{
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->zoom_cairo_scaling_set, false);
    return smartData->api->zoom_cairo_scaling_set(smartData, value);
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_custom_header_add(Evas_Object* ewkView, const char* name, const char* value)
{
#if ENABLE(TIZEN_CUSTOM_HEADERS)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    priv->settings.customHeaders.add(WTF::String::fromUTF8(name), WTF::String::fromUTF8(value));

    WebCore::FrameLoaderClientEfl* client = static_cast<WebCore::FrameLoaderClientEfl*>(priv->main_frame->loader()->client());
    client->addCustomHeader(WTF::String::fromUTF8(name), WTF::String::fromUTF8(value));
    return true;
#else
    ERR("TIZEN_CUSTOM_HEADERS not enabled!");
    return false;
#endif
}

char* ewk_view_setting_custom_header_get(Evas_Object* ewkView, const char* name)
{
#if ENABLE(TIZEN_CUSTOM_HEADERS)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (priv->settings.customHeaders.contains(name)) {
        String lang = priv->settings.customHeaders.get(name);
        return strdup(lang.utf8().data());
    }
    return 0;
#else
    ERR("TIZEN_CUSTOM_HEADERS not enabled!");
    return 0;
#endif
}

Eina_Bool ewk_view_setting_enable_reader_get(const Evas_Object* ewkView)
{
#if ENABLE(TIZEN_READER)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.enableReader;
#else
    LOG_ERROR("TIZEN_READER is disabled. \n");
    return false;
#endif
}

Eina_Bool ewk_view_setting_enable_reader_set(Evas_Object* ewkView, Eina_Bool enable)
{
#if ENABLE(TIZEN_READER)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.enableReader != enable)
        priv->settings.enableReader = enable;
    return true;
#else
    LOG_ERROR("TIZEN_READER is disabled. \n");
    return false;
#endif
}

/**
 * Get amount of plugins
 *
 * @param ewkView view to get amount of plugins
 *
 * @return amount of plugins, -1 otherwise 
 */
#if ENABLE(TIZEN_DYNAMIC_LOADED_PLUGINS)
unsigned int ewk_view_plugins_size_get(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, -1);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, -1);

    if (priv && priv->main_frame && priv->main_frame->document())
        return priv->main_frame->document()->plugins()->length();

    return -1;
}
#endif

/**
 * Parameter Evas_Object *ewkView is obsolete since plugin's database is not related with specified webview. Will be removed.
 */
Eina_Bool ewk_view_setting_enable_specified_plugin_set(Evas_Object* ewkView, Eina_Bool enable, const char* mimeType)
{
#if ENABLE(TIZEN_ON_OFF_SPECIFIED_PLUGINS)
    EINA_SAFETY_ON_NULL_RETURN_VAL(mimeType, false);

    enable = !!enable;

#if ENABLE(TIZEN_DYNAMIC_LOADED_PLUGINS)
    return _ewk_view_setting_enable_specified_plugin_set(enable, mimeType);
#else
    WebCore::PluginDatabase* pluginDatabase = WebCore::PluginDatabase::installedPlugins(true);
    EINA_SAFETY_ON_NULL_RETURN_VAL(pluginDatabase, false);
    const Vector<WebCore::PluginPackage*> pluginsDB = pluginDatabase->plugins();
    WebCore::PluginPackage* pluginForMime = _ewk_view_plugin_for_mime_type(pluginsDB, mimeType);
    if (pluginForMime)
        pluginForMime->setEnabled(enable);

    return true;
#endif
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_editable_link_active_set(Evas_Object* ewkView, Eina_Bool clickable)
{
#if ENABLE(TIZEN_EDITABLE_LINK_ACTIVE_SET)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    WebCore::EditableLinkBehavior linkBehavior;
    if (clickable)
        linkBehavior = WebCore::EditableLinkDefaultBehavior;
    else
        linkBehavior = WebCore::EditableLinkNeverLive;
    
    if (priv->settings.editableLinkBehavior != linkBehavior) {
        priv->pageSettings->setEditableLinkBehavior(linkBehavior);
        priv->settings.editableLinkBehavior = linkBehavior;
    }
    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_geolocation_get(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_GEOLOCATION)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.geolocation;
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_geolocation_set(Evas_Object* ewkView, Eina_Bool enable)
{
#if ENABLE(TIZEN_GEOLOCATION)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.geolocation != enable) {
        priv->pageSettings->setGeolocationEnabled(enable);
        priv->settings.geolocation = enable;
    }
    return TRUE;
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_css_fixed_as_absolute_set(Evas_Object* ewkView, Eina_Bool enable)
{
#if ENABLE(TIZEN_CSS_FIXED_AS_ABSOLUTE)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    if (priv->settings.fixedAsAbsolute != enable) {
        priv->pageSettings->setFixedAsAbsoluteEnabled(enable);
        priv->settings.fixedAsAbsolute = enable;
    }
    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_css_fixed_as_absolute_get(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_CSS_FIXED_AS_ABSOLUTE)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.fixedAsAbsolute;
#else
    return false;
#endif
}

/**
 * Sets if fast path improvements should be used.
 *
 * @param ewkView view object to set
 * @param enable @c true if we want to use fast path modifications
 * @return @c true on success and @c false on failure.
 */
Eina_Bool ewk_view_setting_css_fixed_fast_path_set(Evas_Object* ewkView, Eina_Bool enable)
{
#if ENABLE(TIZEN_CSS_FIXED_FAST_PATH)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    enable = !!enable;
    if (priv->settings.fixedFastPath != enable) {
        priv->pageSettings->setFixedFastPathImprovementsEnabled(enable);
        priv->settings.fixedFastPath = enable;
    }
    return true;
#else
    return false;
#endif
}

/**
 * Gets if fast path modifications are enabled.
 *
 * @param ewkView view object to get
 *
 * @return @c true if encoding detector is enabled, @c false if not or on errors.
 */
Eina_Bool ewk_view_setting_css_fixed_fast_path_get(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_CSS_FIXED_FAST_PATH)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return priv->settings.fixedFastPath;
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_accelerated_compositing_enable_set(Evas_Object* ewkView, Eina_Bool enable)
{
#if USE(ACCELERATED_COMPOSITING)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    WebCore::Settings* settings = priv->page->settings();
    if (!settings)
        return false;

#if ENABLE(TIZEN_CSS_FIXED_ACCELERATION)
    ewk_view_setting_css_fixed_as_absolute_set(ewkView, !enable);
    ewk_view_setting_css_fixed_fast_path_set(ewkView, !enable);
#endif

    if (enable == false) {
        settings->setAcceleratedCompositingEnabled(false);
        settings->setAcceleratedCompositingFor3DTransformsEnabled(false);
        settings->setAcceleratedCompositingForVideoEnabled(false);
        settings->setAcceleratedCompositingForPluginsEnabled(false);
        settings->setAcceleratedCompositingForCanvasEnabled(false);
        settings->setAcceleratedCompositingForAnimationEnabled(false);
#if ENABLE(TIZEN_CSS_FIXED_ACCELERATION)
        settings->setAcceleratedCompositingForFixedPositionEnabled(false);
#endif
        settings->setShowDebugBorders(false);
#if ENABLE(WEBGL)
        settings->setWebGLEnabled(false);
#endif
        return true;
    }

    settings->setAcceleratedCompositingEnabled(true);
#if ENABLE(WEBGL)
    settings->setWebGLEnabled(true);
    settings->setAcceleratedCompositingForCanvasEnabled(true);
#endif

#if ENABLE(TIZEN_CSS_FIXED_ACCELERATION)
    settings->setAcceleratedCompositingForFixedPositionEnabled(true);
#endif

#define ENV_VALUE (str.toInt()?true:false)
    String str = String(getenv("AC_3DTRANSFORMS"));
    if (str.isEmpty())
        settings->setAcceleratedCompositingFor3DTransformsEnabled(true); // default
    else
        settings->setAcceleratedCompositingFor3DTransformsEnabled(ENV_VALUE);

    str = String(getenv("AC_PLUGINS"));
    if (str.isEmpty())
        settings->setAcceleratedCompositingForPluginsEnabled(false); // default
    else
        settings->setAcceleratedCompositingForPluginsEnabled(ENV_VALUE);

    str = String(getenv("AC_ANIMATION"));
    if (str.isEmpty())
        settings->setAcceleratedCompositingForAnimationEnabled(false); // default
    else
        settings->setAcceleratedCompositingForAnimationEnabled(ENV_VALUE);
#undef ENV_VALUE

    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_accelerated_compositing_enable_get(Evas_Object* ewkView)
{
#if USE(ACCELERATED_COMPOSITING)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return (priv->pageSettings->acceleratedCompositingEnabled() ? true : false);
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_html5video_external_player_enable_set(Evas_Object* ewkView, Eina_Bool enable)
{
#if USE(ACCELERATED_COMPOSITING)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    WebCore::Settings* settings = priv->page->settings();
    if (!settings)
        return false;

    if (!settings->acceleratedCompositingEnabled())
        return false;

    settings->setAcceleratedCompositingForVideoEnabled((enable == false ? true : false));
    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_view_setting_html5video_external_player_enable_get(Evas_Object* ewkView)
{
#if USE(ACCELERATED_COMPOSITING)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    return (priv->pageSettings->acceleratedCompositingForVideoEnabled() ? false : true);
#else
    return false;
#endif
}

EAPI Eina_Bool ewk_view_setting_layer_borders_enable_set(Evas_Object* o, Eina_Bool enable)
{
#if USE(ACCELERATED_COMPOSITING)
    EWK_VIEW_SD_GET_OR_RETURN(o, smartData, EINA_FALSE);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, EINA_FALSE);

    WebCore::Settings* settings = priv->page->settings();
    if (!settings)
        return EINA_FALSE;

    if (!settings->acceleratedCompositingEnabled())
        return EINA_FALSE;

    settings->setShowDebugBorders((enable == EINA_TRUE ? true : false));
    return EINA_TRUE;
#else
    return EINA_FALSE;
#endif
}

EAPI Eina_Bool ewk_view_setting_layer_borders_enable_get(Evas_Object* o)
{
#if USE(ACCELERATED_COMPOSITING)
    EWK_VIEW_SD_GET_OR_RETURN(o, smartData, EINA_FALSE);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, EINA_FALSE);
    return (priv->pageSettings->showDebugBorders() ? EINA_TRUE : EINA_FALSE);
#else
    return EINA_FALSE;
#endif
}

/**
 * @internal
 * Asks if URI should be opened.
 *
 * @param ewkView View.
 * @param uri URI that will be opened.
 *
 * Emits signal: "should,allow,open" with Ewk_Should_Allow_Open_Uri_Return.
 */
Eina_Bool ewk_should_allow_open_uri(Evas_Object* ewkView, const char* uri)
{
#if ENABLE(TIZEN_SHOULD_ALLOW_OPEN_URL)
    Ewk_Should_Allow_Open_Uri_Return callbackData;
    callbackData.uri = uri;
    callbackData.ret = true;

    evas_object_smart_callback_call( ewkView, "should,allow,open", (void*)(&callbackData));

    if (callbackData.ret)
        return true;

    return false;
#else
    return true;
#endif
}

/**
 * Returns current Ecore IMF context
 *
 * @param [in] webview a view object
 *
 * @return Ecore_IMF_Context on success and 0 otherwise
 */
#if ENABLE(TIZEN_ISF_PORT)
Ecore_IMF_Context* ewk_view_core_imContext_get(Evas_Object* webview)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(webview, 0);
    EWK_VIEW_SD_GET_OR_RETURN(webview, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->imContext; /* 'priv' can not be 0 */
}

Ecore_IMF_Context* ewk_view_imf_context_get(Evas_Object* webview)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(webview, 0);
    EWK_VIEW_SD_GET_OR_RETURN(webview, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->imContext; /* 'priv' can not be 0 */
}
#endif

#if ENABLE(TIZEN_EFL_EXT_API)
/**
 * Gathers images from the passed frame and puts them in a list.
 *
 * @param [in] 	frame Frame to collect images from.
 * @param [in][out] data Eina_List where the image pointers will be stored.
 */ 
void _collect_images_from_frame(WebCore::Frame* frame, void* data)
{
    // getting the list containing list of images and list of urls
    Eina_List* listOfLists = (Eina_List*)data;

    // getting specific lists
    Eina_List** listOfImages = (Eina_List**)eina_list_nth(listOfLists, 0);
    Eina_List** listOfUrls = (Eina_List**)eina_list_nth(listOfLists, 1);

    // getting collection of all images in the frame
    RefPtr<WebCore::HTMLCollection> images = frame->document()->images();

    for (unsigned i = 0; i < images->length(); ++i) {
         WebCore::HTMLImageElement* imageElement = (WebCore::HTMLImageElement*) images->item(i);
         if (!imageElement)
             continue;

         WebCore::CachedImage* cachedImage = imageElement->cachedImage();
         if (!cachedImage)
             continue;

         WebCore::Image* image = cachedImage->image();
         if (!image || image->isNull())
             continue;

#if USE(CAIRO)
         // getting native (cairo) representation of the image
         cairo_surface_t* cairoImage = image->nativeImageForCurrentFrame();
         if (!cairoImage)
             continue;

         // appending image ptr & url to the lists
         *listOfImages = eina_list_append(*listOfImages, (void*)cairoImage);
         *listOfUrls = eina_list_append(*listOfUrls, (void*)strdup(WebCore::decodeURLEscapeSequences(imageElement->src().string()).utf8().data()));
#endif
    }
}
#endif

Eina_Bool ewk_view_autofill_personal_data(Evas_Object* ewkView, const char* username, const char* password)
{
#if ENABLE(TIZEN_PASSWORD_MANAGER)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView , smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(username, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(password, false);

    // Getting all forms of the page
    RefPtr<WebCore::HTMLCollection> forms = priv->main_frame->document()->forms();
    if (!forms)
        return false;

    for (unsigned i = 0; i < forms->length(); i++) {
        WebCore::HTMLFormElement* formElement = static_cast<WebCore::HTMLFormElement*>(forms->item(i));
        if (!formElement)
            continue;

        // Getting all elements of the form
        for (unsigned j = 0; j < formElement->associatedElements().size(); j++) {
             WebCore::FormAssociatedElement* associatedElement = formElement->associatedElements()[j];
             if (!associatedElement)
                 continue;

             WebCore::HTMLElement* htmlElement = toHTMLElement(associatedElement);
             if (!htmlElement || !htmlElement->hasTagName(WebCore::HTMLNames::inputTag))
                 continue;

             WebCore::HTMLInputElement* inputElement = static_cast<WebCore::HTMLInputElement*>(htmlElement);
             if (!inputElement || !inputElement->isEnabledFormControl())
                 continue;

             if (inputElement->isPasswordField()) {
                 inputElement->setValue(password);

                 // Then, search backwards for the username field
                 for (int index = j-1; index >= 0; index--) {
                     WebCore::FormAssociatedElement* associatedElement = formElement->associatedElements()[index];
                     if (!associatedElement)
                         continue;

                     WebCore::HTMLElement* htmlElement = toHTMLElement(associatedElement);
                     if (!htmlElement || !htmlElement->hasTagName(WebCore::HTMLNames::inputTag))
                         continue;

                     WebCore::HTMLInputElement* inputElement = static_cast<WebCore::HTMLInputElement*>(htmlElement);
                     if (!inputElement || !inputElement->isEnabledFormControl())
                         continue;

                     if (inputElement->isTextField()) {
                         inputElement->setValue(username);
                         return true;
                     }
                }
            } // End. if (inputElement->isPasswordField())
        } // End. for (unsigned j = 0; j < formElement->formElements.size(); j++) 
    }

    return false;
#else
    LOG_ERROR("TIZEN_PASSWORD_MANAGER is disabled. \n");
    return false;
#endif
}

Eina_Bool ewk_view_personal_data_fill(Evas_Object* ewkView, const char* username, const char* password)
{
#if ENABLE(TIZEN_PASSWORD_MANAGER)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView , smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(username, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(password, false);

    // Getting all forms of the page
    RefPtr<WebCore::HTMLCollection> forms = priv->main_frame->document()->forms();
    if (!forms)
        return false;

    for (unsigned i = 0; i < forms->length(); i++) {
        WebCore::HTMLFormElement* formElement = static_cast<WebCore::HTMLFormElement*>(forms->item(i));
        if (!formElement)
            continue;

        // Getting all elements of the form
        for (unsigned j = 0; j < formElement->associatedElements().size(); j++) {
             WebCore::FormAssociatedElement* associatedElement = formElement->associatedElements()[j];
             if (!associatedElement)
                 continue;

             WebCore::HTMLElement* htmlElement = toHTMLElement(associatedElement);
             if (!htmlElement || !htmlElement->hasTagName(WebCore::HTMLNames::inputTag))
                 continue;

             WebCore::HTMLInputElement* inputElement = static_cast<WebCore::HTMLInputElement*>(htmlElement);
             if (!inputElement || !inputElement->isEnabledFormControl())
                 continue;

             if (inputElement->isPasswordField()) {
                 inputElement->setValue(password);

                 // Then, search backwards for the username field
                 for (int index = j-1; index >= 0; index--) {
                     WebCore::FormAssociatedElement* associatedElement = formElement->associatedElements()[index];
                     if (!associatedElement)
                         continue;

                     WebCore::HTMLElement* htmlElement = toHTMLElement(associatedElement);
                     if (!htmlElement || !htmlElement->hasTagName(WebCore::HTMLNames::inputTag))
                         continue;

                     WebCore::HTMLInputElement* inputElement = static_cast<WebCore::HTMLInputElement*>(htmlElement);
                     if (!inputElement || !inputElement->isEnabledFormControl())
                         continue;

                     if (inputElement->isTextField()) {
                         inputElement->setValue(username);
                         return true;
                     }
                }
            } // End. if (inputElement->isPasswordField())
        } // End. for (unsigned j = 0; j < formElement->formElements.size(); j++)
    }

    return false;
#else
    LOG_ERROR("TIZEN_PASSWORD_MANAGER is disabled. \n");
    return false;
#endif
}

EAPI void ewk_view_get_images_list(Evas_Object* view, Eina_List** listOfImages, Eina_List** listOfImageUrls)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EINA_SAFETY_ON_NULL_RETURN(view);
    EWK_VIEW_SD_GET_OR_RETURN(view, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    // creating a list containing both listOfImages and listOfImageUrls
    Eina_List* lisfOfLists = 0;
    lisfOfLists = eina_list_append(lisfOfLists, listOfImages);
    lisfOfLists = eina_list_append(lisfOfLists, listOfImageUrls);

    // iterating all frames on the page and getting images inside 
    _iterate_frames(priv->main_frame, _collect_images_from_frame, (void*)(lisfOfLists));

    // freeing the list of lists, not needed anymore
    eina_list_free(lisfOfLists);
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
#endif
}

EAPI void ewk_view_image_list_get(Evas_Object* view, Eina_List** listOfImages, Eina_List** listOfImageUrls)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EINA_SAFETY_ON_NULL_RETURN(view);
    EWK_VIEW_SD_GET_OR_RETURN(view, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    // creating a list containing both listOfImages and listOfImageUrls
    Eina_List* lisfOfLists = 0;
    lisfOfLists = eina_list_append(lisfOfLists, listOfImages);
    lisfOfLists = eina_list_append(lisfOfLists, listOfImageUrls);

    // iterating all frames on the page and getting images inside
    _iterate_frames(priv->main_frame, _collect_images_from_frame, static_cast<void*>(lisfOfLists));

    // freeing the list of lists, not needed anymore
    eina_list_free(lisfOfLists);
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
#endif
}

/* 
 * Samsung Modification from here 
 */

JSGlobalContextRef ewk_view_get_global_context(Evas_Object* obj)
{
#if ENABLE(TIZEN_JS_EXT_API)
    if (obj == 0)
        return 0;

    Evas_Object* main_frame = ewk_view_frame_main_get(obj);
    WebCore::Frame* frame = ewk_frame_core_get(main_frame);

    return reinterpret_cast<JSGlobalContextRef>(frame->script()->globalObject(WebCore::mainThreadNormalWorld())->globalExec());
#else
    LOG_ERROR("TIZEN_JS_EXT_API is disabled. \n");
    return 0;
#endif
}

JSGlobalContextRef ewk_view_global_context_get(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_JS_EXT_API)
    if (ewkView == 0)
        return 0;

    Evas_Object* mainFrame = ewk_view_frame_main_get(ewkView);
    WebCore::Frame* frame = ewk_frame_core_get(mainFrame);

    return reinterpret_cast<JSGlobalContextRef>(frame->script()->globalObject(WebCore::mainThreadNormalWorld())->globalExec());
#else
    LOG_ERROR("TIZEN_JS_EXT_API is disabled. \n");
    return 0;
#endif
}

JSGlobalContextRef ewk_view_js_global_context_get(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_JS_EXT_API)
    if (ewkView == 0)
        return 0;

    Evas_Object* mainFrame = ewk_view_frame_main_get(ewkView);
    WebCore::Frame* frame = ewk_frame_core_get(mainFrame);

    return reinterpret_cast<JSGlobalContextRef>(frame->script()->globalObject(WebCore::mainThreadNormalWorld())->globalExec());
#else
    LOG_ERROR("TIZEN_JS_EXT_API is disabled. \n");
    return 0;
#endif
}

Eina_Bool ewk_view_is_jscript_running(Evas_Object* ewkView)
{
    LOG_ERROR("This function is deprecated. So, this is will be removed soon.\n");
    return false;
}

void ewk_view_javascript_suspend(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_JS_PERMISSION_CHECKER)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    WebCore::Frame* main_frame = priv->main_frame;
    main_frame->page()->suspendJavaScript();
#endif
}

void ewk_view_javascript_resume(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_JS_PERMISSION_CHECKER)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    WebCore::Frame* main_frame = priv->main_frame;
    main_frame->page()->resumeJavaScript();
#endif
}

Eina_Bool
ewk_view_smart_selection_rect_get(Evas_Object* ewkView, int x, int y, Eina_Rectangle* rect)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(rect, false);

#if ENABLE(TIZEN_SMART_ZOOM)
    if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame)) {
        float zoom = ewk_view_zoom_get(ewkView);
        x = float(x) / zoom;
        y = float(y) / zoom;
    }

    WebCore::SmartSelection* smartSelection = WebCore::SmartSelection::getInstance();
    WebCore::IntRect boundingBox = smartSelection->getSmartSelectionRect(ewkView,
                                                                         priv->main_frame,
                                                                         WebCore::IntPoint(x, y),
                                                                         smartData->view.w,
                                                                         ewk_view_zoom_range_min_get(ewkView),
                                                                         ewk_view_zoom_range_max_get(ewkView),
                                                                         ewk_view_zoom_get(ewkView));
    if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame))
        boundingBox.scale(ewk_view_zoom_get(ewkView));

    rect->x = boundingBox.x();
    rect->y = boundingBox.y();
    rect->w = boundingBox.width();
    rect->h = boundingBox.height();
    return true;
#else
    LOG_ERROR("TIZEN_SMART_ZOOM is disabled. \n");
    return false;
#endif
}

Eina_Bool
ewk_view_reader_article_get(Evas_Object* ewkView, char** url, char** html)
{
#if ENABLE(TIZEN_READER)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (priv->settings.enableReader) {
        WebCore::Reader *reader = WebCore::Reader::getInstance();
        WebCore::ReaderArticleResult result;
        if (!reader->extractArticle(priv->main_frame, result))
            return false;

        unsigned int htmlSize = (result.html().length() + 1) * sizeof(char);
        unsigned int urlSize = (result.url().length() + 1) * sizeof(char);

        *html = (char*)malloc(htmlSize);
        if (!(*html))
            return false;

        *url = (char*)malloc(urlSize);
        if (!(*url)) {
            free(*html);
            return false;
        }

        memcpy(*html, result.html().utf8().data(), htmlSize);
        memcpy(*url, result.url().utf8().data(), urlSize);
        return true;
    }
    return false;
#else
    LOG_ERROR("TIZEN_READER is disabled. \n");
    return false;
#endif
}

void ewk_view_screenshot_contents(const Evas_Object* ewkView, cairo_t* cr, const Eina_Rectangle* area)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    WebCore::FrameView* view = priv->main_frame->view();
    EINA_SAFETY_ON_NULL_RETURN(view);

    // Sometimes, mostly when the loading is stopped by user, the view needs to be relayouted.
    // Without this, the resulting screenshot would be black.
    // See check for needsLayout() in FrameView::paintContents()
    if (view->needsLayout())
        view->forceLayout();

    ewk_view_paint_contents(priv, cr, area);

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    if (priv->compositingActive) {
        int width = 0, height= 0;
        evas_object_image_size_get(priv->compositingSurface, &width, &height);
        if (!width || !height)
            return;

        float zoomLevel = ewk_view_zoom_get(ewkView);

        cairo_matrix_t mat;
        cairo_get_matrix(cr, &mat);

        if (zoomLevel == (float)mat.xx || zoomLevel == (float)mat.yy)
            return;

        Eina_Rectangle imageArea;

        imageArea.x = 0;
        imageArea.y = 0;
        imageArea.w = width;
        imageArea.h = height;

        float zoomFactorX = mat.xx / zoomLevel;
        float zoomFactorY = mat.yy / zoomLevel;

        unsigned int rowBytes = cairo_format_stride_for_width(CAIRO_FORMAT_ARGB32, imageArea.w);
        unsigned int totalBytes = rowBytes * imageArea.h;
        unsigned char* pixels = new unsigned char[totalBytes];
        if (!pixels)
            return;

        priv->compositor->readPixelData(imageArea.x, imageArea.y, imageArea.w, imageArea.h, pixels);

        // Convert to BGRA
        for (int i = 0; i < totalBytes; i += 4)
            std::swap(pixels[i], pixels[i + 2]);

        cairo_surface_t* fbCairoSurface = cairo_image_surface_create_for_data(pixels,
                                                                              CAIRO_FORMAT_ARGB32,
                                                                              imageArea.w,
                                                                              imageArea.h,
                                                                              rowBytes);

        cairo_matrix_t resultMat;
        cairo_matrix_t t1Mat, t2Mat;
        cairo_matrix_t flipMat;

        float offsetRateY = 2.0 / 3.0;

        cairo_matrix_init_identity(&resultMat);
        cairo_matrix_init_translate(&t1Mat, imageArea.w * 0.5 , imageArea.h * 0.5);
        cairo_matrix_init(&flipMat, 1.0, 0.0, 0.0, -1.0, 0.0, 0.0);
        cairo_matrix_init_translate(&t2Mat, -imageArea.w * 0.5, -imageArea.h * 0.5);

        cairo_matrix_multiply(&resultMat, &resultMat, &t2Mat);
        cairo_matrix_multiply(&resultMat, &resultMat, &flipMat);
        cairo_matrix_multiply(&resultMat, &resultMat, &t1Mat);

        cairo_matrix_scale(&resultMat, zoomFactorX, zoomFactorY);

        cairo_save(cr);
        cairo_set_matrix(cr, &resultMat);

        cairo_translate(cr, 0, (float)imageArea.h * offsetRateY);

        cairo_set_source_surface(cr, fbCairoSurface, 0, 0);
        cairo_paint(cr);
        cairo_restore(cr);

        delete pixels;
    }
#endif
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
#endif
}

void ewk_view_force_layout(const Evas_Object* ewkView)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    WebCore::FrameView* view = priv->main_frame->view();
    EINA_SAFETY_ON_NULL_RETURN(view);

    view->forceLayout();
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
#endif
}

Eina_Bool ewk_view_image_get(const Evas_Object* ewkView, Evas_Object* evasImage, int x, int y)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    WebCore::Frame* frame = priv->main_frame;
    EINA_SAFETY_ON_NULL_RETURN_VAL(frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(evasImage, false);

    WebCore::DragImageRef dragImageRef = (WebCore::DragImageRef) evasImage;
    WebCore::IntPoint dragImageOrigin(0, 0); // not used currently
    WebCore::IntPoint eventPos(x, y);

    WebCore::DragClientEfl dragClient; // in the future this should be static field or something
    dragClient.startDrag(dragImageRef, dragImageOrigin, eventPos, 0, frame);

    return true;
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
    return false;
#endif
}

Eina_Bool ewk_page_dropdown_set_current_index(Evas_Object* ewkView, int newOptionIndex)
{
#if ENABLE(TIZEN_DROPDOWN_SUPPORT)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (!priv->main_frame->view())
        return false;

    WebCore::Node* node = priv->currentSelectedNode;
    if (!node || node->nodeType() != WebCore::Node::ELEMENT_NODE
        || !equalIgnoringCase(node->nodeName(), "SELECT"))
        return false;

    WebCore::HTMLSelectElement* selectElement = static_cast<WebCore::HTMLSelectElement*>(node);
    if (!selectElement)
        return false;

    if (newOptionIndex < 0 || newOptionIndex >= selectElement->length())
        return false;

    selectElement->optionSelectedByUser(newOptionIndex, true, true);

// Pure WebKit EFL supports tp show popup. However, TIZEN_ browser doesn't
// use the popup APIs. The popup instance created by WebCore need to be
// destroyed.
#if ENABLE(TIZEN_POPUP_FIX)
    ewk_view_popup_destroy(ewkView);
#endif

    return true;
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
    return false;
#endif
}

#if ENABLE(TIZEN_DROPDOWN_SUPPORT)
bool _ewk_view_get_select_rect(Evas_Object* ewkView, Eina_Rectangle* rect)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    WebCore::Node* node = priv->currentSelectedNode;

    if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame)) {
        float curr = ewk_frame_page_zoom_get(smartData->main_frame);
        rect->x = (int)(curr * node->getRect().x());
        rect->y = (int)(curr * node->getRect().y());
        rect->w = (int)(curr * node->getRect().width());
        rect->h = (int)(curr * node->getRect().height());
    } else {
        rect->x = node->getRect().x();
        rect->y = node->getRect().y();
        rect->w = node->getRect().width();
        rect->h = node->getRect().height();
    }
    return TRUE;
}

bool _ewk_view_dropdown_check_node_exist(Evas_Object* ewkView, bool* is_prev, bool* is_next)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    RefPtr<WebCore::KeyboardEvent> event = WebCore::KeyboardEvent::create();
    WebCore::KeyboardEvent* keyEvent = static_cast<WebCore::KeyboardEvent*>(event.get());

    WebCore::Node* prevNode = priv->currentSelectedNode;
    WebCore::Node* nextNode = priv->currentSelectedNode;
    *is_prev = FALSE;
    *is_next = FALSE;

    while (prevNode) {
        prevNode = priv->page->focusController()->previousFocusableNode(prevNode->treeScope(), prevNode, keyEvent);

        if ((prevNode) && (equalIgnoringCase(prevNode->nodeName(), "SELECT"))) {
            *is_prev = TRUE;
            break;
        }
    }
    while (nextNode) {
        nextNode = priv->page->focusController()->nextFocusableNode(nextNode->treeScope(), nextNode, keyEvent);

        if ((nextNode) && (equalIgnoringCase(nextNode->nodeName(), "SELECT"))) {
            *is_next = TRUE;
            break;
        }
    }
    return TRUE;
}
#endif

char** ewk_page_dropdown_get_options(Evas_Object* ewkView,  int x, int y, int* numberOfOptionsReturned, int* curentOptionIndex, Eina_Rectangle* rect, bool* is_prev, bool* is_next)
{
#if ENABLE(TIZEN_DROPDOWN_SUPPORT)
    EINA_SAFETY_ON_NULL_RETURN_VAL(numberOfOptionsReturned, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(curentOptionIndex, 0);

    *numberOfOptionsReturned = 0;
    *curentOptionIndex = -1;
    char** result;

    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    if (!priv->main_frame->view())
        return 0;

    WebCore::IntPoint pt = priv->main_frame->view()->windowToContents(WebCore::IntPoint(x, y));
    WebCore::HitTestResult hitResult = priv->main_frame->eventHandler()->hitTestResultAtPoint(pt, false);
    WebCore::Node* node = hitResult.innerNode()? hitResult.innerNode(): 0;
    if (!node || node->nodeType() != WebCore::Node::ELEMENT_NODE)
        return 0;

    priv->currentSelectedNode = node;

    WTF::AtomicString nodeName = node->nodeName();
    if (equalIgnoringCase(nodeName, "SELECT")) {
        WebCore::HTMLSelectElement* selectElem = (WebCore::HTMLSelectElement*)node;
        RefPtr<WebCore::HTMLOptionsCollection> availableOptions  = selectElem->options();

        // no options, exit
        if (!availableOptions->length())
            return 0;

        *numberOfOptionsReturned = availableOptions->length();

        *curentOptionIndex = availableOptions->selectedIndex();
        // malloc'ing the table
        result = (char**)malloc((*numberOfOptionsReturned) * sizeof(char*));
        if (!result)
            return 0;

        // iterating options
        for (int i = 0; i < *numberOfOptionsReturned; ++i) {
             WebCore::Node* node = availableOptions->item(i);
             WebCore::HTMLOptionElement* optionElement = (WebCore::HTMLOptionElement*)node;

             WTF::String optionText = optionElement->text();
             result[i] = strdup(optionText.utf8().data());
        }
        _ewk_view_get_select_rect(ewkView, rect);
        _ewk_view_dropdown_check_node_exist(ewkView, is_prev, is_next);

        return result;
    }

    return 0;
#else
    LOG_ERROR("TIZEN_DROPDOWN_SUPPORT is disabled. \n");
    return 0;
#endif
}

char** ewk_view_dropdown_get_next_options(Evas_Object* ewkView, int* numberOfOptionsReturned, int* curentOptionIndex, Eina_Rectangle* rect, bool* is_prev, bool* is_next)
{
#if ENABLE(TIZEN_DROPDOWN_SUPPORT)
    EINA_SAFETY_ON_NULL_RETURN_VAL(numberOfOptionsReturned, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(curentOptionIndex, 0);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    
    char** result;

    WebCore::Node* node = priv->currentSelectedNode;

    RefPtr<WebCore::KeyboardEvent> event = WebCore::KeyboardEvent::create();
    WebCore::KeyboardEvent* keyEvent = static_cast<WebCore::KeyboardEvent*>(event.get());

    while (node) {
        node = priv->page->focusController()->nextFocusableNode(node->treeScope(), node, keyEvent);

        if (!node)
            continue;

        WTF::AtomicString nodeName = node->nodeName();

        if (equalIgnoringCase(nodeName, "SELECT")) {
            WebCore::HTMLSelectElement* selectElem = (WebCore::HTMLSelectElement*)node;
            RefPtr<WebCore::HTMLOptionsCollection> availableOptions = selectElem->options();

            // no options, exit
            if (!availableOptions->length())
                return 0;

            *numberOfOptionsReturned = availableOptions->length();

            *curentOptionIndex = availableOptions->selectedIndex();
            // malloc'ing the table
            result = (char**)malloc((*numberOfOptionsReturned) * sizeof(char*));
            if (!result)
                return 0;

            // iterating options
            for (int i = 0; i < *numberOfOptionsReturned; ++i) {
                 WebCore::Node* node = availableOptions->item(i);
                 WebCore::HTMLOptionElement* optionElement = (WebCore::HTMLOptionElement*)node;

                 WTF::String optionText = optionElement->text();
                 result[i] = strdup(optionText.utf8().data());
                 printf("<< next name = %s \n", result[i]);
            }
            priv->currentSelectedNode = node;

            _ewk_view_get_select_rect(ewkView, rect);
            _ewk_view_dropdown_check_node_exist(ewkView, is_prev, is_next);

#if 0 // Implementing to move focus by gyuyoung 
            RefPtr<WebCore::KeyboardEvent> event = WebCore::KeyboardEvent::create();
            WebCore::KeyboardEvent* keyEvent = static_cast<WebCore::KeyboardEvent*>(event.get());

            WebCore::FocusController* c = priv->main_frame->page()->focusController();
            WebCore::FocusDirection focusDirection = WebCore::FocusDirectionForward;

            c->advanceFocus(focusDirection, keyEvent);
            keyEvent->setDefaultHandled();
#endif 
            return result;
        }
    }

    return 0;
#else
    LOG_ERROR("TIZEN_DROPDOWN_SUPPORT is disabled. \n");
    return 0;
#endif
}

char** ewk_view_dropdown_get_prev_options(Evas_Object* ewkView, int* numberOfOptionsReturned, int* curentOptionIndex, Eina_Rectangle* rect, bool* is_prev, bool* is_next)
{
#if ENABLE(TIZEN_DROPDOWN_SUPPORT)
    EINA_SAFETY_ON_NULL_RETURN_VAL(numberOfOptionsReturned, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(curentOptionIndex, 0);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    char** result;

    WebCore::Node* node = priv->currentSelectedNode;

    RefPtr<WebCore::KeyboardEvent> event = WebCore::KeyboardEvent::create();
    WebCore::KeyboardEvent* keyEvent = static_cast<WebCore::KeyboardEvent*>(event.get());
    
    while (node) {
        node = priv->page->focusController()->previousFocusableNode(node->treeScope(), node, keyEvent);

        if (!node)
            continue;

        WTF::AtomicString nodeName = node->nodeName();

        if (equalIgnoringCase(nodeName, "SELECT")) {
            WebCore::HTMLSelectElement* selectElem = (WebCore::HTMLSelectElement*)node;
            RefPtr<WebCore::HTMLOptionsCollection> availableOptions  = selectElem->options();

            // no options, exit
            if (!availableOptions->length())
                return 0;

            *numberOfOptionsReturned = availableOptions->length();

            *curentOptionIndex = availableOptions->selectedIndex();
            // malloc'ing the table
            result = (char**)malloc((*numberOfOptionsReturned) * sizeof(char*));
            if (!result)
                return 0;

            // iterating options
            for (int i = 0; i < *numberOfOptionsReturned; ++i) {
                 WebCore::Node* node = availableOptions->item(i);
                 WebCore::HTMLOptionElement* optionElement = (WebCore::HTMLOptionElement*)node;

                 WTF::String optionText = optionElement->text();
                 result[i] = strdup(optionText.utf8().data());
                 printf("<< prev name = %s \n", result[i]);
            }
#if 0 // Implementing to move focus by gyuyoung 
            RefPtr<WebCore::KeyboardEvent> event = WebCore::KeyboardEvent::create();
            WebCore::KeyboardEvent* keyEvent = static_cast<WebCore::KeyboardEvent*>(event.get());

            WebCore::FocusController* c = priv->main_frame->page()->focusController();
            WebCore::FocusDirection focusDirection = WebCore::FocusDirectionBackward;

            c->advanceFocus(focusDirection, keyEvent);
            keyEvent->setDefaultHandled();
#endif 
            priv->currentSelectedNode = node;

            _ewk_view_get_select_rect(ewkView, rect);
            _ewk_view_dropdown_check_node_exist(ewkView, is_prev, is_next);

            return result;
        }
    }

    return 0;
#else
    LOG_ERROR("TIZEN_DROPDOWN_SUPPORT is disabled. \n");
    return 0;
#endif
}

/**
 * Checking point for virtual keyboard enabling
 * Virtual keyboard is enabled for following html tags
 * input which type is not equal checkbox|radio|submit|reset|file|hidden|image|button,
 * because default and wrong types are text textarea
 *
 * @param[in]	obj		a Evas_Object webview
 * @param[in]	x		x coordinate of checking point
 * @param[in]	y		y coordinate of checking point
 * @return TRUE if element needs virtual keyboard or FALSE in other case
 *
 * Looks for a specified string inside #web_view.
 */
char* ewk_page_check_point_for_keyboard(Evas_Object* ewkView, int x, int y, Eina_Bool* ret)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EINA_SAFETY_ON_NULL_RETURN_VAL(ret, 0);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    WebCore::Document* doc = priv->main_frame->documentAtPoint(WebCore::IntPoint(x, y));
    WebCore::Element* elem = doc->elementFromPoint(x, y);

    WebCore::Frame* frame = ewk_view_core_page_get(ewkView)->focusController()->focusedOrMainFrame();
    *ret = frame->editor()->canEdit();
    if (*ret && elem) {
        WTF::String val = elem->getAttribute("value");
        if (val.isNull())
            return 0;
        return strdup(val.utf8().data());
    }

    return 0;
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
    return 0;
#endif
}

Eina_Bool ewk_page_check_point(Evas_Object* ewkView, int x, int y, Evas_Event_Mouse_Down* event , Eina_Bool* haveLink, Eina_Bool* haveImg, Eina_Bool* haveFlash, char** linkURL, char** linkText, char** imgURL)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame)) {
        float zoom = ewk_view_zoom_get(ewkView);
        x = float(x) / zoom;
        y = float(y) / zoom;
    }

    WebCore::Document* doc = priv->main_frame->documentAtPoint(WebCore::IntPoint(x, y));
    if (!doc)
        return false;

    WebCore::HitTestRequest hitRequest(WebCore::HitTestRequest::ReadOnly);
    WebCore::IntPoint point(x, y);
    WebCore::PlatformMouseEvent platformEvent(event, point);

    WebCore::MouseEventWithHitTestResults mouseWithHitResult = doc->prepareMouseEvent(hitRequest, point, platformEvent);

    const WebCore::HitTestResult &hitResult = mouseWithHitResult.hitTestResult();

    if (hitResult.absoluteLinkURL().isNull()) {
        *haveLink = false;
        linkURL = 0;
    } else {
        *haveLink = true;
        *linkURL = strdup(hitResult.absoluteLinkURL().string().utf8().data());
        *linkText = strdup(hitResult.textContent().utf8().data());
    }

    if (hitResult.absoluteImageURL().isNull()) {
        *haveImg = false;
        imgURL = 0;
    } else {
        *haveImg = true;
        *imgURL = strdup(hitResult.absoluteImageURL().string().utf8().data());
        imgURL = linkURL;
    }

    *haveFlash = false;
    // detect flash content
    WebCore::Node* node = hitResult.innerNonSharedNode();
    WebCore::Element* element = 0;
    if (node && node->isElementNode())
        element = static_cast<WebCore::Element*>(hitResult.innerNonSharedNode());

    if (element && (element->hasTagName(WebCore::HTMLNames::objectTag) || element->hasTagName(WebCore::HTMLNames::embedTag))) {
        WebCore::HTMLPlugInElement* pluginElement = static_cast<WebCore::HTMLPlugInElement*>(element);
        if (_check_for_running_plugin(pluginElement))
            *haveFlash = true;
        else
            *haveFlash = false;
    }

    return true; // fix prevent defect
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
    return false;
#endif
}

EAPI Eina_Bool ewk_view_reduce_plugins_frame_rate(Evas_Object* view, Eina_Bool reduceFPS)
{
#if ENABLE(TIZEN_PLUGIN_EXT) && ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_NPAPI)
    EWK_VIEW_SD_GET_OR_RETURN(view, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    TNPEvent tnpevent;
    if (reduceFPS)
        tnpevent.type = TNPReduceFPS;
    else
        tnpevent.type = TNPRevertFPS;

    _iterate_frames(priv->main_frame, _send_event_to_all_plugins, &tnpevent);
    return true;
#else
    LOG_ERROR("Tizen plugin extension, netscape api or tizen npapi are disabled.\n");
    return false;
#endif
}

Eina_Bool ewk_view_pause_or_resume_plugins(Evas_Object* view, Eina_Bool pausePlugin)
{
#if ENABLE(TIZEN_PLUGIN_EXT) && ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_NPAPI)
    EWK_VIEW_SD_GET_OR_RETURN(view, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    TNPEvent tnpevent;
    if (pausePlugin)
        tnpevent.type = TNPPausePlugin;
    else
        tnpevent.type = TNPResumePlugin;

    _iterate_frames(priv->main_frame, _send_event_to_all_plugins, &tnpevent);
    return true;
#else
    LOG_ERROR("Pause/resume plugins, netscape api or tizen npapi are disabled.\n");
    return false;
#endif
}

/**
 * Pausing/resuming html5 video and audio
 *
 * @param [in] view object
 * @param [in] true if pause media, false to resume
 */
void ewk_view_pause_or_resume_video_audio(Evas_Object* view, Eina_Bool pauseMedia)
{
#if ENABLE(TIZEN_MM_PLAYER)
    bool pause = pauseMedia;
    evas_object_smart_callback_call(view, "html5video,pauseresume", &pause);
#else
    LOG_ERROR("tizen mm-player is disabled. \n");
#endif
}

Eina_Bool ewk_view_suspend_request(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_PAUSE_NETWORK)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    WebCore::Frame* main_frame = priv->main_frame;

#if !ENABLE(TIZEN_MM_PLAYER)
#if ENABLE(VIDEO)
    WebCore::Document* doc = main_frame->document();
    RefPtr<WebCore::NodeList> list = doc->getElementsByTagName("video");

    unsigned len = list->length();
    for (unsigned i = 0; i < len; i++) {
       if (list->item(i)->hasTagName(WebCore::HTMLNames::videoTag)) {
           WebCore::HTMLMediaElement* media = static_cast<WebCore::HTMLMediaElement*>(list->item(i));
           if (media->player()->hasVideo())
               media->player()->pause();
        }
    }
#endif // ENABLE(VIDEO)
#endif // !ENABLE(TIZEN_MM_PLAYER)
    main_frame->loader()->suspendAllLoaders();
    return true;
#else
    LOG_ERROR("TIZEN_PAUSE_NETWORK is disabled. \n");
    return false;
#endif
}

Eina_Bool ewk_view_resume_request(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_PAUSE_NETWORK)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    WebCore::Frame* main_frame = priv->main_frame;

#if !ENABLE(TIZEN_MM_PLAYER)
#if ENABLE(VIDEO)
    // for playing video again
    WebCore::Document* doc = main_frame->document();
    RefPtr<WebCore::NodeList> list = doc->getElementsByTagName("video");

    unsigned len = list->length();
    for (unsigned i = 0; i < len; i++) {
        if (list->item(i)->hasTagName(WebCore::HTMLNames::videoTag)) {
            WebCore::HTMLMediaElement* media = static_cast<WebCore::HTMLMediaElement*>(list->item(i));
            if (media->player()->hasVideo())
                media->player()->play();
        }
    }
#endif // ENABLE(VIDEO)
#endif // !ENABLE(TIZEN_MM_PLAYER)
   
    main_frame->loader()->resumeAllLoaders();
    return true;
#else
    LOG_ERROR("TIZEN_PAUSE_NETWORK is disabled. \n");
    return false;
#endif
}

Eina_Bool ewk_view_text_size_adjust(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_TEXT_SIZE_ADJUST)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    WebCore::Document* document = priv->main_frame->document();
    if (!document)
        return false;

    WebCore::Element* element = document->documentElement();
    if (!element)
        return false;

    WebCore::RenderStyle* rootStyle = element->renderStyle();
    if (rootStyle)
        return rootStyle->textSizeAdjust();

    return false;
#else
    LOG_ERROR("TIZEN_TEXT_SIZE_ADJUST is disabled. \n");
    return false;
#endif
}

void ewk_view_set_text_size_adjust(Evas_Object* ewkView, Eina_Bool set)
{
#if ENABLE(TIZEN_TEXT_SIZE_ADJUST)
    if (ewk_view_text_size_adjust(ewkView) != set) {
        EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
        EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

        WebCore::Document* document = priv->main_frame->document();
        if (!document)
            return;

        WebCore::Element* element = document->documentElement();
        if (!element)
            return;

        WebCore::RenderStyle* rootStyle = element->renderStyle();

        if (rootStyle)
            rootStyle->setTextSizeAdjust(set);
    }
#else
    LOG_ERROR("TIZEN_TEXT_SIZE_ADJUST is disabled. \n");
#endif
}

void ewk_webcore_cache_clean()
{
#if ENABLE(TIZEN_EFL_EXT_API)
    (WebCore::memoryCache())->setDisabled(true);
    (WebCore::memoryCache())->setDisabled(false);
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
#endif
}

#if ENABLE(TIZEN_EFL_EXT_API)
void _rescale_images_from_frame(WebCore::Frame* frame, void* data)
{
    int width;
    if (data)
        width = *static_cast<int*>(data);
    else
        return;

    RefPtr<WebCore::HTMLCollection> images = frame->document()->images();

    for (unsigned i = 0 ; i < images->length() ; ++i) {
        WebCore::HTMLImageElement* htmlImageElement = static_cast<WebCore::HTMLImageElement*>(images->item(i));
        if (!htmlImageElement)
            continue;

        int imageW = htmlImageElement->width();
        int imageH = htmlImageElement->height();

        if (imageW > 0 && imageH > 0 && width > 0 && imageW > width) { // image extends webview and need to be rescaled
            int newImageW, newImageH;
            newImageW = width;
            newImageH = (newImageW * imageH) / imageW;

            htmlImageElement->setWidth(newImageW);
            htmlImageElement->setHeight(newImageH);
        }
    }
}
#endif

void ewk_view_rescale_images_to_width(Evas_Object* ewkView, int w)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (priv->main_frame) {
        WebCore::Document* document = priv->main_frame->document();
        if (document) {
            int width = w;
            _iterate_frames(priv->main_frame, _rescale_images_from_frame, (void*)&width);
        }
    }
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
    return;
#endif
}

#if ENABLE(TIZEN_EFL_EXT_API)
// FIXME: NEED TO REMOVE
static Eina_Bool (*g_navigation_policy_decision)(Ewk_View_Smart_Data* smartData, Ewk_Frame_Resource_Request* request);

// FIXME: NEED TO REMOVE
EAPI void ewk_view_navigation_policy_decision_set(Eina_Bool (*navigation_policy_decision)(Ewk_View_Smart_Data*, Ewk_Frame_Resource_Request*))
{
    g_navigation_policy_decision = navigation_policy_decision;
}
#endif

/**
 * This method returns allocated list containing rss links in the document which view object load.
 *
 * @param ewkView view object.
 *
 * @return eina_list containing Ewk_RSS_Items or 0. It should be freed via ewk_view_rss_items_free().
 *
 * @see ewk_view_rss_items_free()
 */
EAPI Eina_List* ewk_view_rss_items_get(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    WebCore::Document* document = priv->main_frame->document();
    RefPtr<WebCore::HTMLAllCollection>collection = document->all();
       
    WTF::String Rss("application/rss+xml");
    WTF::String Atom("application/atom+xml");
    WTF::String Alternate("alternate");

    Eina_List* ret = 0;
    for (WebCore::Node* node = collection->firstItem(); node; node = collection->nextItem()) {
         WebCore::HTMLLinkElement* linkElement = static_cast<WebCore::HTMLLinkElement*>(node);
         if (linkElement->rel() == Alternate) {
             Ewk_Link_Type type;
             if (linkElement->type() == Rss)
                 type = EWK_LINK_TYPE_RSS;
             else if (linkElement->type() == Atom)
                 type = EWK_LINK_TYPE_ATOM;
             else
                 continue;

             Ewk_RSS_Item* linkItem = static_cast<Ewk_RSS_Item*>(malloc(sizeof(Ewk_RSS_Item)));
             if (!linkItem)
                 return 0;

             linkItem->type = type;

             WTF::String href = linkElement->href();
             if (!href.isEmpty())
                 linkItem->href = strdup(href.utf8().data());
             else
                 linkItem->href = 0;

             if (!linkElement->title().isEmpty())
                 linkItem->title = strdup(linkElement->title().utf8().data());
             else
                 linkItem->title = 0;
  
             ret = eina_list_append(ret, linkItem);
        }
    }

    return ret;
#else
    return 0;
#endif  
}

/**
 * This method clear list assigned by ewk_view_rss_items_get().
 * list can be 0.
 *
 * @param list list which assigned by ewk_view_rss_items_get().
 *
 * @see ewk_view_rss_items_get()
 */
EAPI void ewk_view_rss_items_free(Eina_List* list)
{
#if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)
    if (!list)
        return;
    void* p;
    EINA_LIST_FREE(list, p) {
        Ewk_RSS_Item* item = static_cast<Ewk_RSS_Item*>(p);
        if (item->href)
            free(const_cast<char*>(item->href));
        if (item->title)
            free(const_cast<char*>(item->title));
        free(item);
    }
#endif
}

EAPI void ewk_view_get_rss_links(Evas_Object* ewkView, Ewk_RSS_Link** pRssLink, int* rssCount)
{
#if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)
    // This method is deprecated.
    *rssCount = 0;
#endif
}

#if USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)
static void on_pixels_for_accelerated_compositing(void* data, Evas_Object* obj)
{
    Evas_Object* ewkView = static_cast<Evas_Object*>(data);

    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (priv->compositingActive) {
        int w = 0, h = 0;
        evas_object_image_size_get(priv->compositingSurface, &w, &h);

        priv->main_frame->view()->updateLayoutAndStyleIfNeededRecursive();
        priv->compositor->update(w, h);
#if USE(TIZEN_TEXTURE_MAPPER)
        priv->main_frame->view()->syncCompositingStateIncludingSubframes();
#endif
        priv->compositor->render();
    }
}

void ewk_view_compositor_create(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);

    if (priv->compositor)
        return;
    priv->compositor = WebCore::AcceleratedCompositor::create(priv->page->chrome());
}

Evas_Object* ewk_view_evas_gl_object_create(Evas_Object* ewkView, Evas_Native_Surface* nativeSurface, int x, int y, int w, int h)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    if (!priv->compositingSurface) {
        Evas_Object* evas_gl_object = evas_object_image_add(smartData->base.evas);

        evas_object_pass_events_set(evas_gl_object, true); // ignore events
        evas_object_image_alpha_set(evas_gl_object, true);
        evas_object_image_content_hint_set(evas_gl_object, EVAS_IMAGE_CONTENT_HINT_DYNAMIC);

        evas_object_smart_member_add(evas_gl_object, ewkView);

        priv->compositingSurface = evas_gl_object;
    }

    evas_object_image_size_set(priv->compositingSurface, w, h);
    evas_object_image_fill_set(priv->compositingSurface, 0, 0, w, h);

    evas_object_image_native_surface_set(priv->compositingSurface, nativeSurface);

    evas_object_image_pixels_get_callback_set(priv->compositingSurface, on_pixels_for_accelerated_compositing, ewkView);

    evas_object_move(priv->compositingSurface, x, y);
    evas_object_resize(priv->compositingSurface, w, h);

    return priv->compositingSurface;
}

void ewk_view_root_graphics_layer_set(Evas_Object* ewkView, WebCore::GraphicsLayer* rootLayer)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    bool active = rootLayer ? true : false;

    if (priv->compositingActive == active)
        return;

    priv->compositingActive = active;

    if (priv->compositingActive) {
        ewk_view_compositor_create(ewkView);

        if (priv->compositingSurface && priv->compositor) {
            evas_object_show(priv->compositingSurface);

            priv->compositor->setRootLayer(rootLayer);

            float zoom = ewk_view_zoom_get(ewkView);
            priv->compositor->setZoom(zoom);
        } else
            priv->compositingActive = false;
    }

    if (!priv->compositingActive && priv->compositingSurface)
        evas_object_hide(priv->compositingSurface);
}

void ewk_view_mark_for_sync(Evas_Object* ewkView, bool b)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);

    evas_object_image_pixels_dirty_set(priv->compositingSurface, true);
}

WebCore::GraphicsContext3D* ewk_view_accelerated_compositing_context_get(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);

    ewk_view_compositor_create(ewkView);

    return (priv->compositor ? priv->compositor->context() : 0);
}

Evas_Object* ewk_view_evas_object_for_compositing_create(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    if (!priv->compositingSurface) {
        int x = 0, y = 0, w = 0, h = 0;
        evas_object_geometry_get(ewkView, &x, &y, &w, &h);

        Evas_Object* evasObject = evas_object_image_add(smartData->base.evas);

        evas_object_image_alpha_set(evasObject, true);
        evas_object_move(evasObject, x, y);
        evas_object_image_content_hint_set(evasObject, EVAS_IMAGE_CONTENT_HINT_DYNAMIC);
        evas_object_image_size_set(evasObject, w, h);
        evas_object_image_fill_set(evasObject, 0, 0, w, h);
        evas_object_resize(evasObject, w, h);
        evas_object_hide(evasObject);
        evas_object_pass_events_set(evasObject, true); // ignore events
        evas_object_smart_member_add(evasObject, ewkView);

        priv->compositingSurface = evasObject;
    }
    return priv->compositingSurface;
}

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
void ewk_view_add_or_update_scrolling_layer(Evas_Object* ewkView, WebCore::PlatformLayer* scrollingLayer, WebCore::PlatformLayer* contentsLayer, const WebCore::IntSize& scrollSize)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (!priv->compositingActive || !priv->compositingSurface || !priv->compositor)
        return;

    priv->compositor->addOrUpdateScrollingLayer(scrollingLayer, contentsLayer, scrollSize);
}

void ewk_view_remove_scrolling_layer(Evas_Object* ewkView, WebCore::PlatformLayer* scrollingLayer, WebCore::PlatformLayer* contentsLayer)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (!priv->compositingActive || !priv->compositingSurface || !priv->compositor)
        return;

    priv->compositor->removeScrollingLayer(scrollingLayer, contentsLayer);
}
#endif

#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
cairo_device_t* ewk_view_get_shared_cairo_device(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    if (priv->sharedCairoDevice)
        return priv->sharedCairoDevice;

    EGLContext sharedContext = eglGetCurrentContext();

    Display* nativeDisplay = (Display*)ecore_x_display_get();
    int nativeWindow = XCreateSimpleWindow(nativeDisplay, XDefaultRootWindow(nativeDisplay),
                          0, 0, 1, 1, 0,
                          BlackPixel(nativeDisplay, 0), WhitePixel(nativeDisplay, 0));

    XFlush(nativeDisplay);

    EGLint major, minor;
    EGLint ctxattr[] = {
        EGL_CONTEXT_CLIENT_VERSION, 2,
        EGL_NONE
    };

    EGLDisplay egl_display = eglGetDisplay((NativeDisplayType)nativeDisplay);
    if (egl_display == EGL_NO_DISPLAY)
        return 0;

    if (eglInitialize(egl_display, &major, &minor) != EGL_TRUE)
        return 0;

    EGLint num;
    EGLint attr[] = {
            EGL_RED_SIZE, 8,
            EGL_GREEN_SIZE, 8,
            EGL_BLUE_SIZE, 8,
            EGL_ALPHA_SIZE, 8,
            EGL_STENCIL_SIZE, 8,
            EGL_DEPTH_SIZE, 8,
            EGL_SAMPLES, 4,
            EGL_SURFACE_TYPE, EGL_PIXMAP_BIT,
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
            EGL_NONE
    };

    EGLConfig egl_config = 0;

    if (!eglChooseConfig(egl_display, attr, &egl_config, 1, &num))
        return 0;

    priv->sharedCairoContext = eglCreateContext(egl_display, egl_config, sharedContext, ctxattr);
    if (priv->sharedCairoContext == EGL_NO_CONTEXT)
        return 0;

    priv->sharedCairoDevice = cairo_egl_device_create(egl_display, (EGLContext)priv->sharedCairoContext);
    if (cairo_device_status(priv->sharedCairoDevice) != CAIRO_STATUS_SUCCESS)
        return 0;

    cairo_gl_device_set_thread_aware(priv->sharedCairoDevice, 0);

    return priv->sharedCairoDevice;
}
#endif // ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
#endif // USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)

/**
 * @fn Ewk_Dom_Input_Picker_Type ewk_view_cur_selected_element_type_check(Evas_Object* ewkView, int x, int y)
 * @brief Check DOM-element and attribute type for UI picker
 * @param [in] ewkView Webview.Evas_Object
 * @param [in] x X coordinate
 * @param [in] y Y coodinate
 * @return enum value of Ewk_Dom_Input_Picker_Type is a current selected element and attribute
 */
Ewk_Dom_Input_Picker_Type ewk_view_cur_selected_element_type_check(Evas_Object* ewkView, int x, int y)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, EWK_DOM_ELEMENT_NONE);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, EWK_DOM_ELEMENT_NONE);
    if (!priv->main_frame->view())
         return EWK_DOM_ELEMENT_NONE;

    WebCore::IntPoint pt = priv->main_frame->view()->windowToContents(WebCore::IntPoint(x, y));
    WebCore::HitTestResult hitResult = priv->main_frame->eventHandler()->hitTestResultAtPoint(pt, false);
    WebCore::Node* node = hitResult.innerNode() ? hitResult.innerNode() : 0;

    if (!node || node->nodeType() != WebCore::Node::ELEMENT_NODE)
        return EWK_DOM_ELEMENT_NONE;

    WTF::AtomicString nodeName = node->nodeName();
    if (equalIgnoringCase(nodeName, "SELECT"))
        return EWK_DOM_ELEMENT_SELECT;
    if (equalIgnoringCase(nodeName, "INPUT")) {
        if (!node->attributes())
            return EWK_DOM_ELEMENT_INPUT_ELSE;
        RefPtr<WebCore::Node> n = node->attributes()->getNamedItem("type");
        if (!n)
            return EWK_DOM_ELEMENT_INPUT_ELSE;

        WTF::AtomicString nodeValue = n.get()->nodeValue();

        if (equalIgnoringCase(nodeValue, "COLOR"))
            return EWK_DOM_ELEMENT_INPUT_COLOR;
        if (equalIgnoringCase(nodeValue, "TIME"))
            return EWK_DOM_ELEMENT_INPUT_TIME;
        if (equalIgnoringCase(nodeValue, "DATE"))
            return EWK_DOM_ELEMENT_INPUT_DATE;

        return EWK_DOM_ELEMENT_INPUT_ELSE;
    }

    return EWK_DOM_ELEMENT_ELSE;
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
    return EWK_DOM_ELEMENT_ERROR;
#endif
}

/**
 * @fn Eina_Bool ewk_view_cur_selected_input_element_value_set(Evas_Object* ewkView,  int x, int y, const char* value, Ewk_Dom_Input_Picker_Type type)
 * @brief Check DOM-element and attribute type for UI picker
 * @param [in] ewkView Webview.Evas_Object
 * @param [in] x X coordinate
 * @param [in] y Y coodinate
 * @param [in] value Setting value for current input element
 * @param [in] type Ewk_Dom_Input_Picker_Type for setting value validation checking
 * @return true if operation is success; false if not
 */
Eina_Bool ewk_view_cur_selected_input_element_value_set(Evas_Object* ewkView,  int x, int y, const char* value, Ewk_Dom_Input_Picker_Type type)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    if (!ewk_view_input_element_value_check(value, type))
        return false;

    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (!priv->main_frame->view())
        return false;

    WebCore::IntPoint pt = priv->main_frame->view()->windowToContents(WebCore::IntPoint(x, y));
    WebCore::HitTestResult hitResult = priv->main_frame->eventHandler()->hitTestResultAtPoint(pt, false);
    WebCore::Node* node = hitResult.innerNode()? hitResult.innerNode() : 0;
    if (!node || node->nodeType() != WebCore::Node::ELEMENT_NODE)
        return false;

    if (equalIgnoringCase(node->nodeName(), "INPUT")) {
        WebCore::HTMLInputElement* htmlInputElement = (WebCore::HTMLInputElement*)node;
        htmlInputElement->setValue(value, true);
        return true;
    }

    return false;
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
    return false;
#endif
}


/**
 * @fn char* ewk_view_cur_selected_element_value_get(Evas_Object* ewkView,  int x, int y, Ewk_Dom_Input_Picker_Type type)
 * @brief Check DOM-element and attribute type for UI picker
 * @param [in] ewkView Webview.Evas_Object
 * @param [in] x X coordinate
 * @param [in] y Y coodinate
 * @param [in] type Ewk_Dom_Input_Picker_Type for getting value
 * @return String of current selected input element's value (Tis is had to be freed after use)
 */
char* ewk_view_cur_selected_element_value_get(Evas_Object* ewkView,  int x, int y, Ewk_Dom_Input_Picker_Type type)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    if (!priv->main_frame->view())
        return 0;

    WebCore::IntPoint pt = priv->main_frame->view()->windowToContents(WebCore::IntPoint(x, y));
    WebCore::HitTestResult hitResult = priv->main_frame->eventHandler()->hitTestResultAtPoint(pt, false);
    WebCore::Node* node = hitResult.innerNode() ? hitResult.innerNode() : 0;

    if (!node || node->nodeType() != WebCore::Node::ELEMENT_NODE)
        return 0;

    if (equalIgnoringCase(node->nodeName(), "INPUT")) {
        WebCore::HTMLInputElement* htmlInputElement = (WebCore::HTMLInputElement*)node;
        if (!ewk_view_input_element_value_check(htmlInputElement->value().utf8().data(), type))
            return 0;

        return strdup(htmlInputElement->value().utf8().data());
    }

    return 0;
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
    return 0;
#endif
}


/**
 * @fn Eina_Bool ewk_view_input_element_value_check(const char* value, Ewk_Dom_Input_Picker_Type type)
 * @brief Check DOM-element and attribute type for UI picker
 * @internal
 * @param [in] value A value for validation checking
 * @param [in] type For validation checking type of input element
 * @return true if value is valid; false if not
 */
Eina_Bool ewk_view_input_element_value_check(const char* value, Ewk_Dom_Input_Picker_Type type)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    String tempValue(value);

    switch (type) {
    case EWK_DOM_ELEMENT_INPUT_TIME: {
        if (tempValue.length() !=5 || tempValue[2] != ':')
            return false;

        int h = tempValue.substring(0, 2).toInt();
        int m = tempValue.substring(3, 2).toInt();

        if ((h > 23 || h < 0) || (m > 59 || m < 0))
            return false;
        break;
    }
    case EWK_DOM_ELEMENT_INPUT_DATE: {
        if (tempValue.length() !=10 || tempValue[4] != '-' || tempValue[7] != '-')
             return false;

         int y = tempValue.substring(0, 4).toInt();
         int m = tempValue.substring(5, 2).toInt();
         int d = tempValue.substring(8, 2).toInt();

         if ((y > 9999 || y < 0) || (m > 12 || m < 1) || (d > 31 || d < 1))
             return false;
         break;
     }
     case EWK_DOM_ELEMENT_INPUT_COLOR: {
         if (tempValue.length() !=7 || tempValue[0] != '#')
             return false;
         break;
     }
     default:
         return false;
         break;
    }
    return true;
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
    return false;
#endif
}

/**
 * This method allows to insert an image from file system into richly
 * editable input fields using data uri scheme
 *
 * @param[in]   ewkView             a Evas_Object webview
 * @param[in]   file_path     pasted file path
 * @return TRUE if if paste succeded or FALSE in other case
 *
 */
Eina_Bool ewk_view_paste_image(Evas_Object* ewkView, const char* path)
{
#if ENABLE(TIZEN_IMAGE_PASTE)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);

    String filePath(path);
    filePath.remove(filePath.find("file://"), 7);

    while (!filePath.find("//"))
        filePath.remove(0, 1);

    FILE* file = fopen(filePath.utf8().data(), "r");
    if (!file) {
        LOG_ERROR("Could not open the file: %s\n", filePath.utf8().data());
        return false;
    }

    if (fseek(file, 0, SEEK_END)) {
        LOG_ERROR("Reading error\n");
        fclose(file);
        return false;
    }
    unsigned long size = ftell(file);
    rewind(file);

    char* buffer = (char*)malloc(sizeof(char)*size);
    if (!buffer) {
        LOG_ERROR("Memory error\n");
        fclose(file);
        return false;
    }

    size_t result = fread(buffer, sizeof(char), size, file);
    fclose(file);

    if (result != size) {
        LOG_ERROR("Reading error\n");
        free(buffer);
        return false;
    }

    String stringToEncode(buffer, result);
    free(buffer);

    Vector<char> in;
    in.append(stringToEncode.characters(), stringToEncode.length());
    Vector<char> out;
    WebCore::base64Encode(in, out);

    size_t dotPos = filePath.reverseFind(".");
    if (dotPos == notFound) {
        LOG_ERROR("Unknown image extension");
        return false;
    }

    String fileExtension = filePath.substring(dotPos + 1);
    if (equalIgnoringCase(fileExtension, "jpeg"))
        fileExtension = "jpg";
    else if (equalIgnoringCase(fileExtension, "jpg") && equalIgnoringCase(fileExtension, "png")) { // only png and jpg supported for now, got to test other images types
        LOG_ERROR("Unknown image extension");
        return false;
    }

    String encodedString = String("data:image/");
    encodedString.append(fileExtension);
    encodedString.append(";base64,");
    encodedString.append(String(out.data(), out.size()));

    return ewk_view_execute_editor_command(ewkView, EWK_EDITOR_COMMAND_INSERT_IMAGE, encodedString.utf8().data());
#else
    LOG_ERROR("TIZEN_PASTE_IMAGE is disabled. \n");
    return false;
#endif
}

/**
 * This method allows to set value to the focused input element
 *
 * @param[in]   ewkView             a Evas_Object webview
 * @param[in]   value         value to set
 * @return true if it is succeeded or false in other case
 */
Eina_Bool ewk_view_focused_input_element_value_set(Evas_Object* ewkView, const char* value)
{
#if ENABLE(TIZEN_INPUT_TAG_SUPPORT)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    WebCore::Frame* focusedFrame = priv->page->focusController()->focusedOrMainFrame();
    if (focusedFrame
            && focusedFrame->document()
            && focusedFrame->document()->focusedNode()) {
        WebCore::Node* node = focusedFrame->document()->focusedNode();
        if (node->nodeType() == WebCore::Node::ELEMENT_NODE) {
            if (node->hasTagName(WebCore::HTMLNames::inputTag)) {
                (static_cast<WebCore::HTMLInputElement*>(node))->setValue(value, true);
                return true;
            }
        }
    }
    return false;
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled.\n");
    return false;
#endif
}

/**
 * This method allows to get value from the focused input element
 *
 * @param[in]   ewkView             a Evas_Object webview
 * @return focused input element's value if it is succeeded or "" in other case
 */
const char* ewk_view_focused_input_element_value_get(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, "");
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, "");

    WebCore::Frame* focusedFrame = priv->page->focusController()->focusedOrMainFrame();
    if (focusedFrame
            && focusedFrame->document()
            && focusedFrame->document()->focusedNode()) {
        WebCore::Node* node = focusedFrame->document()->focusedNode();
        if (node->nodeType() == WebCore::Node::ELEMENT_NODE)
            if (node->hasTagName(WebCore::HTMLNames::inputTag))
                return strdup((static_cast<WebCore::HTMLInputElement*>(node))->value().utf8().data());
    }
    return "";
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled.\n");
    return "";
#endif
}

/**
 * This method allows to get attribute value by its name from the focused input element
 *
 * @param[in]   ewkView             a Evas_Object webview
 * @param[in]   attributeName       an attribute name 
 * @return focused input element's value if it is succeeded or "" in other case
 */
const char* ewk_view_focused_input_element_attribute_get(Evas_Object* ewkView, const char* attributeName)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, "");
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, "");

    WebCore::Frame* focusedFrame = priv->page->focusController()->focusedOrMainFrame();
    if (focusedFrame
            && focusedFrame->document()
            && focusedFrame->document()->focusedNode()) {
        WebCore::Node* node = focusedFrame->document()->focusedNode();
        if (node->nodeType() == WebCore::Node::ELEMENT_NODE)
            if (node->hasTagName(WebCore::HTMLNames::inputTag)) {
                WebCore::HTMLInputElement* element = static_cast<WebCore::HTMLInputElement*>(node);
                if(element->hasAttribute(attributeName)) {
                    return strdup(element->getAttribute(attributeName).string().utf8().data());
                }
            }
    }
    return "did not find";
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled.\n");
    return "";
#endif
}

/**
 * This method allows to get id from the focused input element
 *
 * @param[in]   ewkView             a Evas_Object webview
 * @return focused input element's value if it is succeeded or "" in other case
 */
const char* ewk_view_focused_input_element_id_get(Evas_Object* ewkView)
{
    return ewk_view_focused_input_element_attribute_get(ewkView, "id");
}

/**
 * This method allows to get name from the focused input element
 *
 * @param[in]   ewkView             a Evas_Object webview
 * @return focused input element's value if it is succeeded or "" in other case
 */
const char* ewk_view_focused_input_element_name_get(Evas_Object* ewkView)
{
    return ewk_view_focused_input_element_attribute_get(ewkView, "name");
}

/**
 * This method allows to get id from the focused input element
 *
 * @param[in]   ewkView             a Evas_Object webview
 * @return focused input element's value if it is succeeded or "" in other case
 */
Eina_Bool ewk_view_focused_input_element_is_password_get(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    WebCore::Frame* focusedFrame = priv->page->focusController()->focusedOrMainFrame();
    if (focusedFrame
            && focusedFrame->document()
            && focusedFrame->document()->focusedNode()) {
        WebCore::Node* node = focusedFrame->document()->focusedNode();
        if (node->nodeType() == WebCore::Node::ELEMENT_NODE)
            if (node->hasTagName(WebCore::HTMLNames::inputTag))
                return (static_cast<WebCore::HTMLInputElement*>(node))->isPasswordField();
    }
    return false;
#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled.\n");
    return false;
#endif
}

/**
 * Informs that this view is active.
 *
 * This can be used by the backing store to release resources or disable
 * updates on this view if necessary, being able to have many views without
 * all the implied cost associated. By default each created view is active.
 *
 * @param ewkView view to set as active.
 * @param value @c true if this view is active, @c false otherwise.
 *
 * @return @c true if view was set as active/inactive, @c false
 *         otherwise (errors, inactive set not supported).
 */
Eina_Bool ewk_view_active_set(Evas_Object* ewkView, Eina_Bool value)
{
#if ENABLE(TIZEN_VIEW_ACTIVE_SET)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->api->active_set, false);

    if (priv->flags.active == value)
        return true;

#if ENABLE(TIZEN_PLUGIN_EXT) && ENABLE(TIZEN_NPAPI)
    ewk_view_pause_or_resume_plugins(ewkView, !value);
#endif

#if ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS)
    if (!value && WebCore::PluginView::isPluginHandlingEvents())
        WebCore::PluginView::setPluginHandlingEvents(false);
#endif

#if ENABLE(TIZEN_MM_PLAYER)
    ewk_view_pause_or_resume_video_audio(ewkView, !value);
#endif

    if (smartData->api->active_set(smartData, value)) {
        priv->flags.active = value;
        return true;
    }

    return false;
#else
    LOG_ERROR("TIZEN_VIEW_ACTIVE_SET is disabled.\n");
    return false;
#endif
}

/**
 * Returns if this view is set as active.
 *
 * @param ewkView view to fetch information from.
 *
 * @return @c true if the view is active, @c false otherwise.
 */
Eina_Bool ewk_view_active_get(const Evas_Object* ewkView)
{
#if ENABLE(TIZEN_VIEW_ACTIVE_SET)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    return priv->flags.active;
#else
    LOG_ERROR("TIZEN_VIEW_ACTIVE_SET is disabled.\n");
    return false;
#endif
}

Eina_Bool ewk_view_dom_document_get(Evas_Object* ewkView, WebKitDOM_Document* ret)
{
#if ENABLE(CDOM_BINDINGS)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (priv->main_frame && ret) {
        _to_webkit_document(priv->main_frame->document(), ret);
        return true;
    }
    return false;
#else
    LOG_ERROR("CDOM_BINDINGS is disabled.\n");
    return false;
#endif
}

/* Code for painting performance profile for Cairo/Skia */
#if ENABLE(TIZEN_RENDERING_PROFILE_TEST)
#ifdef __cplusplus
extern "C" {
#endif
EAPI unsigned int ewk_view_screenshot_test(const Evas_Object* ewkView, float zoom, int input_w, int input_h, int output_w, int output_h, unsigned char* pixels, const char* aImageFileName, void* fp_logfile, const char* info_logfile);
#ifdef __cplusplus
}
#endif
unsigned int ewk_view_screenshot_test(const Evas_Object* ewkView, float zoom, int input_w, int input_h, int output_w, int output_h, unsigned char* pixels, const char* aImageFileName, void* fp_logfile, const char* info_logfile)
{
    unsigned long s = 0, e = 0;
    struct timeval currentTime;

#if ENABLE(TIZEN_EFL_EXT_API)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    WebCore::FrameView* view = priv->main_frame->view();

    if (view->needsLayout())
        view->forceLayout();
#if USE(CAIRO)
    cairo_surface_t* cairo_surface =  cairo_image_surface_create_for_data(pixels, CAIRO_FORMAT_ARGB32, output_w, output_h, output_w * 4);
    cairo_t* cr =  cairo_create(cairo_surface);
    WebCore::GraphicsContext gc(cr);
#elif USE(SKIA)
    skia::PlatformCanvas canvas(output_w, output_h, 1, (uint8_t*)pixels);
    WebCore::PlatformContextSkia sContext(&canvas);
    WebCore::GraphicsContext gc(&sContext);
#endif
    WebCore::IntRect rect(0, 0, input_w, input_h);

    WebCore::SlpProfiler::InitProfiler();
#if USE(CAIRO)
    cairo_save(cr);
#endif
    gettimeofday(&currentTime, 0);
    s = currentTime.tv_sec * 1000000 + currentTime.tv_usec;
    gc.save();
    gc.scale(WebCore::FloatSize(zoom, zoom));
    gc.clip(rect);
    if (view->isTransparent())
        gc.clearRect(rect);
    view->paintContents(&gc, rect);
    gc.restore();
    gettimeofday(&currentTime, 0);
    e = currentTime.tv_sec * 1000000 + currentTime.tv_usec;
#if USE(CAIRO)
    cairo_restore(cr);
#endif
    if (fp_logfile)
        WebCore::SlpProfiler::PrintProfileData(static_cast<FILE*>(fp_logfile), info_logfile);
    if (aImageFileName) {
#if USE(CAIRO)
        cairo_surface_write_to_png(cairo_surface, aImageFileName);
#elif USE(SKIA)
        SkBitmap dst_bitmap;
        dst_bitmap.setConfig(SkBitmap::kARGB_8888_Config, output_w, output_h);
        dst_bitmap.setPixels((uint8_t*)pixels);
        SkImageEncoder::EncodeFile(aImageFileName, dst_bitmap, SkImageEncoder::kPNG_Type, 100);
#endif
    }

#if USE(CAIRO)
    cairo_destroy(cr);
    cairo_surface_destroy(cairo_surface);
#elif USE(SKIA)
#endif

#else
    LOG_ERROR("TIZEN_EFL_EXT_API is disabled. \n");
#endif
    return e - s;
}
#endif // ENABLE(TIZEN_RENDERING_PROFILE_TEST)

void ewk_view_show_ime_on_autofocus_set(Evas_Object* ewkView, Eina_Bool enabled)
{
#if ENABLE(TIZEN_AUTOFOCUS_BLOCK)
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);

    priv->settings.showImeOnAutofocus = enabled;
#endif
}

Eina_Bool ewk_view_show_ime_on_autofocus_get(Evas_Object* ewkView)
{
#if ENABLE(TIZEN_AUTOFOCUS_BLOCK)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    return priv->settings.showImeOnAutofocus;
#else
    return true;
#endif
}

Eina_Bool ewk_view_camera_get_cameras(CameraArray* cameras)
{
#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
    if (!cameras)
        return false;

    cameras->length = 2;
    cameras->camera = (Camera_Object*)malloc(sizeof(Camera_Object)*cameras->length);

    WebCore::CameraManager* camera0 = new WebCore::CameraManager(0);
    WebCore::CameraManager* camera1 = new WebCore::CameraManager(1);

    cameras->camera[0] = camera0;
    cameras->camera[1] = camera1;

    return true;
#else
    LOG_ERROR("TIZEN_WAC_CAMERA_SUPPORT is disabled.\n");
    return false;
#endif
}

void ewk_view_camera_remove_camera(Camera_Object camera)
{
#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
    if (camera) {
        WebCore::CameraManager* cameraManager = (WebCore::CameraManager*)camera;
        delete cameraManager;
    }
#else
    LOG_ERROR("TIZEN_WAC_CAMERA_SUPPORT is disabled.\n");
#endif
}

int ewk_view_camera_get_device_index(Camera_Object camera)
{
#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
    if (camera) {
        WebCore::CameraManager* cameraManager = (WebCore::CameraManager*)camera;
        return cameraManager->cameraDeivce();
    }
#else
    LOG_ERROR("TIZEN_WAC_CAMERA_SUPPORT is disabled.\n");
#endif
    return -1;
}

Camera_Operation ewk_view_camera_create_preview_node(Camera_Object camera , Evas_Object* view,
                                                     CameraPreviewSuccessCb successCallback, CameraErrorCb errorCallback, void* user_param)
{
#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
    WebCore::CameraManager* cameraManager = (WebCore::CameraManager*)camera;

    Evas_Object*main_frame = ewk_view_frame_main_get(view);
    WebCore::Frame* frame = ewk_frame_core_get(main_frame);

    return cameraManager->createPreviewNode(frame->document(), successCallback, errorCallback, user_param);
#else
    LOG_ERROR("TIZEN_WAC_CAMERA_SUPPORT is disabled.\n");
    if (errorCallback)
        errorCallback(0, 0);
#endif
}

Camera_Operation ewk_view_camera_capture_image(Camera_Object camera,
                                               const char* filename, bool highRes,
                                               CameraCaptureSuccessCb successCallback, CameraErrorCb errorCallback, void* user_param)
{
#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
    WebCore::CameraManager* cameraManager = (WebCore::CameraManager*)camera;
    return cameraManager->captureImage(filename, highRes, successCallback, errorCallback, user_param);
#else
    LOG_ERROR("TIZEN_WAC_CAMERA_SUPPORT is disabled.\n");
    if (errorCallback)
        errorCallback(0, 0);
#endif
}

Camera_Operation ewk_view_camera_start_video_capture(Camera_Object camera,
                                                     const char* filename, bool highRes,
                                                     CameraCaptureSuccessCb successCallback, CameraErrorCb errorCallback, void* user_param)
{
#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
    WebCore::CameraManager* cameraManager = (WebCore::CameraManager*)camera;
    return cameraManager->startVideoCapture(filename, highRes, successCallback, errorCallback, user_param);
#else
    LOG_ERROR("TIZEN_WAC_CAMERA_SUPPORT is disabled.\n");
    if (errorCallback)
        errorCallback(0, 0);
#endif
}

void ewk_view_camera_stop_video_capture(Camera_Object camera)
{
#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
    WebCore::CameraManager* cameraManager = (WebCore::CameraManager*)camera;
    cameraManager->stopVideoCapture();
#else
    LOG_ERROR("TIZEN_WAC_CAMERA_SUPPORT is disabled.\n");
#endif
}

void ewk_view_camera_cancel(Camera_Object camera, Camera_Operation op)
{
#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
    WebCore::CameraManager* cameraManager = (WebCore::CameraManager*)camera;
    cameraManager->cancel(op);
#else
    LOG_ERROR("TIZEN_WAC_CAMERA_SUPPORT is disabled.\n");
#endif
}

#if ENABLE(TIZEN_PAGE_CACHE)
/**
 * @internal
 * Restore cached page contents size.
 *
 * This method must be called before cached page restored().
 *
 * @param ewkView view object to change cached page contents size.
 */
void ewk_view_cached_page_restore(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    WebCore::HistoryItem* item = priv->main_frame->loader()->history()->currentItem();

    if (!item)
        return;

    if (item->isInPageCache()) {
        ewk_view_viewport_attributes_set(ewkView, priv->viewportArguments);
        priv->main_frame->view()->adjustViewSize();
        ewk_frame_load_firstlayout_nonempty_finished(smartData->main_frame);
        ewk_view_cached_page_data_save(ewkView, item->viewZoomFactor(), item->scrollPoint());
    }
}
/**
 * @internal
 * save cached page zoom level and scroll positoin in ewk_view.
 *
 * @param ewkView view object to change cached page zoom and scroll data.
 * @param zoom_level to restore cached page zoom level.
 * @param pos to restore cached page scroll position.
 */
void ewk_view_cached_page_data_save(Evas_Object* ewkView, float zoom_level, WebCore::IntPoint pos)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    priv->cachedPageData.isRestored = true;
    priv->cachedPageData.zoomLevel = zoom_level;
    priv->cachedPageData.scrollPos = pos;
}
#endif

Eina_Bool ewk_view_setting_recording_surface_enable_set(Evas_Object* ewkView, Eina_Bool enable)
{
#if ENABLE(TIZEN_RECORDING_SURFACE)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (enable == false) {
        if (priv->recordingSurfaceEnable) {
            priv->recordingSurfaceSetState = RECORDING_SURFACE_SET_STATE_INIT;
            priv->recordingSurfaceSetList = ewk_recording_surface_set_free(smartData->_priv->recordingSurfaceSetList);
            priv->recordingSurfaceSetScrollState = false;
        }

        priv->recordingSurfaceEnable = false;
        return true;
    }

    priv->recordingSurfaceEnable = true;
    return true;
#else
    return false;
#endif
}

#if ENABLE(TIZEN_RECORDING_SURFACE)
int ewk_view_recording_surface_set_status_get(Ewk_View_Private_Data* priv, int status)
{
    switch (status) {
    case RECORDING_SURFACE_SET_ENABLE_CHECK:
        return priv->recordingSurfaceEnable;
    case RECORDING_SURFACE_SET_LOAD_FINISHED_CHECK:
        return priv->recordingSurfaceSetLoadFinished;
    case RECORDING_SURFACE_SET_RECORDING_STATE_CHECK:
        return priv->recordingSurfaceSetState;
    case RECORDING_SURFACE_SET_SCROLL_CHECK:
        return priv->recordingSurfaceSetScrollState;
    default:
        return 0;
    }
}

Eina_Bool ewk_view_recording_surface_set_paint_contents(Ewk_View_Private_Data* priv, cairo_t* cr, const Eina_Rectangle* area)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(cr, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(area, false);

    if (priv->recordingSurfaceSetState == RECORDING_SURFACE_SET_STATE_COMPLETE)
        return ewk_recording_surface_set_tiled_replay(priv->recordingSurfaceSetList, cr, area);
    
    return false;
}

void ewk_view_recording_surface_set_base_if_needed(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (priv->callOnceAfterLoadFinished && !priv->recordingSurfaceSetLoadFinished) {
        float zoom = ewk_view_zoom_get(ewkView);

        priv->recordingSurfaceSetState =  RECORDING_SURFACE_SET_STATE_INIT;
        priv->recordingSurfaceSetList = ewk_recording_surface_set_free(priv->recordingSurfaceSetList);
        priv->recordingSurfaceSetList = ewk_recording_surface_set_base_record(priv->recordingSurfaceSetList, ewkView, zoom);
        priv->recordingSurfaceSetState = RECORDING_SURFACE_SET_STATE_COMPLETE;
        priv->recordingSurfaceSetLoadFinished = true;
    }
    priv->callOnceAfterLoadFinished = false;
}
#endif

unsigned int ewk_view_inspector_server_start(unsigned int port)
{
#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
    Eina_Bool ret = WebCore::InspectorServerEfl::server()->startServer(port);
    if (ret)
        return WebCore::InspectorServerEfl::server()->getServerPort();
    else
        return 0;
#else
    LOG_ERROR("TIZEN_REMOTE_WEB_INSPECTOR is disabled.\n");
    return 0;
#endif
}

Eina_Bool ewk_view_inspector_server_stop()
{
#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
    return WebCore::InspectorServerEfl::server()->stopServer();
#else
    LOG_ERROR("TIZEN_REMOTE_WEB_INSPECTOR is disabled.\n");
    return false;
#endif
}

#if ENABLE(NOTIFICATIONS)
#if ENABLE(TIZEN_NOTIFICATION)
WebCore::NotificationPresenter* ewk_view_notification_presenter_get(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->page->notificationController()->client();
}

void ewk_view_notification_show(Evas_Object* ewkView, WebCore::Notification* notification)
{
    char* iconUrl = strdup(notification->contents().icon.string().utf8().data());
    char* title = strdup(notification->contents().title.utf8().data());
    char* body = strdup(notification->contents().body.utf8().data());
    Ewk_Notification ewk_notification = { static_cast<void*>(notification), iconUrl, title, body, 0 };

    evas_object_smart_callback_call(ewkView, "notification,contents,show", (void*)&ewk_notification);

    free(iconUrl);
    free(title);
    free(body);
}

void ewk_view_notification_html_show(Evas_Object* ewkView, WebCore::Notification* notification)
{
    char* url = strdup(notification->url().string().utf8().data());
    Ewk_Notification ewk_notification = { static_cast<void*>(notification), 0, 0, 0, url };

    evas_object_smart_callback_call(ewkView, "notification,contents,htmlshow", (void*)&ewk_notification);

    free(url);
}

void ewk_view_notification_cancel(Evas_Object* ewkView, WebCore::Notification* notification)
{
    Ewk_Notification ewk_notification = { static_cast<void*>(notification), 0, 0, 0, 0 };

    evas_object_smart_callback_call(ewkView, "notification,contents,cancel", (void*)&ewk_notification);
}

void ewk_view_notification_request_permission(Evas_Object* ewkView, const char* domain)
{
    evas_object_smart_callback_call(ewkView, "notification,contents,requestPermission", (void*)domain);
}
#endif

void ewk_view_notification_displayed(const Evas_Object* ewkView, const Ewk_Notification* ewkNotification)
{
#if ENABLE(TIZEN_NOTIFICATION)
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);
    static_cast<WebCore::NotificationPresenterClientEfl*>(priv->page->notificationController()->client())->notificationDisplayed(static_cast<WebCore::Notification*>(ewkNotification->notification));
#endif
}

void ewk_view_notification_clicked(const Evas_Object* ewkView, const Ewk_Notification* ewkNotification)
{
#if ENABLE(TIZEN_NOTIFICATION)
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);
    static_cast<WebCore::NotificationPresenterClientEfl*>(priv->page->notificationController()->client())->notificationClicked(static_cast<WebCore::Notification*>(ewkNotification->notification));
#endif
}

void ewk_view_notification_closed(const Evas_Object* ewkView, const Ewk_Notification* ewkNotification)
{
#if ENABLE(TIZEN_NOTIFICATION)
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);
    static_cast<WebCore::NotificationPresenterClientEfl*>(priv->page->notificationController()->client())->notificationClosed(static_cast<WebCore::Notification*>(ewkNotification->notification));
#endif
}

void ewk_view_notification_error(const Evas_Object* ewkView, const Ewk_Notification* ewkNotification)
{
#if ENABLE(TIZEN_NOTIFICATION)
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);
    static_cast<WebCore::NotificationPresenterClientEfl*>(priv->page->notificationController()->client())->notificationError(static_cast<WebCore::Notification*>(ewkNotification->notification));
#endif
}

void ewk_view_notification_permission_callback(const Evas_Object* ewkView, Eina_Bool permit, const char* domain)
{
#if ENABLE(TIZEN_NOTIFICATION)
    if (!permit)
        return;

    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);
    static_cast<WebCore::NotificationPresenterClientEfl*>(priv->page->notificationController()->client())->permittedCallbackCall(domain);
#endif
}

void ewk_view_notification_allowed_set(const Evas_Object* ewkView, Eina_Bool permit, const char* domain)
{
#if ENABLE(TIZEN_NOTIFICATION)
    if (!permit)
        return;

    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);
    static_cast<WebCore::NotificationPresenterClientEfl*>(priv->page->notificationController()->client())->permittedCallbackCall(domain);
#endif
}


void ewk_view_notification_add_permitted_domains(const Evas_Object* ewkView, char** domains, int size)
{
#if ENABLE(TIZEN_NOTIFICATION)
    EWK_VIEW_SD_GET(ewkView, smartData);
    EWK_VIEW_PRIV_GET(smartData, priv);
    static_cast<WebCore::NotificationPresenterClientEfl*>(priv->page->notificationController()->client())->makePermissionCache(domains, size);
#endif
}
#endif

Eina_Bool ewk_view_webapp_capable_get(const Evas_Object *ewkView)
{
#if ENABLE(TIZEN_SUPPORT_WEBAPP_META_TAG)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    if (!priv->main_frame || !priv->main_frame->document())
        return 0;

    RefPtr<WebCore::NodeList> nodeList = priv->main_frame->document()->getElementsByTagName("meta");
    for (unsigned i = 0; i < nodeList->length(); i++) {
        WebCore::HTMLMetaElement* metaElement = static_cast<WebCore::HTMLMetaElement*>(nodeList->item(i));
        if (metaElement->name() == "apple-mobile-web-app-capable")
            return metaElement->content() == "yes" ? true : false;
    }
#endif
    return false;
}

char* ewk_view_webapp_icon_get(const Evas_Object *ewkView)
{
#if ENABLE(TIZEN_SUPPORT_WEBAPP_META_TAG)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    if (!priv->main_frame || !priv->main_frame->document())
        return 0;

    RefPtr<WebCore::NodeList> nodeList = priv->main_frame->document()->getElementsByTagName("link");
    for (unsigned i = 0; i < nodeList->length(); i++) {
        WebCore::HTMLLinkElement* linkElement = static_cast<WebCore::HTMLLinkElement*>(nodeList->item(i));
        if (linkElement->rel() == "apple-touch-icon" || linkElement->rel() == "apple-touch-icon-precomposed")
            return strdup(linkElement->href().string().utf8().data());
    }
#endif
    return 0;
}

namespace EWKPrivate {

WebCore::Page* corePage(const Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);
    return priv->page;
}

} // namespace EWKPrivate
