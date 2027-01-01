#include <algorithm>
#include <string>
#include "cGZWinGrid.h"
#include "cIGZWinMgr.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

class cModalWindowHost_00480910   // the object at 0x00B43CE0, the names are ours
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void EndModal(cIGZWin *window);                  // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void StartModal(cIGZWin *window, bool value);    // +0x28
};
extern cModalWindowHost_00480910 *DAT_00b43ce0_00480910;
extern cIGZWin *DAT_00b43dc8_00480910;

cIGZWin *SC4CreateWindowFromScript(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390
uint32_t RZAtoUint32HexA(const char *text);   // 0x0090FCEF
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68_00480910;

#pragma code_seg(".text$00480910")
bool cSC4WinLotConfigurationEditor::DoSetRetainingWallUI()
{
	bool result = false;
	cIGZWin *parent = DAT_00b43dc8_00480910;
	cGZPersistResourceKey key(0, 0x96a006b0, 0xe9263d4e);
	cIGZWin *window = SC4CreateWindowFromScript(key, parent, 0xa9264c0e);
	if (window)
	{
		cIGZWinGrid *grid;
		if (window->GetChildAs(0xe9264e71, 0xdaa6b9be, (void **)&grid))
		{
			grid->ActLikeAListbox(2, 32, false);
			grid->ClearSelection();
			std::vector<uint32_t> ids;
			cISC4BuildingDevelopmentSimulator *buildings = DAT_00b43d68_00480910;
			buildings->GetAllLotRetainingWallTypes(ids);
			if (!ids.empty())
			{
				int32_t row = 0;
				for (uint32_t i = 0; i < ids.size(); i++)
				{
					cRZString idText, name;
					idText.Sprintf("0x%08x", ids[i]);
					GetRetainingWallName(ids[i], name, buildings);
					grid->SetCellTextValue(0, row, idText.data(), idText.size(), 1, false);
					grid->SetCellTextValue(1, row, name.data(), name.size(), 1, false);
					std::vector<uint32_t>::iterator end = lotConfiguration->retainingWallIDs.end();
					if (std::find(lotConfiguration->retainingWallIDs.begin(), end, ids[i]) != end)
						grid->AddCellToSelection(0, row, true);
					row++;
				}
			}
			DAT_00b43ce0_00480910->StartModal(window, true);
			int32_t button = winMgr->DoModalWin(window);
			DAT_00b43ce0_00480910->EndModal(window);
			winMgr->GZSetFocus(this);
			if (button == 0x42b7c356)
			{
				result = true;
				std::vector<uint32_t> chosen;
				if (grid->GetSelectionCount())
				{
					int32_t count = 32;
					cIGZWinGrid::CellCoordinates cells[32];
					grid->GetSelections(cells, count);
					for (int32_t i = 0; i < count; i++)
					{
						cRZString text;
						grid->GetCellTextValue(0, cells[i].row, text);
						uint32_t id = RZAtoUint32HexA(text.c_str());
						if (id)
							chosen.push_back(id);
					}
				}
				lotConfiguration->retainingWallIDs = chosen;
				dataHasChanged = true;
				SetTitle();
				DrawCurrentLotConfiguration();
				InvalidateSelfAndParents();
			}
			grid->Release();
		}
		window->Shutdown();
		window->Release();
	}
	return result;
}
