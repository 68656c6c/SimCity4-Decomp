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
#include <vector>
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
#include "cIGZCOM.h"
#include "cIGZFont.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include <algorithm>
#include "cFileListColumn.h"
#include "cGZWinFileBrowser.h"
#pragma warning(disable: 4716)

#pragma code_seg(".text$009A01BF")
bool cGZWinFileBrowser::SetFileListLayout2(uint32_t *order, uint32_t count)
{
	for (int i = 0; i < 6; ++i)
	{
		columns[i].visible = 0;
		columns[i].order = -1;
	}
	uint32_t n = 0;
	for (; n < count; ++n)
	{
		uint32_t c = order[n];
		if (c <= 5)
		{
			columns[c].visible = 1;
			columns[c].order = n;
		}
	}
	columnCount = n;
	bool result = true;
	if (n == 0)
		result = false;
	if (!columns[1].visible)
		result = false;
	bool valid = result;
	result = true;
	layoutDirty = true;
	if (!valid)
	{
		columns[0].order = 0;
		columns[0].visible = 1;
		columns[1].visible = 1;
		columns[1].order = 1;
		columnCount = 2;
		result = false;
	}
	InvalidateSelfAndParents();
	return result;
}
#pragma code_seg()
