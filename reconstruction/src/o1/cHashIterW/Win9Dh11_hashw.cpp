// flags: o1
// cWinHashW (hash of window pointers, class name from dec/f50_wm2.cpp): a
// bucketed chain table. Buckets are a vector at +4, the element count at +0x10.
#include <stddef.h>

class cIGZWin;

struct cHashNodeW
{
	cHashNodeW *next;   // +0
	cIGZWin *value;     // +4
};

class cHashIterW
{
public:
	cHashNodeW *Advance9DBB42();   // 0x009DBB42
	cHashIterW &Next();            // 0x009DBC2D

	cHashNodeW *cur;   // +0
};

#pragma code_seg(".text$009DBC2D")
cHashIterW &cHashIterW::Next()
{
	cHashNodeW *n = cur->next;
	if (!n)
		n = Advance9DBB42();
	cur = n;
	return *this;
}
#pragma code_seg()
