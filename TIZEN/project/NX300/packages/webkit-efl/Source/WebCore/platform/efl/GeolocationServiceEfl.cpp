/*
 * Copyright (C) 2008 Holger Hans Peter Freyther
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
 */

#include "config.h"
#include "GeolocationServiceEfl.h"

// Pushed by samsung
#if ENABLE(GEOLOCATION)
#if ENABLE(TIZEN_LOG)
#include "Logging.h"
#endif
#include "NotImplemented.h"
#include "PositionOptions.h"

#include <stdio.h>
#include <wtf/text/CString.h>

namespace WebCore {

#if !ENABLE(CLIENT_BASED_GEOLOCATION)
GeolocationService::FactoryFunction* GeolocationService::s_factoryFunction = &GeolocationServiceEfl::create;
#endif

PassOwnPtr<GeolocationService> GeolocationServiceEfl::create(GeolocationServiceClient* client)
{
    return adoptPtr(new GeolocationServiceEfl(client));
}

GeolocationServiceEfl::GeolocationServiceEfl(GeolocationServiceClient* client)
    : GeolocationService(client)
    , m_latitude(0.0)
    , m_longitude(0.0)
    , m_altitude(0.0)
    , m_altitudeAccuracy(0.0)
    , m_timestamp(0)
{
    m_location = 0;
}

GeolocationServiceEfl::~GeolocationServiceEfl()
{
}

bool GeolocationServiceEfl::startUpdating(PositionOptions* options)
{
#if ENABLE(TIZEN_LOG)
    LOG(Geolocation, "[Geolocation] GeolocationServiceEfl startUpdating()\n");
#endif
    gint ret;
    ret = location_init();
    if (ret != LOCATION_ERROR_NONE) {
        LOG_ERROR("location_init failed\n");
        LOG_ERROR("========================================================================= \n");
        LOG_ERROR("Location_init is failed. It seems location is disabled. Please check it !\n");
        LOG_ERROR("========================================================================= \n");
        return false;
    }

    if (!m_location)
        m_location = location_new(LOCATION_METHOD_HYBRID);

    ret = location_start(m_location);
    if (ret != LOCATION_ERROR_NONE) {
        LOG_ERROR("location_start failed\n");
        location_free(m_location);
        m_location = 0;
        return false;
    }
#if ENABLE(TIZEN_LOG)
    LOG(Geolocation, "[Geolocation] GeolocationServiceEfl startUpdating() : Register positionChangedCallback callback\n");
#endif
    g_signal_connect(m_location, "service-updated", G_CALLBACK(positionChangedCallback), this);

    return true;
}

void GeolocationServiceEfl::stopUpdating()
{
    if (m_location) {
        location_stop(m_location);
        location_free(m_location);
        m_location = 0;
    }
}

void GeolocationServiceEfl::suspend()
{
    int ret = location_stop(m_location);
    if (ret != LOCATION_ERROR_NONE) {
        LOG_ERROR("location_stop failed\n");
        return;
    }
}

void GeolocationServiceEfl::resume()
{
    int ret = location_stop(m_location);
    if (ret != LOCATION_ERROR_NONE) {
        LOG_ERROR("location_stop failed\n");
        return;
    }
}

Geoposition* GeolocationServiceEfl::lastPosition() const
{
    return m_lastPosition.get();
}

PositionError* GeolocationServiceEfl::lastError() const
{
    return m_lastError.get();
}

void GeolocationServiceEfl::updatePosition()
{
    m_lastError = 0;

#if ENABLE(TIZEN_LOG)
    LOG(Geolocation, "[Geolocation] GeolocationSErviceEfl updatePosition : Current position:\n");
    LOG(Geolocation, "\t%d, %f, %f, %f", m_timestamp, m_latitude, m_longitude, m_altitude);
    LOG(Geolocation, "\thoriz_acc %0.f, vert_acc %.0f meters)\n", m_accuracy, m_altitudeAccuracy);
#endif

    RefPtr<Coordinates> coordinates = Coordinates::create(m_latitude, m_longitude,
                                                          true, m_altitude, m_accuracy, true, m_altitudeAccuracy, false, 0.0, false, 0.0);
    m_lastPosition = Geoposition::create(coordinates.release(), m_timestamp * 1000.0);
    positionChanged();
}

void GeolocationServiceEfl::positionChangedCallback(LocationObject *obj, guint type, gpointer data, gpointer accuracy, GeolocationServiceEfl* that)
{
#if ENABLE(TIZEN_LOG)
    LOG(Geolocation, "[Geolocation] GeolocationSErviceEfl positionChangedCallback\n");
#endif
    switch (type) {
    case POSITION_UPDATED: {
#if ENABLE(TIZEN_LOG)
        LOG(Geolocation, "[Geolocation] GeolocationSErviceEfl positionChangedCallback : type is POSITION_UPDATED\n");
#endif
        LocationPosition* pos = (LocationPosition*)data;
        LocationAccuracy* acc = (LocationAccuracy*)accuracy;
        that->m_timestamp = pos->timestamp;
        that->m_latitude = pos->latitude;
        that->m_longitude = pos->longitude;
        that->m_altitude = pos->altitude;
        that->m_accuracy = acc->horizontal_accuracy;
        that->m_altitudeAccuracy = acc->vertical_accuracy;
        that->updatePosition();   
    }
    break;
    default:
        break;
    }
}

void GeolocationServiceEfl::setError(PositionError::ErrorCode errorCode, const char* message)
{
    m_lastPosition = 0;
    m_lastError = PositionError::create(errorCode, String::fromUTF8(message));
}

}
#endif
