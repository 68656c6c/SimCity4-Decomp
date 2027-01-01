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
#include "cIGZCOM.h"
#include "cIGZFont.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include <algorithm>
#include "cFileListColumn.h"
#include "cGZWinFileBrowser.h"
#pragma warning(disable: 4716)

cIGZCOM *GZCOM();   // 0x0090DDF1

#pragma code_seg(".text$009A0FEE")
bool cGZWinFileBrowser::CreateComboDownArrowBuffer(cIGZBuffer **out)
{
    bool result = false;
    if (!GZCOM()->GetClassObject(0xC470D325, 0x20732180, (void **)out))
    {
        cIGZGraphicSystem *gs = RZGetGraphicSystem();
        if (gs)
        {
            gs->CreateBuffer(out);
        }
    }
    if (*out)
    {
        if ((*out)->Init(0x40, 0xF, cGZBufferColorType(3)))
        {
            uint32_t dark = MakeFillColor(0, 0, 0);
            uint32_t key = MakeFillColor(0xFF, 0, 0xFF);
            cRZRect r(0, 0, 0x40, 0xF);
            if ((*out)->Lock(0x8001))
            {
                (*out)->Fill(key, &r);
                (*out)->Unlock(0x8001);
            }
            (*out)->SetTransparency(key);
            for (int32_t x = 0; x < 0x40; x += 0x10)
            {
                if ((*out)->Lock(0x8004))
                {
                    (*out)->DrawLine(x + 4, 5, x + 11, 5, dark, 1);
                    (*out)->DrawLine(x + 5, 6, x + 10, 6, dark, 1);
                    (*out)->DrawLine(x + 6, 7, x + 9, 7, dark, 1);
                    (*out)->DrawLine(x + 7, 8, x + 8, 8, dark, 1);
                    (*out)->Unlock(0x8004);
                }
            }
            result = true;
        }
        else
        {
            (*out)->Release();
            *out = 0;
        }
    }
    return result;
}

#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
