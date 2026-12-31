#ifndef SC4_TTYPETABLE_H
#define SC4_TTYPETABLE_H

#include "gzcom.h"

struct tFactoryNode;

class tTypeTable
{
public:
	tFactoryNode *Find(const uint32_t &type);   // 0x0058EFE0
	uint32_t storage[5];
};

#endif
