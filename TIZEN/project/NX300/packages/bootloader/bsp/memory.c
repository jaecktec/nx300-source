#include "typedef.h"
#include "memory.h"

#ifndef CONFIG_PNLBL
#if 0
void *memcpy(void *pdst, const void *psrc, size_t count)
{
	BYTE *pd;
	const BYTE *ps;
	
	pd = pdst;
	ps = psrc;
	
	while (count > 0)
	{
		*pd++ = *ps++;
		count--;
	}
	
	return pdst;
}
#else
void * memcpy(void * dst, void const * src, size_t len)
{
	long * plDst = (long *) dst;
	long const * plSrc = (long const *) src;
	if (!((long)src & 0xFFFFFFFC) && !((long)dst & 0xFFFFFFFC))
	{
		while (len >= 4)
		{
			*plDst++ = *plSrc++;
			len -= 4;
		}
	}
	
	{
		char * pcDst = (char *) plDst;
		char const * pcSrc = (char const *) plSrc;
		while (len--)
		{
			*pcDst++ = *pcSrc++;
		}
	}
	return (dst);
}
#endif
#endif /* not CONFIG_PNLBL */

void *memmove(void *pdst, const void *psrc, size_t count)
{
	BYTE *pd;
	const BYTE *ps;
	
	if (pdst < psrc)
	{
		pd = pdst;
		ps = psrc;
		
		while (count > 0)
		{
			*pd++ = *ps++;
			count--;
		}
	}
	else
	{
		pd = pdst + count;
		ps = psrc + count;
		
		while (count > 0)
		{
			*--pd = *--ps;
			count--;
		}
	}
	
	return pdst;
}

void *memset(void *psrc, int c, size_t count)
{
	char *ps = psrc;
	
	while(count)
	{
		*ps = c;
		
		ps++;
		count--;
	}
	
	return psrc;
}

int memcmp(const void* pdst, const void* psrc, size_t count)
{
	const BYTE *ps, *pd;
	
	pd = pdst;
	ps = psrc;
	
	while (count > 0)
	{
		if (*pd != *ps)
			return *pd - *ps;
			
		ps++;
		pd++;
		
		count--;
	}
	
	return 0;
}

