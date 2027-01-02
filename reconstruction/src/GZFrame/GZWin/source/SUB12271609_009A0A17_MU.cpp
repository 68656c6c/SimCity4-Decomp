// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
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
#include "cIGZFont.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include <algorithm>
#include "cFileListColumn.h"
#include "cGZWinFileBrowser.h"
#pragma warning(disable: 4716)

#pragma code_seg(".text$009A0A17")
bool cGZWinFileBrowser::GZPaint()
{
	if (bgOpaque)
	{
		cRZRect area = rect24;
		if (bgImage)
			member6C->BltTiled(bgImage, *bgImage->GetBufferArea(), area, 0, 0);
		else
		{
			member6C->SetColor(bgColor);
			cRZRect fill(area.left, area.top, area.right, area.bottom);
			member6C->Fill(fill);
		}
	}
	if (layoutDirty)
	{
		Slot92();
		UpdatePath();
		layoutDirty = false;
	}
	return true;
}
#pragma code_seg()
