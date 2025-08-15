/*
 * Copyright (C) 2012 Samsung Electronics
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

#ifndef SensorItem_h
#define SensorItem_h

#include <sensor.h>
#include <wtf/Vector.h>

namespace WebCore {

typedef void (*SensorCallback)(unsigned int, sensor_event_data_t*, void* data);

class SensorEventProvider;
class SensorItem {
public:
    friend class SensorEventProvider;
    SensorItem(SensorEventProvider*, SensorCallback, void*);
    ~SensorItem();
    void startUpdating();
    void stopUpdating();
    bool updating() { return m_isUpdating; }
private:
    SensorEventProvider* m_provider;
    SensorCallback m_callback;
    void* m_data;
    bool m_isUpdating;
};

} // namespace WebCore
#endif // SensorItem_h
