#include <algorithm>
#include <hash_map>
#include <string>
#include <vector>
#include "cGZWinGrid.h"
#include "cIGZWinMgr.h"
#include "cISC4FloraSimulator.h"
#include "cSC4WinLotConfigurationEditor.h"

class cModalWindowHost_00482DC0   // the object at 0x00B43CE0, the names are ours
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void EndModal(cIGZWin *window);                  // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void StartModal(cIGZWin *window, bool value);    // +0x28
};
extern cModalWindowHost_00482DC0 *DAT_00b43ce0_00482DC0;
extern cIGZWin *DAT_00b43dc8_00482DC0;

cIGZWin *SC4CreateWindowFromScript(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390
uint32_t RZAtoUint32HexA(const char *text);   // 0x0090FCEF
typedef std::hash_map<uint32_t, cRZString> NameMap_00482DC0;
extern NameMap_00482DC0 DAT_00b216a4_00482DC0;
extern cISC4FloraSimulator *DAT_00b43d80_00482DC0;

inline bool Contains(const std::vector<uint32_t> &ids, uint32_t id)
{
	return std::find(ids.begin(), ids.end(), id) != ids.end();
}

// The body of 0x0047F950 (cSC4WinLotConfigurationEditor::GetFloraFamilyName, SUB12121206_0047F950_MU.cpp), visible so that cl knows that the name does not escape. This copy is not
// compared with the original.
inline void cSC4WinLotConfigurationEditor::GetFloraFamilyName(uint32_t id, cRZString &name)
{
	NameMap_00482DC0::iterator it = DAT_00b216a4_00482DC0.find(id);
	if (it != DAT_00b216a4_00482DC0.end())
		name = it->second;
	else
		name = cRZString("<Flora>");
}

#pragma code_seg(".text$00482DC0")
bool cSC4WinLotConfigurationEditor::DoSelectFloraFamiliesUI(std::vector<uint32_t> &chosen, std::vector<uint32_t> *selected)
{
	bool result = false;
	cGZPersistResourceKey key(0, 0x96a006b0, 0x89404462);
	// The parent is a local of its own, as in the matched dialogs of this class (0x0047CC30, 0x00480D10): at
	// 0x00482DD4 the key's address goes to eax while ecx still holds this, which is copied only afterwards.
	// With the global written as the argument, this is copied first and the address goes to ecx.
	cIGZWin *parent = DAT_00b43dc8_00482DC0;
	cIGZWin *window = SC4CreateWindowFromScript(key, parent, 0x89264bfa);
	if (window)
	{
		cIGZWinGrid *list;
		if (window->GetChildAs(0x69433083, 0xdaa6b9be, (void **)&list))
		{
			int row = 0;
			list->ActLikeAListbox(2, 0x20, 0);
			list->ClearSelection();
			cISC4FloraSimulator *manager = DAT_00b43d80_00482DC0;
			std::vector<uint32_t> ids;
			manager->GetAllFloraFamilyTypes(ids);
			if (!ids.empty())
			{
				for (uint32_t i = 0; i < ids.size(); i++)
				{
					uint32_t id = ids[i];
					cRZString idText;
					cRZString name;
					GetFloraFamilyName(id, name);
					idText.Sprintf("0x%08x", id);
					list->SetCellTextValue(0, row, idText.data(), idText.size(), 1, 0);
					list->SetCellTextValue(1, row, name.data(), name.size(), 1, 0);
					if (selected && Contains(*selected, id))
						list->AddCellToSelection(0, row, true);
					row++;
				}
			}
			manager->GetAllFloraTypes(ids);
			if (!ids.empty())
			{
				for (uint32_t i = 0; i < ids.size(); i++)
				{
					uint32_t id = ids[i];
					cRZString idText;
					cRZString name("<Flora>");
					idText.Sprintf("0x%08x", id);
					list->SetCellTextValue(0, row, idText.data(), idText.size(), 1, 0);
					list->SetCellTextValue(1, row, name.data(), name.size(), 1, 0);
					if (selected && Contains(*selected, id))
						list->AddCellToSelection(0, row, true);
					row++;
				}
			}
			list->SortColumn(0, 0, 1, 0);
			window->AddMessageFilter(this);
			DAT_00b43ce0_00482DC0->StartModal(window, true);
			uint32_t answer = winMgr->DoModalWin(window);
			DAT_00b43ce0_00482DC0->EndModal(window);
			winMgr->GZSetFocus(this);
			window->RemoveMessageFilter(this);
			if (answer == 0x42b7c356)
			{
				cIGZWinGrid::CellCoordinates cells[32];
				int32_t count = 32;
				result = true;
				list->GetSelections(cells, count);
				for (int i = 0; i < count; i++)
				{
					cRZString text;
					list->GetCellTextValue(0, cells[i].row, text);
					uint32_t id = RZAtoUint32HexA(text.data());
					if (id != 0)
						chosen.push_back(id);
				}
			}
			list->Release();
		}
		window->Shutdown();
		window->Release();
	}
	return result;
}
#pragma code_seg()
