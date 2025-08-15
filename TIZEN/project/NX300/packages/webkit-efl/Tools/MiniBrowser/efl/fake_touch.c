#include "fake_touch.h"
#include <unistd.h>

#include <Evas.h>

#define TIMER_INTERVAL 2.0

typedef struct _PanPoints {
    int x_s;
    int y_s;
    int x_e;
    int y_e;
} PanPoints;

#define PAN_POINTS_AR_MAX 10
static PanPoints PanAr[PAN_POINTS_AR_MAX] = {
   {300, 200, 200, 200},
   {200, 200, 300, 200},
   {300, 200, 200, 200},
   {200, 200, 300, 200},
   {200, 500, 200, 400},
   {200, 400, 200, 500},
   {200, 500, 200, 400},
   {200, 400, 200, 500},
   {400, 300, 200, 500},
   {100, 200, 300, 200},
};

static Display* display = 0;
static Ecore_Timer* timer;

Eina_Bool _planned_fake_running(void* data);

void fake_touch_init()
{
    if (!display)
        display = XOpenDisplay(NULL);
}

void fake_touch_deinit()
{
    XCloseDisplay(display);
}

void fake_touch_start()
{
    if (timer)
        ecore_timer_del(timer);
    timer = ecore_timer_add(TIMER_INTERVAL, _planned_fake_running, 0);
}

Ecore_Idler* idler = 0;
void fake_touch_end()
{
    if (timer)
        ecore_timer_del(timer);
    timer = 0;
    if (idler) {
	XTestFakeButtonEvent(display, 1, False, 0);
	XSync(display, 0);
        ecore_idler_del(idler);
    }
    idler = 0;
}

Evas_Coord_Point arrPanning[30];
Eina_Bool idler_move(void* data)
{
    static current_point_idx = 0;
    if ( arrPanning[current_point_idx].x != -1) {
        int x = arrPanning[current_point_idx].x;
        int y = arrPanning[current_point_idx].y;
        XTestFakeMotionEvent(display, 0, x, y, 0);
        XSync(display, 0);
    } else {
        current_point_idx = 0;
	XTestFakeButtonEvent(display, 1, False, 0);
	XSync(display, 0);
        idler = 0;
	return ECORE_CALLBACK_CANCEL;
    }
    
    return ECORE_CALLBACK_RENEW;
}

void _fake_touch_panning(int x1, int y1, int x2, int y2, int mv_num)
{
    int i, x_u, y_u, x, y;

    XTestFakeMotionEvent(display, 0, x1, y1, 0);
    XSync(display, 0);
    usleep(100);
    XTestFakeButtonEvent(display, 1, True, 0);

    x_u = (x1 > x2) ? ((x1-x2)/mv_num) : ((x2-x1)/mv_num);
    y_u = (y1 > y2) ? ((y1-y2)/mv_num) : ((y2-y1)/mv_num);
    for (i = 1; i < mv_num; ++i) {
        x = (x1 > x2) ? (x1-(x_u*i)) : (x1+(x_u*i));
        y = (y1 > y2) ? (y1-(y_u*i)) : (y1+(y_u*i));
        //XTestFakeMotionEvent(display, 0, x, y, i * 10);
        arrPanning[i-1].x = x;
        arrPanning[i-1].y = y;
    }
    arrPanning[i-1].x = -1;
    arrPanning[i-1].y = -1;
    //XTestFakeButtonEvent(display, 1, False, i * 10);
    //XSync(display, 0);
    if (idler)
        ecore_idler_del(idler);
    idler = ecore_idler_add(idler_move, 0);
}

Eina_Bool _planned_fake_running(void* data)
{
    static int cnt = 0;
    _fake_touch_panning(PanAr[cnt].x_s, PanAr[cnt].y_s, PanAr[cnt].x_e, PanAr[cnt].y_e, 10);

    cnt = (cnt >= (PAN_POINTS_AR_MAX - 1)) ? 0 : (cnt + 1);

    return ECORE_CALLBACK_RENEW;
}
