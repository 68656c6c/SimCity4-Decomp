#include <string.h>
#include <string>
#include "cIGZWinBMP.h"
#include "cIGZWinMgr.h"
#include "cSC4WinLotConfigurationEditor.h"

uint32_t SC4DoPopupStringListMenu(cIGZWin *win, int32_t x, int32_t y, const std::vector<cRZString> &items, cRZString *chosenText, uint32_t flags);   // 0x005F9F10

#pragma code_seg(".text$00486930")
void cSC4WinLotConfigurationEditor::DoLotFoundationMenu(int32_t x, int32_t y)
{
	std::vector<cRZString> items;
	items.push_back(cRZString("Set Lot Foundation..."));
	items.push_back(cRZString("Delete Lot Foundation"));
	items.push_back(cRZString("---"));
	items.push_back(cRZString("Help... (F1)"));
	lotImage->AsIGZWin()->WindowToWindowCoordinates(this, x, y);
	int32_t choice = SC4DoPopupStringListMenu(this, x, y, items, 0, 0);
	winMgr->GZSetFocus(this);
	if (choice == 0)
	{
		DoSetFoundationUI(LotFoundationIsPresent(), 0);
	}
	else if (choice == 1)
	{
		if (LotFoundationIsPresent())
		{
			uint32_t answer = MessageBoxA(cRZString("Are you sure you want to remove the lot foundation?"), 3);
			if (answer == 0x5301814c)
			{
				AddLotFoundation(0, false);
				dataHasChanged = true;
				SetTitle();
				DrawCurrentLotConfiguration();
				InvalidateSelfAndParents();
			}
		}
	}
	else if (choice == 2)
	{
	}
	else if (choice == 3)
	{
		DoShowHelpUI(0);
	}
}
#pragma code_seg()
