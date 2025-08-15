#include "timer.h"
#include <stdio.h>
void
printTime(struct timeval* tBegin, const char* note) {
    struct timeval tEnd;
    gettimeofday(&tEnd, 0);
    long diff = (tEnd.tv_sec - tBegin->tv_sec) * 1000000 + tEnd.tv_usec - tBegin->tv_usec;
    printf("%s use %ld usec\n", note, diff);
}
