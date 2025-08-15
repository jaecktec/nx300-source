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

//#include <gdk/gdk.h>
//#include <gtk/gtk.h>
//#include <gtk/gtkkeysound.h>
//#include <gtk/gtksvibe.h>

#include "mcfutils.h"
#include "mcfdebug.h"

#include <stdarg.h>

#include <Ecore.h>
#include <Ecore_X.h>
#include <Ecore_Evas.h>

#include <svi.h>
int handle = 0;

#include <dlog.h>
#ifndef LOG_TAG
#define LOG_TAG "ISE"
#endif

//#define AQUILA_HAPTIC
#ifdef AQUILA_HAPTIC
#include <devman_haptic.h>
int haptic_handle = 0;
#endif

using namespace mcf;

static Eina_Bool _get_default_zone_geometry_info (Ecore_X_Window root, mcfuint *x, mcfuint *y, mcfuint *w, mcfuint *h)
{
    Ecore_X_Atom zone_geometry_atom;
    Ecore_X_Window default_zone;
    Ecore_X_Window* zone_lists;
    mcfint num_zone_lists;
    mcfint num_ret;
    Eina_Bool ret;

    zone_geometry_atom = ecore_x_atom_get("_E_ILLUME_ZONE_GEOMETRY");
    if (!zone_geometry_atom) {
        /* Error... */
        return EINA_FALSE;
    }

    mcfuint geom[4];
    num_zone_lists = ecore_x_window_prop_window_list_get(root, ECORE_X_ATOM_E_ILLUME_ZONE_LIST, &zone_lists);
    if (num_zone_lists > 0) {
        num_ret = ecore_x_window_prop_card32_get(zone_lists[0], zone_geometry_atom, geom, 4);
        if (num_ret == 4) {
            if (x) *x = geom[0];
            if (y) *y = geom[1];
            if (w) *w = geom[2];
            if (h) *h = geom[3];
            ret = EINA_TRUE;
        } else {
            ret = EINA_FALSE;
        }
    } else {
        /* if there is no zone available */
        ret = EINA_FALSE;
    }

    if (zone_lists) {
        /* We must free zone_lists */
        free (zone_lists);
    }

    return ret;
}

/* FIXME : Currently the screen resolution is locally cached, should be updated when it gets changed */
mcfboolean
CMCFUtilsImplLinux::get_screen_resolution(mcfint *x, mcfint *y) {
    MCF_DEBUG();
    //*x = gdk_screen_get_width(gdk_screen_get_default());
    //*y = gdk_screen_get_height(gdk_screen_get_default());
    static Evas_Coord scr_w = 0, scr_h = 0;
    if(scr_w == 0 || scr_h == 0) {
        mcfuint w, h;
        if(_get_default_zone_geometry_info(ecore_x_window_root_first_get(), NULL, NULL, &w, &h)) {
            scr_w = w;
            scr_h = h;
        } else {
            ecore_x_window_size_get(ecore_x_window_root_first_get(), &scr_w, &scr_h);
        }
    }
    if(x && y) {
        *x = scr_w;
        *y = scr_h;
    }
    return TRUE;
}

mcfboolean
CMCFUtilsImplLinux::play_sound(const mcfchar* sndPath) {
    MCF_DEBUG();

    //svi_play (handle, SVI_VIB_NONE, SVI_SND_TOUCH_SIP);
    /* Fix me */
    //gtk_touch_sound_play(TOUCH_SOUND_TAP_TOUCH);
    return TRUE;
}

mcfboolean
CMCFUtilsImplLinux::play_sound(const mcf8 predefinedIdx) {
    MCF_DEBUG();

    int r = svi_play_sound (handle, SVI_SND_TOUCH_SIP);
    //gtk_touch_sound_play(predefinedIdx);
    if (r != SVI_SUCCESS) {
        LOGD("Cannot play sound : %d\n", handle);
    } else {
        LOGD("SOUND PLAY SUCCESSFUL : %d\n", handle);
    }
    return TRUE;
}

mcfboolean
CMCFUtilsImplLinux::play_vibration(const mcf8 predefinedIdx, const mcflong duration) {
    MCF_DEBUG();
    //gtk_svibe_touch_play(static_cast<GtkSvibeEffectType>(predefinedIdx));

    int r = svi_play_vib (handle, SVI_VIB_TOUCH_SIP);
    if (r != SVI_SUCCESS) {
        LOGD("Cannot play vibration. : %d\n", handle);
    } else {
        LOGD("VIBRATION PLAY SUCCESSFUL : %d\n", handle);
    }

#ifdef AQUILA_HAPTIC
    if (haptic_handle >= 0) {
        device_haptic_play_monotone(haptic_handle , duration);
    }
#endif

    return TRUE;
}

mcfboolean
CMCFUtilsImplLinux::open_devices() {
    MCF_DEBUG();

#ifdef AQUILA_HAPTIC
    haptic_handle = device_haptic_open(DEV_IDX_0, 0);
#endif
    int r = svi_init(&handle); //Initialize SVI

    if (r != SVI_SUCCESS) {
        LOGD("SVI INITIALIZATION FAILED : %d\n", handle);
    } else {
        LOGD("SVI INITIALIZATION SUCCESSFUL : %d\n", handle);
    }

    return TRUE;
}

mcfboolean
CMCFUtilsImplLinux::close_devices() {
    MCF_DEBUG();

#ifdef AQUILA_HAPTIC
    if (haptic_handle >= 0) {
        device_haptic_close(haptic_handle);
    }
#endif
    svi_fini(handle); //If initialization is failed, finalize SVI directly


    return TRUE;
}

mcfint CMCFUtilsImplLinux::log(const mcfchar *msg)
{
    MCF_DEBUG();
    mcfint ret = 0;

    LOGD("%s", msg);

    return ret;
}

/*
mcfboolean
CMCFUtilsImplLinux::find_first_file(FILEFINDINFO &sFileFindInfo, const mcfchar *szSuffix, const mcfchar *szDirPath)
{
    mcfboolean bSuccess = false;

    sFileFindInfo.Uninitialize();

    sFileFindInfo.pDirInfo = opendir(szDirPath);
    if(sFileFindInfo.pDirInfo) {   
        mcfboolean bEnd = false;
        while(!bEnd) {
            struct dirent *pDirEnt = readdir(sFileFindInfo.pDirInfo);
            if(NULL == pDirEnt) {
                bEnd = true;
            } else {
                if(szSuffix) {
                    if(strlen(szSuffix) <= strlen(pDirEnt->d_name)) {
                        if(strcmp(pDirEnt->d_name + strlen(pDirEnt->d_name) - strlen(szSuffix), szSuffix) == 0) {
                            bSuccess = true;
                            sFileFindInfo.pDirEnt = pDirEnt;
                            bEnd = true;
                        }
                    }
                } else {
                    bSuccess = true;
                    sFileFindInfo.pDirEnt = pDirEnt;
                    bEnd = true;
                }
            }
        }
    }   

    return bSuccess;
}

mcfboolean
CMCFUtilsImplLinux::find_next_file(FILEFINDINFO &sFileFindInfo, const mcfchar *szSuffix)
{
    mcfboolean bSuccess = false;

    if(sFileFindInfo.pDirInfo) {
        mcfboolean bEnd = false;
        while(!bEnd) {
            struct dirent *pDirEnt = readdir(sFileFindInfo.pDirInfo);
            if(NULL == pDirEnt) {
                bEnd = true;
            } else {
                if(szSuffix) {
                    if(strlen(szSuffix) <= strlen(pDirEnt->d_name)) {
                        if(strcmp(pDirEnt->d_name + strlen(pDirEnt->d_name) - strlen(szSuffix), szSuffix) == 0) {
                            bSuccess = true;
                            sFileFindInfo.pDirEnt = pDirEnt;
                            bEnd = true;
                        }
                    }
                } else {
                    bSuccess = true;
                    sFileFindInfo.pDirEnt = pDirEnt;
                    bEnd = true;
                }
            }
        }
    }

    return bSuccess;
}
*/
