// flags: o1
// cGZWinOptGrp: puts the caption at the top and the buttons in columns below it.
#include "cGZWinOptGrp.h"
#include "cIGZWinBtn.h"
#include "cIGZWinText.h"

#pragma code_seg(".text$009C8002")
bool cGZWinOptGrp::on_layout(int32_t width, int32_t height)
{
	int32_t y;
	int32_t firstY = gutterY;
	if (optGrpFlags & kFlagCaption)
	{
		cIGZWinText *caption = 0;
		GetChildAs(kCaptionID, 0x212CDC1F, reinterpret_cast<void **>(&caption));
		if (caption)
		{
			caption->FitWindowToText(false, false);
			caption->AsIGZWin()->GZWinMoveTo(gutterX, gutterY);
			firstY = gutterY + firstY + caption->AsIGZWin()->GetH();
			caption->Release();
		}
	}
	if (autoFillType != kFillNone)
	{
		int32_t columnWidth = 0;
		int32_t x = gutterX;
		y = firstY;
		int32_t limit = height - gutterY;
		cGZWinChildList *list = lock_child_list_read();
		std::list<cIGZWin *>::reverse_iterator it = list->children.rbegin();
		std::list<cIGZWin *>::reverse_iterator last = list->children.rend();
		cIGZWinBtn *button;
		while (it != last)
		{
			if ((*it)->QueryInterface(0x8810, reinterpret_cast<void **>(&button)))
			{
				cIGZWin *window = button->AsIGZWin();
				if (window->GetH() + y > limit)
				{
					x += gutterX + columnWidth;
					y = firstY;
				}
				int32_t buttonWidth = window->GetW();
				if (buttonWidth > columnWidth)
					columnWidth = buttonWidth;
				window->GZWinMoveTo(x, y);
				y += window->GetH();
				button->Release();
				button = 0;
			}
			++it;
		}
		unlock_child_list_read(list);
	}
	return true;
}

#pragma code_seg()
