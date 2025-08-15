/*
    Copyright (C) 2009-2012 Samsung Electronics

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
#include "ewk_certificate.h"

#if USE(SOUP)
#include "ResourceHandle.h"
#include <libsoup/soup.h>
#endif

#if ENABLE(TIZEN_CERTIFICATE_HANDLING)
#if USE(SOUP)
extern ewk_certificate_confirmation_callback g_certificate_confirmation_callback;
#endif
#endif

void ewk_certificate_confirmation_callback_set(ewk_certificate_confirmation_callback callback)
{
#if ENABLE(TIZEN_CERTIFICATE_HANDLING)
#if USE(SOUP)
    g_certificate_confirmation_callback = callback;

    SoupSession* session = WebCore::ResourceHandle::defaultSession();
    g_object_set(session,
                 SOUP_SESSION_SSL_STRICT, FALSE,
                 0);
#endif /* USE(SOUP) */
#endif /* TIZEN_CERTIFICATE_HANDLING */
}


void ewk_certificate_file_set(const char* file)
{
#if USE(SOUP)
    SoupSession* session = WebCore::ResourceHandle::defaultSession();
    g_object_set(session,
                 SOUP_SESSION_SSL_CA_FILE, file,
                 0);
#endif
}

