/*
 * Copyright (C) 2010, Samsung Electronics
 *
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 */

#ifndef _JSFUNCTIONPERMISSIONCHECKER_H_
#define _JSFUNCTIONPERMISSIONCHECKER_H_

#include "JSBase.h"
#include "JSObjectRef.h"

namespace JSC
{

class JSFunctionPermissionChecker
{
public:
    inline bool isAccessAllowed(
        JSObjectCallAsFunctionCallback function,
        size_t argumentCount,
        JSValueRef arguments[],
        JSContextRef ctx,
        JSContextRef ectx,
        JSObjectRef thisObject,
        JSValueRef *exception)
    {
        if (m_function)
            return m_function(reinterpret_cast<void*>(function), argumentCount, arguments, ctx, ectx, thisObject, exception);
        return true;
    }

    void setFunction(JSCallbackFunctionPermissionChecker function)
    {
        m_function = function;
    }

    inline static JSFunctionPermissionChecker* Instance()
    {
        static JSFunctionPermissionChecker inst;
        return &inst;
    }

private:
    JSCallbackFunctionPermissionChecker m_function;
    void operator=(const JSFunctionPermissionChecker &second) {}
    JSFunctionPermissionChecker() : m_function(0) {}
    JSFunctionPermissionChecker(const JSFunctionPermissionChecker &second) {}
    ~JSFunctionPermissionChecker() {}
};

} // namespace JSC

#endif
