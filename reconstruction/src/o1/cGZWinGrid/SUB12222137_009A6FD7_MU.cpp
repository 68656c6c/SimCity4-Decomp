// flags: o1
// cGZWinGrid::AddScrollBar: makes the scroll bars that the flags ask for and that are missing.
#include "cGZWinGrid.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZBuffer.h"

#pragma code_seg()
#pragma code_seg(".text$009A6FD7")
bool cGZWinGrid::AddScrollBar(bool vertical, bool horizontal)
{
	bool changed = false;
	if (vertical && (flags & 4) && !scrollBarV)
	{
		changed = true;
		scrollBarV = RZGetWinCtrlMgr()->CreateScrollbar(0x1A7C4511, 2, 0, 100, 0);
		if (scrollBarV)
		{
			if (scrollImageV)
			{
				if (scrollImageAreaV.IsEmpty())
					scrollBarV->ImageSetup(*scrollImageV->GetBufferArea(), scrollImageV, 0);
				else
					scrollBarV->ImageSetup(scrollImageAreaV, scrollImageV, 0);
			}
			cIGZWin *focused = GetFocusWindow();
			ChildAdd(scrollBarV->AsIGZWin());
			FocusWindow(focused);
		}
		else
			ClearFlag(4);
	}
	if (horizontal && (flags & 2) && !scrollBarH)
	{
		changed = true;
		scrollBarH = RZGetWinCtrlMgr()->CreateScrollbar(0x1A7C4510, 1, 0, 100, 0);
		if (scrollBarH)
		{
			if (scrollImageH)
			{
				if (scrollImageAreaH.IsEmpty())
					scrollBarH->ImageSetup(*scrollImageH->GetBufferArea(), scrollImageH, 0);
				else
					scrollBarH->ImageSetup(scrollImageAreaH, scrollImageH, 0);
			}
			cIGZWin *focused = GetFocusWindow();
			ChildAdd(scrollBarH->AsIGZWin());
			FocusWindow(focused);
		}
		else
			ClearFlag(2);
	}
	if (changed)
		layoutDirty = true;
	return true;
}
#pragma code_seg()
