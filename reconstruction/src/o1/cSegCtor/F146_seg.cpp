// flags: o1
// cSegCtor (inferred name from 0x93A42E; 0x20 bytes): a name string, two
// words and a std::list<int> of segments.  Used by the director class 3BC9.
#include <stdio.h>
#include <string.h>
#include <string>
#include <list>
#include <new>
#include "gzcom.h"
#include "cRZString.h"

struct cSegCtor
{
	cRZString name;
	uint32_t a;
	uint32_t b;
	std::list<int> segs;
	cSegCtor(cIGZString *n, uint32_t x, uint32_t y);   // 0x0093A42E
	~cSegCtor();                                       // 0x0093A462
};

#pragma code_seg(".text$0093A42E")
cSegCtor::cSegCtor(cIGZString *n, uint32_t x, uint32_t y)
{
	static_cast<cIGZString &>(name) = *n;
	a = x;
	b = y;
}

#pragma code_seg(".text$0093A462")
cSegCtor::~cSegCtor()
{
	segs.erase(segs.begin(), segs.end());
}
#pragma code_seg()
