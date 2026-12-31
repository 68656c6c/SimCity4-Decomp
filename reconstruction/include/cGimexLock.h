#ifndef SC4_CGIMEXLOCK_H
#define SC4_CGIMEXLOCK_H

#include "gzcom.h"

// cRZCriticalSection Lock/Unlock on the global lock, called directly
struct cGimexLock
{
	uint32_t Enter();   // 0x00930B35
	uint32_t Leave();   // 0x00930B6D
};

#endif
