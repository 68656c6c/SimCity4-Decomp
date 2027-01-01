#include <algorithm>
#include <string>
#include <vector>
#include "cGZWinGrid.h"
#include "cIGZWinMgr.h"
#include "cSC4WinLotConfigurationEditor.h"

class cModalWindowHost_0047CC30   // the object at 0x00B43CE0, the names are ours
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void EndModal(cIGZWin *window);                  // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void StartModal(cIGZWin *window, bool value);    // +0x28
};
extern cModalWindowHost_0047CC30 *DAT_00b43ce0_0047CC30;
extern cIGZWin *DAT_00b43dc8_0047CC30;

cIGZWin *SC4CreateWindowFromScript(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390
uint32_t RZAtoUint32HexA(const char *text);   // 0x0090FCEF

#pragma code_seg(".text$0047CC30")
bool cSC4WinLotConfigurationEditor::DoSelectTexturesUI(std::vector<uint32_t> &chosen, std::vector<uint32_t> *current, cIGZWinGrid::SortCallback sort)
{
	bool accepted = false;
	cGZPersistResourceKey key(0, 0x96a006b0, 0x6987b3f7);
	// The parent is a local of its own, as in the other dialogs of this class (0x00480D10, 0x0047DDF0,
	// 0x0047E650, 0x00480770, 0x00486BA0): at 0x0047CC44 the key's address goes to eax while ecx still
	// holds this. With DAT_00b43dc8_0047CC30 written as the argument, this is copied to esi first.
	cIGZWin* parent = DAT_00b43dc8_0047CC30;
	cIGZWin* dialog = SC4CreateWindowFromScript(key, parent, 0x6987b3f8);
	if (dialog)
	{
		cIGZWinGrid* grid;
		if (dialog->GetChildAs(0x6987b3f9, 0xdaa6b9be, (void**)&grid))
		{
			int row = 0;
			grid->ActLikeAListbox(2, 32, 0);
			grid->ClearSelection();
			if (!baseTextureTypes.empty())
			{
				for (uint32_t i = 0; i < baseTextureTypes.size(); i++)
				{
					uint32_t texture = baseTextureTypes[i];
					cRZString text;
					text.Sprintf("0x%08x", texture);
					grid->SetCellTextValue(0, row, text.data(), text.size(), true, 0);
					grid->SetCellBitmap(1, row, baseTextureBuffers[row], true);
					if (current)
					{
						// a second variable: at 0x0047CD83 the value goes from ebp to a stack slot of its own for this
						// call, everything before the call uses ebp
						uint32_t wanted = texture;
						if (std::find(current->begin(), current->end(), wanted) != current->end())
							grid->AddCellToSelection(0, row, true);
					}
					row++;
				}
			}
			grid->SortColumn(0, 0, true, sort);
			dialog->AddMessageFilter(this);
			DAT_00b43ce0_0047CC30->StartModal(dialog, true);
			uint32_t button = winMgr->DoModalWin(dialog);
			DAT_00b43ce0_0047CC30->EndModal(dialog);
			winMgr->GZSetFocus(this);
			dialog->RemoveMessageFilter(this);
			if (button == 0x42b7c356)
			{
				cIGZWinGrid::CellCoordinates cells[32];
				int32_t count = 32;
				accepted = true;
				grid->GetSelections(cells, count);
				for (int i = 0; i < count; i++)
				{
					cRZString text;
					grid->GetCellTextValue(0, cells[i].row, text);
					uint32_t texture = RZAtoUint32HexA(text.c_str());
					if (texture)
						chosen.push_back(texture);
				}
			}
			grid->Release();
		}
		dialog->Shutdown();
		dialog->Release();
	}
	return accepted;
}
#pragma code_seg()
