/*
 * Copyright (C) 2012 SAMSUNG Electronics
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
 */

#include "config.h"
#include "ewk_navigation.h"

#if ENABLE(TIZEN_ON_LOADING_REQUESTED)
extern ewk_navigation_action_policy_decision_callback g_navigation_action_policy_decision_callback;
#endif

#if ENABLE(TIZEN_ON_WEB_DATA_RECEIVED)
extern ewk_navigation_response_policy_decision_callback g_navigation_response_policy_decision_callback;
#endif

#if ENABLE(TIZEN_ON_REDIRECTION_REQUESTED)
extern ewk_navigation_redirection_requested_callback g_navigation_redirection_requested_callback;
#endif

void ewk_navigation_action_policy_decision_callback_set(ewk_navigation_action_policy_decision_callback callback)
{
#if ENABLE(TIZEN_ON_LOADING_REQUESTED)
    g_navigation_action_policy_decision_callback = callback;
#endif
}

void ewk_navigation_response_policy_decision_callback_set(ewk_navigation_response_policy_decision_callback callback)
{
#if ENABLE(TIZEN_ON_WEB_DATA_RECEIVED)
    g_navigation_response_policy_decision_callback = callback;
#endif
}

void ewk_navigation_redirection_requested_callback_set(ewk_navigation_redirection_requested_callback callback)
{
#if ENABLE(TIZEN_ON_REDIRECTION_REQUESTED)
    g_navigation_redirection_requested_callback = callback;
#endif
}
