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

#include "config.h"
#include "SensorEventProvider.h"

#include "SensorItem.h"

namespace WebCore {

// Fixed interval. 50ms is proper now.
int SensorEventProvider::s_interval = 50;

SensorEventProvider::SensorEventProvider(int handle, unsigned int eventType, bool isAsync)
    : m_handle(handle)
    , m_eventType(eventType)
    , m_isAsync(isAsync)
{
    if (m_isAsync) {
        event_condition_t condition;
        condition.cond_op = CONDITION_EQUAL;
        condition.cond_value1 = s_interval;
        sf_register_event(handle, eventType, &condition, onChanged, this);
    }
}

SensorEventProvider::~SensorEventProvider()
{
    if (m_isAsync)
        sf_unregister_event(m_handle, m_eventType);
}

void SensorEventProvider::insert(SensorItem* item)
{
    m_items.append(item);
}

void SensorEventProvider::remove(SensorItem* item)
{
    m_items.remove(m_items.find(item));
}

bool SensorEventProvider::getCurrentValue(sensor_data_t* value)
{
    if (m_isAsync)
        return false;
    return !sf_get_data(m_handle, m_eventType, value);
}

void SensorEventProvider::onChanged(unsigned int, sensor_event_data_t* event, void* data)
{
    SensorEventProvider* self = static_cast<SensorEventProvider*>(data);

    for (size_t i = 0; i < self->m_items.size(); ++i) {
        SensorItem* item = self->m_items[i];
        if (item->updating())
            item->m_callback(0, event, item->m_data);
    }
}

}
