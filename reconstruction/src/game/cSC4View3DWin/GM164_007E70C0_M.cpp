#include "cISC424HourClock.h"
#include "cISC4App.h"
#include "cSC4View3DWin.h"

extern char DAT_00b43dbc[];   // cISC424HourClock *
extern char DAT_00b43c94[];   // cISC4App *

#pragma code_seg(".text$007E70C0")
void cSC4View3DWin::DoDayNightMenu(uint32_t menuID)
{
    cISC424HourClock *clock = *reinterpret_cast<cISC424HourClock **>(DAT_00b43dbc);
    char *visualTimeMode = reinterpret_cast<char *>((*reinterpret_cast<cISC4App **>(DAT_00b43c94))->GetPreferences());   // +0x00 of SC4Preferences
    clock->EnableDayNightTransitionNotifications(true);
    switch (menuID) {
    case 0xca35cb74: clock->SetVisualTimeMode(0); break;
    case 0xca35cb76: clock->SetVisualTimeMode(1); break;
    case 0xca35cb78: clock->SetVisualTimeMode(2); break;
    }
    *visualTimeMode = clock->GetVisualTimeMode();
    UpdateDayNightButtons();
}
#pragma code_seg()
