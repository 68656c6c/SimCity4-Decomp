#include <string>
#include "cGZWinGrid.h"
#include "cIGZWinMgr.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cSC4LotConfigurationObject.h"
#include "cSC4WinLotConfigurationEditor.h"

class cModalWindowHost_00485D60   // the object at 0x00B43CE0, the names are ours
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void EndModal(cIGZWin *window);                  // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void StartModal(cIGZWin *window, bool value);    // +0x28
};
extern cModalWindowHost_00485D60 *DAT_00b43ce0_00485D60;
extern cIGZWin *DAT_00b43dc8_00485D60;

cIGZWin *SC4CreateWindowFromScript(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390
uint32_t RZAtoUint32HexA(const char *text);   // 0x0090FCEF
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68_00485D60;

#pragma code_seg(".text$00485D60")
bool cSC4WinLotConfigurationEditor::DoSetFoundationUI(uint32_t foundation, cSC4LotConfigurationObject *object)
{
	bool result = false;
	cIGZWin *parent = DAT_00b43dc8_00485D60;
	cGZPersistResourceKey key(0, 0x96a006b0, 0xe9263d4e);
	cIGZWin *window = SC4CreateWindowFromScript(key, parent, 0xa9264c0e);
	if (window)
	{
		cIGZWinGrid *grid;
		if (window->GetChildAs(0xe9264e71, 0xdaa6b9be, (void **)&grid))
		{
			grid->ActLikeAListbox(2, 1, false);
			grid->ClearSelection();
			std::vector<uint32_t> ids;
			cISC4BuildingDevelopmentSimulator *buildings = DAT_00b43d68_00485D60;
			buildings->GetAllFoundationTypes(ids);
			if (!ids.empty())
			{
				int32_t row = 0;
				for (uint32_t i = 0; i < ids.size(); ++i)
				{
					cRZString idText, name;
					idText.Sprintf("0x%08x", ids[i]);
					GetFoundationNameAndImplementationType(ids[i], name, buildings);
					grid->SetCellTextValue(0, row, idText.data(), idText.size(), 1, false);
					grid->SetCellTextValue(1, row, name.data(), name.size(), 1, false);
					if (foundation == ids[i])
						grid->SetSelection(0, row);
					row++;
				}
			}
			DAT_00b43ce0_00485D60->StartModal(window, true);
			int32_t button = winMgr->DoModalWin(window);
			DAT_00b43ce0_00485D60->EndModal(window);
			winMgr->GZSetFocus(this);
			if (button == 0x42b7c356)
			{
				result = true;
				uint32_t chosen = 0;
				if (grid->GetSelectionCount())
				{
					cIGZWinGrid::CellCoordinates cell;
					grid->GetSelection(cell.column, cell.row);
					cRZString text;
					grid->GetCellTextValue(0, cell.row, text);
					chosen = RZAtoUint32HexA(text.c_str());
				}
				if (object)
					object->id = chosen;
				else
					AddLotFoundation(chosen, true);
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
#pragma code_seg()
