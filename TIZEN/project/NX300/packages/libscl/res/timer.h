#ifndef __TIMER_H__
#define __TIMER_H__
#include <time.h>
#include <sys/time.h>
/**
 *Usage:
       struct timeval tBegin;

        gettimeofdaty(&tBegin, 0);
        //Some CODES Here
        printTime(&tBegin, "info");
 *
 */
void
printTime(struct timeval* tBegin, const char* note);

#endif
