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

#include "config.h"
#include "ewk_view.h"

#include "ewk_frame.h"
#include "ewk_logging.h"
#include "ewk_private.h"

#include <eina_safety_checks.h>
#if ENABLE(TIZEN_GLES_ZERO_COPY)
#include <Ecore_Evas.h>
#endif
#include <Evas.h>
#include <eina_safety_checks.h>
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
#include <math.h>
#endif
#include <string.h>

static Ewk_View_Smart_Class _parent_sc = EWK_VIEW_SMART_CLASS_INIT_NULL;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
extern "C" void ewk_view_repaint_add(Evas_Object* ewkSingle, Evas_Coord x, Evas_Coord y, Evas_Coord w, Evas_Coord h);
#endif

#if ENABLE(TIZEN_SELECTIVE_RENDERING)
static Eina_Bool _ewk_view_single_selective_rendering_set(Ewk_View_Smart_Data* smartData, Eina_Bool value)
{
    return false;
}

static Eina_Bool _ewk_view_single_selective_rendering_is_enabled(Ewk_View_Smart_Data* smartData)
{
    return false;
}
#endif

static void _ewk_view_single_on_del(void* data, Evas*, Evas_Object*, void*)
{
    Evas_Object* clip = (Evas_Object*)data;
    evas_object_del(clip);
}

static void _ewk_view_single_smart_add(Evas_Object* ewkView)
{
    Ewk_View_Smart_Data* smartData;

    _parent_sc.sc.add(ewkView);

    smartData = static_cast<Ewk_View_Smart_Data*>(evas_object_smart_data_get(ewkView));
    if (!smartData)
        return;

    Evas_Object* clip = evas_object_rectangle_add(smartData->base.evas);
    evas_object_clip_set(smartData->backing_store, clip);
    evas_object_smart_member_add(clip, ewkView);
    evas_object_show(clip);

    evas_object_event_callback_add
        (smartData->backing_store, EVAS_CALLBACK_DEL, _ewk_view_single_on_del, clip);
}

static Evas_Object* _ewk_view_single_smart_backing_store_add(Ewk_View_Smart_Data* smartData)
{
    Evas_Object* bs = evas_object_image_add(smartData->base.evas);

#if ENABLE(TIZEN_GLES_ZERO_COPY)
    EINA_SAFETY_ON_NULL_RETURN_VAL(bs, 0);
    Ecore_Evas* ee = ecore_evas_ecore_evas_get(smartData->base.evas);
    const char* engine = ecore_evas_engine_name_get(ee);
    if (engine && !strcmp(engine, "opengl_x11"))
        evas_object_image_content_hint_set(bs, EVAS_IMAGE_CONTENT_HINT_DYNAMIC);
#endif

    evas_object_image_alpha_set(bs, false);
    evas_object_image_smooth_scale_set(bs, smartData->zoom_weak_smooth_scale);

    return bs;
}

static void _ewk_view_single_smart_resize(Evas_Object* ewkView, Evas_Coord width, Evas_Coord height)
{
    Ewk_View_Smart_Data* smartData = static_cast<Ewk_View_Smart_Data*>(evas_object_smart_data_get(ewkView));
    _parent_sc.sc.resize(ewkView, width, height);

    if (!smartData)
        return;

    // these should be queued and processed in calculate as well!
    evas_object_image_size_set(smartData->backing_store, width, height);
    if (smartData->animated_zoom.zoom.current < 0.00001) {
        Evas_Object* clip = evas_object_clip_get(smartData->backing_store);
        Evas_Coord x, y, cw, ch;
        evas_object_image_fill_set(smartData->backing_store, 0, 0, width, height);
        evas_object_geometry_get(smartData->backing_store, &x, &y, 0, 0);
        evas_object_move(clip, x, y);
        ewk_frame_contents_size_get(smartData->main_frame, &cw, &ch);
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame)) {
            const float zoom = ewk_frame_page_zoom_get(smartData->main_frame);
            cw *= zoom;
            ch *= zoom;
        }
#endif
        if (width > cw)
            width = cw;
        if (height > ch)
            height = ch;
        evas_object_resize(clip, width, height);
    }
}

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
static inline void _ewk_view_single_scroll_repaint_add(Ewk_View_Smart_Data *smartData, Evas_Coord x, Evas_Coord y, Evas_Coord w, Evas_Coord h)
{
    DBG("%d,%d+%dx%d", x, y, w, h);
    if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame)) {
        const float zoom = ewk_frame_page_zoom_get(smartData->main_frame);
        x = ceil(x / zoom);
        y = ceil(y / zoom);
        w = ceil(w / zoom);
        h = ceil(h / zoom);
        DBG("%d,%d+%dx%d", x, y, w, h);
    }
    ewk_view_repaint_add(smartData->self, x, y, w, h);
}
#endif

static inline void _ewk_view_screen_move(uint32_t* image, size_t destinationX, size_t destinationY, size_t sourceX, size_t sourceY, size_t copyWidth, size_t copyHeight, size_t frameWidth)
{
    uint32_t* sourceBegin = image + (frameWidth * sourceY) + sourceX;
    uint32_t* destinationBegin = image + (frameWidth * destinationY) + destinationX;

    size_t copyLength = copyWidth * 4;
    const int moveLineUpDown = sourceY >= destinationY ? 1 : -1;
    int startHeight = sourceY >= destinationY ? 0 : copyHeight - 1;

    uint32_t* source, * destination;
    if (sourceX >= destinationX) {
        for (int i = 0; i < copyHeight; i++) {
            source = sourceBegin + (frameWidth * startHeight);
            destination = destinationBegin + (frameWidth * startHeight);
            startHeight = startHeight + moveLineUpDown;
            memcpy(destination, source, copyLength);
        }
    } else {
        for (int i = 0; i < copyHeight; i++) {
            source = sourceBegin + (frameWidth * startHeight);
            destination = destinationBegin + (frameWidth * startHeight);
            startHeight = startHeight + moveLineUpDown;
            memmove(destination, source, copyLength);
        }
    }
}

static inline void _ewk_view_single_scroll_process_single(Ewk_View_Smart_Data* smartData, void* pixels, Evas_Coord width, Evas_Coord height, const Ewk_Scroll_Request* scrollRequest)
{
    Evas_Coord scrollX, scrollY, scrollWidth, scrollHeight;

    DBG("%d,%d + %d,%d %+03d,%+03d, store: %p %dx%d",
        scrollRequest->x, scrollRequest->y, scrollRequest->w, scrollRequest->h, scrollRequest->dx, scrollRequest->dy, pixels, width, height);

    scrollX = scrollRequest->x;
    scrollY = scrollRequest->y;
    scrollWidth = scrollRequest->w;
    scrollHeight = scrollRequest->h;

    if (abs(scrollRequest->dx) >= scrollWidth || abs(scrollRequest->dy) >= scrollHeight) {
        /* doubt webkit would be so stupid... */
        DBG("full page scroll %+03d,%+03d. convert to repaint %d,%d + %dx%d",
            scrollRequest->dx, scrollRequest->dy, scrollX, scrollY, scrollWidth, scrollHeight);
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        _ewk_view_single_scroll_repaint_add(smartData, scrollX, scrollY, scrollWidth, scrollHeight);
#else
        ewk_view_repaint_add(smartData->_priv, scrollX, scrollY, scrollWidth, scrollHeight);
#endif
        return;
    }

    if (scrollX < 0) {
        scrollWidth += scrollX;
        scrollX = 0;
    }
    if (scrollY < 0) {
        scrollHeight += scrollY;
        scrollY = 0;
    }

    if (scrollX + scrollWidth > width)
        scrollWidth = width - scrollX;
    if (scrollY + scrollHeight > height)
        scrollHeight = height - scrollY;

    if (scrollWidth < 0)
        scrollWidth = 0;
    if (scrollHeight < 0)
        scrollHeight = 0;

    EINA_SAFETY_ON_TRUE_RETURN(!scrollWidth || !scrollHeight);

    int sourceX = scrollRequest->dx < 0 ? abs(scrollRequest->dx) : 0;
    int sourceY = scrollRequest->dy < 0 ? abs(scrollRequest->dy) : 0;
    int destinationX = scrollRequest->dx < 0 ? 0 : scrollRequest->dx;
    int destinationY = scrollRequest->dy < 0 ? 0 : scrollRequest->dy;
    int copyWidth = scrollWidth - abs(scrollRequest->dx);
    int copyHeight = scrollHeight - abs(scrollRequest->dy);
    if (scrollRequest->dx || scrollRequest->dy) {
        _ewk_view_screen_move(static_cast<uint32_t*>(pixels), destinationX, destinationY, sourceX, sourceY, copyWidth, copyHeight, scrollWidth);
        evas_object_image_data_update_add(smartData->backing_store, destinationX, destinationY, copyWidth, copyHeight);
    }

    Eina_Rectangle verticalUpdate;
    verticalUpdate.x = destinationX ? 0 : copyWidth - 1;
    verticalUpdate.y = 0;
    verticalUpdate.w = abs(scrollRequest->dx);
    verticalUpdate.h = scrollHeight;
    if (verticalUpdate.w && verticalUpdate.h)
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        _ewk_view_single_scroll_repaint_add(smartData, verticalUpdate.x, verticalUpdate.y, verticalUpdate.w, verticalUpdate.h);
#else
        ewk_view_repaint_add(smartData->_priv, verticalUpdate.x, verticalUpdate.y, verticalUpdate.w, verticalUpdate.h);
#endif

    Eina_Rectangle horizontalUpdate;
    horizontalUpdate.x = destinationX;
    horizontalUpdate.y = destinationY ? 0 : copyHeight - 1;
    horizontalUpdate.w = copyWidth;
    horizontalUpdate.h = abs(scrollRequest->dy);
    if (horizontalUpdate.w && horizontalUpdate.h)
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        _ewk_view_single_scroll_repaint_add(smartData, horizontalUpdate.x, horizontalUpdate.y, horizontalUpdate.w, horizontalUpdate.h);
#else
        ewk_view_repaint_add(smartData->_priv, horizontalUpdate.x, horizontalUpdate.y, horizontalUpdate.w, horizontalUpdate.h);
#endif
}

static Eina_Bool _ewk_view_single_smart_scrolls_process(Ewk_View_Smart_Data* smartData)
{
    const Ewk_Scroll_Request* sr;
    const Ewk_Scroll_Request* sr_end;
    Evas_Coord ow, oh;
    size_t count;
    void* pixels = evas_object_image_data_get(smartData->backing_store, 1);
    evas_object_image_size_get(smartData->backing_store, &ow, &oh);

    sr = ewk_view_scroll_requests_get(smartData->_priv, &count);
    sr_end = sr + count;
    for (; sr < sr_end; sr++)
        _ewk_view_single_scroll_process_single(smartData, pixels, ow, oh, sr);

    evas_object_image_data_set(smartData->backing_store, pixels);

    return true;
}

static Eina_Bool _ewk_view_single_smart_repaints_process(Ewk_View_Smart_Data* smartData)
{
    Ewk_View_Paint_Context* context;
    Evas_Coord ow, oh;
    void* pixels;
    Eina_Rectangle* rect;
    const Eina_Rectangle* paintRequest;
    const Eina_Rectangle* paintRequestEnd;
    Eina_Tiler* tiler;
    Eina_Iterator* iterator;
    cairo_status_t status;
    cairo_surface_t* surface;
    cairo_format_t format;
    cairo_t* cairo;
    size_t count;
    Eina_Bool result = true;

    if (smartData->animated_zoom.zoom.current < 0.00001) {
        Evas_Object* clip = evas_object_clip_get(smartData->backing_store);
        Evas_Coord width, height, centerWidth, centerHeight;
        // reset effects of zoom_weak_set()
        evas_object_image_fill_set
            (smartData->backing_store, 0, 0, smartData->view.w, smartData->view.h);
        evas_object_move(clip, smartData->view.x, smartData->view.y);

        width = smartData->view.w;
        height = smartData->view.h;

        ewk_frame_contents_size_get(smartData->main_frame, &centerWidth, &centerHeight);
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame)) {
            const float zoom = ewk_frame_page_zoom_get(smartData->main_frame);
            centerWidth *= zoom;
            centerHeight *= zoom;
        }
#endif
        if (width > centerWidth)
            width = centerWidth;
        if (height > centerHeight)
            height = centerHeight;
        evas_object_resize(clip, width, height);
    }

    pixels = evas_object_image_data_get(smartData->backing_store, 1);
    evas_object_image_size_get(smartData->backing_store, &ow, &oh);

#if USE(CAIRO)
    format = CAIRO_FORMAT_ARGB32;
#endif
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    float zoom = 1.0;
    if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame))
        zoom = ewk_frame_page_zoom_get(smartData->main_frame);

    const int scaled_w = (int)ceil((ow + 1) / zoom);
    const int scaled_h = (int)ceil((oh + 1) / zoom);
#endif

    surface = cairo_image_surface_create_for_data
                  (static_cast<unsigned char*>(pixels), format, ow, oh, ow * 4);
    status = cairo_surface_status(surface);
    if (status != CAIRO_STATUS_SUCCESS) {
        ERR("could not create surface from data %dx%d: %s",
            ow, oh, cairo_status_to_string(status));
        result = false;
#if !ENABLE(TIZEN_FIX_PREVENT_DEFECT)
        goto error_cairo_surface;
#else
        goto error_cairo;
#endif
    }
    cairo = cairo_create(surface);
    status = cairo_status(cairo);
    if (status != CAIRO_STATUS_SUCCESS) {
        ERR("could not create cairo from surface %dx%d: %s",
            ow, oh, cairo_status_to_string(status));
        result = false;
        goto error_cairo;
    }

#if !ENABLE(TIZEN_SET_RECT_ANTIALIAS_NONE)
    // FIXME: this option break http://www.w3.org/Graphics/SVG/Test/20080912/htmlEmbedHarness/paint-stroke-05-t.html
    // To be investigated : Re-activated because of white line matter
    cairo_set_antialias(cairo, CAIRO_ANTIALIAS_NONE);
#endif
    context = ewk_view_paint_context_new(smartData->_priv, cairo);
    if (!context) {
        ERR("could not create paint context");
        result = false;
        goto error_paint_context;
    }

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    tiler = eina_tiler_new(scaled_w, scaled_h);
#else
    tiler = eina_tiler_new(ow, oh);
#endif
    if (!tiler) {
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        ERR("could not create tiler %dx%d", scaled_w, scaled_h);
#else
        ERR("could not create tiler %dx%d", ow, oh);
#endif
        result = false;
        goto error_tiler;
    }

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    int sx, sy;
    ewk_frame_scroll_pos_get(smartData->main_frame, &sx, &sy);

    int unscaled_sx, unscaled_sy;
    ewk_frame_visible_content_geometry_unscaled_get(smartData->main_frame, false, &unscaled_sx, &unscaled_sy, NULL, NULL);
#endif
    ewk_view_layout_if_needed_recursive(smartData->_priv);

    paintRequest = ewk_view_repaints_pop(smartData->_priv, &count);
    paintRequestEnd = paintRequest + count;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    for (; paintRequest < paintRequestEnd; paintRequest++) {
        DBG("Processing repaint:%d,%d+%dx%d tiler:%dx%d", paintRequest->x, paintRequest->y, paintRequest->w, paintRequest->h, scaled_w, scaled_h);
#else
    for (; paintRequest < paintRequestEnd; paintRequest++) {
#endif

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        Eina_Rectangle dirty_rect = {
            paintRequest->x - (sx / zoom),
            paintRequest->y - (sy / zoom),
            paintRequest->w,
            paintRequest->h,
        };
        eina_tiler_rect_add(tiler, &dirty_rect);
#else
        eina_tiler_rect_add(tiler, paintRequest);
#endif
    }

    iterator = eina_tiler_iterator_new(tiler);
    if (!iterator) {
        ERR("could not get iterator for tiler");
        result = false;
        goto error_iterator;
    }

    ewk_view_layout_if_needed_recursive(smartData->_priv);

#if !ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    int scrollX, scrollY;
    ewk_frame_scroll_pos_get(smartData->main_frame, &scrollX, &scrollY);
#endif

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    EINA_ITERATOR_FOREACH(iterator, rect) {
        Eina_Rectangle repaint_rect = {
             rect->x + (sx / zoom),
             rect->y + (sy / zoom),
             rect->w,
             rect->h,
        };
        DBG("r:%d,%d+%dx%d scroll:%d,%d", rect->x, rect->y, rect->w, rect->h, sx, sy);
        DBG("repaint_rect:%d,%d+%dx%d uscroll:%d,%d zoom:%f", repaint_rect.x, repaint_rect.y, repaint_rect.w, repaint_rect.h, unscaled_sx, unscaled_sy, zoom);
#else
    EINA_ITERATOR_FOREACH(iterator, rect) {
        Eina_Rectangle scrolled_rect = {
            rect->x + scrollX, rect->y + scrollY,
            rect->w, rect->h
        };
#endif

        ewk_view_paint_context_save(context);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        ewk_view_paint_context_translate(context, -unscaled_sx, -unscaled_sy);
        ewk_view_paint_context_scale(context, zoom, zoom);
        
        ewk_view_paint_context_clip(context, &repaint_rect);
        ewk_view_paint_context_paint_contents(context, &repaint_rect);
#else
        if ((scrollX) || (scrollY))
            ewk_view_paint_context_translate(context, -scrollX, -scrollY);

        ewk_view_paint_context_clip(context, &scrolled_rect);
        ewk_view_paint_context_paint_contents(context, &scrolled_rect);
#endif

        ewk_view_paint_context_restore(context);
        evas_object_image_data_update_add
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
            (smartData->backing_store,
             lrintf(zoom * rect->x),
             lrintf(zoom * rect->y),
             lrintf(zoom * rect->w),
             lrintf(zoom * rect->h));
#else
            (smartData->backing_store, rect->x, rect->y, rect->w, rect->h);
#endif
    }
    eina_iterator_free(iterator);

error_iterator:
    eina_tiler_free(tiler);
error_tiler:
    ewk_view_paint_context_free(context);
error_paint_context:
    cairo_destroy(cairo);
error_cairo:
    cairo_surface_destroy(surface);
error_cairo_surface:
    evas_object_image_data_set(smartData->backing_store, pixels); /* dec refcount */

    return result;
}

static Eina_Bool _ewk_view_single_smart_zoom_weak_set(Ewk_View_Smart_Data* smartData, float zoom, Evas_Coord centerX, Evas_Coord centerY)
{
    // TODO: review
    float scale = zoom / smartData->animated_zoom.zoom.start;
    Evas_Coord w = smartData->view.w * scale;
    Evas_Coord h = smartData->view.h * scale;
    Evas_Coord dx, dy, cw, ch;
    Evas_Object* clip = evas_object_clip_get(smartData->backing_store);

    ewk_frame_contents_size_get(smartData->main_frame, &cw, &ch);
    if (smartData->view.w > 0 && smartData->view.h > 0) {
        dx = (w * (smartData->view.w - centerX)) / smartData->view.w;
        dy = (h * (smartData->view.h - centerY)) / smartData->view.h;
    } else {
        dx = 0;
        dy = 0;
    }

    evas_object_image_fill_set(smartData->backing_store, centerX + dx, centerY + dy, w, h);

    if (smartData->view.w > 0 && smartData->view.h > 0) {
        dx = ((smartData->view.w - w) * centerX) / smartData->view.w;
        dy = ((smartData->view.h - h) * centerY) / smartData->view.h;
    } else {
        dx = 0;
        dy = 0;
    }
    evas_object_move(clip, smartData->view.x + dx, smartData->view.y + dy);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (ewk_frame_zoom_cairo_scaling_get(smartData->main_frame)) {
        cw *= zoom;
        ch *= zoom;
        if (cw < w)
            w = cw;
        if (ch < h)
            h = ch;
    } else {
        if (cw < smartData->view.w)
            w = cw * scale;
        if (ch < smartData->view.h)
            h = ch * scale;
    }
#else
    if (cw < smartData->view.w)
        w = cw * scale;
    if (ch < smartData->view.h)
        h = ch * scale;
#endif
    evas_object_resize(clip, w, h);
    return true;
}

static void _ewk_view_single_smart_zoom_weak_smooth_scale_set(Ewk_View_Smart_Data* smartData, Eina_Bool smooth_scale)
{
    evas_object_image_smooth_scale_set(smartData->backing_store, smooth_scale);
}

static void _ewk_view_single_smart_bg_color_set(Ewk_View_Smart_Data* smartData, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
{
    evas_object_image_alpha_set(smartData->backing_store, alpha < 255);
}

Eina_Bool ewk_view_single_smart_set(Ewk_View_Smart_Class* api)
{
    if (!ewk_view_base_smart_set(api))
        return false;

    if (EINA_UNLIKELY(!_parent_sc.sc.add))
        ewk_view_base_smart_set(&_parent_sc);

    api->sc.add = _ewk_view_single_smart_add;
    api->sc.resize = _ewk_view_single_smart_resize;

    api->backing_store_add = _ewk_view_single_smart_backing_store_add;
    api->scrolls_process = _ewk_view_single_smart_scrolls_process;
    api->repaints_process = _ewk_view_single_smart_repaints_process;
    api->zoom_weak_set = _ewk_view_single_smart_zoom_weak_set;
    api->zoom_weak_smooth_scale_set = _ewk_view_single_smart_zoom_weak_smooth_scale_set;
    api->bg_color_set = _ewk_view_single_smart_bg_color_set;
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
    api->selective_rendering_set = _ewk_view_single_selective_rendering_set;
    api->selective_rendering_is_enabled = _ewk_view_single_selective_rendering_is_enabled;
#endif

    return true;
}

static inline Evas_Smart* _ewk_view_single_smart_class_new(void)
{
#if ENABLE(TIZEN_SMART_CLASS_TYPE_STR)
    static Ewk_View_Smart_Class api = EWK_VIEW_SMART_CLASS_INIT_VERSION;
    const char *name = eina_stringshare_add("Ewk_View_Single");
    api.sc.name = name;
#else
    static Ewk_View_Smart_Class api = EWK_VIEW_SMART_CLASS_INIT_NAME_VERSION("Ewk_View_Single");
#endif
    static Evas_Smart* smart = 0;

    if (EINA_UNLIKELY(!smart)) {
        ewk_view_single_smart_set(&api);
        smart = evas_smart_class_new(&api.sc);
    }

    return smart;
}

Evas_Object* ewk_view_single_add(Evas* canvas)
{
    return evas_object_smart_add(canvas, _ewk_view_single_smart_class_new());
}
