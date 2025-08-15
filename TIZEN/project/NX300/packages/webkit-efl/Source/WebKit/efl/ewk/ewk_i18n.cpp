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

#include "config.h"
#include "ewk_i18n.h"

#if ENABLE(TIZEN_INTERNATIONAL_TEXT_SUPPORT)

#include <libintl.h>
#include <string.h>
#include <stdio.h>

#define TEXT_DOMAIN_NAME_LENGTH        24
char webkitTextDomain[TEXT_DOMAIN_NAME_LENGTH] = "NODOMAIN";

/**
 * @internal
 * Sets text domain value for i18n.
 *
 * @param textDomain i18n text domain name for webkit
 */
void ewk_i18n_translation_language_text_domain_set(const char* textDomain)
{
    if (textDomain) {
        memset(webkitTextDomain, 0x0, TEXT_DOMAIN_NAME_LENGTH);
        snprintf(webkitTextDomain, TEXT_DOMAIN_NAME_LENGTH, "%s", textDomain);
        bindtextdomain(webkitTextDomain, "/usr/share/ewebkit-0/locale");
    }
}

/**
 * @internal
 * Gets i18n text
 *
 * @param messageId request text message ID
 *
 * @return the i18n text
 */
char* ewk_i18n_translation_text_get(const char* messageId)
{
    if (strcmp(webkitTextDomain, "NODOMAIN") == 0)
        return gettext(messageId);
    else
        return dgettext(webkitTextDomain, messageId);
}
#endif
