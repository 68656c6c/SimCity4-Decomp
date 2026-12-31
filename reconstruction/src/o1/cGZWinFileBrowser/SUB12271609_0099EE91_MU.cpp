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
#include "cIGZWinBtn.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include <algorithm>
#include "cFileListColumn.h"
#include "cGZWinFileBrowser.h"
#pragma warning(disable: 4716)

#pragma code_seg(".text$0099EE91")
void cGZWinFileBrowser::SetButtonBuffer(uint32_t index, cIGZBuffer *buffer)
{
	if (index < 4)
	{
		if (buffer != buttonBuffers[index])
		{
			if (buffer)
				buffer->AddRef();
			if (buttonBuffers[index])
				buttonBuffers[index]->Release();
			buttonBuffers[index] = buffer;
			if (index == 0)
			{
				if (okButton)
					okButton->SetBuffer(buffer);
			}
			else if (index == 1)
			{
				if (cancelButton)
					cancelButton->SetBuffer(buffer);
			}
			else if (index == 2)
			{
				if (parentDirectoryButton)
					parentDirectoryButton->SetBuffer(buffer);
			}
			else if (index == 3)
			{
				if (newDirectoryButton)
					newDirectoryButton->SetBuffer(buffer);
			}
		}
	}
}
#pragma code_seg()
