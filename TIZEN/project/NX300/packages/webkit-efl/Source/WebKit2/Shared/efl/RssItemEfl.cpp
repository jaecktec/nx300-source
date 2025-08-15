/*
 * Copyright (C) 2011 Samsung Electronics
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

#include <efl/RssItemEfl.h>

namespace WebKit {

RssItemEfl::RssItemEfl(String href, String title, RssItemEfl::LinkTypeEfl type)
    : m_href(href)
    , m_title(title)
    , m_type(type)
{
}

RssItemEfl::RssItemEfl()
    : m_href("")
    , m_title("")
    , m_type(RssItemEfl::LINK_TYPE_EFL_NONE)
{
}

const String& RssItemEfl::href() const
{
    return m_href;
}

const String& RssItemEfl::title() const
{
    return m_title;
}

RssItemEfl::LinkTypeEfl RssItemEfl::type() const
{
    return m_type;
}

} // namespace WebKit

