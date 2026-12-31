// flags: o1
// cGZWinCombo: the arrow keys, the size, and removing all strings.
#include "cGZWinCombo.h"

inline bool IsAltDown(uint32_t modifiers) { return ((modifiers >> 2) & 1) != 0; }

#pragma code_seg(".text$009CED39")
bool cGZWinCombo::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	switch (key)
	{
	case 0x26:   // up
		SetSelection(selection - 1, true);
		break;
	case 0x28:   // down
		if (IsAltDown(modifiers))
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
	int32_t width = right - left;
	int32_t height = bottom - top;
	cRZRect info;
	GetMinMaxInfo(info);
	if (width < info.left)
		width = info.left;
	if (height < info.top)
		height = info.top;
	if (width == GetW() && height == GetH())
		cGZWin::SetArea(left, top, right, bottom);
	else
	{
		layout(width, height);
		cGZWin::SetArea(left, top, left + width, top + height);
	}
}

#pragma code_seg(".text$009CF742")
void cGZWinCombo::RemoveAllStrings()
{
	strings.erase(strings.begin(), strings.end());
	stringCount = 0;
	selection = -1;
	stringWidthDirty = true;
}

#pragma code_seg()
