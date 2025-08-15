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
#include "ewk_tiled_model.h"

#include "ewk_tiled_backing_store.h"
#include "ewk_tiled_private.h"
#include <Ecore_Evas.h>
#include <Eina.h>
#include <eina_safety_checks.h>
#include <errno.h>
#include <inttypes.h>
#if ENABLE(TIZEN_TILE_BASECODE)
#include <math.h>
#endif
#include <stdio.h> // XXX REMOVE ME LATER
#include <stdlib.h>
#include <string.h>

#ifdef TILE_STATS_ACCOUNT_RENDER_TIME
#include <sys/time.h>
#endif

#define IDX(col, row, rowspan) (col + (rowidth * rowspan))

#ifdef DEBUG_MEM_LEAKS
static uint64_t tiles_allocated = 0;
static uint64_t tiles_freed = 0;
static uint64_t bytes_allocated = 0;
static uint64_t bytes_freed = 0;

struct tile_account {
    Evas_Coord size;
    struct {
        uint64_t allocated;
        uint64_t freed;
    } tiles, bytes;
};

static size_t accounting_len = 0;
static struct tile_account* accounting = 0;

static inline struct tile_account* _ewk_tile_account_get(const Ewk_Tile* tile)
{
    struct tile_account* acc;

    for (size_t i = 0; i < accounting_len; i++) {
        if (accounting[i].size == tile->width)
            return accounting + i;
    }

    accounting = static_cast<struct tile_account*>(realloc(accounting, sizeof(struct tile_account) * (accounting_len + 1)));

    acc = accounting + accounting_len;
    acc->size = tile->width;
    acc->tiles.allocated = 0;
    acc->tiles.freed = 0;
    acc->bytes.allocated = 0;
    acc->bytes.freed = 0;

    accounting_len++;

    return acc;
}

static inline void _ewk_tile_account_allocated(const Ewk_Tile* tile)
{
    struct tile_account* acc = _ewk_tile_account_get(tile);
    if (!acc)
        return;
    acc->bytes.allocated += tile->bytes;
    acc->tiles.allocated++;

    bytes_allocated += tile->bytes;
    tiles_allocated++;
}

static inline void _ewk_tile_account_freed(const Ewk_Tile* tile)
{
    struct tile_account* acc = _ewk_tile_account_get(tile);
    if (!acc)
        return;

    acc->bytes.freed += tile->bytes;
    acc->tiles.freed++;

    bytes_freed += tile->bytes;
    tiles_freed++;
}

void ewk_tile_accounting_dbg()
{
    struct tile_account* acc;
    struct tile_account* acc_end;

    printf("TILE BALANCE: tiles[+%" PRIu64 ",-%" PRIu64 ":%" PRIu64 "] "
           "bytes[+%" PRIu64 ",-%" PRIu64 ":%" PRIu64 "]\n",
           tiles_allocated, tiles_freed, tiles_allocated - tiles_freed,
           bytes_allocated, bytes_freed, bytes_allocated - bytes_freed);

    if (!accounting_len)
        return;

    acc = accounting;
    acc_end = acc + accounting_len;
    printf("BEGIN: TILE BALANCE DETAILS (TO THIS MOMENT!):\n");
    for (; acc < acc_end; acc++) {
        uint64_t tiles, bytes;

        tiles = acc->tiles.allocated - acc->tiles.freed;
        bytes = acc->bytes.allocated - acc->bytes.freed;

        printf("   %4d: tiles[+%4" PRIu64 ",-%4" PRIu64 ":%4" PRIu64 "] "
               "bytes[+%8" PRIu64 ",-%8" PRIu64 ":%8" PRIu64 "]%s\n",
               acc->size,
               acc->tiles.allocated, acc->tiles.freed, tiles,
               acc->bytes.allocated, acc->bytes.freed, bytes,
               (bytes || tiles) ? " POSSIBLE LEAK" : "");
    }
    printf("END: TILE BALANCE DETAILS (TO THIS MOMENT!):\n");
}
#else

static inline void _ewk_tile_account_allocated(const Ewk_Tile* tile) { }
static inline void _ewk_tile_account_freed(const Ewk_Tile* tile) { }

void ewk_tile_accounting_dbg()
{
    printf("compile webkit with DEBUG_MEM_LEAKS defined!\n");
}
#endif

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
static void _ewk_tile_unused_cache_used_memory_increase(Ewk_Tile_Unused_Cache *tileUnusedCache, size_t delta);
static void _ewk_tile_unused_cache_used_memory_decrease(Ewk_Tile_Unused_Cache *tileUnusedCache, size_t delta);
static int _ewk_tile_one_tile_size_get(Ewk_Tile *tile);
#endif

#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
typedef struct _Ewk_Tile_Unused_Cache_Manager Ewk_Tile_Unused_Cache_Manager;

struct _Ewk_Tile_Unused_Cache_Manager {
    Eina_List *cacheList; /* List of caches created by ewk_tile_unused_cache_new function */
    size_t memoryUsed;       /* total memory used by caches */
    size_t maxCacheSize;    /* amount of memory that can be allocated by all buffers */
};

static void _ewk_tile_unused_cache_manager_allocated_memory(Ewk_Tile_Unused_Cache *tileUnusedCache, Ewk_Tile_Matrix *matrix, size_t delta);
static void _ewk_tile_unused_cache_manager_free_memory(Ewk_Tile_Unused_Cache *tileUnusedCache, size_t delta);
static void _ewk_tile_unused_cache_manager_add_cache(Ewk_Tile_Unused_Cache *tileUnusedCache, Evas *evas, Eina_Bool reuse);
static void _ewk_tile_unused_cache_manager_remove_cache(Ewk_Tile_Unused_Cache *tileUnusedCache);
static Ewk_Tile_Unused_Cache * _ewk_tile_unused_cache_manager_find_cache_by_evas(Evas *evas);
static void _ewk_tile_unused_cache_manger_reset_max_cache_size();

/* Global Cache Manager buffer */
static Ewk_Tile_Unused_Cache_Manager _cache_manager = { 0, 0, 0 };
#endif

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
void ewk_tile_init(Ewk_Tile *tile, float zoom, Evas_Colorspace cspace, Eina_Bool enableScale, Ewk_Tile_Matrix *matrix, void (*free_cb)(void *data, Ewk_Tile *tile), void *free_data)
{
    float *f;

    tile->empty = EINA_TRUE;

    tile->updates = NULL;
    tile->visible = 0;
    memset(&tile->stats, 0, sizeof(Ewk_Tile_Stats));
    tile->stats.area = tile->width * tile->height;

#if ENABLE(TIZEN_TILE_ADD_PAINTED_STATE)
    ewk_tile_state_painted_set(tile, EINA_FALSE);
#endif

    /* ugly, but let's avoid at all costs having users to modify those */
    f = (float *)&tile->zoom;
    *f = zoom;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    Eina_Bool* sc = (Eina_Bool*)&tile->scaled;
    *sc = enableScale;

#endif

    tile->matrix = matrix;
    tile->tile_free.cb = free_cb;
    tile->tile_free.data = free_data;
}
#endif

/**
 * Create a new tile of given size, zoom level and colorspace.
 *
 * After created these properties are immutable as they're the basic
 * characteristic of the tile and any change will lead to invalid
 * memory access.
 *
 * Other members are of free-access and no getters/setters are
 * provided in orderr to avoid expensive operations on those, however
 * some are better manipulated with provided functions, such as
 * ewk_tile_show() and ewk_tile_hide() to change
 * @c visible or ewk_tile_update_full(), ewk_tile_update_area(),
 * ewk_tile_updates_clear() to change @c stats.misses,
 * @c stats.full_update and @c updates.
 */
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
Ewk_Tile* ewk_tile_new(Evas* evas, Evas_Coord width, Evas_Coord height, float zoom, Evas_Colorspace colorSpace, Eina_Bool enableScale, Ewk_Tile_Matrix *matrix, void (*free_cb)(void *data, Ewk_Tile *tile), void *free_data)
#else
Ewk_Tile* ewk_tile_new(Evas* evas, Evas_Coord width, Evas_Coord height, float zoom, Evas_Colorspace colorSpace)
#endif
{
    Evas_Coord* evasCoord;
    Evas_Colorspace* evasColorSpace;
#if !ENABLE(TIZEN_TILE_BASECODE)
    float* tileZoom;
#endif
    size_t* tileSize;
    Ewk_Tile* tile;
    unsigned int area;
    size_t bytes;
#if USE(CAIRO)
    cairo_format_t format;
    cairo_status_t status;
#endif
    int stride;
    Ecore_Evas* ecoreEvas;
    const char* engine;

    area = width * height;

    if (colorSpace == EVAS_COLORSPACE_ARGB8888) {
        bytes = area * 4;
#if USE(CAIRO) && !ENABLE(TIZEN_CAIRO_USAGE_ON_DEMAND)
        stride = width * 4;
        format = CAIRO_FORMAT_ARGB32;
#endif
    } else if (colorSpace == EVAS_COLORSPACE_RGB565_A5P) {
        bytes = area * 2;
#if USE(CAIRO) && !ENABLE(TIZEN_CAIRO_USAGE_ON_DEMAND)
        stride = width * 2;
        format = CAIRO_FORMAT_RGB16_565;
#endif
    } else {
        ERR("unknown color space: %d", colorSpace);
        return 0;
    }

    DBG("size: %dx%d (%d), zoom: %f, cspace=%d", width, height, area, (double)zoom, colorSpace);

    tile = static_cast<Ewk_Tile*>(malloc(sizeof(Ewk_Tile)));
    if (!tile)
        return 0;

    tile->image = evas_object_image_add(evas);
#if ENABLE(TIZEN_TILE_BASECODE)
    if (!tile->image) {
        ERR("fail to get image from evas object");
        return 0;
    }
#endif

    ecoreEvas = ecore_evas_ecore_evas_get(evas);
    engine = ecore_evas_engine_name_get(ecoreEvas);
    if (engine && !strcmp(engine, "opengl_x11"))
        evas_object_image_content_hint_set(tile->image, EVAS_IMAGE_CONTENT_HINT_DYNAMIC);

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    tile->empty = EINA_TRUE;
#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
    tile->drawingTime = 0;
#endif
#else
    tile->visible = 0;
    tile->updates = 0;

    memset(&tile->stats, 0, sizeof(Ewk_Tile_Stats));
    tile->stats.area = area;

#endif
    /* ugly, but let's avoid at all costs having users to modify those */
    evasCoord = (Evas_Coord*)&tile->width;
    *evasCoord = width;

    evasCoord = (Evas_Coord*)&tile->height;
    *evasCoord = height;

    evasColorSpace = (Evas_Colorspace*)&tile->cspace;
    *evasColorSpace = colorSpace;

#if !ENABLE(TIZEN_TILE_BASECODE)
    tileZoom = (float*)&tile->zoom;
    *tileZoom = zoom;
#endif

    tileSize = (size_t*)&tile->bytes;
    *tileSize = bytes;

    evas_object_image_size_set(tile->image, tile->width, tile->height);
    evas_object_image_colorspace_set(tile->image, tile->cspace);
#if !ENABLE(TIZEN_CAIRO_USAGE_ON_DEMAND)
    tile->pixels = static_cast<uint8_t*>(evas_object_image_data_get(tile->image, true));
    if (!tile->pixels) {
        ERR("fail to get pixel data from image object");
        return 0;
    }
#endif
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    ewk_tile_init(tile, zoom, colorSpace, enableScale, matrix, free_cb, free_data);
#endif
#if USE(CAIRO) && !ENABLE(TIZEN_CAIRO_USAGE_ON_DEMAND)
    tile->surface = cairo_image_surface_create_for_data(tile->pixels, format, width, height, stride);
    status = cairo_surface_status(tile->surface);
    if (status != CAIRO_STATUS_SUCCESS) {
        ERR("failed to create cairo surface: %s", cairo_status_to_string(status));
        evas_object_image_data_set(tile->image, tile->pixels);
        free(tile);
        return 0;
    }

    tile->cairo = cairo_create(tile->surface);
    status = cairo_status(tile->cairo);
    if (status != CAIRO_STATUS_SUCCESS) {
        ERR("failed to create cairo: %s", cairo_status_to_string(status));
        evas_object_image_data_set(tile->image, tile->pixels);
        cairo_surface_destroy(tile->surface);
        evas_object_del(tile->image);
        free(tile);
        return 0;
    }
#if !ENABLE(TIZEN_SET_RECT_ANTIALIAS_NONE)
    // FIXME: this option break http://www.w3.org/Graphics/SVG/Test/20080912/htmlEmbedHarness/paint-stroke-05-t.html
    // To be investigated : Activated because of white line matter
    cairo_set_antialias(tile->cairo, CAIRO_ANTIALIAS_NONE);
#endif
#endif

    _ewk_tile_account_allocated(tile);

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
    if (matrix) {
        Ewk_Tile_Unused_Cache *tileUnusedCache = ewk_tile_matrix_unused_cache_get(matrix);
        _ewk_tile_unused_cache_used_memory_increase(tileUnusedCache, _ewk_tile_one_tile_size_get(tile));
#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
        _ewk_tile_unused_cache_manager_allocated_memory(tileUnusedCache, matrix, _ewk_tile_one_tile_size_get(tile));
#endif
    }
#endif
    evas_object_image_data_set(tile->image, tile->pixels);
    return tile;
}

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
/**
 * Clear tile data so it can be re-used.
 */
void ewk_tile_clear(Ewk_Tile *tile)
{
    ewk_tile_updates_clear(tile);

#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
    tile->drawingTime = 0;
#endif
#if ENABLE(TIZEN_CLEAN_AFTER_RELAYOUT_FIX)
    tile->empty = EINA_TRUE;
    tile->visible = 0;
#endif

#if USE(CAIRO)
#if !ENABLE(TIZEN_CAIRO_USAGE_ON_DEMAND)
    cairo_identity_matrix(tile->cairo);
#endif
#endif // USE(CAIRO)
#if ENABLE(TIZEN_TILE_ADD_PAINTED_STATE)
    ewk_tile_state_painted_set(tile, EINA_FALSE);
#endif
}
#endif

/**
 * Free tile memory.
 */
#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
void ewk_tile_free(Ewk_Tile* tile, Ewk_Tile_Unused_Cache* tileUnusedCache)
#else
void ewk_tile_free(Ewk_Tile* tile)
#endif
{
    EINA_SAFETY_ON_NULL_RETURN(tile);
#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
    if (tileUnusedCache) {
        _ewk_tile_unused_cache_used_memory_decrease(tileUnusedCache, _ewk_tile_one_tile_size_get(tile));
#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
        _ewk_tile_unused_cache_manager_free_memory(tileUnusedCache, _ewk_tile_one_tile_size_get(tile));
#endif
    }
#endif
    _ewk_tile_account_freed(tile);

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    ewk_tile_clear(tile);
#else
    if (tile->updates)
        eina_tiler_free(tile->updates);
#endif

#if !ENABLE(TIZEN_CAIRO_USAGE_ON_DEMAND)
    cairo_surface_destroy(tile->surface);
    cairo_destroy(tile->cairo);
#endif
    evas_object_del(tile->image);
    free(tile);
}

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
/**
 * Make the tile not empty anymore.
 */
void ewk_tile_empty_clear(Ewk_Tile *tile)
{
    if (tile->empty) {
        tile->empty = EINA_FALSE;
        if (ewk_tile_visible_get(tile))
            evas_object_show(tile->image);
    }
}
#endif
/**
 * @internal
 * Returns memory size used by given tile
 *
 * @param t tile to size check
 * @return Returns used memory or zero if object is NULL.
 */
size_t ewk_tile_memory_size_get(const Ewk_Tile* tile)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(tile, 0);
    return sizeof(Ewk_Tile) + tile->bytes;
}

/**
 * Make the tile visible, incrementing its counter.
 */
void ewk_tile_show(Ewk_Tile* tile)
{
    tile->visible++;
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    if (!tile->empty)
        evas_object_show(tile->image);
#else
    evas_object_show(tile->image);
#endif
}

/**
 * Decrement the visibility counter, making it invisible if necessary.
 */
void ewk_tile_hide(Ewk_Tile* tile)
{
    tile->visible--;
    if (!tile->visible)
        evas_object_hide(tile->image);
}

/**
 * Returns true if the tile is visible, false otherwise.
 */
Eina_Bool ewk_tile_visible_get(Ewk_Tile* tile)
{
    return !!tile->visible;
}

/**
 * Mark whole tile as dirty and requiring update.
 */
void ewk_tile_update_full(Ewk_Tile* tile)
{
    /* TODO: list of tiles pending updates? */
    tile->stats.misses++;

    if (!tile->stats.full_update) {
        tile->stats.full_update = true;
        if (tile->updates) {
            eina_tiler_free(tile->updates);
            tile->updates = 0;
        }
    }
}

/**
 * Mark the specific subarea as dirty and requiring update.
 */
void ewk_tile_update_area(Ewk_Tile* tile, const Eina_Rectangle* rect)
{
    /* TODO: list of tiles pending updates? */
    tile->stats.misses++;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    float scale = 1.0;
    if (tile->scaled)
        scale = 1.0 / tile->zoom;
    int tileWidth = (int)roundf(tile->width * scale);
    int tileHeight = (int)roundf(tile->height * scale);
#endif

    if (tile->stats.full_update)
        return;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (!rect->x && !rect->y && rect->w >= tileWidth && rect->h >= tileHeight) {
#else
    if (!rect->x && !rect->y && rect->w == tile->width && rect->h == tile->height) {
#endif
        tile->stats.full_update = true;
        if (tile->updates) {
            eina_tiler_free(tile->updates);
            tile->updates = 0;
        }
        return;
    }

    if (!tile->updates) {
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        tile->updates = eina_tiler_new(tileWidth, tileHeight);
#else
        tile->updates = eina_tiler_new(tile->width, tile->height);
#endif
        if (!tile->updates) {
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
            CRITICAL("could not create eina_tiler %dx%d.", tileWidth, tileHeight);
#else
            CRITICAL("could not create eina_tiler %dx%d.", tile->width, tile->height);
#endif
            return;
        }
    }

    eina_tiler_rect_add(tile->updates, rect);
}

/**
 * For each updated region, call the given function.
 *
 * This will not change the tile statistics or clear the processed
 * updates, use ewk_tile_updates_clear() for that.
 */
void ewk_tile_updates_process(Ewk_Tile* tile, void (*callback)(void* data, Ewk_Tile* tile, const Eina_Rectangle* update), const void* data)
{
    if (tile->stats.full_update) {
        Eina_Rectangle rect;
        rect.x = 0;
        rect.y = 0;
        rect.w = tile->width;
        rect.h = tile->height;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        if (tile->scaled) {
            rect.w = ceil(tile->width / tile->zoom);
            rect.h = ceil(tile->height / tile->zoom);
        }
#endif

#ifdef TILE_STATS_ACCOUNT_RENDER_TIME
        struct timeval timev;
        double render_start;
        gettimeofday(&timev, 0);
        render_start = (double)timev.tv_sec +
                       (((double)timev.tv_usec) / 1000000);
#endif
#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
        struct timespec measuringStartTime;
        struct timespec measuringEndTime;
        clock_gettime(CLOCK_REALTIME, &measuringStartTime);
#endif
        callback((void*)data, tile, &rect);
#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
        clock_gettime(CLOCK_REALTIME, &measuringEndTime);

        int second = measuringEndTime.tv_sec - measuringStartTime.tv_sec;
        long nanoSecond = measuringEndTime.tv_nsec - measuringStartTime.tv_nsec;
        if (nanoSecond < 0) {
            nanoSecond = nanoSecond + 1000000000;
            second = second - 1;
        }
        tile->drawingTime = (second * 1000000) + (nanoSecond / 1000);
#endif
#ifdef TILE_STATS_ACCOUNT_RENDER_TIME
        gettimeofday(&timev, 0);
        tile->stats.render_time = (double)timev.tv_sec +
                               (((double)timev.tv_usec) / 1000000) - render_start;
#endif
    } else if (tile->updates) {
        Eina_Iterator* itr = eina_tiler_iterator_new(tile->updates);
        Eina_Rectangle* rect;
        if (!itr) {
            CRITICAL("could not create tiler iterator!");
            return;
        }
        EINA_ITERATOR_FOREACH(itr, rect)
            callback((void*)data, tile, rect);
        eina_iterator_free(itr);
    }
#if ENABLE(TIZEN_TILE_ADD_PAINTED_STATE)
    if (!ewk_tile_state_painted_get(tile) && tile->visible)
        ewk_tile_state_painted_set(tile, EINA_TRUE);
#endif
}

#if ENABLE(TIZEN_VIEWPORT_FAST_RENDERING)
void ewk_tile_viewport_updates_process(Ewk_Tile* tile, void (*callback)(void* data, Ewk_Tile* tile, const Eina_Rectangle* update), const void* data)
{
    if (tile->stats.full_update) {
        Eina_Rectangle rect;
        rect.x = 0;
        rect.y = 0;
        rect.w = tile->width;
        rect.h = tile->height;
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
        if (tile->scaled) {
            rect.w = ceil(tile->width / tile->zoom);
            rect.h = ceil(tile->height / tile->zoom);
        }
#endif
        callback((void*)data, tile, &rect);
    } else if (tile->updates) {
        Eina_Iterator* itr = eina_tiler_iterator_new(tile->updates);
        Eina_Rectangle* rect;
        if (!itr) {
            CRITICAL("could not create tiler iterator!");
            return;
        }
        EINA_ITERATOR_FOREACH(itr, rect)
            callback((void*)data, tile, rect);
        eina_iterator_free(itr);
    }
}
#endif

/**
 * Clear all updates in region, if any.
 *
 * This will change the tile statistics, specially zero stat.misses
 * and unset stats.full_update. If tile->updates existed, then it will be
 * destroyed.
 *
 * This function is usually called after ewk_tile_updates_process() is
 * called.
 */
void ewk_tile_updates_clear(Ewk_Tile* tile)
{
    /* TODO: remove from list of pending updates? */
    tile->stats.misses = 0;

    if (tile->stats.full_update)
        tile->stats.full_update = 0;
    else if (tile->updates) {
        eina_tiler_free(tile->updates);
        tile->updates = 0;
    }
}

#if !ENABLE(TIZEN_TILE_BASECODE)
typedef struct _Ewk_Tile_Unused_Cache_Entry Ewk_Tile_Unused_Cache_Entry;
struct _Ewk_Tile_Unused_Cache_Entry {
    Ewk_Tile* tile;
    int weight;
    struct {
        void (*callback)(void* data, Ewk_Tile* tile);
        void* data;
    } tile_free;
};
#endif

#if ENABLE(TIZEN_TILE_ADD_PAINTED_STATE)
Eina_Bool ewk_tile_state_painted_get(Ewk_Tile *tile)
{
    if (tile->painted)
        return EINA_TRUE;
    return EINA_FALSE;
}
void ewk_tile_state_painted_set(Ewk_Tile *tile, Eina_Bool value)
{
    tile->painted = value;
}
#endif

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
static inline int _ewk_tile_one_tile_size_get(Ewk_Tile *tile)
{
    return sizeof(Ewk_Tile) + tile->bytes;
}
#endif

#if ENABLE(TIZEN_TILE_BASECODE)
#define TUC_ENTRY_CONTAINER_GET(ptr) \
    ((Ewk_Tile *)((char *)ptr - offsetof(Ewk_Tile, cache)))
#endif
struct _Ewk_Tile_Unused_Cache {
#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
    Evas *evas; /**< Stores which evas object created all images in cache. Images from other evas object can not be used. */
    Eina_Bool shareable; /**< defines if cache can be shared with other backingstores using this same top level evas object. */
#endif
    struct {
#if ENABLE(TIZEN_TILE_BASECODE)
        Eina_Inlist* list;
#else
        Eina_List* list;
#endif
        size_t count;
        size_t allocated;
    } entries;
    struct {
        size_t max;  /**< watermark (in bytes) to start freeing tiles */
        size_t used; /**< Total memory used by entries and freelist. */
    } memory;
    struct {
        Evas_Coord x, y, width, height;
        float zoom;
        Eina_Bool locked;
    } locked;
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    Eina_List* freeList;
#endif
    int references;
    unsigned int frozen;
};

static const size_t TILE_UNUSED_CACHE_ALLOCATE_INITIAL = 128;
static const size_t TILE_UNUSED_CACHE_ALLOCATE_STEP = 16;
static const size_t TILE_UNUSED_CACHE_MAX_FREE = 32;

/**
 * Cache of unused tiles (those that are not visible).
 *
 * The cache of unused tiles.
 *
 * @param max cache size in bytes.
#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
 * @param evas Pointer to evas object that is a owner of images in cache. Images from other evas object can not be used and stored in this cache.
 * @param reuse sets if an old cache with this same evas object could be reused insted of creating a new one. If the cache is created with reuse False it will be never shared.
#endif
 *
 * @return newly allocated cache of unused tiles, use
 *         ewk_tile_unused_cache_free() to release resources. If not
 *         possible to allocate memory, @c 0 is returned.
 */
#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
Ewk_Tile_Unused_Cache* ewk_tile_unused_cache_new(Evas* evas, Eina_Bool reuse, size_t max)
#else
Ewk_Tile_Unused_Cache* ewk_tile_unused_cache_new(size_t max)
#endif
{
#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
    EINA_SAFETY_ON_NULL_RETURN_VAL(evas, NULL);
    Ewk_Tile_Unused_Cache *tileUnusedCache = NULL;

    if (reuse)
        tileUnusedCache = _ewk_tile_unused_cache_manager_find_cache_by_evas(evas);

    /* If cache_manager contains a cache that was binded with an evas object that is
       also passed to this function. Reuse previous cache insted of creating a new
       one. */
    if (!tileUnusedCache) {
        tileUnusedCache = static_cast<Ewk_Tile_Unused_Cache*>(calloc(1, sizeof(Ewk_Tile_Unused_Cache)));
        if (!tileUnusedCache)
            return 0;

        DBG("tileUnusedCache=%p", tileUnusedCache);
        tileUnusedCache->memory.max = max;
        tileUnusedCache->references = 1;
        _ewk_tile_unused_cache_manager_add_cache(tileUnusedCache, evas, reuse);
    } else {
        /* reuse the cache and increase reference to it. */
        ewk_tile_unused_cache_ref(tileUnusedCache);
    }
#else
    Ewk_Tile_Unused_Cache* tileUnusedCache;

    tileUnusedCache = static_cast<Ewk_Tile_Unused_Cache*>(calloc(1, sizeof(Ewk_Tile_Unused_Cache)));
    if (!tileUnusedCache)
        return 0;

    DBG("tileUnusedCache=%p", tileUnusedCache);
    tileUnusedCache->memory.max = max;
    tileUnusedCache->references = 1;
#endif
    return tileUnusedCache;
}

void ewk_tile_unused_cache_lock_area(Ewk_Tile_Unused_Cache* tileUnusedCache, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height, float zoom)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);

    tileUnusedCache->locked.locked = true;
    tileUnusedCache->locked.x = x;
    tileUnusedCache->locked.y = y;
    tileUnusedCache->locked.width = width;
    tileUnusedCache->locked.height = height;
    tileUnusedCache->locked.zoom = zoom;
}

void ewk_tile_unused_cache_unlock_area(Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);

    tileUnusedCache->locked.locked = false;
}

/**
 * Free cache of unused tiles.
 *
 * This function should be only called by ewk_tile_unused_cache_unref
 * function. Calling this function without considering reference counting
 * may lead to unknown results.
 *
 * Those tiles that are still visible will remain live. The unused
 * tiles will be freed.
 *
 * @see ewk_tile_unused_cache_unref()
 */
static void _ewk_tile_unused_cache_free(Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);

    DBG("tileUnusedCache=%p, "
        "entries=(count:%zd, allocated:%zd), "
        "memory=(max:%zd, used:%zd)",
        tileUnusedCache, tileUnusedCache->entries.count, tileUnusedCache->entries.allocated,
        tileUnusedCache->memory.max, tileUnusedCache->memory.used);

    ewk_tile_unused_cache_clear(tileUnusedCache);
#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
    _ewk_tile_unused_cache_manager_remove_cache(tileUnusedCache);
#endif
    free(tileUnusedCache);
}

#if ENABLE(TIZEN_CLEAN_AFTER_RELAYOUT_FIX)
/**
 * Initialize all tiles in free list and entry list.
 *
 * In order not to free all tiles, set the painted and empty flags to null.
 */
void ewk_tile_unused_cache_reset(Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);

    if (!tileUnusedCache->memory.used)
        return;

    while (tileUnusedCache->entries.list) {
        Ewk_Tile *t = TUC_ENTRY_CONTAINER_GET(tileUnusedCache->entries.list);
        tileUnusedCache->entries.list = eina_inlist_remove(tileUnusedCache->entries.list, tileUnusedCache->entries.list);
        t->tile_free.cb(t->tile_free.data, t);
    }
    tileUnusedCache->entries.count = 0;
}
#endif

/**
 * Clear cache of unused tiles.
 *
 * Any tiles that are in the cache are freed. The only tiles that are
 * kept are those that aren't in the cache (i.e. that are visible).
 */
void ewk_tile_unused_cache_clear(Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
    if (!tileUnusedCache->memory.used)
        return;
#else
    if (!tileUnusedCache->entries.count)
        return;
#endif

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    while (tileUnusedCache->entries.list) {
        Ewk_Tile *tile = TUC_ENTRY_CONTAINER_GET(tileUnusedCache->entries.list);
        tileUnusedCache->entries.list = eina_inlist_remove(tileUnusedCache->entries.list,
                                               tileUnusedCache->entries.list);
        tile->tile_free.cb(tile->tile_free.data, tile);
    }
#else
    void* item;
    EINA_LIST_FREE(tileUnusedCache->entries.list, item) {
        Ewk_Tile_Unused_Cache_Entry* itr = static_cast<Ewk_Tile_Unused_Cache_Entry*>(item);
        itr->tile_free.callback(itr->tile_free.data, itr->tile);
        free(itr);
    }
#endif

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    while (tileUnusedCache->freeList) {
#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
        ewk_tile_free((Ewk_Tile*)tileUnusedCache->freeList->data, tileUnusedCache);
#else
        ewk_tile_free(tileUnusedCache->freeList->data);
#endif
        tileUnusedCache->freeList = eina_list_remove_list(tileUnusedCache->freeList, tileUnusedCache->freeList);
    }
#else
    tileUnusedCache->memory.used = 0;
#endif
    tileUnusedCache->entries.count = 0;
}

/**
 * Hold reference to cache.
 *
 * @return same pointer as taken.
 *
 * @see ewk_tile_unused_cache_unref()
 */
Ewk_Tile_Unused_Cache* ewk_tile_unused_cache_ref(Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(tileUnusedCache, 0);
    tileUnusedCache->references++;
    return tileUnusedCache;
}

/**
 * Release cache reference, freeing it if it drops to zero.
 *
 * @see ewk_tile_unused_cache_ref()
 * @see ewk_tile_unused_cache_free()
 */
void ewk_tile_unused_cache_unref(Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);
    tileUnusedCache->references--;
    if (!tileUnusedCache->references)
        _ewk_tile_unused_cache_free(tileUnusedCache);
}

void ewk_tile_unused_cache_max_set(Ewk_Tile_Unused_Cache* tileUnusedCache, size_t max)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);
#if !ENABLE(TIZEN_TILE_BASECODE)
    size_t oldMax = tileUnusedCache->memory.max;
#endif
    tileUnusedCache->memory.max = max;
#if !ENABLE(TIZEN_TILE_BASECODE)
    /* Cache flush when new max is lower then old one */
    if (oldMax > max)
        ewk_tile_unused_cache_auto_flush(tileUnusedCache);
#endif
#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
    if (_cache_manager.maxCacheSize < max)
        _cache_manager.maxCacheSize = max;
    else
        _ewk_tile_unused_cache_manger_reset_max_cache_size();
#endif
}

size_t ewk_tile_unused_cache_max_get(const Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(tileUnusedCache, 0);
    return tileUnusedCache->memory.max;
}

size_t ewk_tile_unused_cache_used_get(const Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(tileUnusedCache, 0);
    return tileUnusedCache->memory.used;
}

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
static void _ewk_tile_unused_cache_used_memory_increase(Ewk_Tile_Unused_Cache *tileUnusedCache, size_t delta)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);
    tileUnusedCache->memory.used += delta;
}

static void _ewk_tile_unused_cache_used_memory_decrease(Ewk_Tile_Unused_Cache *tileUnusedCache, size_t delta)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);
    tileUnusedCache->memory.used -= delta;
}
#endif

#if ENABLE(TIZEN_TILE_BASECODE)
/**
 * Check if the cache is full.
 * This function is almost useless. In current architecture when cache himself
 * protect for cache overcommit the used value will be almost never equal to
 * max due to that max value is not aligned to tile size.
 */
Eina_Bool ewk_tile_unused_cache_full(const Ewk_Tile_Unused_Cache *tileUnusedCache)
{
    return tileUnusedCache->memory.used >= tileUnusedCache->memory.max;
}
#endif

size_t ewk_tile_unused_cache_flush(Ewk_Tile_Unused_Cache* tileUnusedCache, size_t bytes)
{
#if !ENABLE(TIZEN_TILE_BASECODE)
    Eina_List* list, * listNext;
#endif
    EINA_SAFETY_ON_NULL_RETURN_VAL(tileUnusedCache, 0);
    size_t done;
#if !ENABLE(TIZEN_TILE_BASECODE)
    unsigned int count;
#endif

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
    if (!tileUnusedCache->memory.used || !bytes)
        return 0;
#else
    if (!tileUnusedCache->entries.count)
        return 0;
    if (bytes < 1)
        return 0;

    /*
     * NOTE: the cache is a FIFO queue currently.
     * Don't need to sort any more.
     */
#endif

    void* item;
    done = 0;
#if !ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
    count = 0;
    EINA_LIST_FOREACH_SAFE(tileUnusedCache->entries.list, list, listNext, item) {
        Ewk_Tile_Unused_Cache_Entry* itr = static_cast<Ewk_Tile_Unused_Cache_Entry*>(item);
        Ewk_Tile* tile = itr->tile;
        if (done > bytes)
            break;
        if (tileUnusedCache->locked.locked
            && tile->x + tile->width > tileUnusedCache->locked.x
            && tile->y + tile->height > tileUnusedCache->locked.y
            && tile->x < tileUnusedCache->locked.x + tileUnusedCache->locked.width
            && tile->y < tileUnusedCache->locked.y + tileUnusedCache->locked.height
            && tile->zoom == tileUnusedCache->locked.zoom) {
            continue;
        }
        done += ewk_tile_memory_size_get(itr->tile);
        itr->tile_free.callback(itr->tile_free.data, itr->tile);
        tileUnusedCache->entries.list = eina_list_remove_list(tileUnusedCache->entries.list, list);
        free(itr);
        count++;
    }

    tileUnusedCache->memory.used -= done;
    tileUnusedCache->entries.count -= count;
#else
    while (done < bytes) {
        Eina_Inlist *itr;
        Ewk_Tile *chosen = NULL;
#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
        float chosen_weight = 0;
#else
        int chosen_weight = 0;
#endif
        for (itr = tileUnusedCache->entries.list; itr; itr = itr->next) {
#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
            float weight = 0;
#else
            int weight = 0;
#endif
            Ewk_Tile *tile = TUC_ENTRY_CONTAINER_GET(itr);

            if (tileUnusedCache->locked.locked
                && tile->x + tile->width > tileUnusedCache->locked.x
                && tile->y + tile->height > tileUnusedCache->locked.y
                && tile->x < tileUnusedCache->locked.x + tileUnusedCache->locked.width
                && tile->y < tileUnusedCache->locked.y + tileUnusedCache->locked.height
                && tile->zoom == tileUnusedCache->locked.zoom)
                    continue;

            if (!chosen) {
                chosen = tile;
                chosen_weight = ewk_tile_matrix_tile_weight(tile->matrix, tile);
            }

            if (chosen_weight < 0)
                break;

            if ((weight = ewk_tile_matrix_tile_weight(tile->matrix, tile)) >
                chosen_weight) {
                    chosen = tile;
                    chosen_weight = weight;
            }
        }
        if (!chosen)
            break;
#if !ENABLE(TIZEN_TILED_CACHE_NEWIMP)
        tileUnusedCache->entries.list = eina_inlist_remove(tileUnusedCache->entries.list, &chosen->cache);
        tileUnusedCache->entries.count--;
        tileUnusedCache->memory.used -= sizeof(Ewk_Tile) + chosen->bytes;
        chosen->tile_free.cb(chosen->tile_free.data, chosen);
        done += sizeof(Ewk_Tile) + chosen->bytes;
#else
        tileUnusedCache->entries.list = eina_inlist_remove(tileUnusedCache->entries.list, &chosen->cache);
        tileUnusedCache->entries.count--;
        chosen->tile_free.cb(chosen->tile_free.data, chosen);
        done += _ewk_tile_one_tile_size_get(chosen);
#endif
    }
#endif

    return done;
}

#if !ENABLE(TIZEN_TILE_BASECODE)
void ewk_tile_unused_cache_auto_flush(Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);
    if (tileUnusedCache->memory.used <= tileUnusedCache->memory.max)
        return;
    ewk_tile_unused_cache_flush(tileUnusedCache, tileUnusedCache->memory.used - tileUnusedCache->memory.max);
    if (tileUnusedCache->memory.used > tileUnusedCache->memory.max)
        CRITICAL("Cache still using too much memory: %zd KB; max: %zd KB",
                 tileUnusedCache->memory.used, tileUnusedCache->memory.max);
}
#endif

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
size_t ewk_tile_unused_cache_clear_amount(Ewk_Tile_Unused_Cache *tileUnusedCache, size_t bytes)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(tileUnusedCache, 0);
    size_t flushed_bytes = bytes;
    size_t done = 0;
    if (flushed_bytes) {
        while (done <= flushed_bytes) {
            Ewk_Tile *tile = ewk_tile_unused_cache_free_list_pop(tileUnusedCache);
            if (tile) {
                done += _ewk_tile_one_tile_size_get(tile);
                ewk_tile_free(tile, tileUnusedCache);
            } else {
                if (!ewk_tile_unused_cache_flush(tileUnusedCache, flushed_bytes - done))
                    break;
            }
        }
    }
    return done;    
}
#endif

/**
 * Freeze cache to not do maintenance tasks.
 *
 * Maintenance tasks optimize cache usage, but maybe we know we should
 * hold on them until we do the last operation, in this case we freeze
 * while operating and then thaw when we're done.
 *
 * @see ewk_tile_unused_cache_thaw()
 */
void ewk_tile_unused_cache_freeze(Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    tileUnusedCache->frozen++;
}

/**
 * Unfreezes maintenance tasks.
 *
 * If this is the last counterpart of freeze, then maintenance tasks
 * will run immediately.
 */
void ewk_tile_unused_cache_thaw(Ewk_Tile_Unused_Cache* tileUnusedCache)
{
    if (!tileUnusedCache->frozen) {
        ERR("thawing more than freezing!");
        return;
    }

    tileUnusedCache->frozen--;
}

/**
 * Get tile from cache of unused tiles, removing it from the cache.
 *
 * If the tile is used, then it's not in cache of unused tiles, so it
 * is removed from the cache and may be given back with
 * ewk_tile_unused_cache_tile_put().
 *
 * @param tileUnusedCache cache of unused tiles
 * @param tile the tile to be removed from Ewk_Tile_Unused_Cache.
 *
 * @return #true on success, #false otherwise.
 */
Eina_Bool ewk_tile_unused_cache_tile_get(Ewk_Tile_Unused_Cache* tileUnusedCache, Ewk_Tile* tile)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(tileUnusedCache, false);
    EINA_SAFETY_ON_NULL_RETURN_VAL(tile, false);
#if ENABLE(TIZEN_TILE_BASECODE)
    EINA_SAFETY_ON_TRUE_RETURN_VAL((&tile->cache != tileUnusedCache->entries.list) && (!tile->cache.prev), EINA_FALSE);
    EINA_SAFETY_ON_TRUE_RETURN_VAL((&tile->cache != tileUnusedCache->entries.list->last) && (!tile->cache.next), EINA_FALSE);
#else
    Eina_List* foundEntry,* iterateEntry;

    void* item;
    foundEntry = 0;
#endif

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
    tileUnusedCache->entries.list = eina_inlist_remove(tileUnusedCache->entries.list, &tile->cache);
    tileUnusedCache->entries.count--;
#else
#if ENABLE(TIZEN_TILE_BASECODE)
    tileUnusedCache->entries.list = eina_inlist_remove(tileUnusedCache->entries.list, &tile->cache);
#else
    EINA_LIST_FOREACH(tileUnusedCache->entries.list, iterateEntry, item) {
        Ewk_Tile_Unused_Cache_Entry* entry = static_cast<Ewk_Tile_Unused_Cache_Entry*>(item);
        if (entry->tile == tile) {
            foundEntry = iterateEntry;
            break;
        }
    }
    if (!foundEntry) {
        ERR("tile %p not found in cache %p", tile, tileUnusedCache);
        return false;
    }

#endif
    tileUnusedCache->entries.count--;
    tileUnusedCache->memory.used -= ewk_tile_memory_size_get(tile);
#endif
#if !ENABLE(TIZEN_TILE_BASECODE)
    tileUnusedCache->entries.list = eina_list_remove_list(tileUnusedCache->entries.list, foundEntry);
    free(item);
#endif

    return true;
}

/**
 * Put tile into cache of unused tiles, adding it to the cache.
 *
 * This should be called when @c tile->visible is @c 0 and no objects are
 * using the tile anymore, making it available to be expired and have
 * its memory replaced.
 *
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
 * Note that if cache becomes full, one tile is chosen to be evicted
 * (dropped from the cache), in order to keep memory usage bellow the
 * specified limit. To choose the tile to be evicted all of them are
 * compared with the function tileUnusedCache->evict_cmp.cb(). If no comparing
 * function is provided, a LRU policy is used.
#else
 * Note that tiles are not automatically deleted if cache is full,
 * instead the cache will have more bytes used than maximum and one
 * can call ewk_tile_unused_cache_auto_flush() to free them. This is done
 * because usually we want a lazy operation for better performance.
#endif
 *
 * @param tileUnusedCache cache of unused tiles
 * @param tile tile to be added to cache.
 * @param tileFreeCb function used to free tiles.
 * @param data context to give back to @a tile_free_cb as first argument.
 *
 * @return #true on success, #false otherwise. If @c tile->visible
 *         is not #false, then it will return #false.
 *
 * @see ewk_tile_unused_cache_auto_flush()
 */
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
Eina_Bool ewk_tile_unused_cache_tile_put(Ewk_Tile_Unused_Cache* tileUnusedCache, Ewk_Tile* tile)
#else
Eina_Bool ewk_tile_unused_cache_tile_put(Ewk_Tile_Unused_Cache* tileUnusedCache, Ewk_Tile* tile, void (* tileFreeCb)(void* data, Ewk_Tile* tile), const void* data)
#endif
{
#if !ENABLE(TIZEN_TILE_BASECODE)
    Ewk_Tile_Unused_Cache_Entry* unusedCacheEntry;
#endif

    if (tile->visible) {
        ERR("tile=%p is not unused (visible=%d)", tile, tile->visible);
        return false;
    }

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
    tileUnusedCache->entries.list = eina_inlist_append(tileUnusedCache->entries.list, &tile->cache);
    tileUnusedCache->entries.count++;
#else
#if ENABLE(TIZEN_TILE_BASECODE)
    tileUnusedCache->entries.list = eina_inlist_append(tileUnusedCache->entries.list, &tile->cache);
#else
    unusedCacheEntry = static_cast<Ewk_Tile_Unused_Cache_Entry*>(malloc(sizeof(Ewk_Tile_Unused_Cache_Entry)));
    if (!unusedCacheEntry)
        return false;

    tileUnusedCache->entries.list = eina_list_append(tileUnusedCache->entries.list, unusedCacheEntry);
    if (eina_error_get()) {
        ERR("List allocation failed");
        return false;
    }

    unusedCacheEntry->tile = tile;
    unusedCacheEntry->weight = 0; /* calculated just before sort */
    unusedCacheEntry->tile_free.callback = tileFreeCb;
    unusedCacheEntry->tile_free.data = (void*)data;

#endif
    tileUnusedCache->entries.count++;
    tileUnusedCache->memory.used += ewk_tile_memory_size_get(tile);
#if ENABLE(TIZEN_TILE_BASECODE)
    if (tileUnusedCache->memory.used > tileUnusedCache->memory.max)
        ewk_tile_unused_cache_flush(tileUnusedCache, tileUnusedCache->memory.used - tileUnusedCache->memory.max);
#endif
#endif // END OF TIZEN_TILED_CACHE_NEWIMP
    return true;
}

#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
unsigned int ewk_tile_unused_cache_free_list_count(Ewk_Tile_Unused_Cache *tileUnusedCache)
{
    return eina_list_count(tileUnusedCache->freeList);
}

Eina_Bool ewk_tile_unused_cache_free_list_append(Ewk_Tile_Unused_Cache *tileUnusedCache, Ewk_Tile *tile)
{
    tileUnusedCache->freeList = eina_list_append(tileUnusedCache->freeList, tile);

    return true;
}

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
Ewk_Tile *_ewk_tile_unused_cache_free_list_tile_get(Ewk_Tile_Unused_Cache *tileUnusedCache)
{
    Ewk_Tile *tile = NULL;
    if (tileUnusedCache->freeList) {
        tile = (Ewk_Tile*)tileUnusedCache->freeList->data;
        tileUnusedCache->freeList = eina_list_remove_list(tileUnusedCache->freeList, tileUnusedCache->freeList);
        return tile;
    }
    return NULL;
}
#endif

Ewk_Tile *ewk_tile_unused_cache_free_list_pop(Ewk_Tile_Unused_Cache *tileUnusedCache)
{

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
    if (!tileUnusedCache->freeList) {
        if (ewk_tile_unused_cache_full(tileUnusedCache)) {
            ewk_tile_unused_cache_flush(tileUnusedCache, sizeof(Ewk_Tile));
            return _ewk_tile_unused_cache_free_list_tile_get(tileUnusedCache);
        }
        return NULL;
    }
    return _ewk_tile_unused_cache_free_list_tile_get(tileUnusedCache);
#else
    Ewk_Tile *tile = NULL;
    if (tileUnusedCache->freeList) {
        tile = tileUnusedCache->freeList->data;
        tileUnusedCache->freeList = eina_list_remove_list(tileUnusedCache->freeList, tileUnusedCache->freeList);
    }
    return tile;
#endif
}
#endif

#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
Evas *ewk_tile_unused_cache_get_evas(const Ewk_Tile_Unused_Cache *tileUnusedCache)
{
#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
    return tileUnusedCache->evas;
#else
    return NULL;
#endif
}
#endif

void ewk_tile_unused_cache_dbg(const Ewk_Tile_Unused_Cache* tileUnusedCache)
{
#if ENABLE(TIZEN_TILE_BASECODE)
    Eina_Inlist *itr;

    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);

    printf("Cache of unused tiles: entries: %zu/%zu, memory: %zu/%zu\n",
           tileUnusedCache->entries.count, tileUnusedCache->entries.allocated,
           tileUnusedCache->memory.used, tileUnusedCache->memory.max);

    for (itr = tileUnusedCache->entries.list; itr; itr = itr->next) {
        Ewk_Tile *tile = TUC_ENTRY_CONTAINER_GET(itr);
        printf(" [%3lu,%3lu + %dx%d @ %0.3f]%c\n",
               tile->col, tile->row, tile->width, tile->height, tile->zoom,
               tile->visible ? '*': ' ');
    }
#else
    void* item;
    Eina_List* list;
    int count = 0;
    printf("Cache of unused tiles: entries: %zu/%zu, memory: %zu/%zu\n",
           tileUnusedCache->entries.count, tileUnusedCache->entries.allocated,
           tileUnusedCache->memory.used, tileUnusedCache->memory.max);

    EINA_LIST_FOREACH(tileUnusedCache->entries.list, list, item) {
        const Ewk_Tile* tile = static_cast<Ewk_Tile_Unused_Cache_Entry*>(item)->tile;
        printf(" [%3lu,%3lu + %dx%d @ %0.3f]%c",
               tile->col, tile->row, tile->width, tile->height, tile->zoom,
               tile->visible ? '*' : ' ');

        if (!(count % 4))
            printf("\n");
    }
#endif

    printf("\n");
}

#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
/* Search Cache Manager and find a cache that is binded to given evas object */
static Ewk_Tile_Unused_Cache * _ewk_tile_unused_cache_manager_find_cache_by_evas(Evas *evas)
{
    Eina_List *l, *l_next;
    Ewk_Tile_Unused_Cache *c;
    EINA_SAFETY_ON_NULL_RETURN_VAL(evas, NULL);

    void* item;
    EINA_LIST_FOREACH_SAFE(_cache_manager.cacheList, l, l_next, item) {
        c = static_cast<Ewk_Tile_Unused_Cache*>(item);
        if (c->shareable && c->evas == evas)
            return c;
    }
    return NULL;
}

static void _ewk_tile_unused_cache_manger_reset_max_cache_size()
{
    Eina_List *l, *l_next;
    Ewk_Tile_Unused_Cache *c;

    void* item;
    _cache_manager.maxCacheSize = 0;
    EINA_LIST_FOREACH_SAFE(_cache_manager.cacheList, l, l_next, item) {
        c = static_cast<Ewk_Tile_Unused_Cache*>(item);
        if (_cache_manager.maxCacheSize < c->memory.max)
            _cache_manager.maxCacheSize = c->memory.max;
    }
}

static void _ewk_tile_unused_cache_manager_add_cache(Ewk_Tile_Unused_Cache *tileUnusedCache, Evas *evas, Eina_Bool reuse)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);
    EINA_SAFETY_ON_NULL_RETURN(evas);

    tileUnusedCache->evas = evas;
    tileUnusedCache->shareable = reuse;

    /* add it to the store for future reuse */
    _cache_manager.cacheList = eina_list_append(_cache_manager.cacheList, tileUnusedCache);

    if (_cache_manager.maxCacheSize < tileUnusedCache->memory.max)
        _ewk_tile_unused_cache_manger_reset_max_cache_size();
}

/* Remove given cache form Cache Manager */
static void _ewk_tile_unused_cache_manager_remove_cache(Ewk_Tile_Unused_Cache *tileUnusedCache)
{
    EINA_SAFETY_ON_NULL_RETURN(tileUnusedCache);
    _cache_manager.cacheList = eina_list_remove(_cache_manager.cacheList, tileUnusedCache);

    if (_cache_manager.maxCacheSize == tileUnusedCache->memory.max)
        _ewk_tile_unused_cache_manger_reset_max_cache_size();
}

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
/* This function is called when a cache allocated a new memory.
 * It is also try to find out if we are beyond maximum allocation lever if yes it is try to
 * free some memory in other currently not used caches */
static void _ewk_tile_unused_cache_manager_allocated_memory(Ewk_Tile_Unused_Cache *tileUnusedCache, Ewk_Tile_Matrix *matrix, size_t delta)
{
    _cache_manager.memoryUsed += delta;

    unsigned long view_rows, view_cols;
    ewk_tile_matrix_view_size_get(matrix, &view_cols, &view_rows);
    int other_cache_list_count = eina_list_count(_cache_manager.cacheList) - 1; // "-1" means excepts current tileUnusedCache
    size_t viewport_memory_size = view_rows * view_cols * delta;
    size_t adaptive_max_memory = _cache_manager.maxCacheSize - (other_cache_list_count * viewport_memory_size) + delta;

    if (_cache_manager.memoryUsed <= adaptive_max_memory)
        return;

    if (other_cache_list_count > 0) {
        int sizeToFlush, i;
        Eina_List *l, *l_next;
        Ewk_Tile_Unused_Cache *c;
        const float free_factor = 0.25f;

        for (i = 1; i <= 4; ++i) {
            /* try to flush each buffer */
            void* item;
            EINA_LIST_FOREACH_SAFE(_cache_manager.cacheList, l, l_next, item) {
                c = static_cast<Ewk_Tile_Unused_Cache*>(item);
                if (tileUnusedCache != c) {
                    size_t used_memory = ewk_tile_unused_cache_used_get(c);
                    if (used_memory > viewport_memory_size) {
                        sizeToFlush = i * free_factor * (used_memory - viewport_memory_size);
                        if (sizeToFlush > 0)
                            ewk_tile_unused_cache_clear_amount(c, sizeToFlush);
                    }
                }
            }

            if (_cache_manager.memoryUsed <= adaptive_max_memory)
                return;
        }
    }
}
#endif
static void _ewk_tile_unused_cache_manager_free_memory(Ewk_Tile_Unused_Cache *tileUnusedCache, size_t delta)
{
    _cache_manager.memoryUsed -= delta;
}
#endif
