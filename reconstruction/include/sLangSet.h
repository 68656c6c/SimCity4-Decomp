#ifndef SC4_SLANGSET_H
#define SC4_SLANGSET_H

#include "gzcom.h"
#include "sLangInsRes.h"

struct sLangNode;

struct sLangSet {
	sLangNode *header;
	uint32_t count;
	uint32_t pad;
	~sLangSet();                                         // 0x0065E7C0
	sLangNode *find(const uint32_t &key);                   // 0x0094C8F5
	sLangInsRes insert_unique(const uint32_t &key);      // 0x0065E900
	uint32_t erase(const uint32_t &key);                 // 0x00927FD8
};

#endif
