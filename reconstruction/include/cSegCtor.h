#ifndef SC4_CSEGCTOR_H
#define SC4_CSEGCTOR_H
// cSegCtor, from src/o1/cSegCtor/F146_seg.cpp.
// The name is ours.
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZString.h"
#include <list>

struct cSegCtor
{
	cRZString name;
	uint32_t a;
	uint32_t b;
	std::list<int> segs;
	cSegCtor(cIGZString *n, uint32_t x, uint32_t y);   // 0x0093A42E
	~cSegCtor();                                       // 0x0093A462
};

#endif
