#include <algorithm>
#include <string>
#include "cGZWinGrid.h"
#include "cIGZWinBtn.h"
#include "cIGZWinMgr.h"
#include "cIGZWinSpinner.h"
#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

class cModalWindowHost_00480D10   // the object at 0x00B43CE0, the names are ours
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void EndModal(cIGZWin *window);                  // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void StartModal(cIGZWin *window, bool value);    // +0x28
};
extern cModalWindowHost_00480D10 *DAT_00b43ce0_00480D10;
extern cIGZWin *DAT_00b43dc8_00480D10;

cIGZWin *SC4CreateWindowFromScript(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390

#pragma code_seg(".text$00480D10")
bool cSC4WinLotConfigurationEditor::DoSetLotCompatibilitiesUI()
{
	bool accepted = false;
	cGZPersistResourceKey key(0, 0x96a006b0, 0xe9263d4d);
	// The parent is a local of its own: at 0x00480D2B the key's address goes to eax while ecx still
	// holds this (copied to esi only after the push). With DAT_00b43dc8_00480D10 written as the argument, this
	// is copied first and the address goes to ecx. The other dialogs of this class (0x0047DDF0,
	// 0x0047E650, 0x00480770, 0x00486BA0) start the same way.
	cIGZWin* parent = DAT_00b43dc8_00480D10;
	cIGZWin* dialog = SC4CreateWindowFromScript(key, parent, 0xe9264b49);
	if (dialog)
	{
		cIGZWinBtn* waterBox = 0;
		cIGZWinSpinner* foundationSlopeEdit = 0;
		cIGZWinSpinner* maxSlopeEdit = 0;
		cIGZWinSpinner* minSlopeEdit = 0;
		cIGZWinSpinner* growthStageEdit = 0;
		cIGZWinGrid* zoneGrid = 0;
		cIGZWinGrid* wealthGrid = 0;
		cIGZWinGrid* purposeGrid = 0;
		cIGZWinBtn* roadBoxes[4] = { 0, 0, 0, 0 };

		if (dialog->GetChildAs(0x294053db, 0x8810, (void**)&waterBox))
			waterBox->SetChecked(lotConfiguration->IsCompatibleWithWater());
		if (dialog->GetChildAs(0x294053da, 0x612ce0c3, (void**)&foundationSlopeEdit))
		{
			foundationSlopeEdit->SetValue((int)lotConfiguration->GetMaximumSlopeBeforeFoundation());
			foundationSlopeEdit->SetSpinnerFlag(0x4000, false);
		}
		if (dialog->GetChildAs(0xe9b98665, 0x612ce0c3, (void**)&maxSlopeEdit))
		{
			maxSlopeEdit->SetValue((int)lotConfiguration->GetMaximumSlope());
			maxSlopeEdit->SetSpinnerFlag(0x4000, false);
		}
		if (dialog->GetChildAs(0xe9b98666, 0x612ce0c3, (void**)&minSlopeEdit))
		{
			minSlopeEdit->SetValue((int)lotConfiguration->GetMinimumSlope());
			minSlopeEdit->SetSpinnerFlag(0x4000, false);
		}
		if (dialog->GetChildAs(0xc9b981c9, 0x612ce0c3, (void**)&growthStageEdit))
		{
			growthStageEdit->SetValue(lotConfiguration->GetGrowthStage());
			growthStageEdit->SetSpinnerFlag(0x4000, false);
		}
		if (dialog->GetChildAs(0x49405340, 0xdaa6b9be, (void**)&zoneGrid))
		{
			cRZString number;
			cRZString text;
			zoneGrid->ActLikeAListbox(2, 32, 0);
			zoneGrid->ClearSelection();
			number.Sprintf("%d", 1);
			text = "Low Density Residential";
			zoneGrid->SetCellTextValue(0, 0, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 0, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[1])
				zoneGrid->AddCellToSelection(0, 0, true);
			number.Sprintf("%d", 2);
			text = "Medium Density Residential";
			zoneGrid->SetCellTextValue(0, 1, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 1, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[2])
				zoneGrid->AddCellToSelection(0, 1, true);
			number.Sprintf("%d", 3);
			text = "High Density Residential";
			zoneGrid->SetCellTextValue(0, 2, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 2, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[3])
				zoneGrid->AddCellToSelection(0, 2, true);
			number.Sprintf("%d", 4);
			text = "Low Density Commercial";
			zoneGrid->SetCellTextValue(0, 3, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 3, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[4])
				zoneGrid->AddCellToSelection(0, 3, true);
			number.Sprintf("%d", 5);
			text = "Medium Density Commercial";
			zoneGrid->SetCellTextValue(0, 4, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 4, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[5])
				zoneGrid->AddCellToSelection(0, 4, true);
			number.Sprintf("%d", 6);
			text = "High Density Commercial";
			zoneGrid->SetCellTextValue(0, 5, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 5, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[6])
				zoneGrid->AddCellToSelection(0, 5, true);
			number.Sprintf("%d", 7);
			text = "Resource Industrial";
			zoneGrid->SetCellTextValue(0, 6, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 6, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[7])
				zoneGrid->AddCellToSelection(0, 6, true);
			number.Sprintf("%d", 8);
			text = "Light Industrial";
			zoneGrid->SetCellTextValue(0, 7, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 7, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[8])
				zoneGrid->AddCellToSelection(0, 7, true);
			number.Sprintf("%d", 9);
			text = "Heavy Industrial";
			zoneGrid->SetCellTextValue(0, 8, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 8, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[9])
				zoneGrid->AddCellToSelection(0, 8, true);
			number.Sprintf("%d", 10);
			text = "Military";
			zoneGrid->SetCellTextValue(0, 9, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 9, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[10])
				zoneGrid->AddCellToSelection(0, 9, true);
			number.Sprintf("%d", 11);
			text = "Airport";
			zoneGrid->SetCellTextValue(0, 10, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 10, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[11])
				zoneGrid->AddCellToSelection(0, 10, true);
			number.Sprintf("%d", 12);
			text = "Seaport";
			zoneGrid->SetCellTextValue(0, 11, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 11, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[12])
				zoneGrid->AddCellToSelection(0, 11, true);
			number.Sprintf("%d", 13);
			text = "Spaceport";
			zoneGrid->SetCellTextValue(0, 12, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 12, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[13])
				zoneGrid->AddCellToSelection(0, 12, true);
			number.Sprintf("%d", 14);
			text = " Landfill";
			zoneGrid->SetCellTextValue(0, 13, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 13, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[14])
				zoneGrid->AddCellToSelection(0, 13, true);
			number.Sprintf("%d", 15);
			text = "Plopped Building";
			zoneGrid->SetCellTextValue(0, 14, number.c_str(), number.size(), true, 0);
			zoneGrid->SetCellTextValue(1, 14, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->zoneTypes[15])
				zoneGrid->AddCellToSelection(0, 14, true);
		}
		if (dialog->GetChildAs(0x49405342, 0xdaa6b9be, (void**)&wealthGrid))
		{
			cRZString number;
			cRZString text;
			wealthGrid->ActLikeAListbox(2, 32, 0);
			wealthGrid->ClearSelection();
			number.Sprintf("%d", 1);
			text = "Low Wealth";
			wealthGrid->SetCellTextValue(0, 0, number.c_str(), number.size(), true, 0);
			wealthGrid->SetCellTextValue(1, 0, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->wealthTypes[1])
				wealthGrid->AddCellToSelection(0, 0, true);
			number.Sprintf("%d", 2);
			text = "Medium Wealth";
			wealthGrid->SetCellTextValue(0, 1, number.c_str(), number.size(), true, 0);
			wealthGrid->SetCellTextValue(1, 1, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->wealthTypes[2])
				wealthGrid->AddCellToSelection(0, 1, true);
			number.Sprintf("%d", 3);
			text = "High Wealth";
			wealthGrid->SetCellTextValue(0, 2, number.c_str(), number.size(), true, 0);
			wealthGrid->SetCellTextValue(1, 2, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->wealthTypes[3])
				wealthGrid->AddCellToSelection(0, 2, true);
		}
		if (dialog->GetChildAs(0x49405343, 0xdaa6b9be, (void**)&purposeGrid))
		{
			cRZString number;
			cRZString text;
			purposeGrid->ActLikeAListbox(2, 32, 0);
			purposeGrid->ClearSelection();
			number.Sprintf("%d", 1);
			text = "Residence";
			purposeGrid->SetCellTextValue(0, 0, number.c_str(), number.size(), true, 0);
			purposeGrid->SetCellTextValue(1, 0, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->purposeTypes[1])
				purposeGrid->AddCellToSelection(0, 0, true);
			number.Sprintf("%d", 2);
			text = "Services";
			purposeGrid->SetCellTextValue(0, 1, number.c_str(), number.size(), true, 0);
			purposeGrid->SetCellTextValue(1, 1, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->purposeTypes[2])
				purposeGrid->AddCellToSelection(0, 1, true);
			number.Sprintf("%d", 3);
			text = "Office";
			purposeGrid->SetCellTextValue(0, 2, number.c_str(), number.size(), true, 0);
			purposeGrid->SetCellTextValue(1, 2, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->purposeTypes[3])
				purposeGrid->AddCellToSelection(0, 2, true);
			number.Sprintf("%d", 4);
			text = "Tourism";
			purposeGrid->SetCellTextValue(0, 3, number.c_str(), number.size(), true, 0);
			purposeGrid->SetCellTextValue(1, 3, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->purposeTypes[4])
				purposeGrid->AddCellToSelection(0, 3, true);
			number.Sprintf("%d", 5);
			text = "Agriculture";
			purposeGrid->SetCellTextValue(0, 4, number.c_str(), number.size(), true, 0);
			purposeGrid->SetCellTextValue(1, 4, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->purposeTypes[5])
				purposeGrid->AddCellToSelection(0, 4, true);
			number.Sprintf("%d", 6);
			text = "Processing";
			purposeGrid->SetCellTextValue(0, 5, number.c_str(), number.size(), true, 0);
			purposeGrid->SetCellTextValue(1, 5, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->purposeTypes[6])
				purposeGrid->AddCellToSelection(0, 5, true);
			number.Sprintf("%d", 7);
			text = "Manufacturing";
			purposeGrid->SetCellTextValue(0, 6, number.c_str(), number.size(), true, 0);
			purposeGrid->SetCellTextValue(1, 6, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->purposeTypes[7])
				purposeGrid->AddCellToSelection(0, 6, true);
			number.Sprintf("%d", 8);
			text = "High Tech";
			purposeGrid->SetCellTextValue(0, 7, number.c_str(), number.size(), true, 0);
			purposeGrid->SetCellTextValue(1, 7, text.c_str(), text.size(), true, 0);
			if (lotConfiguration->purposeTypes[8])
				purposeGrid->AddCellToSelection(0, 7, true);
		}
		for (int i = 0; i < 4; i++)
		{
			if (dialog->GetChildAs(0xca4a929a + i, 0x8810, (void**)&roadBoxes[i]))
				roadBoxes[i]->SetChecked((lotConfiguration->requiredRoads & (1 << i)) != 0);
		}

		DAT_00b43ce0_00480D10->StartModal(dialog, true);
		uint32_t command = winMgr->DoModalWin(dialog);
		DAT_00b43ce0_00480D10->EndModal(dialog);
		winMgr->GZSetFocus(this);
		if (command == 0x42b7c356)
		{
			accepted = true;
			cIGZWinGrid::CellCoordinates cells[32];
			int count;
			count = 32;
			zoneGrid->GetSelections(cells, count);
			std::fill(lotConfiguration->zoneTypes.begin(), lotConfiguration->zoneTypes.end(), false);
			for (int i = 0; i < count; i++)
				lotConfiguration->zoneTypes[cells[i].row + 1] = true;
			count = 32;
			wealthGrid->GetSelections(cells, count);
			std::fill(lotConfiguration->wealthTypes.begin(), lotConfiguration->wealthTypes.end(), false);
			for (int i = 0; i < count; i++)
				lotConfiguration->wealthTypes[cells[i].row + 1] = true;
			count = 32;
			purposeGrid->GetSelections(cells, count);
			std::fill(lotConfiguration->purposeTypes.begin(), lotConfiguration->purposeTypes.end(), false);
			for (int i = 0; i < count; i++)
				lotConfiguration->purposeTypes[cells[i].row + 1] = true;
			if (foundationSlopeEdit)
				lotConfiguration->maximumSlopeBeforeFoundation = foundationSlopeEdit->GetValue();
			if (maxSlopeEdit)
				lotConfiguration->maximumSlope = maxSlopeEdit->GetValue();
			if (minSlopeEdit)
				lotConfiguration->minimumSlope = minSlopeEdit->GetValue();
			if (growthStageEdit)
			{
				lotConfiguration->growthStage = growthStageEdit->GetValue();
				lotConfiguration->growthStage = std::max((uint8_t)1, lotConfiguration->growthStage);
			}
			lotConfiguration->requiredRoads = 0;
			for (int i = 0; i < 4; i++)
			{
				if (roadBoxes[i] && roadBoxes[i]->IsChecked())
					lotConfiguration->requiredRoads |= 1 << i;
			}
			dataHasChanged = true;
			SetTitle();
		}

		if (waterBox)
		{
			waterBox->Release();
			waterBox = 0;
		}
		if (foundationSlopeEdit)
		{
			foundationSlopeEdit->Release();
			foundationSlopeEdit = 0;
		}
		if (maxSlopeEdit)
		{
			maxSlopeEdit->Release();
			maxSlopeEdit = 0;
		}
		if (minSlopeEdit)
		{
			minSlopeEdit->Release();
			minSlopeEdit = 0;
		}
		if (growthStageEdit)
		{
			growthStageEdit->Release();
			growthStageEdit = 0;
		}
		if (zoneGrid)
		{
			zoneGrid->Release();
			zoneGrid = 0;
		}
		if (wealthGrid)
		{
			wealthGrid->Release();
			wealthGrid = 0;
		}
		if (purposeGrid)
		{
			purposeGrid->Release();
			purposeGrid = 0;
		}
		dialog->Shutdown();
		dialog->Release();
	}
	return accepted;
}
#pragma code_seg()
