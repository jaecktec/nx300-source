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
#include "ewk_util.h"

#include <Evas.h>
#include <cairo.h>
#include <eina_safety_checks.h>

#if OS(TIZEN)
#include <Ecore_Evas.h>
#include <Ecore_X.h>
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#endif

/**
 * Converts an image from cairo_surface to the Evas_Object.
 *
 * @param canvas display canvas
 * @param surface cairo representation of an image
 * @return converted cairo_surface object to the Evas_Object
 */
Evas_Object* ewk_util_image_from_cairo_surface_add(Evas* canvas, cairo_surface_t* surface)
{
#if USE(CAIRO)
    cairo_status_t status;
    cairo_surface_type_t type;
    cairo_format_t format;
    int w, h, stride;
    Evas_Object* image;
    const void* src;
    void* dst;

    EINA_SAFETY_ON_NULL_RETURN_VAL(canvas, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(surface, 0);

    status = cairo_surface_status(surface);
    if (status != CAIRO_STATUS_SUCCESS)
        return 0;

    type = cairo_surface_get_type(surface);
    if (type != CAIRO_SURFACE_TYPE_IMAGE)
        return 0;

    format = cairo_image_surface_get_format(surface);
    if (format != CAIRO_FORMAT_ARGB32 && format != CAIRO_FORMAT_RGB24)
        return 0;

    w = cairo_image_surface_get_width(surface);
    h = cairo_image_surface_get_height(surface);
    stride = cairo_image_surface_get_stride(surface);
    if (w <= 0 || h <= 0 || stride <= 0)
        return 0;

    src = cairo_image_surface_get_data(surface);
    if (!src)
        return 0;

    image = evas_object_image_filled_add(canvas);
    if (!image)
        return 0;

    evas_object_image_colorspace_set(image, EVAS_COLORSPACE_ARGB8888);
    evas_object_image_size_set(image, w, h);
    evas_object_image_alpha_set(image, format == CAIRO_FORMAT_ARGB32);

    if (evas_object_image_stride_get(image) != stride) {
        evas_object_del(image);
        return 0;
    }

    dst = evas_object_image_data_get(image, EINA_TRUE);
    memcpy(dst, src, h * stride);
    evas_object_image_data_set(image, dst);

    evas_object_resize(image, w, h); // helpful but not really required

    return image;
#else
    return 0;
#endif
}

/** reference from htsd://hosted.zeh.com.br/tweener/docs/en-us/misc/transitions.html
 * Easing equation function for a cubic (t^3) easing in/out: acceleration until halfway, then deceleration
 * @param                t   Number                Current time (in frames or seconds)
 * @param                b   Number                Starting value
 * @param                c   Number                Change needed in value
 * @param                d   Number                Expected easing duration (in frames or seconds)
 * @param                k1  Number                first sustain value
 * @param                k2  Number                second sustain value
 * @return                   Number                The correct value
 public static function easeInOutCubic (t:Number, b:Number, c:Number, d:Number, p_params:Object):Number {
 if ((t/=d/2) < 1) return c/2*t*t*t + b;
 return c/2*((t-=2)*t*t + 2) + b;
 }
 */
float ewk_util_velocity_easeinoutcubic(int duration, int index)
{
    // If index is bigger than duration,
    // it is error case. so we return 0.0f.
    if (index > duration)
        return 0;

    // Time is reversed value of index.
    float time = duration - index;
    const float constant = 1.0;
    float velocity;

    // Get velocity.
    if ((time /= (duration / 2.0)) < 1) {
        velocity = (constant / 2.0) * time * time * time;
    } else {
        time -= 2;
        velocity = (constant / 2.0) * (time * time * time + 2);
    }

    return velocity;
}

// This function references from elementary's cbhm_helper.c
int ewk_util_number_of_clipboard_items_get(Evas_Object* object)
{
#if OS(TIZEN)
    // 1. Get CBHM Ecore_X_Window.
    Ecore_X_Window cbhmXWindow = 0;
    Ecore_X_Atom xAtom;
    unsigned char* data = 0;
    int numberOfWindow = 0;

    xAtom = ecore_x_atom_get("CBHM_XWIN");
    if (!xAtom)
        return 0;
    int result = ecore_x_window_prop_property_get(0, xAtom, XA_WINDOW, 0, &data, &numberOfWindow);
    if (result && numberOfWindow)
        memcpy(&cbhmXWindow, data, sizeof(Ecore_X_Window));
    if (data)
        free(data);
    if (!cbhmXWindow)
        return 0;

    // 2. Send Message to get number of clipboard items.
    xAtom = ecore_x_atom_get("CBHM_MSG");
    if (!xAtom)
        return 0;
    Ecore_X_Window xWindow = ecore_evas_software_x11_window_get(ecore_evas_ecore_evas_get(evas_object_evas_get(object)));
    Display* display = static_cast<Display*>(ecore_x_display_get());
    XClientMessageEvent messageEvent;
    memset(&messageEvent, 0, sizeof(messageEvent));
    messageEvent.type = ClientMessage;
    messageEvent.display = display;
    messageEvent.window = xWindow;
    messageEvent.message_type = xAtom;
    messageEvent.format = 8;
    snprintf(messageEvent.data.b, 20, "%s", "get count");
    XSendEvent(display, cbhmXWindow, False, NoEventMask, reinterpret_cast<XEvent*>(&messageEvent));
    ecore_x_sync();

    // 3. Get number of clipboard items.
    xAtom = ecore_x_atom_get("CBHM_cCOUNT");
    if (!xAtom)
        return 0;
    int format;
    long unsigned int numberOfItems = 0;
    long unsigned int bytes = 0;
    unsigned char* dataInFormat = 0;
    Ecore_X_Atom type;
    result = XGetWindowProperty(display, xWindow, xAtom, 0, LONG_MAX, False, ecore_x_window_prop_any_type(),
                                reinterpret_cast<Atom*>(&type), &format, &numberOfItems, &bytes, &dataInFormat);
    if (result != Success)
        return 0;
    if (!numberOfItems) {
        XFree(dataInFormat);
        return 0;
    }
    if (!(data = static_cast<unsigned char*>(malloc(numberOfItems * format / 8)))) {
        XFree(dataInFormat);
        return 0;
    }

    unsigned int i;
    switch (format) {
    case 8:
        for (i = 0; i < numberOfItems; i++)
            (data)[i] = dataInFormat[i];
        break;
    case 16:
        for (i = 0; i < numberOfItems; i++)
            (reinterpret_cast<unsigned short*>(data))[i] = (reinterpret_cast<unsigned short*>(dataInFormat))[i];
        break;
    case 32:
        for (i = 0; i < numberOfItems; i++)
            (reinterpret_cast<unsigned int*>(data))[i] = (reinterpret_cast<unsigned long*>(dataInFormat))[i];
        break;
    }
    XFree(dataInFormat);

    if (data) {
        char count = atoi(reinterpret_cast<const char*>(data));
        free(data);
        return count;
    }

    return 0;
#else
    return 0;
#endif
}
