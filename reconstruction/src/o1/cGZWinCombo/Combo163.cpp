// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"

#pragma code_seg(".text$009CED39")
bool cGZWinCombo::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	bool alt;
	switch (key)
	{
	case 0x26:
		SetSelection(selection - 1, true);
		break;
	case 0x28:
		alt = ((modifiers >> 2) & 1) != 0;
		if (alt)
			do_drop_down();
		else
			SetSelection(selection + 1, true);
		break;
	default:
		return SendMsg(notificationTarget, 5, key, modifiers, 0);
	}
	return true;
}

#pragma code_seg(".text$009CF097")
void cGZWinCombo::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t w = right - left;
	int32_t h = bottom - top;
	cRZRect info;
	GetMinMaxInfo(info);
	if (w < info.left)
		w = info.left;
	if (h < info.top)
		h = info.top;
	if (w == GetW() && h == GetH())
		cGZWin::SetArea(left, top, right, bottom);
	else
	{
		layout(w, h);
		cGZWin::SetArea(left, top, left + w, top + h);
	}
}


#pragma code_seg(".text$009CF742")
void cGZWinCombo::RemoveAllStrings()
{
	strings.erase(strings.begin(), strings.end());
	stringCount = 0;
	selection = -1;
	dirty = true;
}


#pragma code_seg()
