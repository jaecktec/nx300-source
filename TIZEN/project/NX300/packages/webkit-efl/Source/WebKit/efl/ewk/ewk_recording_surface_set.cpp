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
#include "ewk_recording_surface_set.h"

#include "NotImplemented.h"
#include "ewk_tiled_backing_store.h"
#include <EWebKit.h>
#include <Evas.h>
#include <cairo.h>
#include <math.h>

#if ENABLE(TIZEN_RECORDING_SURFACE)
Eina_List *ewk_recording_surface_set_free(Eina_List *recording_surface_set_list)
{
    Eina_List *list;
    Recording_Surface_Set *recording_surface_set;
    unsigned int cnt = eina_list_count(recording_surface_set_list);

    if (!cnt)
        return 0;

    list = eina_list_nth_list(recording_surface_set_list, 0);
    recording_surface_set = (Recording_Surface_Set *)eina_list_data_get(list);

    cairo_surface_destroy(recording_surface_set->surface);
    cairo_destroy(recording_surface_set->cr);

    recording_surface_set_list = eina_list_remove_list(recording_surface_set_list, list);
    eina_list_free(recording_surface_set_list);

    return 0;
}

Eina_List *ewk_recording_surface_set_base_record(Eina_List *recording_surface_set_list, Evas_Object *view, float zoom)
{
    Evas_Coord cw, ch;
    Evas_Object *frame = ewk_view_frame_main_get(view);
    ewk_frame_contents_size_get(frame, & cw, & ch);

    Recording_Surface_Set *recording_surface_set = (Recording_Surface_Set *)malloc(sizeof(Recording_Surface_Set));

    zoom = ROUNDED_ZOOM(DEFAULT_TILE_W, zoom);

    /* create recording surface */
    cairo_surface_t *record_surface;
    cairo_t *record_cr;
    cairo_rectangle_t extents = {0, 0, ceil(cw*zoom), ceil(ch*zoom)};

    record_surface = cairo_recording_surface_create(CAIRO_CONTENT_COLOR_ALPHA, &extents);
    record_cr = cairo_create(record_surface);

    cairo_status_t status = cairo_status(record_cr);

    if (status != CAIRO_STATUS_SUCCESS) {
        printf("failed to create cairo: %s", cairo_status_to_string(status));
        cairo_surface_destroy(record_surface);
        return 0;
    }

    Eina_Rectangle rect = {0, 0, cw, ch};
    cairo_scale(record_cr, zoom, zoom);
    cairo_translate(record_cr, 0, 0);

    /* recording */
    ewk_view_screenshot_contents(view, record_cr, &rect);

    recording_surface_set->cr = record_cr;
    recording_surface_set->surface = record_surface;

    return eina_list_append(recording_surface_set_list, recording_surface_set);
}

Eina_Bool ewk_recording_surface_set_tiled_replay(Eina_List *recording_surface_set_list, cairo_t *cr, const Eina_Rectangle *area)
{
    Recording_Surface_Set *recording_surface_set;

    if (!recording_surface_set_list)
        return EINA_FALSE;

    recording_surface_set = (Recording_Surface_Set *)eina_list_nth(recording_surface_set_list, 0); /* get the base recording surface */

    cairo_save(cr);
    cairo_set_operator(cr, CAIRO_OPERATOR_SOURCE);
    cairo_translate(cr, (double)(-area->x), (double)(-area->y));
    cairo_rectangle(cr, area->x, area->y, area->w, area->h);
    cairo_clip(cr);

    cairo_set_source_surface(cr, recording_surface_set->surface, 0, 0);
    cairo_paint(cr);
    cairo_restore(cr);

    return EINA_TRUE;
}

void ewk_recording_surface_set_single_replay(Eina_List *recording_surface_set_list, cairo_t *cr, const Eina_Rectangle *area)
{
    notImplemented();
}
#endif
