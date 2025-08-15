/*
   Copyright (C) 2012 Samsung Electronics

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

/**
 * @file    ewk_i18n.h
 * @brief   The ewk i18n API for tizen webkit.
 */

#ifndef ewk_i18n_h
#define ewk_i18n_h

#if ENABLE(TIZEN_INTERNATIONAL_TEXT_SUPPORT)

#define WEBKIT_STR(String)        ewk_i18n_translation_text_get(String)

void ewk_i18n_translation_language_text_domain_set(const char* textDomain);
char* ewk_i18n_translation_text_get(const char* messageId);

#endif

#endif // ewk_i18n_h
