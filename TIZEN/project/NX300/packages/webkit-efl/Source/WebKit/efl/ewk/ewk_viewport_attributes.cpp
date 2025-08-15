/*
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
#include "ewk_private.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "ViewportArguments.h"

#define WVGA_WIDTH 480
#define WSVGA_WIDTH 1024
#define WXGA_WIDTH 1280

#define WVGA_DEVICE_TARGET_DENSITY 170
#define WVGA_WIDTH_LIMIT 320

WebCore::ViewportAttributes ewk_viewport_attributes_optimize(WebCore::ViewportAttributes attributes, int device_resolution_width, int device_resolution_height, float device_width, float device_height)
{
    switch (device_resolution_width) {
         case WVGA_WIDTH:
         {
             // FIXME: Mobile websites are usually optimized for IPhone. Thus, if calculated viewport's width
             // is less than 320, layout can be broken. If calculated viewport width is less than 320, this patch
             // increases the dpi ratio in order to expand width.
             if (attributes.layoutSize.width() < WVGA_WIDTH_LIMIT) {
                 // Restore original size and scale.
                 attributes.layoutSize.setWidth((int)(attributes.layoutSize.width() * attributes.devicePixelRatio));
                 attributes.layoutSize.setHeight((int)(attributes.layoutSize.height() * attributes.devicePixelRatio));
                 attributes.initialScale /= attributes.devicePixelRatio;
                 attributes.minimumScale /= attributes.devicePixelRatio;
                 attributes.maximumScale /= attributes.devicePixelRatio;
                 float deviceDPI = attributes.devicePixelRatio * 160;

                 // Adjust new DPI value.
                 attributes.devicePixelRatio = deviceDPI / WVGA_DEVICE_TARGET_DENSITY;
                 attributes.layoutSize.setWidth((int)(attributes.layoutSize.width() / attributes.devicePixelRatio));
                 attributes.layoutSize.setHeight((int)(attributes.layoutSize.height() / attributes.devicePixelRatio));
                 attributes.initialScale *= attributes.devicePixelRatio;
                 attributes.minimumScale *= attributes.devicePixelRatio;
                 attributes.maximumScale *= attributes.devicePixelRatio;
             }
         }
         break;
         case WSVGA_WIDTH:
         break;
         case WXGA_WIDTH:
         break;
         default:
         break;
    }

    return attributes;
}

#ifdef __cplusplus
}
#endif
