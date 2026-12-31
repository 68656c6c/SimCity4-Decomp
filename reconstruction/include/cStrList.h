#ifndef SC4_CSTRLIST_H
#define SC4_CSTRLIST_H

#include "cStrAlloc.h"
#include "cStrIter.h"

class cRZString;

struct cStrList
{
	cStrList(const cStrAlloc &alloc = cStrAlloc());   // 0x0043AEF0 (a list of cRZString)
	~cStrList();   // 0x0043AF20
	void pop_front();   // 0x004974C0
	cStrIter erase(cStrIter it);   // 0x00456AB0
	void erase_range(cStrIter first, cStrIter &last);   // 0x007B6F80
	cStrIter erase2(cStrIter first, cStrIter last);   // 0x007B6F80
	cStrIter begin();
	cStrIter end();
	void push_front(const cRZString &s);   // 0x0091B32D
	cStrIter insert(cStrIter pos, const cRZString &s);   // 0x00457250
	void push_back(const cRZString &s);   // 0x004580E0
	void *node;
};

#endif
