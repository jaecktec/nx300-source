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

#ifndef SensorEventProvider_h
#define SensorEventProvider_h

#include <sensor.h>
#include <wtf/Vector.h>

namespace WebCore {

class SensorItem;
class SensorEventProvider {
public:
    SensorEventProvider(int handle, unsigned int eventType, bool isAsync);
    ~SensorEventProvider();
    unsigned int eventType() { return m_eventType; }

    void insert(SensorItem* item);
    void remove(SensorItem* item);
    bool isAsync() { return m_isAsync; }
    bool getCurrentValue(sensor_data_t*);

    static int interval() { return s_interval; }
    static void onChanged(unsigned int, sensor_event_data_t* event, void* data);
private:
    static int s_interval;

    int m_handle;
    unsigned int m_eventType;
    bool m_isAsync;
    Vector<SensorItem*> m_items;
};

} // namespace WebCore
#endif // SensorEventProvider_h
