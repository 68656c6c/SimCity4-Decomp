// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

#include <string>
#include "cIGZString.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include <algorithm>
#include "cFileListColumn.h"
#include "cGZWinFileBrowser.h"
#include "cIGZWinBtn.h"
#include "cIGZWinCombo.h"
#include "cIGZWinGrid.h"
#include "cIGZWinText.h"
#include "cIGZWinTextEdit.h"
#pragma warning(disable: 4716)

__forceinline void ReleaseSlot171(cIGZUnknown **pp)
{
	if (*pp)
	{
		(*pp)->Release();
		*pp = NULL;
	}
}

#pragma code_seg(".text$0099EC98")
bool cGZWinFileBrowser::Shutdown()
{
	ClearFileList();
	ClearDirectoryList();
	ClearFilterList();
	ReleaseSlot171((cIGZUnknown **)&driveGrid);
	ReleaseSlot171((cIGZUnknown **)&driveListGrid);
	ReleaseSlot171((cIGZUnknown **)&driveListButton);
	ReleaseSlot171((cIGZUnknown **)&parentDirectoryButton);
	ReleaseSlot171((cIGZUnknown **)&newDirectoryButton);
	ReleaseSlot171((cIGZUnknown **)&fileGrid);
	ReleaseSlot171((cIGZUnknown **)&nameEdit);
	ReleaseSlot171((cIGZUnknown **)&filterCombo);
	ReleaseSlot171((cIGZUnknown **)&okButton);
	ReleaseSlot171((cIGZUnknown **)&cancelButton);
	ReleaseSlot171((cIGZUnknown **)&lookInLabel);
	ReleaseSlot171((cIGZUnknown **)&fileNameLabel);
	ReleaseSlot171((cIGZUnknown **)&fileTypeLabel);
	ReleaseSlot171((cIGZUnknown **)&defaultFont);
	for (int i = 0; i < 7; i++)
		ReleaseSlot171((cIGZUnknown **)&iconBuffers[i]);
	for (int i = 0; i < 4; i++)
		ReleaseSlot171((cIGZUnknown **)&buttonBuffers[i]);
	ReleaseSlot171((cIGZUnknown **)&bgImage);
	ReleaseSlot171((cIGZUnknown **)&nameField.font);
	ReleaseSlot171((cIGZUnknown **)&typeField.font);
	ReleaseSlot171((cIGZUnknown **)&driveField.font);
	return cGZWin::Shutdown();
}
#pragma code_seg()

#pragma code_seg(".text$0099FDE6")
void cGZWinFileBrowser::EnableChildControl(uint32_t id, bool enable)
{
	id -= 0xBAA55D50;
	if (id < 13 && controlEnabled[id] != enable)
	{
		controlEnabled[id] = enable;
		if (!enable)
		{
			switch (id)
			{
			case 0:
				if (driveGrid)
				{
					ChildRemove(driveGrid->AsIGZWin());
					driveGrid->Release();
					driveGrid = NULL;
				}
				break;
			case 2:
				if (driveListButton)
				{
					ChildRemove(driveListButton->AsIGZWin());
					driveListButton->Release();
					driveListButton = NULL;
				}
				break;
			case 3:
				if (parentDirectoryButton)
				{
					ChildRemove(parentDirectoryButton->AsIGZWin());
					parentDirectoryButton->Release();
					parentDirectoryButton = NULL;
				}
				break;
			case 4:
				if (newDirectoryButton)
				{
					ChildRemove(newDirectoryButton->AsIGZWin());
					newDirectoryButton->Release();
					newDirectoryButton = NULL;
				}
				break;
			case 6:
				if (nameEdit)
				{
					ChildRemove(nameEdit->AsIGZWin());
					nameEdit->Release();
					nameEdit = NULL;
				}
				break;
			case 7:
				if (filterCombo)
				{
					ChildRemove(filterCombo->AsIGZWin());
					filterCombo->Release();
					filterCombo = NULL;
				}
				break;
			case 8:
				if (okButton)
				{
					ChildRemove(okButton->AsIGZWin());
					okButton->Release();
					okButton = NULL;
				}
				break;
			case 9:
				if (cancelButton)
				{
					ChildRemove(cancelButton->AsIGZWin());
					cancelButton->Release();
					cancelButton = NULL;
				}
				break;
			case 10:
				if (lookInLabel)
				{
					ChildRemove(lookInLabel->AsIGZWin());
					lookInLabel->Release();
					lookInLabel = NULL;
				}
				break;
			case 11:
				if (fileNameLabel)
				{
					ChildRemove(fileNameLabel->AsIGZWin());
					fileNameLabel->Release();
					fileNameLabel = NULL;
				}
				break;
			case 12:
				if (fileTypeLabel)
				{
					ChildRemove(fileTypeLabel->AsIGZWin());
					fileTypeLabel->Release();
					fileTypeLabel = NULL;
				}
				break;
			}
		}
	}
}
#pragma code_seg()
