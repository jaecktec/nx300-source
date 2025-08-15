/*
 * Copyright (C) 2010 Google Inc. All rights reserved.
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

#if ENABLE(INDEXED_DATABASE)

#include "IDBBindingUtilities.h"

#include "IDBKey.h"
#if ENABLE(TIZEN_INDEXED_DATABASE)
#include "JSDOMBinding.h"
#include <runtime/DateInstance.h>

using namespace JSC;
#endif // TIZEN_INDEXED_DATABASE


namespace WebCore {

#if ENABLE(TIZEN_INDEXED_DATABASE)
PassRefPtr<IDBKey> createIDBKeyFromValue(ExecState* exec, JSValue value)
{
    if (value.isNumber())
        return IDBKey::createNumber(value.toNumber(exec));
    if (value.isString())
        return IDBKey::createString(ustringToString(value.toString(exec)));
    if (value.inherits(&DateInstance::s_info))
        return IDBKey::createDate(valueToDate(exec, value));
    return 0;
}

JSValue getNthValueOnKeyPath(ExecState* exec, JSValue rootValue, const Vector<String>& keyPathElements, size_t index)
{
    JSValue currentValue;
    JSObject* object = rootValue.toObject(exec);
    PropertySlot slot(object);
    ASSERT(index <= keyPathElements.size());
    for (size_t i = 0; i < index; ++i) {
        Identifier propertyName = Identifier(exec, keyPathElements[i].impl());
        if (!object->getOwnPropertySlot(object, exec, propertyName, slot))
            return jsUndefined();

        currentValue = slot.getValue(exec, propertyName);
    }

    return currentValue;
}

PassRefPtr<IDBKey> createIDBKeyFromSerializedValueAndKeyPath(ExecState* exec, PassRefPtr<SerializedScriptValue> value, const Vector<String>& keyPath)
{
    if (!value)
        return 0;

    JSValue jsValue = value->deserialize(exec, exec->lexicalGlobalObject());
    JSValue jsKey = getNthValueOnKeyPath(exec, jsValue, keyPath, keyPath.size());
    if (jsKey.isUndefined())
        return 0;

    return createIDBKeyFromValue(exec, jsKey);
}

PassRefPtr<SerializedScriptValue> injectIDBKeyIntoSerializedValue(ExecState* exec, PassRefPtr<IDBKey> key, PassRefPtr<SerializedScriptValue> value, const Vector<String>& keyPath)
{
    if (!value)
        return 0;

    if (!keyPath.size())
        return 0;

    JSValue jsValue = value->deserialize(exec, exec->lexicalGlobalObject());
    JSValue parent = getNthValueOnKeyPath(exec, jsValue, keyPath, keyPath.size() - 1);
    if (parent.isUndefined())
        return 0;

    if (!parent.isObject())
        return 0;

    JSObject* object = parent.toObject(exec);
    object->putDirect(exec->globalData(), Identifier(exec, keyPath.last().impl()), parent);

    return SerializedScriptValue::create(exec, jsValue);
}
#else
PassRefPtr<IDBKey> createIDBKeyFromValue(JSC::ExecState* exec, JSC::JSValue value)
{
    if (value.isNull())
        return IDBKey::create();
    if (value.isInt32())
        return IDBKey::create(value.toInt32(exec));
    if (value.isString())
        return IDBKey::create(ustringToString(value.toString(exec)));
    // FIXME: Implement dates.
    return 0;
}
#endif // TIZEN_INDEXED_DATABASE

} // namespace WebCore

#endif // ENABLE(INDEXED_DATABASE)
