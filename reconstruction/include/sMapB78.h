#ifndef SC4_SMAPB78_H
#define SC4_SMAPB78_H

#include "gzcom.h"
#include "sIter78.h"

struct sNode78;

struct sMapB78   // manager map (id -> clipboard)
{
	sNode78 *header;
	uint32_t count;
	uint8_t cmp;
	sNode78 *Find(const uint32_t &k);   // 0x0098129C
	void Erase(sIter78 it);             // 0x00927CF8
	void Insert(void *ret, const void *v);   // 0x0094950A
	void Ctor();                        // 0x0092E6C9
	void MErase(sNode78 *x);            // 0x00922780
	void ClearTree();                   // 0x00922894
	void Dtor();                        // 0x00922E9B
};

#endif
