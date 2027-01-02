// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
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
#include "cIGZSystemService.h"
#include "cRZSystemService.h"
#include "cGZWinDragAndDropManager.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)
cIGZCOM *GZCOM();   // 0x0090DDF1

#pragma code_seg(".text$009CC999")
void cGZWinDragAndDropManager::EndCaptureSourceWindowImage()
{
	if (IsDragging() && !(dragData->image && dragData->mask))
	{
		cRZAutoRefCount<cIGZBuffer> image;
		GZCOM()->GetClassObject(0xC470D325, 0x20732180, image.AsPPVoid());
		cRZAutoRefCount<cIGZBuffer> screen(dragData->source->GetPrivateBuffer());
		if (screen)
		{
			image->Init(screen->Width(), screen->Height(), cGZBufferColorType(9));
			uint32_t transparent;
			image->GetTransparentColor(transparent);
			image->Fill(transparent, 0);
			cRZRect sourceArea;
			screen->GetBufferArea(sourceArea);
			cRZRect targetArea;
			image->GetBufferArea(targetArea);
			image->Blt(screen, sourceArea, targetArea, 0);
			dragData->image = image;
			dragData->mask = image;
			SetSize(screen->Width(), screen->Height());
		}
		dragData->source->SetFlag(0x10000, savedFlag);
	}
}
#pragma code_seg()
