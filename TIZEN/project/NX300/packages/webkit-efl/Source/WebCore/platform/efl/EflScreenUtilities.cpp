/*
 * Copyright (C) 2011 Samsung Electronics
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "config.h"
#include "EflScreenUtilities.h"

#ifdef HAVE_ECORE_X
#include <Ecore_X.h>
#endif

namespace WebCore {

int getDPI()
{
#ifdef HAVE_ECORE_X
    return ecore_x_dpi_get();
#else
    return 160;
#endif
}

#if ENABLE(TIZEN_SUPPORT_VIEWPORT)

static const int lowDefaultMobileDPI = 120;
static const int mediumDefaultMobileDPI = 160;
static const int highDefaultMobileDPI = 240;
static const int extrahighDefaultMobileDPI = 320;

static const float largeHandsetMinimumScreenWidthInInch = 2;
static const float smallTabletMinimumScreenWidthInInch = 3;
static const float largeTabletMinimumScreenWidthInInch = 5;

IntSize getDefaultScreenResolution()
{
    int width = 0;
    int height = 0;
#ifdef HAVE_ECORE_X
    ecore_x_screen_size_get(ecore_x_default_screen_get(), &width, &height);
#endif
    return IntSize(width, height);
}

int getMobileDPI()
{
    IntSize resolution = getDefaultScreenResolution();
    if (resolution.isEmpty())
        return mediumDefaultMobileDPI;

    int screenDPI = getDPI();

    if (screenDPI >= extrahighDefaultMobileDPI)
        return extrahighDefaultMobileDPI;

    if (screenDPI <= lowDefaultMobileDPI)
        return lowDefaultMobileDPI;

    float screenWidthInInch = static_cast<float>(resolution.width()) / screenDPI;

    if ((screenWidthInInch >= largeHandsetMinimumScreenWidthInInch && screenWidthInInch < smallTabletMinimumScreenWidthInInch)
        || screenWidthInInch >= largeTabletMinimumScreenWidthInInch) {
        // for large screen handsets (2.0 <= screenWidthInInch < 3.0),
        // for large screen tablet (5.0 <= screenWidthInInch),
        // raise up dpi value to display more contents
        if (screenDPI > highDefaultMobileDPI)
            return extrahighDefaultMobileDPI;
        if (screenDPI > mediumDefaultMobileDPI)
            return highDefaultMobileDPI;
        return mediumDefaultMobileDPI;
    }

    // for small screen handsets (0 <= screenWidthInInch < 2.0),
    // for small screen tablet (3.0 <= screenWidthInInch < 4.0),
    // raise down dpi value to display less contents largely
    if (screenDPI >= highDefaultMobileDPI)
        return highDefaultMobileDPI;
    if (screenDPI >= mediumDefaultMobileDPI)
        return mediumDefaultMobileDPI;
    return lowDefaultMobileDPI;
}
#endif

} // namespace WebCore
