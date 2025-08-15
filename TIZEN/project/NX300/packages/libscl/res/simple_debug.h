#ifndef __SIMPLE_DEBUG_H__
#define __SIMPLE_DEBUG_H__
#define _PRINT(label, ...)\
    do{\
        fprintf(stderr, "[%s] %s at %s:", label, __FILE__, __FUNCTION__); \
        fprintf(stderr, __VA_ARGS__);\
        fprintf(stderr, "\n");\
    }while (0);

#define LOG(...) _PRINT("log", __VA_ARGS__)
#define DEBUG(...) _PRINT("debug", __VA_ARGS__)
#endif
