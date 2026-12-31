#ifndef SC4_CLOCKHOLDER_H
#define SC4_CLOCKHOLDER_H

#include "cRZCriticalSection.h"

class cLockHolder
{
public:
	cLockHolder(cRZCriticalSection &cs);   // 0x008749A9
	~cLockHolder() { cs.Unlock(); }
private:
	const void *vtable;
	cRZCriticalSection &cs;
};

#endif
