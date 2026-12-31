#ifndef SC4_CPAIRVECTOR_H
#define SC4_CPAIRVECTOR_H
// cPairVector, from src/o1/cPairVector/ChildVecPair.cpp.
// The name is ours.
#include "gzcom.h"
class cIChildAllocator;
struct cPair;

struct cPairVector
{
	cPair *begin;
	cPair *end;
	cPair *cap;
	uint32_t pad0C;
	cIChildAllocator *allocator;
	uint32_t pad14;
	cPairVector();                                          // 0x00944A77
	void push_back(const cPair &item);                      // 0x00944A48
	void insert_aux(cPair *pos, const cPair &item);         // 0x0094470A
	cPair *uninitialized_copy(cPair *first, cPair *last, cPair *result);   // 0x00944672
	cPair *copy_backward(cPair *first, cPair *last, cPair *result);        // 0x0094469A
	cPair *erase(cPair *first, cPair *last);                // 0x00944B4E
};

#endif
