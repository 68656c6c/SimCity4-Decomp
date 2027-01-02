// flags: o1
// cGZWinScrollbar2 (class 0x4B42DA5D): constructor and destructor.
#include "cGZWinScrollbar2.h"
#include "cIGZBuffer.h"

#pragma code_seg(".text$009D8004")
cGZWinScrollbar2::~cGZWinScrollbar2()
{
}

#pragma code_seg(".text$009D9445")
cGZWinScrollbar2::cGZWinScrollbar2()
	: value(0), minimum(0), maximum(0x100), pageSize(0x10), pageOverlap(1), lineSize(1), arrowSize(0), trackCap(0), trackMiddle(0),
	  thumbCap(0), thumbMiddle(0), thumbPosition(0), thumbSize(1), layoutFlags(0), vertical(1),
	  hoverPart(0), pressedPart(0)
{
	fixedWidth = 0;
	fixedHeight = 0;
	flags &= ~0x8000;
	cGZWinScrollbar2::SetArea(0, 0, 0x20, 0x60);
}

#pragma code_seg()
