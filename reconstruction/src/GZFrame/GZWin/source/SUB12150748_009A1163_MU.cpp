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

#define SURF (*reinterpret_cast<cIGZBuffer **>(out))
#define LINE(a, b, c, d, col) SURF->DrawLine(a, b, c, d, col, 1)
#define FILL(col, a, b, c, d) SURF->Fill(col, a, b, c, d, 0)
#pragma code_seg(".text$009A1163")
bool cGZWinFileBrowser::CreateDefaultButtonBuffer(uint32_t index, cIGZUnknown **out)
{
    bool result = false;
    if (!GZCOM()->GetClassObject(0xC470D325, 0x20732180, (void **)out))
    {
        cIGZGraphicSystem *gs = RZGetGraphicSystem();
        if (gs)
        {
            gs->CreateBuffer(reinterpret_cast<cIGZBuffer **>(out));
        }
    }
    if (SURF)
    {
        if (SURF->Init(0x54, 0x16, cGZBufferColorType(3)))
        {
            uint32_t gray = MakeFillColor(0x7D, 0x7D, 0x7D);
            uint32_t light = MakeFillColor(0xAA, 0xAA, 0xAA);
            uint32_t key = MakeFillColor(0xFF, 0, 0xFF);
            uint32_t white = MakeFillColor(0xFF, 0xFF, 0xFF);
            uint32_t dark = MakeFillColor(0x64, 0x64, 0x64);
            cRZRect r(0, 0, 0x54, 0x16);
            if (SURF->Lock(0x8001))
            {
                SURF->Fill(key, &r);
                SURF->Unlock(0x8001);
            }
            SURF->SetTransparency(key);
            if (SURF->Lock(0x8004))
            {
                LINE(0x3F, 0, 0x3F, 0x14, white);
                LINE(0x40, 0, 0x52, 0, white);
                LINE(0x3F, 0x15, 0x53, 0x15, dark);
                LINE(0x53, 0, 0x53, 0x14, dark);
                SURF->Unlock(0x8004);
            }
            switch (index)
            {
                case 2:
                {
                    if (SURF->Lock(0x8001))
                    {
                        FILL(light, 4, 7, 0x11, 0x10);
                        SURF->Unlock(0x8001);
                    }
                    if (SURF->Lock(0x8004))
                    {
                        LINE(3, 6, 0x10, 6, gray);
                        LINE(3, 6, 3, 0x10, gray);
                        LINE(3, 0x10, 0x11, 0x10, gray);
                        LINE(0x11, 7, 0x11, 0x10, gray);
                        LINE(8, 8, 8, 0xD, gray);
                        LINE(9, 0xD, 0xD, 0xD, gray);
                        LINE(7, 9, 9, 9, gray);
                        LINE(6, 0xA, 0xA, 0xA, gray);
                        LINE(5, 5, 9, 5, light);
                        LINE(4, 5, 4, 6, gray);
                        LINE(0xA, 5, 0xA, 6, gray);
                        LINE(5, 4, 9, 4, gray);
                        SURF->Unlock(0x8004);
                    }
                    uint32_t black = MakeFillColor(0, 0, 0);
                    uint32_t yellow = MakeFillColor(0xFF, 0xF8, 0x90);
                    int32_t x = 4;
                    for (int n = 4; n; --n)
                    {
                        x += 0x15;
                        if (SURF->Lock(0x8001))
                        {
                            FILL(yellow, x, 7, x + 0xD, 0x10);
                            SURF->Unlock(0x8001);
                        }
                        if (SURF->Lock(0x8004))
                        {
                            LINE(x - 1, 6, x + 0xC, 6, black);
                            LINE(x - 1, 6, x - 1, 0x10, black);
                            LINE(x - 1, 0x10, x + 0xD, 0x10, black);
                            LINE(x + 0xD, 7, x + 0xD, 0x10, black);
                            LINE(x + 4, 8, x + 4, 0xD, black);
                            LINE(x + 5, 0xD, x + 9, 0xD, black);
                            LINE(x + 3, 9, x + 5, 9, black);
                            LINE(x + 2, 0xA, x + 6, 0xA, black);
                            LINE(x + 1, 5, x + 5, 5, yellow);
                            LINE(x, 5, x, 6, black);
                            LINE(x + 6, 5, x + 6, 6, black);
                            LINE(x + 1, 4, x + 5, 4, black);
                            SURF->Unlock(0x8004);
                        }
                    }
                }
                break;
                case 3:
                {
                    if (SURF->Lock(0x8001))
                    {
                        FILL(light, 4, 9, 0xE, 0x10);
                        SURF->Unlock(0x8001);
                    }
                    if (SURF->Lock(0x8004))
                    {
                        LINE(3, 8, 0xD, 8, gray);
                        LINE(3, 9, 3, 0x10, gray);
                        LINE(4, 0x10, 0xE, 0x10, gray);
                        LINE(0xE, 9, 0xE, 0xF, gray);
                        LINE(5, 7, 8, 7, light);
                        LINE(4, 7, 4, 8, gray);
                        LINE(5, 6, 8, 6, gray);
                        LINE(9, 7, 9, 8, gray);
                        LINE(0xD, 7, 0xB, 5, gray);
                        LINE(0xE, 6, 0xE, 6, gray);
                        LINE(0xE, 4, 0xE, 4, gray);
                        LINE(0xE, 2, 0xE, 2, gray);
                        LINE(0xF, 7, 0x11, 5, gray);
                        LINE(0x10, 8, 0x10, 8, gray);
                        LINE(0x12, 8, 0x12, 8, gray);
                        LINE(0xF, 9, 0x11, 0xB, gray);
                        SURF->Unlock(0x8004);
                    }
                    uint32_t black = MakeFillColor(0, 0, 0);
                    uint32_t yellow = MakeFillColor(0xFF, 0xF8, 0x90);
                    int32_t x = 3;
                    for (int n = 4; n; n--)
                    {
                        x += 0x15;
                        if (SURF->Lock(0x8001))
                        {
                            FILL(yellow, x + 1, 9, x + 0xB, 0x10);
                            SURF->Unlock(0x8001);
                        }
                        if (SURF->Lock(0x8004))
                        {
                            LINE(x, 8, x + 0xA, 8, black);
                            LINE(x, 9, x, 0x10, black);
                            LINE(x + 1, 0x10, x + 0xB, 0x10, black);
                            LINE(x + 0xB, 9, x + 0xB, 0xF, black);
                            LINE(x + 2, 7, x + 5, 7, yellow);
                            LINE(x + 1, 7, x + 1, 8, black);
                            LINE(x + 2, 6, x + 5, 6, black);
                            LINE(x + 6, 7, x + 6, 8, black);
                            LINE(x + 0xA, 7, x + 8, 5, black);
                            LINE(x + 0xB, 6, x + 0xB, 6, black);
                            LINE(x + 0xB, 4, x + 0xB, 4, black);
                            LINE(x + 0xB, 2, x + 0xB, 2, black);
                            LINE(x + 0xC, 7, x + 0xE, 5, black);
                            LINE(x + 0xD, 8, x + 0xD, 8, black);
                            LINE(x + 0xF, 8, x + 0xF, 8, black);
                            LINE(x + 0xC, 9, x + 0xE, 0xB, black);
                            SURF->Unlock(0x8004);
                        }
                    }
                }
                break;
            }
            result = true;
        }
        else
        {
            SURF->Release();
            SURF = 0;
        }
    }
    return result;
}
#pragma code_seg()
