#include <string.h>
#include <string>
#include "cIGZWinBMP.h"
#include "cIGZWinMgr.h"
#include "cSC4WinLotConfigurationEditor.h"

uint32_t SC4DoPopupStringListMenu(cIGZWin *win, int32_t x, int32_t y, const std::vector<cRZString> &items, cRZString *chosenText, uint32_t flags);   // 0x005F9F10

#pragma code_seg(".text$004805B0")
void cSC4WinLotConfigurationEditor::DoFenceMenu(int32_t x, int32_t y)
{
	std::vector<cRZString> items;
	items.push_back(cRZString("Set Fence Type..."));
	items.push_back(cRZString("---"));
	items.push_back(cRZString("Help... (F1)"));
	lotImage->AsIGZWin()->WindowToWindowCoordinates(this, x, y);
	int32_t choice = SC4DoPopupStringListMenu(this, x, y, items, 0, 0);
	winMgr->GZSetFocus(this);
	if (choice == 0)
	{
		MessageBoxA(cRZString("Sorry, the fence options menu isn't implemented yet and won't be implemented until fence functionality is in place."), 0);
	}
	else if (choice == 1)
	{
	}
	else if (choice == 2)
	{
		DoShowHelpUI(0);
	}
}
#pragma code_seg()
