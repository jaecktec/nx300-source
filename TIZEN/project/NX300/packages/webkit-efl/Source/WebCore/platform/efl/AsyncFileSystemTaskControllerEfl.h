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

#ifndef AsyncFileSystemTaskControllerEfl_h
#define AsyncFileSystemTaskControllerEfl_h

#if ENABLE(TIZEN_FILE_SYSTEM)

#include "ScriptExecutionContext.h"
#include "WorkerContext.h"
#include "WorkerLoaderProxy.h"
#include <wtf/PassRefPtr.h>
#include <wtf/ThreadSafeRefCounted.h>
#include <wtf/Threading.h>

namespace WebCore {

class AsyncFileSystemTaskControllerEfl : public ThreadSafeRefCounted<AsyncFileSystemTaskControllerEfl> {
public:
    static PassRefPtr<AsyncFileSystemTaskControllerEfl> create(ScriptExecutionContext* context, bool synchronous)
    {
        return adoptRef(new AsyncFileSystemTaskControllerEfl(context, synchronous));
    }

    ~AsyncFileSystemTaskControllerEfl();

    String uniqueMode();

    void postTaskToMainThread(PassOwnPtr<ScriptExecutionContext::Task>);
    void setCurrentTaskMode(const String&);
    void postCallbackTask(PassOwnPtr<ScriptExecutionContext::Task>, const String&);
    bool waitForTaskToComplete();

    bool synchronous() { return m_synchronous; }

    void threadStopping();

private:
    AsyncFileSystemTaskControllerEfl(ScriptExecutionContext*, bool);

    ScriptExecutionContext* m_context;
    bool m_synchronous;
    String m_currentTaskMode;
    bool m_isThreadStopping;

    Mutex m_mutex;

#if ENABLE(WORKERS)
    class Observer : public WorkerContext::Observer {
    public:
        static PassOwnPtr<Observer> create(WorkerContext* context, AsyncFileSystemTaskControllerEfl* taskController)
        {
            return adoptPtr(new Observer(context, taskController));
        }

        virtual void notifyStop();

    private:
        Observer(WorkerContext*, AsyncFileSystemTaskControllerEfl*);

        RefPtr<AsyncFileSystemTaskControllerEfl> m_taskController;
    };

    WorkerLoaderProxy* m_workerLoaderProxy;
    OwnPtr<Observer> m_workerObserver;
#endif
};

} // namespace

#endif // ENABLE(FILE_SYSTEM)

#endif // AsyncFileSystemCallbacksEfl_h

