/*
 * Copyright (C) 2010 Google Inc.
 * Copyright (C) 2011 Samsung Electronics
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1.  Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 * 2.  Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in the
 *     documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE AND ITS CONTRIBUTORS "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL APPLE OR ITS CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "OptionsObject.h"

#if ENABLE(TIZEN_INDEXED_DATABASE)

#include "JSDOMBinding.h"
#include "JSDOMWindow.h"
#include "JSMessagePortCustom.h"
#include "JSStorage.h"
#include "JSTrackCustom.h"

#if ENABLE(VIDEO_TRACK)
#include "JSTextTrack.h"
#include "TrackBase.h"
#endif

using namespace JSC;

namespace WebCore {

OptionsObject::OptionsObject()
    : m_exec(0)
{
}

OptionsObject::OptionsObject(JSC::ExecState* exec, const JSValue& options)
    : m_exec(exec)
    , m_options(options)
{
}

OptionsObject::~OptionsObject()
{
}

OptionsObject& OptionsObject::operator=(const OptionsObject& optionsObject)
{
    m_exec = optionsObject.m_exec;
    m_options = optionsObject.m_options;
    return *this;
}

bool OptionsObject::get(const String& key, bool& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    value = jsValue.toBoolean(m_exec);
    return true;
}

bool OptionsObject::get(const String& key, int32_t& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    value = jsValue.toInt32(m_exec);
    return true;
}

bool OptionsObject::get(const String& key, double& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    value = jsValue.toNumber(m_exec);
    return true;
}

bool OptionsObject::get(const String& key, String& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    const String& string(ustringToString(jsValue.toString(m_exec)));
    value = string;
    return true;
}

bool OptionsObject::get(const String& key, ScriptValue& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    value = ScriptValue(m_exec->globalData(), jsValue);
    return true;
}

bool OptionsObject::get(const String& key, unsigned short& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    value = jsValue.toInt32(m_exec);
    return true;
}

bool OptionsObject::get(const String& key, unsigned& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    value = jsValue.toInt32(m_exec);
    return true;
}

bool OptionsObject::get(const String& key, unsigned long long& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    value = jsValue.toNumber(m_exec);
    return true;
}

bool OptionsObject::get(const String& key, RefPtr<DOMWindow>& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    value = toDOMWindow(jsValue);
    return true;
}

bool OptionsObject::get(const String& key, RefPtr<Storage>& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    value = toStorage(jsValue);
    return true;
}

bool OptionsObject::get(const String& key, MessagePortArray& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    fillMessagePortArray(m_exec, jsValue, value);
    return true;
}

#if ENABLE(VIDEO_TRACK)
bool OptionsObject::get(const String& key, RefPtr<TrackBase>& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue))
        return false;

    value = toTrack(jsValue);
    return true;
}
#endif

bool OptionsObject::getWithUndefinedOrNullCheck(const String& key, String& value) const
{
    JSValue jsValue;
    if (!getKey(key, jsValue) || jsValue.isUndefinedOrNull())
        return false;

    if (jsValue.isUndefinedOrNull())
        value = String();
    else {
        const String& string(ustringToString(jsValue.toString(m_exec)));
        value = string;
    }

    return true;
}

bool OptionsObject::getKey(const String& key, JSValue& value) const
{
    if (!m_exec)
        return false;

    if (m_options.isUndefinedOrNull())
        return false;

    JSObject* options = m_options.toObject(m_exec);
    if (!options)
        return false;

    JSValue jsValue = options->get(m_exec, Identifier(m_exec, key.impl()));
    if (m_exec->hadException())
        return false;

    if (jsValue.isUndefinedOrNull())
        return false;

    value = jsValue;

    return true;
}

} // namespace WebCore

#endif // TIZEN_INDEXED_DATABASE
