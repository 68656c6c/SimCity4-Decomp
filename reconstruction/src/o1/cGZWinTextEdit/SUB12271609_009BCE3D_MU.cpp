// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZWinScrollbar.h"

// 0x009BCE3D: puts the horizontal scroll bar along the bottom edge and the vertical one along the right edge;
// when both are there, each leaves the corner free for the other.
#pragma code_seg(".text$009BCE3D")
void cGZWinTextEdit::SetScrollBarSizes()
{
	if (verticalScrollBar && horizontalScrollBar)
	{
		horizontalScrollBar->AsIGZWin()->SetArea(0, GetH() - horizontalScrollBar->AsIGZWin()->GetH(), GetW() - verticalScrollBar->AsIGZWin()->GetW(), GetH());
		verticalScrollBar->AsIGZWin()->SetArea(GetW() - verticalScrollBar->AsIGZWin()->GetW() + 1, 0, GetW(), GetH() - horizontalScrollBar->AsIGZWin()->GetH());
	}
	else if (verticalScrollBar)
		verticalScrollBar->AsIGZWin()->SetArea(GetW() - verticalScrollBar->AsIGZWin()->GetW() + 1, 0, GetW(), GetH());
	else if (horizontalScrollBar)
		horizontalScrollBar->AsIGZWin()->SetArea(0, GetH() - horizontalScrollBar->AsIGZWin()->GetH(), GetW(), GetH());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
