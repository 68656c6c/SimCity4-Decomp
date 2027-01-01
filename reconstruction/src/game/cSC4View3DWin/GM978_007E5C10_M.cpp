#include "cGZPersistResourceKey.h"
#include "cIGZWinGen.h"
#include "cSC4View3DWin.h"

cIGZWin *SC4CreateWindowFromScript_C10(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390
bool AlignWindowToWindow_C10(uint32_t windowID, uint32_t, uint32_t targetID, cIGZWin *);   // 0x0078DB20

#pragma code_seg(".text$007E5C10")
void cSC4View3DWin::InvokeSecondaryMenu(uint32_t scriptID, uint32_t menuID, cIGZWin *parent, uint32_t buttonID)
{
    RemoveAllViewInputControls(false);
    if (secondaryMenuID) {
        if (secondaryMenuID == menuID) { CloseSecondaryMenu(); return; }
        CloseSecondaryMenu();
    }
    cIGZWin *window = SC4CreateWindowFromScript_C10(cGZPersistResourceKey(0, 0x96a006b0, scriptID), this, menuID);
    cIGZWinGen *generic = 0;
    if (window) {
        window->QueryInterface(0x5386d516, reinterpret_cast<void **>(&generic));
        if (generic) {
            window->AddMessageFilter(this);
            generic->SetWinGenFlag(4, false);
            generic->SetWinGenFlag(1, false);
            generic->Release();
        }
        AlignWindowToWindow_C10(window->GetID(), 0xaaaa, buttonID, 0);
        window->PullToFront();
        window->ShowWindow();
        secondaryMenuWindow = window;
        secondaryMenuID = menuID;
    }
}
#pragma code_seg()
