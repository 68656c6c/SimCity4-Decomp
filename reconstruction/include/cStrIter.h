#ifndef SC4_CSTRITER_H
#define SC4_CSTRITER_H

struct cStrNode { cStrNode *next; cStrNode *prev; };

struct cStrIter
{
	cStrIter() {}
	cStrIter(cStrNode *n) : node(n) {}
	cStrIter(const cStrIter &o) : node(o.node) {}
	cStrNode *node;
};

#endif
