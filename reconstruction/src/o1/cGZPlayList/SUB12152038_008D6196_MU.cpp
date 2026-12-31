// flags: o1
// Radio / playlist code of the framework (0x8D3xxx-0x8D6xxx). Names inferred from the Mac build
// (cRZRadio_008D6196, cRZDiskRadioStation_008D6196, cGZPlayList).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <algorithm>
#include <new>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"
#include "cGZPlayList.h"

// the object at +0x40 of a disk station is its song
#define B(o) (*(uint8_t *)((char *)this + (o)))
#define W(o) (*(uint32_t *)((char *)this + (o)))
#define STR(o) (*(cRZString *)((char *)this + (o)))

// cRZRadio is also reached through its cIGZRadio part at +0x1C
// and through its message sink at +0x20
#pragma code_seg(".text$008D6196")
void cGZPlayList::AddNextPathSegment(cRZString &s, cRZString &out)
{
	cRZString seg;
	if (!GrabSegment(s, seg, 0))
		return;
	if (seg.BeginsWith(".", 1))
	{
		const char *p = seg.ToChar();
		const char *e = p + seg.Strlen();
		int n = 0;
		while (p < e)
		{
			if (*p++ != '.')
				break;
			++n;
		}
		--n;
		if (n != 0)
		{
			int k = n;
			do
				StripEndSegment(out);
			while (--k);
		}
	}
	else
		out.Append(seg);
}

#pragma code_seg()
// submitted: noratheexplora
