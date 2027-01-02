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

#pragma code_seg(".text$009D2FD6")
void cGZWinF2::LayoutItem(cItemF2 *item, uint32_t *count, int32_t depth, uint32_t *maxWidth)
{
	if (item)
	{
		if (!item->b45 || GetFlagF(2))
		{
			item->f7C = *count;
			item->b47 = true;
			vecF8.push_back(item);
		}
		uint32_t pad = 0;
		if (GetFlagF(4) && int12C > int130)
			pad = (int12C - int130) >> 1;
		uint32_t width = 0;
		if (item->b45)
		{
			if (!GetFlagF(2))
			{
				for (std::list<cItemF2 *>::iterator it = item->kids.begin(); it != item->kids.end(); ++it)
					LayoutItem(*it, count, depth, maxWidth);
				return;
			}
		}
		else
			width = (int130 + int134 + pad) * depth + int130 + int134 + pad;
		// (both arms are the same: the binary still makes the call and tests its result at 0x009D30B2)
		if (GetFlagF(4))
			width += int134 + int12C;
		else
			width += int134 + int12C;
		width += item->obj->MeasureText(&*item->text.begin(), item->text.size()) + 3;
		if (width > *maxWidth)
			*maxWidth = width;
		(*count)++;
		if (item->b44)
		{
			if (!item->b45)
				depth++;
			for (std::list<cItemF2 *>::iterator it = item->kids.begin(); it != item->kids.end(); ++it)
				LayoutItem(*it, count, depth, maxWidth);
		}
	}
}
#pragma code_seg()
