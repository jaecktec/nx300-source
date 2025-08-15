/*
    Copyright (C) 2009-2010 Samsung Electronics
    Copyright (C) 2009-2010 ProFUSION embedded systems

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
#include "ewk_tiled_backing_store.h"

#include "ewk_private.h"
#include "ewk_tiled_matrix.h"
#include "ewk_tiled_private.h"
#include <Ecore.h>
#include <Eina.h>
#include <algorithm>
#include <errno.h>
#include <math.h>
#include <stdio.h> // XXX REMOVE ME LATER
#include <stdlib.h>
#include <string.h>

#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
#define HEAVY_TILE_TIME_LIMIT 5000 // heavy tile time limit (5ms)
#endif

#define IDX(column, row, rowspan) (column + (row * rowspan))

typedef struct _Ewk_Tiled_Backing_Store_Data Ewk_Tiled_Backing_Store_Data;
typedef struct _Ewk_Tiled_Backing_Store_Item Ewk_Tiled_Backing_Store_Item;
typedef struct _Ewk_Tiled_Backing_Store_Pre_Render_Request Ewk_Tiled_Backing_Store_Pre_Render_Request;

struct _Ewk_Tiled_Backing_Store_Item {
    EINA_INLIST;
    Ewk_Tile* tile;
    struct {
        Evas_Coord x, y, width, height;
    } geometry;
    bool smoothScale;
};

struct _Ewk_Tiled_Backing_Store_Pre_Render_Request {
    EINA_INLIST;
    unsigned long column, row;
    float zoom;
};

struct _Ewk_Tiled_Backing_Store_Data {
    Evas_Object_Smart_Clipped_Data base;
    Evas_Object* self;
    Evas_Object* contentsClipper;
    struct {
        Eina_Inlist** items;
        Evas_Coord x, y, width, height;
        long columns, rows;
        struct {
            Evas_Coord width, height;
            float zoom;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
            Eina_Bool enable_scale:1;
#endif
            bool zoomWeakSmoothScale : 1;
            bool hasAlpha : 1;
        } tile;
        struct {
            struct {
                Evas_Coord x, y;
            } current, old, base, zoomCenter;
        } offset;
        bool visible : 1;
    } view;
    Evas_Colorspace colorSpace;
    struct {
        Ewk_Tile_Matrix* matrix;
        struct {
            unsigned long column, row;
        } base;
        struct {
            unsigned long columns, rows;
        } current, old;
        Evas_Coord width, height;
    } model;
    struct {
        Eina_Bool (*callback)(void* data, Ewk_Tile* tile, const Eina_Rectangle* area);
        void* data;
        Eina_Inlist* preRenderRequests;
        Ecore_Idler* idler;
        bool disabled;
        bool suspend : 1;
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
        struct {
            Eina_Bool enabled; // Set if selective tile rendering should be used. This setting allows to create a new tiles when are needed.
            Eina_Bool renderOnNext; // Set if selective tile rendering should be used during next call of _ewk_tiled2_backing_store_updates_process function.
            Ecore_Idle_Enterer *idlerEnterer;
        } selectiveRender;
#endif
#if ENABLE(TIZEN_VIEWPORT_FAST_RENDERING)
        bool viewportRenderFirst;
        Ecore_Job* updateDeferred;
#endif
    } render;
    struct {
        void* (*preCallback)(void* data, Evas_Object* ewkBackingStore);
        void* preData;
        void* (*postCallback)(void* data, void* preData, Evas_Object* ewkBackingStore);
        void* postData;
    } process;
    struct {
        bool any : 1;
        bool position : 1;
        bool size : 1;
        bool model : 1;
        bool offset : 1;
#if ENABLE(TIZEN_TILE_MATRIX_LIST)
        bool layout:1;
#endif
#if ENABLE(TIZEN_FIX_EMAIL_ONE_TILE_DISPLAY)
        bool needLayout:1;
#endif
    } changed;
#ifdef DEBUG_MEM_LEAKS
    Ecore_Event_Handler* sigUsr;
#endif
};

#if ENABLE(TIZEN_SELECTIVE_RENDERING)
#define SELECTIVE_RENDER_TIMER_INTERVAL 0.005f // Time interval when selective rendering will be called.
#endif

static Evas_Smart_Class _parent_sc = EVAS_SMART_CLASS_INIT_NULL;
int _ewk_tiled_log_dom = -1;

#define PRIV_DATA_GET_OR_RETURN(obj, ptr, ...)                       \
    Ewk_Tiled_Backing_Store_Data* ptr = static_cast<Ewk_Tiled_Backing_Store_Data*>(evas_object_smart_data_get(obj)); \
    if (!ptr) {                                                      \
        CRITICAL("no private data in obj=%p", obj);                  \
        return __VA_ARGS__;                                          \
    }

static void _ewk_tiled_backing_store_fill_renderers(Ewk_Tiled_Backing_Store_Data* priv);
static inline void _ewk_tiled_backing_store_view_dbg(const Ewk_Tiled_Backing_Store_Data* priv);
static inline void _ewk_tiled_backing_store_changed(Ewk_Tiled_Backing_Store_Data* priv);
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
static inline void _ewk_tiled_backing_store_item_process_idler_start(Ewk_Tiled_Backing_Store_Data *priv);
#endif

#if ENABLE(TIZEN_VIEWPORT_FAST_RENDERING)
static void _ewk_tiled_backing_store_update_process_deferred(void * data)
{
    Ewk_Tiled_Backing_Store_Data* priv = static_cast<Ewk_Tiled_Backing_Store_Data*>(data);
    Eina_Rectangle request = {0, 0, priv->model.width, priv->model.height};
    ewk_tiled_backing_store_update(priv->self, &request);
    _ewk_tiled_backing_store_changed(priv);
    ewk_tiled_backing_store_viewport_render_set(priv->self, false);
    ecore_job_del(priv->render.updateDeferred);
    priv->render.updateDeferred = 0;
}
#endif

static inline void _ewk_tiled_backing_store_updates_process(Ewk_Tiled_Backing_Store_Data* priv)
{
    void* data = 0;

    /* Do not process updates. Note that we still want to get updates requests
     * in the queue in order to not miss any updates after the render is
     * resumed.
     */
    if (priv->render.suspend || !priv->view.visible)
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
    if (!priv->render.selectiveRender.enabled)
#endif
        return;

#if ENABLE(TIZEN_VIEWPORT_FAST_RENDERING)
    if (priv->render.viewportRenderFirst) {
        if (priv->render.updateDeferred)
            return;
        ewk_tiled_backing_store_updates_clear(priv->self);
        Eina_Rectangle request = {-priv->view.offset.current.x / priv->view.tile.zoom,
                                    -priv->view.offset.current.y / priv->view.tile.zoom,
                                    priv->view.width / priv->view.tile.zoom,
                                    priv->view.height / priv->view.tile.zoom};
        ewk_tiled_backing_store_update(priv->self, &request);
        ewk_tile_matrix_viewport_updates_process(priv->model.matrix);
        priv->render.updateDeferred = ecore_job_add( _ewk_tiled_backing_store_update_process_deferred, priv);
        return;
    }
#endif

    if (priv->process.preCallback)
        data = priv->process.preCallback(priv->process.preData, priv->self);

#if ENABLE(TIZEN_SELECTIVE_RENDERING)
    if (priv->render.selectiveRender.enabled)
        ewk_tile_matrix_selective_rendering_updates_process(priv->model.matrix);
    else
#endif
        ewk_tile_matrix_updates_process(priv->model.matrix);

    if (priv->process.postCallback)
        priv->process.postCallback(priv->process.postData, data, priv->self);
}
#if !ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)

static int _ewk_tiled_backing_store_flush(void* data)
{
    Ewk_Tiled_Backing_Store_Data* priv = static_cast<Ewk_Tiled_Backing_Store_Data*>(data);
    Ewk_Tile_Unused_Cache* tiledUnusedCache = ewk_tile_matrix_unused_cache_get(priv->model.matrix);

    if (tiledUnusedCache) {
        DBG("flush unused tile cache.");
        ewk_tile_unused_cache_auto_flush(tiledUnusedCache);
    } else
        ERR("no cache?!");

    return 0;
}

#endif

static Ewk_Tile* _ewk_tiled_backing_store_tile_new(Ewk_Tiled_Backing_Store_Data* priv, unsigned long column, unsigned long row, float zoom)
{
    Ewk_Tile* tile;
    Evas* evas = evas_object_evas_get(priv->self);
    if (!evas) {
        CRITICAL("evas_object_evas_get failed!");
        return 0;
    }
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    tile = ewk_tile_matrix_tile_new
        (priv->model.matrix, evas, column, row, zoom, priv->view.tile.enable_scale);

#else
    tile = ewk_tile_matrix_tile_new
               (priv->model.matrix, evas, column, row, zoom);

#endif
    if (!tile) {
        CRITICAL("ewk_tile_matrix_tile_new failed!");
        return 0;
    }

    return tile;
}

static void _ewk_tiled_backing_store_item_move(Ewk_Tiled_Backing_Store_Item* item, Evas_Coord x, Evas_Coord y)
{
    item->geometry.x = x;
    item->geometry.y = y;

    if (item->tile)
        evas_object_move(item->tile->image, x, y);
}

static void _ewk_tiled_backing_store_item_resize(Ewk_Tiled_Backing_Store_Item* item, Evas_Coord width, Evas_Coord height)
{
    item->geometry.width = width;
    item->geometry.height = height;

    if (item->tile) {
        evas_object_resize(item->tile->image, width, height);
        evas_object_image_fill_set(item->tile->image, 0, 0, width, height);
    }
}

static void _ewk_tiled_backing_store_tile_associate(Ewk_Tiled_Backing_Store_Data* priv, Ewk_Tile* tile, Ewk_Tiled_Backing_Store_Item* item)
{
    if (item->tile)
        CRITICAL("item->tile=%p, but it should be 0!", item->tile);
    item->tile = tile;
    evas_object_move(item->tile->image, item->geometry.x, item->geometry.y);
    evas_object_resize(item->tile->image, item->geometry.width, item->geometry.height);
    evas_object_image_fill_set
        (item->tile->image, 0, 0, item->geometry.width, item->geometry.height);
    evas_object_image_smooth_scale_set(item->tile->image, item->smoothScale);
    evas_object_image_alpha_set(item->tile->image, priv->view.tile.hasAlpha);

    if (!ewk_tile_visible_get(tile))
        evas_object_smart_member_add(tile->image, priv->self);

    ewk_tile_show(tile);
}

static void _ewk_tiled_backing_store_tile_dissociate(Ewk_Tiled_Backing_Store_Data* priv, Ewk_Tiled_Backing_Store_Item* item, double lastUsed)
{
#if !ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    Ewk_Tile_Unused_Cache* tileUnusedCache;
#endif
    ewk_tile_hide(item->tile);
    if (!ewk_tile_visible_get(item->tile))
        evas_object_smart_member_del(item->tile->image);
    ewk_tile_matrix_tile_put(priv->model.matrix, item->tile, lastUsed);
#if !ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    tileUnusedCache = ewk_tile_matrix_unused_cache_get(priv->model.matrix);
    ewk_tile_unused_cache_auto_flush(tileUnusedCache);
#endif

    item->tile = 0;
}

static void _ewk_tiled_backing_store_tile_dissociate_all(Ewk_Tiled_Backing_Store_Data* priv)
{
    Eina_Inlist* list;
    Ewk_Tiled_Backing_Store_Item* item;
    int i;
    double last_used = ecore_loop_time_get();

    for (i = 0; i < priv->view.rows; i++) {
        list = priv->view.items[i];
        EINA_INLIST_FOREACH(list, item)
            if (item->tile)
                _ewk_tiled_backing_store_tile_dissociate(priv, item, last_used);
    }
}

static inline Eina_Bool _ewk_tiled_backing_store_pre_render_request_add(Ewk_Tiled_Backing_Store_Data* priv, unsigned long column, unsigned long row, float zoom)
{
    Ewk_Tiled_Backing_Store_Pre_Render_Request* request;

    request = static_cast<Ewk_Tiled_Backing_Store_Pre_Render_Request*>(malloc(sizeof(*request)));
    if (!request)
        return false;

    priv->render.preRenderRequests = eina_inlist_append
                                           (priv->render.preRenderRequests, EINA_INLIST_GET(request));

    request->column = column;
    request->row = row;
    request->zoom = zoom;

    return true;
}

static inline void _ewk_tiled_backing_store_pre_render_request_del(Ewk_Tiled_Backing_Store_Data* priv, Ewk_Tiled_Backing_Store_Pre_Render_Request* request)
{
    priv->render.preRenderRequests = eina_inlist_remove
                                           (priv->render.preRenderRequests, EINA_INLIST_GET(request));
    free(request);
}

static inline Ewk_Tiled_Backing_Store_Pre_Render_Request* _ewk_tiled_backing_store_pre_render_request_first(const Ewk_Tiled_Backing_Store_Data* priv)
{
    return EINA_INLIST_CONTAINER_GET(
               priv->render.preRenderRequests,
               Ewk_Tiled_Backing_Store_Pre_Render_Request);
}

static void _ewk_tiled_backing_store_pre_render_request_flush(Ewk_Tiled_Backing_Store_Data* priv)
{
    Eina_Inlist** preRenderList = &priv->render.preRenderRequests;
    while (*preRenderList) {
        Ewk_Tiled_Backing_Store_Pre_Render_Request* request;
        request = _ewk_tiled_backing_store_pre_render_request_first(priv);
        *preRenderList = eina_inlist_remove(*preRenderList, *preRenderList);
        free(request);
    }
}

static void _ewk_tiled_backing_store_pre_render_request_clear(Ewk_Tiled_Backing_Store_Data* priv)
{
    Eina_Inlist** preRenderList = &priv->render.preRenderRequests;
    Eina_Inlist* iter = *preRenderList, *tmp;
    while (iter) {
        Ewk_Tiled_Backing_Store_Pre_Render_Request* request =
            EINA_INLIST_CONTAINER_GET(
                iter, Ewk_Tiled_Backing_Store_Pre_Render_Request);
        tmp = iter->next;
        *preRenderList = eina_inlist_remove(*preRenderList, iter);
        iter = tmp;
        free(request);
    }
}

/* assumes priv->process.preCallback was called if required! */
static void _ewk_tiled_backing_store_pre_render_request_process_single(Ewk_Tiled_Backing_Store_Data* priv)
{
    Ewk_Tiled_Backing_Store_Pre_Render_Request* request;
    Eina_Rectangle area;
    Ewk_Tile_Matrix* tileMatrix = priv->model.matrix;
    Ewk_Tile* tile;
#if !ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    Ewk_Tile_Unused_Cache* tileUnusedCache;
#endif
    unsigned long column, row;
    float zoom;
    double last_used = ecore_loop_time_get();

#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
    if (priv->render.suspend)
        return;
#endif
    request = _ewk_tiled_backing_store_pre_render_request_first(priv);
    if (!request)
        return;

    column = request->column;
    row = request->row;
    zoom = request->zoom;

#if !ENABLE(TIZEN_PRE_RENDER_TILES_CREATED_AFTER_SCROLL)
    if (ewk_tile_matrix_tile_exact_exists(tileMatrix, column, row, zoom)) {
        DBG("no pre-render required for tile %lu,%lu @ %f.", column, row, zoom);
        goto end;
    }

    tile = _ewk_tiled_backing_store_tile_new(priv, column, row, zoom);
#else
    if (!ewk_tile_matrix_tile_is_pre_renderable(tileMatrix, column, row, zoom)) {
        DBG("no pre-render required for tile %lu,%lu @ %f.", column, row, zoom);
        goto end;
    }
    tile = ewk_tile_matrix_tile_exact_get(tileMatrix, column, row, zoom);

    if (!tile)
        tile = _ewk_tiled_backing_store_tile_new(priv, column, row, zoom);
#endif

    if (!tile) {
#if ENABLE(TIZEN_EWK_ERROR_LOG)
        CRITICAL("Couldn'tile create tile (%lu, %lu) z:%f", row, column, zoom);
#endif
        goto end;
    }

    area.x = 0;
    area.y = 0;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (priv->view.tile.enable_scale) {
        area.w = ceil(priv->view.tile.width / zoom);
        area.h = ceil(priv->view.tile.height / zoom);
    } else {
        area.w = priv->view.tile.width;
        area.h = priv->view.tile.height;
    }
#else
    area.w = priv->view.tile.width;
    area.h = priv->view.tile.height;
#endif

    priv->render.callback(priv->render.data, tile, &area);

#if ENABLE(TIZEN_TILE_ADD_PAINTED_STATE)
    if (!ewk_tile_state_painted_get(tile) && tile->visible)
        ewk_tile_state_painted_set(tile, EINA_TRUE);
#endif
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    evas_object_image_data_update_add(
        tile->image, 0, 0, priv->view.tile.width, priv->view.tile.height);
#else
    evas_object_image_data_update_add(
        tile->image,
        area.x, area.y, area.w, area.h);
#endif
    ewk_tile_matrix_tile_updates_clear(tileMatrix, tile);
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    ewk_tile_empty_clear(tile);
#endif

    ewk_tile_matrix_tile_put(tileMatrix, tile, last_used);

end:
    _ewk_tiled_backing_store_pre_render_request_del(priv, request);
#if !ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    tileUnusedCache = ewk_tile_matrix_unused_cache_get(priv->model.matrix);
    ewk_tile_unused_cache_auto_flush(tileUnusedCache);
#endif
}

static Eina_Bool _ewk_tiled_backing_store_item_process_idler_cb(void* data)
{
    Ewk_Tiled_Backing_Store_Data* priv = static_cast<Ewk_Tiled_Backing_Store_Data*>(data);

    if (priv->process.preCallback)
        data = priv->process.preCallback(priv->process.preData, priv->self);

    _ewk_tiled_backing_store_pre_render_request_process_single(priv);

    if (priv->process.postCallback)
        priv->process.postCallback(priv->process.postData, data, priv->self);

    if (!priv->render.preRenderRequests) {
        priv->render.idler = 0;
        return false;
    }

    return true;
}

static inline void _ewk_tiled_backing_store_item_process_idler_stop(Ewk_Tiled_Backing_Store_Data* priv)
{
    if (!priv->render.idler)
        return;

    ecore_idler_del(priv->render.idler);
    priv->render.idler = 0;
}

static inline void _ewk_tiled_backing_store_item_process_idler_start(Ewk_Tiled_Backing_Store_Data* priv)
{
    if (priv->render.idler || !priv->view.visible)
        return;
    priv->render.idler = ecore_idler_add(
        _ewk_tiled_backing_store_item_process_idler_cb, priv);
}

static Eina_Bool _ewk_tiled_backing_store_disable_render(Ewk_Tiled_Backing_Store_Data* priv)
{
    if (priv->render.suspend)
        return true;

    priv->render.suspend = true;
    _ewk_tiled_backing_store_item_process_idler_stop(priv);
    return true;
}

static Eina_Bool _ewk_tiled_backing_store_enable_render(Ewk_Tiled_Backing_Store_Data* priv)
{
    if (!priv->render.suspend)
        return true;

    priv->render.suspend = false;

    _ewk_tiled_backing_store_fill_renderers(priv);
    _ewk_tiled_backing_store_item_process_idler_start(priv);

    return true;
}

static inline Eina_Bool _ewk_tiled_backing_store_item_fill(Ewk_Tiled_Backing_Store_Data* priv, Ewk_Tiled_Backing_Store_Item* item, unsigned long column, unsigned long row)
{
    if (!priv->view.visible)
        return false;

    unsigned long currentColumn = priv->model.base.column + column;
    unsigned long currentRow = priv->model.base.row + row;
    double lastUsed = ecore_loop_time_get();

    if (currentColumn >= priv->model.current.columns || currentRow >= priv->model.current.rows) {
        if (item->tile)
            _ewk_tiled_backing_store_tile_dissociate(priv, item, lastUsed);
    } else {
        Ewk_Tile* tile;
        const float zoom = priv->view.tile.zoom;

        if (item->tile) {
            Ewk_Tile* old = item->tile;
            if (old->row != currentRow || old->col != currentColumn || old->zoom != zoom)
                _ewk_tiled_backing_store_tile_dissociate(priv, item, lastUsed);
            else if (old->row == currentRow && old->col == currentColumn && old->zoom == zoom)
                goto end;
        }

        tile = ewk_tile_matrix_tile_exact_get(priv->model.matrix, currentColumn, currentRow, zoom);

        if (!tile) {
            /* NOTE: it never returns 0 if item->tile was set! */
            if (item->tile) {
                CRITICAL("item->tile=%p, but it should be 0!", item->tile);
                _ewk_tiled_backing_store_tile_dissociate(priv, item,
                                                         lastUsed);
            }

            /* Do not add new requests to the render queue */
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
            if (!priv->render.suspend || priv->render.selectiveRender.enabled) {
#else
            if (!priv->render.suspend) {
#endif
                tile = _ewk_tiled_backing_store_tile_new(priv, currentColumn, currentRow, zoom);
                if (!tile) {
#if ENABLE(TIZEN_EWK_ERROR_LOG)
                    CRITICAL("Couldn'tile create tile (%lu, %lu) z:%f", currentColumn, currentRow, zoom);
#endif
                    return false;
                }
                _ewk_tiled_backing_store_tile_associate(priv, tile, item);
            }
        } else if (tile != item->tile) {
            if (item->tile)
                _ewk_tiled_backing_store_tile_dissociate(priv,
                                                         item, lastUsed);
            _ewk_tiled_backing_store_tile_associate(priv, tile, item);
        }

end:

        return true;
    }

    return true;
}

static Ewk_Tiled_Backing_Store_Item* _ewk_tiled_backing_store_item_add(Ewk_Tiled_Backing_Store_Data* priv, unsigned long column, unsigned long row)
{
    Ewk_Tiled_Backing_Store_Item* item;
    Evas_Coord x, y, tileWidth, tileHeight;

    DBG("ewkBackingStore%p", priv->self);

    item = static_cast<Ewk_Tiled_Backing_Store_Item*>(malloc(sizeof(*item)));
    if (!item)
        return 0;

    tileWidth = priv->view.tile.width;
    tileHeight = priv->view.tile.height;
    x = priv->view.offset.base.x + priv->view.x + tileWidth  *column;
    y = priv->view.offset.base.y + priv->view.y + tileHeight  *row;

    item->tile = 0;

    item->smoothScale = priv->view.tile.zoomWeakSmoothScale;
    _ewk_tiled_backing_store_item_move(item, x, y);
    _ewk_tiled_backing_store_item_resize(item, tileWidth, tileHeight);
    if (!_ewk_tiled_backing_store_item_fill(priv, item, column, row)) {
        free(item);
        return 0;
    }

    return item;
}

static void _ewk_tiled_backing_store_item_del(Ewk_Tiled_Backing_Store_Data* priv, Ewk_Tiled_Backing_Store_Item* item)
{
    if (item->tile) {
        double last_used = ecore_loop_time_get();
        _ewk_tiled_backing_store_tile_dissociate(priv, item, last_used);
    }

    free(item);
}

static void _ewk_tiled_backing_store_item_smooth_scale_set(Ewk_Tiled_Backing_Store_Item* item, Eina_Bool smoothScale)
{
    if (item->smoothScale == smoothScale)
        return;

    if (item->tile)
        evas_object_image_smooth_scale_set(item->tile->image, smoothScale);
}

static inline void _ewk_tiled_backing_store_changed(Ewk_Tiled_Backing_Store_Data* priv)
{
    if (priv->changed.any)
        return;
    evas_object_smart_changed(priv->self);
    priv->changed.any = true;
}

static void _ewk_tiled_backing_store_view_cols_end_del(Ewk_Tiled_Backing_Store_Data* priv, Eina_Inlist** rowList, unsigned int count)
{
    Eina_Inlist* nextItem;
    unsigned int i;

    if (!count)
        return;

    nextItem = (*rowList)->last;

    for (i = 0; i < count; i++) {
        Ewk_Tiled_Backing_Store_Item* item;
        item = EINA_INLIST_CONTAINER_GET(nextItem, Ewk_Tiled_Backing_Store_Item);
        nextItem = nextItem->prev;
        *rowList = eina_inlist_remove(*rowList, EINA_INLIST_GET(item));
        _ewk_tiled_backing_store_item_del(priv, item);
    }
}

static Eina_Bool _ewk_tiled_backing_store_view_cols_end_add(Ewk_Tiled_Backing_Store_Data* priv, Eina_Inlist** rowList, unsigned int baseColumn, unsigned int count)
{
    unsigned int i, row = rowList - priv->view.items;

    for (i = 0; i < count; i++, baseColumn++) {
        Ewk_Tiled_Backing_Store_Item* item;

        item = _ewk_tiled_backing_store_item_add(priv, baseColumn, row);
        if (!item) {
            CRITICAL("failed to add column %u of %u in row %u.", i, count, row);
            _ewk_tiled_backing_store_view_cols_end_del(priv, rowList, i);
            return false;
        }

        *rowList = eina_inlist_append(*rowList, EINA_INLIST_GET(item));
    }
    return true;
}

static void _ewk_tiled_backing_store_view_row_del(Ewk_Tiled_Backing_Store_Data* priv, Eina_Inlist* row)
{
    while (row) {
        Ewk_Tiled_Backing_Store_Item* item;
        item = EINA_INLIST_CONTAINER_GET(row, Ewk_Tiled_Backing_Store_Item);
        row = row->next;
        _ewk_tiled_backing_store_item_del(priv, item);
    }
}

static void _ewk_tiled_backing_store_view_rows_range_del(Ewk_Tiled_Backing_Store_Data* priv, Eina_Inlist** start, Eina_Inlist** end)
{
    for (; start < end; start++) {
        _ewk_tiled_backing_store_view_row_del(priv, *start);
        *start = 0;
    }
}

static void _ewk_tiled_backing_store_view_rows_all_del(Ewk_Tiled_Backing_Store_Data* priv)
{
    Eina_Inlist** start;
    Eina_Inlist** end;

    start = priv->view.items;
    end = priv->view.items + priv->view.rows;
    _ewk_tiled_backing_store_view_rows_range_del(priv, start, end);

    free(priv->view.items);
    priv->view.items = 0;
    priv->view.columns = 0;
    priv->view.rows = 0;
}

static void _ewk_tiled_backing_store_render(void* data, Ewk_Tile* tile, const Eina_Rectangle* area)
{
    Ewk_Tiled_Backing_Store_Data* priv = static_cast<Ewk_Tiled_Backing_Store_Data*>(data);

    INF("TODO %p (visible? %d) [%lu,%lu] %d,%d + %dx%d",
        tile, tile->visible, tile->col, tile->row, area->x, area->y, area->w, area->h);

    if (!tile->visible)
        return;

#if ENABLE(TIZEN_ZOOM_CHECK_BEFORE_PAINTING)
    if (priv->view.tile.zoom != tile->zoom)
        return; // todo: remove me later, don'tile even flag as dirty!
#else
    if (priv->view.tile.width != tile->width || priv->view.tile.height != tile->height)
        return; // todo: remove me later, don't even flag as dirty!
#endif

    EINA_SAFETY_ON_NULL_RETURN(priv->render.callback);
    if (!priv->render.callback(priv->render.data, tile, area))
        return;

    float scale = 1.0;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (priv->view.tile.enable_scale)
        scale = tile->zoom;
    evas_object_image_data_update_add(tile->image, area->x * scale, area->y * scale, area->w * scale, area->h * scale);
#else
    evas_object_image_data_update_add(tile->image, area->x, area->y, area->w, area->h);
#endif
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    ewk_tile_empty_clear(tile);
#endif
}

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
#if !ENABLE(TIZEN_REUSE_BIGGER_ZOOM_FIRST)
static unsigned int _tile_distance2(const void *data, Ewk_Tile *tile)
{
    Evas_Coord vx, vy;
    int x, y;
    int tx, ty;
    int vd;
    int zd;
    int ad;
    const Ewk_Tiled_Backing_Store_Data *priv = data;
    const int multiplier = 100000000; // make this multiplier very big, because
                                           // the zoom level difference is too small
                                           // compared to the pixel distance between
                                           // tiles
    float scale = 1.0;

    vx = priv->view.offset.current.x * -1;
    vy = priv->view.offset.current.y * -1;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (priv->view.tile.enable_scale)
        scale = priv->view.tile.zoom;
#endif

    tx = tile->x * scale;
    ty = tile->y * scale;

    // Calculating the distance to the viewport
    if (tx + tile->w < vx)
        x = vx - (tx + tile->w);
    else if (tx > vx + priv->view.w)
        x = tx - (vx + priv->view.w);
    else
        x = 0;

    if (ty + tile->h < vy)
        y = vy - (ty + tile->h);
    else if (ty > vy + priv->view.h)
        y = ty - (vy + priv->view.h);
    else
        y = 0;

    vd = (x*x + y*y);

    // Calculating difference from current zoom level
    zd = multiplier * fabsf(tile->zoom - priv->view.tile.zoom);

    // Calculating distance for non-active views
    ad = multiplier * !priv->view.visible;

    // return viewport distance + zoom level distance + view being inactive
    return vd + zd + ad;
}
#else
#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
static float _bigger_zoom_first(const void *data, Ewk_Tile *tile)
#else
static unsigned int _bigger_zoom_first(const void *data, Ewk_Tile *tile)
#endif
{
    Evas_Coord vx, vy;
    int x, y;
    int tx, ty;
    int vd;
    int zd;
    int ad;
    float diff_zoom = 0.0f;

    const Ewk_Tiled_Backing_Store_Data *priv = static_cast<const Ewk_Tiled_Backing_Store_Data*>(data);
    const long multiplier = 100000000; // make this multiplier very big, because
                                       // the zoom level difference is too small
                                       // compared to the pixel distance between
                                       // tiles
    float scale = 1.0;

    vx = priv->view.offset.current.x * -1;
    vy = priv->view.offset.current.y * -1;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (priv->view.tile.enable_scale)
        scale = priv->view.tile.zoom;
#endif

    tx = tile->x * scale;
    ty = tile->y * scale;

    // Calculating the distance to the viewport
    if (tx + tile->width < vx)
        x = vx - (tx + tile->width);
    else if (tx > vx + priv->view.width)
        x = tx - (vx + priv->view.width);
    else
        x = 0;

    if (ty + tile->height < vy)
        y = vy - (ty + tile->height);
    else if (ty > vy + priv->view.height)
        y = ty - (vy + priv->view.height);
    else
        y = 0;

    vd = (x*x + y*y);

    // To keep tiles for smallest zoom level as long as possible
    diff_zoom = (tile->zoom == priv->view.tile.zoom)?0.0f:tile->zoom;
    zd = multiplier * fabsf(diff_zoom);

    // Calculating distance for non-active views
    ad = multiplier * !priv->view.visible;

#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
    // Adopt drawing time to measure distance among tiles
    unsigned int ret = vd + zd + ad;
    if (tile->drawingTime >= HEAVY_TILE_TIME_LIMIT) {
        // if the tile has over HEAVY_TILE_TIME_LIMIT drawing time, it should remain in cache,
        // but what if there is no left tile which has less than HEAVY_TILE_TIME_LIMIT.
        // than in this case pre-render should consider the distance of the tile from viewport.
        int farmost_distance = priv->model.width * priv->model.width + priv->model.height * priv->model.height + 1;
        ret = ret * 100 / farmost_distance; // make the value into a percentage
    }
    return ret;
#else
    // return viewport distance + zoom level distance + view being inactive
    return vd + zd + ad;
#endif
}
#endif
#endif

static inline void _ewk_tiled_backing_store_model_matrix_create(Ewk_Tiled_Backing_Store_Data* priv, Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    if (priv->model.matrix) {
        _ewk_tiled_backing_store_view_rows_all_del(priv);

        priv->changed.offset = false;
        priv->changed.size = true;

        ewk_tile_matrix_free(priv->model.matrix);
    }

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
#if !ENABLE(TIZEN_REUSE_BIGGER_ZOOM_FIRST)
    priv->model.matrix = ewk_tile_matrix_new
        (tileUnusedCache, priv->model.current.columns, priv->model.current.rows, priv->view.tile.zoom,
         priv->colorSpace, priv->view.columns, priv->view.rows,
         _ewk_tiled_backing_store_render, priv, _tile_distance2, priv, evas_object_evas_get(priv->self));
#else
    priv->model.matrix = ewk_tile_matrix_new
        (tileUnusedCache, priv->model.current.columns, priv->model.current.rows, priv->view.tile.zoom,
         priv->colorSpace, priv->view.columns, priv->view.rows,
         _ewk_tiled_backing_store_render, priv, _bigger_zoom_first, priv, evas_object_evas_get(priv->self));
#endif
#else
    priv->model.matrix = ewk_tile_matrix_new(tileUnusedCache, priv->model.current.columns, priv->model.current.rows, priv->view.tile.zoom, priv->colorSpace, _ewk_tiled_backing_store_render, priv);
#endif
}

static void _ewk_tiled_backing_store_smart_member_del(Evas_Object* ewkBackingStore, Evas_Object* member)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    if (!priv->contentsClipper)
        return;
    evas_object_clip_unset(member);
    if (!evas_object_clipees_get(priv->contentsClipper))
        evas_object_hide(priv->contentsClipper);
}

static void _ewk_tiled_backing_store_smart_member_add(Evas_Object* ewkBackingStore, Evas_Object* member)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    if (!priv->contentsClipper)
        return;
    evas_object_clip_set(member, priv->contentsClipper);
    if (priv->view.visible)
        evas_object_show(priv->contentsClipper);
}

#ifdef DEBUG_MEM_LEAKS
static void _ewk_tiled_backing_store_mem_dbg(Ewk_Tiled_Backing_Store_Data* priv)
{
    static int run = 0;

    run++;

    printf("\n--- BEGIN DEBUG TILED BACKING STORE MEMORY [%d] --\n"
           "tile=%0.2f, obj=%p, priv=%p, view.items=%p, matrix=%p\n",
           run, ecore_loop_time_get(),
           priv->self, priv, priv->view.items, priv->model.matrix);

    ewk_tile_matrix_dbg(priv->model.matrix);
    ewk_tile_accounting_dbg();

    printf("--- END DEBUG TILED BACKING STORE MEMORY [%d] --\n\n", run);
}

static Eina_Bool _ewk_tiled_backing_store_sig_usr(void* data, int type, void* event)
{
#if !ENABLE(TIZEN_TILE_BASECODE)
    Ecore_Event_Signal_User* sig = (Ecore_Event_Signal_User*)event;
#endif
    Ewk_Tiled_Backing_Store_Data* priv = (Ewk_Tiled_Backing_Store_Data*)data;
#if !ENABLE(TIZEN_TILE_BASECODE)

    if (sig->number == 2) {
        Ewk_Tile_Unused_Cache* tileUnusedCache;
        tileUnusedCache = ewk_tile_matrix_unused_cache_get(priv->model.matrix);
        ewk_tile_unused_cache_auto_flush(tileUnusedCache);
    }

#endif
    _ewk_tiled_backing_store_view_dbg(priv);
    _ewk_tiled_backing_store_mem_dbg(priv);
    return true;
}
#endif

static void _ewk_tiled_backing_store_smart_add(Evas_Object* ewkBackingStore)
{
    Ewk_Tiled_Backing_Store_Data* priv;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    float scale = 1.0;
#endif

    DBG("ewkBackingStore=%p", ewkBackingStore);

    priv = static_cast<Ewk_Tiled_Backing_Store_Data*>(calloc(1, sizeof(*priv)));
    if (!priv)
        return;

    priv->self = ewkBackingStore;
    priv->view.tile.zoom = 1.0;
    priv->view.tile.width = defaultTileWidth;
    priv->view.tile.height = defaultTileHeigth;
    priv->view.offset.current.x = 0;
    priv->view.offset.current.y = 0;
    priv->view.offset.old.x = 0;
    priv->view.offset.old.y = 0;
    priv->view.offset.base.x = 0;
    priv->view.offset.base.y = 0;

#if ENABLE(TIZEN_VIEW_ACTIVE_SET)
    priv->view.visible = true;
#endif
    priv->model.base.column = 0;
    priv->model.base.row = 0;
    priv->model.current.columns = 1;
    priv->model.current.rows = 1;
    priv->model.old.columns = 0;
    priv->model.old.rows = 0;
    priv->model.width = 0;
    priv->model.height = 0;
    priv->render.suspend = false;
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
    priv->render.selectiveRender.renderOnNext = false;
    priv->render.selectiveRender.enabled = false;
    priv->render.selectiveRender.idlerEnterer = NULL;
#endif
#if ENABLE(TIZEN_VIEWPORT_FAST_RENDERING)
    priv->render.viewportRenderFirst = false;
    priv->render.updateDeferred = 0;
#endif
    priv->colorSpace = EVAS_COLORSPACE_ARGB8888; // TODO: detect it.
#if ENABLE(TIZEN_FIX_EMAIL_ONE_TILE_DISPLAY)
    priv->changed.needLayout = false;
#endif

    evas_object_smart_data_set(ewkBackingStore, priv);
    _parent_sc.add(ewkBackingStore);

    priv->contentsClipper = evas_object_rectangle_add(
        evas_object_evas_get(ewkBackingStore));
    evas_object_move(priv->contentsClipper, 0, 0);
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (priv->view.tile.enable_scale)
        scale = priv->view.tile.zoom;
#endif
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    evas_object_resize(priv->contentsClipper,
                       priv->model.width * scale,
                       priv->model.height * scale);
#else
    evas_object_resize(priv->contentsClipper,
                       priv->model.width, priv->model.height);
#endif
    evas_object_color_set(priv->contentsClipper, 255, 255, 255, 255);
    evas_object_show(priv->contentsClipper);
    evas_object_smart_member_add(priv->contentsClipper, ewkBackingStore);

    _ewk_tiled_backing_store_model_matrix_create(priv, 0);
    evas_object_move(priv->base.clipper, 0, 0);
    evas_object_resize(priv->base.clipper, 0, 0);
    evas_object_clip_set(priv->contentsClipper, priv->base.clipper);

#ifdef DEBUG_MEM_LEAKS
    priv->sigUsr = ecore_event_handler_add
                        (ECORE_EVENT_SIGNAL_USER, _ewk_tiled_backing_store_sig_usr, priv);
#endif
}

#if ENABLE(TIZEN_SELECTIVE_RENDERING)
static void _ewk_tiled_backing_store_free_cb(Evas_Object *ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    if (priv->render.selectiveRender.idlerEnterer)
       ecore_idle_enterer_del(priv->render.selectiveRender.idlerEnterer);
    priv->render.selectiveRender.idlerEnterer = NULL;
}
#endif

static void _ewk_tiled_backing_store_smart_del(Evas_Object* ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    DBG("ewkBackingStore%p", ewkBackingStore);
    Ewk_Tile_Unused_Cache* tileUnusedCache;

    tileUnusedCache = ewk_tile_matrix_unused_cache_get(priv->model.matrix);
    ewk_tile_unused_cache_unlock_area(tileUnusedCache);

#if !ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    _ewk_tiled_backing_store_flush(priv);
#endif

    _ewk_tiled_backing_store_pre_render_request_flush(priv);
    _ewk_tiled_backing_store_item_process_idler_stop(priv);
    _ewk_tiled_backing_store_view_rows_all_del(priv);

#ifdef DEBUG_MEM_LEAKS
    _ewk_tiled_backing_store_mem_dbg(priv);
    if (priv->sig_usr)
        ecore_event_handler_del(priv->sig_usr);
#endif

    ewk_tile_matrix_free(priv->model.matrix);
    evas_object_smart_member_del(priv->contentsClipper);
    evas_object_del(priv->contentsClipper);
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
    _ewk_tiled_backing_store_free_cb(ewkBackingStore);
#endif

    _parent_sc.del(ewkBackingStore);

#ifdef DEBUG_MEM_LEAKS
    printf("\nIMPORTANT: TILED BACKING STORE DELETED (may be real leaks)\n");
    ewk_tile_accounting_dbg();
#endif
}

static void _ewk_tiled_backing_store_smart_move(Evas_Object* ewkBackingStore, Evas_Coord x, Evas_Coord y)
{
    DBG("ewkBackingStore%p, new pos: %dx%d", ewkBackingStore, x, y);

    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);

    if (priv->changed.position)
        return;

    if (priv->view.x == x && priv->view.y == y)
        return;

    priv->changed.position = true;
    _ewk_tiled_backing_store_changed(priv);
}

static void _ewk_tiled_backing_store_smart_resize(Evas_Object* ewkBackingStore, Evas_Coord width, Evas_Coord height)
{
    DBG("ewkBackingStore%p, new size: %dx%d", ewkBackingStore, width, height);

    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);

    if (priv->changed.size)
        return;

    if (priv->view.width == width && priv->view.height == height)
        return;

    priv->changed.size = true;
    _ewk_tiled_backing_store_changed(priv);
}

static void _ewk_tiled_backing_store_smart_show(Evas_Object* ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    priv->view.visible = true;
    ewk_tiled_backing_store_enable_render(ewkBackingStore);
    _parent_sc.show(ewkBackingStore);
}

static void _ewk_tiled_backing_store_smart_hide(Evas_Object* ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    priv->view.visible = false;
    ewk_tiled_backing_store_disable_render(ewkBackingStore);
    _ewk_tiled_backing_store_tile_dissociate_all(priv);
    _parent_sc.hide(ewkBackingStore);
}

static void _ewk_tiled_backing_store_recalc_renderers(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord width, Evas_Coord height, Evas_Coord tileWidth, Evas_Coord tileHeight)
{
    long columns, rows, oldRows, oldCols;
    INF("ewkBackingStore%p, new size: %dx%d", priv->self, width, height);

    columns = 1 + static_cast<int>(ceil(width / static_cast<float>(tileWidth)));
    rows = 1 + static_cast<int>(ceil(height / static_cast<float>(tileHeight)));

    INF("ewkBackingStore%p new grid size columns: %ld, rows: %ld, was %ld, %ld",
        priv->self, columns, rows, priv->view.columns, priv->view.rows);

    if (priv->view.columns == columns && priv->view.rows == rows)
        return;

    oldCols = priv->view.columns;
    oldRows = priv->view.rows;

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
    ewk_tile_matrix_view_size_set(priv->model.matrix, columns, rows);
#endif

    if (rows < oldRows) {
        Eina_Inlist** start, **end;
        start = priv->view.items + rows;
        end = priv->view.items + oldRows;
        _ewk_tiled_backing_store_view_rows_range_del(priv, start, end);
    }

    void* newItems = realloc(priv->view.items, sizeof(Eina_Inlist*) * (int)rows);
    if (!newItems)
        return;

    priv->view.items = static_cast<Eina_Inlist**>(newItems);
    priv->view.rows = rows;
    priv->view.columns = columns;
    if (rows > oldRows) {
        Eina_Inlist** start = priv->view.items + oldRows;
        Eina_Inlist** end = priv->view.items + rows;
        for (; start < end; start++) {
            *start = 0;
            Eina_Bool result = _ewk_tiled_backing_store_view_cols_end_add(priv, start, 0, columns);
            if (!result) {
                CRITICAL("failed to allocate %ld columns", columns);
                _ewk_tiled_backing_store_view_rows_range_del(priv, priv->view.items + oldRows, start);
                priv->view.rows = oldRows;
                return;
            }
        }
    }

    if (columns != oldCols) {
        int todo = columns - oldCols;
        Eina_Inlist** start = priv->view.items;
        Eina_Inlist** end = start + std::min(oldRows, rows);
        if (todo > 0) {
            for (; start < end; start++) {
                Eina_Bool result = _ewk_tiled_backing_store_view_cols_end_add(priv, start, oldCols, todo);
                if (!result) {
                    CRITICAL("failed to allocate %d columns!", todo);

                    for (start--; start >= priv->view.items; start--)
                        _ewk_tiled_backing_store_view_cols_end_del(priv, start, todo);
                    if (rows > oldRows) {
                        start = priv->view.items + oldRows;
                        end = priv->view.items + rows;
                        for (; start < end; start++)
                            _ewk_tiled_backing_store_view_cols_end_del(priv, start, todo);
                    }
                    return;
                }
            }
        } else if (todo < 0) {
            todo = -todo;
            for (; start < end; start++)
                _ewk_tiled_backing_store_view_cols_end_del(priv, start, todo);
        }
    }

    _ewk_tiled_backing_store_fill_renderers(priv);
}

static void _ewk_tiled_backing_store_smart_calculate_size(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord width, Evas_Coord height)
{
    evas_object_resize(priv->base.clipper, width, height);

    priv->view.width = width;
    priv->view.height = height;

    _ewk_tiled_backing_store_recalc_renderers(
        priv, width, height, priv->view.tile.width, priv->view.tile.height);
}

// TODO: remove me later.
static inline void _ewk_tiled_backing_store_view_dbg(const Ewk_Tiled_Backing_Store_Data* priv)
{
    Eina_Inlist** start, **end;
    printf("tiles=%2ld,%2ld  model=%2ld,%2ld [%dx%d] base=%+3ld,%+4ld offset=%+4d,%+4d old=%+4d,%+4d base=%+3d,%+3d\n",
           priv->view.columns, priv->view.rows,
           priv->model.current.columns, priv->model.current.rows,
           priv->model.width, priv->model.height,
           priv->model.base.column, priv->model.base.row,
           priv->view.offset.current.x, priv->view.offset.current.y,
           priv->view.offset.old.x, priv->view.offset.old.y,
           priv->view.offset.base.x, priv->view.offset.base.y);

    start = priv->view.items;
    end = priv->view.items + priv->view.rows;
    for (; start < end; start++) {
        const Ewk_Tiled_Backing_Store_Item* item;

        EINA_INLIST_FOREACH(*start, item) {
            printf(" %+4d,%+4d ", item->geometry.x, item->geometry.y);

            if (!item->tile)
                printf("            ;");
            else
                printf("%8p %lu,%lu;", item->tile, item->tile->col, item->tile->row);
        }
        printf("\n");
    }
    printf("---\n");
}

/**
 * @internal
 * Move top row down as last.
 *
 * The final result is visually the same, but logically the top that
 * went out of screen is now at bottom and filled with new model items.
 *
 * This is worth just when @a count is smaller than @c
 * priv->view.rows, after that one is refilling the whole matrix so it
 * is better to trigger full refill.
 *
 * @param count the number of times to repeat the process.
 */
static void _ewk_tiled_backing_store_view_wrap_up(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord x, Evas_Coord y, unsigned int count)
{
    unsigned int lastRow = priv->view.rows - 1;
    Evas_Coord tileWidth = priv->view.tile.width;
    Evas_Coord tileHeight = priv->view.tile.height;
    Evas_Coord offsetY = priv->view.offset.base.y + count * tileHeight;
    Evas_Coord tilePositionY = y + (lastRow - count + 1) * tileHeight + offsetY;
    Eina_Inlist** iteratorStart, **iteratorEnd;
    Evas_Coord originX = x + priv->view.offset.base.x;

    iteratorStart = priv->view.items;
    iteratorEnd = iteratorStart + lastRow;

    for (; count > 0; count--) {
        Eina_Inlist** iteratorList;
        Eina_Inlist* temp = *iteratorStart;
        Ewk_Tiled_Backing_Store_Item* item;
        Evas_Coord tilePositionX = originX;
        int count1 = 0;

        for (iteratorList = iteratorStart; iteratorList < iteratorEnd; iteratorList++)
            *iteratorList = *(iteratorList + 1);
        *iteratorList = temp;

        priv->model.base.row++;
        EINA_INLIST_FOREACH(temp, item) {
            _ewk_tiled_backing_store_item_move(item, tilePositionX, tilePositionY);
            tilePositionX += tileWidth;
            _ewk_tiled_backing_store_item_fill(priv, item, count1, lastRow);
            count1++;
        }
        tilePositionY += tileHeight;
    }
    priv->view.offset.base.y = offsetY;
}

/**
 * @internal
 * Move bottom row up as first.
 *
 * The final result is visually the same, but logically the bottom that
 * went out of screen is now at top and filled with new model items.
 *
 * This is worth just when @a count is smaller than @c
 * priv->view.rows, after that one is refilling the whole matrix so it
 * is better to trigger full refill.
 *
 * @param count the number of times to repeat the process.
 */
static void _ewk_tiled_backing_store_view_wrap_down(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord x, Evas_Coord y, unsigned int count)
{
    Evas_Coord tileWidth = priv->view.tile.width;
    Evas_Coord tileHeight = priv->view.tile.height;
    Evas_Coord offsetY = priv->view.offset.base.y - count * tileHeight;
    Evas_Coord tilePositionY = y + offsetY + (count - 1) * tileHeight;
    Eina_Inlist** iteratorStart, **iteratorEnd;
    Evas_Coord originX = x + priv->view.offset.base.x;

    iteratorStart = priv->view.items + priv->view.rows - 1;
    iteratorEnd = priv->view.items;

    for (; count > 0; count--) {
        Eina_Inlist** iteratorList;
        Eina_Inlist* temp = *iteratorStart;
        Ewk_Tiled_Backing_Store_Item* item;
        Evas_Coord tilePositionX = originX;
        int count1 = 0;

        for (iteratorList = iteratorStart; iteratorList > iteratorEnd; iteratorList--)
            *iteratorList = *(iteratorList - 1);
        *iteratorList = temp;

        priv->model.base.row--;
        EINA_INLIST_FOREACH(temp, item) {
            _ewk_tiled_backing_store_item_move(item, tilePositionX, tilePositionY);
            tilePositionX += tileWidth;
            _ewk_tiled_backing_store_item_fill(priv, item, count1, 0);
            count1++;
        }
        tilePositionY -= tileHeight;
    }
    priv->view.offset.base.y = offsetY;
}

/**
 * @internal
 * Move left-most (first) column right as last (right-most).
 *
 * The final result is visually the same, but logically the first column that
 * went out of screen is now at last and filled with new model items.
 *
 * This is worth just when @a count is smaller than @c
 * priv->view.columns, after that one is refilling the whole matrix so it
 * is better to trigger full refill.
 *
 * @param count the number of times to repeat the process.
 */
static void _ewk_tiled_backing_store_view_wrap_left(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord x, Evas_Coord y, unsigned int count)
{
    unsigned int row, lastColumn = priv->view.columns - 1;
    Evas_Coord tileWidth = priv->view.tile.width;
    Evas_Coord tileHeight = priv->view.tile.height;
    Evas_Coord offsetX = priv->view.offset.base.x + count * tileWidth;
    Evas_Coord offsetY = y + priv->view.offset.base.y;
    Eina_Inlist** iterator;
    Eina_Inlist** iteratorEnd;
    unsigned int baseColumn = lastColumn - count + 1;
    Evas_Coord originX = x + baseColumn * tileWidth + offsetX;

    iterator = priv->view.items;
    iteratorEnd = iterator + priv->view.rows;
    row = 0;

    priv->model.base.column += count;

    for (; iterator < iteratorEnd; iterator++, row++) {
        Evas_Coord tilePositionX = originX;
        unsigned int column = baseColumn;

        for (unsigned int i = 0; i < count; i++, column++, tilePositionX += tileWidth) {
            Ewk_Tiled_Backing_Store_Item* it;
            it = EINA_INLIST_CONTAINER_GET(*iterator, Ewk_Tiled_Backing_Store_Item);
            *iterator = eina_inlist_demote(*iterator, *iterator);

            _ewk_tiled_backing_store_item_move(it, tilePositionX, offsetY);
            _ewk_tiled_backing_store_item_fill(priv, it, column, row);
        }
        offsetY += tileHeight;
    }

    priv->view.offset.base.x = offsetX;
}

/**
 * @internal
 * Move right-most (last) column left as first (left-most).
 *
 * The final result is visually the same, but logically the last column that
 * went out of screen is now at first and filled with new model items.
 *
 * This is worth just when @a count is smaller than @c
 * priv->view.columns, after that one is refilling the whole matrix so it
 * is better to trigger full refill.
 *
 * @param count the number of times to repeat the process.
 */
static void _ewk_tiled_backing_store_view_wrap_right(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord x, Evas_Coord y, unsigned int count)
{
    unsigned int row;
    Evas_Coord tileWidth = priv->view.tile.width;
    Evas_Coord tileHeight = priv->view.tile.height;
    Evas_Coord offsetX = priv->view.offset.base.x - count * tileWidth;
    Evas_Coord tilePositionY = y + priv->view.offset.base.y;
    Eina_Inlist** iterator, ** iteratorEnd;
    unsigned int baseColumn = count - 1;
    Evas_Coord originX = x + baseColumn * tileWidth + offsetX;

    iterator = priv->view.items;
    iteratorEnd = iterator + priv->view.rows;
    row = 0;

    priv->model.base.column -= count;

    for (; iterator < iteratorEnd; iterator++, row++) {
        Evas_Coord tilePositionX = originX;
        unsigned int column = baseColumn;

        for (unsigned int i = 0; i < count; i++, column--, tilePositionX -= tileWidth) {
            Ewk_Tiled_Backing_Store_Item* item;
            item = EINA_INLIST_CONTAINER_GET((*iterator)->last, Ewk_Tiled_Backing_Store_Item);
            *iterator = eina_inlist_promote(*iterator, (*iterator)->last);

            _ewk_tiled_backing_store_item_move(item, tilePositionX, tilePositionY);
            _ewk_tiled_backing_store_item_fill(priv, item, column, row);
        }
        tilePositionY += tileHeight;
    }

    priv->view.offset.base.x = offsetX;
}

static void _ewk_tiled_backing_store_view_refill(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord x, Evas_Coord y, int stepX, int stepY)
{
    Eina_Inlist** iterator, **iteratorEnd;
    Evas_Coord baseTilePositionX, tilePositionY, tileWidth, tileHeight;
    unsigned int r;

    evas_object_move(priv->base.clipper, x, y);

    tileWidth = priv->view.tile.width;
    tileHeight = priv->view.tile.height;

    baseTilePositionX = x + priv->view.offset.base.x;
    tilePositionY = y + priv->view.offset.base.y;

    iterator = priv->view.items;
    iteratorEnd = iterator + priv->view.rows;
    r = 0;

    priv->model.base.column -= stepX;
    priv->model.base.row -= stepY;

    for (; iterator < iteratorEnd; iterator++, r++) {
        Ewk_Tiled_Backing_Store_Item* item;
        Evas_Coord newTilePositionX = baseTilePositionX;
        unsigned int count = 0;
        EINA_INLIST_FOREACH(*iterator, item) {
            _ewk_tiled_backing_store_item_fill(priv, item, count, r);
            _ewk_tiled_backing_store_item_move(item, newTilePositionX, tilePositionY);
            count++;
            newTilePositionX += tileWidth;
        }
        tilePositionY += tileHeight;
    }
}

static void _ewk_tiled_backing_store_view_pos_apply(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord x, Evas_Coord y)
{
    Eina_Inlist** iterator, **iteratorEnd;
    Evas_Coord baseTilePositionX, baseTilePositionY, tileWidth, tileHeight;

#if ENABLE(TIZEN_SKIP_MOVING_WHILE_WEAK_ZOOMING)
    int pos_x, pos_y, tile_width, tile_height;
    pos_x = pos_y = tile_width = tile_height = 0;
#endif
    evas_object_move(priv->base.clipper, x, y);

    tileWidth = priv->view.tile.width;
    tileHeight = priv->view.tile.height;

    baseTilePositionX = x + priv->view.offset.base.x;
    baseTilePositionY = y + priv->view.offset.base.y;

    iterator = priv->view.items;
    iteratorEnd = iterator + priv->view.rows;
    for (; iterator < iteratorEnd; iterator++) {
        Ewk_Tiled_Backing_Store_Item* item;
        Evas_Coord ox = baseTilePositionX;
        EINA_INLIST_FOREACH(*iterator, item) {
#if ENABLE(TIZEN_SKIP_MOVING_WHILE_WEAK_ZOOMING)
            if (item->tile) {
                evas_object_geometry_get(item->tile->image, &pos_x, &pos_y, &tile_width, &tile_height);
                if (tile_width != priv->view.tile.width || tile_height != priv->view.tile.height) {
                    _ewk_tiled_backing_store_item_move(item, item->geometry.x, item->geometry.y);
                    _ewk_tiled_backing_store_item_resize(item, item->geometry.width, item->geometry.height);
                    continue;
                }
            }
#endif
            _ewk_tiled_backing_store_item_move(item, ox, baseTilePositionY);
            ox += tileWidth;
        }
        baseTilePositionY += tileHeight;
    }
}

static void _ewk_tiled_backing_store_smart_calculate_offset_force(Ewk_Tiled_Backing_Store_Data* priv)
{
    Evas_Coord deltaX = priv->view.offset.current.x - priv->view.offset.old.x;
    Evas_Coord deltaY = priv->view.offset.current.y - priv->view.offset.old.y;
    Evas_Coord tileWidth, tileHeight;
    int stepY, stepX;

    INF("ewkBackingStore%p, offset: %+4d, %+4d (%+4d, %+4d)",
        priv->self, deltaX, deltaY, priv->view.offset.current.x, priv->view.offset.current.y);

    tileWidth = priv->view.tile.width;
    tileHeight = priv->view.tile.height;

    long newColumn = -priv->view.offset.current.x / tileWidth;
    stepX = priv->model.base.column - newColumn;
    long newRow = -priv->view.offset.current.y / tileHeight;
    stepY = priv->model.base.row - newRow;

    priv->view.offset.old.x = priv->view.offset.current.x;
    priv->view.offset.old.y = priv->view.offset.current.y;
    evas_object_move(
        priv->contentsClipper,
        priv->view.offset.current.x + priv->view.x,
        priv->view.offset.current.y + priv->view.y);

    priv->view.offset.base.x += deltaX - stepX * tileWidth;
    priv->view.offset.base.y += deltaY - stepY * tileHeight;

    _ewk_tiled_backing_store_view_refill
        (priv, priv->view.x, priv->view.y, stepX, stepY);
}

static void _ewk_tiled_backing_store_smart_calculate_offset(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord x, Evas_Coord y)
{
    Evas_Coord deltaX = priv->view.offset.current.x - priv->view.offset.old.x;
    Evas_Coord deltaY = priv->view.offset.current.y - priv->view.offset.old.y;
    Evas_Coord tileWidth, tileHeight;
    int stepY, stepX;

    INF("ewkBackingStore%p, offset: %+4d, %+4d (%+4d, %+4d)",
        priv->self, deltaX, deltaY, priv->view.offset.current.x, priv->view.offset.current.y);

    if (!deltaX && !deltaY)
        return;

    tileWidth = priv->view.tile.width;
    tileHeight = priv->view.tile.height;

    long newCol = -priv->view.offset.current.x / tileWidth;
    stepX = priv->model.base.column - newCol;
    long newRow = -priv->view.offset.current.y / tileHeight;
    stepY = priv->model.base.row - newRow;

    priv->view.offset.old.x = priv->view.offset.current.x;
    priv->view.offset.old.y = priv->view.offset.current.y;
    evas_object_move(
        priv->contentsClipper,
        priv->view.offset.current.x + priv->view.x,
        priv->view.offset.current.y + priv->view.y);

    if ((stepX < 0 && stepX <= -priv->view.columns)
        || (stepX > 0 && stepX >= priv->view.columns)
        || (stepY < 0 && stepY <= -priv->view.rows)
        || (stepY > 0 && stepY >= priv->view.rows)) {

        priv->view.offset.base.x += deltaX - stepX * tileWidth;
        priv->view.offset.base.y += deltaY - stepY * tileHeight;

        _ewk_tiled_backing_store_view_refill
            (priv, priv->view.x, priv->view.y, stepX, stepY);
        return;
    }

    priv->view.offset.base.x += deltaX;
    priv->view.offset.base.y += deltaY;

    if (stepY < 0)
        _ewk_tiled_backing_store_view_wrap_up(priv, x, y, -stepY);
    else if (stepY > 0)
        _ewk_tiled_backing_store_view_wrap_down(priv, x, y, stepY);

    if (stepX < 0)
        _ewk_tiled_backing_store_view_wrap_left(priv, x, y, -stepX);
    else if (stepX > 0)
        _ewk_tiled_backing_store_view_wrap_right(priv, x, y, stepX);

    _ewk_tiled_backing_store_view_pos_apply(priv, x, y);
}

static void _ewk_tiled_backing_store_smart_calculate_pos(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord x, Evas_Coord y)
{
    _ewk_tiled_backing_store_view_pos_apply(priv, x, y);
    priv->view.x = x;
    priv->view.y = y;
    evas_object_move(
        priv->contentsClipper,
        priv->view.offset.current.x + priv->view.x,
        priv->view.offset.current.y + priv->view.y);
}

static void _ewk_tiled_backing_store_fill_renderers(Ewk_Tiled_Backing_Store_Data* priv)
{
    Eina_Inlist* list;
    Ewk_Tiled_Backing_Store_Item* item;
    int i, j;

    for (i = 0; i < priv->view.rows; i++) {
        list = priv->view.items[i];
        j = 0;
        EINA_INLIST_FOREACH(list, item)
            _ewk_tiled_backing_store_item_fill(priv, item, j++, i);
    }
}

static void _ewk_tiled_backing_store_smart_calculate(Evas_Object* ewkBackingStore)
{
    Evas_Coord x, y, width, height;

    evas_object_geometry_get(ewkBackingStore, &x, &y, &width, &height);
    DBG("ewkBackingStore%p at %d,%d + %dx%d", ewkBackingStore, x, y, width, height);

    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);

#if ENABLE(TIZEN_FIX_EMAIL_ONE_TILE_DISPLAY)
#if ENABLE(TIZEN_TILE_MATRIX_LIST)
    if (priv->changed.needLayout && priv->changed.layout)
        priv->changed.needLayout = EINA_FALSE;
#endif
#endif
    priv->changed.any = false;

    ewk_tile_matrix_freeze(priv->model.matrix);

#if ENABLE(TIZEN_TILE_MATRIX_LIST)
    if (priv->changed.layout) {
        ewk_tile_matrix_invalidate(priv->model.matrix);
#if ENABLE(TIZEN_CLEAN_AFTER_RELAYOUT_FIX)
        // Do some cleaning
        // This fixes issue with old tiles being visible after screen orientation change.
        Ewk_Tile_Unused_Cache *tileUnusedCache = ewk_tile_matrix_unused_cache_get(priv->model.matrix);
        ewk_tile_unused_cache_unlock_area(tileUnusedCache);
        ewk_tile_unused_cache_clear(tileUnusedCache);
        _ewk_tiled_backing_store_pre_render_request_flush(priv);
#endif
    }
#endif

#if ENABLE(TIZEN_TILE_MATRIX_LIST)
    if (!priv->render.suspend && (priv->changed.model || priv->changed.layout)) {
#else
    if (!priv->render.suspend && priv->changed.model) {
#endif
        unsigned long columns, rows;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        float scale = 1.0;

        if (priv->view.tile.enable_scale)
            scale = priv->view.tile.zoom;

        columns = priv->model.width * scale / priv->view.tile.width + 1;
        rows = priv->model.height * scale / priv->view.tile.height + 1;
#else
        columns = priv->model.width / priv->view.tile.width + 1;
        rows = priv->model.height / priv->view.tile.height + 1;

#endif
        priv->model.old.columns = priv->model.current.columns;
        priv->model.old.rows = priv->model.current.rows;
        priv->model.current.columns = columns;
        priv->model.current.rows = rows;
        if (priv->model.old.columns > columns)
            columns = priv->model.old.columns;
        if (priv->model.old.rows > rows)
            rows = priv->model.old.rows;
        ewk_tile_matrix_resize(priv->model.matrix, columns, rows);
    }

    if (priv->changed.position && (priv->view.x != x || priv->view.y != y)) {
        _ewk_tiled_backing_store_smart_calculate_pos(priv, x, y);
        priv->changed.position = false;
    }
    if (priv->changed.offset) {
        _ewk_tiled_backing_store_smart_calculate_offset(priv, x, y);
        priv->changed.offset = false;
    }

    if (priv->changed.size) {
        _ewk_tiled_backing_store_smart_calculate_size(priv, width, height);
        priv->changed.size = false;
    }

#if ENABLE(TIZEN_TILE_MATRIX_LIST)
    if (!priv->render.suspend && (priv->changed.model || priv->changed.layout)) {
#else
    if (!priv->render.suspend && priv->changed.model) {
#endif
        _ewk_tiled_backing_store_fill_renderers(priv);
        ewk_tile_matrix_resize(priv->model.matrix,
                               priv->model.current.columns,
                               priv->model.current.rows);
        priv->changed.model = EINA_FALSE;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        float scale = 1.0;
        if (priv->view.tile.enable_scale)
            scale = priv->view.tile.zoom;
        evas_object_resize(
            priv->contentsClipper,
            priv->model.width * scale,
            priv->model.height * scale);
#else
        evas_object_resize(priv->contentsClipper, priv->model.width, priv->model.height);
#endif
        _ewk_tiled_backing_store_smart_calculate_offset_force(priv);
    }

#if ENABLE(TIZEN_TILE_MATRIX_LIST)
    if (!priv->render.suspend && priv->changed.layout)
        priv->changed.layout = EINA_FALSE;
#endif
    ewk_tile_matrix_thaw(priv->model.matrix);

    _ewk_tiled_backing_store_updates_process(priv);

    if (priv->view.offset.base.x > 0
        || priv->view.offset.base.x <= - priv->view.tile.width
        || priv->view.offset.base.y > 0
        || priv->view.offset.base.y <= - priv->view.tile.height)
        ERR("incorrect base offset %+4d,%+4d, tile=%dx%d, current=%+4d,%+4d\n",
            priv->view.offset.base.x, priv->view.offset.base.y,
            priv->view.tile.width, priv->view.tile.height,
            priv->view.offset.current.x, priv->view.offset.current.y);
}

#if ENABLE(TIZEN_SELECTIVE_RENDERING)
static Eina_Bool _ewk_tiled_backing_store_selective_render_pan_cb(void *data)
{
    Ewk_Tiled_Backing_Store_Data *priv = (Ewk_Tiled_Backing_Store_Data *)data;
    priv->render.selectiveRender.renderOnNext = EINA_TRUE;

    _ewk_tiled_backing_store_updates_process(priv);

    return ECORE_CALLBACK_RENEW;
}

Eina_Bool ewk_tiled_backing_store_selective_rendering_set(Evas_Object *ewkBackingStore, Eina_Bool value)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, EINA_FALSE);
    if (priv->render.selectiveRender.enabled == value)
        return EINA_FALSE;

    priv->render.selectiveRender.enabled = value;
    priv->render.selectiveRender.renderOnNext = value;

    if (value) {
        if (!priv->render.selectiveRender.idlerEnterer)
            priv->render.selectiveRender.idlerEnterer = ecore_idle_enterer_add(_ewk_tiled_backing_store_selective_render_pan_cb, priv);
    } else {
        _ewk_tiled_backing_store_free_cb(ewkBackingStore);
        // Fix for the new tab creation bug when user set the both default page setting and fast rendering mode on : MAR-08-2011
        // Must make sure whether this can cause additional tile drawing or not
        ewk_tile_matrix_updates_process(priv->model.matrix);
    }

    return EINA_TRUE;
}

Eina_Bool ewk_tiled_backing_store_selective_rendering_is_enabled(Evas_Object *ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, EINA_FALSE);
    return priv->render.selectiveRender.enabled;
}
#endif

Evas_Object* ewk_tiled_backing_store_add(Evas* canvas)
{
    static Evas_Smart* smart = 0;

    if (_ewk_tiled_log_dom < 0)
        _ewk_tiled_log_dom = eina_log_domain_register("Ewk_Tiled_Backing_Store", 0);

    if (!smart) {
#if ENABLE(TIZEN_SMART_CLASS_TYPE_STR)
        static Evas_Smart_Class sc = EVAS_SMART_CLASS_INIT_VERSION;
        const char *name = eina_stringshare_add("Ewk_Tiled_Backing_Store");
        sc.name = name;
#else
        static Evas_Smart_Class sc =
            EVAS_SMART_CLASS_INIT_NAME_VERSION("Ewk_Tiled_Backing_Store");
#endif
        evas_object_smart_clipped_smart_set(&sc);
        _parent_sc = sc;

        sc.add = _ewk_tiled_backing_store_smart_add;
        sc.del = _ewk_tiled_backing_store_smart_del;
        sc.resize = _ewk_tiled_backing_store_smart_resize;
        sc.move = _ewk_tiled_backing_store_smart_move;
        sc.calculate = _ewk_tiled_backing_store_smart_calculate;
        sc.member_add = _ewk_tiled_backing_store_smart_member_add;
        sc.member_del = _ewk_tiled_backing_store_smart_member_del;

        smart = evas_smart_class_new(&sc);
    }

    return evas_object_smart_add(canvas, smart);
}

void ewk_tiled_backing_store_render_cb_set(Evas_Object* ewkBackingStore, Eina_Bool (*callback)(void* data, Ewk_Tile* tile, const Eina_Rectangle* area), const void* data)
{
    EINA_SAFETY_ON_NULL_RETURN(callback);
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    priv->render.callback = callback;
    priv->render.data = (void*)data;
}

Ewk_Tile_Unused_Cache* ewk_tiled_backing_store_tile_unused_cache_get(const Evas_Object* ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, 0);
    return ewk_tile_matrix_unused_cache_get(priv->model.matrix);
}

void ewk_tiled_backing_store_tile_unused_cache_set(Evas_Object* ewkBackingStore, Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);

    if (ewk_tile_matrix_unused_cache_get(priv->model.matrix) == tileUnusedCache)
        return;

#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
    if (evas_object_evas_get(priv->self) != ewk_tile_unused_cache_get_evas(tileUnusedCache)) {
        ERR("CTBS: can not set cache (%p) to webview (%p) due to diffrent evas object.", tileUnusedCache, ewkBackingStore);
        return;
    }
#endif
    _ewk_tiled_backing_store_model_matrix_create(priv, tileUnusedCache);
}

static Eina_Bool _ewk_tiled_backing_store_scroll_full_offset_set_internal(Ewk_Tiled_Backing_Store_Data* priv, Evas_Coord x, Evas_Coord y)
{
    /* TODO: check offset go out of bounds, clamp */
    if (priv->render.disabled)
        return false;

    priv->view.offset.current.x = x;
    priv->view.offset.current.y = y;

    priv->changed.offset = true;
    _ewk_tiled_backing_store_changed(priv);

    return true;
}

Eina_Bool ewk_tiled_backing_store_scroll_full_offset_set(Evas_Object* ewkBackingStore, Evas_Coord x, Evas_Coord y)
{
    DBG("ewkBackingStore%p, x=%d, y=%d", ewkBackingStore, x, y);

    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);
    if (x == priv->view.offset.current.x && y == priv->view.offset.current.y)
        return true;

    return _ewk_tiled_backing_store_scroll_full_offset_set_internal(priv, x, y);
}

Eina_Bool ewk_tiled_backing_store_scroll_full_offset_add(Evas_Object* ewkBackingStore, Evas_Coord deltaX, Evas_Coord deltaY)
{
    DBG("ewkBackingStore%p, deltaX=%d, deltaY=%d", ewkBackingStore, deltaX, deltaY);

    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);
    if (!deltaX && !deltaY)
        return true;

    return _ewk_tiled_backing_store_scroll_full_offset_set_internal
               (priv, priv->view.offset.current.x + deltaX, priv->view.offset.current.y + deltaY);
}

static Eina_Bool _ewk_tiled_backing_store_zoom_set_internal(Ewk_Tiled_Backing_Store_Data* priv, float* zoom, Evas_Coord currentX, Evas_Coord currentY, Evas_Coord* offsetX, Evas_Coord* offsetY)
{
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    float multiplier = 1.0;
#endif
    *offsetX = priv->view.offset.current.x;
    *offsetY = priv->view.offset.current.y;

    if (fabsf(priv->view.tile.zoom - *zoom) < zoomStepMinimum) {
        DBG("ignored as zoom difference is < %f: %f",
            (double)zoomStepMinimum, fabsf(priv->view.tile.zoom - *zoom));
#if ENABLE(TIZEN_ZOOM_SET_INTERNAL_FIX)
/* We don'tile want to return here as we want to emit 'zoom,set' signal even if there were no zoom changes.
   Behavior similar to tbs1 */
#else
        return true;
#endif
    }
#if !ENABLE(TIZEN_TILE_BASECODE)
    _ewk_tiled_backing_store_pre_render_request_flush(priv);
#endif
    Evas_Coord tileWidth, tileHeight;

    *zoom = ROUNDED_ZOOM(priv->view.tile.width, *zoom);

    tileWidth = priv->view.tile.width;
    tileHeight = priv->view.tile.height;

    float scale = *zoom / priv->view.tile.zoom;

    priv->view.tile.zoom = *zoom;
    // todo: check currentX [0, w]...
    priv->view.offset.zoomCenter.x = currentX;
    priv->view.offset.zoomCenter.y = currentY;

#if ENABLE(TIZEN_REMOVE_ONE_REMAIN_TILE)
    if (!priv->view.width || !priv->view.height)
        _ewk_tiled_backing_store_tile_dissociate_all(priv);
#endif

#if !ENABLE(TIZEN_FIX_CREATE_DUPLICATE_MATRIX)
    ewk_tile_matrix_zoom_level_set(priv->model.matrix, *zoom);
#else
    unsigned long rows;
    unsigned long columns;
    ewk_tile_matrix_current_size_get(priv->model.matrix, &rows, &columns);
    if (!ewk_tile_matrix_zoom_level_set(priv->model.matrix, *zoom))
        ewk_tile_matrix_entry_new(priv->model.matrix, *zoom);
    ewk_tile_matrix_current_size_set(priv->model.matrix, rows, columns);
#endif

    if (!priv->view.width || !priv->view.height) {
        priv->view.offset.base.x = 0;
        priv->view.offset.base.y = 0;
        return true;
    }
    Eina_Inlist** iterator, **iteratorEnd;
    Ewk_Tiled_Backing_Store_Item* item;

    Evas_Coord newX = currentX + (priv->view.offset.current.x - currentX) * scale;
    Evas_Coord newY = currentY + (priv->view.offset.current.y - currentY) * scale;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    Evas_Coord modelWidth;
    Evas_Coord modelHeight;

    if (priv->view.tile.enable_scale) {
        multiplier = priv->view.tile.zoom;
        modelWidth = priv->model.width * multiplier;
        modelHeight = priv->model.height * multiplier;
    } else {
        modelWidth = priv->model.width * scale;
        modelHeight = priv->model.height * scale;
    }
    evas_object_resize(priv->contentsClipper,
                       priv->model.width * multiplier,
                       priv->model.height * multiplier);
#else
    Evas_Coord modelWidth = priv->model.width * scale;
    Evas_Coord modelHeight = priv->model.height * scale;
#endif

    if (modelWidth < priv->view.width || newX >= 0)
        newX = 0;
    else if (-newX + priv->view.width >= modelWidth)
        newX = -modelWidth + priv->view.width;

    if (modelHeight < priv->view.height || newY >= 0)
        newY = 0;
    else if (-newY + priv->view.height >= modelHeight)
        newY = -modelHeight + priv->view.height;

    priv->model.base.column = -newX / tileWidth;
    priv->model.base.row = -newY / tileHeight;

    priv->changed.size = true;
    priv->changed.model = true;
    _ewk_tiled_backing_store_changed(priv);

    priv->view.offset.current.x = newX;
    priv->view.offset.current.y = newY;
    priv->view.offset.base.x = newX % tileWidth;
    priv->view.offset.base.y = newY % tileHeight;

    priv->view.offset.old.x = priv->view.offset.current.x;
    priv->view.offset.old.y = priv->view.offset.current.y;
    *offsetX = priv->view.offset.current.x;
    *offsetY = priv->view.offset.current.y;

    evas_object_move(
        priv->contentsClipper,
        newX + priv->view.x,
        newY + priv->view.y);

    _ewk_tiled_backing_store_fill_renderers(priv);

    Evas_Coord tilePositionY = priv->view.offset.base.y + priv->view.y;
    Evas_Coord baseTilePositionX = priv->view.x + priv->view.offset.base.x;

    iterator = priv->view.items;
    iteratorEnd = iterator + priv->view.rows;

    for (; iterator < iteratorEnd; iterator++) {
        Evas_Coord tilePositionX = baseTilePositionX;
        Eina_Inlist* lst = *iterator;

        EINA_INLIST_FOREACH(lst, item) {
            _ewk_tiled_backing_store_item_move(item, tilePositionX, tilePositionY);
            _ewk_tiled_backing_store_item_resize(item, tileWidth, tileHeight);
            tilePositionX += tileWidth;
        }
        tilePositionY += tileHeight;
    }

    return true;
}

Eina_Bool ewk_tiled_backing_store_zoom_set(Evas_Object* ewkBackingStore, float* zoom, Evas_Coord currentX, Evas_Coord currentY, Evas_Coord* offsetX, Evas_Coord* offsetY)
{
    DBG("ewkBackingStore%p, zoom=%f", ewkBackingStore, *zoom);

    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);

#if ENABLE(TIZEN_NO_TILE_CREATION_OVER_THE_LIMIT)
    Eina_Bool ret = EINA_FALSE;
    Eina_Bool pre_suspend_value  = priv->render.suspend;

#if ENABLE(TIZEN_SELECTIVE_RENDERING)
    Eina_Bool pre_selective_render_value = priv->render.selectiveRender.enabled;
    priv->render.selectiveRender.enabled = EINA_FALSE;
#endif

    priv->render.suspend = EINA_TRUE;


    ret = _ewk_tiled_backing_store_zoom_set_internal(priv, zoom, currentX, currentY, offsetX, offsetY);

    priv->render.suspend = pre_suspend_value;
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
    priv->render.selectiveRender.enabled = pre_selective_render_value;
#endif
    return ret;
#else
    return _ewk_tiled_backing_store_zoom_set_internal(priv, zoom, currentX, currentY, offsetX, offsetY);
#endif
}

#if ENABLE(TIZEN_BG_RECT_SUPPORT)

static Evas_Coord _ewk_tiled_backing_store_bounce_start_get(Evas_Coord val1, Evas_Coord val2)
{
    return val1 < val2 ? val2 : val1;
}

static Evas_Coord _ewk_tiled_backing_store_bounce_end_get(Evas_Coord val1, Evas_Coord val2)
{
    return val1 < val2 ? val1 : val2;
}

static void _ewk_tiled_backing_store_bounce_rect(Evas_Object * ewkBackingStore, Evas_Object * bg_rect, Evas_Coord content_x, Evas_Coord content_y, Evas_Coord content_w, Evas_Coord content_h)
{
    Evas_Coord view_x, view_y, view_w, view_h;

    evas_object_geometry_get(ewkBackingStore, &view_x, &view_y, &view_w, &view_h);

    float view_w_h_ratio = (float)view_h / (float)view_w;
    float content_w_h_ratio = (float)content_h / (float)content_w;

    if (content_w_h_ratio < view_w_h_ratio)
        content_h = ceil(content_w * view_w_h_ratio);

    Evas_Coord start_x = _ewk_tiled_backing_store_bounce_start_get(content_x, view_x);
    Evas_Coord start_y = _ewk_tiled_backing_store_bounce_start_get(content_y, view_y);
    Evas_Coord end_x = _ewk_tiled_backing_store_bounce_end_get(content_x + content_w, view_x + view_w);
    Evas_Coord end_y = _ewk_tiled_backing_store_bounce_end_get(content_y + content_h, view_y + view_h);

    Evas_Coord result_w = end_x - start_x;
    Evas_Coord result_h = end_y - start_y;

    evas_object_move(bg_rect, start_x, start_y);
    evas_object_resize(bg_rect, result_w, result_h);
}

#endif

#if ENABLE(TIZEN_BG_RECT_SUPPORT)
Eina_Bool ewk_tiled_backing_store_zoom_weak_set(Evas_Object *ewkBackingStore, Evas_Object * bg_rect, float zoom, Evas_Coord currentX, Evas_Coord currentY)
#else
Eina_Bool ewk_tiled_backing_store_zoom_weak_set(Evas_Object* ewkBackingStore, float zoom, Evas_Coord currentX, Evas_Coord currentY)
#endif
{
    DBG("ewkBackingStore%p, zoom=%f", ewkBackingStore, zoom);
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);
    if (!priv->view.width || !priv->view.height)
        return false;
    Eina_Inlist** iterator, ** iteratorEnd;
    Ewk_Tiled_Backing_Store_Item* item;
    Evas_Coord tileWidth, tileHeight;
#if !ENABLE(TIZEN_WEAK_ZOOM_VIEWPORT)
    Eina_Bool reCalculate = false;
#endif

    float scale = zoom / priv->view.tile.zoom;

    tileWidth = TILE_SIZE_AT_ZOOM(priv->view.tile.width, scale);
    scale = TILE_ZOOM_AT_SIZE(tileWidth, priv->view.tile.width);
    tileHeight = TILE_SIZE_AT_ZOOM(priv->view.tile.height, scale);
    zoom = scale * priv->view.tile.zoom;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    Evas_Coord modelWidth, modelHeight;
    if (priv->view.tile.enable_scale) {
        modelWidth = priv->model.width * zoom;
        modelHeight = priv->model.height * zoom;
    } else {
        modelWidth = priv->model.width * scale;
        modelHeight = priv->model.height * scale;
    }
#else

    Evas_Coord modelWidth = priv->model.width * scale;
    Evas_Coord modelHeight = priv->model.height * scale;
#endif

    evas_object_resize(priv->contentsClipper, modelWidth, modelHeight);
#if !ENABLE(TIZEN_WEAK_ZOOM_VIEWPORT)
    int vrows = static_cast<int>(ceil(static_cast<float>(priv->view.height / tileHeight)) + 1);
    int vcols = static_cast<int>(ceil(static_cast<float>(priv->view.width / tileWidth)) + 1);
#endif
    Evas_Coord newX = currentX + (priv->view.offset.current.x - currentX) * scale;
    Evas_Coord newY = currentY + (priv->view.offset.current.y - currentY) * scale;

#if ENABLE(TIZEN_WEAK_ZOOM_VIEWPORT)
    Evas_Coord baseX = newX + (tileWidth * priv->model.base.column);
    Evas_Coord baseY = newY + (tileHeight * priv->model.base.row);
#else
    Evas_Coord baseX = newX % tileWidth;
    Evas_Coord baseY = newY % tileHeight;
    unsigned long base_row = -newY / tileHeight;
    unsigned long base_col = -newX / tileWidth;

    /*if (baseRow != priv->model.base.row || baseColumn != priv->model.base.column) {
        priv->model.base.row = baseRow;
        priv->model.base.column = baseColumn;
        reCalculate = true;
    }*/
    if (base_row != priv->model.base.row || base_col != priv->model.base.column) {
        priv->model.base.row = base_row;
        priv->model.base.column = base_col;
        reCalculate = true;
    }

    if (vrows > priv->view.rows || vcols > priv->view.columns)
        reCalculate = true;

    if (reCalculate) {
        Evas_Coord width, height;
        evas_object_geometry_get(ewkBackingStore, 0, 0, &width, &height);

#if ENABLE(TIZEN_NO_TILE_CREATION_OVER_THE_LIMIT)
        Eina_Bool pre_suspend_value = priv->render.suspend;
        priv->render.suspend = EINA_TRUE;
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
        Eina_Bool pre_selective_render_value = priv->render.selectiveRender.enabled;
        priv->render.selectiveRender.enabled = EINA_FALSE;
#endif
#endif

        _ewk_tiled_backing_store_recalc_renderers(priv, width, height, tileWidth, tileHeight);
        _ewk_tiled_backing_store_fill_renderers(priv);

#if ENABLE(TIZEN_NO_TILE_CREATION_OVER_THE_LIMIT)
        priv->render.suspend = pre_suspend_value;
#if ENABLE(TIZEN_SELECTIVE_RENDERING)
        priv->render.selectiveRender.enabled = pre_selective_render_value;
#endif
#endif

        _ewk_tiled_backing_store_updates_process(priv);
    }
#endif

    Evas_Coord baseTilePositionX = baseX + priv->view.x;
    Evas_Coord tilePositionY = baseY + priv->view.y;

    evas_object_move(priv->contentsClipper,
                     newX + priv->view.x,
                     newY + priv->view.y);

#if ENABLE(TIZEN_BG_RECT_SUPPORT)
    {
        Evas_Coord rx, ry, rw, rh;

        rx = newX + priv->view.x;
        ry = newY + priv->view.y;
        rw = modelWidth;
        rh = modelHeight;

       _ewk_tiled_backing_store_bounce_rect(ewkBackingStore, bg_rect, rx, ry, rw, rh);

    }
#endif /* TIZEN_BG_RECT_SUPPORT */
    iterator = priv->view.items;
    iteratorEnd = iterator + priv->view.rows;

    for (; iterator < iteratorEnd; iterator++) {
        Evas_Coord tilePositionX = baseTilePositionX;
        Eina_Inlist* list = *iterator;

        EINA_INLIST_FOREACH(list, item) {
            _ewk_tiled_backing_store_item_move(item, tilePositionX, tilePositionY);
            _ewk_tiled_backing_store_item_resize(item, tileWidth, tileHeight);
            tilePositionX += tileWidth;
        }
        tilePositionY += tileHeight;
    }

    return true;
}

void ewk_tiled_backing_store_fix_offsets(Evas_Object* ewkBackingStore, Evas_Coord width, Evas_Coord height)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    Eina_Inlist** iterator, **iteratorEnd;
    Ewk_Tiled_Backing_Store_Item* item;
    Evas_Coord newX = priv->view.offset.current.x;
    Evas_Coord newY = priv->view.offset.current.y;
    Evas_Coord baseX = priv->view.offset.base.x;
    Evas_Coord baseY = priv->view.offset.base.y;
    Evas_Coord tileWidth = priv->view.tile.width;
    Evas_Coord tileHeight = priv->view.tile.height;

    if (-newX > width) {
        newX = -width;
        baseX = newX % tileWidth;
        priv->model.base.column = -newX / tileWidth;
    }

    if (-newY > height) {
        newY = -height;
        baseY = newY % tileHeight;
        priv->model.base.row = -newY / tileHeight;
    }

    if (baseX >= 0 || baseX <= -2 * priv->view.tile.width) {
        baseX = newX % tileWidth;
        priv->model.base.column = -newX / tileWidth;
    }

    if (baseY >= 0 || baseY <= -2 * priv->view.tile.height) {
        baseY = newY % tileHeight;
        priv->model.base.row = -newY / tileHeight;
    }

    priv->view.offset.current.x = newX;
    priv->view.offset.current.y = newY;
    priv->view.offset.old.x = newX;
    priv->view.offset.old.y = newY;
    priv->view.offset.base.x = baseX;
    priv->view.offset.base.y = baseY;
    evas_object_move(priv->contentsClipper,
                     newX + priv->view.x,
                     newY + priv->view.y);

    Evas_Coord tilePositionY = priv->view.offset.base.y + priv->view.y;
    Evas_Coord baseTilePositionX = priv->view.x + priv->view.offset.base.x;

    iterator = priv->view.items;
    iteratorEnd = iterator + priv->view.rows;

    for (; iterator < iteratorEnd; iterator++) {
        Evas_Coord tilePositionX = baseTilePositionX;
        Eina_Inlist* lst = *iterator;

        EINA_INLIST_FOREACH(lst, item) {
            _ewk_tiled_backing_store_item_move(item, tilePositionX, tilePositionY);
            _ewk_tiled_backing_store_item_resize(item, tileWidth, tileHeight);
            tilePositionX += tileWidth;
        }
        tilePositionY += tileHeight;
    }
}

void ewk_tiled_backing_store_zoom_weak_smooth_scale_set(Evas_Object* ewkBackingStore, Eina_Bool smoothScale)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    Eina_Inlist** iterator, **iteratorEnd;

    iterator = priv->view.items;
    iteratorEnd = iterator + priv->view.rows;
    priv->view.tile.zoomWeakSmoothScale = smoothScale;

    for (; iterator< iteratorEnd; iterator++) {
        Ewk_Tiled_Backing_Store_Item* item;
        EINA_INLIST_FOREACH(*iterator, item)
            if (item->tile)
                _ewk_tiled_backing_store_item_smooth_scale_set
                    (item, smoothScale);
    }
}

void ewk_tiled_backing_store_alpha_set(Evas_Object* ewkBackingStore, Eina_Bool hasAlpha)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    priv->view.tile.hasAlpha = hasAlpha;
}

Eina_Bool ewk_tiled_backing_store_update(Evas_Object* ewkBackingStore, const Eina_Rectangle* update)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);

    if (priv->render.disabled)
        return false;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    return ewk_tile_matrix_update(priv->model.matrix, update,
                                  priv->view.tile.zoom,
                                  priv->view.tile.enable_scale);
#else
    return ewk_tile_matrix_update(priv->model.matrix, update,
                                  priv->view.tile.zoom);
#endif
}

void ewk_tiled_backing_store_updates_process_pre_set(Evas_Object* ewkBackingStore, void* (*callback)(void* data, Evas_Object *ewkBackingStore), const void* data)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    priv->process.preCallback = callback;
    priv->process.preData = (void*)data;
}

void ewk_tiled_backing_store_updates_process_post_set(Evas_Object* ewkBackingStore, void* (*callback)(void* data, void* preData, Evas_Object *ewkBackingStore), const void* data)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    priv->process.postCallback = callback;
    priv->process.postData = (void*)data;
}

void ewk_tiled_backing_store_updates_process(Evas_Object* ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    _ewk_tiled_backing_store_updates_process(priv);
}

void ewk_tiled_backing_store_updates_clear(Evas_Object* ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);

    ewk_tile_matrix_updates_clear(priv->model.matrix);
}

void ewk_tiled_backing_store_contents_resize(Evas_Object* ewkBackingStore, Evas_Coord width, Evas_Coord height)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);

    if (width <= 0 || height <= 0) {
        ERR("could not resize contents, because width = %d, height = %d", width, height);
        return;
    }

#if ENABLE(TIZEN_FIX_EMAIL_ONE_TILE_DISPLAY)
    if (width == priv->model.width && height == priv->model.height) {
        priv->changed.needLayout = EINA_TRUE;
        return;
    }
#else
    if (width == priv->model.width && height == priv->model.height)
        return;
#endif

    priv->model.width = width;
    priv->model.height = height;
#if !ENABLE(TIZEN_TILE_BASECODE)
    priv->changed.model = true;
#endif
#if ENABLE(TIZEN_TILE_MATRIX_LIST)
    priv->changed.layout = true;
#endif
    DBG("w,h=%d, %d", width, height);

#if ENABLE(TIZEN_CTBS_UPDATE_AFTER_CONTENTS_RESIZE)
    // without below code http://limpid.nl/lab/css/fixed/ is not rendered properly
    // We call whole backing store update when contents resize
    Eina_Rectangle request = {0, 0, width, height};
    ewk_tiled_backing_store_update(ewkBackingStore, &request);
#endif

    _ewk_tiled_backing_store_changed(priv);
}

void ewk_tiled_backing_store_disabled_update_set(Evas_Object* ewkBackingStore, Eina_Bool value)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);

    if (value != priv->render.disabled)
        priv->render.disabled = value;
}

void ewk_tiled_backing_store_flush(Evas_Object* ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    Ewk_Tile_Unused_Cache* tileUnusedCache = 0;

    priv->view.offset.current.x = 0;
    priv->view.offset.current.y = 0;
    priv->view.offset.old.x = 0;
    priv->view.offset.old.y = 0;
    priv->view.offset.base.x = 0;
    priv->view.offset.base.y = 0;
    priv->model.base.column = 0;
    priv->model.base.row = 0;
    priv->model.current.columns = 1;
    priv->model.current.rows = 1;
    priv->model.old.columns = 0;
    priv->model.old.rows = 0;
    priv->model.width = 0;
    priv->model.height = 0;
    priv->changed.size = true;

#ifdef DEBUG_MEM_LEAKS
    printf("\nFLUSHED BACKING STORE, STATUS BEFORE DELETING TILE MATRIX:\n");
    _ewk_tiled_backing_store_mem_dbg(priv);
#endif

#if ENABLE(TIZEN_FIX_EMAIL_ONE_TILE_DISPLAY)
#if ENABLE(TIZEN_TILE_MATRIX_LIST)
    if (priv->changed.needLayout) {
        priv->changed.layout = EINA_TRUE;
        priv->changed.needLayout = EINA_FALSE;
    }
#endif
#endif
    _ewk_tiled_backing_store_pre_render_request_flush(priv);
    _ewk_tiled_backing_store_tile_dissociate_all(priv);
    tileUnusedCache = ewk_tile_matrix_unused_cache_get(priv->model.matrix);
#if ENABLE(TIZEN_TILE_BASECODE)
    ewk_tile_unused_cache_ref(tileUnusedCache);
    ewk_tile_matrix_free(priv->model.matrix);
#else
    ewk_tile_unused_cache_clear(tileUnusedCache);
#endif

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
#if !ENABLE(TIZEN_REUSE_BIGGER_ZOOM_FIRST)
    priv->model.matrix = ewk_tile_matrix_new
        (tileUnusedCache, priv->model.current.columns, priv->model.current.rows, priv->view.tile.zoom,
         priv->colorSpace, priv->view.columns, priv->view.rows,
         _ewk_tiled_backing_store_render, priv, _tile_distance2, priv, evas_object_evas_get(priv->self));
#else
    priv->model.matrix = ewk_tile_matrix_new
        (tileUnusedCache, priv->model.current.columns, priv->model.current.rows, priv->view.tile.zoom,
         priv->colorSpace, priv->view.columns, priv->view.rows,
         _ewk_tiled_backing_store_render, priv, _bigger_zoom_first, priv, evas_object_evas_get(priv->self));
#endif
#else
    priv->model.matrix = ewk_tile_matrix_new
        (tuc, priv->model.current.cols, priv->model.current.rows,
         priv->view.tile.zoom, priv->cspace, _ewk_tiled_backing_store_render,
         priv);
#endif
#if ENABLE(TIZEN_TILE_BASECODE)
    ewk_tile_unused_cache_unref(tileUnusedCache);
#endif
#ifdef DEBUG_MEM_LEAKS
    printf("\nFLUSHED BACKING STORE, STATUS AFTER RECREATING TILE MATRIX:\n");
    _ewk_tiled_backing_store_mem_dbg(priv);
#endif
}

Eina_Bool ewk_tiled_backing_store_pre_render_tile_add(Evas_Object* ewkBackingStore, int column, int row, float zoom)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);

#if !ENABLE(TIZEN_PRE_RENDER_TILES_CREATED_AFTER_SCROLL)
    if (ewk_tile_matrix_tile_exact_exists(priv->model.matrix, column, row, zoom))
        return false;
#else
    if (!ewk_tile_matrix_tile_is_pre_renderable(priv->model.matrix, column, row, zoom))
        return false;
#endif

    if (!_ewk_tiled_backing_store_pre_render_request_add(priv, column, row, zoom))
        return false;

    return true;
}

Eina_Bool ewk_tiled_backing_store_pre_render_spiral_queue(Evas_Object* ewkBackingStore, Eina_Rectangle* viewRect, Eina_Rectangle* renderRect, int maxMemory, float zoom)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(viewRect, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(renderRect, false);

    const int tileWidth = priv->view.tile.width;
    const int tileHeight = priv->view.tile.height;

    Eina_Tile_Grid_Slicer viewSlicer;
    Eina_Tile_Grid_Slicer renderSlicer;

    if (!eina_tile_grid_slicer_setup(&viewSlicer,
        viewRect->x, viewRect->y, viewRect->w, viewRect->h, tileWidth, tileHeight)) {
        ERR("could not setup grid viewSlicer for %d,%d+%dx%d tile=%dx%d", viewRect->x, viewRect->y, viewRect->w, viewRect->h, tileWidth, tileHeight);
        return false;
    }

    if (!eina_tile_grid_slicer_setup(&renderSlicer,
        renderRect->x, renderRect->y, renderRect->w, renderRect->h, tileWidth, tileHeight)) {
        ERR("could not setup grid RenderSlicer for %d,%d+%dx%d tile=%dx%d", renderRect->y, renderRect->y, renderRect->w, renderRect->h, tileWidth, tileHeight);
        return false;
    }

    // set limits of the loop.
    int memoryLimits = maxMemory / (EWK_ARGB_BYTES_SIZE * tileWidth * tileHeight);
    const int maxViewSideLength = std::max(viewSlicer.col2 - viewSlicer.col1, viewSlicer.row2 - viewSlicer.row1);
    const int maxRenderSideLength = std::max(renderSlicer.col2 - renderSlicer.col1, renderSlicer.row2 - renderSlicer.row1);
    const int maxLoopCount = maxViewSideLength + maxRenderSideLength;

    // spire starts from the center of the view area.
    int centerColumn = (viewSlicer.col1 + viewSlicer.col2) / 2;
    int centerRow = (viewSlicer.row1 + viewSlicer.row2) / 2;

    int step = 1;
    const int squareSide = 4;
    for (int loop = 0; loop < maxLoopCount; loop++) {
        for (int i = 1; i < step * squareSide + 1; i++) {
            if (memoryLimits <= 0)
                goto memoryLimitsReached;
            /*
            this code means the loop runs like spiral. (i.g. left->down->right->up)
            when it moves back to original place and then walk 1 tile left and up.
            the loop keeps on doing this until it reaches max memory to draw tiles.
            e.g. )
                         333333
                         322223
                         321123
                         321123
                         322223
                         333333
            */
            if (i > 0 && i <= step)
                centerColumn++; // move left.
            else if (i > step && i <= step * 2)
                centerRow++; // move down.
            else if (i > step * 2 && i <= step * 3)
                centerColumn--; // move right.
            else if (i > step * 3 && i <= step * 4)
                centerRow--; // move up.
            else
                ERR("ERROR : out of bounds\r\n");

            // skip in view port area.
            if (static_cast<int>(viewSlicer.col1) < centerColumn
                && static_cast<int>(viewSlicer.col2) > centerColumn
                && static_cast<int>(viewSlicer.row1) < centerRow
                && static_cast<int>(viewSlicer.row2) > centerRow)
                continue;

            if (static_cast<int>(renderSlicer.col1) <= centerColumn
                && static_cast<int>(renderSlicer.col2) >= centerColumn
                && static_cast<int>(renderSlicer.row1) <= centerRow
                && static_cast<int>(renderSlicer.row2) >= centerRow) {

                if (!ewk_tiled_backing_store_pre_render_tile_add(ewkBackingStore, centerColumn, centerRow, zoom))
                    continue;
                DBG("R>[%d %d] ", centerColumn, centerRow);
                memoryLimits--;
            }
        }
        centerRow--;
        centerColumn--;
        step = step + 2;
    }

memoryLimitsReached:
    _ewk_tiled_backing_store_item_process_idler_start(priv);

    return true;
}

Eina_Bool ewk_tiled_backing_store_pre_render_region(Evas_Object* ewkBackingStore, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height, float zoom)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);
    Eina_Tile_Grid_Slicer slicer;
    const Eina_Tile_Grid_Info* info;
    Evas_Coord tileWidth, tileHeight;
    Ewk_Tile_Unused_Cache* tileUnusedCache;

    tileWidth = priv->view.tile.width;
    tileHeight = priv->view.tile.height;
    zoom = ROUNDED_ZOOM(priv->view.tile.width, zoom);
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (priv->view.tile.enable_scale) {
        tileWidth /= zoom;
        tileHeight /= zoom;
    }
#endif

    if (!eina_tile_grid_slicer_setup(&slicer, x, y, width, height, tileWidth, tileHeight)) {
        ERR("could not setup grid slicer for %d,%d+%dx%d tile=%dx%d",
            x, y, width, height, tileWidth, tileHeight);
        return false;
    }
#if ENABLE(TIZEN_PRE_RENDERING_FIX)
    const unsigned long rows = priv->model.height * zoom / priv->view.tile.height + 1;
    const unsigned long columns = priv->model.width * zoom / priv->view.tile.width + 1;
#endif

    while (eina_tile_grid_slicer_next(&slicer, &info)) {
        const unsigned long c = info->col;
        const unsigned long r = info->row;
#if ENABLE(TIZEN_PRE_RENDERING_FIX)
        if (c >= columns || r >= rows)
            continue;
        // check if a tile already exists on the matrix, if item does, we do not add a new request to create this particular tile
#if !ENABLE(TIZEN_PRE_RENDER_TILES_CREATED_AFTER_SCROLL)
        if (ewk_tile_matrix_tile_exact_exists(priv->model.matrix, c, r, zoom))
            continue;
#else
        if (!ewk_tile_matrix_tile_is_pre_renderable(priv->model.matrix, c, r, zoom))
            continue;
#endif
#else
        if (c >= priv->model.current.columns || request >= priv->model.current.rows)
            continue;
#endif
        if (!_ewk_tiled_backing_store_pre_render_request_add(priv, c, r, zoom))
            break;
    }

    _ewk_tiled_backing_store_item_process_idler_start(priv);

    tileUnusedCache = ewk_tile_matrix_unused_cache_get(priv->model.matrix);
#if !ENABLE(TIZEN_TILE_BASECODE)
    ewk_tile_unused_cache_lock_area(tileUnusedCache, x, y, width, height, zoom);
#endif
    return true;
}

Eina_Bool ewk_tiled_backing_store_pre_render_relative_radius(Evas_Object* ewkBackingStore, unsigned int n, float zoom)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);
    unsigned long startRow, endRow, startCol, endCol, i, j, width, height;
    Ewk_Tile_Unused_Cache* tileUnusedCache;

    INF("priv->model.base.row =%ld, n=%u priv->view.rows=%lu",
        priv->model.base.row, n, priv->view.rows);
    startRow = (long)priv->model.base.row - n;
    startCol = (long)priv->model.base.column - n;
    endRow = std::min(priv->model.current.rows - 1,
                       priv->model.base.row + priv->view.rows + n - 1);
    endCol = std::min(priv->model.current.columns - 1,
                       priv->model.base.column + priv->view.columns + n - 1);

    INF("startRow=%lu, endRow=%lu, startCol=%lu, endCol=%lu",
        startRow, endRow, startCol, endCol);

    zoom = ROUNDED_ZOOM(priv->view.tile.width, zoom);

    for (i = startRow; i <= endRow; i++)
        for (j = startCol; j <= endCol; j++) {
#if ENABLE(TIZEN_PRE_RENDER_INDEX_BOUNDARY_CHECK)
            if (i >= priv->model.current.rows || j >= priv->model.current.columns)
                continue;
#endif
            if (!_ewk_tiled_backing_store_pre_render_request_add(priv, j, i, zoom))
                goto start_processing;
        }

start_processing:
    _ewk_tiled_backing_store_item_process_idler_start(priv);

    tileUnusedCache = ewk_tile_matrix_unused_cache_get(priv->model.matrix);
    height = (endRow - startRow + 1) * TILE_SIZE_AT_ZOOM(priv->view.tile.height, zoom);
    width = (endCol - startCol + 1) * TILE_SIZE_AT_ZOOM(priv->view.tile.width, zoom);
#if !ENABLE(TIZEN_TILE_BASECODE)
    ewk_tile_unused_cache_lock_area(tileUnusedCache,
                                    startCol * TILE_SIZE_AT_ZOOM(priv->view.tile.width, zoom),
                                    startRow * TILE_SIZE_AT_ZOOM(priv->view.tile.height, zoom), width, height, zoom);
#endif

    return true;
}

void ewk_tiled_backing_store_pre_render_cancel(Evas_Object* ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    Ewk_Tile_Unused_Cache* tileUnusedCache;

    _ewk_tiled_backing_store_pre_render_request_clear(priv);

    tileUnusedCache = ewk_tile_matrix_unused_cache_get(priv->model.matrix);
#if !ENABLE(TIZEN_TILE_BASECODE)
    ewk_tile_unused_cache_unlock_area(tileUnusedCache);
#endif
}

Eina_Bool ewk_tiled_backing_store_disable_render(Evas_Object* ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);
    return _ewk_tiled_backing_store_disable_render(priv);
}

Eina_Bool ewk_tiled_backing_store_enable_render(Evas_Object* ewkBackingStore)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv, false);
    _ewk_tiled_backing_store_changed(priv);
    return _ewk_tiled_backing_store_enable_render(priv);
}

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
void ewk_tiled_backing_store_enable_scale_set(Evas_Object *ewkBackingStore, Eina_Bool value)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    if (priv->view.tile.enable_scale != value)
        priv->view.tile.enable_scale = value;
}
#endif

#if ENABLE(TIZEN_TILE_SIZE_GET)
void ewk_tiled_backing_store_tile_size_get(const Evas_Object *ewkBackingStore, Evas_Coord *tileWidth, Evas_Coord *tileHeight)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    if (tileWidth)
        *tileWidth = priv->view.tile.width;
    if (tileHeight)
        *tileHeight = priv->view.tile.height;
}
#endif

#if ENABLE(TIZEN_VIEWPORT_FAST_RENDERING)
void ewk_tiled_backing_store_viewport_render_set(Evas_Object *ewkBackingStore, Eina_Bool value)
{
    PRIV_DATA_GET_OR_RETURN(ewkBackingStore, priv);
    priv->render.viewportRenderFirst = value;
}
#endif
