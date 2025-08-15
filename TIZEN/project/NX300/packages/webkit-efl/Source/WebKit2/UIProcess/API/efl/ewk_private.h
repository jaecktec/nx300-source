/*
 * Copyright (C) 2012 Samsung Electronics
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public License
 * along with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 *
 */

#ifndef ewk_private_h
#define ewk_private_h

#include <Evas.h>
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
#include <Ecore_Evas.h>
#endif
#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
#include "Pasteboard.h"
#include "PlatformString.h"
#endif

namespace WebCore {
class IntRect;
class IntSize;
}

void ewk_view_display(Evas_Object* ewkView, const WebCore::IntRect& rect);
void ewk_view_image_data_set(Evas_Object* ewkView, void* imageData, const WebCore::IntSize& size);

void ewk_view_form_navigation_update(Evas_Object* ewkView, int count, int position);
void ewk_view_form_navigation_move(Evas_Object* ewkView, int newPosition);
void ewk_view_input_method_state_changed(Evas_Object* ewkView, int state);
Evas_Object* ewk_view_image_get(Evas_Object* ewkView);
void ewk_view_picker_content_set(Evas_Object* ewkView, Evas_Object* content);
void ewk_view_focused_node_adjust(Evas_Object* object);
void ewk_view_enable_gesture_set(Evas_Object* ewkView, bool enable);

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
void ewk_view_gl_tiled_image_set(Evas_Object* ewkView, int pixmapId, int width, int hieght);
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
bool ewk_view_image_native_surface_set(Evas_Object* ewkView, Evas_Native_Surface* nativeSurface);
void ewk_view_mark_for_sync(Evas_Object* ewkView);
#endif

#if !ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP) || ENABLE(TIZEN_WEBKIT2_TILED_AC)
void ewk_view_gl_tiled_callback_post_render_set(Evas_Object* ewkView);
void ewk_view_gl_tiled_callback_post_render_set_free(Evas_Object* ewkView);
#endif
#endif

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
void ewk_view_write_data_to_clipboard_with_type(Evas_Object* ewkView, const WTF::String& data, WebCore::Pasteboard::PasteboardDataType type);
void ewk_view_paste_with_clipboard(Evas_Object* ewkView);
#endif

#endif // ewk_private_h
