// flags: o1
#include "cGZWinGrid.h"

class cIGZCtlA : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

#pragma code_seg()
#pragma code_seg()

#define BARWIN(m) (static_cast<cIGZCtlA *>(m)->AsIGZWin())
#pragma code_seg(".text$009A7405")
bool cGZWinGrid::SetScrollBarPositions()
{
	if (scrollBarV)
	{
		cIGZWin *bar = BARWIN(scrollBarV);
		cRZRect area(GetW() - bar->GetW(), 0, GetW(), GetH());
		if (flags & 8)
		{
			area.top = headerSizes[0] + gutters[1];
			if (flags & 0x200)
				++area.top;
		}
		if (scrollBarH)
			area.bottom -= BARWIN(scrollBarH)->GetH();
		BARWIN(scrollBarV)->SetArea(area.left, area.top, area.right, area.bottom);
	}
	if (scrollBarH)
	{
		cIGZWin *bar = BARWIN(scrollBarH);
		cRZRect area(0, GetH() - bar->GetH(), GetW(), GetH());
		if (flags & 0x10)
		{
			area.left = headerSizes[1] + gutters[0] + 1;
			if (flags & 0x200)
				++area.left;
		}
		if (scrollBarV)
			area.right -= BARWIN(scrollBarV)->GetW();
		BARWIN(scrollBarH)->SetArea(area.left, area.top, area.right, area.bottom);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
