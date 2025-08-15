/*
 * Copyright (C) 2011 Samsung Electronics. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE INC. AND ITS CONTRIBUTORS ``AS IS''
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL APPLE INC. OR ITS CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "RunLoop.h"

#include <Ecore.h>
#include <Ecore_Evas.h>
#include <Ecore_File.h>
#include <Edje.h>
#include <stdio.h>
#include <unistd.h>

namespace WebCore {

RunLoop::RunLoop()
{
    if (!ecore_init())
        ASSERT_NOT_REACHED();
    
    if (!ecore_evas_init())
        ASSERT_NOT_REACHED();
    
    if (!ecore_file_init())
        ASSERT_NOT_REACHED();
    
    if (!edje_init())
        ASSERT_NOT_REACHED();

    m_Pipe = ecore_pipe_add(wakeUpEvent, this);
}

RunLoop::~RunLoop()
{
    ecore_pipe_del(m_Pipe);

    edje_shutdown();
    ecore_file_shutdown();
    ecore_evas_shutdown();
    ecore_shutdown();
    eina_shutdown();
}

void RunLoop::run()
{
    ecore_main_loop_begin();
}

void RunLoop::stop()
{
    ecore_main_loop_quit();
}

void RunLoop::wakeUpEvent(void* data, void* buf, unsigned int size)
{
    static_cast<RunLoop*>(data)->performWork();
}

void RunLoop::wakeUp()
{
    ecore_pipe_write(m_Pipe, "w", 1);
}

RunLoop::TimerBase::TimerBase(RunLoop* runLoop)
    : m_timer(0)
    , m_isRepeating(false)
{
}

RunLoop::TimerBase::~TimerBase()
{
    stop();
}

Eina_Bool RunLoop::TimerBase::timerFired(void* data)
{
    RunLoop::TimerBase* timer = static_cast<RunLoop::TimerBase*>(data);
    Eina_Bool ret;

    timer->fired();
    
    if (!timer->m_isRepeating) {
        timer->m_timer = 0;
        ret = ECORE_CALLBACK_CANCEL;
    } else
        ret = ECORE_CALLBACK_RENEW;

    return ret;
}

void RunLoop::TimerBase::start(double fireInterval, bool repeat)
{
    if (m_timer)
        ecore_timer_del(m_timer);
    
    m_isRepeating = repeat;
    m_timer = ecore_timer_add(fireInterval, timerFired, this);
}

void RunLoop::TimerBase::stop()
{
    if (m_timer)
        ecore_timer_del(m_timer);
    m_timer = 0;
}

bool RunLoop::TimerBase::isActive() const
{
    return (m_timer) ? true : false;
}

}
