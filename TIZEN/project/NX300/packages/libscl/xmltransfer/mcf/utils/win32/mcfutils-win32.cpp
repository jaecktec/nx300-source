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

#include <stdarg.h>

#include "mcfutils.h"
#include "mcfdebug.h"

using namespace mcf;

mcfboolean
CMCFUtilsImplWin32::get_screen_resolution(mcfint *x, mcfint *y) {
    MCF_DEBUG();
    return TRUE;
}

mcfboolean
CMCFUtilsImplWin32::play_sound(const mcfchar* sndPath) {
    MCF_DEBUG();
    return TRUE;
}

mcfboolean
CMCFUtilsImplWin32::play_sound(const mcf8 predefinedIdx) {
    MCF_DEBUG();
    return TRUE;
}

mcfboolean
CMCFUtilsImplWin32::play_vibration(const mcf8 predefinedIdx, const mcflong duration) {
    MCF_DEBUG();
    return TRUE;
}

mcfboolean
CMCFUtilsImplWin32::open_devices() {
    MCF_DEBUG();
    return TRUE;
}

mcfboolean
CMCFUtilsImplWin32::close_devices() {
    MCF_DEBUG();
    return TRUE;
}

mcfint CMCFUtilsImplWin32::log(const mcfchar *msg)
{
    MCF_DEBUG();

    return 0;
}
