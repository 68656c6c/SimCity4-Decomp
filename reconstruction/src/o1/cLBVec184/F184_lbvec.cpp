// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include <vector>
#include "cGZWinListBox.h"

#pragma warning(disable: 4716)

// ---- f184: the vector<cLBItem>(n) constructor at 0x009CAAB7 written out through a
// derived struct (the default-constructed fill element is a plain layout copy
// of cLBItem: its constructor is the string constructor 0x00578390 and the
// destructor stores no vptr).
void __cdecl RZSTLFree184(void *p);   // 0x0090CF63
struct cLBTmp184
{
	void *vt;
	char *s0, *s1, *s2;
	uint32_t rc;
	uint32_t value;
	cLBTmp184 &Init();   // 0x00578390
	~cLBTmp184() { if (s0) RZSTLFree184(s0); }
};
#define protected public
struct cLBVec184 : public std::_Vector_base<cLBItem, std::allocator<cLBItem> >
{
	cLBVec184(size_t n);
};

#pragma code_seg(".text$009CAAB7")
cLBVec184::cLBVec184(size_t n) : std::_Vector_base<cLBItem, std::allocator<cLBItem> >(n, std::allocator<cLBItem>())
{
	cLBTmp184 tmp;
	tmp.Init();
	tmp.value = 0;
	_M_finish = std::uninitialized_fill_n(_M_start, n, *(const cLBItem *)&tmp);
}

#pragma code_seg()
