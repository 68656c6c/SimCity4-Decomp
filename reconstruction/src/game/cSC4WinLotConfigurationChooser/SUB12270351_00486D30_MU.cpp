#include <set>
#include <string>
#include "cIGZWinMgr.h"
#include "cSC4WinLotConfigurationEditor.h"

extern cIGZWin *DAT_00b43dc8_00486D30;

cIGZWin *SC4CreateWindowFromScript(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390

class cSC4WinLotConfigurationChooser   // TODO(layout): only what this function uses
{
public:
	uint32_t GetSelectedLot();                                                // 0x49A7F0
	bool IsLotOpen();                                                         // 0x47D940
	bool GetSelectedKey(cGZPersistResourceKey &key);                          // 0x47E580
	void DoRequestEditLotConfiguration(bool newLot);

	void *vtable;
	cIGZWinMgr *windowManager;                                                // +0x004
	char pad_0x008[0x120];
	cRZAutoRefCount<cIGZUnknown> field_0x128;                                              // +0x128
	char pad_0x12c[0x14];
	std::set<cSC4WinLotConfigurationEditor *> editors;                        // +0x140
};
extern const char DAT_00a8dc98_00486D30[];
extern const char DAT_00a8e358_00486D30[];
extern const char DAT_00a8e334_00486D30[];

#pragma code_seg(".text$00486D30")
void cSC4WinLotConfigurationChooser::DoRequestEditLotConfiguration(bool newLot)
{
	if (GetSelectedLot())
	{
		if (IsLotOpen())
		{
			windowManager->GZMsgBox(cRZString(DAT_00a8e358_00486D30), cRZString(DAT_00a8dc98_00486D30), 0x10000, true, 0);
		}
		else
		{
			cGZPersistResourceKey lotKey;
			if (newLot || GetSelectedKey(lotKey))
			{
				cIGZWin *mainWindow = DAT_00b43dc8_00486D30;
				cGZPersistResourceKey windowKey(0, 0x96a006b0, 0x09234182);
				cIGZWin *created = SC4CreateWindowFromScript(windowKey, mainWindow, 0xc9235387);
				if (created)
				{
					cSC4WinLotConfigurationEditor *editor = static_cast<cSC4WinLotConfigurationEditor *>(created);
					editor->SetChooser(this);
					editor->field_0x134 = field_0x128;
					windowManager->GZSetFocus(editor);
					if (editor->Open(lotKey))
					{
						editor->AddRef();
						editors.insert(editor);
					}
					else
					{
						windowManager->GZMsgBox(cRZString(DAT_00a8e334_00486D30), cRZString(DAT_00a8dc98_00486D30), 0x10000, true, 0);
						mainWindow->ChildRemove(editor);
						editor->Shutdown();
					}
					editor->Release();
				}
			}
		}
	}
}
#pragma code_seg()
