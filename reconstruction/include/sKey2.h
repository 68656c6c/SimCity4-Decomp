#ifndef SC4_SKEY2_H
#define SC4_SKEY2_H

#include "gzcom.h"

struct sKey2
{
	uint32_t a, b;
	bool operator==(const sKey2 &o) const;
};

#endif
