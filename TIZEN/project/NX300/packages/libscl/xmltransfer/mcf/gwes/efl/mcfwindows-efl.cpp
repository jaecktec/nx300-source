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

#include "mcfwindows-efl.h"
#include "mcfdebug.h"
#include "mcfcontroller.h"
#include "mcfcontext.h"
#include "mcfresourcecache.h"
#include "mcfuibuilder.h"
#include "mcfwindows.h"

#include <Elementary.h>
#include <Ecore_X.h>
#include <malloc.h>
#include <X11/Xlib.h>

using namespace mcf;

Ecore_X_Atom ATOM_WM_CLASS = 0;

void release_all(Evas_Object *win);

#include "mcfgraphics-efl.h"
#include <utilX.h>
#ifdef TEST_NEWBACKEND
#include <Ecore_Evas.h>
#include <Ecore.h>
#include <vector>
extern std::vector<ImageCache> g_ImageCache;
extern std::vector<TextCache> g_TextCache;
#else
#endif

/**
 * Constructor
 */
CMCFWindowsImplEfl::CMCFWindowsImplEfl()
{
    MCF_DEBUG();
    /* Initializes all window resources */
    ATOM_WM_CLASS = ecore_x_atom_get("WM_CLASS");
}

/**
 * De-constructor
 */
CMCFWindowsImplEfl::~CMCFWindowsImplEfl()
{
    MCF_DEBUG();
}


/**
 * Create a content window and binds it into given parent window as a child
 */
mcfwindow
CMCFWindowsImplEfl::create_base_window(const mcfwindow parentWnd, McfWindowContext *winCtx, const mcf16 width, const mcf16 height)
{
    MCF_DEBUG();

    mcfwindow ret = MCFWINDOW_INVALID;

    if(winCtx) {
        winCtx->etcInfoPtr = NULL;
        winCtx->window = parentWnd;

#ifndef APPLY_WINDOW_MANAGER_CHANGE
        ecore_x_icccm_name_class_set(elm_win_xwindow_get(static_cast<Evas_Object*>(parentWnd)), "Virtual Keyboard", "ISF" );

        set_window_accepts_focus(parentWnd, FALSE);
#else
        if(parentWnd) {
            evas_object_show((Evas_Object*)parentWnd);
            //elm_win_keyboard_mode_set((Evas_Object*)parentWnd, ELM_WIN_KEYBOARD_OFF);
        }
#endif

        ret = winCtx->window;
    }

    CMCFUtils *utils = CMCFUtils::get_instance();
    if(utils) {
        utils->log("create_base_window : %p, %d %d\n", parentWnd, width, height);
    }

    return ret;
}

/**
 * Creates a window
 */
mcfwindow
CMCFWindowsImplEfl::create_window(const mcfwindow parentWnd, McfWindowContext *winCtx, const mcf16 width, const mcf16 height)
{
    MCF_DEBUG();

    Evas_Object *win = NULL;
    win = elm_win_add(static_cast<Evas_Object*>(parentWnd), "MCFPopup", ELM_WIN_BASIC);
    Ecore_X_Display* dpy;
    dpy = ecore_x_display_get();

    elm_win_borderless_set(win, EINA_TRUE);
    elm_win_alpha_set(win, EINA_TRUE);
#ifndef FULL_SCREEN_TEST
    evas_object_resize(win, width, height);
#endif

#ifndef APPLY_WINDOW_MANAGER_CHANGE
    ecore_x_icccm_name_class_set(elm_win_xwindow_get(static_cast<Evas_Object*>(win)), "ISF Popup", "ISF");

    set_window_accepts_focus(win, FALSE);

    /*ecore_x_icccm_transient_for_set(elm_win_xwindow_get(static_cast<Evas_Object*>(win)), 
        elm_win_xwindow_get(static_cast<Evas_Object*>(parentWnd)));*/

    utilx_set_window_effect_state((Display*)dpy, elm_win_xwindow_get(static_cast<Evas_Object*>(win)), 0);
    //utilx_set_window_effect_style((Display*)dpy, elm_win_xwindow_get(static_cast<Evas_Object*>(win)), UTILX_EFFECT_TYPE_MAP, UTILX_EFFECT_STYLE_NONE);
#endif

    CMCFContext *context = CMCFContext::get_instance();
    set_window_rotation(win, context->get_rotation_degree());

    //elm_win_override_set(win, EINA_TRUE);
    CMCFUtils *utils = CMCFUtils::get_instance();
    if(utils) {
        utils->log("create_window : %p, %d %d\n", win, width, height);
    }

    return win;
}


/**
* Creates a window
*/
mcfwindow
CMCFWindowsImplEfl::create_magnifier_window(const mcfwindow parentWnd, McfWindowContext *winCtx, const mcf16 width, const mcf16 height)
{
    MCF_DEBUG();

    Evas_Object *win = NULL;
    win = elm_win_add(static_cast<Evas_Object*>(parentWnd), "Magnfier", ELM_WIN_BASIC);
    Ecore_X_Display* dpy;
    dpy = ecore_x_display_get();

    elm_win_borderless_set(win, EINA_TRUE);
    elm_win_alpha_set(win, EINA_TRUE);

#ifdef DO_NOT_MOVE_MAGNIFIER_WINDOW
    CMCFUtils *utils = CMCFUtils::get_instance();
    CMCFWindows *windows = CMCFWindows::get_instance();
    mcfint scrx, scry, winx, winy;
    utils->get_screen_resolution(&scrx, &scry);
    McfWindowContext *winctx = windows->get_window_context(windows->get_base_window());
    evas_object_resize(win, scrx, height + winctx->height);
#else
    evas_object_resize(win, width, height);
#endif

#ifndef APPLY_WINDOW_MANAGER_CHANGE
    ecore_x_icccm_name_class_set(elm_win_xwindow_get(static_cast<Evas_Object*>(win)), "Key Magnifier", "ISF");

    set_window_accepts_focus(win, FALSE);

    /*ecore_x_icccm_transient_for_set(elm_win_xwindow_get(static_cast<Evas_Object*>(win)), 
        elm_win_xwindow_get(static_cast<Evas_Object*>(parentWnd)));*/

    utilx_set_window_effect_state((Display*)dpy, elm_win_xwindow_get(static_cast<Evas_Object*>(win)), 0);
    //utilx_set_window_effect_style((Display*)dpy, elm_win_xwindow_get(static_cast<Evas_Object*>(win)), UTILX_EFFECT_TYPE_MAP, UTILX_EFFECT_STYLE_NONE);
#endif

    //evas_font_path_prepend(evas_object_evas_get(win), "/usr/share/SLP/fonts");

    CMCFContext *context = CMCFContext::get_instance();
    set_window_rotation(win, context->get_rotation_degree());

    /*Ecore_X_Display* dpy;
    dpy = ecore_x_display_get();
    utilx_set_window_effect_state((Display*)dpy, elm_win_xwindow_get(static_cast<Evas_Object*>(win)), EINA_TRUE);*/

    //elm_win_override_set(win, EINA_TRUE);
    CMCFUtils *utils = CMCFUtils::get_instance();
    if(utils) {
        utils->log("create_magnifier_window : %p, %d %d\n", win, width, height);
    }

    return win;
}

/**
 * Creates the dim window
 */
mcfwindow
CMCFWindowsImplEfl::create_dim_window(const mcfwindow parentWnd, McfWindowContext *winCtx, const mcf16 width, const mcf16 height)
{
    MCF_DEBUG();

    Evas_Object *win = NULL;
    win = elm_win_add(static_cast<Evas_Object*>(parentWnd), "MCFPopup", ELM_WIN_BASIC);
    Ecore_X_Display* dpy;
    dpy = ecore_x_display_get();

    elm_win_borderless_set(win, EINA_TRUE);
    elm_win_alpha_set(win, EINA_TRUE);
    evas_object_resize(win, width, height);

#ifndef APPLY_WINDOW_MANAGER_CHANGE
    ecore_x_icccm_name_class_set(elm_win_xwindow_get(static_cast<Evas_Object*>(win)), "ISF Popup", "ISF");

    set_window_accepts_focus(win, FALSE);

    /*ecore_x_icccm_transient_for_set(elm_win_xwindow_get(static_cast<Evas_Object*>(win)), 
        elm_win_xwindow_get(static_cast<Evas_Object*>(parentWnd)));*/

    utilx_set_window_effect_state((Display*)dpy, elm_win_xwindow_get(static_cast<Evas_Object*>(win)), 0);
    //utilx_set_window_effect_style((Display*)dpy, elm_win_xwindow_get(static_cast<Evas_Object*>(win)), UTILX_EFFECT_TYPE_MAP, UTILX_EFFECT_STYLE_NONE);
#endif

    CMCFContext *context = CMCFContext::get_instance();
    set_window_rotation(win, context->get_rotation_degree());

    /*Evas_Object *bg;
    bg = elm_bg_add(win);
    elm_win_resize_object_add(win, bg);
    evas_object_size_hint_weight_set(bg, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    McfColor color = mcf_dim_window_configure.dimColor;
    evas_object_color_set(bg, color.r, color.g, color.b, color.a);
    evas_object_show(bg);*/

    //elm_win_override_set(win, EINA_TRUE);
    hide_window(win);

    CMCFUtils *utils = CMCFUtils::get_instance();
    if(utils) {
        utils->log("create_dim_window : %p, %d %d\n", win, width, height);
    }

    return win;
}

/**
 * Make a window relation between parent and child
 * Caution: Currently, If we use transient_for them the ISE will occure some crash. It needs to check X11
 */
void
CMCFWindowsImplEfl::set_parent(const mcfwindow parentWindow, const mcfwindow window)
{
    MCF_DEBUG();

    ecore_x_icccm_transient_for_set(elm_win_xwindow_get(static_cast<Evas_Object*>(window)), 
        elm_win_xwindow_get(static_cast<Evas_Object*>(parentWindow)));
}

/**
 * Destroys the given window
 */
bool
CMCFWindowsImplEfl::destroy_window(mcfwindow window)
{
    MCF_DEBUG();

    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFUtils *utils = CMCFUtils::get_instance();
    McfWindowContext *winctx = windows->get_window_context(window, FALSE);
    if (windows && utils && winctx) {
        if (winctx->etcInfoPtr) {
            while ((Eina_List*)(winctx->etcInfoPtr)) {
                EFLObject *obj = (EFLObject*)eina_list_data_get((Eina_List*)(winctx->etcInfoPtr));
                if (obj) {
                    Evas_Object* eo = obj->obj;
                    if(obj->bExtracted) {
                        //evas_object_image_data_set(eo, NULL);
                        void *data = evas_object_image_data_get(eo, 1);
                        if(data) {
                            free(data);
                        }
                    }
                    if(eo) {
                        evas_object_del(eo);
                        obj->obj = NULL;
                    }
                    if(obj->type == EFLOBJECT_TEXTBLOCK) {
                        Evas_Textblock_Style *st = (Evas_Textblock_Style*)(obj->data);
                        if(st) {
                            evas_textblock_style_free(st);
                        }
#ifdef TEST_NEWBACKEND
                        for(mcfint loop = 0;loop < g_TextCache.size();loop++) {
                            if(g_TextCache[loop].text == obj->obj) {
                                g_TextCache[loop].used = FALSE;
                            }
                        }
#endif
                    } else if(obj->type == EFLOBJECT_IMAGE) {
#ifdef TEST_NEWBACKEND
                        for(mcfint loop = 0;loop < g_ImageCache.size();loop++) {
                            if(g_ImageCache[loop].image == obj->obj) {
                                g_ImageCache[loop].used = FALSE;
                            }
                        }
#endif
                    }
                }
                winctx->etcInfoPtr = eina_list_remove_list((Eina_List*)(winctx->etcInfoPtr), (Eina_List*)(winctx->etcInfoPtr));
                if(obj)
                    delete obj;
            }
            winctx->etcInfoPtr = NULL;
        }

        if(!(winctx->isVirtual)) {
            Evas_Object *win = (Evas_Object*)window;
            evas_object_hide(win);
            evas_object_del(win);
        }
        utils->log("DESTROY_WINDOW : %p (basewin %p mag %p)\n", window,
            windows->get_base_window(), windows->get_magnifier_window());
    }

    return TRUE;
}

/**
 * Shows the given window
 */
void
CMCFWindowsImplEfl::show_window(const mcfwindow window, mcfboolean queue)
{
    MCF_DEBUG();
    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFContext *context = CMCFContext::get_instance();
    CMCFUtils *utils = CMCFUtils::get_instance();
    if(windows && context && window && utils) {
#ifndef APPLY_WINDOW_MANAGER_CHANGE
        if(windows->get_magnifier_window() == window) {
            set_parent(windows->get_base_window(), window);
        }
#endif
        McfWindowContext *winctx = windows->get_window_context(window);
        if(!(context->get_hidden_state())) {
            if(winctx) {
                if(!(winctx->isVirtual)) {
                    evas_object_show((Evas_Object*)window);
                }
#ifdef APPLY_WINDOW_MANAGER_CHANGE
                if(windows->is_base_window(window)) {
                    elm_win_keyboard_mode_set((Evas_Object*)window, ELM_WIN_KEYBOARD_ON);
                }
#endif
                if(!(windows->get_update_pending())) {
                    update_window(window);
                }
            }
        }
        utils->log("SHOW_WINDOW : %p (basewin %p mag %p)\n", window,
            windows->get_base_window(), windows->get_magnifier_window());
    }
}

int hide_window_timer_event(void *data)
{
    Evas_Object *win = (Evas_Object*)data;
    CMCFUtils *utils = CMCFUtils::get_instance();
    if(utils) {
        utils->log("hide_window_timer_event : %p\n", win);
    }
    if(win) {
        evas_object_hide(win);
    }
    return FALSE;
}
/**
 * Hides the given window
 */
void
CMCFWindowsImplEfl::hide_window(const mcfwindow window,  const mcfboolean fForce)
{
    MCF_DEBUG();
    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFUtils *utils = CMCFUtils::get_instance();
    McfWindowContext *winctx = windows->get_window_context(window, FALSE);
    if(winctx) {
        if(!(winctx->isVirtual)) {
            Evas_Object *win = (Evas_Object*)window;
#ifdef APPLY_WINDOW_MANAGER_CHANGE
            if(windows->is_base_window(window)) {
                elm_win_keyboard_mode_set(win, ELM_WIN_KEYBOARD_OFF);
            } else {
#endif
                evas_object_hide(win);
#ifdef APPLY_WINDOW_MANAGER_CHANGE
            }
#endif
        }
    }

    if(windows && utils) {
        // Memory optimization */
        //if(window == windows->get_magnifier_window() || TRUE) {
        if(window == windows->get_magnifier_window() || window == windows->get_dim_window()) {
            if (winctx) {
                if (winctx->etcInfoPtr) {

                    Eina_List *list = (Eina_List*)(winctx->etcInfoPtr);
                    Eina_List *iter = NULL;
                    Eina_List *iter_next = NULL;
                    void *data = NULL;
                    int iIndex = 0;
#ifdef TEST_NEWBACKEND
#else
                    EINA_LIST_FOREACH_SAFE(list, iter, iter_next, data) {
                        if (data) {
                            EFLObject *obj = (EFLObject*)(data);
                            if(obj) {
                                mcfboolean bShouldRemove = FALSE;
                                bShouldRemove = TRUE;
                                if (bShouldRemove) {
                                    Evas_Object* eo = obj->obj;
                                    if(obj->bExtracted) {
                                        void *data = evas_object_image_data_get(eo, 1);
                                        if(data) {
                                            free(data);
                                        }
                                    }
                                    if(eo) {
                                        evas_object_del(eo);
                                        obj->obj = NULL;
                                    }
                                    if(obj->type == EFLOBJECT_TEXTBLOCK) {
                                        Evas_Textblock_Style *st = (Evas_Textblock_Style*)(obj->data);
                                        if(st) {
                                            evas_textblock_style_free(st);
                                        }
#ifdef TEST_NEWBACKEND
                                        for(mcfint loop = 0;loop < g_TextCache.size();loop++) {
                                            if(g_TextCache[loop].text == obj->obj) {
                                                g_TextCache[loop].used = FALSE;
                                            }
                                        }
#endif
                                    } else if(obj->type == EFLOBJECT_IMAGE) {
#ifdef TEST_NEWBACKEND
                                        for(mcfint loop = 0;loop < g_ImageCache.size();loop++) {
                                            if(g_ImageCache[loop].image == obj->obj) {
                                                g_ImageCache[loop].used = FALSE;
                                            }
                                        }
#endif
                                    }
                                    delete obj;
                                    list = eina_list_remove_list(list, iter);
                                }
                            }
                            iIndex++;
                        }
                    }
                    winctx->etcInfoPtr = list;
#endif
                }
            }
        }
        if(window == windows->get_base_window()) {
            elm_cache_all_flush();
            malloc_trim(0);
        }

        utils->log("HIDE_WINDOW : %p (basewin %p mag %p)\n", window,
            windows->get_base_window(), windows->get_magnifier_window());
    }
}

/**
 * Moves the window to the given position
 */
mcfint magnifierx, magnifiery;
void
CMCFWindowsImplEfl::move_window(const mcfwindow window, const mcf16 x, const mcf16 y)
{
    MCF_DEBUG();
    CMCFUtils *utils = CMCFUtils::get_instance();
    CMCFContext *context = CMCFContext::get_instance();
    CMCFWindows *windows = CMCFWindows::get_instance();

    if(utils && context && windows) {
        McfWindowContext *winctx = windows->get_window_context(window, FALSE);
        unsigned short win_width = 0;
        unsigned short win_height = 0;
        if(winctx) {
            win_width = winctx->width;
            win_height = winctx->height;
        }

        mcf16 rotatex = x;
        mcf16 rotatey = y;
        mcf16 orgx = x;
        mcf16 orgy = y;

        mcfint scr_w, scr_h;
        /* get window size */
        utils->get_screen_resolution(&scr_w, &scr_h);

#ifdef DO_NOT_MOVE_MAGNIFIER_WINDOW
        if(window == windows->get_magnifier_window()) {
            McfWindowContext *basewinctx = windows->get_window_context(windows->get_base_window(), FALSE);
            rotatex = orgx = 0;
            if(context->get_rotation_degree() == 90 || context->get_rotation_degree() == 270) {
                rotatey = orgy = scr_w - basewinctx->height - win_height;
                win_width = basewinctx->width;
                win_height = basewinctx->height + win_height;
            } else {
                rotatey = orgy = scr_h - basewinctx->height - win_height;
                win_width = basewinctx->width;
                win_height = basewinctx->height + win_height;
            }
            magnifierx = x;
            magnifiery = y - orgy;
        }
#endif

        switch(context->get_rotation_degree()) 
        {
            case 90:
            {
                rotatex = orgy;
                rotatey = scr_h - orgx - win_width;
            }
            break;
            case 180:
            {
                rotatex = scr_w - orgx - win_width;
                rotatey = scr_h - orgy - win_height;
            }
            break;
            case 270:
            {
                rotatex = scr_w - orgy - win_height;
                rotatey = orgx;
            }
            break;
        }

    #ifdef DO_NOT_MOVE_MAGNIFIER_WINDOW
        if(window == windows->get_magnifier_window()) {
            if(rotatex == winctx->x && rotatey == winctx->y) return;
        }
    #endif

        Evas_Object *win = (Evas_Object*)window;
#ifndef FULL_SCREEN_TEST
        evas_object_move(win, rotatex, rotatey);
#endif
        //Evas_Object *winobj = (Evas_Object*)window;
        //Evas *evas = evas_object_evas_get(winobj);
        //evas_render_idle_flush(evas);

        utils->log("MOVE_WINDOW : %p %d %d %d %d (basewin %p mag %p)\n", window, x, y, rotatex, rotatey,
            windows->get_base_window(), windows->get_magnifier_window());
    }
}

/**
* Resizes the window to the given metric
*/
void
CMCFWindowsImplEfl::resize_window(const mcfwindow window, const mcf16 width, const mcf16 height)
{
    MCF_DEBUG();

    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFUtils *utils = CMCFUtils::get_instance();
    CMCFContext *context = CMCFContext::get_instance();

#ifdef DO_NOT_MOVE_MAGNIFIER_WINDOW
    if(window == windows->get_magnifier_window()) {
        McfWindowContext *winctx = windows->get_window_context(windows->get_base_window());
        if(winctx->width != width || winctx->height != height) {
            CMCFUtils *utils = CMCFUtils::get_instance();
            mcfint scrx, scry, winx, winy;
            utils->get_screen_resolution(&scrx, &scry);
            if(context->get_rotation_degree() == 90 || context->get_rotation_degree() == 270) {
                evas_object_resize((Evas_Object*)window, scry, height + winctx->height);
            } else {
                evas_object_resize((Evas_Object*)window, scrx, height + winctx->height);
            }
        }
        return;
    }
#endif

    Evas_Object *win = (Evas_Object*)window;
#ifndef FULL_SCREEN_TEST
    evas_object_resize(win, width, height);
    if(windows && utils) {
        utils->log("RESIZE_WINDOW : %p %d %d (basewin %p mag %p)\n", window, width, height,
            windows->get_base_window(), windows->get_magnifier_window());
    }
#endif
    //Evas_Object *winobj = (Evas_Object*)window;
    //Evas *evas = evas_object_evas_get(winobj);
    /*CMCFWindows *windows = CMCFWindows::get_instance();
    if(windows) {
        windows->update_window(window);
    }*/
    //evas_render_idle_flush(evas);
    if(window == windows->get_dim_window()) {
        hide_window(window);
    }
}

/**
* Resizes the window to the given metric
*/
void
CMCFWindowsImplEfl::move_resize_window(const mcfwindow window, const mcf16 x, const mcf16 y, const mcf16 width, const mcf16 height)
{
    MCF_DEBUG();
    Evas_Object *win = (Evas_Object*)window;
#ifndef FULL_SCREEN_TEST
    evas_object_move(win, x, y);
    evas_object_resize(win, width, height);
    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFUtils *utils = CMCFUtils::get_instance();
    if(windows && utils) {
        utils->log("MOVE_RESIZE_WINDOW : %p %d %d %d %d (basewin %p mag %p)\n",
            window, x, y, width, height, windows->get_base_window());
    }
#endif
    //Evas_Object *winobj = (Evas_Object*)window;
    //Evas *evas = evas_object_evas_get(winobj);
    /*CMCFWindows *windows = CMCFWindows::get_instance();
    if(windows) {
        windows->update_window(window);
    }*/
    //evas_render_idle_flush(evas);
}

/**
* Update the window to redraw given area
*/
void
CMCFWindowsImplEfl::update_window(const mcfwindow window, const mcf16 x, const mcf16 y, const mcf16 width, const mcf16 height)
{
    MCF_DEBUG();

    mcfboolean removeall = FALSE;
    McfRectangle updatearea = {x, y, width, height};
    if (x + y + width + height == 0) {
        removeall = TRUE;
    }

    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFUtils *utils = CMCFUtils::get_instance();
    McfWindowContext *winctx = NULL;

    if(windows) {
        winctx = windows->get_window_context(window, FALSE);
    }
    if (windows && utils && winctx) {
        if(winctx->isVirtual) {
            McfWindowContext *basectx = windows->get_window_context(windows->get_base_window());
            if(basectx) {
                updatearea.x += (winctx->x - basectx->x);
                updatearea.y += (winctx->y - basectx->y);
            }
        }
        if (winctx->etcInfoPtr) {
            Eina_List *list = (Eina_List*)(winctx->etcInfoPtr);
            Eina_List *iter = NULL;
            Eina_List *iter_next = NULL;
            void *data = NULL;
            int iIndex = 0;

            EINA_LIST_FOREACH_SAFE(list, iter, iter_next, data) {
                if (data) {
                    EFLObject *obj = (EFLObject*)(data);
                    if(obj) {
                        Evas_Object* eo = obj->obj;
                        mcfboolean bShouldRemove = FALSE;
                        if (removeall || utils->is_rect_overlap(obj->position, updatearea)) {
                            bShouldRemove = TRUE;
                        }
                        if (iIndex == 0 && !removeall) {
                            bShouldRemove = FALSE; // window's background
                        }
                        if (obj->type == EFLOBJECT_CLIPOBJECT) {
                            bShouldRemove = FALSE; // Clip objects are removed when the parent image object is removed
                        }
                        if(eo == NULL) { /* If this object is already removed, proceed removing */
                            bShouldRemove = TRUE;
                        }
                        if (bShouldRemove) {
#ifdef TEST_NEWBACKEND
                            //if(obj->type == EFLOBJECT_IMAGE) {
                            MCF_DEBUG_ELAPASED_TIME_START();
                            if(TRUE) {
                                if(winctx->width != obj->position.width || winctx->height != obj->position.height || 
                                    obj->type == EFLOBJECT_TEXTBLOCK || window == windows->get_magnifier_window()) {
                                    evas_object_hide(obj->obj);
                                }
                            } else {
#else
                            if(obj->bExtracted) {
                                void *data = evas_object_image_data_get(eo, 1);
                                if(data) {
                                    free(data);
                                }
                            }
                            if(eo) {
                                evas_object_del(eo);
                                obj->obj = NULL;
                            }
                            if(obj->type == EFLOBJECT_TEXTBLOCK) {
                                Evas_Textblock_Style *st = (Evas_Textblock_Style*)(obj->data);
                                if(st) {
                                    evas_textblock_style_free(st);
                                }
#ifdef TEST_NEWBACKEND
                                for(mcfint loop = 0;loop < g_TextCache.size();loop++) {
                                    if(g_TextCache[loop].text == obj->obj) {
                                        g_TextCache[loop].used = FALSE;
                                    }
                                }
#endif
                            } else if(obj->type == EFLOBJECT_IMAGE) {
#ifdef TEST_NEWBACKEND
                                for(mcfint loop = 0;loop < g_ImageCache.size();loop++) {
                                    if(g_ImageCache[loop].image == obj->obj) {
                                        g_ImageCache[loop].used = FALSE;
                                    }
                                }
#endif
                                EFLObject *clipobj = (EFLObject*)(obj->data);
                                if(clipobj) {
                                    if(clipobj->obj) {
                                        evas_object_del(clipobj->obj);
                                        clipobj->obj = NULL;
                                    }
                                }
                            }
                            delete obj;
                            list = eina_list_remove_list(list, iter);
#endif
#ifdef TEST_NEWBACKEND
                            }
#endif
                        }
                    }
                    iIndex++;
                }
            }
            winctx->etcInfoPtr = list;
        }
    }

    CMCFUIBuilder *builder = CMCFUIBuilder::get_instance();
    builder->show_layout(window, x, y, width, height);
}

/**
 * Returns the position of x,y,width,height of the given window
 */
mcfboolean
CMCFWindowsImplEfl::get_window_rect(const mcfwindow window, McfRectangle *rect)
{
    MCF_DEBUG();
    CMCFUtils *utils = CMCFUtils::get_instance();
    CMCFContext *context = CMCFContext::get_instance();

    if(utils && context && rect) {
        Window junkwin;
        Ecore_X_Window_Attributes attrs;
        int x, y, width, height;
        mcfint scr_w, scr_h;
        //CMCFWindows *windows = CMCFWindows::get_instance();
        ecore_x_window_geometry_get(elm_win_xwindow_get(static_cast<Evas_Object*>(window)), &x, &y, &width, &height);
        ecore_x_window_attributes_get(elm_win_xwindow_get(static_cast<Evas_Object*>(window)), &attrs);
        XTranslateCoordinates((Display*)ecore_x_display_get(), (Drawable)elm_win_xwindow_get(static_cast<Evas_Object*>(window)),
                              attrs.root, -attrs.border, -attrs.border, &x, &y, &junkwin);

        utils->log("CMCFWindowsImplEfl::get_window_rect : %p , %d %d %d %d\n", window, x, y, width, height);

        /* get window size */
        utils->get_screen_resolution(&scr_w, &scr_h);

        switch(context->get_rotation_degree()) 
        {
        case 90:
            {
                rect->width = height;
                rect->height = width;
                rect->x = scr_h - y - height;
                rect->y = x;
            }
            break;
        case 180:
            {
                rect->x = scr_w - width - x;
                rect->y = scr_h - height - y;
                rect->width = width;
                rect->height = height;
            }
            break;
        case 270:
            {
                rect->width = height;
                rect->height = width;
                rect->x = y;
                rect->y = scr_w - x - width;
            }
            break;
        default:
            {
                rect->x = x;
                rect->y = y;
                rect->width = width;
                rect->height = height;
            }
            break;
        }
    }

    return TRUE;
}

#include <X11/Xutil.h>
/**
 * Sets rotation
 */
void
CMCFWindowsImplEfl::set_window_rotation(const mcfwindow window, const mcfint degree)
{
    MCF_DEBUG();

    CMCFWindows *windows = CMCFWindows::get_instance();
    McfWindowContext *winctx = NULL;

    if(windows) {
        winctx = windows->get_window_context(window, FALSE);
    }

    if(winctx) {
        if(winctx->isVirtual) {
            return;
        }
    }

    elm_win_rotation_set(static_cast<Evas_Object*>(window), degree);
    //elm_win_rotation_with_resize_set(static_cast<Evas_Object*>(window),degree);

    XSizeHints hint;
    long int mask;
    Window win;
    Display *dpy;

    dpy = (Display*)ecore_x_display_get();
    win = elm_win_xwindow_get((Evas_Object*)window);

    if(!XGetWMNormalHints(dpy, win, &hint, &mask))
        memset(&hint, 0, sizeof(XSizeHints));

    hint.flags |= USPosition;

    XSetWMNormalHints(dpy, win, &hint);
    /*if(winctx) {
        windows->resize_window(winctx->window, winctx->width, winctx->height);
    }*/
}


/**
 * Shows a message box
 */
void
CMCFWindowsImplEfl::show_message_box(const mcfwindow parentWnd, const mcf8 msgType, mcfchar* title, mcfchar* msg)
{
    MCF_DEBUG();
}


void
CMCFWindowsImplEfl::set_keep_above(const mcfwindow window, const mcfboolean keepabove)
{
    MCF_DEBUG();
}

void release_all(Evas_Object *win)
{
    MCF_DEBUG();

    CMCFWindows *windows = CMCFWindows::get_instance();
    McfWindowContext *winctx = windows->get_window_context(win, FALSE);
    if (winctx) {
        if (winctx->etcInfoPtr) {

            Eina_List *list = (Eina_List*)(winctx->etcInfoPtr);
            Eina_List *iter = NULL;
            Eina_List *iter_next = NULL;
            void *data = NULL;
            int iIndex = 0;
#ifdef TEST_NEWBACKEND
#else
            EINA_LIST_FOREACH_SAFE(list, iter, iter_next, data) {
                if (data) {
                    EFLObject *obj = (EFLObject*)(data);
                    if(obj) {
                        mcfboolean bShouldRemove = FALSE;
                        bShouldRemove = TRUE;
                        if (bShouldRemove) {
                            Evas_Object* eo = obj->obj;
                            if(obj->bExtracted) {
                                void *data = evas_object_image_data_get(eo, 1);
                                if(data) {
                                    free(data);
                                }
                            }
                            if(eo) {
                                evas_object_del(eo);
                                obj->obj = NULL;
                            }
                            if(obj->type == EFLOBJECT_TEXTBLOCK) {
                                Evas_Textblock_Style *st = (Evas_Textblock_Style*)(obj->data);
                                if(st) {
                                    evas_textblock_style_free(st);
                                }
#ifdef TEST_NEWBACKEND
                                for(mcfint loop = 0;loop < g_TextCache.size();loop++) {
                                    if(g_TextCache[loop].text == obj->obj) {
                                        g_TextCache[loop].used = FALSE;
                                    }
                                }
#endif
                            } else if(obj->type == EFLOBJECT_IMAGE) {
#ifdef TEST_NEWBACKEND
                                for(mcfint loop = 0;loop < g_ImageCache.size();loop++) {
                                    if(g_ImageCache[loop].image == obj->obj) {
                                        g_ImageCache[loop].used = FALSE;
                                    }
                                }
#endif
                            }
                            delete obj;
                            list = eina_list_remove_list(list, iter);
                        }
                    }
                    iIndex++;
                }
            }
            winctx->etcInfoPtr = list;
#endif
        }
    }
}

#ifndef APPLY_WINDOW_MANAGER_CHANGE
void CMCFWindowsImplEfl::set_window_accepts_focus(const mcfwindow window, const mcfboolean acceptable)
{
    Eina_Bool accepts_focus;
    Ecore_X_Window_State_Hint initial_state;
    Ecore_X_Pixmap icon_pixmap;
    Ecore_X_Pixmap icon_mask;
    Ecore_X_Window icon_window;
    Ecore_X_Window window_group;
    Eina_Bool is_urgent;

    if(window) {
        ecore_x_icccm_hints_get(elm_win_xwindow_get(static_cast<Evas_Object*>(window)),
            &accepts_focus, &initial_state, &icon_pixmap, &icon_mask, &icon_window, &window_group, &is_urgent);
        ecore_x_icccm_hints_set(elm_win_xwindow_get(static_cast<Evas_Object*>(window)),
            acceptable, initial_state, icon_pixmap, icon_mask, icon_window, window_group, is_urgent);
    }
}
#endif
