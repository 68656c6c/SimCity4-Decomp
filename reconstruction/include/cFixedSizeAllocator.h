#ifndef SC4_CFIXEDSIZEALLOCATOR_H
#define SC4_CFIXEDSIZEALLOCATOR_H

#include "gzcom.h"

class cFixedSizeAllocator
{
public:
	void Refill();  // 0x005A61B0
	void *Allocate()
	{
		if (!freeList)
			Refill();
		void *p = freeList;
		freeList = *(void **)p;
		return p;
	}
	uint32_t elemSize;
	uint32_t blockSize;
	void *blocks;
	void *freeList;
};

#endif
