// flags: o1
// cGZWinOptGrp: the least size where the buttons stand in columns.
#include "cGZWinOptGrp.h"
#include "cIGZWinBtn.h"
#include "cIGZWinText.h"

#pragma code_seg(".text$009C7E26")
bool cGZWinOptGrp::get_min_max_info_auto(cRZRect &info)
{
	int32_t limit = autoFillHeight - gutterY;
	int32_t columnWidth = 0;
	int32_t firstY = gutterY;
	info.left = gutterX;
	info.top = gutterY;
	info.right = 0xFFFF;
	info.bottom = 0xFFFF;
	if (optGrpFlags & kFlagCaption)
	{
		cIGZWinText *title = 0;
		if (GetChildAs(kCaptionID, 0x212CDC1F, reinterpret_cast<void **>(&title)))
		{
			title->FitWindowToText(false, false);
			int32_t width = title->AsIGZWin()->GetW() + gutterX;
			if (width > info.left)
				info.left = width;
			info.top += title->AsIGZWin()->GetH();
			firstY = gutterY + firstY + title->AsIGZWin()->GetH();
			title->Release();
		}
	}
	int32_t y = firstY;
	int32_t x = gutterX;
	cGZWinChildList *list = lock_child_list_read();
	std::list<cIGZWin *>::reverse_iterator it = list->children.rbegin();
	std::list<cIGZWin *>::reverse_iterator last = list->children.rend();
	while (it != last)
	{
		cIGZWinBtn *button;
		if ((*it)->QueryInterface(0x8810, reinterpret_cast<void **>(&button)))
		{
			int32_t width = button->AsIGZWin()->GetW();
			if (width > columnWidth)
				columnWidth = width;
			if (button->AsIGZWin()->GetH() + y > limit)
			{
				x += gutterX + columnWidth;
				columnWidth = width;
				y = firstY;
			}
			y += button->AsIGZWin()->GetH();
			if (x + columnWidth > info.left)
				info.left = x + columnWidth;
			if (y > info.top)
				info.top = y;
			(*it)->Release();
		}
		++it;
	}
	unlock_child_list_read(list);
	info.left += gutterX;
	info.top += gutterY;
	return true;
}
#pragma code_seg()
