#ifndef SC4_HASHITERA_H
#define SC4_HASHITERA_H
// HashIterA, from src/o1/cGZSndMgr/SndMessageService.cpp.
#include "gzcom.h"
struct HashNode;
struct HashTblA;

struct HashIterA
{
	HashIterA() {}
	HashIterA(HashNode *n, HashTblA *t) : node(n), table(t) {}
	HashIterA(const HashIterA &o) : node(o.node), table(o.table) {}
	HashNode *node;
	HashTblA *table;
	void Increment();   // 0x00969127
};

#endif
