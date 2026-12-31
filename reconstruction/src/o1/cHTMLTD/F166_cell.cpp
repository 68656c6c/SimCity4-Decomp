// flags: o1
// Small methods of a browser-side service class (vtable 0x00ACCE48; inferred).
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"

class cHtmlCell2
{
public:
	virtual void v0();
	char pad_0x4[0x39 - 4];
	bool nowrap;
	void SetNowrap(const cRZString &s);   // 0x008FFF0A
};

#pragma code_seg(".text$008FFF0A")
void cHtmlCell2::SetNowrap(const cRZString &s)
{
	nowrap = true;
	if (s.size() != 0)
	{
		cRZString t(s);
		t.MakeUpper();
	}
}
#pragma code_seg()
