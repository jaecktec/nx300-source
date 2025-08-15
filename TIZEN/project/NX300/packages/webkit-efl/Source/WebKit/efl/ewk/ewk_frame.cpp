/*
    Copyright (C) 2009-2010 ProFUSION embedded systems
    Copyright (C) 2009-2010 Samsung Electronics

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

// Uncomment to view frame regions and debug messages
// #define EWK_FRAME_DEBUG

#include "config.h"
#include "ewk_frame.h"

#include "Assertions.h"
#include "DocumentLoader.h"
#include "DocumentMarkerController.h"
#include "EventHandler.h"
#include "FocusController.h"
#include "FrameLoaderClientEfl.h"
#include "FrameView.h"
#include "HTMLCollection.h"
#include "HTMLHeadElement.h"
#include "HTMLImageElement.h"
#include "HTMLNames.h"
#include "HTMLPlugInElement.h"
#include "HistoryItem.h"
#include "HitTestResult.h"
#include "IntSize.h"
#include "KURL.h"
#if ENABLE(TIZEN_SUPPORT_LANG_TYPE_PAGE_NX300)
#include <libintl.h>
#include <locale.h>
#endif
#include "Logging.h"
#include "PlatformEvent.h"
#include "PlatformKeyboardEvent.h"
#include "PlatformMouseEvent.h"
#include "PlatformTouchEvent.h"
#include "PlatformWheelEvent.h"
#include "ProgressTracker.h"
#include "RefPtr.h"
#include "RenderText.h"
#include "RenderTheme.h"
#include "ResourceRequest.h"
#include "ScriptValue.h"
#include "SharedBuffer.h"
#include "SubstituteData.h"
#include "WindowsKeyboardCodes.h"
#include "ewk_logging.h"
#include "ewk_private.h"
#include <Eina.h>
#include <Evas.h>
#include <eina_safety_checks.h>
#include <vconf.h>
#include <wtf/text/CString.h>

#if ENABLE(TIZEN_GEOLOCATION)
#include "Geolocation.h"
#include "Navigator.h"
#endif

#if ENABLE(TIZEN_TEXT_SELECTION)
#include "FrameSelection.h"
#include "RenderView.h"
#include "VisibleSelection.h"
#include "htmlediting.h" // for comparePositions()
#endif

#if ENABLE(TIZEN_PARAGRAPH_SELECTION)
#include "WebCore/editing/visible_units.h"
#endif

#if ENABLE(TIZEN_SELECT_TEXT_FROM_RECTANGLE)
#include "NodeList.h"
#endif

#if ENABLE(TIZEN_SMART_FOCUSING)
#include "SmartFocus.h"
#endif

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
#include "ExceptionCode.h"
#include "Storage.h"
#endif

#if ENABLE(TIZEN_ISF_PORT)
#include "EditorClientEfl.h"
#endif

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
#include "RenderEmbeddedObject.h"
#include "RenderLayer.h"
#endif
#if ENABLE(TIZEN_ERROR_PAGE)
#include "ewk_errorpage.h"
#endif

#if ENABLE(TIZEN_ONSCROLL_EVENT_SUPPRESSION)
#include "EventQueue.h"
#endif

#if ENABLE(TIZEN_ORIENTATION_EVENTS)
#include "SensorEventProvider.h"
#include "SensorItem.h"
#include "SensorManager.h"
#endif

#if ENABLE(TIZEN_WEBKIT_EFL_DRT)
#include "DocumentLoader.h"
#include "PrintContext.h"
#include "RenderTreeAsText.h"
#include "SVGDocumentExtensions.h"
#include "SVGSMILElement.h"
#endif

static const char EWK_FRAME_TYPE_STR[] = "EWK_Frame";

struct Ewk_Frame_Smart_Data {
    Evas_Object_Smart_Clipped_Data base;
    Evas_Object* self;
    Evas_Object* view;
#ifdef EWK_FRAME_DEBUG
    Evas_Object* region;
#endif
    WebCore::Frame* frame;
    const char* title;
    const char* uri;
    const char* name;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    Eina_Bool cairoScaling : 1;
#endif
#if ENABLE(TIZEN_WEAK_SCROLL)
    struct {
        Eina_Bool enabled : 1;
        int dx, dy;
        Eina_Bool movingViewport : 1;
    } weakScroll;
#endif
    bool editable : 1;
    bool hasDisplayedMixedContent : 1;
    bool hasRunMixedContent : 1;
#if ENABLE(TIZEN_ORIENTATION_EVENTS)
    WebCore::SensorItem* sensorItem;
#endif
#if ENABLE(TIZEN_ERROR_PAGE_RETRY)
    int retryCount;    
    bool onRetry : 1;
#endif
#if ENABLE(TIZEN_FOCUS_RING_FOR_NX300)
    Evas_Object* focusRingObject;
    Ecore_Timer* hideTimer;
#endif
};

struct Eina_Iterator_Ewk_Frame {
    Eina_Iterator base;
    Evas_Object* object;
    unsigned currentIndex;
};
#if ENABLE(TIZEN_ERROR_PAGE)
#define MAX_LOAD_ERROR_BUFFER_SIZE 3500
#define MAX_LOAD_ERROR_TYPE_SIZE 64
#define MAX_LOAD_ERROR_CAUSE_SIZE 256
#endif

#if ENABLE(TIZEN_SMART_CLASS_TYPE_STR)

#ifndef EWK_TYPE_CHECK
#define EWK_FRAME_TYPE_CHECK(ewkFrame, ...) do { } while (0)
#else
#define EWK_FRAME_TYPE_CHECK(ewkFrame, ...)                                    \
    do {                                                                \
        const char *_tmp_otype = evas_object_type_get(ewkFrame);               \
        if (EINA_UNLIKELY(!_tmp_otype)) {                               \
            EINA_LOG_CRIT("%p (null) is not of an ewk_frame!", ewkFrame);      \
            return __VA_ARGS__;                                         \
        }                                                               \
        if (EINA_UNLIKELY(strncmp(_tmp_otype, EWK_FRAME_TYPE_STR, strlen(EWK_FRAME_TYPE_STR))))  {          \
            EINA_LOG_CRIT                                               \
                ("%p (%s) is not of an ewk_frame!", ewkFrame,                  \
                 _tmp_otype ? _tmp_otype : "(null)");                   \
            return __VA_ARGS__;                                         \
        }                                                               \
    } while (0)
#endif

#else //ENABLE(TIZEN_SMART_CLASS_TYPE_STR)

#ifndef EWK_TYPE_CHECK
#define EWK_FRAME_TYPE_CHECK(ewkFrame, ...) do { } while (0)
#else
#define EWK_FRAME_TYPE_CHECK(ewkFrame, ...)                                    \
    do {                                                                \
        const char* _tmp_otype = evas_object_type_get(ewkFrame);               \
        if (EINA_UNLIKELY(_tmp_otype != EWK_FRAME_TYPE_STR)) {          \
            EINA_LOG_CRIT                                               \
                ("%p (%s) is not of an ewk_frame!", ewkFrame,                  \
                _tmp_otype ? _tmp_otype : "(null)");                    \
            return __VA_ARGS__;                                         \
        }                                                               \
    } while (0)
#endif

#endif //ENABLE(TIZEN_SMART_CLASS_TYPE_STR)

#define EWK_FRAME_SD_GET(ewkFrame, ptr)                                \
    Ewk_Frame_Smart_Data* ptr = static_cast<Ewk_Frame_Smart_Data*>(evas_object_smart_data_get(ewkFrame))

#define EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, ptr, ...)         \
    EWK_FRAME_TYPE_CHECK(ewkFrame, __VA_ARGS__);               \
    EWK_FRAME_SD_GET(ewkFrame, ptr);                           \
    if (!ptr) {                                         \
        CRITICAL("no smart data for object %p (%s)",    \
                 ewkFrame, evas_object_type_get(ewkFrame));           \
        return __VA_ARGS__;                             \
    }

static Evas_Smart_Class _parent_sc = EVAS_SMART_CLASS_INIT_NULL;

#ifdef EWK_FRAME_DEBUG
static inline void _ewk_frame_debug(Evas_Object* ewkFrame)
{
    Evas_Object* clip, * parent;
    Evas_Coord x, y, width, height, contentX, contentY, contentWidth, contentHeight;
    int red, green, blue, alpha, contentRed, contentGreen, contentBlue, contentAlpha;

    evas_object_color_get(ewkFrame, &red, &green, &blue, &alpha);
    evas_object_geometry_get(ewkFrame, &x, &y, &width, &height);

    clip = evas_object_clip_get(ewkFrame);
    evas_object_color_get(clip, &contentRed, &contentGreen, &contentBlue, &contentAlpha);
    evas_object_geometry_get(clip, &contentX, &contentY, &contentWidth, &contentHeight);

    fprintf(stderr, "%p: type=%s name=%s, visible=%d, color=%02x%02x%02x%02x, %d,%d+%dx%d, clipper=%p (%d, %02x%02x%02x%02x, %d,%d+%dx%d)\n",
            ewkFrame, evas_object_type_get(ewkFrame), evas_object_name_get(ewkFrame), evas_object_visible_get(ewkFrame),
            red, green, blue, alpha, x, y, width, height,
            clip, evas_object_visible_get(clip), contentRed, contentGreen, contentBlue, contentAlpha, contentX, contentY, contentWidth, contentHeight);
    parent = evas_object_smart_parent_get(ewkFrame);
    if (!parent)
        fprintf(stderr, "\n");
    else
        _ewk_frame_debug(parent);
}
#endif

static WebCore::FrameLoaderClientEfl* _ewk_frame_loader_efl_get(const WebCore::Frame* frame)
{
    return static_cast<WebCore::FrameLoaderClientEfl*>(frame->loader()->client());
}

static Eina_Bool _ewk_frame_children_iterator_next(Eina_Iterator_Ewk_Frame* iterator, Evas_Object** data)
{
    EWK_FRAME_SD_GET_OR_RETURN(iterator->object, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

    WebCore::FrameTree* tree = smartData->frame->tree(); // check if it's still valid
    EINA_SAFETY_ON_NULL_RETURN_VAL(tree, false);

    if (iterator->currentIndex < tree->childCount()) {
        *data = EWKPrivate::kitFrame(tree->child(iterator->currentIndex++));
        return true;
    }

    return false;
}

static Evas_Object* _ewk_frame_children_iterator_get_container(Eina_Iterator_Ewk_Frame* iterator)
{
    return iterator->object;
}

#if ENABLE(TIZEN_ORIENTATION_EVENTS)
static void _ewk_frame_feed_rotation_changed(unsigned int, sensor_event_data_t* event, void* data)
{
    EINA_SAFETY_ON_NULL_RETURN(data);
    Ewk_Frame_Smart_Data* smartData = static_cast<Ewk_Frame_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->frame);

    accelerometer_rotate_state* state = static_cast<accelerometer_rotate_state*>(event->event_data);

    int orientation;
    switch (*state) {
    case ROTATION_EVENT_0:
        orientation = 0;
        break;
    case ROTATION_EVENT_90:
        orientation = 90;
        break;
    case ROTATION_EVENT_180:
        orientation = 180;
        break;
    case ROTATION_EVENT_270:
        orientation = -90;
        break;
    }

    smartData->frame->sendOrientationChangeEvent(orientation);
}
#endif

static void _ewk_frame_smart_add(Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET(ewkFrame, smartData);

    if (!smartData) {
        smartData = static_cast<Ewk_Frame_Smart_Data*>(calloc(1, sizeof(Ewk_Frame_Smart_Data)));
        if (!smartData) {
            CRITICAL("could not allocate Ewk_Frame_Smart_Data");
            return;
        }
        evas_object_smart_data_set(ewkFrame, smartData);
    }

    smartData->self = ewkFrame;

    _parent_sc.add(ewkFrame);
    evas_object_static_clip_set(smartData->base.clipper, false);
    evas_object_move(smartData->base.clipper, 0, 0);
    evas_object_resize(smartData->base.clipper, 0, 0);

#ifdef EWK_FRAME_DEBUG
    smartData->region = evas_object_rectangle_add(smartData->base.evas);
    static int i = 0;
    switch (i) {
    case 0:
        evas_object_color_set(smartData->region, 128, 0, 0, 128);
        break;
    case 1:
        evas_object_color_set(smartData->region, 0, 128, 0, 128);
        break;
    case 2:
        evas_object_color_set(smartData->region, 0, 0, 128, 128);
        break;
    case 3:
        evas_object_color_set(smartData->region, 128, 0, 0, 128);
        break;
    case 4:
        evas_object_color_set(smartData->region, 128, 128, 0, 128);
        break;
    case 5:
        evas_object_color_set(smartData->region, 128, 0, 128, 128);
        break;
    case 6:
        evas_object_color_set(smartData->region, 0, 128, 128, 128);
        break;
    default:
        break;
    }
    i++;
    if (i > 6)
        i = 0;

    evas_object_smart_member_add(smartData->region, ewkFrame);
    evas_object_hide(smartData->region);
#endif
#if ENABLE(TIZEN_WEAK_SCROLL)
    smartData->weakScroll.dx = 0;
    smartData->weakScroll.dy = 0;
    smartData->weakScroll.enabled = false;
    smartData->weakScroll.movingViewport = true;
#endif

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH) //check
    smartData->cairoScaling = true;
#endif

#if ENABLE(TIZEN_ORIENTATION_EVENTS)
    if (!smartData->sensorItem) {
        WebCore::SensorEventProvider* sensorEventProvider =
            WebCore::SensorManager::instance()->createOrGetSensorEventProvider(ACCELEROMETER_EVENT_ROTATION_CHECK, true);
        smartData->sensorItem = new WebCore::SensorItem(sensorEventProvider, _ewk_frame_feed_rotation_changed, smartData);

        smartData->sensorItem->startUpdating();
    }
#endif
}

static void _ewk_frame_smart_del(Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET(ewkFrame, smartData);

    if (smartData) {
        if (smartData->frame) {
            WebCore::FrameLoaderClientEfl* flc = _ewk_frame_loader_efl_get(smartData->frame);
            flc->setWebFrame(0);
            smartData->frame->loader()->detachFromParent();
            smartData->frame->loader()->cancelAndClear();
            smartData->frame = 0;
        }

        eina_stringshare_del(smartData->title);
        eina_stringshare_del(smartData->uri);
        eina_stringshare_del(smartData->name);

#if ENABLE(TIZEN_ORIENTATION_EVENTS)
        smartData->sensorItem->stopUpdating();

        delete smartData->sensorItem;
#endif
    }

    _parent_sc.del(ewkFrame);
}

static void _ewk_frame_smart_resize(Evas_Object* ewkFrame, Evas_Coord width, Evas_Coord height)
{
    EWK_FRAME_SD_GET(ewkFrame, smartData);
    evas_object_resize(smartData->base.clipper, width, height);

#ifdef EWK_FRAME_DEBUG
    evas_object_resize(smartData->region, width, height);
    Evas_Coord x, y;
    evas_object_geometry_get(smartData->region, &x, &y, &width, &height);
    INF("region=%p, visible=%d, geo=%d,%d + %dx%d",
        smartData->region, evas_object_visible_get(smartData->region), x, y, width, height);
    _ewk_frame_debug(ewkFrame);
#endif
}

static void _ewk_frame_smart_set(Evas_Smart_Class* api)
{
    evas_object_smart_clipped_smart_set(api);
    api->add = _ewk_frame_smart_add;
    api->del = _ewk_frame_smart_del;
    api->resize = _ewk_frame_smart_resize;
}

static inline Evas_Smart* _ewk_frame_smart_class_new(void)
{
#if ENABLE(TIZEN_SMART_CLASS_TYPE_STR)
    static Evas_Smart_Class smartClass = EVAS_SMART_CLASS_INIT_VERSION;
    const char *name = eina_stringshare_add("EWK_Frame");
    smartClass.name = name;
#else
    static Evas_Smart_Class smartClass = EVAS_SMART_CLASS_INIT_NAME_VERSION(EWK_FRAME_TYPE_STR);
#endif
    static Evas_Smart* smart = 0;

    if (EINA_UNLIKELY(!smart)) {
        evas_object_smart_clipped_smart_set(&_parent_sc);
        _ewk_frame_smart_set(&smartClass);
        smart = evas_smart_class_new(&smartClass);
    }

    return smart;
}

Evas_Object* ewk_frame_view_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    return smartData->view;
}

Eina_Iterator* ewk_frame_children_iterator_new(Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    Eina_Iterator_Ewk_Frame* iterator = static_cast<Eina_Iterator_Ewk_Frame*>
                                  (calloc(1, sizeof(Eina_Iterator_Ewk_Frame)));
    if (!iterator)
        return 0;

    EINA_MAGIC_SET(&iterator->base, EINA_MAGIC_ITERATOR);
    iterator->base.next = FUNC_ITERATOR_NEXT(_ewk_frame_children_iterator_next);
    iterator->base.get_container = FUNC_ITERATOR_GET_CONTAINER(_ewk_frame_children_iterator_get_container);
    iterator->base.free = FUNC_ITERATOR_FREE(free);
    iterator->object = ewkFrame;
    iterator->currentIndex = 0;
    return &iterator->base;
}

Evas_Object* ewk_frame_child_find(Evas_Object* ewkFrame, const char* name)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(name, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, 0);
    WTF::String frameName = WTF::String::fromUTF8(name);
    return EWKPrivate::kitFrame(smartData->frame->tree()->find(WTF::AtomicString(frameName)));
}

Eina_Bool ewk_frame_uri_set(Evas_Object* ewkFrame, const char* uri)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
#if ENABLE(TIZEN_CERTIFICATE_HANDLING)
    eina_stringshare_replace(&smartData->uri, uri);
#endif
#if ENABLE(TIZEN_ERROR_PAGE_RETRY)
    if (!smartData->uri || !smartData->onRetry) {
        smartData->retryCount = 3;    
        smartData->onRetry = false;
    }
#endif
    String location = WTF::String::fromUTF8(uri);
    if (location.isEmpty()) location = WTF::String(uri);
    WebCore::KURL kurl(WebCore::KURL(), location);
    WebCore::ResourceRequest req(kurl);
    WebCore::FrameLoader* loader = smartData->frame->loader();
    loader->load(req, false);
    return true;
}

const char* ewk_frame_uri_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    return smartData->uri;
}

const char* ewk_frame_title_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    return smartData->title;
}

const char* ewk_frame_name_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    if (!smartData->frame) {
        ERR("could not get name of uninitialized frame.");
        return 0;
    }

    const WTF::String frameName = smartData->frame->tree()->uniqueName();

    if ((smartData->name) && (smartData->name == frameName))
        return smartData->name;

    eina_stringshare_replace_length(&(smartData->name), frameName.utf8().data(), frameName.length());

    return smartData->name;
}

Eina_Bool ewk_frame_contents_size_get(const Evas_Object* ewkFrame, Evas_Coord* width, Evas_Coord* height)
{
    if (width)
        *width = 0;
    if (height)
        *height = 0;
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    if (!smartData->frame || !smartData->frame->view())
        return false;
    if (width)
        *width = smartData->frame->view()->contentsWidth();
    if (height)
        *height = smartData->frame->view()->contentsHeight();
    return true;
}

static Eina_Bool _ewk_frame_contents_set_internal(Ewk_Frame_Smart_Data* smartData, const char* contents, size_t contentsSize, const char* mimeType, const char* encoding, const char* baseUri, const char* unreachableUri)
{
    size_t length = strlen(contents);
    if (contentsSize < 1 || contentsSize > length)
        contentsSize = length;
    if (!mimeType)
        mimeType = "text/html";
    if (!encoding)
        encoding = "UTF-8";
    if (!baseUri)
        baseUri = "about:blank";

    WebCore::KURL baseKURL(WebCore::KURL(), WTF::String::fromUTF8(baseUri));
    WebCore::KURL unreachableKURL;
    if (unreachableUri)
        unreachableKURL = WebCore::KURL(WebCore::KURL(), WTF::String::fromUTF8(unreachableUri));
    else
        unreachableKURL = WebCore::KURL();

    WTF::RefPtr<WebCore::SharedBuffer> buffer = WebCore::SharedBuffer::create(contents, contentsSize);
    WebCore::SubstituteData substituteData
        (buffer.release(),
        WTF::String::fromUTF8(mimeType),
        WTF::String::fromUTF8(encoding),
        baseKURL, unreachableKURL);
    WebCore::ResourceRequest request(baseKURL);

    smartData->frame->loader()->load(request, substituteData, false);
    return true;
}

Eina_Bool ewk_frame_contents_set(Evas_Object* ewkFrame, const char* contents, size_t contentsSize, const char* mimeType, const char* encoding, const char* baseUri)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(contents, false);
    return _ewk_frame_contents_set_internal
               (smartData, contents, contentsSize, mimeType, encoding, baseUri, 0);
}

Eina_Bool ewk_frame_contents_alternate_set(Evas_Object* ewkFrame, const char* contents, size_t contentsSize, const char* mimeType, const char* encoding, const char* baseUri, const char* unreachableUri)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(contents, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(unreachableUri, false);
    return _ewk_frame_contents_set_internal
               (smartData, contents, contentsSize, mimeType, encoding, baseUri,
               unreachableUri);
}

char* ewk_frame_script_execute(Evas_Object* ewkFrame, const char* script)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(script, 0);

    WTF::String resultString;
    JSC::JSValue result = smartData->frame->script()->executeScript(WTF::String::fromUTF8(script), true).jsValue();

    if (!smartData->frame) // In case the script removed our frame from the page.
        return 0;

#if ENABLE(TIZEN_RETURN_OBJECT_RESULT_FROM_EXECUTE_SCRIPT)
    if (!result)
#else
    if (!result || (!result.isBoolean() && !result.isString() && !result.isNumber()))
#endif
        return 0;

    JSC::JSLock lock(JSC::SilenceAssertionsOnly);
    resultString = WebCore::ustringToString(result.toString(smartData->frame->script()->globalObject(WebCore::mainThreadNormalWorld())->globalExec()));
    return strdup(resultString.utf8().data());
}

Eina_Bool ewk_frame_editable_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    return smartData->editable;
}

Eina_Bool ewk_frame_editable_set(Evas_Object* ewkFrame, Eina_Bool editable)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    editable = !!editable;
    if (smartData->editable == editable)
        return true;
    if (editable)
        smartData->frame->editor()->applyEditingStyleToBodyElement();
    return true;
}

char* ewk_frame_selection_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, 0);
    WTF::CString s = smartData->frame->editor()->selectedText().utf8();
    if (s.isNull())
        return 0;
    return strdup(s.data());
}

#if ENABLE(TIZEN_SELECT_TEXT_FROM_RECTANGLE)
static inline Eina_Bool _ewk_frame_editor_command(Ewk_Frame_Smart_Data* smartData, const char* command)
{
    return smartData->frame->editor()->command(WTF::String::fromUTF8(command)).execute();
}
#endif

/**
 * Unselects whatever was selected.
 *
 * @return @c true if operation was executed, @c false otherwise.
 */
#if ENABLE(TIZEN_SELECT_TEXT_FROM_RECTANGLE)
Eina_Bool ewk_frame_select_none(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    return _ewk_frame_editor_command(smartData, "Unselect");
}
#endif

/**
 * Selects everything.
 *
 * @return @c true if operation was executed, @c false otherwise.
 */
#if ENABLE(TIZEN_SELECT_TEXT_FROM_RECTANGLE)
Eina_Bool ewk_frame_select_all(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    return _ewk_frame_editor_command(smartData, "SelectAll");
}
#endif

/**
 * Get the copy of the selection text.
 *
 * @param ewkFrame frame object to get selection text.
 * @param x1 leftmost coordinate of selection rectangle.
 * @param y1 upper coordinate of selection rectangle.
 * @param x2 rightmost coordinate of selection rectangle.
 * @param y2 bottom coordinate of selection rectangle.
 *
 * @return newly allocated string or @c NULL if nothing is selected or failure.
 */

char* ewk_frame_select_text(const Evas_Object*ewkFrame, int x1, int y1, int x2, int y2)
{
#if ENABLE(TIZEN_SELECT_TEXT_FROM_RECTANGLE)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

    WebCore::FrameSelection* fs = smartData->frame->selection();

    int centerX = (x2 + x1) / 2;
    int centerY = (y2 + y1) / 2;

    WebCore::IntPoint tmpPoint = smartData->frame->view()->contentsToWindow(WebCore::IntPoint(centerX, centerY));
    centerX = tmpPoint.x();
    centerY = tmpPoint.y();

    unsigned topPadding = (y2 - y1) / 2;
    unsigned rightPadding = (x2 - x1) / 2;
    unsigned bottomPadding = topPadding;
    unsigned leftPadding = rightPadding;

    WTF::PassRefPtr<WebCore::NodeList> nodes = smartData->frame->document()->nodesFromRect(centerX , centerY , topPadding, rightPadding, bottomPadding, leftPadding, true);

    WebCore::IntRect selectionRectangle(x1, y1, x2 - x1, y2 - y1);

    WebCore::Node* firstTextNode = 0;
    WebCore::Node* lastTextNode = 0;
    // find the last text node amongst all nodes from rect
    for (unsigned i = 0; nodes && i < nodes->length(); ++i) {
        if (nodes->item(i)->nodeType() == WebCore::Node::TEXT_NODE) {
            if (!lastTextNode) {
                WebCore::Node* tmpNode = nodes->item(i);

                if (selectionRectangle.intersects(tmpNode->getRect())) {
                    lastTextNode = nodes->item(i);
                    break;
                }
            }
        }
    }
    if (!lastTextNode)
        return 0;

    // find the first text node amongst all nodes from rect
    for (int i = nodes->length() - 1; nodes && i >= 0; --i) {
        if (nodes->item(i)->nodeType() == WebCore::Node::TEXT_NODE) {
            if (!firstTextNode) {
                WebCore::Node* tmpNode = nodes->item(i);

                if (selectionRectangle.intersects(tmpNode->getRect())) {
                    firstTextNode = nodes->item(i);
                    break;
                }
            }
        }
    }
    if (!firstTextNode)
        return 0;

    // find visable position for [top, left] vertex inside first text node
    WebCore::IntPoint p1(x1, y1);

    WebCore::RenderText* firstNodeRender = (WebCore::RenderText*)firstTextNode->renderer();
    if (!firstNodeRender)
        EINA_SAFETY_ON_TRUE_RETURN_VAL(1, 0);

    WebCore::VisiblePosition position1(firstNodeRender->positionForAbsolutePoint(p1, true));

    // find visable position for [bottom, right] vertex inside last text node
    WebCore::IntPoint p2(x2, y2);

    WebCore::RenderText* lastNodeRender = (WebCore::RenderText*)lastTextNode->renderer();
    if (!lastNodeRender)
        EINA_SAFETY_ON_TRUE_RETURN_VAL(1, 0);

    WebCore::VisiblePosition position2(lastNodeRender->positionForAbsolutePoint(p2, false));

    // select all and then move selection boundaries to proper positions
    ewk_frame_select_all(ewkFrame);

    fs->setBase(position2, WebCore::NotUserTriggered);
    fs->setExtent(position1, WebCore::NotUserTriggered);

    char* text = ewk_frame_selection_get(ewkFrame);

    ewk_frame_select_none(ewkFrame);

    return text;
#else
    LOG_ERROR("TIZEN_SELECT_TEXT_FROM_RECTANGLE macro is disabled.\n");
    return 0;

#endif
}

Eina_Bool ewk_frame_text_search(const Evas_Object* ewkFrame, const char* text, Eina_Bool caseSensitive, Eina_Bool forward, Eina_Bool wrap)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(text, false);

    return smartData->frame->editor()->findString(WTF::String::fromUTF8(text), forward, caseSensitive, wrap, true);
}

unsigned int ewk_frame_text_matches_mark(Evas_Object* ewkFrame, const char* string, Eina_Bool caseSensitive, Eina_Bool highlight, unsigned int limit)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(string, 0);

    smartData->frame->editor()->setMarkedTextMatchesAreHighlighted(highlight);
    return smartData->frame->editor()->countMatchesForText(WTF::String::fromUTF8(string), caseSensitive, limit, true);
}

Eina_Bool ewk_frame_text_matches_unmark_all(Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

    smartData->frame->document()->markers()->removeMarkers(WebCore::DocumentMarker::TextMatch);
    return true;
}

Eina_Bool ewk_frame_text_matches_highlight_set(Evas_Object* ewkFrame, Eina_Bool highlight)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    smartData->frame->editor()->setMarkedTextMatchesAreHighlighted(highlight);
    return true;
}

Eina_Bool ewk_frame_text_matches_highlight_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    return smartData->frame->editor()->markedTextMatchesAreHighlighted();
}

/**
 * Comparison function used by ewk_frame_text_matches_nth_pos_get
 */
static Eina_Bool _ewk_frame_rect_cmp_less_than(const WebCore::IntRect& begin, const WebCore::IntRect& end)
{
    return (begin.y() < end.y() || (begin.y() == end.y() && begin.x() < end.x()));
}

/**
 * Predicate used by ewk_frame_text_matches_nth_pos_get
 */
static Eina_Bool _ewk_frame_rect_is_negative_value(const WebCore::IntRect& rect)
{
    return (rect.x() < 0 || rect.y() < 0);
}

Eina_Bool ewk_frame_text_matches_nth_pos_get(const Evas_Object* ewkFrame, size_t number, int* x, int* y)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

    Vector<WebCore::IntRect> intRects = smartData->frame->document()->markers()->renderedRectsForMarkers(WebCore::DocumentMarker::TextMatch);

    /* remove useless values */
    std::remove_if(intRects.begin(), intRects.end(), _ewk_frame_rect_is_negative_value);

    if (intRects.isEmpty() || number > intRects.size())
        return false;

    std::sort(intRects.begin(), intRects.end(), _ewk_frame_rect_cmp_less_than);

    if (x)
        *x = intRects[number - 1].x();
    if (y)
        *y = intRects[number - 1].y();
    return true;
}

Eina_Bool ewk_frame_stop(Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    smartData->frame->loader()->stopAllLoaders();
    return true;
}

Eina_Bool ewk_frame_reload(Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    smartData->frame->loader()->reload();
    return true;
}

Eina_Bool ewk_frame_reload_full(Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    smartData->frame->loader()->reload(true);
    return true;
}

Eina_Bool ewk_frame_back(Evas_Object* ewkFrame)
{
    return ewk_frame_navigate(ewkFrame, -1);
}

Eina_Bool ewk_frame_forward(Evas_Object* ewkFrame)
{
    return ewk_frame_navigate(ewkFrame, 1);
}

Eina_Bool ewk_frame_load_in_progress(Evas_Object* ewkFrame)
{
#if ENABLE(TIZEN_LOADING_STATE_CHECK)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    if (smartData->frame->loader()->isLoading())
        return true;
    else
        return false;
#else
    LOG_ERROR("TIZEN_LOADING_STATE_CHECK is disabled. \n");
    return false;
#endif
}

Eina_Bool ewk_frame_navigate(Evas_Object* ewkFrame, int steps)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    WebCore::Page* page = smartData->frame->page();
    if (!page->canGoBackOrForward(steps))
        return false;
    page->goBackOrForward(steps);
    return true;
}

Eina_Bool ewk_frame_back_possible(Evas_Object* ewkFrame)
{
    return ewk_frame_navigate_possible(ewkFrame, -1);
}

Eina_Bool ewk_frame_forward_possible(Evas_Object* ewkFrame)
{
    return ewk_frame_navigate_possible(ewkFrame, 1);
}

Eina_Bool ewk_frame_navigate_possible(Evas_Object* ewkFrame, int steps)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    WebCore::Page* page = smartData->frame->page();
    return page->canGoBackOrForward(steps);
}

float ewk_frame_page_zoom_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, -1.0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, -1.0);
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->view(), -1.0);
    if (smartData->cairoScaling)
        return smartData->frame->view()->scaleFactor();
#endif
    return smartData->frame->pageZoomFactor();
}

Eina_Bool ewk_frame_page_zoom_set(Evas_Object* ewkFrame, float pageZoomFactor)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING)
    WebCore::FrameView* view = smartData->frame->view();
    view->clearDelayedUpdateRegions();
#endif
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->view(), EINA_FALSE);
    if (smartData->cairoScaling)
        smartData->frame->view()->setScaleFactor(pageZoomFactor);
    else
        smartData->frame->setPageZoomFactor(pageZoomFactor);
#else
    smartData->frame->setPageZoomFactor(pageZoomFactor);
#endif
    return true;
}

float ewk_frame_text_zoom_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, -1.0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, -1.0);
    return smartData->frame->textZoomFactor();
}

Eina_Bool ewk_frame_text_zoom_set(Evas_Object* ewkFrame, float textZoomFactor)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    smartData->frame->setTextZoomFactor(textZoomFactor);
    return true;
}

Eina_Bool ewk_frame_zoom_cairo_scaling_get(const Evas_Object* ewkFrame)
{
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, EINA_FALSE);
    return smartData->cairoScaling;
#else
    return false;
#endif
}

Eina_Bool ewk_frame_zoom_cairo_scaling_set(Evas_Object* ewkFrame, Eina_Bool setting)
{
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, EINA_FALSE);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, EINA_FALSE);
    setting = !!setting;
    if (smartData->cairoScaling == setting)
        return true;

    smartData->cairoScaling = setting;
    return true;
#else
    return false;
#endif
}

#if ENABLE(TIZEN_HIT_TEST)
static void _ewk_frame_hash_data_free_cb(void *data)
{
    EINA_SAFETY_ON_NULL_RETURN(data);
    free(data);
}
#endif

void ewk_frame_hit_test_free(Ewk_Hit_Test* hitTest)
{
    EINA_SAFETY_ON_NULL_RETURN(hitTest);
    eina_stringshare_del(hitTest->title);
    eina_stringshare_del(hitTest->alternate_text);
    eina_stringshare_del(hitTest->link.text);
    eina_stringshare_del(hitTest->link.url);
    eina_stringshare_del(hitTest->link.title);
    eina_stringshare_del(hitTest->image_uri);
    eina_stringshare_del(hitTest->media_uri);
#if ENABLE(TIZEN_HIT_TEST)
    eina_hash_free(hitTest->attr_hash);
    if (hitTest->image_buffer) {
        free(hitTest->image_buffer);
        hitTest->image_buffer = 0;
        hitTest->image_buffer_length = 0;
    }
    eina_stringshare_del(hitTest->image_filename_extension);
    eina_stringshare_del(hitTest->tag_name);
    eina_stringshare_del(hitTest->node_value);
#endif
    free(hitTest);
}

Ewk_Hit_Test* ewk_frame_hit_test_new(const Evas_Object* ewkFrame, int x, int y)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, 0);

    WebCore::FrameView* view = smartData->frame->view();
    EINA_SAFETY_ON_NULL_RETURN_VAL(view, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->contentRenderer(), 0);

#if ENABLE(TIZEN_SMART_FOCUSING_FOR_HIT_TEST)
    Evas_Coord scrollX, scrollY;
    ewk_frame_scroll_pos_get(ewkFrame, &scrollX, &scrollY);
#endif

    if (ewk_frame_zoom_cairo_scaling_get(ewkFrame)) {
        float zoom = ewk_frame_page_zoom_get(ewkFrame);
        x = float(x) / zoom;
        y = float(y) / zoom;
#if ENABLE(TIZEN_SMART_FOCUSING_FOR_HIT_TEST)
        scrollX = float(scrollX) / zoom;
        scrollY = float(scrollY) / zoom;
#endif
    }

#if ENABLE(TIZEN_SMART_FOCUSING_FOR_HIT_TEST)
    WebCore::CSmartFocus smartFocus(smartData->frame->view());
    WebCore::IntPoint smartPoint = smartFocus.getSmartTouchLocation(WebCore::IntPoint(x - scrollX, y - scrollY));
    // Modify the given coordinates to the smart point.
    x = smartPoint.x() + scrollX;
    y = smartPoint.y() + scrollY;
#endif

    WebCore::HitTestResult result = smartData->frame->eventHandler()->hitTestResultAtPoint
#if ENABLE(TIZEN_HIT_TEST)
                                        // SLP webview passes contents based pos (x, y),
                                        // therefore we don't need to call windowToContents()
                                        (WebCore::IntPoint(x, y),
#else
                                        (view->windowToContents(WebCore::IntPoint(x, y)),
#endif
                                        /*allowShadowContent*/ false, /*ignoreClipping*/ true);

    if (result.scrollbar())
        return 0;
    if (!result.innerNode())
        return 0;

    Ewk_Hit_Test* hitTest = static_cast<Ewk_Hit_Test*>(calloc(1, sizeof(Ewk_Hit_Test)));
    if (!hitTest) {
        CRITICAL("Could not allocate memory for hit test.");
        return 0;
    }

    hitTest->x = result.point().x();
    hitTest->y = result.point().y();
#if ENABLE(TIZEN_SUPPORT_INNERFRAME_FOR_HIT_TEST)
    WebCore::Node* innerNode = result.innerNode();
    if (innerNode) {
        hitTest->bounding_box.x = innerNode->getRect().x();
        hitTest->bounding_box.y = innerNode->getRect().y();
        hitTest->bounding_box.w = innerNode->getRect().width();
        hitTest->bounding_box.h = innerNode->getRect().height();

        // add for inner frame
        WebCore::Frame* innerFrame = result.innerNode()->document()->frame();
        while (innerFrame && innerFrame != smartData->frame) {
            WebCore::Node* owner = innerFrame->ownerElement();
            if (owner) {
                hitTest->bounding_box.x += owner->getRect().x();
                hitTest->bounding_box.y += owner->getRect().y();
                innerFrame = owner->document()->frame();
            } else
                break;
        }

        // scale bounding_box if cairo scaling
        if (ewk_frame_zoom_cairo_scaling_get(ewkFrame)) {
            float zoom = ewk_frame_page_zoom_get(ewkFrame);
            hitTest->bounding_box.x *= zoom;
            hitTest->bounding_box.y *= zoom;
            hitTest->bounding_box.w *= zoom;
            hitTest->bounding_box.h *= zoom;
        }
    } else {
        hitTest->bounding_box.x = 0;
        hitTest->bounding_box.y = 0;
        hitTest->bounding_box.w = 0;
        hitTest->bounding_box.h = 0;
    }
#else
    hitTest->bounding_box.x = 0;
    hitTest->bounding_box.y = 0;
    hitTest->bounding_box.w = 0;
    hitTest->bounding_box.h = 0;
#endif // TIZEN_SUPPORT_INNERFRAME_FOR_HIT_TEST)

    WebCore::TextDirection direction;
    hitTest->title = eina_stringshare_add(result.title(direction).utf8().data());
    hitTest->alternate_text = eina_stringshare_add(result.altDisplayString().utf8().data());
    if (result.innerNonSharedNode() && result.innerNonSharedNode()->document()
        && result.innerNonSharedNode()->document()->frame())
        hitTest->frame = EWKPrivate::kitFrame(result.innerNonSharedNode()->document()->frame());

    hitTest->link.text = eina_stringshare_add(result.textContent().utf8().data());
    hitTest->link.url = eina_stringshare_add(result.absoluteLinkURL().string().utf8().data());
    hitTest->link.title = eina_stringshare_add(result.titleDisplayString().utf8().data());
    hitTest->link.target_frame = EWKPrivate::kitFrame(result.targetFrame());

    hitTest->image_uri = eina_stringshare_add(result.absoluteImageURL().string().utf8().data());
    hitTest->media_uri = eina_stringshare_add(result.absoluteMediaURL().string().utf8().data());

    int context = EWK_HIT_TEST_RESULT_CONTEXT_DOCUMENT;

    if (!result.absoluteLinkURL().isEmpty())
        context |= EWK_HIT_TEST_RESULT_CONTEXT_LINK;
    if (!result.absoluteImageURL().isEmpty())
        context |= EWK_HIT_TEST_RESULT_CONTEXT_IMAGE;
    if (!result.absoluteMediaURL().isEmpty())
        context |= EWK_HIT_TEST_RESULT_CONTEXT_MEDIA;
    if (result.isSelected())
        context |= EWK_HIT_TEST_RESULT_CONTEXT_SELECTION;
    if (result.isContentEditable())
        context |= EWK_HIT_TEST_RESULT_CONTEXT_EDITABLE;

#if ENABLE(TIZEN_HIT_TEST)
    if (result.innerNonSharedNode() && result.innerNonSharedNode()->isTextNode())
        context |= EWK_HIT_TEST_RESULT_CONTEXT_TEXT;
#endif

#if ENABLE(TIZEN_SUPPORT_PLUGINS)
    WebCore::Node* node = result.innerNonSharedNode();
    WebCore::Element* element = 0;
    if (node && node->isElementNode())
        element = static_cast<WebCore::Element*>(node);

    if (element && (element->hasTagName(WebCore::HTMLNames::objectTag) || element->hasTagName(WebCore::HTMLNames::embedTag))) {
        WebCore::HTMLPlugInElement* pluginElement = static_cast<WebCore::HTMLPlugInElement*>(element);
        WebCore::Widget* widget  = pluginElement->pluginWidget();
        if (widget && widget->isPluginView()) {
            WebCore::PluginView* pluginView = static_cast<WebCore::PluginView*>(widget);
            if (pluginView && pluginView->isPluginStarted()) {
                context |= EWK_HIT_TEST_RESULT_CONTENT_PLUGIN;
#if ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS)
                if (WebCore::PluginView::isPluginHandlingEvents() && pluginView == WebCore::PluginView::currentPluginHandlingEvents())
                    // it means that this plugin was previously tapped, and this plugin is handling events
                    context |= EWK_HIT_TEST_RESULT_CONTENT_PLUGIN_SELECTED;
#endif
            }
        }
    }
#endif

    hitTest->context = static_cast<Ewk_Hit_Test_Result_Context>(context);

#if ENABLE(TIZEN_HIT_TEST)
    hitTest->attr_hash = eina_hash_string_superfast_new(_ewk_frame_hash_data_free_cb);
    WebCore::NamedNodeMap* namedNodeMap = 0;

    if ((context & EWK_HIT_TEST_RESULT_CONTEXT_TEXT) && result.innerNonSharedNode()->parentNode()) {
        // if hittest inner node is Text node, fill attr_hash with parent node's attributes.
        namedNodeMap = result.innerNonSharedNode()->parentNode()->attributes();
    } else
        namedNodeMap = result.innerNonSharedNode()->attributes();

    if (namedNodeMap) {
        for (size_t loopIndex = 0; loopIndex < namedNodeMap->length(); loopIndex++) {
            WebCore::Attribute* attribute = namedNodeMap->attributeItem(loopIndex);
            String hashKey = attribute->name().toString();
            String hashValue = attribute->value();
            eina_hash_add(hitTest->attr_hash, hashKey.utf8().data(), strdup(hashValue.utf8().data()));
        }
    }

    hitTest->image_buffer = 0;
    hitTest->image_buffer_length = 0;
    hitTest->image_filename_extension = 0;
    if (hitTest->context & EWK_HIT_TEST_RESULT_CONTEXT_IMAGE) {
        WebCore::Image* hitImage = result.image();
        if (hitImage && hitImage->data()) {
            unsigned int imageBufferSize = hitImage->data()->size();
            if (imageBufferSize > 0) {
                hitTest->image_buffer = calloc(1, imageBufferSize + 1);
                if (hitTest->image_buffer) {
                    memcpy(hitTest->image_buffer, (void*)hitImage->data()->data(), imageBufferSize);
                    hitTest->image_buffer_length = imageBufferSize;
                    hitTest->image_filename_extension = eina_stringshare_add(hitImage->filenameExtension().utf8().data());
                }
            }
        }
    }

    WebCore::Node* hitNode = result.innerNonSharedNode();

    hitTest->node_value = 0;
    if (hitNode) {
        String nodeValue = hitNode->nodeValue();
        if (!nodeValue.isEmpty())
            hitTest->node_value = eina_stringshare_add(nodeValue.utf8().data());
    }

    WebCore::Element* hitElement = 0;
    if ((context & EWK_HIT_TEST_RESULT_CONTEXT_TEXT) && result.innerNonSharedNode()->parentNode()) {
        // if hittest inner node is Text node, fill node_value & tag_name with parent node's info.
        hitNode = result.innerNonSharedNode()->parentNode();
    }

    if (hitNode && hitNode->isElementNode())
        hitElement = static_cast<WebCore::Element*>(hitNode);

    if (hitElement && !hitElement->tagName().isEmpty())
        hitTest->tag_name = eina_stringshare_add(hitElement->tagName().utf8().data());
    else
        hitTest->tag_name = 0;
#endif

    return hitTest;
}

Eina_Bool
ewk_frame_scroll_add(Evas_Object* ewkFrame, int deltaX, int deltaY)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->view(), false);
#if ENABLE(TIZEN_WEAK_SCROLL)
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->view, false);
    if (ewk_frame_weak_scroll_enabled_get(ewkFrame))
    {
        int vw, vh, sx, sy, sdx, sdy, fw, fh;
        ewk_frame_visible_content_geometry_get(ewkFrame, false, 0, 0, &vw, &vh);
        ewk_frame_scroll_pos_get(ewkFrame, &sx, &sy);
        ewk_frame_contents_size_get(ewkFrame, &fw, &fh);
        float zoom = 1.0f;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        if (ewk_frame_zoom_cairo_scaling_get(ewkFrame))
            zoom = ewk_frame_page_zoom_get(ewkFrame);
#endif

        if (sx + deltaX < 0)
            // Reached left bound.
            sdx = -sx;
        else if (deltaX > fw * zoom - sx - vw * zoom)
            // Reached right bound.
            sdx = fw * zoom - sx - vw * zoom;
        else
            sdx = deltaX;

        if (sy + deltaY < 0)
            // Reached top bound.
            sdy = -sy;
        else if (deltaY > fh * zoom - sy - vh * zoom)
            // Reached bottom bound.
            sdy = fh * zoom - sy - vh * zoom;
        else
            sdy = deltaY;

        smartData->weakScroll.dx += sdx;
        smartData->weakScroll.dy += sdy;

        if (sdx || sdy)
            ewk_view_scroll(smartData->view, -sdx, -sdy, 0, 0, vw, vh, 0, 0, vw, vh);

        return true;
    }
#endif

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL)
    bool verticalScroll = false, horizontalScroll = false;
    WebCore::ScrollDirection direction;
    WebCore::ScrollGranularity granularity = WebCore::ScrollByPixel;
    float multiplier = 0;

    // vertical scroll
    if (deltaY) {
        direction = deltaY < 0 ? WebCore::ScrollUp : WebCore::ScrollDown;
        multiplier = deltaY < 0 ? -deltaY : deltaY;
        horizontalScroll = smartData->frame->eventHandler()->scrollOverflowWithMultiplier(direction, granularity, multiplier);
    }

    // horizontal scroll
    if (deltaX) {
        direction = deltaX < 0 ? WebCore::ScrollLeft : WebCore::ScrollRight;
        multiplier = deltaX < 0 ? -deltaX : deltaX;
        verticalScroll = smartData->frame->eventHandler()->scrollOverflowWithMultiplier(direction, granularity, multiplier);
    }

    if (verticalScroll || horizontalScroll)
        return true;
#endif

    WebCore::IntPoint oldPosition = smartData->frame->view()->scrollPosition();
    smartData->frame->view()->scrollBy(WebCore::IntSize(deltaX, deltaY));
    WebCore::IntPoint newPosition = smartData->frame->view()->scrollPosition();
    if (oldPosition == newPosition)
        return false;

    return true;
}

Eina_Bool
ewk_frame_onscroll_event_generate(Evas_Object* ewkFrame)
{
#if ENABLE(TIZEN_ONSCROLL_EVENT_SUPPRESSION)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->view(), false);

    smartData->frame->eventHandler()->sendScrollEvent();

    return true;
#else
    LOG_ERROR("TIZEN_ONSCROLL_EVENT_SUPPRESSION is disabled. \n");
    return false;
#endif
}

Eina_Bool
ewk_frame_scroll_set(Evas_Object* ewkFrame, int x, int y)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->view(), false);
#if ENABLE(TIZEN_WEAK_SCROLL)
    smartData->weakScroll.dx = 0;
    smartData->weakScroll.dy = 0;
#endif
    smartData->frame->view()->setScrollPosition(WebCore::IntPoint(x, y));
    return true;
}

Eina_Bool ewk_frame_weak_scroll_enabled_get(const Evas_Object* ewkFrame)
{
#if ENABLE(TIZEN_WEAK_SCROLL)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    return smartData->weakScroll.enabled;
#else
    return false;
#endif
}

Eina_Bool ewk_frame_weak_scroll_enabled_set(Evas_Object* ewkFrame, Eina_Bool setting)
{
#if ENABLE(TIZEN_WEAK_SCROLL)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    setting = !!setting;
    if (smartData->weakScroll.enabled == setting)
        return true;

    if (!setting)
    {
        // We have just finished weak scrolling so we have to pass scrolls requests
        // that were missed during weak scrolling. We need to avoid moving viewport in this case.
        smartData->weakScroll.movingViewport = false;
        smartData->frame->view()->scrollBy(WebCore::IntSize(smartData->weakScroll.dx, smartData->weakScroll.dy));
    }

    smartData->weakScroll.movingViewport = true;
    smartData->weakScroll.dx = 0;
    smartData->weakScroll.dy = 0;
    smartData->weakScroll.enabled = setting;

    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_frame_weak_scroll_moving_viewport_get(Evas_Object* ewkFrame)
{
#if ENABLE(TIZEN_WEAK_SCROLL)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    return smartData->weakScroll.movingViewport;
#else
    return true;
#endif
}

Eina_Bool
ewk_frame_scroll_size_get(const Evas_Object* ewkFrame, int* width, int* height)
{
    if (width)
        *width = 0;
    if (height)
        *height = 0;
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->view(), false);
    WebCore::IntPoint point = smartData->frame->view()->maximumScrollPosition();
    if (width)
        *width = point.x();
    if (height)
        *height = point.y();
    return true;
}

Eina_Bool
ewk_frame_scroll_pos_get(const Evas_Object* ewkFrame, int* x, int* y)
{
    if (x)
        *x = 0;
    if (y)
        *y = 0;
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->view(), false);
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    WebCore::IntPoint pos = smartData->frame->view()->visibleContentRect(false, false).location();
#else
    WebCore::IntPoint pos = smartData->frame->view()->scrollPosition();
#endif
    if (x)
        *x = pos.x();
    if (y)
        *y = pos.y();
#if ENABLE(TIZEN_WEAK_SCROLL)
    if (ewk_frame_weak_scroll_enabled_get(ewkFrame))
    {
        if (x)
            *x += smartData->weakScroll.dx;
        if (y)
            *y += smartData->weakScroll.dy;
    }
#endif
    return true;
}

Eina_Bool
ewk_frame_scroll_scaled_pos_get(const Evas_Object* ewkFrame, int* x, int* y)
{
#if ENABLE(TIZEN_SCROLL_SCALED_POS_GET)
    if (!ewk_frame_scroll_pos_get(ewkFrame, x, y))
        return false;

    float zoom = ewk_frame_page_zoom_get(ewkFrame);

    if (x)
        *x *= zoom;
    if (y)
        *y *= zoom;

    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_frame_visible_content_geometry_get(const Evas_Object* ewkFrame, Eina_Bool includeScrollbars, int* x, int* y, int* width, int* height)
{
    if (x)
        *x = 0;
    if (y)
        *y = 0;
    if (width)
        *width = 0;
    if (height)
        *height = 0;
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->view(), false);
    WebCore::IntRect rect = smartData->frame->view()->visibleContentRect(includeScrollbars);
    if (x)
        *x = rect.x();
    if (y)
        *y = rect.y();
    if (width)
        *width = rect.width();
    if (height)
        *height = rect.height();
    return true;
}

/**
 * Get the current frame visible content geometry without considering the
 * current scale level.
 *
 * @param ewkFrame frame object to query visible content geometry.
 * @param include_scrollbars whenever to include scrollbars size.
 * @param x horizontal position. May be @c NULL.
 * @param y vertical position. May be @c NULL.
 * @param width width. May be @c NULL.
 * @param height height. May be @c NULL.
 *
 * @return @c true if possible, @c false otherwise and
 *         values are zeroed.
 */
Eina_Bool ewk_frame_visible_content_geometry_unscaled_get(const Evas_Object* ewkFrame, Eina_Bool include_scrollbars, int* x, int* y, int* width, int* height)
{
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (x)
        *x = 0;
    if (y)
        *y = 0;
    if (width)
        *width = 0;
    if (height)
        *height = 0;
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->view(), false);
    WebCore::IntRect rect = smartData->frame->view()->visibleContentRect(include_scrollbars, false);
    if (x)
        *x = rect.x();
    if (y)
        *y = rect.y();
    if (width)
        *width = rect.width();
    if (height)
        *height = rect.height();
    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_frame_paint_full_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->view(), false);
    return smartData->frame->view()->paintsEntireContents();
}

void ewk_frame_paint_full_set(Evas_Object* ewkFrame, Eina_Bool flag)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->frame);
    EINA_SAFETY_ON_NULL_RETURN(smartData->frame->view());
    smartData->frame->view()->setPaintsEntireContents(flag);
}

Eina_Bool ewk_frame_feed_focus_in(Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    WebCore::FocusController* c = smartData->frame->page()->focusController();
    c->setFocusedFrame(smartData->frame);

    c->setActive(true);
    c->setFocused(true);
    return true;
}

Eina_Bool ewk_frame_feed_focus_out(Evas_Object* ewkFrame)
{
    // TODO: what to do on focus out?
    ERR("what to do?");
    return false;
}

Eina_Bool ewk_frame_focused_element_geometry_get(const Evas_Object *ewkFrame, int *x, int *y, int *w, int *h)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    WebCore::Document* document = smartData->frame->document();
    if (!document)
        return false;
    WebCore::Node* focusedNode = document->focusedNode();
    if (!focusedNode)
        return false;
    WebCore::IntRect nodeRect = focusedNode->getRect();
    if (x)
        *x = nodeRect.x();
    if (y)
        *y = nodeRect.y();
    if (w)
        *w = nodeRect.width();
    if (h)
        *h = nodeRect.height();
    return true;
}

#if ENABLE(TIZEN_FOCUS_RING_FOR_NX300)
static Eina_Bool hideTimerCallback(void* data)
{
    // FIXME: focus ring is not hiden on mouse_up callback. So, focus ring is
    // hiden after 0.1 sec by this callback.
    Evas_Object* ewkFrame = static_cast<Evas_Object*>(data);

    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    evas_object_hide(smartData->focusRingObject);
    evas_object_del(smartData->focusRingObject);

    return ECORE_CALLBACK_CANCEL;
}
#endif

Eina_Bool ewk_frame_feed_mouse_wheel(Evas_Object* ewkFrame, const Evas_Event_Mouse_Wheel* wheelEvent)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(wheelEvent, false);

    WebCore::FrameView* view = smartData->frame->view();
    DBG("ewkFrame=%p, view=%p, direction=%d, z=%d, pos=%d,%d",
        ewkFrame, view, wheelEvent->direction, wheelEvent->z, wheelEvent->canvas.x, wheelEvent->canvas.y);
    EINA_SAFETY_ON_NULL_RETURN_VAL(view, false);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    Evas_Coord x, y;
    evas_object_geometry_get(smartData->view, &x, &y, 0, 0);

    float zoom = 1.0;
    if (ewk_frame_zoom_cairo_scaling_get(ewkFrame))
        zoom = ewk_frame_page_zoom_get(ewkFrame);

    Evas_Event_Mouse_Wheel ev1 = *wheelEvent;
    ev1.canvas.x = ev1.canvas.x / zoom;
    ev1.canvas.y = ev1.canvas.y / zoom;

    WebCore::PlatformWheelEvent event(&ev1, WebCore::IntPoint(x / zoom, y / zoom));
#else
    WebCore::PlatformWheelEvent event(wheelEvent);
#endif
    return smartData->frame->eventHandler()->handleWheelEvent(event);
}

Eina_Bool ewk_frame_feed_mouse_down(Evas_Object* ewkFrame, const Evas_Event_Mouse_Down* downEvent)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(downEvent, false);

    WebCore::FrameView* view = smartData->frame->view();
    DBG("ewkFrame=%p, view=%p, button=%d, pos=%d,%d",
        ewkFrame, view, downEvent->button, downEvent->canvas.x, downEvent->canvas.y);
    EINA_SAFETY_ON_NULL_RETURN_VAL(view, false);

    Evas_Coord x, y, viewHeight;
    evas_object_geometry_get(smartData->view, &x, &y, 0, &viewHeight);

#if ENABLE(TIZEN_ISF_PORT)
    smartData->frame->page()->editorClient()->handleInputMethodMousePress();
#endif

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    float zoom = 1.0;
    if (ewk_frame_zoom_cairo_scaling_get(ewkFrame))
        zoom = ewk_frame_page_zoom_get(ewkFrame);

    Evas_Event_Mouse_Down ev1 = *downEvent;
    ev1.canvas.x = ev1.canvas.x / zoom;
    ev1.canvas.y = ev1.canvas.y / zoom;

#if ENABLE(TIZEN_SMART_FOCUSING)
    WebCore::CSmartFocus smartFocus(smartData->frame->view());
    WebCore::IntPoint wndPoint(ev1.canvas.x - x / zoom, ev1.canvas.y - y / zoom);
    // Pass wndPoint and receive window based smart_point
    WebCore::IntPoint smart_point = smartFocus.getSmartTouchLocation(wndPoint);
    smart_point.move(x / zoom, y / zoom);

    ev1.canvas.x = smart_point.x();
    ev1.canvas.y = smart_point.y();
#endif // TIZEN_SMART_FOCUSING
    WebCore::PlatformMouseEvent event(&ev1, WebCore::IntPoint(x / zoom, y / zoom));
#else
    WebCore::PlatformMouseEvent event(downEvent, WebCore::IntPoint(x, y));
#endif
#if ENABLE(TIZEN_FOCUS_RING_FOR_NX300)
    bool result = smartData->frame->eventHandler()->handleMousePressEvent(event);

    if (smartData->focusRingObject) {
        evas_object_hide(smartData->focusRingObject);
        evas_object_del(smartData->focusRingObject);
    }

    int fx, fy, fwidth, fheight;
    Evas_Object* mainFrame = ewk_view_frame_main_get(smartData->view);
    ewk_frame_focused_element_geometry_get(mainFrame, &fx, &fy, &fwidth, &fheight);

    Evas_Coord scrollX, scrollY;
    ewk_frame_scroll_pos_get(ewkFrame, &scrollX, &scrollY);

    smartData->focusRingObject = evas_object_rectangle_add(evas_object_evas_get(smartData->view));
    if (!smartData->focusRingObject)
        return result;

    evas_object_smart_member_add(smartData->focusRingObject, smartData->view);
    evas_object_repeat_events_set(smartData->focusRingObject, true);

    evas_object_color_set(smartData->focusRingObject, 255, 0, 0, 50); // Red color
    evas_object_move(smartData->focusRingObject, static_cast<int>(fx * zoom) - scrollX, static_cast<int>(fy * zoom) - scrollY);

    // Real NX300 screen height is 480 px. However, height of browser view is 408px because of the bottom navigation bar(72 px).
    // So, focus ring is able to invade the bottom navigation bar when user presses a link node which is placed near the navigation bar.
    // This code is to prevent the situation.
    int focusRingHeightDelta = (static_cast<int>((fy * zoom) - scrollY) + static_cast<int>(fheight * zoom)) - viewHeight; // viewHeight = 408 on NX300.
    if (focusRingHeightDelta < 0)
        focusRingHeightDelta = 0;

    evas_object_resize(smartData->focusRingObject, static_cast<int>(fwidth * zoom), static_cast<int>(fheight * zoom) - focusRingHeightDelta);
    evas_object_show(smartData->focusRingObject);

    smartData->hideTimer = ecore_timer_add(static_cast<double>(0.1), hideTimerCallback, ewkFrame); // 0.1 sec is time that focus ring is being shown.

    return result;
#else
    return smartData->frame->eventHandler()->handleMousePressEvent(event);
#endif
}

Eina_Bool ewk_frame_feed_mouse_up(Evas_Object* ewkFrame, const Evas_Event_Mouse_Up* upEvent)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(upEvent, false);

    WebCore::FrameView* view = smartData->frame->view();
    DBG("ewkFrame=%p, view=%p, button=%d, pos=%d,%d",
        ewkFrame, view, upEvent->button, upEvent->canvas.x, upEvent->canvas.y);
    EINA_SAFETY_ON_NULL_RETURN_VAL(view, false);

    Evas_Coord x, y;
    evas_object_geometry_get(smartData->view, &x, &y, 0, 0);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    float zoom = 1.0;
    if (ewk_frame_zoom_cairo_scaling_get(ewkFrame))
        zoom = ewk_frame_page_zoom_get(ewkFrame);

    Evas_Event_Mouse_Up ev1 = *upEvent;
    ev1.canvas.x = ev1.canvas.x / zoom;
    ev1.canvas.y = ev1.canvas.y / zoom;

#if ENABLE(TIZEN_SMART_FOCUSING)
    WebCore::CSmartFocus smartFocus(smartData->frame->view());
    WebCore::IntPoint wndPoint(ev1.canvas.x - x / zoom, ev1.canvas.y - y / zoom);
    // Pass wndPoint and receive window based smart_point
    WebCore::IntPoint smart_point = smartFocus.getSmartTouchLocation(wndPoint);
    smart_point.move(x / zoom, y / zoom);

    ev1.canvas.x = smart_point.x();
    ev1.canvas.y = smart_point.y();
#endif // TIZEN_SMART_FOCUSING

    WebCore::PlatformMouseEvent event(&ev1, WebCore::IntPoint(x / zoom, y / zoom));
#else
    WebCore::PlatformMouseEvent event(upEvent, WebCore::IntPoint(x, y));
#endif

#if ENABLE(NETSCAPE_PLUGIN_API) && ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS)

    if (WebCore::PluginView::isPluginHandlingEvents() && WebCore::PluginView::currentPluginHandlingEvents())
        return smartData->frame->eventHandler()->handleMouseReleaseEvent(event);

#endif
#if ENABLE(TIZEN_ISF_PORT)
    Eina_Bool result = smartData->frame->eventHandler()->handleMouseReleaseEvent(event);
    smartData->frame->page()->editorClient()->handleInputMethodMouseRelease();
    return result;
#else
    return smartData->frame->eventHandler()->handleMouseReleaseEvent(event);
#endif
}

Eina_Bool ewk_frame_feed_mouse_move(Evas_Object* ewkFrame, const Evas_Event_Mouse_Move* moveEvent)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(moveEvent, false);

    WebCore::FrameView* view = smartData->frame->view();
    DBG("ewkFrame=%p, view=%p, pos: old=%d,%d, new=%d,%d, buttons=%d",
        ewkFrame, view, moveEvent->cur.canvas.x, moveEvent->cur.canvas.y,
        moveEvent->prev.canvas.x, moveEvent->prev.canvas.y, moveEvent->buttons);
    EINA_SAFETY_ON_NULL_RETURN_VAL(view, false);

    Evas_Coord x, y;
    evas_object_geometry_get(smartData->view, &x, &y, 0, 0);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    float zoom = 1.0;
    if (ewk_frame_zoom_cairo_scaling_get(ewkFrame))
        zoom = ewk_frame_page_zoom_get(ewkFrame);

    Evas_Event_Mouse_Move ev1 = *moveEvent;
    ev1.cur.canvas.x = ev1.cur.canvas.x / zoom;
    ev1.cur.canvas.y = ev1.cur.canvas.y / zoom;
    WebCore::PlatformMouseEvent event(&ev1, WebCore::IntPoint(x / zoom, y / zoom));
#else
    WebCore::PlatformMouseEvent event(moveEvent, WebCore::IntPoint(x, y));
#endif
    return smartData->frame->eventHandler()->mouseMoved(event);
}

Eina_Bool ewk_frame_feed_touch_event(Evas_Object* ewkFrame, Ewk_Touch_Event_Type action, Eina_List* points, int metaState)
{
#if ENABLE(TOUCH_EVENTS)
    EINA_SAFETY_ON_NULL_RETURN_VAL(points, false);
    EWK_FRAME_SD_GET(ewkFrame, smartData);

#if ENABLE(TIZEN_PLUGIN_SNPEVENT)
    if (!smartData || !smartData->frame
            || (!ewk_view_need_touch_events_get(smartData->view) && (!WebCore::PluginView::isPluginHandlingEvents() || !WebCore::PluginView::currentPluginHandlingEvents()))
       )
#else
    if (!smartData || !smartData->frame || !ewk_view_need_touch_events_get(smartData->view))
#endif
        return EINA_FALSE;

    Evas_Coord x, y;
    evas_object_geometry_get(smartData->view, &x, &y, 0, 0);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (ewk_frame_zoom_cairo_scaling_get(ewkFrame)) {
        float zoom = ewk_frame_page_zoom_get(ewkFrame);
        Eina_List* l;
        void* pnt;

        EINA_LIST_FOREACH(points, l, pnt) {
            ((Ewk_Touch_Point*)pnt)->x /= zoom;
            ((Ewk_Touch_Point*)pnt)->y /= zoom;
        }
        x /= zoom;
        y /= zoom;
    }
#endif

    WebCore::PlatformEvent::Type type;
    switch (action) {
    case EWK_TOUCH_START:
        type = WebCore::PlatformEvent::TouchStart;
        break;
    case EWK_TOUCH_MOVE:
        type = WebCore::PlatformEvent::TouchMove;
        break;
    case EWK_TOUCH_END:
        type = WebCore::PlatformEvent::TouchEnd;
        break;
    case EWK_TOUCH_CANCEL:
        type = WebCore::PlatformEvent::TouchCancel;
        break;
    default:
        ASSERT_NOT_REACHED();
        return false;
    }

    WebCore::PlatformTouchEvent touchEvent(points, WebCore::IntPoint(x, y), type, metaState);
    return smartData->frame->eventHandler()->handleTouchEvent(touchEvent);
#else
    return false;
#endif
}

static inline Eina_Bool _ewk_frame_handle_key_scrolling(WebCore::Frame* frame, const WebCore::PlatformKeyboardEvent& keyEvent)
{
    WebCore::ScrollDirection direction;
    WebCore::ScrollGranularity granularity;

    int keyCode = keyEvent.windowsVirtualKeyCode();

    switch (keyCode) {
    case VK_SPACE:
        granularity = WebCore::ScrollByPage;
        if (keyEvent.shiftKey())
            direction = WebCore::ScrollUp;
        else
            direction = WebCore::ScrollDown;
        break;
    case VK_NEXT:
        granularity = WebCore::ScrollByPage;
        direction = WebCore::ScrollDown;
        break;
    case VK_PRIOR:
        granularity = WebCore::ScrollByPage;
        direction = WebCore::ScrollUp;
        break;
    case VK_HOME:
        granularity = WebCore::ScrollByDocument;
        direction = WebCore::ScrollUp;
        break;
    case VK_END:
        granularity = WebCore::ScrollByDocument;
        direction = WebCore::ScrollDown;
        break;
    case VK_LEFT:
        granularity = WebCore::ScrollByLine;
        direction = WebCore::ScrollLeft;
        break;
    case VK_RIGHT:
        granularity = WebCore::ScrollByLine;
        direction = WebCore::ScrollRight;
        break;
    case VK_UP:
        direction = WebCore::ScrollUp;
        if (keyEvent.ctrlKey())
            granularity = WebCore::ScrollByDocument;
        else
            granularity = WebCore::ScrollByLine;
        break;
    case VK_DOWN:
        direction = WebCore::ScrollDown;
        if (keyEvent.ctrlKey())
            granularity = WebCore::ScrollByDocument;
        else
            granularity = WebCore::ScrollByLine;
        break;
    default:
        return false;
    }

    if (frame->eventHandler()->scrollOverflow(direction, granularity))
        return false;

    frame->view()->scroll(direction, granularity);
    return true;
}

Eina_Bool ewk_frame_feed_key_down(Evas_Object* ewkFrame, const Evas_Event_Key_Down* downEvent)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(downEvent, false);

    DBG("ewkFrame=%p keyname=%s (key=%s, string=%s)",
        ewkFrame, downEvent->keyname, downEvent->key ? downEvent->key : "", downEvent->string ? downEvent->string : "");

    WebCore::PlatformKeyboardEvent event(downEvent);
    if (smartData->frame->eventHandler()->keyEvent(event))
        return true;

    return _ewk_frame_handle_key_scrolling(smartData->frame, event);
}

Eina_Bool ewk_frame_feed_key_up(Evas_Object* ewkFrame, const Evas_Event_Key_Up* upEvent)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(upEvent, false);

    DBG("ewkFrame=%p keyname=%s (key=%s, string=%s)",
        ewkFrame, upEvent->keyname, upEvent->key ? upEvent->key : "", upEvent->string ? upEvent->string : "");

    WebCore::PlatformKeyboardEvent event(upEvent);
    return smartData->frame->eventHandler()->keyEvent(event);
}

Ewk_Text_Selection_Type ewk_frame_text_selection_type_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, EWK_TEXT_SELECTION_NONE);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, EWK_TEXT_SELECTION_NONE);

    WebCore::FrameSelection* controller = smartData->frame->selection();
    if (!controller)
        return EWK_TEXT_SELECTION_NONE;

    return static_cast<Ewk_Text_Selection_Type>(controller->selectionType());
}

/* internal methods ****************************************************/

/**
 * @internal
 * Allows access to the local storage of WebKit.
 *
 * @param ewkFrame frame.
 * @param exception_code if there was any problem with access to the local storage
 */
WebCore::Storage* _ewk_frame_local_storage_get(Evas_Object* ewkFrame, WebCore::ExceptionCode* exception_code)
{
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    WebCore::Frame* frame = 0;
    WebCore::DOMWindow* dom_window = 0;

    frame = ewk_frame_core_get(ewkFrame);
    if (!frame)
        return 0;

    dom_window = frame->domWindow();
    if (!dom_window)
        return 0;

    return dom_window->localStorage(*exception_code);
#else
    LOG_ERROR("TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION is disabled. \n");
    return 0;
#endif
}

/**
 * Returns the number of pairs (key/value) currently present in the local storage
 *
 * @return the number of pairs (key/value) currently present in the local storage.
 */
unsigned ewk_frame_local_storage_size(Evas_Object* ewkFrame)
{
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    EINA_SAFETY_ON_NULL_RETURN_VAL(ewkFrame, 0);
    WebCore::ExceptionCode exception_code = 0;
    WebCore::Storage* storage = _ewk_frame_local_storage_get(ewkFrame, &exception_code);
    if (!storage || exception_code)
        return 0;
    return storage->length();
#else
    LOG_ERROR("TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION is disabled. \n");
    return 0;
#endif
}

/**
 * Returns the name of the key in the local storage.
 *
 * @param ewkFrame frame
 * @param index index in the local storage
 *
 * @return the name of the key in the local storage or @c NULL if the given index doesn't exist or other error occurred. The return value SHOULD be freed after use.
 */
char* ewk_frame_local_storage_key_get(Evas_Object* ewkFrame, unsigned index)
{
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    EINA_SAFETY_ON_NULL_RETURN_VAL(ewkFrame, 0);
    WebCore::ExceptionCode exception_code = 0;
    WebCore::Storage* storage = _ewk_frame_local_storage_get(ewkFrame, &exception_code);
    if (!storage || exception_code)
        return 0;

    if (index >= storage->length())
        return 0;

    WTF::String key = storage->key(index);
    return key.isNull() ? 0 : strdup(key.utf8().data());
#else
    LOG_ERROR("TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION is disabled. \n");
    return 0;
#endif
}

/**
 * Returns the value associated with the given key.
 *
 * @param ewkFrame frame
 * @param key the key in the local storage
 *
 * @return the value associated with the given key or NULL if the given key doesn't exist or other error occurred. The return value SHOULD be freed after use.
 */
char* ewk_frame_local_storage_item_get(Evas_Object* ewkFrame, const char* key)
{
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    EINA_SAFETY_ON_NULL_RETURN_VAL(ewkFrame, 0);
    WebCore::ExceptionCode exception_code = 0;
    WebCore::Storage* storage = 0;

    if (!key)
        return 0;

    storage = _ewk_frame_local_storage_get(ewkFrame, &exception_code);
    if (!storage || exception_code)
        return 0;

    WTF::String value = storage->getItem(key);
    return value.isNull() ? 0 : strdup(value.utf8().data());
#else
    LOG_ERROR("TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION is disabled. \n");
    return 0;
#endif
}

/**
 * Sets a pair(key/value) given through param to the local storage.
 *
 * @param ewkFrame frame
 * @param key the name of the key
 * @param value value associated with the key
 * @param err err > 0 if there was any problem with saving the new pair, possible values: no modifications allowed or quota exceeded
 * @param flag possible values 1 - the new pair has a read only attribute, 0 - hasn't.
 *
 * @return true if the new pair has been added to the local storage, false otherwise.
 */
Eina_Bool ewk_frame_local_storage_item_set(Evas_Object* ewkFrame, const char* key, const char* value, unsigned* err, int flag)
{
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    EINA_SAFETY_ON_NULL_RETURN_VAL(ewkFrame, false);
    WebCore::ExceptionCode exception_code = 0;
    WebCore::Storage* storage = 0;

    if (!key || !value) {
        if (err)
            *err = WebCore::INVALID_CHARACTER_ERR;
        return false;
    }

    storage = _ewk_frame_local_storage_get(ewkFrame, &exception_code);
    if (!storage || exception_code) {
        if (err)
            *err = (unsigned) exception_code;
        return false;

    }

    storage->setItem(key, WTF::String::fromUTF8(value), exception_code, Eina_Bool(flag));
    if (exception_code) {
        if (err)
            *err = (unsigned) exception_code;
        return false;
    }

    if (err)
        *err = 0;
    return true;
#else
    LOG_ERROR("TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION is disabled. \n");
    return false;
#endif
}

/**
 * Removes a pair(key, value) from the local storage.
 *
 * @param ewkFrame frame
 * @param key the name of the key
 * @param err err > 0 if there was any problem with removing the pair, possible values: no modifications allowed or quota exceeded
 *
 * @return true if the new pair has been removed from the local storage, false otherwise.
 */
Eina_Bool ewk_frame_local_storage_item_remove(Evas_Object* ewkFrame, const char* key, unsigned* err)
{
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    EINA_SAFETY_ON_NULL_RETURN_VAL(ewkFrame, false);
    WebCore::ExceptionCode exception_code = 0;
    WebCore::Storage* storage = _ewk_frame_local_storage_get(ewkFrame, &exception_code);
    if (!key || !storage || exception_code)
        return false;

    storage->removeItem(key, &exception_code);

    if (exception_code) {
        if (err)
            *err = exception_code;
        return false;
    }
    if (err)
        *err = 0;
    return true;
#else
    LOG_ERROR("TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION is disabled. \n");
    return false;
#endif
}

/**
 * Clears the pairs from the local storage.
 *
 * @param ewkFrame frame
 * @param flag possible values 1 - all pairs are removed (with read only attributes too), 0 - only the pairs without read only attributes are removed
 */
Eina_Bool ewk_frame_local_storage_clear(Evas_Object* ewkFrame, int flag)
{
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    EINA_SAFETY_ON_NULL_RETURN_VAL(ewkFrame, false);
    WebCore::ExceptionCode exception_code = 0;
    WebCore::Storage* storage = _ewk_frame_local_storage_get(ewkFrame, &exception_code);
    if (!storage || exception_code)
        return false;

    storage->clear((Eina_Bool) flag);
    return true;
#else
    LOG_ERROR("TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION is disabled. \n");
    return false;
#endif
}

/**
 * @internal
 * Reports that editor client selection was changed.
 *
 * Emits signal: "editorclient,selection,changed" with no parameters.
 * @param ewkFrame Frame
 *
 * Emits signal: "editorclientselection,changed" with no parameters.
 */
void ewk_frame_editor_client_selection_changed(Evas_Object* ewkFrame)
{
    evas_object_smart_callback_call(ewkFrame, "editorclient,selection,changed", 0);
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    ewk_view_editor_client_selection_changed(smartData->view);
}

/**
 * @internal
 * Reports that editor client's contents were changed.
 *
 * @param ewkFrame Frame
 *
 * Emits signal: "editorclient,contents,changed" with no parameters.
 */
void ewk_frame_editor_client_contents_changed(Evas_Object* ewkFrame)
{
    evas_object_smart_callback_call(ewkFrame, "editorclient,contents,changed", 0);
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    ewk_view_editor_client_contents_changed(smartData->view);
}

/**
 * @internal
 *
 * Creates a new EFL WebKit Frame object.
 *
 * Frames are low level entries contained in a page that is contained
 * by a view. Usually one operates on the view and not directly on the
 * frame.
 *
 * @param canvas canvas where to create the frame object
 *
 * @return a new frame object or @c 0 on failure
 */
Evas_Object* ewk_frame_add(Evas* canvas)
{
    return evas_object_smart_add(canvas, _ewk_frame_smart_class_new());
}

/**
 * @internal
 *
 * Initialize frame based on actual WebKit frame.
 *
 * This is internal and should never be called by external users.
 */
bool ewk_frame_init(Evas_Object* ewkFrame, Evas_Object* view, WebCore::Frame* frame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    if (!smartData->frame) {
        WebCore::FrameLoaderClientEfl* frameLoaderClient = _ewk_frame_loader_efl_get(frame);
        frameLoaderClient->setWebFrame(ewkFrame);
        smartData->frame = frame;
        smartData->view = view;
        frame->init();
        return true;
    }

    ERR("frame %p already set for %p, ignored new %p",
        smartData->frame, ewkFrame, frame);
    return false;
}

/**
 * @internal
 *
 * Adds child to the frame.
 */
bool ewk_frame_child_add(Evas_Object* ewkFrame, WTF::PassRefPtr<WebCore::Frame> child, const WTF::String& name, const WebCore::KURL& url, const WTF::String& referrer)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    char buffer[256];
    Evas_Object* frame;
    WebCore::Frame* coreFrame;

    frame = ewk_frame_add(smartData->base.evas);
    if (!frame) {
        ERR("Could not create ewk_frame object.");
        return false;
    }

    coreFrame = child.get();
    if (coreFrame->tree())
        coreFrame->tree()->setName(name);
    else
        ERR("no tree for child object");
    smartData->frame->tree()->appendChild(child);

    if (!ewk_frame_init(frame, smartData->view, coreFrame)) {
#if ENABLE(TIZEN_REMOVE_CHILD_AFTER_FRAME_INIT_FAIL)
        smartData->frame->tree()->removeChild(coreFrame);
#endif
        evas_object_del(frame);
        return false;
    }
    snprintf(buffer, sizeof(buffer), "EWK_Frame:child/%s", name.utf8().data());
    evas_object_name_set(frame, buffer);
    evas_object_smart_member_add(frame, ewkFrame);
    evas_object_show(frame);

    // The creation of the frame may have run arbitrary JavaScript that removed it from the page already.
    if (!coreFrame->page()) {
        evas_object_del(frame);
        return true;
    }

    evas_object_smart_callback_call(smartData->view, "frame,created", frame);
    smartData->frame->loader()->loadURLIntoChildFrame(url, referrer, coreFrame);

    // The frame's onload handler may have removed it from the document.
    // See fast/dom/null-page-show-modal-dialog-crash.html for an example.
    if (!coreFrame->tree()->parent()) {
        evas_object_del(frame);
        return true;
    }

    // TODO: announce frame was created?
    return true;
}

/**
 * @internal
 * Change the ewk view this frame is associated with.
 *
 * @param ewkFrame The ewk frame to act upon.
 * @param newParent The new view that will be set as the parent of the frame.
 */
void ewk_frame_view_set(Evas_Object* ewkFrame, Evas_Object* newParent)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);

    evas_object_smart_member_del(ewkFrame);
    evas_object_smart_member_add(ewkFrame, newParent);

    smartData->view = newParent;
}

/**
 * @internal
 * Frame was destroyed by loader, remove internal reference.
 */
void ewk_frame_core_gone(Evas_Object* ewkFrame)
{
    DBG("ewkFrame=%p", ewkFrame);
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    smartData->frame = 0;
}

/**
 * @internal
 * Retrieve WebCore::Frame associated with this object.
 *
 * Avoid using this call from outside, add specific ewk_frame_*
 * actions instead.
 */
WebCore::Frame* ewk_frame_core_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    return smartData->frame;
}


/**
 * @internal
 * Reports a resource will be requested. User may override behavior of webkit by
 * changing values in @param request.
 *
 * @param ewkFrame Frame.
 * @param request Request details that user may override. Whenever values on
 * this struct changes, it must be properly malloc'd as it will be freed
 * afterwards.
 *
 * Emits signal: "resource,request,willsend"
 */
void ewk_frame_request_will_send(Evas_Object* ewkFrame, Ewk_Frame_Resource_Request* request)
{
    evas_object_smart_callback_call(ewkFrame, "resource,request,willsend", request);
}

/**
 * @internal
 * Reports that there's a new resource.
 *
 * @param ewkFrame Frame.
 * @param request New request details. No changes are allowed to fields.
 *
 * Emits signal: "resource,request,new"
 */
void ewk_frame_request_assign_identifier(Evas_Object* ewkFrame, const Ewk_Frame_Resource_Request* request)
{
    evas_object_smart_callback_call(ewkFrame, "resource,request,new", (void*)request);
}

/**
 * @internal
 * Reports that first navigation occurred
 *
 * @param ewkFrame Frame.
 *
 * Emits signal: "navigation,first"
 */
void ewk_frame_did_perform_first_navigation(Evas_Object* ewkFrame)
{
    evas_object_smart_callback_call(ewkFrame, "navigation,first", 0);
}

/**
 * @internal
 * Reports frame will be saved to current state
 *
 * @param ewkFrame Frame.
 * @param item History item to save details to.
 *
 * Emits signal: "state,save"
 */
void ewk_frame_view_state_save(Evas_Object* ewkFrame, WebCore::HistoryItem* item)
{
    evas_object_smart_callback_call(ewkFrame, "state,save", 0);
#if ENABLE(TIZEN_PAGE_CACHE)
    if(item->isInPageCache())
        item->setViewZoomFactor(ewk_frame_page_zoom_get(ewkFrame));
#endif
}

/**
 * @internal
 * Reports the frame started loading something.
 *
 * Emits signal: "load,started" with no parameters.
 */
void ewk_frame_load_started(Evas_Object* ewkFrame)
{
    Evas_Object* mainFrame;
    DBG("ewkFrame=%p", ewkFrame);
    evas_object_smart_callback_call(ewkFrame, "load,started", 0);
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    ewk_view_load_started(smartData->view);

    mainFrame = ewk_view_frame_main_get(smartData->view);
    if (mainFrame == ewkFrame)
        ewk_view_frame_main_load_started(smartData->view);
}

/**
 * @internal
 * Reports the frame started provisional load.
 *
 * @param ewkFrame Frame.
 *
 * Emits signal: "load,provisional" with no parameters.
 */
void ewk_frame_load_provisional(Evas_Object* ewkFrame)
{
    evas_object_smart_callback_call(ewkFrame, "load,provisional", 0);
}

/**
 * @internal
 * Reports the frame finished first layout.
 *
 * @param ewkFrame Frame.
 *
 * Emits signal: "load,firstlayout,finished" with no parameters.
 */
void ewk_frame_load_firstlayout_finished(Evas_Object* ewkFrame)
{
    evas_object_smart_callback_call(ewkFrame, "load,firstlayout,finished", 0);
}

/**
 * @internal
 * Reports the frame finished first non empty layout.
 *
 * @param ewkFrame Frame.
 *
 * Emits signal: "load,nonemptylayout,finished" with no parameters.
 */
void ewk_frame_load_firstlayout_nonempty_finished(Evas_Object* ewkFrame)
{
    evas_object_smart_callback_call(ewkFrame, "load,nonemptylayout,finished", 0);
}

/**
 * @internal
 * Reports the loading of a document has finished on frame.
 *
 * @param ewkFrame Frame.
 *
 * Emits signal: "load,document,finished" with no parameters.
 */
void ewk_frame_load_document_finished(Evas_Object* ewkFrame)
{
    evas_object_smart_callback_call(ewkFrame, "load,document,finished", 0);
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    ewk_view_load_document_finished(smartData->view, ewkFrame);
}

/**
 * @internal
 * Reports load finished, optionally with error information.
 *
 * Emits signal: "load,finished" with pointer to Ewk_Frame_Load_Error
 * if any error, or @c NULL if successful load.
 *
 * @note there should notbe any error stuff here, but trying to be
 *       compatible with previous WebKit.
 */
void ewk_frame_load_finished(Evas_Object* ewkFrame, const char* errorDomain, int errorCode, bool isCancellation, const char* errorDescription, const char* failingUrl)
{
    Ewk_Frame_Load_Error buffer, *error;
    if (!errorDomain) {
        DBG("ewkFrame=%p, success.", ewkFrame);
        error = 0;
    } else {
        DBG("ewkFrame=%p, error=%s (%d, cancellation=%hhu) \"%s\", url=%s",
            ewkFrame, errorDomain, errorCode, isCancellation,
            errorDescription, failingUrl);

        buffer.domain = errorDomain;
        buffer.code = errorCode;
        buffer.is_cancellation = isCancellation;
        buffer.description = errorDescription;
        buffer.failing_url = failingUrl;
        buffer.frame = ewkFrame;
        error = &buffer;
    }
    evas_object_smart_callback_call(ewkFrame, "load,finished", error);
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    ewk_view_load_finished(smartData->view, error);
}

const char* ewk_frame_supported_lang_get(const char* default_lang)
{
    WTF::String lang(default_lang);
    WTF::String seperator(", ");
    Vector<WTF::String> splited;
    lang.split(seperator, false, splited); 

    for (Vector<WTF::String>::const_iterator it = splited.begin(); it != splited.end(); ++it)
    {
        if (*it == "kr")
            return "kr"; 
        else if (*it == "fr")
            return "fr"; 
        else if (*it == "es")
            return "es"; 
        else if (*it == "zh-cn")
            return "zh-cn"; 
        else if (*it == "zh-tw")
            return "zh-tw"; 
        else if (*it == "ru")
            return "ru"; 
        else if (*it == "pt")
            return "pt"; 
        else if (*it == "th")
            return "th"; 
        else if (*it == "tr")
            return "tr"; 
        else if (*it == "en" || *it == "en-gb")
            return "en"; 
    } 
    return "en";
}

/**
 * @internal
 * Reports load failed with error information.
 *
 * Emits signal: "load,error" with pointer to Ewk_Frame_Load_Error.
 */
void ewk_frame_load_error(Evas_Object* ewkFrame, const char* errorDomain, int errorCode, bool isCancellation, const char* errorDescription, const char* failingUrl)
{
    Ewk_Frame_Load_Error error;

    DBG("ewkFrame=%p, error=%s (%d, cancellation=%hhu) \"%s\", url=%s",
        ewkFrame, errorDomain, errorCode, isCancellation,
        errorDescription, failingUrl);

    EINA_SAFETY_ON_NULL_RETURN(errorDomain);

#if ENABLE(TIZEN_ERROR_PAGE)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    char* errorUrl = 0;
#if ENABLE(TIZEN_CERTIFICATE_HANDLING)
    bool isSSLError = false;
#endif
#if ENABLE(TIZEN_SUPPORT_LANG_TYPE_PAGE_NX300)
    WTF::String htmlSource("<HTML><head><meta http-equiv=\"Content-Type\" content=\"text/html; charset=utf-8\"></head><body><font size=\"5\"><b>TITLE</b></font><br><br><font size=\"4\">ERROR_OCCURRED_WHILE_LOADING</font></body></HTML>");
#else
    char szBuffer[MAX_LOAD_ERROR_BUFFER_SIZE] = {0x00, };
    char szErrorType[MAX_LOAD_ERROR_TYPE_SIZE] = {0x00, };
    char szErrorCause[MAX_LOAD_ERROR_CAUSE_SIZE] = {0x00, };
    bool isChildFrame = false;

    // error_code == 0  is ok, error_code == -999 is request cancelled
    if (!errorCode || errorCode == -999)
        return;

/*
    // Transport Errors
    SOUP_STATUS_CANCELLED = 1,
    SOUP_STATUS_CANT_RESOLVE,
    SOUP_STATUS_CANT_RESOLVE_PROXY,
    SOUP_STATUS_CANT_CONNECT,
    SOUP_STATUS_CANT_CONNECT_PROXY,
    SOUP_STATUS_SSL_FAILED,
    SOUP_STATUS_IO_ERROR,
    SOUP_STATUS_MALFORMED,
    SOUP_STATUS_TRY_AGAIN,
*/
#if ENABLE(TIZEN_INTERNATIONAL_TEXT_SUPPORT)
    ewk_i18n_translation_language_text_domain_set("WebKit");
#endif
#endif
    switch (errorCode) {
    case EWK_SOUP_STATUS_SSL_FAILED:
#if ENABLE(TIZEN_ERROR_PAGE_RETRY)
        if (smartData->retryCount) {
            smartData->retryCount = smartData->retryCount - 1;
            smartData->onRetry = true;
            ewk_frame_uri_set(ewkFrame, smartData->uri);
            smartData->onRetry = false;
            return;
        }    
#if ENABLE(TIZEN_SUPPORT_LANG_TYPE_PAGE_NX300)
        htmlSource = htmlSource.replace("TITLE", "Web page not available. (SSL Error)");
#else
        snprintf(szErrorType, MAX_LOAD_ERROR_TYPE_SIZE, "%s (SSL Error)", WEBKITSTR_ERROR_PAGE_MESSAGE_TITLE);
        snprintf(szErrorCause, MAX_LOAD_ERROR_CAUSE_SIZE, "<li>%s<li>%s<li>%s", WEBKITSTR_ERROR_PAGE_SUGGESTIONS1, WEBKITSTR_ERROR_PAGE_SUGGESTIONS2, WEBKITSTR_ERROR_PAGE_SUGGESTIONS3);
#if ENABLE(TIZEN_CERTIFICATE_HANDLING)
        isSSLError = true;
#endif
#endif
#endif
        break;
    case EKW_SOUP_STATUS_CANT_RESOLVE:
    case EWK_SOUP_STATUS_CANT_RESOLVE_PROXY:
    case EWK_SOUP_STATUS_CANT_CONNECT:
    case EWK_SOUP_STATUS_CANT_CONNECT_PROXY:
#if ENABLE(TIZEN_ERROR_PAGE_RETRY)
        if (smartData->retryCount) {
            smartData->retryCount = smartData->retryCount - 1;
            smartData->onRetry = true;
            ewk_frame_uri_set(ewkFrame, smartData->uri);
            smartData->onRetry = false;
            return;
        }    
#endif
#if ENABLE(TIZEN_SUPPORT_LANG_TYPE_PAGE_NX300)
        htmlSource = htmlSource.replace("TITLE", "Web page not available.");
#else
        snprintf(szErrorType, MAX_LOAD_ERROR_TYPE_SIZE, "%s", WEBKITSTR_ERROR_PAGE_MESSAGE_TITLE);
        snprintf(szErrorCause, MAX_LOAD_ERROR_CAUSE_SIZE, "<li>%s<li>%s<li>%s", WEBKITSTR_ERROR_PAGE_SUGGESTIONS1, WEBKITSTR_ERROR_PAGE_SUGGESTIONS2, WEBKITSTR_ERROR_PAGE_SUGGESTIONS3);
#endif
        break;
    default:
#if ENABLE(TIZEN_ERROR_PAGE_RETRY)
        if (smartData->retryCount) {
            smartData->retryCount = smartData->retryCount - 1;
            smartData->onRetry = true;
            ewk_frame_uri_set(ewkFrame, smartData->uri);
            smartData->onRetry = false;
            return;
        }    
#endif
#if ENABLE(TIZEN_SUPPORT_LANG_TYPE_PAGE_NX300)
        htmlSource = htmlSource.replace("TITLE", "Web page temporarily unavailable.");
#else
        snprintf(szErrorType, MAX_LOAD_ERROR_TYPE_SIZE, "%s", WEBKITSTR_ERROR_PAGE_MESSAGE_TITLE_TEMP);
        snprintf(szErrorCause, MAX_LOAD_ERROR_CAUSE_SIZE, "<li>%s<li>%s<li>%s", WEBKITSTR_ERROR_PAGE_SUGGESTIONS1, WEBKITSTR_ERROR_PAGE_SUGGESTIONS2, WEBKITSTR_ERROR_PAGE_SUGGESTIONS3);
#endif
        break;
    }

#if ENABLE(TIZEN_CERTIFICATE_HANDLING)
    if (isSSLError)
        errorUrl = (char*)smartData->uri;
    else
#endif
        errorUrl = (char*)failingUrl;
#if ENABLE(TIZEN_SUPPORT_LANG_TYPE_PAGE_NX300)
    char* settedLang = 0;
    if (!(settedLang = ewk_view_setting_custom_header_get(smartData->view, "Accept-Language")))
        settedLang = "en_US";
    WTF::String langType(settedLang);
    langType.append(".UTF-8");
    setlocale(LC_ALL, langType.utf8().data());
    bindtextdomain("WebKit", "/usr/share/ewebkit-0/locale");
    htmlSource = htmlSource.replace("ERROR_OCCURRED_WHILE_LOADING", String::fromUTF8(dgettext("WebKit", "ERROR_OCCURRED_WHILE_LOADING")));
    ewk_frame_contents_set(ewkFrame, strdup(htmlSource.utf8().data()), 0, 0, 0, errorUrl);
#else
    // check error frame has iframeTag or frameTag, if frame has these tag, it must be child frame.
    if (smartData->frame && smartData->frame->ownerElement())
        if (smartData->frame->ownerElement()->hasTagName(WebCore::HTMLNames::iframeTag) || smartData->frame->ownerElement()->hasTagName(WebCore::HTMLNames::frameTag))
            isChildFrame = true;

    if (isChildFrame){
        snprintf(szBuffer, MAX_LOAD_ERROR_BUFFER_SIZE, ERROR_PAGE_TAG_FOR_INNER_FRAME_1"%s"ERROR_PAGE_TAG_FOR_INNER_FRAME_2"%s"ERROR_PAGE_TAG_FOR_INNER_FRAME_3, WEBKITSTR_ERROR_PAGE_TITLE, WEBKITSTR_ERROR_PAGE_SUBFRAME_MESSAGE);
    } else {
        snprintf(szBuffer, MAX_LOAD_ERROR_BUFFER_SIZE, ERROR_PAGE_TAG_1"%s"ERROR_PAGE_TAG_2"%s"ERROR_PAGE_TAG_3 "\"||%s||%s||%s\"" ERROR_PAGE_TAG_4"%s"ERROR_PAGE_TAG_5"%s"ERROR_PAGE_TAG_6"%s"ERROR_PAGE_TAG_7, WEBKITSTR_ERROR_PAGE_TITLE, szErrorType, errorUrl, WEBKITSTR_ERROR_PAGE_MESSAGE, szErrorCause, WEBKITSTR_ERROR_PAGE_MESSAGE_BEFORE_URL, WEBKITSTR_ERROR_PAGE_MESSAGE_AFTER_URL, WEBKITSTR_ERROR_PAGE_SUGGESTIONS_HEADER);
    }

    ewk_frame_contents_set(ewkFrame, szBuffer, 0, 0, 0, errorUrl);
#endif //ENABLE(TIZEN_SUPPORT_LANG_TYPE_PAGE_NX300)
#endif
    error.code = errorCode;
    error.is_cancellation = isCancellation;
    error.domain = errorDomain;
    error.description = errorDescription;
    error.failing_url = failingUrl;
    error.frame = ewkFrame;
    evas_object_smart_callback_call(ewkFrame, "load,error", &error);
#if ENABLE(TIZEN_ERROR_PAGE)
    // No need to call ewk_view_load_error()
#else
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    ewk_view_load_error(smartData->view, &error);
#endif
}

/**
 * @internal
 * Reports load progress changed.
 *
 * Emits signal: "load,progress" with pointer to a double from 0.0 to 1.0.
 */
void ewk_frame_load_progress_changed(Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->frame);

    // TODO: this is per page, there should be a way to have per-frame.
    double progress = smartData->frame->page()->progress()->estimatedProgress();

    DBG("ewkFrame=%p (p=%0.3f)", ewkFrame, progress);

    evas_object_smart_callback_call(ewkFrame, "load,progress", &progress);
    ewk_view_load_progress_changed(smartData->view);
}


/**
 * @internal
 *
 * Reports contents size changed.
 */
void ewk_frame_contents_size_changed(Evas_Object* ewkFrame, Evas_Coord width, Evas_Coord height)
{
    Evas_Coord size[2] = {width, height};
    evas_object_smart_callback_call(ewkFrame, "contents,size,changed", size);
}

/**
 * @internal
 *
 * Reports title changed.
 */
void ewk_frame_title_set(Evas_Object* ewkFrame, const char* title)
{
    DBG("ewkFrame=%p, title=%s", ewkFrame, title ? title : "(null)");
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    if (!eina_stringshare_replace(&smartData->title, title))
        return;
    evas_object_smart_callback_call(ewkFrame, "title,changed", (void*)smartData->title);
}

/**
 * @internal
 *
 * Creates a view.
 */
void ewk_frame_view_create_for_view(Evas_Object* ewkFrame, Evas_Object* view)
{
    DBG("ewkFrame=%p, view=%p", ewkFrame, view);
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->frame);
    Evas_Coord width, height;

#if !ENABLE(TIZEN_CREATE_FRAME_VIEW_ALWAYS)
    if (smartData->frame->view())
       return;
#endif

    evas_object_geometry_get(view, 0, 0, &width, &height);

    WebCore::IntSize size(width, height);
    int red, green, blue, alpha;
    WebCore::Color background;

    ewk_view_bg_color_get(view, &red, &green, &blue, &alpha);
    if (!alpha)
        background = WebCore::Color(0, 0, 0, 0);
    else if (alpha == 255)
        background = WebCore::Color(red, green, blue, alpha);
    else
        background = WebCore::Color(red * 255 / alpha, green * 255 / alpha, blue * 255 / alpha, alpha);

    smartData->frame->createView(size, background, !alpha, WebCore::IntSize(), false);
    if (!smartData->frame->view())
        return;

    const char* theme = ewk_view_theme_get(view);
    smartData->frame->view()->setEdjeTheme(theme);
    smartData->frame->view()->setEvasObject(ewkFrame);

    ewk_frame_mixed_content_displayed_set(ewkFrame, false);
    ewk_frame_mixed_content_run_set(ewkFrame, false);
}

ssize_t ewk_frame_source_get(const Evas_Object* ewkFrame, char** frameSource)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, -1);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, -1);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->document(), -1);
    EINA_SAFETY_ON_NULL_RETURN_VAL(frameSource, -1);

    WTF::String source;
    *frameSource = 0; // Saves 0 to pointer until it's not allocated.

    if (!smartData->frame->document()->isHTMLDocument()) {
        // FIXME: Support others documents.
        WRN("Only HTML documents are supported");
        return -1;
    }

    // Look for <html> tag. If it exists, the node contatins all document's source.
    WebCore::Node* documentNode = smartData->frame->document()->documentElement();
    if (documentNode)
        for (WebCore::Node* node = documentNode->firstChild(); node; node = node->parentElement()) {
            if (node->hasTagName(WebCore::HTMLNames::htmlTag)) {
                WebCore::HTMLElement* element = static_cast<WebCore::HTMLElement*>(node);
                if (element)
                    source = element->outerHTML();
                break;
            }
        }

    // Try to get <head> and <body> tags if <html> tag was not found.
    if (source.isEmpty()) {
        if (smartData->frame->document()->head())
            source = smartData->frame->document()->head()->outerHTML();

        if (smartData->frame->document()->body())
            source += smartData->frame->document()->body()->outerHTML();
    }

    size_t sourceLength = strlen(source.utf8().data());
    *frameSource = static_cast<char*>(malloc(sourceLength + 1));
    if (!*frameSource) {
        CRITICAL("Could not allocate memory.");
        return -1;
    }

    strncpy(*frameSource, source.utf8().data(), sourceLength);
    (*frameSource)[sourceLength] = '\0';

    return sourceLength;
}

Eina_List* ewk_frame_resources_location_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame->document(), 0);

    Eina_List* listOfImagesLocation = 0;

    // Get src attibute of images and saves them to the Eina_List.
    RefPtr<WebCore::HTMLCollection> images = smartData->frame->document()->images();
    for (size_t index = 0; index < images->length(); ++index) {
        WebCore::HTMLImageElement* imageElement = static_cast<WebCore::HTMLImageElement*>(images->item(index));
        if (!imageElement || imageElement->src().isNull() || imageElement->src().isEmpty())
            continue;

        WTF::String imageLocation = WebCore::decodeURLEscapeSequences(imageElement->src().string());
        // Look for duplicated location.
        Eina_List* listIterator = 0;
        void* data = 0;
        Eina_Bool found = false;
        EINA_LIST_FOREACH(listOfImagesLocation, listIterator, data)
            if (found = !strcmp(static_cast<char*>(data), imageLocation.utf8().data()))
                break;
        if (found)
            continue;

        char* imageLocationCopy = strdup(imageLocation.utf8().data());
        if (!imageLocationCopy)
            goto out_of_memory_handler;
        listOfImagesLocation = eina_list_append(listOfImagesLocation, imageLocationCopy);
        if (eina_error_get())
            goto out_of_memory_handler;
    }
    // FIXME: Get URL others resources (plugins, css, media files).
    return listOfImagesLocation;

out_of_memory_handler:
    CRITICAL("Could not allocate memory.");
    void* data;
    EINA_LIST_FREE(listOfImagesLocation, data)
        free(data);
    return 0;
}

char* ewk_frame_plain_text_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, 0);

    if (!smartData->frame->document())
        return 0;

    WebCore::Element* documentElement = smartData->frame->document()->documentElement();

    if (!documentElement)
        return 0;

    return strdup(documentElement->innerText().utf8().data());
}

Eina_Bool ewk_frame_mixed_content_displayed_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    return smartData->hasDisplayedMixedContent;
}

Eina_Bool ewk_frame_mixed_content_run_get(const Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    return smartData->hasRunMixedContent;
}

Ewk_Certificate_Status ewk_frame_certificate_status_get(Evas_Object* ewkFrame)
{
#if USE(SOUP)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, EWK_CERTIFICATE_STATUS_NO_CERTIFICATE);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, EWK_CERTIFICATE_STATUS_NO_CERTIFICATE);

    const WebCore::FrameLoader* frameLoader = smartData->frame->loader();
    const WebCore::DocumentLoader* documentLoader = frameLoader->documentLoader();
    const WebCore::KURL documentURL = documentLoader->requestURL();

    if (!documentURL.protocolIs("https"))
        return EWK_CERTIFICATE_STATUS_NO_CERTIFICATE;

    if (frameLoader->subframeIsLoading())
        return EWK_CERTIFICATE_STATUS_NO_CERTIFICATE;

    SoupMessage* soupMessage = documentLoader->request().toSoupMessage();

    if (soupMessage && (soup_message_get_flags(soupMessage) & SOUP_MESSAGE_CERTIFICATE_TRUSTED))
        return EWK_CERTIFICATE_STATUS_TRUSTED;

    return EWK_CERTIFICATE_STATUS_UNTRUSTED;
#endif

    return EWK_CERTIFICATE_STATUS_NO_CERTIFICATE;
}

/**
 * @internal
 * Reports uri changed and swap internal string reference.
 *
 * Emits signal: "uri,changed" with new uri as parameter.
 */
bool ewk_frame_uri_changed(Evas_Object* ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    WTF::CString uri(smartData->frame->document()->url().string().utf8());

    INF("uri=%s", uri.data());
    if (!uri.data()) {
        ERR("no uri");
        return false;
    }

    eina_stringshare_replace(&smartData->uri, uri.data());
    evas_object_smart_callback_call(ewkFrame, "uri,changed", (void*)smartData->uri);
    return true;
}

/**
 * @internal
 *
 * Forces layout for frame.
 */
void ewk_frame_force_layout(Evas_Object* ewkFrame)
{
    DBG("ewkFrame=%p", ewkFrame);
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->frame);
    WebCore::FrameView* view = smartData->frame->view();
    if (view)
        view->forceLayout(true);
}

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN_ORDER)
struct ReorderingPluginsData {
    WebCore::RenderEmbeddedObject* renderObjectPlugin;
    WebCore::RenderEmbeddedObject* renderObjectPluginBelow;
    Eina_Bool renderObjectPluginAppeared;
};

Eina_Bool _ewk_frame_traverse_layers(WebCore::RenderLayer* l, ReorderingPluginsData* reorderingPluginsData);

/**
 * Moves one plugin's canvas and clipper above, or behind other
 *
 * @param [in] renderObject which will be restacked
 * @param [in] referenceRenderObject relative to renderObject will be restacked
 * @param [in] below if true renderObject will be placed below reference, above otherwise
 *
 * @return true if successful, false otherwise
 */
Eina_Bool _ewk_frame_move_plugin_behind_or_above_other(WebCore::RenderEmbeddedObject* renderObject, WebCore::RenderEmbeddedObject* referenceRenderObject, Eina_Bool below)
{
    if (!renderObject || !referenceRenderObject)
        return false;

    WebCore::Widget* baseWidget = renderObject->widget();

    if (!baseWidget || !baseWidget->isPluginView())
        return false;

    WebCore::PluginView* basePluginView = static_cast<WebCore::PluginView*>(baseWidget);
    if (!basePluginView->isPluginStarted())
        return false;
    Evas_Object* basePluginCanvas = basePluginView->getPluginCanvas();
    Evas_Object* basePluginClipper = basePluginView->getPluginClipper();
    if (!basePluginCanvas || !basePluginClipper)
        return false;

    WebCore::Widget* referenceWidget = referenceRenderObject->widget();
    if (!referenceWidget || !referenceWidget->isPluginView())
        return false;

    WebCore::PluginView* referencePluginView = static_cast<WebCore::PluginView*>(referenceWidget);
    if (!referencePluginView->isPluginStarted())
        return false;
    Evas_Object* referencePluginCanvas = referencePluginView->getPluginCanvas();
    Evas_Object* referencePluginClipper = referencePluginView->getPluginClipper();
    if (!referencePluginCanvas || !referencePluginClipper)
        return false;

    if (below)
        evas_object_stack_below(basePluginCanvas, referencePluginCanvas);
    else
        evas_object_stack_above(basePluginCanvas, referencePluginClipper);
    evas_object_stack_above(basePluginClipper, basePluginCanvas);
    return true;
}

/**
 * Recursively find RenderEmbeddedObject to restack
 */
Eina_Bool _ewk_frame_find_plugin_to_reorder(WebCore::RenderObject* ewkFrame, ReorderingPluginsData* reorderingPluginsData)
{
    if (ewkFrame->isEmbeddedObject()) {
        WebCore::RenderEmbeddedObject* baseRenderEmbeddedObject = static_cast<WebCore::RenderEmbeddedObject*>(ewkFrame);

        if (ewkFrame == reorderingPluginsData->renderObjectPlugin) {
            reorderingPluginsData->renderObjectPluginAppeared = true;
        } else if (reorderingPluginsData->renderObjectPluginAppeared) { // if currently added plugin(A) was before this(B),
            // it means that plugin A should be moved behind B
            if (_ewk_frame_move_plugin_behind_or_above_other(reorderingPluginsData->renderObjectPlugin, baseRenderEmbeddedObject, true))
                return true;
        }
    }

    for (WebCore::RenderObject* child = ewkFrame->firstChild(); child; child = child->nextSibling()) {
        if (child->hasLayer())
            continue;
        if (_ewk_frame_find_plugin_to_reorder(child, reorderingPluginsData))
            return true;
    }

    if (ewkFrame->isWidget()) {
        WebCore::Widget* widget = toRenderWidget(ewkFrame)->widget();
        if (widget && widget->isFrameView()) {
            WebCore::FrameView* view = static_cast<WebCore::FrameView*>(widget);
            WebCore::RenderView* root = view->frame()->contentRenderer();
            if (root) {
                if (view->layoutPending())
                    view->layout();
                WebCore::RenderLayer* l = root->layer();
                if (l && _ewk_frame_traverse_layers(l, reorderingPluginsData))
                    return true;
            }
        }
    }
    return false;
}

/**
 * Traverse RenderLayers recursively - negative, normal than positive z-order layers
 */
Eina_Bool _ewk_frame_traverse_layers(WebCore::RenderLayer* l, ReorderingPluginsData* reorderingPluginsData)
{
    // Ensure our lists are up-to-date.
    l->updateZOrderLists();
    l->updateNormalFlowList();

    Vector<WebCore::RenderLayer*>* negList = l->negZOrderList();

    if (negList) {
        for (unsigned i = 0; i != negList->size(); ++i) {
            if (_ewk_frame_traverse_layers(negList->at(i), reorderingPluginsData))
                return true;
        }
    }

    if (_ewk_frame_find_plugin_to_reorder(l->renderer(), reorderingPluginsData))
        return true;

    if (Vector<WebCore::RenderLayer*>* normalFlowList = l->normalFlowList()) {
        for (unsigned i = 0; i != normalFlowList->size(); ++i) {
            if (_ewk_frame_traverse_layers(normalFlowList->at(i), reorderingPluginsData))
                return true;
        }
    }

    if (Vector<WebCore::RenderLayer*>* posList = l->posZOrderList()) {
        for (unsigned i = 0; i != posList->size(); ++i) {
            if (_ewk_frame_traverse_layers(posList->at(i), reorderingPluginsData))
                return true;
        }
    }
    return false;
}

void ewk_frame_reorder_plugin(Evas_Object* ewkFrame, WebCore::RenderEmbeddedObject* renderObject)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    WebCore::Frame* frame = smartData->frame;

    if (!frame || !renderObject)
        return;

    WebCore::FrameView* frameView = frame->view();
    if (frameView && frameView->layoutPending())
        frameView->layout();

    frame->document()->updateLayout();

    WebCore::RenderObject* ro = frame->contentRenderer();
    if (!ro)
        return;

    if (ro->hasLayer()) {
        WebCore::RenderLayer* l = toRenderBox(ro)->layer();
        ReorderingPluginsData reorderingPluginsData = { renderObject, 0, false };
        _ewk_frame_traverse_layers(l, &reorderingPluginsData);
    }
}
#endif // ENABLE(TIZEN_EVAS_OBJECT_PLUGIN) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN_ORDER)

/**
 * @internal
 *
 * Creates plugin.
 */
WTF::PassRefPtr<WebCore::Widget> ewk_frame_plugin_create(Evas_Object* ewkFrame, const WebCore::IntSize& pluginSize, WebCore::HTMLPlugInElement* element, const WebCore::KURL& url, const WTF::Vector<WTF::String>& paramNames, const WTF::Vector<WTF::String>& paramValues, const WTF::String& mimeType, bool loadManually)
{
#if ENABLE(NETSCAPE_PLUGIN_API)
    DBG("ewkFrame=%p, size=%dx%d, element=%p, url=%s, mimeType=%s",
        ewkFrame, pluginSize.width(), pluginSize.height(), element,
        url.string().utf8().data(), mimeType.utf8().data());

    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, sd, 0);

    // TODO: emit signal and ask webkit users if something else should be done.
    // like creating another x window (see gtk, it allows users to create
    // GtkPluginWidget.

    WTF::RefPtr<WebCore::PluginView> pluginView = WebCore::PluginView::create
        (sd->frame, pluginSize, element, url, paramNames, paramValues,
        mimeType, loadManually);

    if (pluginView->status() == WebCore::PluginStatusLoadedSuccessfully)
        return pluginView.release();
#endif // #if ENABLE(NETSCAPE_PLUGIN_API)
    return 0;
}

/**
 * Obtains range selections coordinates
 *
 * @param [in] ewkFrame a frame object
 * @param [out] left_handle left selection side coordinates
 * @param [out] right_handle right selection side coordinates
 * @param ewkFrame Frame
 *
 * @return true if a range selection is present and false otherwise
 */
Eina_Bool ewk_frame_selection_handlers_get(Evas_Object* ewkFrame, Eina_Rectangle* left_handle, Eina_Rectangle* right_handle)
{
#if ENABLE(TIZEN_TEXT_SELECTION)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

    if (!smartData->frame->selection()->isRange())
        return false;

    // Is this check necessary? Leaving it for safety.
    WebCore::RenderView* root = smartData->frame->contentRenderer();
    if (!root)
        return false;

    RefPtr<WebCore::Range> selectedRange = smartData->frame->selection()->toNormalizedRange();

    Vector<WebCore::IntRect> rects;
    selectedRange->textRects(rects, true);

    unsigned size = rects.size();
    if (size > 0) {
        if (left_handle)
            *left_handle = rects[0];
        if (right_handle)
            *right_handle = rects[size-1];
        // prevent from selecting zero-length selection
        if (left_handle && right_handle
            && left_handle->x == right_handle->x + right_handle->w
            && left_handle->y == right_handle->y)
            return false;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        if (smartData->cairoScaling) {
            float zoom = smartData->frame->view()->scaleFactor();
            if (left_handle) {
                left_handle->x = float(left_handle->x) * zoom;
                left_handle->y = float(left_handle->y) * zoom;
                left_handle->w = float(left_handle->w) * zoom;
                left_handle->h = float(left_handle->h) * zoom;
            }
            if (right_handle) {
                right_handle->x = float(right_handle->x) * zoom;
                right_handle->y = float(right_handle->y) * zoom;
                right_handle->w = float(right_handle->w) * zoom;
                right_handle->h = float(right_handle->h) * zoom;
            }
        }
#endif
        return true;
    }
#endif
    return false;
}

/**
 * Selects a word at given coordinates and returns position of a selection
 *
 * @param [in] ewkFrame a frame object
 * @param [in] x x coordinates of a point where a word is to be selected
 * @param [in] y y coordinates of a point where a word is to be selected
 * @param [out] left_handle left selection side coordinates
 * @param [out] right_handle right selection side coordinates
 *
 * @return true if a selection was made and false otherwise
 */
Eina_Bool ewk_frame_select_closest_word(Evas_Object* ewkFrame, int x, int y, Eina_Rectangle* left_handle, Eina_Rectangle* right_handle)
{
#if ENABLE(TIZEN_TEXT_SELECTION)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (smartData->cairoScaling) {
        float zoom = smartData->frame->view()->scaleFactor();
        x = float(x) / zoom;
        y = float(y) / zoom;
    }
#endif

    WebCore::FrameSelection* fs = smartData->frame->selection();

    WebCore::IntPoint p(x, y);
    WebCore::VisiblePosition position = smartData->frame->visiblePositionForPoint(p);
    WebCore::VisibleSelection selection(position);

    // This changes just the 'start' and 'end' positions of the VisibleSelection
    selection.expandUsingGranularity(WebCore::WordGranularity);
    
    fs->setSelection(WebCore::VisibleSelection(selection.start(), selection.end()));

    if (fs->isRange()) {
        // This changes just the 'start' and 'end' positions of the VisibleSelection
        // Find handlers positions
        Eina_Bool result = ewk_frame_selection_handlers_get(ewkFrame, left_handle, right_handle);
        if (!result) {
            // Sometimes there is no selected text, but isNone() returns TRUE
            // in this case ewk_frame_selection_handlers_get() returns FALSE and handlers are invalid
            // Workaround - clear the selection.
            // Better solution would be to modify the ewk_frame_select_closest_word()
            // to not select anything in the first place (for example - don't call setSelection()
            // if there is nothing under the cursor).
            fs->clear();
        }

        return result;
    }
#endif
    return false;
}

Eina_Bool ewk_frame_selection_contains(Evas_Object* ewkFrame, int x, int y)
{
#if ENABLE(TIZEN_TEXT_SELECTION)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (smartData->cairoScaling) {
        float zoom = smartData->frame->view()->scaleFactor();
        x = float(x) / zoom;
        y = float(y) / zoom;
    }
#endif

    WebCore::IntPoint p(x, y);

    return smartData->frame->selection()->contains(p);
#else
    LOG_ERROR("TIZEN_TEXT_SELECTION is disabled. \n");
    return false;
#endif
}

/**
 * Sets left side of a range selection
 *
 * @param [in] ewkFrame a frame object
 * @param [in] x x coordinates of left side of a selection
 * @param [in] y y coordinates of left side of a selection
 *
 * @return true if a selection was made and false otherwise
 */
Eina_Bool ewk_frame_selection_left_set(Evas_Object* ewkFrame, int x, int y)
{
#if ENABLE(TIZEN_TEXT_SELECTION)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);


#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (smartData->cairoScaling) {
        float zoom = smartData->frame->view()->scaleFactor();
        x = float(x) / zoom;
        y = float(y) / zoom;
    }
#endif

    WebCore::FrameSelection* frameSelection = smartData->frame->selection();

    if (!frameSelection->isRange())
        return false;

    WebCore::Node* selectionEndNode = frameSelection->end().deprecatedNode();
    if (!selectionEndNode || !selectionEndNode->renderer())
        return false;

    WebCore::IntPoint point(x, y);

    if (selectionEndNode->rendererIsEditable() && !selectionEndNode->rendererIsRichlyEditable()) {
        const int boundariesWidth = 2;

        WebCore::IntRect rect = frameSelection->caretRenderer()->absoluteBoundingBoxRect(true);
        // here we cheat input field that we actually are just inside of if
        if (point.y() < rect.y() + boundariesWidth)
            point.setY(rect.y() + boundariesWidth);
        else if (point.y() >= rect.maxY() - boundariesWidth)
            point.setY(rect.maxY() - boundariesWidth - 1);
    }

    WebCore::VisiblePosition* position = new WebCore::VisiblePosition(smartData->frame->visiblePositionForPoint(point));
    WebCore::Position extent = frameSelection->extent();

    WebCore::Node* newSelectionStartNode = position->deepEquivalent().deprecatedNode();

    // both start and end nodes should be in the same area type: both should be editable or both should be not editable
    // Check if the new position is before the extent's position
    if (newSelectionStartNode
        && selectionEndNode->isContentEditable() == newSelectionStartNode->isContentEditable()
        && WebCore::comparePositions(position->deepEquivalent(), extent) < 0) {
        // Change the 'base' and 'extent' positions to 'start' and 'end' positions.
        // We do it, because without this, the other modification of the selection
        // would destroy the 'start' and/or 'end' positions and set them to
        // the 'base'/'extent' positions accordingly
        WebCore::VisibleSelection sel(frameSelection->start(), frameSelection->end());
        frameSelection->setSelection(sel);

        Eina_Bool oldProhibitsScrolling = smartData->frame->view()->prohibitsScrolling();
        smartData->frame->view()->setProhibitsScrolling(true);

        frameSelection->setBase(*position, WebCore::UserTriggered);

        smartData->frame->view()->setProhibitsScrolling(oldProhibitsScrolling);
        // This forces webkit to show selection
        // smartData->frame->invalidateSelection();

        delete position;
        return true;
    }
    delete position;
#endif
    return false;
}

/**
 * Sets left side of a range selection
 *
 * @param [in] ewkFrame a frame object
 * @param [in] x x coordinates of right side of a selection
 * @param [in] y y coordinates of right side of a selection
 *
 * @return true if a selection was made and false otherwise
 */
Eina_Bool ewk_frame_selection_right_set(Evas_Object* ewkFrame, int x, int y)
{
#if ENABLE(TIZEN_TEXT_SELECTION)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);


#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (smartData->cairoScaling) {
        float zoom = smartData->frame->view()->scaleFactor();
        x = float(x) / zoom;
        y = float(y) / zoom;
    }
#endif
    WebCore::FrameSelection* frameSelection = smartData->frame->selection();

    if (!frameSelection->isRange())
        return false;

    WebCore::Node* selectionStartNode = frameSelection->start().deprecatedNode();
    if (!selectionStartNode || !selectionStartNode->renderer())
        return false;

    WebCore::IntPoint point(x, y);

    if (selectionStartNode->rendererIsEditable() && !selectionStartNode->rendererIsRichlyEditable()) {
        const int boundariesWidth = 2;

        WebCore::IntRect rect = frameSelection->caretRenderer()->absoluteBoundingBoxRect(true);
        // here we cheat input field that we actually are just inside of if
        if (point.y() < rect.y() + boundariesWidth)
            point.setY(rect.y() + boundariesWidth);
        else if (point.y() >= rect.maxY() - boundariesWidth)
            point.setY(rect.maxY() - boundariesWidth - 1);
    }

    WebCore::VisiblePosition* position = new WebCore::VisiblePosition(smartData->frame->visiblePositionForPoint(point));
    WebCore::Position base = frameSelection->base();

    WebCore::Node* newSelectionEndNode = position->deepEquivalent().deprecatedNode();

    // both start and end nodes should be in the same area type: both should be editable or both should be not editable
    // Check if the new position is after the base's position
    if (newSelectionEndNode
        && selectionStartNode->isContentEditable() == newSelectionEndNode->isContentEditable()
        && WebCore::comparePositions(position->deepEquivalent(), base) > 0) {
        // Change the 'base' and 'extent' positions to 'start' and 'end' positions.
        // We do it, because without this, the other modifications of the selection
        // would destroy the 'start' and/or 'end' positions and set them to
        // the 'base'/'extent' positions accordingly
        WebCore::VisibleSelection sel(frameSelection->start(), frameSelection->end());
        frameSelection->setSelection(sel);

        Eina_Bool oldProhibitsScrolling = smartData->frame->view()->prohibitsScrolling();
        smartData->frame->view()->setProhibitsScrolling(true);

        frameSelection->setExtent(*position, WebCore::UserTriggered);

        smartData->frame->view()->setProhibitsScrolling(oldProhibitsScrolling);
        // This forces webkit to show selection
        // smartData->frame->invalidateSelection();

        delete position;
        return true;
    }
    delete position;
#endif
    return false;
}

/**
* Function clears only a range selection leaving caret selection unchanged
*
* @param [in] ewkFrame Frame.
* @return true If selection is cleared, false if clearing selection was not possible
*/

Eina_Bool ewk_frame_selection_range_clear(Evas_Object* ewkFrame)
{
#if ENABLE(TIZEN_TEXT_SELECTION)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

    WebCore::FrameSelection* controller = smartData->frame->selection();
    if (!controller)
        return false;

    if (controller->isRange()) {
        if (controller->isContentEditable()) {
            WebCore::VisiblePosition visiblePos(controller->extent());
            if (visiblePos.isNull())
                return false;
            WebCore::VisibleSelection newSelection = WebCore::VisibleSelection(visiblePos);
            controller->setSelection(newSelection, WebCore::CharacterGranularity);
            controller->setCaretBlinkingSuspended(false);
        } else
            controller->clear();
        return true;
    }
    return false;
#else
    LOG_ERROR("TIZEN_TEXT_SELECTION is disabled. \n");
    return false;
#endif
}

/**
* Function sets caret position to given coordinates
*
* @param [in] ewkFrame Frame.
* @param [in] x x coordinate
* @param [in] y y coordinate
* @return true If setting caret succeeds, false if setting caret was not possible
*/
Eina_Bool ewk_frame_caret_position_set(Evas_Object* ewkFrame, int x, int y)
{
#if ENABLE(TIZEN_TEXT_CARET_HANDLING)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

    WebCore::FrameSelection* controller = smartData->frame->selection();
    if (!controller)
        return false;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (smartData->cairoScaling) {
        float zoom = smartData->frame->view()->scaleFactor();
        x = float(x) / zoom;
        y = float(y) / zoom;
    }
#endif
    WebCore::IntPoint point(x, y);

    WebCore::HitTestResult result = smartData->frame->eventHandler()->hitTestResultAtPoint
            (point, /*allowShadowContent*/ true, /*ignoreClipping*/ true);

    if (result.scrollbar())
        return false;

    WebCore::Node* innerNode = result.innerNode();

    if (!innerNode || !innerNode->renderer())
        return false;

    WebCore::VisiblePosition visiblePos;

    const int boundariesWidth = 2;

    // we check if content is richly editable - because those input field behave other than plain text ones
    // sometimes they may consists a node structure and they need special approach
    if (innerNode->rendererIsRichlyEditable()) {
        // point gets inner node local coordinates
        point = result.localPoint();
        WebCore::IntRect rect = innerNode->renderer()->absoluteBoundingBoxRect(true);

        // it is not the best way to do this, but it is not as slow and it works - so maybe in the future someone
        // will have a better idea how to solve it
        // here we are getting innerNode from HitTestResult - unfortunately this is a kind of high level node
        // in the code below I am trying to obtain low level node - #text - to get its coordinates and size

        // all those getting nodes rects are needed to bypass WebCore's methods of positioning caret when user
        // is clicking outside a node - and cheat WebCore telling it that actually we clicked into input field
        // node, not outside of it
        WebCore::Node* deepInnerNode = innerNode->renderer()->positionForPoint(point).deepEquivalent().deprecatedNode();

        if (!deepInnerNode || !deepInnerNode->renderer())
            return false;

        // so we get a base node rectange
        WebCore::IntRect deepNodeRect = deepInnerNode->renderer()->absoluteBoundingBoxRect(true);

        // we modify our local point to adjust it to base node local coordinates
        point.setX(point.x() + rect.x() - deepNodeRect.x());
        point.setY(point.y() + rect.y() - deepNodeRect.y());

        // if we are outside the rect we cheat, that we are just inside of it
        if (point.y() < 0)
            point.setY(0);
        else if (point.y() >= deepNodeRect.height())
            point.setY(deepNodeRect.height() - 1);

        // visible position created - caret ready to set
        visiblePos = deepInnerNode->renderer()->positionForPoint(point);
        if (visiblePos.isNull())
            return false;
    } else {
        // for plain text input fields we can get only a caret bounding box
        if (!controller->isCaret() || !controller->caretRenderer())
            return false;

        const WebCore::Node* node = controller->start().deprecatedNode();
        if (!node || !node->renderer())
            return false;

        WebCore::IntRect rect = controller->caretRenderer()->absoluteBoundingBoxRect(true);

        // here we also cheat input field that we actually are just inside of if
        if (point.x() < rect.x())
            point.setX(rect.x());
        else if (point.x() > rect.maxX())
            point.setX(rect.maxX());
        if (point.y() < rect.y() + boundariesWidth)
            point.setY(rect.y() + boundariesWidth);
        else if (point.y() >= rect.maxY() - boundariesWidth)
            point.setY(rect.maxY() - boundariesWidth - 1);

        // hit test with fake (adjusted) coordinates
        WebCore::HitTestResult newResult = smartData->frame->eventHandler()->hitTestResultAtPoint
                (point, /*allowShadowContent*/ true, /*ignoreClipping*/ true);

        if (!newResult.isContentEditable())
            return false;

        WebCore::Node* newInnerNode = newResult.innerNode();

        if (!newInnerNode || !newInnerNode->renderer())
            return false;

        // visible position created
        visiblePos = newInnerNode->renderer()->positionForPoint(newResult.localPoint());
        if (visiblePos.isNull())
            return false;
    }

    // create visible selection from visible position
    WebCore::VisibleSelection newSelection = WebCore::VisibleSelection(visiblePos);
    controller->setSelection(newSelection, WebCore::CharacterGranularity);
    // after setting selection caret blinking is suspended by default so we are unsuspedning it
    controller->setCaretBlinkingSuspended(false);

    return true;
#else
    LOG_ERROR("TIZEN_TEXT_CARET_HANDLING is disabled. \n");
    return false;
#endif
}

/**
* Function gets current text caret coordinates
*
* @param [in] ewkFrame Frame.
* @param [out] x x coordinate
* @param [out] y y coordinate
* @param [out] width caret width
* @param [out] height caret height
* @return true if caret position was retrieved correctly, false if retrieving carer position was not possible
*/
Eina_Bool ewk_frame_caret_position_get(Evas_Object* ewkFrame, int* x, int* y, int* width, int* height)
{
#if ENABLE(TIZEN_TEXT_CARET_HANDLING)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(x, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(y, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(width, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(height, false);

    WebCore::FrameSelection* controller = smartData->frame->selection();
    if (!controller)
        return false;

    WebCore::Node* node = controller->start().deprecatedNode();
    if (!node || !node->renderer() || !node->isContentEditable())
        return false;

    WebCore::IntRect rect;

    if (controller->isCaret())
        rect = controller->absoluteCaretBounds();
    else
        return false;

    *x = rect.x();
    *y = rect.y();
    *width = rect.width();
    *height = rect.height();

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (smartData->cairoScaling) {
        float zoom = smartData->frame->view()->scaleFactor();
        *x = float(*x) * zoom;
        *y = float(*y) * zoom;
        *height = float(*height) * zoom;
        *width = float(*width) * zoom;
    }
#endif
    return true;
#else
    LOG_ERROR("TIZEN_TEXT_CARET_HANDLING is disabled. \n");
    return false;
#endif
}

/**
 * Queries if the given points are located in the same paragraph.
 *
 * @param ewkFrame frame smart object
 * @param x1 the horizontal postion of first point
 * @param y1 the vertical postion of first point
 * @param x2 the horizontal position of second point
 * @param y2 the vertical position of second point
 *
 * @return @c true if the points are located in the same paragraph, @c false if not or on failure
 */
Eina_Bool ewk_frame_points_in_same_paragraph_get(Evas_Object* ewkFrame, int x1, int y1, int x2, int y2)
{
#if ENABLE(TIZEN_PARAGRAPH_SELECTION)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (smartData->cairoScaling) {
        float zoom = smartData->frame->view()->scaleFactor();
        x1 = x1 / zoom;
        y1 = y1 / zoom;
        x2 = x2 / zoom;
        y2 = y2 / zoom;
    }
#endif

    WebCore::IntPoint p1(x1, y1);
    WebCore::IntPoint p2(x2, y2);

    return inSameParagraph(smartData->frame->visiblePositionForPoint(p1, true), smartData->frame->visiblePositionForPoint(p2, true));
#else
    LOG_ERROR("TIZEN_PARAGRAPH_SELECTION is disabled. \n");
    return false;
#endif
}

/**
 * Gets paragraph as a rectangle for the given point.
 *
 * @param [in] ewkFrame frame smart object
 * @param [in] x the horizontal postion to get paragraph
 * @param [in] y the vertical postion to get paragraph
 * @param [out] paragraph_rect the pointer to store paragraph, must @b not be @c 0
 *
 * @return @c true on success or false on failure
 */
Eina_Bool ewk_frame_paragraph_rect_get(Evas_Object* ewkFrame, int x, int y, Eina_Rectangle* paragraph_rect)
{
#if ENABLE(TIZEN_PARAGRAPH_SELECTION)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(paragraph_rect, false);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (smartData->cairoScaling) {
        float zoom = smartData->frame->view()->scaleFactor();
        x = x / zoom;
        y = y / zoom;
    }
#endif

    WebCore::IntPoint p(x, y);

    WebCore::VisiblePosition position_start = startOfParagraph(smartData->frame->visiblePositionForPoint(p, true));
    WebCore::VisiblePosition position_end = endOfParagraph(smartData->frame->visiblePositionForPoint(p, true));
    paragraph_rect->x = position_start.absoluteCaretBounds().x();
    paragraph_rect->y = position_start.absoluteCaretBounds().y();
    paragraph_rect->w = position_end.absoluteCaretBounds().x() - paragraph_rect->x;
    paragraph_rect->h = position_end.absoluteCaretBounds().y() - paragraph_rect->y;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (smartData->cairoScaling) {
        float zoom = smartData->frame->view()->scaleFactor();
        paragraph_rect->x = float(paragraph_rect->x) * zoom;
        paragraph_rect->y = float(paragraph_rect->y) * zoom;
        paragraph_rect->w = float(paragraph_rect->w) * zoom;
        paragraph_rect->h = float(paragraph_rect->h) * zoom;
    }
#endif
    return true;

#else
    LOG_ERROR("TIZEN_PARAGRAPH_SELECTION is disabled. \n");
    return false;
#endif
}

Eina_Bool ewk_frame_focus_ring_invalidate(Evas_Object *ewkFrame)
{
#if ENABLE(TIZEN_FOCUS_RING)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

    WebCore::Node* pressNode = smartData->frame->eventHandler()->mousePressNode();
    if (!pressNode)
        return false;

    for (WebCore::RenderObject* renderer = pressNode->renderer(); renderer; renderer = renderer->parent()) {
        if (renderer->style() && renderer->style()->outlineStyleIsAuto()) {
            renderer->style()->setOutlineStyle(WebCore::BNONE);
            renderer->style()->setOutlineStyleIsAuto(WebCore::AUTO_OFF);
            renderer->repaint(true);
            break;
        }
    }
    return true;
#else
    return false;
#endif
}

/**
 * Gets paragraph selection rectangle containing already selected text
 *
 * @param [in] ewkFrame frame smart object
 * @param [out] paragraph_rect the pointer to store paragraph, must @b not be @c 0
 *
 * @return @c true on success or false on failure
 */
Eina_Bool ewk_frame_paragraph_selection_rect_get(Evas_Object* ewkFrame, Eina_Rectangle* paragraph_rect)
{
#if ENABLE(TIZEN_PARAGRAPH_SELECTION)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(smartData->frame, false);

    if (!smartData->frame->selection()->isRange())
        return false;

    // Is this check necessary? Leaving it for safety.
    WebCore::RenderView* root = smartData->frame->contentRenderer();
    if (!root)
        return false;

    RefPtr<WebCore::Range> selectedRange = smartData->frame->selection()->toNormalizedRange();

    Vector<WebCore::IntRect> rects;
    selectedRange->textRects(rects, true);
    // It looks like this must be improved as WebCore is able to return different data using the same selection!

    unsigned size = rects.size();
    paragraph_rect->x = rects[0].x();
    paragraph_rect->y = rects[0].y();
    int x2 = rects[0].x() + rects[0].width();
    int y2 = rects[0].y() + rects[0].height();

    for (int i = 0; i < size; i++) {
        if (rects[i].x() < paragraph_rect->x)
            paragraph_rect->x = rects[i].x();
        if (rects[i].y() < paragraph_rect->y)
            paragraph_rect->y = rects[i].y();
        if (x2 < rects[i].x() + rects[i].width())
            x2 = rects[i].x() + rects[i].width();
        if (y2 < rects[i].y() + rects[i].height())
            y2 = rects[i].y() + rects[i].height();
     }

     paragraph_rect->w = x2 - paragraph_rect->x;
     paragraph_rect->h = y2 - paragraph_rect->y;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (smartData->cairoScaling) {
        float zoom = smartData->frame->view()->scaleFactor();
        paragraph_rect->x = float(paragraph_rect->x) * zoom;
        paragraph_rect->y = float(paragraph_rect->y) * zoom;
        paragraph_rect->w = float(paragraph_rect->w) * zoom;
        paragraph_rect->h = float(paragraph_rect->h) * zoom;
    }
#endif
    return true;
#else
    LOG_ERROR("TIZEN_PARAGRAPH_SELECTION is disabled. \n");
    return false;
#endif
}

/**
 * @internal
 * Reports submit button clicked.
 *
 * Emits signal: "submit,clicked".
 */
void ewk_frame_submit_clicked(Evas_Object* ewkFrame, const char* username, const char* password, const char* url)
{
#if ENABLE(TIZEN_PASSWORD_MANAGER)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->frame);

    const char* tab[3];
    tab[0] = username;
    tab[1] = password;
    tab[2] = url;

    evas_object_smart_callback_call(ewkFrame, "submit,clicked", tab);
#else
    LOG_ERROR("TIZEN_PASSWORD_MANAGER is disabled. \n");
#endif
}

void ewk_frame_geolocation_allowed_set(Evas_Object* ewkFrame, Eina_Bool allowed)
{
#if ENABLE(TIZEN_GEOLOCATION)
    WebCore::Frame* frame = ewk_frame_core_get(ewkFrame);
    if (!frame)
        return;

    if (!frame->domWindow() || !frame->domWindow()->navigator())
        return;

    WebCore::Geolocation* geolocation = frame->domWindow()->navigator()->geolocation();
    if (geolocation)
        geolocation->setIsAllowed(allowed);
#endif
}

#if ENABLE(TIZEN_WEBKIT_EFL_DRT)
/**
 * Returns counter value for element
 *
 * @param ewkFrame Frame
 * @param element_id element id
 *
 * @return returns newly-allocated string or NULL on error
 */
char *ewk_frame_counter_value_by_element_id_get(const Evas_Object *ewkFrame, const char *element_id)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    WebCore::Element *element = smartData->frame->document()->getElementById(WTF::AtomicString(element_id));
    if (!element)
        return 0;

    return strdup(WebCore::counterValueForElement(element).utf8().data());
}

/**
 * Dumps webpage's layout as a plain text
 *
 * @param ewkFrame Frame
 *
 * @return returns newly-allocated string or NULL on error
*/
WTF::String ewk_frame_inner_text_get(const Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, WTF::String());

    WebCore::FrameView *frameView = smartData->frame->view();
    if (frameView && frameView->layoutPending())
        frameView->layout();

    WebCore::Element *documentElement = smartData->frame->document()->documentElement();
    if (!documentElement)
        return String();

    return documentElement->innerText();
}

/**
 * Dumps webpage's layout as a tree representation
 *
 * @param ewkFrame Frame
 *
 * @return returns newly-allocated string or NULL on error
 */
char *ewk_frame_render_tree_dump_get(const Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    WebCore::FrameView *frameView = smartData->frame->view();
    if (frameView && frameView->layoutPending())
        frameView->layout();

    return strdup(WebCore::externalRepresentation(smartData->frame).utf8().data());
}

/**
 * Returns child frames if exists
 *
 * @param ewkFrame Frame
 *
 * @return returns list of child frames, or @c NULL empty list. After use,
 * list nodes should be freed, but not the data as it is owned by WebCore.
 */
Eina_List *ewk_frame_children_get(const Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    Eina_List *childFrames = 0;

    for (unsigned index = 0; index < smartData->frame->tree()->childCount(); index++) {
        WebCore::Frame *childFrame = smartData->frame->tree()->child(index);
        WebCore::FrameLoaderClientEfl *client = static_cast<WebCore::FrameLoaderClientEfl*>(childFrame->loader()->client());
        if (!client)
            continue;
        childFrames = eina_list_append(childFrames, client->webFrame());
    }

    return childFrames;
}

/**
 * Returns number of page element
 *
 * @param ewkFrame Frame
 * @param element_id element id
 * @param pageWidth page width
 * @param pageHeight page height
 *
 * @return number of page element or @c 0 on error
 */
int ewk_frame_page_number_by_element_id_get(const Evas_Object *ewkFrame, const char *element_id, float pageWidth, float pageHeight)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    WebCore::Element *element = smartData->frame->document()->getElementById(WTF::AtomicString(element_id));
    if (!element)
        return 0;

    return WebCore::PrintContext::pageNumberForElement(element, WebCore::FloatSize(pageWidth, pageHeight));
}

/**
 * Returns number of pages
 *
 * @param ewkFrame Frame
 * @param pageWidth page width
 * @param pageHeight page height
 *
 * @return returns number of pages or 0 on error
 */
int ewk_frame_page_number_get(const Evas_Object *ewkFrame, float pageWidth, float pageHeight)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    return WebCore::PrintContext::numberOfPages(smartData->frame, WebCore::FloatSize(pageWidth, pageHeight));
}

/**
 * Set pause on frame's animation
 *
 * @param name name
 * @param element_id element id
 * @double time time
 *
 * @return returns @c TRUE if animation was paused, @c FALSE otherwise
 */
Eina_Bool ewk_frame_animation_pause(const Evas_Object *ewkFrame, const char *name, const char *elementId, double time)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    WebCore::Element *element = smartData->frame->document()->getElementById(WTF::AtomicString(elementId));
    if (!element || !element->renderer())
        return false;

    return smartData->frame->animation()->pauseAnimationAtTime(element->renderer(), WTF::AtomicString(name), time);
}

/**
 * Pause transition
 *
 * @param ewkFrame Frame
 * @param name
 * @param elementId
 * @param time
 *
 * @return returns @c TRUE if CSS transition was paused, @c FALSE otherwise
 */
Eina_Bool ewk_frame_transition_pause(const Evas_Object *ewkFrame, const char *name, const char *elementId, double time)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    WebCore::Element *element = smartData->frame->document()->getElementById(WTF::AtomicString(elementId));
    if (!element || !element->renderer())
        return false;

    return smartData->frame->animation()->pauseTransitionAtTime(element->renderer(), WTF::AtomicString(name), time);
}

/**
 * Pause svg animation
 *
 * @param ewkFrame Frame
 * @param animationId
 * @param elementId
 * @param time
 *
 * @return returns @c TRUE if SVG animation was paused, @c FALSE otherwise
 */
Eina_Bool ewk_frame_svg_animation_pause(const Evas_Object *ewkFrame, const char *animationId, const char *elementId, double time)
{
#if ENABLE(SVG)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    WebCore::Document *document = smartData->frame->document();
    if (!document && !document->svgExtensions())
        return false;

    WebCore::Element *element = document->getElementById(WTF::AtomicString(animationId));
    if (!element && !WebCore::SVGSMILElement::isSMILElement(element))
        return false;

    return document->accessSVGExtensions()->sampleAnimationAtTime(elementId, static_cast<WebCore::SVGSMILElement*>(element), time);
#else
    return false;
#endif
}

/**
 * Returns number of active animations
 *
 * @param ewkFrame Frame
 *
 * @return returns number of active animations, or @c 0 if something went wrong
 */
unsigned ewk_frame_animation_active_number_get(const Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    WebCore::AnimationController *aController = smartData->frame->animation();
    if (!aController)
        return false;

    return aController->numberOfActiveAnimations(smartData->frame->document());
}

/**
 * Suspend animations.
 *
 * @param ewkFrame Frame
 */
void ewk_frame_animation_suspend(const Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);

    WebCore::AnimationController *aController = smartData->frame->animation();
    if (aController)
        aController->suspendAnimations();
}

/**
 * Resume animations.
 *
 * @param ewkFrame Frame
 */
void ewk_frame_animation_resume(const Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);

    WebCore::AnimationController *aController = smartData->frame->animation();
    if (aController)
        aController->resumeAnimations();
}

/**
 * Gets response MIME type
 *
 * @param ewkFrame Frame
 *
 * @return returns newly-allocated string or NULL on error.
 */
char *ewk_frame_response_mime_type_get(const Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    WebCore::DocumentLoader *docLoader = smartData->frame->loader()->documentLoader();
    if (!docLoader)
        return 0;

    WTF::String mimeType = docLoader->responseMIMEType();
    if (mimeType.length() > 0)
        return strdup(mimeType.utf8().data());

    return 0;
}

/**
 * Clears the opener for a given frame;
 *
 * @param ewkFrame Frame
 */
void ewk_frame_opener_clear(const Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);

    if (smartData->frame)
        smartData->frame->loader()->setOpener(0);
}

/**
 * Gets the rectangle for the current selection.
 *
 * @param ewkFrame Frame
 * @param x Pointer to rectangle's x
 * @param y Pointer to rectangle's y
 * @param width Pointer to rectangle's width
 * @param width Pointer to rectangle's height
 * @return true if successful, false otherwise
 */
Eina_Bool ewk_frame_selection_rectangle_get(const Evas_Object *ewkFrame, int *x, int *y, int *width, int *height)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, false);

    if (!smartData->frame)
        return false;

    WebCore::IntRect bounds = enclosingIntRect(smartData->frame->selection()->bounds());
    if (x)
        *x = bounds.x();
    if (y)
        *y = bounds.y();
    if (width)
        *width = bounds.width();
    if (height)
        *height = bounds.height();

    return true;
}

/**
 * @internal
 */
unsigned int ewk_frame_pending_unload_event_count_get(const Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);

    return smartData->frame->domWindow()->pendingUnloadEventListeners();
}

/**
 * @internal
 */
WTF::String ewk_frame_suitable_drt_name_get(const Evas_Object *ewkFrame)
{
    // Compare with "WebKit/Tools/DumpRenderTree/mac/FrameLoadDelegate.mm
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, WTF::String());

    const String frameName(ewk_frame_name_get(ewkFrame));

    if (ewkFrame == ewk_view_frame_main_get(smartData->view)) {
        if (!frameName.isEmpty())
            return WTF::String("main frame \"") + frameName + WTF::String("\"");

        return WTF::String("main frame");
    }

    if (!frameName.isEmpty())
        return WTF::String("frame \"") + frameName + WTF::String("\"");

    return WTF::String("frame (anonymous)");
}

/**
 * @internal
 * Clear the name associated with the given frame.
 *
 * The name can be set by a page if it changes the window.name attribute, for example.
 *
 * @param ewkFrame The ewk frame to act upon.
 */
void ewk_frame_name_clear(Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    smartData->frame->tree()->clearName();
}

#endif

void ewk_frame_virtual_mouse_down_position_set(Evas_Object* ewkFrame, int x, int y)
{
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL)
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    EINA_SAFETY_ON_NULL_RETURN(smartData->frame);

    if (ewk_frame_zoom_cairo_scaling_get(ewkFrame)) {
        float zoom = ewk_frame_page_zoom_get(ewkFrame);
        x /= zoom;
        y /= zoom;
    }

    smartData->frame->eventHandler()->setVirtualMousePressNode(WebCore::IntPoint(x, y));
#endif
}

/**
 * @internal
 * Defines whether the frame has displayed mixed content.
 *
 * When a frame has displayed mixed content, the currently loaded URI is secure (HTTPS) but it has
 * loaded and displayed a resource, such as an image, from an insecure (HTTP) source.
 *
 * @param hasDisplayed Do or do not clear the flag from the frame. If @c true, the container view
 *                     is also notified and it then emits the "mixedcontent,displayed" signal.         
 *
 * Emits signal: "mixedcontent,displayed" with no parameters when @p hasDisplayed is @c true.
 */
void ewk_frame_mixed_content_displayed_set(Evas_Object* ewkFrame, bool hasDisplayed)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    smartData->hasDisplayedMixedContent = hasDisplayed;

    if (hasDisplayed) {
        ewk_view_mixed_content_displayed_set(smartData->view, true);
        evas_object_smart_callback_call(ewkFrame, "mixedcontent,displayed", 0);
    }
}

/**
 * @internal
 * Defines whether the frame has run mixed content.
 *
 * When a frame has run mixed content, the currently loaded URI is secure (HTTPS) but it has
 * loaded and run a resource, such as a script, from an insecure (HTTP) source.
 *
 * @param hasDisplayed Do or do not clear the flag from the frame. If @c true, the container view
 *                     is also notified and it then emits the "mixedcontent,run" signal.
 *
 * Emits signal: "mixedcontent,run" with no parameters when @p hasRun is @c true.
 */
void ewk_frame_mixed_content_run_set(Evas_Object* ewkFrame, bool hasRun)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData);
    smartData->hasRunMixedContent = hasRun;

    if (hasRun) {
        ewk_view_mixed_content_run_set(smartData->view, true);
        evas_object_smart_callback_call(ewkFrame, "mixedcontent,run", 0);
    }
}

namespace EWKPrivate {

WebCore::Frame *coreFrame(const Evas_Object *ewkFrame)
{
    EWK_FRAME_SD_GET_OR_RETURN(ewkFrame, smartData, 0);
    return smartData->frame;
}

Evas_Object* kitFrame(const WebCore::Frame* coreFrame)
{
    if (!coreFrame)
        return 0;

    WebCore::FrameLoaderClientEfl* frameLoaderClient = _ewk_frame_loader_efl_get(coreFrame);
    if (!frameLoaderClient)
        return 0;

    return frameLoaderClient->webFrame();
}

} // namespace EWKPrivate

