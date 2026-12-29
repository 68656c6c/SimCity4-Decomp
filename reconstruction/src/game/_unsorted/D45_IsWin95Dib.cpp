// A GDI/DrawDib back-buffer window helper (vtable 0x00ACC9D0 neighbours; names inferred).
#include <vector>
#include <string.h>
#include "cRZRefCount.h"

template<int N> struct Idx {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template<> struct Fill<0> {};

extern "C"
{
	__declspec(dllimport) int __stdcall GetVersionExA(void *v);
}

struct sOSVersion   // OSVERSIONINFOA
{
	uint32_t size, major, minor, build, platform;
	char text[128];
};

bool IsWin95Dib();
extern int gDibIsWin95;   // 0x00B623EC (0 unknown, 1 yes, 2 no)

#pragma code_seg(".text$008F32A0")
bool IsWin95Dib()
{
	if (gDibIsWin95 == 0)
	{
		sOSVersion v;
		v.size = sizeof(sOSVersion);
		if (GetVersionExA(&v) == 0 || (v.platform == 1 && v.major == 4 && v.minor == 0))
			gDibIsWin95 = 1;
		else
		{
			gDibIsWin95 = 2;
			return false;
		}
	}
	else if (gDibIsWin95 != 1)
		return false;
	return true;
}











#pragma code_seg()

#pragma code_seg()



#pragma code_seg()

#pragma code_seg()

