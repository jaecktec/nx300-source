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

#ifndef TizenProfiler_h
#define TizenProfiler_h
#include "Vector.h"
#include <sys/time.h>
#include <stdio.h>

using namespace WTF;

namespace WebCore {

#define TIZEN_PROFILE \
    WebCore::TizenProfiler profileObject(__PRETTY_FUNCTION__);

#define TIZEN_LOG \
    WebCore::TizenLogger loggerObject(__PRETTY_FUNCTION__, __LINE__);

class ProfileItem {
public:
    const char* m_functionName;
    struct timeval m_time;
    ProfileItem* m_startItem;
};

class TizenProfiler {
public:
    TizenProfiler(const char* functionName);
    ~TizenProfiler();

    static void clearItems();
    static void print(FILE* fp);
    static void printByFunctions(FILE* fp);
private:
    static Vector<ProfileItem*> s_vectorItems;

    ProfileItem* m_item;
};

inline TizenProfiler::TizenProfiler(const char* functionName)
{
    m_item = new ProfileItem();
    m_item->m_functionName = functionName;
    gettimeofday(&m_item->m_time, 0);
    m_item->m_startItem = 0;

    s_vectorItems.append(m_item);
}

inline TizenProfiler::~TizenProfiler()
{
    ProfileItem* item = new ProfileItem();
    gettimeofday(&item->m_time, 0);
    item->m_startItem = m_item;

    s_vectorItems.append(item);
}

class TizenLogger {
public:
    TizenLogger(const char* functionName, int lineNumber);
    ~TizenLogger();
private:
    static int s_depthLevel;
    const char* m_functionName;
};

inline TizenLogger::TizenLogger(const char* functionName, int lineNumber)
    : m_functionName(functionName)
{
    s_depthLevel++;
    int level = 2 * s_depthLevel + 1;
    fprintf(stderr, " [ENTER] %*s%s [ %d]\n", level , ">", functionName, lineNumber);
}

inline TizenLogger::~TizenLogger()
{
    int level = 2 * s_depthLevel + 1;
    s_depthLevel--;
    fprintf(stderr, " [LEAVE] %*s%s\n", level, " ", m_functionName);
}

}

#endif // TizenProfiler_h
