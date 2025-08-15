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

#ifndef __MCF_RESOURCEKEYS_H__
#define __MCF_RESOURCEKEYS_H__

/* Key properties(coordination, properties, ) definition */

//static McfLayoutKeyCoordination mcf_layout_key_coordinate[MAX_LAYOUT][MAX_KEY];
//static McfLayoutKeyProperties mcf_layout_key_properties[MAX_KEYSET][MAX_KEY];
//static McfLayoutKeyConfigure mcf_layout_key_configure[MAX_KEYSET][MAX_KEY];
static McfLayoutKeyCoordination mcf_layout_key_coordinate[MAX_LAYOUT][MAX_KEY] = {
    /* fValid, x, y, width, height, addHitX, addHitY, popXOffset, popYOffset, popX, popY, popXWidth, popYHeight */
    /* BASE */
    /* LYT_PORTRAIT_4X4_DEFAULT */
    {
        {TRUE, 0, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_PORTRAIT_4X4_SYM */
    {
        {TRUE, 0, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,  532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120,  532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240,  532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360,  532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,  621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,  710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120,  710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        /*1/4*/ {TRUE, 80, 710 - 440, 89, 87, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_PORTRAIT_4X4_NUMONLY */
    {
        {TRUE, 0, 443 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 443 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 443 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 532 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 532 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 532 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 621 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 621 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 621 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 710 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_DEFAULT},
        {TRUE, 0, 710 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_WITH_VOICE},

        {TRUE, 160, 710 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 710 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* LYT_PORTRAIT_4X4_MONTH */
    {
        {TRUE, 0, 443 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 443 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 443 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 532 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 532 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 532 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 621 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 621 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 621 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 710 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 710 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 710 - 440, 160, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
        },
    /* LYT_PORTRAIT_4X4_IPv6_123 */
    {
        {TRUE, 0, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 443 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 443 - 440, 120, 88 + 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 532 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 621 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 621 - 440, 120, 88 + 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 710 - 440, 120, 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_PORTRAIT_4X4_IPv6_ABC */
    {
        {TRUE, 0, 443 - 440, 120, 118, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 443 - 440, 120, 118, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 443 - 440, 120, 118, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 443 - 440, 120, 88 + 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 561 - 440, 120, 118, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 561 - 440, 120, 118, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 561 - 440, 120, 118, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 621 - 440, 120, 88 + 88, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 678 - 440, 120, 118, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 678 - 440, 120, 118, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 678 - 440, 120, 118, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_PORTRAIT_QTY_DEFAULT */
    {
        {TRUE, 0, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 48, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 96, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 144, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 192, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 288, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 336, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 384, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 432, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 24, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 72, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 168, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 216, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 264, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 312, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 408, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 631 - 440, 72, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 72, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 168, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 216, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 264, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 312, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 408, 631 - 440, 72, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 725 - 440, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 96, 725 - 440, 72, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 168, 725 - 440, 144, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_DEFAULT},
        {TRUE, 312, 725 - 440, 72, 75, 0, 0, 0, 0, -208, -262, 0, 0, SUBLAYOUTID_DEFAULT},

        {TRUE, 168, 725 - 440, 48, 75, 0, 0, 0, 0, -90, -137, 0, 0, SUBLAYOUTID_WITH_VOICE},
        {TRUE, 216, 725 - 440, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_WITH_VOICE},
        {TRUE, 312, 725 - 440, 72, 75, 0, 0, 0, 0, -208, -262, 0, 0, SUBLAYOUTID_WITH_VOICE},

        /*{TRUE, 168, 725 - 440, 54, 75, 0, 0, 0, 0, -163, -305, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 222, 725 - 440, 54, 75, 0, 0, 0, 0, -163, -305, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 276, 725 - 440, 54, 75, 0, 0, 0, 0, -138, -243, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 330, 725 - 440, 54, 75, 0, 0, 0, 0, -208, -262, 0, 0, SUBLAYOUTID_URL},*/
        {TRUE, 168, 725 - 440, 72, 75, 0, 0, 0, 0, -163, -305, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 240, 725 - 440, 48, 75, 0, 0, 0, 0, -163, -305, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 288, 725 - 440, 48, 75, 0, 0, 0, 0, -138, -243, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 336, 725 - 440, 48, 75, 0, 0, 0, 0, -208, -262, 0, 0, SUBLAYOUTID_URL},

        {TRUE, 168, 725 - 440, 72, 75, 0, 0, 0, 0, -163, -305, 0, 0, SUBLAYOUTID_EMAIL},
        {TRUE, 240, 725 - 440, 48, 75, 0, 0, 0, 0, -163, -305, 0, 0, SUBLAYOUTID_EMAIL},
        {TRUE, 288, 725 - 440, 48, 75, 0, 0, 0, 0, -138, -243, 0, 0, SUBLAYOUTID_EMAIL},
        {TRUE, 336, 725 - 440, 48, 75, 0, 0, 0, 0, -208, -262, 0, 0, SUBLAYOUTID_EMAIL},

        {TRUE, 384, 725 - 440, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_PORTRAIT_QTY_KOREAN */
    {
        {TRUE, 0, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 48, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 96, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 144, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 192, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 288, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 336, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 384, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 432, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 24, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 72, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 168, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 216, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 264, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 312, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 408, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 631 - 440, 72, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 72, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 168, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 216, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 264, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 312, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 408, 631 - 440, 72, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 725 - 440, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 96, 725 - 440, 72, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 168, 725 - 440, 144, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 312, 725 - 440, 72, 75, 0, 0, 0, 0, -208, -262, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 384, 725 - 440, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_PORTRAIT_QTY_URL */
    {
        {TRUE, 0, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 48, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 96, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 144, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 192, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 288, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 336, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 384, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 432, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 24, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 72, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 168, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 216, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 264, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 312, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 408, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 631 - 440, 72, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 72, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 168, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 216, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 264, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 312, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 408, 631 - 440, 72, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 725 - 440, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 96, 725 - 440, 72, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 168, 725 - 440, 54, 75, 0, 0, 0, 0, -163, -305, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 222, 725 - 440, 54, 75, 0, 0, 0, 0, -163, -305, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 276, 725 - 440, 54, 75, 0, 0, 0, 0, -138, -243, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 330, 725 - 440, 54, 75, 0, 0, 0, 0, -208, -262, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 384, 725 - 440, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* LYT_PORTRAIT_QTY_EMAIL */
    {
        {TRUE, 0, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 48, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 96, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 144, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 192, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 288, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 336, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 384, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 432, 443 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 24, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 72, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 168, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 216, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 264, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 312, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 408, 537 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 631 - 440, 72, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 72, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 168, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 216, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 264, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 312, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 631 - 440, 48, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 408, 631 - 440, 72, 93, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 725 - 440, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 96, 725 - 440, 72, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 168, 725 - 440, 72, 75, 0, 0, 0, 0, -163, -305, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 725 - 440, 48, 75, 0, 0, 0, 0, -163, -305, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 288, 725 - 440, 48, 75, 0, 0, 0, 0, -138, -243, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 336, 725 - 440, 48, 75, 0, 0, 0, 0, -208, -262, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 384, 725 - 440, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* LYT_PORTRAIT_MOA_KOREAN */
    {
        {TRUE, 0,           3, 36, 57, 0, 0, 0, 0, -0, 40, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 0, 3, 82, 57, 0, 0, 0, 0, -22, 40, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 1, 3, 82, 57, 0, 0, 0, 0, -22, 40, 128, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 2, 3, 82, 57, 0, 0, 0, 0, -22, 40, 128 + 138, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 3, 3, 82, 57, 0, 0, 0, 0, -22, 40, 128 + 138 * 2, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 4, 3, 82, 57, 0, 0, 0, 0, -31, 40, 128 + 138 * 3, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 5, 3, 36, 57, 0, 0, 0, 0, -31, 40, 128 + 138 * 3, 0, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0,           3 + 57 + 75 * 0, 36, 75, 0, 0, 0, 0, -0, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 0, 3 + 57 + 75 * 0, 82, 75, 0, 0, 0, 0, -22, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 1, 3 + 57 + 75 * 0, 82, 75, 0, 0, 0, 0, -22, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 2, 3 + 57 + 75 * 0, 82, 75, 0, 0, 0, 0, -22, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 3, 3 + 57 + 75 * 0, 82, 75, 0, 0, 0, 0, -22, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 4, 3 + 57 + 75 * 0, 82, 75, 0, 0, 0, 0, -31, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 5, 3 + 57 + 75 * 0, 36, 75, 0, 0, 0, 0, -31, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0,           3 + 57 + 75 * 1, 36, 75, 0, 0, 0, 0, -0, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 0, 3 + 57 + 75 * 1, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 1, 3 + 57 + 75 * 1, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 2, 3 + 57 + 75 * 1, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 3, 3 + 57 + 75 * 1, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 4, 3 + 57 + 75 * 1, 82, 75, 0, 0, 0, 0, -31, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 5, 3 + 57 + 75 * 1, 36, 75, 0, 0, 0, 0, -31, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0,           3 + 57 + 75 * 2, 36, 75, 0, 0, 0, 0, -0, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 0, 3 + 57 + 75 * 2, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 1, 3 + 57 + 75 * 2, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 2, 3 + 57 + 75 * 2, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 3, 3 + 57 + 75 * 2, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 4, 3 + 57 + 75 * 2, 117, 75, 0, 0, 0, 0, -31, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0, 3 + 57 + 75 * 3, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 96, 3 + 57 + 75 * 3, 72, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 168, 3 + 57 + 75 * 3, 144, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_DEFAULT},
        {TRUE, 168, 3 + 57 + 75 * 3, 48, 75, 0, 0, 0, 0, -90, -137, 0, 0, SUBLAYOUTID_WITH_VOICE},
        {TRUE, 216, 3 + 57 + 75 * 3, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_WITH_VOICE},

        {TRUE, 312, 3 + 57 + 75 * 3, 72, 75, 0, 0, 0, 0, -70, -70, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 384, 3 + 57 + 75 * 3, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* LYT_PORTRAIT_MOA_KOREAN_TIP */
    {
        {TRUE, 0,           3, 480, 69, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 0, 0},

        {TRUE, 0,           3 + 69, 36, 57, 0, 0, 0, 0, -0, 40, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 0, 3 + 69, 82, 57, 0, 0, 0, 0, -22, 40, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 1, 3 + 69, 82, 57, 0, 0, 0, 0, -22, 40, 128, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 2, 3 + 69, 82, 57, 0, 0, 0, 0, -22, 40, 128 + 138, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 3, 3 + 69, 82, 57, 0, 0, 0, 0, -22, 40, 128 + 138 * 2, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 4, 3 + 69, 82, 57, 0, 0, 0, 0, -31, 40, 128 + 138 * 3, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 5, 3 + 69, 36, 57, 0, 0, 0, 0, -31, 40, 128 + 138 * 3, 0, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0,           3 + 57 + 75 * 0 + 69, 36, 75, 0, 0, 0, 0, -0, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 0, 3 + 57 + 75 * 0 + 69, 82, 75, 0, 0, 0, 0, -22, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 1, 3 + 57 + 75 * 0 + 69, 82, 75, 0, 0, 0, 0, -22, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 2, 3 + 57 + 75 * 0 + 69, 82, 75, 0, 0, 0, 0, -22, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 3, 3 + 57 + 75 * 0 + 69, 82, 75, 0, 0, 0, 0, -22, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 4, 3 + 57 + 75 * 0 + 69, 82, 75, 0, 0, 0, 0, -31, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 5, 3 + 57 + 75 * 0 + 69, 36, 75, 0, 0, 0, 0, -31, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0,           3 + 57 + 75 * 1 + 69, 36, 75, 0, 0, 0, 0, -0, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 0, 3 + 57 + 75 * 1 + 69, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 1, 3 + 57 + 75 * 1 + 69, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 2, 3 + 57 + 75 * 1 + 69, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 3, 3 + 57 + 75 * 1 + 69, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 4, 3 + 57 + 75 * 1 + 69, 82, 75, 0, 0, 0, 0, -31, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 5, 3 + 57 + 75 * 1 + 69, 36, 75, 0, 0, 0, 0, -31, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0,           3 + 57 + 75 * 2 + 69, 36, 75, 0, 0, 0, 0, -0, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 0, 3 + 57 + 75 * 2 + 69, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 1, 3 + 57 + 75 * 2 + 69, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 2, 3 + 57 + 75 * 2 + 69, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 3, 3 + 57 + 75 * 2 + 69, 82, 75, 0, 0, 0, 0, -22, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 36 + 82 * 4, 3 + 57 + 75 * 2 + 69, 117, 75, 0, 0, 0, 0, -31, -23, 0, 0, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0, 3 + 57 + 75 * 3 + 69, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 96, 3 + 57 + 75 * 3 + 69, 72, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 168, 3 + 57 + 75 * 3 + 69, 144, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_DEFAULT},
        {TRUE, 168, 3 + 57 + 75 * 3 + 69, 48, 75, 0, 0, 0, 0, -90, -137, 0, 0, SUBLAYOUTID_WITH_VOICE},
        {TRUE, 216, 3 + 57 + 75 * 3 + 69, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_WITH_VOICE},

        {TRUE, 312, 3 + 57 + 75 * 3 + 69, 72, 75, 0, 0, 0, 0, -70, -70, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 384, 3 + 57 + 75 * 3 + 69, 96, 75, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* LYT_PORTRAIT_MOA_MULTITOUCH */
    {

        /*{TRUE, 0, 831 - 471, 480, 40, 0, 0, 0, 0, 0, 0, 0, 0},
        {TRUE, 10, 836 - 471, 300, 40, 0, 0, 0, 0, 0, 0, 0, 0},*/

        {TRUE, 6, 13, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 84, 13, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 162, 13, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 13, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 318, 13, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 13, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 6, 107, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 84, 107, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 162, 107, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 107, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 318, 107, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 107, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 6, 200, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 84, 200, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 162, 200, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 200, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 318, 200, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 200, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 6, 294, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 84, 294, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 162, 294, 164, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        //{TRUE, 240, 200, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 318, 294, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 294, 74, 80, 3, 3, 8, 5, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* LYT_LANDSCAPE_QTY_DEFAULT */
    {
        {TRUE, 0, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 80, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 480, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 560, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 640, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 720, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 40, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 280, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 440, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 520, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 680, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 337 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 280, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 440, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 520, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 680, 337 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 240, 408 - 192, 320, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_DEFAULT},
        {TRUE, 560, 408 - 192, 120, 71, 0, 0, 0, 0, -180, -270, 0, 0, SUBLAYOUTID_DEFAULT},

        {TRUE, 240, 408 - 192, 80, 71, 0, 0, 0, 0, -90, -137, 0, 0, SUBLAYOUTID_WITH_VOICE},
        {TRUE, 320, 408 - 192, 240, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_WITH_VOICE},
        {TRUE, 560, 408 - 192, 120, 71, 0, 0, 0, 0, -180, -270, 0, 0, SUBLAYOUTID_WITH_VOICE},

        /*{TRUE, 240, 408 - 192, 110, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 350, 408 - 192, 110, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 460, 408 - 192, 110, 71, 0, 0, 0, 0, -120, -248 , 0, 0, SUBLAYOUTID_URL},
        {TRUE, 570, 408 - 192, 110, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_URL},*/
        {TRUE, 240, 408 - 192, 200, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 440, 408 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 520, 408 - 192, 80, 71, 0, 0, 0, 0, -130, -248, 0, 0, SUBLAYOUTID_URL},
        {TRUE, 600, 408 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_URL},

        {TRUE, 240, 408 - 192, 200, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_EMAIL},
        {TRUE, 440, 408 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_EMAIL},
        {TRUE, 520, 408 - 192, 80, 71, 0, 0, 0, 0, -130, -248, 0, 0, SUBLAYOUTID_EMAIL},
        {TRUE, 600, 408 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_EMAIL},

        {TRUE, 680, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* LYT_LANDSCAPE_QTY_KOREAN */
    {
        {TRUE, 0, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 80, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 480, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 560, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 640, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 720, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 40, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 280, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 440, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 520, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 680, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 337 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 280, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 440, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 520, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 680, 337 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 240, 408 - 192, 320, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 560, 408 - 192, 120, 71, 0, 0, 0, 0, -180, -270, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 680, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* LYT_LANDSCAPE_QTY_URL */
    {
        {TRUE, 0, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 80, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 480, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 560, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 640, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 720, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 40, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 280, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 440, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 520, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 680, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 337 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 280, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 440, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 520, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 680, 337 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 408 - 192, 110, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 350, 408 - 192, 110, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 460, 408 - 192, 110, 71, 0, 0, 0, 0, -120, -248 , 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 570, 408 - 192, 110, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 680, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* LYT_LANDSCAPE_QTY_EMAIL */
    {
        {TRUE, 0, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 80, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 160, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 320, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 480, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 560, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 640, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 720, 195 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 40, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 280, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 440, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 520, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 680, 266 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 337 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 280, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 360, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 440, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 520, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 337 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 680, 337 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 120, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 240, 408 - 192, 200, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 440, 408 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 520, 408 - 192, 80, 71, 0, 0, 0, 0, -130, -248, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 408 - 192, 80, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 680, 408 - 192, 120, 71, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* LYT_LANDSCAPE_4X4_NUM */
    {
        {TRUE, 100, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 300, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 500, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 100, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 300, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 500, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 100, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 300, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 500, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 100, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_DEFAULT},
        {TRUE, 100, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_WITH_VOICE},

        {TRUE, 300, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 500, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_LANDSCAPE_4X4_TELEPHONE */
    {
        {TRUE, 0,   195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,   266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,   337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,   408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_LANDSCAPE_4X4_IPv6_123 */
    {
        {TRUE, 0,   195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 195 - 192, 200, 70 * 2, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,   266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,   337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 337 - 192, 200, 70 * 2, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,   408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_LANDSCAPE_4X4_IPv6_ABC */
    {
        {TRUE, 0,   195 - 192, 200, 94, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 195 - 192, 200, 94, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 195 - 192, 200, 94, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 195 - 192, 200, 142, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,   290 - 192, 200, 94, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 290 - 192, 200, 94, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 290 - 192, 200, 94, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 600, 338 - 192, 200, 142, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 0,   385 - 192, 200, 94, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 200, 385 - 192, 200, 94, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 400, 385 - 192, 200, 94, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_LANDSCAPE_4X4_NUMONLY */
    {
        {TRUE, 100, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 300, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 500, 195 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 100, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 300, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 500, 266 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 100, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 300, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 500, 337 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 100, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_DEFAULT},
        {TRUE, 100, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_WITH_VOICE},

        {TRUE, 300, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 500, 408 - 192, 200, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* LYT_LANDSCAPE_MOA_KOREAN */
    {
        {TRUE, 1,           3, 110, 45, 0, 0, 0, 0, -0, 40, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 0, 3, 116, 45, 0, 0, 0, 0, -22, 40, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 1, 3, 116, 45, 0, 0, 0, 0, -22, 40, 160, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 2, 3, 116, 45, 0, 0, 0, 0, -22, 40, 160 + 170, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 3, 3, 116, 45, 0, 0, 0, 0, -22, 40, 160 + 170 * 2, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 4, 3, 116, 45, 0, 0, 0, 0, -31, 40, 160 + 170 * 3, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 5, 3, 110, 45, 0, 0, 0, 0, -31, 40, 160 + 170 * 3, 0, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0,           3 + 45 + 60 * 0, 110, 60, 0, 0, 0, 0, -0, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 0, 3 + 45 + 60 * 0, 116, 60, 0, 0, 0, 0, -22, -19, 0, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 1, 3 + 45 + 60 * 0, 116, 60, 0, 0, 0, 0, -22, -19, 160, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 2, 3 + 45 + 60 * 0, 116, 60, 0, 0, 0, 0, -22, -19, 160 + 170, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 3, 3 + 45 + 60 * 0, 116, 60, 0, 0, 0, 0, -22, -19, 160 + 170 * 2, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 4, 3 + 45 + 60 * 0, 116, 60, 0, 0, 0, 0, -31, -19, 160 + 170 * 3, 0, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 5, 3 + 45 + 60 * 0, 110, 60, 0, 0, 0, 0, -31, -19, 160 + 170 * 3, 0, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0,           3 + 45 + 60 * 1, 110, 60, 0, 0, 0, 0, -0, -23, 0, 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 0, 3 + 45 + 60 * 1, 116, 60, 0, 0, 0, 0, -22, -23, 0, 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 1, 3 + 45 + 60 * 1, 116, 60, 0, 0, 0, 0, -22, -23, 160, 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 2, 3 + 45 + 60 * 1, 116, 60, 0, 0, 0, 0, -22, -23, 160 + 170, 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 3, 3 + 45 + 60 * 1, 116, 60, 0, 0, 0, 0, -22, -23, 160 + 170 * 2, 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 4, 3 + 45 + 60 * 1, 116, 60, 0, 0, 0, 0, -31, -23, 160 + 170 * 3, 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 5, 3 + 45 + 60 * 1, 110, 60, 0, 0, 0, 0, -31, -23, 160 + 170 * 3, 110, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0,           3 + 45 + 60 * 2, 110, 60, 0, 0, 0, 0, -0, -23, 0, 110 + 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 0, 3 + 45 + 60 * 2, 116, 60, 0, 0, 0, 0, -22, -23, 0, 110 + 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 1, 3 + 45 + 60 * 2, 116, 60, 0, 0, 0, 0, -22, -23, 160, 110 + 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 2, 3 + 45 + 60 * 2, 116, 60, 0, 0, 0, 0, -22, -23, 160 + 170, 110 + 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 3, 3 + 45 + 60 * 2, 116, 60, 0, 0, 0, 0, -22, -23, 160 + 170 * 2, 110 + 110, SUBLAYOUTID_NONE, 0, -20},
        {TRUE, 110 + 116 * 4, 3 + 45 + 60 * 2, 226, 60, 0, 0, 0, 0, -31, -23, 160 + 170 * 3, 110 + 110, SUBLAYOUTID_NONE, 0, -20},

        {TRUE, 0, 3 + 45 + 60 * 3, 150, 60, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 150, 3 + 45 + 60 * 3, 100, 60, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {TRUE, 250, 3 + 45 + 60 * 3, 300, 60, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_DEFAULT},
        {TRUE, 250, 3 + 45 + 60 * 3, 50, 60, 0, 0, 0, 0, -90, -137, 0, 0, SUBLAYOUTID_WITH_VOICE},
        {TRUE, 300, 3 + 45 + 60 * 3, 250, 60, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_WITH_VOICE},

        {TRUE, 550, 3 + 45 + 60 * 3, 100, 60, 0, 0, 0, 0, -40, -70, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 650, 3 + 45 + 60 * 3, 150, 60, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* POPUP_SIDE_LEFT */
    {
        {TRUE, 0, 0, 62, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 31, 0},
        {TRUE, 63, 0, 62, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -31, 0},
        {TRUE, 0, 59, 62, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 31, -59},
        {TRUE, 63, 59, 62, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -31, -59},

        {FALSE,},
    },
    /* POPUP_SIDE_RIGHT */
    {
        {TRUE, 0, 0, 65, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 48, 0},
        {TRUE, 65, 0, 65, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -3, 0},
        {TRUE, 0, 59, 65, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 48, -59},
        {TRUE, 65, 59, 65, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -3, -59},

        {FALSE,},
    },
    /* POPUP_CENTER */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* POPUP_SIDE_LEFT */
    {
        {TRUE, 0, 0, 80, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 14, 0},
        {TRUE, 80, 0, 80, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -61, 0},
        {TRUE, 0, 55, 80, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 14, -55},
        {TRUE, 80, 55, 80, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -61, -55},

        {FALSE,},
    },
    /* POPUP_SIDE_RIGHT */
    {
        {TRUE, 0, 0, 80, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 50, 0},
        {TRUE, 80, 0, 80, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -5, 0},
        {TRUE, 0, 55, 80, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 50, -55},
        {TRUE, 80, 55, 80, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -5, -55},

        {FALSE,},
    },
    /* POPUP_CENTER */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* POPUP_PUNCTUATION */
    {
        {TRUE, 112 - 107, 464 - 459, 58, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 170 - 107, 464 - 459, 58, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 228 - 107, 464 - 459, 58, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 286 - 107, 464 - 459, 58, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 344 - 107, 464 - 459, 58, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 402 - 107, 464 - 459, 58, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 112 - 107, 544 - 459, 58, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 170 - 107, 544 - 459, 58, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 228 - 107, 544 - 459, 58 * 2, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 344 - 107, 544 - 459, 58 * 2, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 112 - 107, 624 - 459, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 199 - 107, 624 - 459, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 286 - 107, 624 - 459, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 373 - 107, 624 - 459, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* POPUP_KOREAN_PUNCTUATION */
    {
        {TRUE, 112 - 107, 544 - 539, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 199 - 107, 544 - 539, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 286 - 107, 544 - 539, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 373 - 107, 544 - 539, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 112 - 107, 624 - 539, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 199 - 107, 624 - 539, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 286 - 107, 624 - 539, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 373 - 107, 624 - 539, 87, 80, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* POPUP_URL */
    {
        {TRUE, 135 - 130, 480 - 475, 140, 56, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 275 - 130, 480 - 475, 140, 56, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 135 - 130, 536 - 475, 140, 56, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 275 - 130, 536 - 475, 140, 56, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 135 - 130, 592 - 475, 140, 56, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 275 - 130, 592 - 475, 140, 56, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 135 - 130, 648 - 475, 140, 56, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 275 - 130, 648 - 475, 140, 56, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* POPUP_SCENETEXT */
    {
        {TRUE, 5, 5, 109, 112, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 114, 5, 109, 112, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },
    /* POPUP_MOEUM */
    {
        {TRUE, 0, 0, 70, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 70, 0, 70, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},
        {TRUE, 140, 0, 70, 70, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE},

        {FALSE,},
    },

    /* PORTRAIT_MOAKEY_POPUP_Q */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_W */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_E */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_R */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_T */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },

    /* PORTRAIT_MOAKEY_POPUP_A */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_S */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_D */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_F */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_G */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },

    /* PORTRAIT_MOAKEY_POPUP_Z */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_X */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_C */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },
    /* PORTRAIT_MOAKEY_POPUP_V */
    {
        {TRUE, 0, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, 0},
        {TRUE, 69, 0, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, 0},
        {TRUE, 0, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 35, -59},
        {TRUE, 69, 59, 69, 59, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -33, -59},

        {FALSE,},
    },

    /* LANDSCAPE_MOAKEY_POPUP_Q */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_W */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_E */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_R */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_T */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },

    /* LANDSCAPE_MOAKEY_POPUP_A */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_S */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_D */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_F */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_G */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },

    /* LANDSCAPE_MOAKEY_POPUP_Z */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_X */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_C */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
    /* LANDSCAPE_MOAKEY_POPUP_V */
    {
        {TRUE, 0, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, 0},
        {TRUE, 85, 0, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, 0},
        {TRUE, 0, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, 41, -55},
        {TRUE, 85, 55, 85, 55, 0, 0, 0, 0, 0, 0, 0, 0, SUBLAYOUTID_NONE, -44, -55},

        {FALSE,},
    },
};

#define KEY_CONFIGURE_PHASE
const McfLayoutKeyConfigure mcf_layout_key_configure[MAX_KEYSET][MAX_KEY] = {
    /* fValid, buttonType, keyType, popupType, fUsePreviewZoom, fChangable, fEnable, popupNum */

    /* KEYSET_PORTRAIT_4X4_ENGLISH */
#include "mcfresource-port-4x4-english.h"
    ,
    /* KEYSET_PORTRAIT_4X4_NUM */
#include "mcfresource-port-4x4-num.h"
    ,
    /* KEYSET_PORTRAIT_4X4_SYM_1 */
#include "mcfresource-port-4x4-sym1.h"
    ,
    /* KEYSET_PORTRAIT_4X4_SYM_2 */
#include "mcfresource-port-4x4-sym2.h"
    ,
    /* KEYSET_PORTRAIT_4X4_SYM_3 */
#include "mcfresource-port-4x4-sym3.h"
    ,
    /* KEYSET_PORTRAIT_4X4_SYM_4 */
#include "mcfresource-port-4x4-sym4.h"
    ,
    /* KEYSET_PORTRAIT_4X4_SYM_5 */
#include "mcfresource-port-4x4-sym5.h"
    ,
    /* KEYSET_PORTRAIT_4X4_TELEPHONE */
#include "mcfresource-port-4x4-telephone.h"
    ,
    /* KEYSET_PORTRAIT_4X4_URL */
#include "mcfresource-port-4x4-url.h"
    ,
    /* KEYSET_PORTRAIT_4X4_EMAIL */
#include "mcfresource-port-4x4-email.h"
    ,
    /* KEYSET_PORTRAIT_4X4_IPv6_123 */
#include "mcfresource-port-4x4-ipv6-123.h"
    ,
    /* KEYSET_PORTRAIT_4X4_IPv6_ABC */
#include "mcfresource-port-4x4-ipv6-abc.h"
    ,
    /* KEYSET_PORTRAIT_4X4_NUMONLY */
#include "mcfresource-port-4x4-numonly.h"
    ,
    /* KEYSET_PORTRAIT_4X4_MONTH */
#include "mcfresource-port-4x4-month.h"
    ,
    /* KEYSET_PORTRAIT_QTY_ENGLISH */
#include "mcfresource-port-qty-english.h"
    ,
    /* KEYSET_PORTRAIT_QTY_URL*/
#include "mcfresource-port-qty-url.h"
    ,
    /* KEYSET_PORTRAIT_QTY_EMAIL*/
#include "mcfresource-port-qty-email.h"
    ,
    /* KEYSET_PORTRAIT_QTY_SYM_1*/
#include "mcfresource-port-qty-sym1.h"
    ,
    /* KEYSET_PORTRAIT_QTY_SYM_2*/
#include "mcfresource-port-qty-sym2.h"
    ,
    /* KEYSET_PORTRAIT_QTY_SYM_3*/
#include "mcfresource-port-qty-sym3.h"
    ,
    /* KEYSET_PORTRAIT_QTY_SYM_4*/
#include "mcfresource-port-qty-sym4.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_ENGLISH */
#include "mcfresource-land-qty-english.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_URL */
#include "mcfresource-land-qty-url.h"
    ,  
    /* KEYSET_LANDSCAPE_QTY_EMAIL */
#include "mcfresource-land-qty-email.h"
    , 
    /* KEYSET_LANDSCAPE_QTY_SYM_1*/
#include "mcfresource-land-qty-sym1.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_SYM_2*/
#include "mcfresource-land-qty-sym2.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_SYM_3*/
#include "mcfresource-land-qty-sym3.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_SYM_4*/
#include "mcfresource-land-qty-sym4.h"
    ,
    /* KEYSET_LANDSCAPE_4X4_NUM*/
#include "mcfresource-land-4x4-num.h"
    ,
    /* KEYSET_LANDSCAPE_4X4_IPv6_123*/
#include "mcfresource-land-4x4-ipv6-123.h"
    ,
    /* KEYSET_LANDSCAPE_4X4_IPv6_ABC*/
#include "mcfresource-land-4x4-ipv6-abc.h"
    ,
    /* KEYSET_LANDSCAPE_4X4_NUMONLY*/
#include "mcfresource-land-4x4-numonly.h"
    ,
    /* KEYSET_LANDSCAPE_4X4_MONTH*/
#include "mcfresource-land-4x4-month.h"
    ,
    /* KEYSET_PORTRAIT_QTY_KOREAN */
#include "mcfresource-port-qty-korean.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_KOREAN */
#include "mcfresource-land-qty-korean.h"
    ,
    /* KEYSET_PORTRAIT_CJI_KOREAN */
#include "mcfresource-port-cji-korean.h"
    ,
    /* KEYSET_PORTRAIT_MOA_KOREAN */
#include "mcfresource-port-moa-korean.h"
    ,
    /* KEYSET_PORTRAIT_MOA_KOREAN_TIP */
#include "mcfresource-port-moa-korean-tip.h"
    ,
    /* KEYSET_PORTRAIT_MOA_DRAG_KOREAN */
#include "mcfresource-port-moa-drag-korean.h"
    ,
    /* KEYSET_PORTRAIT_MOA_DRAG_KOREAN_TIP */
#include "mcfresource-port-moa-drag-korean-tip.h"
    ,
    /* KEYSET_PORTRAIT_MOA_MULTITOUCH */
#include "mcfresource-port-moa-multitouch.h"
    ,
    /* KEYSET_LAND_MOA_KOREAN */
#include "mcfresource-land-moa-korean.h"
    ,
    /* KEYSET_LAND_MOA_DRAG_KOREAN */
#include "mcfresource-land-moa-drag-korean.h"
    ,
    /* KEYSET_PORTRAIT_4x4_POPUP*/
#include "mcfresource-popup.h"

};

#undef KEY_CONFIGURE_PHASE

#ifdef ENABLE_RESOURCE_DATA_FILE
#define KEY_PROPERTIES_FILE "/usr/share/isf/ise/" ISE_NAME "/layoutprop.dat"
#else

#define KEY_PROPERTIES_PHASE
const McfLayoutKeyProperties mcf_layout_key_properties[MAX_KEYSET][MAX_KEY] = {
    /* fValid, labelCnt, label, labelPropId, imgPath, keyValueCnt, keyValue, keyEvent, longKeyValue, longKeyEvent, userLabel,  userKeyValue,  userKeyEvent, */
    /* KEYSET_PORTRAIT_4X4_ENGLISH */
#include "mcfresource-port-4x4-english.h"
    ,
    /* KEYSET_PORTRAIT_4X4_NUM */
#include "mcfresource-port-4x4-num.h"
    ,
    /* KEYSET_PORTRAIT_4X4_SYM_1 */
#include "mcfresource-port-4x4-sym1.h"
    ,
    /* KEYSET_PORTRAIT_4X4_SYM_2 */
#include "mcfresource-port-4x4-sym2.h"
    ,
    /* KEYSET_PORTRAIT_4X4_SYM_3 */
#include "mcfresource-port-4x4-sym3.h"
    ,
    /* KEYSET_PORTRAIT_4X4_SYM_4 */
#include "mcfresource-port-4x4-sym4.h"
    ,
    /* KEYSET_PORTRAIT_4X4_SYM_5 */
#include "mcfresource-port-4x4-sym5.h"
    ,
    /* KEYSET_PORTRAIT_4X4_TELEPHONE */
#include "mcfresource-port-4x4-telephone.h"
    ,
    /* KEYSET_PORTRAIT_4X4_URL */
#include "mcfresource-port-4x4-url.h"
    ,
    /* KEYSET_PORTRAIT_4X4_EMAIL */
#include "mcfresource-port-4x4-email.h"
    ,
    /* KEYSET_PORTRAIT_4X4_IPv6_123 */
#include "mcfresource-port-4x4-ipv6-123.h"
    ,
    /* KEYSET_PORTRAIT_4X4_IPv6_ABC */
#include "mcfresource-port-4x4-ipv6-abc.h"
    ,
    /* KEYSET_PORTRAIT_4X4_NUMONLY */
#include "mcfresource-port-4x4-numonly.h"
    ,
    /* KEYSET_PORTRAIT_4X4_MONTH */
#include "mcfresource-port-4x4-month.h"
    ,
    /* KEYSET_PORTRAIT_QTY_ENGLISH */
#include "mcfresource-port-qty-english.h"
    ,
    /* KEYSET_PORTRAIT_QTY_URL*/
#include "mcfresource-port-qty-url.h"
    ,
    /* KEYSET_PORTRAIT_QTY_EMAIL*/
#include "mcfresource-port-qty-email.h"
    ,
    /* KEYSET_PORTRAIT_QTY_SYM_1*/
#include "mcfresource-port-qty-sym1.h"
    ,
    /* KEYSET_PORTRAIT_QTY_SYM_2*/
#include "mcfresource-port-qty-sym2.h"
    ,
    /* KEYSET_PORTRAIT_QTY_SYM_3*/
#include "mcfresource-port-qty-sym3.h"
    ,
    /* KEYSET_PORTRAIT_QTY_SYM_4*/
#include "mcfresource-port-qty-sym4.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_ENGLISH */
#include "mcfresource-land-qty-english.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_URL */
#include "mcfresource-land-qty-url.h"
    ,  
    /* KEYSET_LANDSCAPE_QTY_EMAIL */
#include "mcfresource-land-qty-email.h"
    , 
    /* KEYSET_LANDSCAPE_QTY_SYM_1*/
#include "mcfresource-land-qty-sym1.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_SYM_2*/
#include "mcfresource-land-qty-sym2.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_SYM_3*/
#include "mcfresource-land-qty-sym3.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_SYM_4*/
#include "mcfresource-land-qty-sym4.h"
    ,
    /* KEYSET_LANDSCAPE_4X4_NUM*/
#include "mcfresource-land-4x4-num.h"
    ,
    /* KEYSET_LANDSCAPE_4X4_IPv6_123*/
#include "mcfresource-land-4x4-ipv6-123.h"
    ,
    /* KEYSET_LANDSCAPE_4X4_IPv6_ABC*/
#include "mcfresource-land-4x4-ipv6-abc.h"
    ,
    /* KEYSET_LANDSCAPE_4X4_NUMONLY*/
#include "mcfresource-land-4x4-numonly.h"
    ,
    /* KEYSET_LANDSCAPE_4X4_MONTH*/
#include "mcfresource-land-4x4-month.h"
    ,
    /* KEYSET_PORTRAIT_QTY_KOREAN */
#include "mcfresource-port-qty-korean.h"
    ,
    /* KEYSET_LANDSCAPE_QTY_KOREAN */
#include "mcfresource-land-qty-korean.h"
    ,
    /* KEYSET_PORTRAIT_CJI_KOREAN */
#include "mcfresource-port-cji-korean.h"
    ,  
    /* KEYSET_PORTRAIT_MOA_KOREAN */
#include "mcfresource-port-moa-korean.h"
    ,
    /* KEYSET_PORTRAIT_MOA_KOREAN_TIP */
#include "mcfresource-port-moa-korean-tip.h"
    ,
    /* KEYSET_PORTRAIT_MOA_DRAG_KOREAN */
#include "mcfresource-port-moa-drag-korean.h"
    ,
    /* KEYSET_PORTRAIT_MOA_DRAG_KOREAN_TIP */
#include "mcfresource-port-moa-drag-korean-tip.h"
    ,
    /* KEYSET_PORTRAIT_MOA_MULTITOUCH */
#include "mcfresource-port-moa-multitouch.h"
    ,  
    /* KEYSET_LAND_MOA_KOREAN */
#include "mcfresource-land-moa-korean.h"
    ,
    /* KEYSET_LAND_MOA_DRAG_KOREAN */
#include "mcfresource-land-moa-drag-korean.h"
    ,
    /* KEYSET_PORTRAIT_4x4_POPUP*/
#include "mcfresource-popup.h"
};
#undef KEY_PROPERTIES_PHASE
#endif

#endif
