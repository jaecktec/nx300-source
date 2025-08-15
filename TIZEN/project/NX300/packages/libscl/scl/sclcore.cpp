/*
 * Copyright 2012-2013 Samsung Electronics Co., Ltd.
 *
 * Licensed under the Flora License, Version 1.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://floralicense.org/license/
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#include "sclcore.h"
#include "sclcoreimpl.h"

using namespace scl;

CSCLCore::CSCLCore()
{
    m_impl = CSCLCoreImpl::get_instance();
}

CSCLCore::~CSCLCore()
{
    delete m_impl;
}

void CSCLCore::init(const sclchar *name, const sclchar *uuid, const sclchar *language)
{
    if (m_impl) {
        m_impl->init(name, uuid, language);
    }
}

void CSCLCore::exit()
{
    if (m_impl) {
        m_impl->exit();
    }
}

void CSCLCore::run(const sclchar *uuid, const scim::ConfigPointer &config, const sclchar *display)
{
    if (m_impl) {
        m_impl->run(uuid, config, display);
    }
}

scim::HelperAgent* CSCLCore::get_helper_agent()
{
    scim::HelperAgent* ret = NULL;
    if (m_impl) {
        ret = m_impl->get_helper_agent();
    }
    return ret;
}

scluint CSCLCore::get_number_of_helpers(void)
{
    scluint ret = 0;
    if (m_impl) {
        ret = m_impl->get_number_of_helpers();
    }
    return ret;
}

sclboolean CSCLCore::get_helper_info(scluint idx, scim::HelperInfo &info)
{
    sclboolean ret = FALSE;
    if (m_impl) {
        ret = m_impl->get_helper_info(idx, info);
    }
    return ret;
}

scim::String CSCLCore::get_helper_language(scluint idx)
{
    scim::String ret;
    if (m_impl) {
        ret = m_impl->get_helper_language(idx);
    }
    return ret;
}

void CSCLCore::set_core_event_callback(ISCLCoreEventCallback *callback)
{
    if (m_impl) {
        m_impl->set_core_event_callback(callback);
    }
}

Evas_Object* CSCLCore::get_main_window()
{
    Evas_Object* ret = NULL;
    if (m_impl) {
        ret = m_impl->get_main_window();
    }
    return ret;
}

void CSCLCore::update_keyboard_geometry(SclRectangle rect)
{
    if (m_impl) {
        m_impl->update_keyboard_geometry(rect);
    }
}

scim::String CSCLCore::get_keyboard_ise_uuid()
{
    scim::String ret;
    if (m_impl) {
        ret = m_impl->get_keyboard_ise_uuid();
    }
    return ret;
}

ISCLCoreEventCallback* CSCLCore::get_core_event_callback()
{
    ISCLCoreEventCallback* ret = NULL;
    if (m_impl) {
        ret = m_impl->get_core_event_callback();
    }
    return ret;
}

void CSCLCore::reload_config()
{
    if (m_impl) {
        m_impl->reload_config();
    }
}

void CSCLCore::send_imengine_event(sclint ic, const sclchar *ic_uuid, const sclint command, const sclu32 value)
{
    if (m_impl) {
        m_impl->send_imengine_event(ic, ic_uuid, command, value);
    }
}

void CSCLCore::reset_keyboard_ise() {
    if (m_impl) {
        m_impl->reset_keyboard_ise();
    }
}
void CSCLCore::send_key_event(sclint ic, const sclchar *ic_uuid, sclu32 keycode, sclu16 keymask)
{
    if (m_impl) {
        m_impl->send_key_event(ic, ic_uuid, keycode, keymask);
    }
}

void CSCLCore::forward_key_event(sclint ic, const sclchar *ic_uuid, sclu32 keycode, sclu16 keymask)
{
    if (m_impl) {
        m_impl->forward_key_event(ic, ic_uuid, keycode, keymask);
    }
}

void CSCLCore::commit_string(sclint ic, const sclchar *ic_uuid, const sclchar *str)
{
    if (m_impl) {
        m_impl->commit_string(ic, ic_uuid, str);
    }
}

void CSCLCore::show_preedit_string(sclint ic, const sclchar *ic_uuid)
{
    if (m_impl) {
        m_impl->show_preedit_string(ic, ic_uuid);
    }
}

void CSCLCore::show_aux_string(void)
{
    if (m_impl) {
        m_impl->show_aux_string();
    }
}

void CSCLCore::show_candidate_string(void)
{
    if (m_impl) {
        m_impl->show_candidate_string();
    }
}

void CSCLCore::show_associate_string(void)
{
    if (m_impl) {
        m_impl->show_associate_string();
    }
}

void CSCLCore::hide_preedit_string(sclint ic, const sclchar *ic_uuid)
{
    if (m_impl) {
        m_impl->hide_preedit_string(ic, ic_uuid);
    }
}

void CSCLCore::hide_aux_string(void)
{
    if (m_impl) {
        m_impl->hide_aux_string();
    }
}

void CSCLCore::hide_candidate_string(void)
{
    if (m_impl) {
        m_impl->hide_candidate_string();
    }
}

void CSCLCore::hide_associate_string(void)
{
    if (m_impl) {
        m_impl->hide_associate_string();
    }
}

void CSCLCore::update_preedit_string(sclint ic, const sclchar *ic_uuid, const sclchar *str)
{
    if (m_impl) {
        m_impl->update_preedit_string(ic, ic_uuid, str);
    }
}

void CSCLCore::update_aux_string(const sclchar *str)
{
    if (m_impl) {
        m_impl->update_aux_string(str);
    }
}

void CSCLCore::update_input_context(sclu32 type, sclu32 value)
{
    if (m_impl) {
        m_impl->update_input_context(type, value);
    }
}

void CSCLCore::set_candidate_position(sclint left, sclint top)
{
    if (m_impl) {
        m_impl->set_candidate_position(left, top);
    }
}

void CSCLCore::candidate_hide(void)
{
    if (m_impl) {
        m_impl->candidate_hide();
    }
}

void CSCLCore::set_keyboard_ise_by_uuid(const sclchar *uuid)
{
    if (m_impl) {
        m_impl->set_keyboard_ise_by_uuid(uuid);
    }
}

void CSCLCore::get_keyboard_ise(const sclchar *uuid)
{
    if (m_impl) {
        m_impl->get_keyboard_ise(uuid);
    }
}
