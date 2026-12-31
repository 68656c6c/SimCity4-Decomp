#ifndef SC4_CFILTERSETVECTOR_H
#define SC4_CFILTERSETVECTOR_H

#include "gzcom.h"

// (a vector of 12-byte entries, seen by its start and finish)
struct cFilterSetVector
{
	uint32_t start, finish, end;
	int32_t Count() const { return ((int32_t)(finish - start)) / 12; }
};

#endif
