#ifndef SC4_CCHILDVECTOR_H
#define SC4_CCHILDVECTOR_H

#include "gzcom.h"

class cIChildAllocator;

struct cChildVector
{
	cIGZUnknown **begin;
	cIGZUnknown **end;
	cIGZUnknown **cap;
	uint32_t pad0C;
	cIChildAllocator *allocator;
	uint32_t pad14;
	uint32_t size() const { return end - begin; }
	cIGZUnknown *operator[](uint32_t i) const { return begin[i]; }
	cChildVector();                                      // 0x0094C05E
	void push_back(cIGZUnknown *const &item);            // 0x0094C037
	void insert_aux(cIGZUnknown **pos, cIGZUnknown *const &item);   // 0x0094BF3B
	cIGZUnknown **uninitialized_copy(cIGZUnknown **first, cIGZUnknown **last, cIGZUnknown **result);   // 0x0094BCEB
	cIGZUnknown **copy_backward(cIGZUnknown **first, cIGZUnknown **last, cIGZUnknown **result);       // 0x0094BD13
	void erase(cIGZUnknown **first, cIGZUnknown **last); // 0x0094C113
	~cChildVector();                                     // 0x009446E4
};

#endif
