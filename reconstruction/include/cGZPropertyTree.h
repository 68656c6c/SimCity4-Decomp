#ifndef SC4_CGZPROPERTYTREE_H
#define SC4_CGZPROPERTYTREE_H

#include "cGZPropertyIter.h"

struct cGZPropertyTree
{
	cGZPropertyNode *header;
	uint32_t count;
	void init();                                                // 0x0092E6C9
	~cGZPropertyTree();                                         // 0x0097F179
	cGZPropertyNode *lower(const uint32_t *key);                // 0x0098129C
	void clear();                                               // 0x0097F150
	void erase_subtree(cGZPropertyNode *n);                     // 0x0097F123
	void erase_one(cGZPropertyIter it);                         // 0x00927CF8
	void erase_range(cGZPropertyIter first, cGZPropertyIter last);   // 0x0097F190
	void erase(cGZPropertyIter first, cGZPropertyIter last);    // 0x0097F3F6
};

#endif
