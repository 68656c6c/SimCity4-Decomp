#include <algorithm>
#include <hash_map>
#include <string>
#include <vector>
#include "cGZWinGrid.h"
#include "cIGZWinMgr.h"
#include "cISC4PropManager.h"
#include "cSC4WinLotConfigurationEditor.h"

class cModalWindowHost_004832E0   // the object at 0x00B43CE0, the names are ours
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void EndModal(cIGZWin *window);                  // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void StartModal(cIGZWin *window, bool value);    // +0x28
};
extern cModalWindowHost_004832E0 *DAT_00b43ce0_004832E0;
extern cIGZWin *DAT_00b43dc8_004832E0;

cIGZWin *SC4CreateWindowFromScript(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390
uint32_t RZAtoUint32HexA(const char *text);   // 0x0090FCEF
typedef std::hash_map<uint32_t, cRZString> NameMap_004832E0;
extern NameMap_004832E0 DAT_00b2167c_004832E0;
extern cISC4PropManager *DAT_00b43d10_004832E0;

inline bool Contains(const std::vector<uint32_t> &ids, uint32_t id)
{
	return std::find(ids.begin(), ids.end(), id) != ids.end();
}

// The body of 0x0047FA80 (cSC4WinLotConfigurationEditor::GetPropFamilyName, GM1733_0047FA80_MU.cpp), visible so that cl knows that the name does not escape in the
// loop over the families; tested: worse when only declared. This copy is not compared with the original.
inline void cSC4WinLotConfigurationEditor::GetPropFamilyName(uint32_t id, cRZString &name, cISC4PropManager *manager)
{
	std::vector<uint32_t> props;
	NameMap_004832E0::iterator found = DAT_00b2167c_004832E0.find(id);
	if (found != DAT_00b2167c_004832E0.end())
		name = (*found).second;
	else if (manager->GetPropTypesByFamily(props, id))
	{
		int count = 0;
		cRZString propName;
		for (std::vector<uint32_t>::iterator it = props.begin(), last = props.end(); it != last; ++it, ++count)
		{
			if (count >= 8)
			{
				name += ", ...";
				break;
			}
			GetPropName(*it, propName, manager);
			if (count > 0)
				name += ", ";
			name += propName;
		}
	}
	else
		name = cRZString("<Family>");
}

#pragma code_seg(".text$004832E0")
bool cSC4WinLotConfigurationEditor::DoSelectPropFamiliesUI(std::vector<uint32_t> &chosen, std::vector<uint32_t> *selected, bool showFamilies, bool showProps)
{
	bool result = false;
	cGZPersistResourceKey key(0, 0x96a006b0, 0x697cef4c);
	// The parent is a local of its own, as in the matched dialogs of this class (0x0047CC30, 0x00480D10): at
	// 0x004832F4 the key's address goes to eax while ecx still holds this, which is copied only afterwards.
	// With the global written as the argument, this is copied first and the address goes to ecx.
	cIGZWin *parent = DAT_00b43dc8_004832E0;
	cIGZWin *window = SC4CreateWindowFromScript(key, parent, 0x097cefb0);
	if (window)
	{
		cIGZWinGrid *grid;
		if (window->GetChildAs(0x097cefb1, 0xdaa6b9be, reinterpret_cast<void **>(&grid)))
		{
			int row = 0;
			grid->ActLikeAListbox(2, 0x20, 0);
			grid->ClearSelection();
			std::vector<uint32_t> ids;
			cISC4PropManager *manager = DAT_00b43d10_004832E0;
			if (showFamilies)
			{
				manager->GetAllPropFamilyTypes(ids);
				if (!ids.empty())
				{
					for (uint32_t i = 0; i < ids.size(); ++i)
					{
						uint32_t id = ids[i];
						cRZString idText;
						cRZString name;
						cRZString suffix(" (F)");
						idText.Sprintf("0x%08x", id);
						GetPropFamilyName(id, name, manager);
						name += suffix;
						grid->SetCellTextValue(0, row, idText.c_str(), idText.size(), 1, 0);
						grid->SetCellTextValue(1, row, name.c_str(), name.size(), 1, 0);
						if (selected && Contains(*selected, id))
							grid->AddCellToSelection(0, row, 1);
						++row;
					}
				}
			}
			if (showProps)
			{
				manager->GetAllPropTypes(ids);
				if (!ids.empty())
				{
					for (uint32_t i = 0; i < ids.size(); ++i)
					{
						uint32_t id = ids[i];
						cRZString idText;
						cRZString name;
						cRZString suffix(" (P)");
						idText.Sprintf("0x%08x", id);
						GetPropName(id, name, manager);
						name += suffix;
						grid->SetCellTextValue(0, row, idText.c_str(), idText.size(), 1, 0);
						grid->SetCellTextValue(1, row, name.c_str(), name.size(), 1, 0);
						if (selected && Contains(*selected, id))
							grid->AddCellToSelection(0, row, 1);
						++row;
					}
				}
			}
			grid->SortColumn(0, 0, 1, 0);
			window->AddMessageFilter(this);
			DAT_00b43ce0_004832E0->StartModal(window, 1);
			uint32_t button = winMgr->DoModalWin(window);
			DAT_00b43ce0_004832E0->EndModal(window);
			winMgr->GZSetFocus(this);
			window->RemoveMessageFilter(this);
			if (button == 0x42b7c356)
			{
				cIGZWinGrid::CellCoordinates cells[0x20];
				int32_t count = 0x20;
				result = true;
				grid->GetSelections(cells, count);
				for (int i = 0; i < count; ++i)
				{
					cRZString idText;
					grid->GetCellTextValue(0, cells[i].row, idText);
					uint32_t id = RZAtoUint32HexA(idText.c_str());
					if (id)
						chosen.push_back(id);
				}
			}
			grid->Release();
		}
		window->Shutdown();
		window->Release();
	}
	return result;
}
#pragma code_seg()
