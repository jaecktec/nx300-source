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

#ifndef LOG_TAG
#define LOG_TAG "ISE_MULTI"
#endif

#include <scim.h>
#include "ise.h"
#include "xt9.h"

/* For ISE Interface. The below defines should be included in the file
for processing a controlling data between active appl and this ISE  */
#include <dlog.h>

using namespace scim;

extern CSCLCore *gSCLCore;

static const char* XT9_UUID;

static XT9Context xt9Context;

static void
_xt9_send_command(int cmd, int value)
{
    if (gSCLCore) {
        gSCLCore->send_imengine_event(-1, XT9_UUID, cmd, value);
    }
}

#ifdef SUPPORTS_TRACE_INPUT
void
xt9_send_trace_data(int cmd, Trace_Points pPoints1[], int number_of_points)
{
    MCF_DEBUG();
    Transaction trans;
    trans.put_command(cmd);
    trans.put_data ((char *)pPoints1, sizeof(Trace_Points)*number_of_points);
    helper_agent.send_imengine_event(-1, XT9_UUID, trans);
}

void
xt9_change_rotate_mode(uint32 rotateMode)
{
    MCF_DEBUG();
    _xt9_send_command(XT9_CMD_SHIFTMODE, rotateMode);
}

#endif

void xt9_change_engine (const char *uuid)
{
    XT9_UUID = uuid;
    if (gSCLCore) {
        gSCLCore->set_keyboard_ise_by_uuid(uuid);
        xt9_mode_syncronize();
    }
}

/**
 * @brief Send flush command to keyboard engine.
 *
 * @return void
 */

void xt9_send_flush (void)
{
    if (gSCLCore) {
        gSCLCore->send_imengine_event (-1, XT9_UUID, XT9_CMD_FLUSH, 0);
    }
}

void
xt9_reset()
{
    memset(&xt9Context, 0x00, sizeof(XT9Context));
}

XT9Context
xt9_get_context()
{
    return xt9Context;
}

void
xt9_change_completion_option(int completionMode)
{
    _xt9_send_command(XT9_CMD_COMPLETION, completionMode);
    xt9Context.xt9CompletionMode = completionMode;
}

void
xt9_change_ldb_option(int ldbLanguage)
{
    _xt9_send_command(XT9_CMD_LANGUAGE, ldbLanguage);
    xt9Context.xt9Language = ldbLanguage;
}

void
xt9_change_onoff(bool fEnable)
{
    LOGV("XT9 on/off fEnable=%d \n",fEnable);
    if (fEnable){
        _xt9_send_command(XT9_CMD_STATE, XT9_ON);
    }else{
        _xt9_send_command(XT9_CMD_STATE, XT9_OFF);
    }
    xt9Context.xt9OnOff = fEnable;
}

void
xt9_change_autopopup(bool fAutopopup)
{
    LOGV("XT9 autopopup on/off fAutopopup=%d \n",fAutopopup);
    if (fAutopopup){
        _xt9_send_command(XT9_CMD_AUTOPOPUP, XT9_AUTOPOPUP_ON);
    }else{
        _xt9_send_command(XT9_CMD_AUTOPOPUP, XT9_AUTOPOPUP_OFF);
    }
}
void
xt9_change_inputmode(int inputMode)
{
    _xt9_send_command(XT9_CMD_INPUTMODE, inputMode);
    xt9Context.xt9InputMode = inputMode;
}

void
xt9_change_shiftmode(int shiftMode)
{
    _xt9_send_command(XT9_CMD_SHIFTMODE, shiftMode);
    xt9Context.xt9ShiftMode = shiftMode;
}

void
xt9_set_shiftmode(int shiftMode)
{
    xt9Context.xt9ShiftMode = shiftMode;
}

void
xt9_change_keypad(int keypad)
{
    LOGV("\n\n  xt9_change_keypad keypad=%d\n\n",keypad);
    _xt9_send_command(XT9_CMD_KEYPAD, keypad);
    xt9Context.xt9KeypadMode = keypad;
}

void
xt9_mode_syncronize()
{
    _xt9_send_command(XT9_CMD_LANGUAGE, xt9Context.xt9Language);
    _xt9_send_command(XT9_CMD_KEYPAD, xt9Context.xt9KeypadMode);
    _xt9_send_command(XT9_CMD_INPUTMODE, xt9Context.xt9InputMode);
    _xt9_send_command(XT9_CMD_COMPLETION, xt9Context.xt9CompletionMode);
    _xt9_send_command(XT9_CMD_SHIFTMODE, xt9Context.xt9ShiftMode);
    _xt9_send_command(XT9_CMD_STATE, xt9Context.xt9OnOff);
    _xt9_send_command(XT9_CMD_SINGLECOMMIT, xt9Context.xt9SingleCommit);
}

void
xt9_set_single_commit(int single)
{
    _xt9_send_command(XT9_CMD_SINGLECOMMIT, single);
    xt9Context.xt9SingleCommit = single;
    if (single == XT9_SINGLE_COMMIT_ON){
        xt9_change_onoff(XT9_OFF);
        switch (xt9Context.xt9CompletionMode) {
            case XT9_COMPLETION_AMBIGUOUS_LOWERCASE_STRING:
                xt9_change_completion_option(XT9_COMPLETION_MULTITAB_LOWERCASE_STRING);
            break;
            case XT9_COMPLETION_AMBIGUOUS_CAMELCASE_STRING:
                xt9_change_completion_option(XT9_COMPLETION_MULTITAB_CAMELCASE_STRING);
                break;
            case XT9_COMPLETION_AMBIGUOUS_UPPERCASE_STRING:
                xt9_change_completion_option(XT9_COMPLETION_MULTITAB_UPPERCASE_STRING);
                break;
        }
    }
}

