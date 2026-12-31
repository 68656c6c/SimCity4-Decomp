#ifndef SC4_THOLESETD_H
#define SC4_THOLESETD_H

#include "gzcom.h"

struct tHoleSetD
{
	tHoleSetD();                                            // 0x0092E6C9
	~tHoleSetD();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

#endif
