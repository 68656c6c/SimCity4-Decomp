// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include <math.h>
#include "cGZWinF2.h"

class cIGZWinSlider;

// ---- the grid window's surface (slots as used by the paint code)
template <int K, int N> struct FIdx {};
template <class B, int K, int N> struct FPad : FPad<B, K, N - 1> { virtual void fp(FIdx<K, N>) = 0; };
template <class B, int K> struct FPad<B, K, 0> : B {};
struct cF2Pad0 : cIGZUnknown {};
struct cF2SurfA : FPad<cF2Pad0, 1, 3> { virtual bool Lock(uint32_t f) = 0; virtual void Unlock(uint32_t f) = 0; };
struct cF2SurfB : FPad<cF2SurfA, 2, 4> { virtual const cRZRect *GetRect() = 0; };
struct cF2SurfC : FPad<cF2SurfB, 3, 7> { virtual void FillRect(uint32_t color, const cRZRect *r, uint32_t f) = 0; };
typedef cF2SurfC cF2Surf;

#pragma code_seg(".text$009CFD0B")
bool cGZWinF2::DoMessage(cGZMessage &msg)
{
	if (msg.type == 3)
	{
		if (msg.data1 == 0x887113A3)
		{
			if (msg.data2 == 0x1756BAC7)
				f140 = sbA->GetValue();
		}
		if (msg.data1 == 0x887113A3)
		{
			if (msg.data2 == 0x1756BAC6)
			{
				pos158 = sbB->GetValue();
				uint32_t last = pos158 + pad164 - 1;
				pad15C = last;
				if (last > limit160 - 1)
					pad15C = limit160 - 1;
			}
		}
	}
	return cGZWin::DoMessage(msg);
}

#pragma code_seg()
