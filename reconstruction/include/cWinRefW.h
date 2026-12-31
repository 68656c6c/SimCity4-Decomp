#ifndef SC4_CWINREFW_H
#define SC4_CWINREFW_H
// The name is ours; the original is cRZAutoRefCount<cIGZWin>.

#include "cIGZWin.h"

// auto-reference with out-of-line members (copy 0x4E4BB0, from-pointer 0x4F20C0, assign 0x5447B0)
class cWinRefW
{
public:
	cWinRefW() : p(0) {}
	cWinRefW(cIGZWin *q);   // 0x004F20C0
	cWinRefW(const cWinRefW &o);   // 0x004E4BB0
	cWinRefW &operator=(cIGZWin *q);   // 0x005447B0
	operator cIGZWin *() const { return p; }
	cIGZWin *operator->() const { return p; }
	~cWinRefW()
	{
		if (p)
			p->Release();
	}
	cIGZWin *p;
};

#endif
