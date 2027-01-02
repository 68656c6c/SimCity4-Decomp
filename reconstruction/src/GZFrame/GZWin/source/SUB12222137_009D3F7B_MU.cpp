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

#pragma code_seg(".text$009D3F7B")
bool cGZWinF2::SetSlotObj(int32_t index, cIGZBuffer *obj, const cRZRect *rect)
{
	if (index >= 0 && index < 4)
	{
		if ((uint32_t)index >= recs.size())
			recs.resize(index + 1);
		if (obj)
			obj->AddRef();
		if (recs[index].obj)
			recs[index].obj->Release();
		recs[index].obj = obj;
		recs[index].rect = *rect;
		if (obj && recs[index].rect.IsEmpty())
		{
			recs[index].rect.Set(0, 0, obj->Width(), obj->Height());
		}
		if ((uint32_t)recs[index].rect.Width() > int12C)
			int12C = recs[index].rect.Width();
		if ((uint32_t)recs[index].rect.Height() > int128)
			int128 = recs[index].rect.Height() + 2;
		return true;
	}
	return false;
}
#pragma code_seg()
