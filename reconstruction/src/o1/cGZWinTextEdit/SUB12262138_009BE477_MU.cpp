// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZWinScrollbar.h"
#include "cIGZBuffer.h"
#include "cIGZWinCtrlMgr.h"

cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72

#pragma code_seg(".text$009BE477")
bool cGZWinTextEdit::AddScrollBar(bool vertical, bool horizontal)
{
	bool created = false;
	if (vertical && (editFlags & kFlagVerticalScrollBar) && !verticalScrollBar)
	{
		cIGZWinCtrlMgr *controls = RZGetWinCtrlMgr();
		created = true;
		if (controls)
			verticalScrollBar = controls->CreateScrollbar(0, 2, 0, 0x64, 0);
		if (verticalScrollBar)
		{
			if (verticalScrollBarImage)
			{
				if (verticalScrollBarImageArea.IsEmpty())
					verticalScrollBar->ImageSetup(*verticalScrollBarImage->GetBufferArea(), verticalScrollBarImage, 0);
				else
					verticalScrollBar->ImageSetup(verticalScrollBarImageArea, verticalScrollBarImage, 0);
			}
			ChildAdd(verticalScrollBar->AsIGZWin());
		}
		else
			static_cast<cIGZWinTextEdit *>(this)->ClearFlag(kFlagVerticalScrollBar);
	}
	if (horizontal && (editFlags & kFlagHorizontalScrollBar) && !horizontalScrollBar)
	{
		cIGZWinCtrlMgr *controls = RZGetWinCtrlMgr();
		created = true;
		if (controls)
			horizontalScrollBar = controls->CreateScrollbar(1, 1, 0, 0x64, 0);
		if (horizontalScrollBar)
		{
			if (horizontalScrollBarImage)
			{
				if (horizontalScrollBarImageArea.IsEmpty())
					horizontalScrollBar->ImageSetup(*horizontalScrollBarImage->GetBufferArea(), horizontalScrollBarImage, 0);
				else
					horizontalScrollBar->ImageSetup(horizontalScrollBarImageArea, horizontalScrollBarImage, 0);
			}
			ChildAdd(horizontalScrollBar->AsIGZWin());
		}
		else
			static_cast<cIGZWinTextEdit *>(this)->ClearFlag(kFlagHorizontalScrollBar);
	}
	if (created)
	{
		RecalculateAll();
		SetScrollBarSizes();
		SetScrollBarValues(true);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
