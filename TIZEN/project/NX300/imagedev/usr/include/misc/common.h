#ifndef __MISC_COMMON_H__
#define __MISC_COMMON_H__

#include <pthread.h>

typedef void * ( *thread_function )( void * );

int create_thread(pthread_t *pThreadId, thread_function func, void *arg);
int destroy_thread(pthread_t thread_id);
void misc_sleep(int nMsec);
int misc_sys_write(char *file, int val);

#endif //__MISC_COMMON_H__

