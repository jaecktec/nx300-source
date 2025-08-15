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

#ifndef ewk_recording_surface_set_h
#define ewk_recording_surface_set_h

#ifdef __cplusplus
extern "C" {
#endif

#include <Evas.h>
#include <cairo.h>

typedef struct _Recording_Surface_Set Recording_Surface_Set;

struct _Recording_Surface_Set {
    cairo_t * cr;
    cairo_surface_t * surface;
};

typedef enum {
    RECORDING_SURFACE_SET_ENABLE_CHECK,
    RECORDING_SURFACE_SET_LOAD_FINISHED_CHECK,
    RECORDING_SURFACE_SET_RECORDING_STATE_CHECK,
    RECORDING_SURFACE_SET_SCROLL_CHECK
}recording_surface_set_status_check;

typedef enum {
    RECORDING_SURFACE_SET_STATE_INIT,
    RECORDING_SURFACE_SET_STATE_COMPLETE
}recording_surface_set_state;

Eina_List *ewk_recording_surface_set_free(Eina_List *recording_surface_set_list);
Eina_List *ewk_recording_surface_set_base_record(Eina_List *recording_surface_set_list, Evas_Object *view, float zoom);
Eina_Bool ewk_recording_surface_set_tiled_replay(Eina_List *recording_surface_set_list, cairo_t *cr, const Eina_Rectangle *area);
void ewk_recording_surface_set_single_replay(Eina_List *recording_surface_set_list, cairo_t *cr, const Eina_Rectangle *area);

#ifdef __cplusplus
}
#endif
#endif // ewk_recording_surface_set_h
