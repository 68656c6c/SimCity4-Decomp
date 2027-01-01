#include "cSC4View3DWin.h"

#pragma code_seg(".text$007EF7A0")
void cSC4View3DWin::ClearCursorText(uint32_t id)
{
	for (std::list<CursorText>::iterator it = cursorTexts.begin(); it != cursorTexts.end(); ++it)
	{
		if (it->id == id)
		{
			cursorTexts.erase(it);
			break;
		}
	}
	CursorTextChanged();
}
#pragma code_seg()
