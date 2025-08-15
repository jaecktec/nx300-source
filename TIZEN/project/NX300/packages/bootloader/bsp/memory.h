#ifndef __memory_h__
#define __memory_h__

void *memcpy(void *pdst, const void *psrc, unsigned int count);
void *memmove(void *pdst, const void *psrc, unsigned int count);
void *memset(void *psrc, int c, unsigned int count);
int memcmp(const void * cs,const void * ct,unsigned int count);

#endif //__memory_h__
