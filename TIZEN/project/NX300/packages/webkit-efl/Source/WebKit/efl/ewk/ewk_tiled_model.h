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

#ifndef ewk_tiled_model_h
#define ewk_tiled_model_h

#include "ewk_tiled_backing_store.h"

#include <Evas.h>

/* model */
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
void ewk_tile_init(Ewk_Tile* t, float zoom, Evas_Colorspace cspace, Eina_Bool enable_scale, Ewk_Tile_Matrix* matrix, void (*free_cb)(void* data, Ewk_Tile* t), void* free_data);
Ewk_Tile* ewk_tile_new(Evas* evas, Evas_Coord w, Evas_Coord h, float zoom, Evas_Colorspace cspace, Eina_Bool enable_scale, Ewk_Tile_Matrix* matrix, void (*free_cb)(void* data, Ewk_Tile* t), void* free_data);
void ewk_tile_clear(Ewk_Tile* t);
#else
Ewk_Tile* ewk_tile_new(Evas* evas, Evas_Coord w, Evas_Coord h, float zoom, Evas_Colorspace cspace);
#endif
#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
void ewk_tile_free(Ewk_Tile* t, Ewk_Tile_Unused_Cache* tuc);
#else
void ewk_tile_free(Ewk_Tile* t);
#endif
void ewk_tile_unused_cache_clear(Ewk_Tile_Unused_Cache* tuc);
#if ENABLE(TIZEN_CLEAN_AFTER_RELAYOUT_FIX)
void ewk_tile_unused_cache_reset(Ewk_Tile_Unused_Cache* tuc);
#endif
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
void ewk_tile_empty_clear(Ewk_Tile* t);
#endif
void ewk_tile_show(Ewk_Tile* t);
void ewk_tile_hide(Ewk_Tile* t);
size_t ewk_tile_memory_size_get(const Ewk_Tile* t);
Eina_Bool ewk_tile_visible_get(Ewk_Tile* t);
void ewk_tile_update_full(Ewk_Tile* t);
void ewk_tile_update_area(Ewk_Tile* t, const Eina_Rectangle* r);
void ewk_tile_updates_process(Ewk_Tile* t, void (*cb)(void* data, Ewk_Tile* t, const Eina_Rectangle* update), const void* data);
#if ENABLE(TIZEN_VIEWPORT_FAST_RENDERING)
void ewk_tile_viewport_updates_process(Ewk_Tile* t, void (*cb)(void* data, Ewk_Tile* t, const Eina_Rectangle* update), const void* data);
#endif
void ewk_tile_updates_clear(Ewk_Tile* t);
#if ENABLE(TIZEN_TILE_ADD_PAINTED_STATE)
Eina_Bool ewk_tile_state_painted_get(Ewk_Tile *t);
void ewk_tile_state_painted_set(Ewk_Tile *t, Eina_Bool value);
#endif

/* cache of unused tiles */
#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)
Ewk_Tile_Unused_Cache* ewk_tile_unused_cache_new(/*#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)*/Evas *evas, Eina_Bool reuse, /*#endif*/ size_t max);
#else
Ewk_Tile_Unused_Cache* ewk_tile_unused_cache_new(size_t max);
#endif
void ewk_tile_unused_cache_lock_area(Ewk_Tile_Unused_Cache* tuc, Evas_Coord x, Evas_Coord y, Evas_Coord w, Evas_Coord h, float zoom);
void ewk_tile_unused_cache_unlock_area(Ewk_Tile_Unused_Cache* tuc);
Ewk_Tile_Unused_Cache* ewk_tile_unused_cache_ref(Ewk_Tile_Unused_Cache* tuc);
void ewk_tile_unused_cache_unref(Ewk_Tile_Unused_Cache* tuc);

void ewk_tile_unused_cache_dirty(Ewk_Tile_Unused_Cache* tuc);

void ewk_tile_unused_cache_freeze(Ewk_Tile_Unused_Cache* tuc);
void ewk_tile_unused_cache_thaw(Ewk_Tile_Unused_Cache* tuc);

Eina_Bool ewk_tile_unused_cache_tile_get(Ewk_Tile_Unused_Cache* tuc, Ewk_Tile* t);
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
Eina_Bool ewk_tile_unused_cache_tile_put(Ewk_Tile_Unused_Cache* tuc, Ewk_Tile* t);
#else
Eina_Bool ewk_tile_unused_cache_tile_put(Ewk_Tile_Unused_Cache* tuc, Ewk_Tile* t, void (* tile_free_cb)(void* data, Ewk_Tile* t), const void* data);
#endif
/*#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)*/
size_t ewk_tile_unused_cache_clear_amount(Ewk_Tile_Unused_Cache* tuc, size_t size);
Eina_Bool ewk_tile_unused_cache_full(const Ewk_Tile_Unused_Cache* tuc);
/*#endif*/

/*#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)*/
Evas* ewk_tile_unused_cache_get_evas(const Ewk_Tile_Unused_Cache* tuc);
/*#endif*/

#if ENABLE(TIZEN_TILE_CACHE_REFACTORING)
void ewk_tile_unused_cache_tile_flush_bytes(Ewk_Tile_Unused_Cache *tuc, int bytes);
#else
unsigned int ewk_tile_unused_cache_free_list_count(Ewk_Tile_Unused_Cache *tuc);
#endif
#if ENABLE(TIZEN_TILE_REUSE_ALREADY_CREATED)
Eina_Bool ewk_tile_unused_cache_free_list_append(Ewk_Tile_Unused_Cache *tuc, Ewk_Tile *t);
Ewk_Tile *ewk_tile_unused_cache_free_list_pop(Ewk_Tile_Unused_Cache *tuc);
#endif

#endif // ewk_tiled_model_h

