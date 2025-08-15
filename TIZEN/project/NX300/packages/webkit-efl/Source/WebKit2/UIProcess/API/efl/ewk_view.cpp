/*
   Copyright (C) 2011 Samsung Electronics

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

#include "config.h"
#include "ewk_view.h"

#if OS(TIZEN)
#include "DrawingAreaProxyImpl.h"
#endif // #if OS(TIZEN)
#include "NativeWebKeyboardEvent.h"
#include "NativeWebMouseEvent.h"
#include "NativeWebWheelEvent.h"
#include "PageClientImpl.h"
#include "WKAPICast.h"
#if OS(TIZEN)
#include "ewk_option.h"
#include "ewk_private.h"
#include <Ecore.h>
#include <Ecore_Evas.h>
#include <Elementary.h>

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
#include <Ecore_X.h>
#endif

#if ENABLE(TIZEN_GESTURE)
#include "GestureProcessor.h"
#endif

#if ENABLE(TOUCH_EVENTS)
#include "NativeWebTouchEvent.h"
#include "WebEvent.h"
#endif
#endif // #if OS(TIZEN)

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
#include "ewk_util.h"
#endif

using namespace WebKit;
using namespace WebCore;

static const char EWK_VIEW_TYPE_STR[] = "EWK2_View";

struct _Ewk_View_Private_Data {
    OwnPtr<PageClientImpl> pageClient;
#if OS(TIZEN)
#if USE_EDJ_PICKER
    Evas_Object* picker;
#endif

    struct {
        int count;
        int position;
    } formNavigation;

#if ENABLE(TIZEN_GESTURE)
    OwnPtr<GestureProcessor> gestureProcessor;
#if ENABLE(TOUCH_EVENTS)
    Ecore_Animator* touchAnimator;
#endif
#endif
#endif // #if OS(TIZEN)
};

#if OS(TIZEN)
#define READABLE_SCALE_FACTOR 1.0
#endif // #if OS(TIZEN)

#define EWK_VIEW_TYPE_CHECK(ewkView, result)                                   \
    bool result = true;                                                        \
    do {                                                                       \
        const char* _tmp_otype = evas_object_type_get(ewkView);                \
        const Evas_Smart* _tmp_s = evas_object_smart_smart_get(ewkView);       \
        if (EINA_UNLIKELY(!_tmp_s)) {                                          \
            EINA_LOG_CRIT                                                      \
                ("%p (%s) is not a smart object!",                             \
                 ewkView, _tmp_otype ? _tmp_otype : "(null)");                 \
            result = false;                                                    \
        }                                                                      \
        const Evas_Smart_Class* _tmp_sc = evas_smart_class_get(_tmp_s);        \
        if (EINA_UNLIKELY(!_tmp_sc)) {                                         \
            EINA_LOG_CRIT                                                      \
                ("%p (%s) is not a smart object!",                             \
                 ewkView, _tmp_otype ? _tmp_otype : "(null)");                 \
            result = false;                                                    \
        }                                                                      \
        if (EINA_UNLIKELY(_tmp_sc->data != EWK_VIEW_TYPE_STR)) {               \
            EINA_LOG_CRIT                                                      \
                ("%p (%s) is not of an ewk_view (need %p, got %p)!",           \
                 ewkView, _tmp_otype ? _tmp_otype : "(null)",                  \
                 EWK_VIEW_TYPE_STR, _tmp_sc->data);                            \
            result = false;                                                    \
        }                                                                      \
    } while (0)

#define EWK_VIEW_SD_GET(ewkView, smartData)                                    \
    EWK_VIEW_TYPE_CHECK(ewkView, _tmp_result);                                 \
    Ewk_View_Smart_Data* smartData = 0;                                        \
    if (_tmp_result)                                                           \
        smartData = (Ewk_View_Smart_Data*)evas_object_smart_data_get(ewkView);

#define EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, ...)                     \
    EWK_VIEW_SD_GET(ewkView, smartData);                                       \
    if (!smartData) {                                                          \
        EINA_LOG_CRIT("no smart data for object %p (%s)",                      \
                 ewkView, evas_object_type_get(ewkView));                      \
        return __VA_ARGS__;                                                    \
    }

#define EWK_VIEW_PRIV_GET(smartData, priv)                                     \
    Ewk_View_Private_Data* priv = smartData->priv

#define EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, ...)                      \
    if (!smartData) {                                                          \
        EINA_LOG_CRIT("smart data is null");                                   \
        return __VA_ARGS__;                                                    \
    }                                                                          \
    EWK_VIEW_PRIV_GET(smartData, priv);                                        \
    if (!priv) {                                                               \
        EINA_LOG_CRIT("no private data for object %p (%s)",                    \
                 smartData->self, evas_object_type_get(smartData->self));      \
        return __VA_ARGS__;                                                    \
    }

static void _ewk_view_smart_changed(Ewk_View_Smart_Data* smartData)
{
    if (smartData->changed.any)
        return;
    smartData->changed.any = true;
    evas_object_smart_changed(smartData->self);
}

#if USE_EDJ_PICKER
static void _ewk_view_picker_done(void *data, Evas_Object *obj, const char *emission, const char *source);
#endif

// Default Event Handling.
static Eina_Bool _ewk_view_smart_focus_in(Ewk_View_Smart_Data* smartData)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false)

#if OS(TIZEN)
    priv->pageClient->setViewFocused(true);
#endif // #if OS(TIZEN)
    priv->pageClient->page()->viewStateDidChange(WebPageProxy::ViewIsFocused | WebPageProxy::ViewWindowIsActive);
    return true;
}

static Eina_Bool _ewk_view_smart_focus_out(Ewk_View_Smart_Data* smartData)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false)

#if OS(TIZEN)
    priv->pageClient->setViewFocused(false);
#endif // #if OS(TIZEN)
    priv->pageClient->page()->viewStateDidChange(WebPageProxy::ViewWindowIsActive);
    return true;
}

static Eina_Bool _ewk_view_smart_mouse_wheel(Ewk_View_Smart_Data* smartData, const Evas_Event_Mouse_Wheel* wheelEvent)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false)

    Evas_Point position = {smartData->view.x, smartData->view.y};
    priv->pageClient->page()->handleWheelEvent(NativeWebWheelEvent(wheelEvent, &position));
    return true;
}

static Eina_Bool _ewk_view_smart_mouse_down(Ewk_View_Smart_Data* smartData, const Evas_Event_Mouse_Down* downEvent)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false)

#if OS(TIZEN)
    priv->pageClient->handleInputMethodMousePress();
#endif // #if OS(TIZEN)

    Evas_Point position = {smartData->view.x, smartData->view.y};
    priv->pageClient->page()->handleMouseEvent(NativeWebMouseEvent(downEvent, &position));
    return true;
}

static Eina_Bool _ewk_view_smart_mouse_up(Ewk_View_Smart_Data* smartData, const Evas_Event_Mouse_Up* upEvent)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false)

    Evas_Point position = {smartData->view.x, smartData->view.y};
    priv->pageClient->page()->handleMouseEvent(NativeWebMouseEvent(upEvent, &position));
    return true;
}

static Eina_Bool _ewk_view_smart_mouse_move(Ewk_View_Smart_Data* smartData, const Evas_Event_Mouse_Move* moveEvent)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false)

    Evas_Point position = {smartData->view.x, smartData->view.y};
    priv->pageClient->page()->handleMouseEvent(NativeWebMouseEvent(moveEvent, &position));
    return true;
}

static Eina_Bool _ewk_view_smart_key_down(Ewk_View_Smart_Data* smartData, const Evas_Event_Key_Down* downEvent)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false)

    priv->pageClient->page()->handleKeyboardEvent(NativeWebKeyboardEvent(downEvent));
    return true;
}

static Eina_Bool _ewk_view_smart_key_up(Ewk_View_Smart_Data* smartData, const Evas_Event_Key_Up* upEvent)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false)

    priv->pageClient->page()->handleKeyboardEvent(NativeWebKeyboardEvent(upEvent));
    return true;
}

// Event Handling.
static void _ewk_view_on_focus_in(void* data, Evas* canvas, Evas_Object* ewkView, void* eventInfo)
{
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->focus_in);
    smartData->api->focus_in(smartData);
}

static void _ewk_view_on_focus_out(void* data, Evas* canvas, Evas_Object* ewkView, void* eventInfo)
{
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->focus_out);
    smartData->api->focus_out(smartData);
#if USE_EDJ_PICKER
    _ewk_view_picker_done(ewkView, 0, 0, 0);
#endif
}

static void _ewk_view_on_mouse_wheel(void* data, Evas* canvas, Evas_Object* ewkView, void* eventInfo)
{
    Evas_Event_Mouse_Wheel* wheelEvent = static_cast<Evas_Event_Mouse_Wheel*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->mouse_wheel);
    smartData->api->mouse_wheel(smartData, wheelEvent);
}

#if ENABLE(TOUCH_EVENTS)
static void _ewk_view_touch_event_handle(Ewk_View_Smart_Data* smartData, WebEvent::Type type)
{
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    unsigned int id;
    Evas_Coord x;
    Evas_Coord y;
    WebPlatformTouchPoint::TouchPointState state = static_cast<WebPlatformTouchPoint::TouchPointState>(0);

    int count = evas_touch_point_list_count(smartData->base.evas);
    Vector<WebPlatformTouchPoint> touchPoints;
    for (int i = 0; i < count; ++i) {
        id = static_cast<unsigned>(evas_touch_point_list_nth_id_get(smartData->base.evas, i));
        evas_touch_point_list_nth_xy_get(smartData->base.evas, i, &x, &y);
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
        float revertScale = 1 / priv->pageClient->scaleFactor();
        IntPoint scrollPosition = priv->pageClient->scrollPosition();
        x = (scrollPosition.x() + (x - smartData->view.x)) * revertScale + smartData->view.x;
        y = (scrollPosition.y() + (y - smartData->view.y)) * revertScale + smartData->view.y;
#endif

        switch (evas_touch_point_list_nth_state_get(smartData->base.evas, i)) {
        case EVAS_TOUCH_POINT_UP:
            state = WebPlatformTouchPoint::TouchReleased;
            break;
        case EVAS_TOUCH_POINT_MOVE:
            state = WebPlatformTouchPoint::TouchMoved;
            break;
        case EVAS_TOUCH_POINT_DOWN:
            state = WebPlatformTouchPoint::TouchPressed;
            break;
        case EVAS_TOUCH_POINT_STILL:
            state = WebPlatformTouchPoint::TouchStationary;
            break;
        case EVAS_TOUCH_POINT_CANCEL:
            state = WebPlatformTouchPoint::TouchCancelled;
            break;
        default:
            ASSERT_NOT_REACHED();
            break;
        }

        touchPoints.append(WebPlatformTouchPoint(id, state, IntPoint(x, y), IntPoint(x - smartData->view.x, y - smartData->view.y)));
    }

    priv->pageClient->page()->handleTouchEvent(NativeWebTouchEvent(type, touchPoints, smartData->base.evas, ecore_time_get()));
}

static Eina_Bool _ewk_view_touch_animator(void *data)
{
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    _ewk_view_touch_event_handle(smartData, WebEvent::TouchMove);
    return ECORE_CALLBACK_RENEW;
}
#endif

static void _ewk_view_on_mouse_down(void* data, Evas* canvas, Evas_Object* ewkView, void* eventInfo)
{
#if ENABLE(TIZEN_GESTURE)
#if ENABLE(TOUCH_EVENTS)
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    // Start touchAnimator if current number of touch is one.
    if (evas_touch_point_list_count(smartData->base.evas) == 1) {
        priv->gestureProcessor->setEnableGesture(false);
        if (priv->touchAnimator)
            ecore_animator_del(priv->touchAnimator);
        priv->touchAnimator = ecore_animator_add(_ewk_view_touch_animator, data);
    }
    _ewk_view_touch_event_handle(smartData, WebEvent::TouchStart);
#endif
#else
    Evas_Event_Mouse_Down* downEvent = static_cast<Evas_Event_Mouse_Down*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->mouse_down);
    smartData->api->mouse_down(smartData, downEvent);
#endif
}

static void _ewk_view_on_mouse_up(void* data, Evas* canvas, Evas_Object* ewkView, void* eventInfo)
{
    Evas_Event_Mouse_Up* upEvent = static_cast<Evas_Event_Mouse_Up*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
#if OS(TIZEN)
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    evas_object_focus_set(smartData->self, true);
#if ENABLE(TIZEN_GESTURE) && ENABLE(TOUCH_EVENTS)
    // Stop touchAnimator if current number of touch is one.
    if (evas_touch_point_list_count(smartData->base.evas) == 1 && priv->touchAnimator) {
        ecore_animator_del(priv->touchAnimator);
        priv->touchAnimator = 0;
    }
    _ewk_view_touch_event_handle(smartData, WebEvent::TouchEnd);
    priv->gestureProcessor->processDelayedTap(upEvent->canvas.x, upEvent->canvas.y, upEvent->timestamp);
#endif
#else
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->mouse_up);
    smartData->api->mouse_up(smartData, upEvent);
#endif // #if OS(TIZEN)
}

static void _ewk_view_on_mouse_move(void* data, Evas* canvas, Evas_Object* ewkView, void* eventInfo)
{
#if !ENABLE(TIZEN_GESTURE)
    Evas_Event_Mouse_Move* moveEvent = static_cast<Evas_Event_Mouse_Move*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->mouse_move);
    smartData->api->mouse_move(smartData, moveEvent);
#endif
}

#if ENABLE(TIZEN_GESTURE) && ENABLE(TOUCH_EVENTS)
static void _ewk_view_on_multi_down(void* data, Evas* e, Evas_Object* o, void* event_info)
{
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    _ewk_view_touch_event_handle(smartData, WebEvent::TouchStart);
}

static void _ewk_view_on_multi_up(void* data, Evas* e, Evas_Object* o, void* event_info)
{
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    // Stop touchAnimator if current number of touch is one.
    if (evas_touch_point_list_count(smartData->base.evas) == 1 && priv->touchAnimator) {
        ecore_animator_del(priv->touchAnimator);
        priv->touchAnimator = 0;
    }
    _ewk_view_touch_event_handle(smartData, WebEvent::TouchEnd);
}
#endif

static void _ewk_view_on_key_down(void* data, Evas* canvas, Evas_Object* ewkView, void* eventInfo)
{
    Evas_Event_Key_Down* downEvent = static_cast<Evas_Event_Key_Down*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);

#if OS(TIZEN)
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    Ecore_IMF_Event IMFEvent;
    ecore_imf_evas_event_key_down_wrap(downEvent, &IMFEvent.key_down);
    if (ecore_imf_context_filter_event(priv->pageClient->getIMFContext(), ECORE_IMF_EVENT_KEY_DOWN, &IMFEvent))
        return;
#endif // #if OS(TIZEN)

    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->key_down);
    smartData->api->key_down(smartData, downEvent);
}

static void _ewk_view_on_key_up(void* data, Evas* canvas, Evas_Object* ewkView, void* eventInfo)
{
    Evas_Event_Key_Up* upEvent = static_cast<Evas_Event_Key_Up*>(eventInfo);
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(data);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api);
    EINA_SAFETY_ON_NULL_RETURN(smartData->api->key_up);
    smartData->api->key_up(smartData, upEvent);
}

static Evas_Smart_Class g_parentSmartClass = EVAS_SMART_CLASS_INIT_NULL;

static Ewk_View_Private_Data* _ewk_view_priv_new(Ewk_View_Smart_Data* smartData)
{
    Ewk_View_Private_Data* priv =
        static_cast<Ewk_View_Private_Data*>(calloc(1, sizeof(Ewk_View_Private_Data)));
    if (!priv) {
        EINA_LOG_CRIT("could not allocate Ewk_View_Private_Data");
        return 0;
    }

    return priv;
}

static void _ewk_view_priv_del(Ewk_View_Private_Data* priv)
{
    if (!priv)
        return;

    priv->pageClient = nullptr;
#if ENABLE(TIZEN_GESTURE)
    priv->gestureProcessor = nullptr;
#if ENABLE(TOUCH_EVENTS)
    if (priv->touchAnimator)
        ecore_animator_del(priv->touchAnimator);
#endif
#endif
#if USE_EDJ_PICKER
    evas_object_del(priv->picker);
#endif
    free(priv);
}

static void _ewk_view_smart_add(Evas_Object* ewkView)
{
    const Evas_Smart* smart = evas_object_smart_smart_get(ewkView);
    const Evas_Smart_Class* smartClass = evas_smart_class_get(smart);
    const Ewk_View_Smart_Class* api = reinterpret_cast<const Ewk_View_Smart_Class*>(smartClass);
    EWK_VIEW_SD_GET(ewkView, smartData);

    if (!smartData) {
        smartData = static_cast<Ewk_View_Smart_Data*>(calloc(1, sizeof(Ewk_View_Smart_Data)));
        if (!smartData) {
            EINA_LOG_CRIT("could not allocate Ewk_View_Smart_Data");
            return;
        }
        evas_object_smart_data_set(ewkView, smartData);
    }

    smartData->self = ewkView;
    smartData->priv = _ewk_view_priv_new(smartData);
    smartData->api = api;

    if (!smartData->priv) {
        EINA_LOG_CRIT("could not allocate _Ewk_View_Private_Data");
        evas_object_smart_data_set(ewkView, 0);
        free(smartData);
        return;
    }

    g_parentSmartClass.add(ewkView);

#if OS(TIZEN)
    // create bg_rect
    smartData->bg_rect = evas_object_rectangle_add(smartData->base.evas);
    evas_object_color_set(smartData->bg_rect, 255, 255, 255, 255);
    evas_object_show(smartData->bg_rect);
    evas_object_smart_member_add(smartData->bg_rect, ewkView);
#endif // #if OS(TIZEN)

    // Create evas_object_image to draw web contents.
    smartData->image = evas_object_image_add(smartData->base.evas);
#if OS(TIZEN)
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    Ecore_Evas* ee = ecore_evas_ecore_evas_get(smartData->base.evas);
    const char *engine = ecore_evas_engine_name_get(ee);
    if (engine && !strcmp(engine, "opengl_x11"))
        evas_object_image_content_hint_set(smartData->image, EVAS_IMAGE_CONTENT_HINT_DYNAMIC);
#endif
#endif // #if OS(TIZEN)
    evas_object_image_alpha_set(smartData->image, false);
    evas_object_image_filled_set(smartData->image, true);
    evas_object_smart_member_add(smartData->image, ewkView);
    evas_object_show(smartData->image);
#if OS(TIZEN)
    evas_object_pass_events_set(smartData->image, true);

    // create events_rect
    smartData->events_rect = evas_object_rectangle_add(smartData->base.evas);
    evas_object_color_set(smartData->events_rect, 0, 0, 0, 0);
    evas_object_smart_member_add(smartData->events_rect, ewkView);
    evas_object_show(smartData->events_rect);
#endif // #if OS(TIZEN)

#define CONNECT(s, c) evas_object_event_callback_add(ewkView, s, c, smartData)
    CONNECT(EVAS_CALLBACK_FOCUS_IN, _ewk_view_on_focus_in);
    CONNECT(EVAS_CALLBACK_FOCUS_OUT, _ewk_view_on_focus_out);
    CONNECT(EVAS_CALLBACK_MOUSE_WHEEL, _ewk_view_on_mouse_wheel);
    CONNECT(EVAS_CALLBACK_MOUSE_DOWN, _ewk_view_on_mouse_down);
    CONNECT(EVAS_CALLBACK_MOUSE_UP, _ewk_view_on_mouse_up);
    CONNECT(EVAS_CALLBACK_MOUSE_MOVE, _ewk_view_on_mouse_move);
#if ENABLE(TIZEN_GESTURE) && ENABLE(TOUCH_EVENTS)
    CONNECT(EVAS_CALLBACK_MULTI_DOWN, _ewk_view_on_multi_down);
    CONNECT(EVAS_CALLBACK_MULTI_UP, _ewk_view_on_multi_up);
#endif
    CONNECT(EVAS_CALLBACK_KEY_DOWN, _ewk_view_on_key_down);
    CONNECT(EVAS_CALLBACK_KEY_UP, _ewk_view_on_key_up);
#undef CONNECT
}

static void _ewk_view_smart_del(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    if (smartData && smartData->priv)
        _ewk_view_priv_del(smartData->priv);

    g_parentSmartClass.del(ewkView);
}

static void _ewk_view_smart_resize(Evas_Object* ewkView, Evas_Coord width, Evas_Coord height)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);

    evas_object_resize(smartData->image, width, height);
    evas_object_image_size_set(smartData->image, width, height);
    evas_object_image_fill_set(smartData->image, 0, 0, width, height);
#if OS(TIZEN)
    evas_object_resize(smartData->events_rect, width, height);
#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
    evas_object_image_native_surface_set(smartData->image, 0);
    ewk_view_mark_for_sync(ewkView);
#endif
#endif // #if OS(TIZEN)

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
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    Evas_Coord x, y, width, height;

    smartData->changed.any = false;

    evas_object_geometry_get(ewkView, &x, &y, &width, &height);

    if (smartData->changed.size) {
#if OS(TIZEN)
        if (priv->pageClient) {
            if (DrawingAreaProxy* drawingArea = priv->pageClient->page()->drawingArea()) {
#if !ENABLE(TIZEN_WEBKIT2_TILED_AC)
                // Do not set size with view size for ACCELERATED_COMPOSITING,
                // because size will be set with contents size for AC.
                // original commit is : 333137a194c403adaa8b14db33c87d8e5a091220.
                drawingArea->setSize(IntSize(width, height), IntSize());
#endif
#if USE(TILED_BACKING_STORE) && ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
                priv->pageClient->updateViewportSize(IntSize(width, height));
#endif
                priv->pageClient->updateLayoutAndScale();

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
                priv->pageClient->setScrollPosition(priv->pageClient->scrollPosition());
                ewk_view_mark_for_sync(ewkView);
                priv->pageClient->updateVisibleContentRectAndScale();
#endif
            }
#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
            priv->pageClient->frameRectChanged();
#endif
        }
        evas_object_resize(smartData->bg_rect, width, height);
#else
        if (priv->pageClient->page()->drawingArea())
            priv->pageClient->page()->drawingArea()->setSize(IntSize(width, height), IntSize());
#endif // #if OS(TIZEN)

        smartData->view.w = width;
        smartData->view.h = height;
        smartData->changed.size = false;

#if OS(TIZEN)
#if USE_EDJ_PICKER
        if (priv->picker) {
            Eina_Rectangle windowRect;
            Ecore_Evas* ee = ecore_evas_ecore_evas_get(evas_object_evas_get(ewkView));
            ecore_evas_geometry_get(ee, &windowRect.x, &windowRect.y, &windowRect.w, &windowRect.h);

            Eina_Rectangle webviewRect;
            evas_object_geometry_get(ewkView, &webviewRect.x, &webviewRect.y, &webviewRect.w, &webviewRect.h);

            int pikcerHeight;
            if (webviewRect.y + webviewRect.h >= windowRect.y + windowRect.h)
                pikcerHeight = windowRect.y + windowRect.h;
            else
                pikcerHeight = webviewRect.y + webviewRect.h;

            evas_object_resize(priv->picker, windowRect.w, pikcerHeight);
            evas_object_move(priv->picker, windowRect.x, windowRect.y);
        }
#endif
        ewk_view_focused_node_adjust(ewkView);
#endif // #if OS(TIZEN)
    }

    if (smartData->changed.position) {
        evas_object_move(smartData->image, x, y);
#if OS(TIZEN)
        evas_object_move(smartData->events_rect, x, y);
        evas_object_move(smartData->bg_rect, x, y);
#endif // #if OS(TIZEN)
        smartData->view.x = x;
        smartData->view.y = y;
        smartData->changed.position = false;

#if OS(TIZEN)
        ewk_view_focused_node_adjust(ewkView);
#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
        priv->pageClient->frameRectChanged();
#endif
#endif // #if OS(TIZEN)
    }
}

static void _ewk_view_smart_show(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);

    if (evas_object_clipees_get(smartData->base.clipper))
        evas_object_show(smartData->base.clipper);
    evas_object_show(smartData->image);
}

static void _ewk_view_smart_hide(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);

    evas_object_hide(smartData->base.clipper);
    evas_object_hide(smartData->image);
}

static void _ewk_view_smart_color_set(Evas_Object* ewkView, int red, int green, int blue, int alpha)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (alpha < 0)
        alpha = 0;
    else if (alpha > 255)
        alpha = 255;

#define CHECK_COLOR(color, alpha) \
    if (color < 0)                \
        color = 0;                \
    else if (color > alpha)       \
        color = alpha;
    CHECK_COLOR(red, alpha);
    CHECK_COLOR(green, alpha);
    CHECK_COLOR(blue, alpha);
#undef CHECK_COLOR

#if OS(TIZEN)
    evas_object_color_set(smartData->bg_rect, red, green, blue, alpha);
#endif
    evas_object_image_alpha_set(smartData->image, alpha < 255);
    priv->pageClient->page()->setDrawsBackground(red || green || blue);
    priv->pageClient->page()->setDrawsTransparentBackground(alpha < 255);

    g_parentSmartClass.color_set(ewkView, red, green, blue, alpha);
}

#if USE_EDJ_PICKER
static void _ewk_view_picker_done(void *data, Evas_Object *obj, const char *emission, const char *source)
{
    Evas_Object* ewkView = static_cast<Evas_Object *>(data);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, sd);
    EWK_VIEW_PRIV_GET_OR_RETURN(sd, priv);

    ecore_imf_context_input_panel_hide(priv->pageClient->getIMFContext());

    Evas_Object* content = elm_object_part_content_get(priv->picker, "elm.swallow.content");
    evas_object_smart_callback_call(content, "picker,closed", data);
    ewk_view_picker_content_set(ewkView, 0);
}

static void _ewk_view_picker_prev(void *data, Evas_Object *obj, const char *emission, const char *source)
{
    Evas_Object* ewkView = static_cast<Evas_Object *>(data);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (priv->formNavigation.position == 0)
        return;

    ewk_view_form_navigation_move(ewkView, priv->formNavigation.position - 1);
}

static void _ewk_view_picker_next(void *data, Evas_Object *obj, const char *emission, const char *source)
{
    Evas_Object* ewkView = static_cast<Evas_Object *>(data);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (priv->formNavigation.position + 1 == priv->formNavigation.count)
        return;

    ewk_view_form_navigation_move(ewkView, priv->formNavigation.position + 1);
}

static void _ewk_view_picker_hide(void *data, Evas_Object *picker, const char *emission, const char *source)
{
    Evas_Object* ewkView = static_cast<Evas_Object *>(data);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    Evas_Object* content = elm_object_part_content_get(priv->picker, "elm.swallow.content");
    evas_object_smart_callback_call(content, "picker,closed", data);
    //priv->pageClient->page()->hidePopupMenu();
}
#endif

Eina_Bool ewk_view_smart_class_init(Ewk_View_Smart_Class* api)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(api, false);

    if (api->version != EWK_VIEW_SMART_CLASS_VERSION) {
        EINA_LOG_CRIT("Ewk_View_Smart_Class %p is version %lu while %lu was expected.",
             api, api->version, EWK_VIEW_SMART_CLASS_VERSION);
        return false;
    }

    if (EINA_UNLIKELY(!g_parentSmartClass.add))
        evas_object_smart_clipped_smart_set(&g_parentSmartClass);

    evas_object_smart_clipped_smart_set(&api->sc);

    // Set Evas_Smart_Class functions.
    api->sc.add = _ewk_view_smart_add;
    api->sc.del = _ewk_view_smart_del;
    api->sc.move = _ewk_view_smart_move;
    api->sc.resize = _ewk_view_smart_resize;
    api->sc.show = _ewk_view_smart_show;
    api->sc.hide = _ewk_view_smart_hide;
#if OS(TIZEN)
    api->sc.color_set = _ewk_view_smart_color_set;
#endif // #if OS(TIZEN)
    api->sc.calculate = _ewk_view_smart_calculate;
    api->sc.data = EWK_VIEW_TYPE_STR; // It is used by type checking.

    // Set Ewk_View_Smart_Class functions.
    api->focus_in = _ewk_view_smart_focus_in;
    api->focus_out = _ewk_view_smart_focus_out;
    api->mouse_wheel = _ewk_view_smart_mouse_wheel;
    api->mouse_down = _ewk_view_smart_mouse_down;
    api->mouse_up = _ewk_view_smart_mouse_up;
    api->mouse_move = _ewk_view_smart_mouse_move;
    api->key_down = _ewk_view_smart_key_down;
    api->key_up = _ewk_view_smart_key_up;

    return true;
}

static inline Evas_Smart* _ewk_view_smart_class_new(void)
{
    static Ewk_View_Smart_Class api = EWK_VIEW_SMART_CLASS_INIT_NAME_VERSION("Ewk_View");
    static Evas_Smart* smart = 0;

    if (EINA_UNLIKELY(!smart)) {
        ewk_view_smart_class_init(&api);
        smart = evas_smart_class_new(&api.sc);
    }

    return smart;
}

Evas_Object* ewk_view_add(Evas* canvas, WKContextRef contextRef, WKPageGroupRef pageGroupRef)
{
    Evas_Object* ewkView = evas_object_smart_add(canvas, _ewk_view_smart_class_new());
    if (!ewkView)
        return 0;

    EWK_VIEW_SD_GET(ewkView, smartData);
    if (!smartData) {
        evas_object_del(ewkView);
        return 0;
    }

    EWK_VIEW_PRIV_GET(smartData, priv);
    if (!priv) {
        evas_object_del(ewkView);
        return 0;
    }

    priv->pageClient = PageClientImpl::create(toImpl(contextRef), toImpl(pageGroupRef), ewkView);
#if ENABLE(TIZEN_GESTURE)
    priv->gestureProcessor = GestureProcessor::create(priv->pageClient.get());
#endif

#if USE_EDJ_PICKER
    priv->picker = elm_layout_add(ewkView);
    if (!elm_layout_file_set(priv->picker, EDJE_DIR"/control.edj", "elm/picker"))
        printf("Error! : %s, %s\n", EDJE_DIR"/control.edj", "elm/picker");
    else {
        edje_object_signal_callback_add(elm_layout_edje_get(priv->picker), "mouse,clicked,1",
                                                "elm.image.done_bg", _ewk_view_picker_done, ewkView);
        edje_object_signal_callback_add(elm_layout_edje_get(priv->picker), "mouse,clicked,1",
                                                "elm.image.prev_bg", _ewk_view_picker_prev, ewkView);
        edje_object_signal_callback_add(elm_layout_edje_get(priv->picker), "mouse,clicked,1",
                                                "elm.image.next_bg", _ewk_view_picker_next, ewkView);
        edje_object_signal_callback_add(elm_layout_edje_get(priv->picker), "mouse,clicked,1",
                                                "dimm", _ewk_view_picker_hide, ewkView);
    }

#endif
    return ewkView;
}

WKPageRef ewk_view_page_get(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, 0);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, 0);

    return toAPI(priv->pageClient->page());
}

void ewk_view_display(Evas_Object* ewkView, const IntRect& rect)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    if (!smartData->image)
        return;

    evas_object_image_data_update_add(smartData->image, rect.x(), rect.y(), rect.width(), rect.height());
}

void ewk_view_image_data_set(Evas_Object* ewkView, void* imageData, const IntSize& size)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    if (!imageData || !smartData->image)
        return;

    evas_object_resize(smartData->image, size.width(), size.height());
    evas_object_image_size_set(smartData->image, size.width(), size.height());
    evas_object_image_data_copy_set(smartData->image, imageData);
}

#if OS(TIZEN)
Eina_Bool ewk_view_horizontal_panning_hold_get(Evas_Object* o)
{
#if ENABLE(TIZEN_GESTURE)
    EWK_VIEW_SD_GET_OR_RETURN(o, sd, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(sd, priv, false);
    return priv->gestureProcessor->holdHorizontalPanning();
#else
    return false;
#endif
}

void ewk_view_horizontal_panning_hold_set(Evas_Object* o, Eina_Bool hold)
{
#if ENABLE(TIZEN_GESTURE)
    EWK_VIEW_SD_GET_OR_RETURN(o, sd);
    EWK_VIEW_PRIV_GET_OR_RETURN(sd, priv);
    priv->gestureProcessor->setHoldHorizontalPanning(hold);
#endif
}

Eina_Bool ewk_view_vertical_panning_hold_get(Evas_Object* o)
{
#if ENABLE(TIZEN_GESTURE)
    EWK_VIEW_SD_GET_OR_RETURN(o, sd, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(sd, priv, false);
    return priv->gestureProcessor->holdVerticalPanning();
#else
    return false;
#endif
}

void ewk_view_vertical_panning_hold_set(Evas_Object* o, Eina_Bool hold)
{
#if ENABLE(TIZEN_GESTURE)
    EWK_VIEW_SD_GET_OR_RETURN(o, sd);
    EWK_VIEW_PRIV_GET_OR_RETURN(sd, priv);
    priv->gestureProcessor->setHoldVerticalPanning(hold);
#endif
}

void ewk_view_use_smart_selection_set(Evas_Object* ewkView, Eina_Bool use)
{
#if ENABLE(TIZEN_GESTURE) && ENABLE(TIZEN_SMART_ZOOM)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    priv->gestureProcessor->setUseSmartSelection(use);
#endif
}

void ewk_view_top_of_contents_go(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    priv->pageClient->setScrollPosition(IntPoint());
    ewk_view_mark_for_sync(ewkView);
#else
    priv->pageClient->page()->scrollMainFrameTo(IntPoint());
#endif
}

Eina_Bool ewk_view_enable_specified_plugin_set(Evas_Object* ewkView, Eina_Bool enable, const char* mimeType)
{
#if ENABLE(TIZEN_ON_OFF_SPECIFIED_PLUGINS)
    if (!mimeType)
        return false;

    PluginDatabase* pluginDatabase = PluginDatabase::installedPlugins(true);
    if (!pluginDatabase)
        return false;

    // Find pluginPackage.
    String key = String(mimeType).lower();
    Vector<PluginPackage*, 2> pluginChoices;
    const Vector<WebCore::PluginPackage *> plugins = pluginDatabase->plugins();
    for (unsigned int i = 0; i < plugins.size(); i++) {
        PluginPackage* plugin = plugins[i];
        if (plugin->mimeToDescriptions().contains(key))
            pluginChoices.append(plugin);
    }

    // Set enable/disable to choiced pluginPackage.
    if (!pluginChoices.isEmpty()) {
        qsort(pluginChoices.data(), pluginChoices.size(), sizeof(PluginPackage*), PluginDatabase::preferredPluginCompare);
        pluginChoices[0].setEnabled(enable);
        return true;
    }

    return false;
#else
    return false;
#endif
}

Eina_Bool ewk_view_zoom_by_possible(Evas_Object* ewkView, const float zoomStep)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (!zoomStep)
        return false;

    float scaleFactor = priv->pageClient->scaleFactor();
    return (zoomStep > 0 && scaleFactor < priv->pageClient->viewportConstraints().maximumScale)
           || (zoomStep < 0 && scaleFactor > priv->pageClient->viewportConstraints().minimumScale);
}

Eina_Bool ewk_view_zoom_by(Evas_Object* ewkView, const float zoomStep)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (!ewk_view_zoom_by_possible(ewkView, zoomStep))
        return false;

#if ENABLE(TIZEN_GESTURE)
    priv->gestureProcessor->setEnableGesture(false);
#endif

    float newScaleFactor = priv->pageClient->scaleFactor() + zoomStep;
    PageClientImpl::ViewportConstraints constraints = priv->pageClient->viewportConstraints();
    if (newScaleFactor > constraints.maximumScale)
        newScaleFactor = constraints.maximumScale;
    if (newScaleFactor < constraints.minimumScale)
        newScaleFactor = constraints.minimumScale;
    float scaleDifference = newScaleFactor / priv->pageClient->scaleFactor();

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    IntPoint newScrollPosition = priv->pageClient->scrollPosition();
    newScrollPosition.scale(scaleDifference, scaleDifference);
    IntSize contentsSize = priv->pageClient->page()->contentsSize();
    contentsSize.scale(newScaleFactor);
    IntPoint basisPoint;
    // Adjust basisPoint not to exceed contents size boundary.
    if (newScrollPosition.x() > contentsSize.width() - smartData->view.w)
        basisPoint.setX((newScrollPosition.x() - (contentsSize.width() - smartData->view.w)) / (1 - scaleDifference));
    if (newScrollPosition.y() > contentsSize.height() - smartData->view.h)
        basisPoint.setY((newScrollPosition.y() - (contentsSize.height() - smartData->view.h)) / (1 - scaleDifference));

    // Show scaled webpage image.
    bool isViewportScalable = priv->pageClient->scaleViewport(priv->pageClient->scrollPosition(),
                                                              basisPoint, priv->pageClient->scaleFactor(), newScaleFactor);

    if (isViewportScalable) {
        // Update viewport with changed scaleFactor.
        priv->pageClient->setScaleFactorAndScrollPosition(newScaleFactor, newScrollPosition);
        priv->pageClient->updateVisibleContentRectAndScale();
    }
#else
    IntPoint newScrollPosition = priv->pageClient->page()->scrollPosition();
    newScrollPosition.scale(scaleDifference, scaleDifference);
    priv->pageClient->page()->scalePage(newScaleFactor, newScrollPosition);
#endif

    return true;
}

static void inputPickerClosed(void* data, Evas_Object*, void*)
{
    Evas_Object* ewkView = static_cast<Evas_Object*>(data);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, sd);
    EWK_VIEW_PRIV_GET_OR_RETURN(sd, priv);

    ecore_imf_context_input_panel_hide(priv->pageClient->getIMFContext());
    ecore_imf_context_focus_out(priv->pageClient->getIMFContext());
    ewk_view_picker_content_set(ewkView, 0);
}

void ewk_view_input_method_state_changed(Evas_Object* ewkView, int state)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (state == ECORE_IMF_INPUT_PANEL_STATE_SHOW) {
        priv->pageClient->page()->requestUpdateFormNavigation();
        if (priv->formNavigation.count > 1) {
            evas_object_show(priv->picker);
            edje_object_signal_emit(elm_layout_edje_get(priv->picker), "show,picker,signal", "");
            edje_object_signal_emit(elm_layout_edje_get(priv->picker), "show,imf_panel,signal", "");
        } else {
            evas_object_hide(priv->picker);
            edje_object_signal_emit(elm_layout_edje_get(priv->picker), "hide,picker,signal", "");
        }
    } else if (state == ECORE_IMF_INPUT_PANEL_STATE_HIDE) {
        const char* state = edje_object_part_state_get(elm_layout_edje_get(priv->picker), "elm.image.panel", NULL);
        if (state && !strncmp(state, "imf_panel", strlen("imf_panel"))) {
            evas_object_hide(priv->picker);
            edje_object_signal_emit(elm_layout_edje_get(priv->picker), "hide,picker,signal", "");
        }
    }
}

Evas_Object* ewk_view_image_get(Evas_Object* o)
{
    EWK_VIEW_SD_GET_OR_RETURN(o, sd, 0);
    return sd->image;
}

void ewk_view_picker_content_set(Evas_Object* o, Evas_Object* content)
{
#if USE_EDJ_PICKER
    EWK_VIEW_SD_GET_OR_RETURN(o, sd);
    EWK_VIEW_PRIV_GET_OR_RETURN(sd, priv);
    elm_object_part_content_set(priv->picker, "elm.swallow.content", content);

    if (content) {
        priv->pageClient->page()->requestUpdateFormNavigation();
        evas_object_show(priv->picker);

        Ecore_IMF_Input_Panel_State imf_state;
        imf_state = ecore_imf_context_input_panel_state_get(priv->pageClient->getIMFContext());
        if (imf_state == ECORE_IMF_INPUT_PANEL_STATE_SHOW) {
            edje_object_signal_emit(elm_layout_edje_get(priv->picker), "hide,picker,signal", "");
            edje_object_signal_emit(elm_layout_edje_get(priv->picker), "show,picker_delay,signal", "");
        } else
            edje_object_signal_emit(elm_layout_edje_get(priv->picker), "show,picker,signal", "");
    } else {
        edje_object_signal_emit(elm_layout_edje_get(priv->picker), "hide,picker,signal", "");
        evas_object_hide(priv->picker);
    }
    ewk_view_focused_node_adjust(o);
#endif
}

void ewk_view_form_navigation_update(Evas_Object* ewkView, int count, int position)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    priv->formNavigation.count = count;
    priv->formNavigation.position = position;

    if (priv->formNavigation.position == 0)
        edje_object_signal_emit(elm_layout_edje_get(priv->picker), "hide,prev_button,signal", "");
    else
        edje_object_signal_emit(elm_layout_edje_get(priv->picker), "show,prev_button,signal", "");

    if (priv->formNavigation.position + 1 == priv->formNavigation.count
        || priv->formNavigation.count == 0)
        edje_object_signal_emit(elm_layout_edje_get(priv->picker), "hide,next_button,signal", "");
    else
        edje_object_signal_emit(elm_layout_edje_get(priv->picker), "show,next_button,signal", "");
}

void ewk_view_form_navigation_move(Evas_Object* ewkView, int newPosition)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    Evas_Object* content = elm_object_part_content_get(priv->picker, "elm.swallow.content");
    evas_object_smart_callback_call(content, "picker,changed", ewkView);

    priv->pageClient->page()->moveFocus(newPosition);
    priv->formNavigation.position = newPosition;
}

void ewk_view_focused_node_adjust(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    double scaleFactor = priv->pageClient->scaleFactor();
    IntSize contentsSize = priv->pageClient->page()->contentsSize();
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    contentsSize.scale(scaleFactor);
#endif

    IntSize visibleSize(0, 0);
    IntPoint scrollPosition(0, 0);
    bool adjustForPicker = false;
    bool adjustForIME = false;

    double newScaleFactor = scaleFactor;
    if (scaleFactor < READABLE_SCALE_FACTOR && priv->pageClient->viewportConstraints().userScalable)
        newScaleFactor = READABLE_SCALE_FACTOR;

    // get visible size when picker is shown.
    if (evas_object_visible_get(priv->picker)) {
        int pickerY = 0;
        int pickerHeight = 0;
        int pickerBGHeight = 0;
        evas_object_geometry_get(priv->picker, 0, &pickerY, 0, &pickerHeight);
        edje_object_part_geometry_get(elm_layout_edje_get(priv->picker), "bg", 0, 0, 0, &pickerBGHeight);
        int height = pickerY + pickerHeight - pickerBGHeight - smartData->view.y;
        height = (height < 0) ? 0 : height;
        visibleSize = IntSize(smartData->view.w / newScaleFactor, height / newScaleFactor);
        adjustForPicker = true;
    }

    // get visible size when IME is shown.
    Ecore_IMF_Context* imfContext = priv->pageClient->getIMFContext();
    if (imfContext && ecore_imf_context_input_panel_state_get(imfContext) == ECORE_IMF_INPUT_PANEL_STATE_SHOW) {
        visibleSize = IntSize(smartData->view.w / newScaleFactor, smartData->view.h / newScaleFactor);
        adjustForIME = true;
    }

    if (adjustForPicker || adjustForIME) {
        // scroll to make focusedNode visible.
        IntRect focusedNodeRect = priv->pageClient->focusedNodeRect();
        scrollPosition = focusedNodeRect.location();
        if (visibleSize.width() > focusedNodeRect.width())
            scrollPosition.setX(scrollPosition.x() - (visibleSize.width() - focusedNodeRect.width()) / 2);
        if (visibleSize.height() > focusedNodeRect.height())
            scrollPosition.setY(scrollPosition.y() - (visibleSize.height() - focusedNodeRect.height()) / 2);

        scrollPosition.scale(newScaleFactor, newScaleFactor);
        contentsSize.scale(newScaleFactor / scaleFactor);

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
        priv->pageClient->setScaleFactorAndScrollPosition(newScaleFactor, scrollPosition);
        if (newScaleFactor == scaleFactor)
            ewk_view_mark_for_sync(ewkView);
        priv->pageClient->updateVisibleContentRectAndScale();
#else
        if (newScaleFactor != scaleFactor)
            priv->pageClient->page()->scalePage(newScaleFactor, scrollPosition);
        else
            priv->pageClient->page()->scrollMainFrameTo(scrollPosition);
#endif
    }

    if (adjustForPicker) {
        // move to make focusedNode visible.
        if (scrollPosition.y() > (contentsSize.height() - smartData->view.h)) {
            int deltaY = scrollPosition.y() - (contentsSize.height() - smartData->view.h);
            evas_object_move(smartData->image, smartData->view.x, smartData->view.y - deltaY);
        }
    } else {
        evas_object_move(smartData->image, smartData->view.x, smartData->view.y);
    }
}

void ewk_view_enable_gesture_set(Evas_Object* ewkView, bool enable)
{
#if ENABLE(TIZEN_GESTURE)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    priv->gestureProcessor->setEnableGesture(enable);
#endif
}

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
void ewk_view_gl_tiled_image_set(Evas_Object* ewkView, int pixmapId, int width, int height)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);

    Ecore_X_Visual visual = evas_data_attach_get(smartData->base.evas);

    Evas_Native_Surface nativeSurface;
    nativeSurface.version = EVAS_NATIVE_SURFACE_VERSION;
    nativeSurface.type = EVAS_NATIVE_SURFACE_X11;
    nativeSurface.data.x11.visual = visual;
    nativeSurface.data.x11.pixmap = pixmapId;

    evas_object_image_fill_set(smartData->image, 0, 0, width, height);
    evas_object_image_size_set(smartData->image, width, height);
    evas_object_resize(smartData->image, width, height);
    evas_object_image_native_surface_set(smartData->image, &nativeSurface);
}
#endif

void ewk_view_reader_article_check(Evas_Object* ewkView, int x, int y)
{
#if ENABLE(TIZEN_READER)
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    priv->pageClient->page()->checkPageForReader(x, y);
#endif
}

#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
void ewk_view_mark_for_sync(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET(ewkView, smartData);
    evas_object_image_pixels_dirty_set(smartData->image, true);
}

static void on_pixels_for_accelerated_compositing(void* data, Evas_Object* obj)
{
    Evas_Object* ewkView = static_cast<Evas_Object*>(data);
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    priv->pageClient->displayViewport();
}

bool ewk_view_image_native_surface_set(Evas_Object* ewkView, Evas_Native_Surface* nativeSurface)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData, false);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv, false);

    if (!smartData->image)
        return false;

    evas_object_image_native_surface_set(smartData->image, nativeSurface);
    evas_object_image_pixels_get_callback_set(smartData->image, on_pixels_for_accelerated_compositing, ewkView);

    return true;
}
#endif

#if !ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP) || ENABLE(TIZEN_WEBKIT2_TILED_AC)
static Evas_Object* ewk_view_gl_tiled_callback_view(Evas_Object* ewkView = NULL)
{
    DEFINE_STATIC_LOCAL(Evas_Object*, ewkViewForPostRenderCallback, );
    if (ewkView)
            ewkViewForPostRenderCallback = ewkView;
    return ewkViewForPostRenderCallback;
}

static void ewk_view_gl_tiled_callback_post_render(Ecore_Evas* ee)
{
    Evas_Object* view = ewk_view_gl_tiled_callback_view();

    EWK_VIEW_SD_GET_OR_RETURN(view, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);
    if (ee != ecore_evas_ecore_evas_get(smartData->base.evas))
        return;
    if (priv->pageClient->drawingArea())
        priv->pageClient->drawingArea()->freePixmap();
}

void ewk_view_gl_tiled_callback_post_render_set(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    Evas_Object* view = ewk_view_gl_tiled_callback_view();
    if (view != ewkView)
        ewk_view_gl_tiled_callback_view(ewkView);

    Ecore_Evas* ee = ecore_evas_ecore_evas_get(smartData->base.evas);
    ecore_evas_callback_post_render_set(ee, ewk_view_gl_tiled_callback_post_render);
}

void ewk_view_gl_tiled_callback_post_render_set_free(Evas_Object* ewkView)
{
    if (ewkView != ewk_view_gl_tiled_callback_view())
        return;
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);

    Ecore_Evas* ee = ecore_evas_ecore_evas_get(smartData->base.evas);
    ecore_evas_callback_post_render_set(ee, NULL);
}
#endif // ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP) || ENABLE(TIZEN_WEBKIT2_TILED_AC)
#endif // ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
void ewk_view_write_data_to_clipboard_with_type(Evas_Object* ewkView, const String& data, Pasteboard::PasteboardDataType type)
{
    EINA_SAFETY_ON_NULL_RETURN(ewkView);

    switch (type) {
    case Pasteboard::PlainText:
    case Pasteboard::Markup:
        elm_cnp_selection_set(elm_object_parent_widget_get(ewkView), ELM_SEL_TYPE_CLIPBOARD,
                              ELM_SEL_FORMAT_HTML, data.utf8().data(), data.length());
        break;
    case Pasteboard::ImageURI:
        elm_cnp_selection_set(elm_object_parent_widget_get(ewkView), ELM_SEL_TYPE_CLIPBOARD,
                              ELM_SEL_FORMAT_MARKUP, data.utf8().data(), data.length());
        break;
    default:
        break;
    }
}

static Eina_Bool pasteCallback(void* data, Evas_Object* object, Elm_Selection_Data* selectionData)
{
    WebPageProxy* webPageProxy = static_cast<WebPageProxy*>(data);

    if (!selectionData || selectionData->len <= 0) {
        webPageProxy->sendPasteMessageWithData(String(""), WebCore::Pasteboard::PlainText);
    } else {
        String data(static_cast<const char*>(selectionData->data));
        webPageProxy->sendPasteMessageWithData(data, WebCore::Pasteboard::PlainText);
    }

    return true;
}

void ewk_view_paste_with_clipboard(Evas_Object* ewkView)
{
    EWK_VIEW_SD_GET_OR_RETURN(ewkView, smartData);
    EWK_VIEW_PRIV_GET_OR_RETURN(smartData, priv);

    if (!ewk_util_number_of_clipboard_items_get(ewkView)) {
        priv->pageClient->page()->sendPasteMessageWithData(String(""), WebCore::Pasteboard::PlainText);
        return;
    }

    // TODO: Currently when copying markup text into clipboard and after calling selection_get with
    // FORMAT_HTML we will receive something like <span>copied text</span> instead of
    // <span font=monospace>copied text</span>. So it is safer for use still use plain text here -
    // ELM_SEL_FORMAT_TEXT.
    Eina_Bool result = elm_cnp_selection_get(elm_object_parent_widget_get(ewkView), ELM_SEL_TYPE_CLIPBOARD,
                                             static_cast<Elm_Sel_Format>(ELM_SEL_FORMAT_TEXT | ELM_SEL_FORMAT_IMAGE),
                                             pasteCallback, priv->pageClient->page());
    if (!result)
        priv->pageClient->page()->sendPasteMessageWithData(String(""), WebCore::Pasteboard::PlainText);
}
#endif // ENABLE(TIZEN_WEBKIT_PASTEBOARD)

#endif // #if OS(TIZEN)
