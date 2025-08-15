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

#include "korean/kac/keyboard/keyboard-qty/kac-keyboard-qty.h"

const char *KAC_KEYBOARD_NAME_QTY_STR = KAC_KEYBOARD_NAME_QTY;

CKACKeyboardQTY::CKACKeyboardQTY()
{

}

CKACKeyboardQTY::~CKACKeyboardQTY()
{

}

bool CKACKeyboardQTY::IsAvailable()
{
	return false;
}

const char* CKACKeyboardQTY::GetKeyboardName()
{
    return KAC_KEYBOARD_NAME_QTY_STR;
}

KAC_KEYSEQ CKACKeyboardQTY::DecomposeString(unsigned short * szString)
{

}

KAC_KEYSEQ CKACKeyboardQTY::DecomposeChoString(unsigned short * szString)
{

}
