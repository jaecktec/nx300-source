#pragma once

#include <Evas.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct 
{
  int r;
  int g;
  int b;
  int a;
} FactoryColor;

enum TOUCH_ENUM
{
    TOUCH_CLEAR = 0,
    TOUCH_NG = 1,
    TOUCH_OK = 2,
};
void init_factory_osd();
void clearScreen();
void clearWindow();
void changeTextSize(int iSize);
void changeTextColor(int iColor);
void setBackGroundColor(int bgColor);
int compareColor(FactoryColor * A, FactoryColor * B);
int getTouchState();
void MouseDOWNCallback(void *data, Evas *evas, Evas_Object *obj, void *event_info);
void MouseMOVECallback(void *data, Evas *evas, Evas_Object *obj, void *event_info);
void MouseUPCallback(void *data, Evas *evas, Evas_Object *obj, void *event_info);
void touchScreenTest(unsigned short width, unsigned short height);
char *replaceAll(char *s, const char *olds, const char *news);
void textOutToScreen( unsigned short line, const char *szmessage);
FactoryColor factory_osd_get_Color(int color);
#ifdef __cplusplus
}
#endif

