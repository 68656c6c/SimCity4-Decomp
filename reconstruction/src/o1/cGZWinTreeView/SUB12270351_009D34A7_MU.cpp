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

bool F126TextCmp_009D34A7(cLIText *a, cLIText *b);   // 0x009D1708 (in f126_a.cpp)

#pragma code_seg(".text$009D34A7")
int32_t cGZWinF2::AddSlotObj(cIGZBuffer *obj, const cRZRect *r)
{
	if (obj)
	{
		obj->AddRef();
		cRecF2 rec;
		rec.obj = obj;
		rec.rect = *r;
		if (rec.rect.IsEmpty())
			rec.rect.Set(0, 0, obj->Width(), obj->Height());
		if ((uint32_t)rec.rect.Width() > int12C)
			int12C = rec.rect.Width();
		if ((uint32_t)rec.rect.Height() > int128)
			int128 = rec.rect.Height() + 2;
		recs.push_back(rec);
		return recs.size() - 1;
	}
	return -1;
}
#pragma code_seg()
