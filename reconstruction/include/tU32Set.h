#ifndef SC4_TU32SET_H
#define SC4_TU32SET_H

#include "gzcom.h"

struct tU32Set
{
	tU32Set();                                              // 0x0060EE30
	~tU32Set();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

#endif
