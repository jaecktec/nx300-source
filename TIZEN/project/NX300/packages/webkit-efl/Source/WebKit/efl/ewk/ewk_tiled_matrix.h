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

#ifndef ewk_tiled_matrix_h
#define ewk_tiled_matrix_h

#include "ewk_tiled_backing_store.h"
#include <Evas.h>

/* matrix of tiles */
#if ENABLE(TIZEN_TILE_MATRIX_LIST)
#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
Ewk_Tile_Matrix *ewk_tile_matrix_new(Ewk_Tile_Unused_Cache *tuc, unsigned long cols, unsigned long rows, float current_zoom, Evas_Colorspace cspace, unsigned long view_cols, unsigned long view_rows, void (*render_cb)(void *data, Ewk_Tile *t, const Eina_Rectangle *update), const void *render_data, float (*evict_weight_cb)(const void *data, Ewk_Tile *t), const void *evict_weight_data /*#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)*/, Evas *evas/*#endif*/);
#else
Ewk_Tile_Matrix *ewk_tile_matrix_new(Ewk_Tile_Unused_Cache *tuc, unsigned long cols, unsigned long rows, float current_zoom, Evas_Colorspace cspace, unsigned long view_cols, unsigned long view_rows, void (*render_cb)(void *data, Ewk_Tile *t, const Eina_Rectangle *update), const void *render_data, unsigned int (*evict_weight_cb)(const void *data, Ewk_Tile *t), const void *evict_weight_data /*#if ENABLE(TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT)*/, Evas *evas/*#endif*/);
#endif
#else
Ewk_Tile_Matrix* ewk_tile_matrix_new(Ewk_Tile_Unused_Cache* tileUnusedCache, unsigned long columns, unsigned long rows, float zoomLevel, Evas_Colorspace colorSpace, void (*render_callback)(void* data, Ewk_Tile* tile, const Eina_Rectangle* update), const void* renderData);
#endif
#if ENABLE(TIZEN_FIX_CREATE_DUPLICATE_MATRIX)
void ewk_tile_matrix_entry_new(Ewk_Tile_Matrix* tileMatrix, float zoom);
void ewk_tile_matrix_current_size_get(Ewk_Tile_Matrix* tileMatrix, unsigned long* rows, unsigned long* columns);
void ewk_tile_matrix_current_size_set(Ewk_Tile_Matrix* tileMatrix, unsigned long rows, unsigned long columns);
#endif
void ewk_tile_matrix_free(Ewk_Tile_Matrix* tm);
void ewk_tile_matrix_resize(Ewk_Tile_Matrix *tm, unsigned long cols, unsigned long rows);
#if ENABLE(TIZEN_FIX_CREATE_DUPLICATE_MATRIX)
bool ewk_tile_matrix_zoom_level_set(Ewk_Tile_Matrix* tileMatrix, float zoom);
#else
void ewk_tile_matrix_zoom_level_set(Ewk_Tile_Matrix* tileMatrix, float zoom);
#endif
void ewk_tile_matrix_invalidate(Ewk_Tile_Matrix* tileMatrix);

Ewk_Tile_Unused_Cache* ewk_tile_matrix_unused_cache_get(const Ewk_Tile_Matrix* tm);

Ewk_Tile* ewk_tile_matrix_tile_exact_get(Ewk_Tile_Matrix* tm, unsigned long col, unsigned long row, float zoom);
Eina_Bool ewk_tile_matrix_tile_exact_exists(Ewk_Tile_Matrix* tm, unsigned long col, unsigned long row, float zoom);
#if ENABLE(TIZEN_PRE_RENDER_TILES_CREATED_AFTER_SCROLL)
Eina_Bool ewk_tile_matrix_tile_is_pre_renderable(Ewk_Tile_Matrix* tm, unsigned long col, unsigned long row, float zoom);
#endif
Ewk_Tile* ewk_tile_matrix_tile_nearest_get(Ewk_Tile_Matrix* tm, unsigned long col, unsigned long row, float zoom);
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
Ewk_Tile* ewk_tile_matrix_tile_new(Ewk_Tile_Matrix* tm, Evas* evas, unsigned long col, unsigned long row, float zoom, Eina_Bool enable_scale);
#else
Ewk_Tile* ewk_tile_matrix_tile_new(Ewk_Tile_Matrix* tm, Evas* evas, unsigned long col, unsigned long row, float zoom);
#endif
Eina_Bool ewk_tile_matrix_tile_put(Ewk_Tile_Matrix* tm, Ewk_Tile* t, double last_used);

#if ENABLE(TIZEN_SELECTIVE_RENDERING)
Eina_Bool ewk_tile_matrix_selective_rendering_updates_process(Ewk_Tile_Matrix* tm);
#endif

#if ENABLE(TIZEN_VIEWPORT_FAST_RENDERING)
void ewk_tile_matrix_viewport_updates_process(Ewk_Tile_Matrix* tm);
#endif

Eina_Bool ewk_tile_matrix_tile_update(Ewk_Tile_Matrix* tm, unsigned long col, unsigned long row, const Eina_Rectangle* update);
Eina_Bool ewk_tile_matrix_tile_update_full(Ewk_Tile_Matrix* tm, unsigned long col, unsigned long row);
void ewk_tile_matrix_tile_updates_clear(Ewk_Tile_Matrix* tm, Ewk_Tile* t);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
Eina_Bool ewk_tile_matrix_update(Ewk_Tile_Matrix* tm, const Eina_Rectangle* update, float zoom, Eina_Bool enable_scale);
#else
Eina_Bool ewk_tile_matrix_update(Ewk_Tile_Matrix* tm, const Eina_Rectangle* update, float zoom);
#endif

void ewk_tile_matrix_updates_process(Ewk_Tile_Matrix *tm);

#if ENABLE(TIZEN_PRE_RENDERING_ADVANCE)
float ewk_tile_matrix_tile_weight(Ewk_Tile_Matrix *tm, Ewk_Tile *t);
#else
int ewk_tile_matrix_tile_weight(Ewk_Tile_Matrix *tm, Ewk_Tile *t);
#endif

#if ENABLE(TIZEN_TILED_CACHE_NEWIMP)
void ewk_tile_matrix_view_size_set(Ewk_Tile_Matrix *tm, unsigned long view_cols, unsigned long view_rows);
void ewk_tile_matrix_view_size_get(Ewk_Tile_Matrix *tm, unsigned long *view_cols, unsigned long *view_rows);
#endif
void ewk_tile_matrix_updates_clear(Ewk_Tile_Matrix* tm);
void ewk_tile_matrix_freeze(Ewk_Tile_Matrix* tm);
void ewk_tile_matrix_thaw(Ewk_Tile_Matrix* tm);

// remove me!
void ewk_tile_matrix_dbg(const Ewk_Tile_Matrix* tm);
void ewk_tile_unused_cache_dbg(const Ewk_Tile_Unused_Cache* tuc);
void ewk_tile_accounting_dbg();

#endif // ewk_tiled_matrix_h

