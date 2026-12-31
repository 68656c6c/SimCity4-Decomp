#ifndef SC4_TSOLVEDCELL_H
#define SC4_TSOLVEDCELL_H

#include "gzcom.h"

struct tSolvedCell
{
	uint32_t pieceId;
	uint8_t rotation;
	unsigned long cellKey;                // z << 16 | x; its address goes to hash_set<unsigned long>::insert
};

#endif
