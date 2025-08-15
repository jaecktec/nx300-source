/*
    Copyright (C) 2010 SAMSUNG Electronics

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

#ifndef ewk_policy_decision_h
#define ewk_policy_decision_h

/*#if ENABLE(TIZEN_POLICY_DECISION)*/
#include <Eina.h>
#include <Evas.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _Ewk_Policy_Decision Ewk_Policy_Decision;

EAPI void
ewk_policy_decision_use(Ewk_Policy_Decision* policyDecision);

EAPI void
ewk_policy_decision_ignore(Ewk_Policy_Decision* policyDecision);

EAPI void
ewk_policy_decision_download(Ewk_Policy_Decision* policyDecision);

#ifdef __cplusplus
}
#endif
/*#endif*/ /* TIZEN_POLICY_DECISION */
#endif /* ewk_policy_decision_h */
