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

#include "config.h"
#include "WorkQueue.h"

#include <errno.h>
#include <unistd.h>

#define WAKEUP_THREAD_MESSAGE   "W"
#define FINISH_THREAD_MESSAGE   "F"
#define THREAD_MESSAGE_SIZE     1

// WorkQueue
void WorkQueue::platformInitialize(const char* name)
{
    int fds[2];
    if (pipe(fds))
        ASSERT_NOT_REACHED();
    m_readFromPipeFd = fds[0];
    m_writeToPipeFd = fds[1];
    FD_ZERO(&m_fdSet);
    FD_SET(m_readFromPipeFd, &m_fdSet);
    m_maxFd = m_readFromPipeFd;

    ecore_event_handler_add(ECORE_EXE_EVENT_DEL, reinterpret_cast<Eina_Bool(*)(void*, int, void*)>(exitHandler), 0);

    m_threadLoop = true;
    createThread(reinterpret_cast<WTF::ThreadFunction>(&WorkQueue::workQueueThread), this, name);
}

void WorkQueue::platformInvalidate()
{
    sendMessageToThread(FINISH_THREAD_MESSAGE);

    for (size_t i = 0; i < m_timers.size(); ++i)
        ecore_timer_del(m_timers[i]);
}

void WorkQueue::performWork()
{
    m_workItemQueueLock.lock();

    while (!m_workItemQueue.isEmpty()) {
        Vector<RefPtr<WorkItemEfl> > workItemQueue;
        m_workItemQueue.swap(workItemQueue);

        m_workItemQueueLock.unlock();
        for (size_t i = 0; i < workItemQueue.size(); ++i)
            workItemQueue[i]->execute();

        m_workItemQueueLock.lock();
    }

    m_workItemQueueLock.unlock();
}

void WorkQueue::performFdWork()
{
    fd_set readFdSet = m_fdSet;

    if (select(m_maxFd + 1, &readFdSet, 0, 0, 0) >= 0) {
        if (FD_ISSET(m_readFromPipeFd, &readFdSet)) {
            char readBuf[THREAD_MESSAGE_SIZE];
            if (read(m_readFromPipeFd, readBuf, THREAD_MESSAGE_SIZE) == -1)
                LOG_ERROR("Failed to read from WorkQueueThread pipe");
            if (!strncmp(readBuf, FINISH_THREAD_MESSAGE, THREAD_MESSAGE_SIZE))
                m_threadLoop = false;
        }

        MutexLocker lock(m_FdWorkItemsLock);
        for (size_t i = 0; i < m_FdWorkItems.size(); ++i) {
            if (FD_ISSET(m_FdWorkItems[i]->fd(), &readFdSet))
                m_FdWorkItems[i]->execute();
        }
    }
}

void WorkQueue::sendMessageToThread(const char* message)
{
    if (write(m_writeToPipeFd, message, THREAD_MESSAGE_SIZE) == -1)
        LOG_ERROR("Failed to wake up WorkQueue Thread");
}

void* WorkQueue::workQueueThread(WorkQueue* workQueue)
{
    while (workQueue->m_threadLoop) {
        workQueue->performWork();
        workQueue->performFdWork();
    }

    close(workQueue->m_readFromPipeFd);
    close(workQueue->m_writeToPipeFd);

    return 0;
}

void WorkQueue::registerFdEventHandler(int fd, const Function<void()>& function)
{
    MutexLocker lock(m_FdWorkItemsLock);
    for (size_t i = 0; i < m_FdWorkItems.size(); ++i)
        if (m_FdWorkItems[i]->fd() != fd)
            LOG_ERROR("%d is already registerd.", fd);

    m_FdWorkItems.append(adoptRef(new FdWorkItem(fd, function, this)));

    if (fd > m_maxFd)
        m_maxFd = fd;
    FD_SET(fd, &m_fdSet);
}

void WorkQueue::scheduleWorkAndWakeUp(PassRefPtr<WorkItemEfl> item)
{
    MutexLocker locker(m_workItemQueueLock);
    m_workItemQueue.append(item);
    sendMessageToThread(WAKEUP_THREAD_MESSAGE);
}

void WorkQueue::dispatch(const Function<void()>& function)
{
    scheduleWorkAndWakeUp(adoptRef(new WorkItemEfl(function, this)));
}

size_t WorkQueue::getNextTimerID()
{
    return m_timers.size();
}

bool WorkQueue::timerFired(void* data)
{
    TimerWorkItem* item = static_cast<TimerWorkItem*>(data);

    item->queue()->scheduleWorkAndWakeUp(adoptRef(item));
    item->queue()->m_timers.remove(item->timerID());

    return false;
}

void WorkQueue::dispatchAfterDelay(const Function<void()>& function, double delay)
{
    size_t timerId = getNextTimerID();
    m_timers[timerId] = ecore_timer_add(delay, reinterpret_cast<Eina_Bool(*)(void*)>(timerFired), new TimerWorkItem(timerId, function, this));
}

HashMap<WebKit::PlatformProcessIdentifier, RefPtr<WorkQueue::WorkItemEfl> > WorkQueue::m_termWorkItems;

bool WorkQueue::exitHandler(void* data, int type, void* event)
{
    Ecore_Exe_Event_Del* ev = static_cast<Ecore_Exe_Event_Del*>(event);
    WebKit::PlatformProcessIdentifier deadChildPid = static_cast<WebKit::PlatformProcessIdentifier>(ev->pid);

    ASSERT_ARG(deadChildPid, m_termWorkItems.contains(deadChildPid));
    RefPtr<WorkItemEfl> item = m_termWorkItems.take(deadChildPid);
    if (item)
        item->queue()->scheduleWorkAndWakeUp(item);

    return false;
}

void WorkQueue::dispatchOnTermination(WebKit::PlatformProcessIdentifier process, const Function<void()>& function)
{
    ASSERT_ARG(process, !m_termWorkItems.contains(process));
    m_termWorkItems.set(process, new WorkItemEfl(function, this));
}
