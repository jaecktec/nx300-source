/*
 * Copyright (C) 2010 SAMSUNG Electronics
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
#include "ewk_policy_decision.h"

#include "FrameLoaderTypes.h"
#include "ewk_private.h"

using namespace WebCore;

struct _Ewk_Policy_Decision {
    Evas_Object* frame;
    FramePolicyFunction framePolicyFunction;
    gboolean isCancelled;
};

Ewk_Policy_Decision* 
ewk_policy_decision_new(Evas_Object* frame, WebCore::FramePolicyFunction function)
{
#if ENABLE(TIZEN_POLICY_DECISION)
    EINA_SAFETY_ON_NULL_RETURN_VAL(frame, 0);

    Ewk_Policy_Decision* policyDecision;

    policyDecision = (Ewk_Policy_Decision *)calloc(1, sizeof(Ewk_Policy_Decision));
    if (!policyDecision) {
        CRITICAL("Could not allocate a policyDecision in the memory.");
        return 0;
    }

    policyDecision->frame = frame;
    policyDecision->framePolicyFunction = function;
    policyDecision->isCancelled = FALSE;

    return policyDecision;
#else
    return 0;
#endif
}

/**
 * ewk_policy_decision_use
 * @decision: a #ewk_policy_decision_use
 *
 * Will send the USE decision to the policy implementer.
 *
 * Since: 1.0.3
 */
void
ewk_policy_decision_use(Ewk_Policy_Decision* policyDecision)
{
#if ENABLE(TIZEN_POLICY_DECISION)
    EINA_SAFETY_ON_NULL_RETURN(policyDecision);

    Frame* frame = ewk_frame_core_get(policyDecision->frame);
    if (!policyDecision->isCancelled)
        (frame->loader()->policyChecker()->*(policyDecision->framePolicyFunction))(WebCore::PolicyUse);
#endif
} 

void
ewk_policy_decision_ignore(Ewk_Policy_Decision* policyDecision)
{
#if ENABLE(TIZEN_POLICY_DECISION)
    EINA_SAFETY_ON_NULL_RETURN(policyDecision);

    Frame* frame = ewk_frame_core_get(policyDecision->frame);
    if (!policyDecision->isCancelled)
        (frame->loader()->policyChecker()->*(policyDecision->framePolicyFunction))(WebCore::PolicyIgnore);
#endif
}

void
ewk_policy_decision_download(Ewk_Policy_Decision* policyDecision)
{
#if ENABLE(TIZEN_POLICY_DECISION)
    EINA_SAFETY_ON_NULL_RETURN(policyDecision);

    Frame* frame = ewk_frame_core_get(policyDecision->frame);
    if (!policyDecision->isCancelled)
        (frame->loader()->policyChecker()->*(policyDecision->framePolicyFunction))(WebCore::PolicyDownload);
#endif
}
