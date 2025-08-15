#include "auto_load.h"
#include "ewk_view.h"
#include <Ecore.h>

#define LIST_FILENAME "./url_list.dat"
static char uriBuf[256] = "http://";
static FILE* fpUri = 0;

static Ecore_Timer* timer = 0;
static Ecore_Timer* timer_for_uri = 0;

static Eina_Bool isLoading = EINA_FALSE;

static Eina_Bool _auto_load_uri_check(void* data);

void auto_load_start(Evas_Object* o)
{
    //printf("%s is called\n", __func__);
    if (!timer) {
        timer = ecore_timer_loop_add(5.0f, _auto_load_uri_check, o);
    }
}

void auto_load_end()
{
    if (!timer)
        return;
    ecore_timer_del(timer);
    timer = 0;
}

void auto_load_load_finished()
{
    //printf("%s is called\n", __func__);
    isLoading = EINA_FALSE;
    timer_for_uri = 0;
}

Eina_Bool _auto_load_uri(void* data)
{
    //printf("%s is called\n", __func__);
    static loadCnt = 1;
    if (isLoading)
        return ECORE_CALLBACK_CANCEL;

    Evas_Object* webview = (Evas_Object*) data;

    if (!fpUri) {
        fpUri = fopen(LIST_FILENAME, "r");
        if (!fpUri) {
            fprintf(stderr, "auto_load open failed\n");
            return ECORE_CALLBACK_CANCEL;
        }
    }

    if (fgets(uriBuf+7, sizeof(uriBuf)-7, fpUri)) {
        char* p = NULL;
        if (p = strchr(uriBuf, '\r'))
            *p = 0;
        if (p = strchr(uriBuf, '\n'))
            *p = 0;
        printf("auto_load# %s (%dth)\n", uriBuf, loadCnt++);
        WKPageLoadURL(ewk_view_page_get(webview), WKURLCreateWithUTF8CString(uriBuf));
        isLoading = EINA_TRUE;
    } else {
        fclose(fpUri);
    }
    return ECORE_CALLBACK_CANCEL;
}

Eina_Bool _auto_load_uri_check(void* data)
{
    //printf("%s is called\n", __func__);
    if (!timer_for_uri)
        timer_for_uri = ecore_timer_loop_add(3.0f, _auto_load_uri, data);
    return ECORE_CALLBACK_RENEW;
}

