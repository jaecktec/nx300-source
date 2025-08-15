/*
 * Copyright (C) 2011 Samsung Electronics
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE AND ITS CONTRIBUTORS "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL APPLE OR ITS CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "ewk_view.h"
#include "webview.h"
#include <Ecore.h>
#include <Ecore_Evas.h>
#include <Ecore_Getopt.h>
#include <Ecore_X.h>
#include <Evas.h>

#define DEFAULT_WIDTH      480
#define DEFAULT_HEIGHT     800

typedef struct _MiniBrowser {
    Ecore_Evas* ee;
    Evas* evas;
    Evas_Object* bg;
    Evas_Object* browser;
    int width;
    int height;
} MiniBrowser;

static Eina_Bool main_signal_exit(void *data, int ev_type, void *ev)
{
    ecore_main_loop_quit();
    return 1;
}

#ifdef ENABLE_EFL_PROFILING
Ecore_Animator* animator_handle;


double framerate[30] = {0, 15.0f, 30.0f, 40.0f, 50.0f, 55.0f, 60.0f, 100.0f, 999.9f};
static unsigned int cnt[30] = {0,};

double all_values[3000] = {0.0f, };
int profile_idx = 0;

static double otime;
static Eina_Bool profile_cb(void* data)
{
    double ntime = ecore_loop_time_get();
    double diffs = ntime - otime;
#if 0
    cnt[0]++;
    int i;
    int temp = 0;
    for (i = 1; i < 30; ++i) {
        if (framerate[i] == 999.9f) break;
        if (diffs * framerate[i] > 1.0f) {
            cnt[i]++;
            temp = 1;
            break;
        }
    }
#else
    all_values[profile_idx++] = diffs;
#endif
    otime = ntime;
    return ECORE_CALLBACK_RENEW;
}

void print_collection()
{
    if (!animator_handle)
        return;

    int i;
    ecore_animator_del(animator_handle);
    animator_handle = 0;
#if 0
    printf("##,");
    for (i = 0;i < 30; ++i) {
        if (framerate[i] == 999.9f) break;
        printf("%d,", cnt[i]);
    }
    printf("-1\n");
#else
    printf("##,");
    for (i = 0;i < profile_idx; ++i) {
        printf("%.2f,", all_values[i] * 1000);
    }
    printf("-1\n");
   
#endif
}

static Eina_Bool timer_cb(void* data)
{
    print_collection();
    return ECORE_CALLBACK_CANCEL;
}
#endif

static void on_mouse_down(void* data, Evas* e, Evas_Object* webview, void* event_info)
{
    Evas_Event_Mouse_Down *ev = (Evas_Event_Mouse_Down*) event_info;
    if (ev->button == 2)
        evas_object_focus_set(webview, !evas_object_focus_get(webview));
#ifdef ENABLE_EFL_PROFILING
    if (animator_handle)
        return;
#if 0
    int i;
    for (i = 0;i < 30; ++i) {
        cnt[i] = 0;
    }
#endif
    printf("%s is called\n", __func__);
    ecore_animator_frametime_set(1.0f/60.0f);
    animator_handle = ecore_animator_add(profile_cb, 0);
    //ecore_timer_add(1.0f, timer_cb, 0);
    otime = ecore_loop_time_get();
#endif
}

static void on_mouse_up(void* data, Evas* e, Evas_Object* webview, void* event_info)
{
#ifdef ENABLE_EFL_PROFILING
    print_collection();
#endif
}

static int browserCreate(const char* url, const char* engine, int width, int height)
{
    MiniBrowser* app = (MiniBrowser*) malloc(sizeof(MiniBrowser));

    app->ee = ecore_evas_software_x11_new(NULL, 0, 0, 0, width, height);
    ecore_evas_title_set(app->ee, "Samsung MiniBrowser");
    ecore_evas_borderless_set(app->ee, 0);
    ecore_evas_show(app->ee);

    app->evas = ecore_evas_get(app->ee);

    app->bg = evas_object_rectangle_add(app->evas);
    evas_object_size_hint_weight_set(app->bg, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);

    evas_object_move(app->bg, 0, 0);
    evas_object_resize(app->bg, width, height);
    evas_object_color_set(app->bg, 255, 255, 255, 255);
    evas_object_show(app->bg);

    /* Create webview */
    app->browser = ewk_view_add(app->evas, WKContextGetSharedProcessContext(), 0);
    webview_loader_client_init(app->browser);
    evas_object_size_hint_weight_set(app->browser, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    evas_object_resize(app->browser, width, height);
    evas_object_show(app->browser);

    evas_object_focus_set(app->browser, EINA_TRUE);

    evas_object_event_callback_add(app->browser, EVAS_CALLBACK_MOUSE_DOWN, on_mouse_down, app);
    evas_object_event_callback_add(app->browser, EVAS_CALLBACK_MOUSE_UP, on_mouse_up, app);

    WKPageLoadURL(ewk_view_page_get(app->browser), WKURLCreateWithUTF8CString(url));
#ifdef ENABLE_EFL_PROFILING
    atexit(print_collection);
#endif
}

int main(int argc, char *argv[])
{
    const char *default_url = "http://www.google.com/";

    char* url;
    char* engine = NULL;
    int args = 1;

    g_type_init();
    if (!ecore_evas_init())
        return EXIT_FAILURE;
    ecore_imf_init();

    if (args < argc)
        url = argv[args];
    else
        url = (char*) default_url;

    int w, h;
    if (3 < argc) {
        w = atoi(argv[2]);
        h = atoi(argv[3]);
    } else {
        w = DEFAULT_WIDTH;
        h = DEFAULT_HEIGHT;
    }
    browserCreate(url, engine, w, h);

    ecore_event_handler_add(ECORE_EVENT_SIGNAL_EXIT, main_signal_exit, NULL);

    ecore_main_loop_begin();

    ecore_evas_shutdown();
    ecore_shutdown();

    return 0;
}
