#include "cISC4ViewInputControl.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E6B50")
bool cSC4View3DWin::GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta)
{
    mouseModifiers = flags;
    for (int i = inputControls.size() - 1; i >= 0 && (unsigned)i < inputControls.size(); --i)
    {
        cRZAutoRefCount<cISC4ViewInputControl> control(inputControls[i]);
        if (control->OnMouseWheel(x, y, flags, delta))
            return true;
    }
    for (int j = persistentInputControls.size() - 1; j >= 0 && (unsigned)j < persistentInputControls.size(); --j)
    {
        cRZAutoRefCount<cISC4ViewInputControl> control(persistentInputControls[j]);
        control->OnMouseWheel(x, y, flags, delta);
    }
    if (delta > 0)
        ZoomIn();
    else
        ZoomOut();
    return true;
}
#pragma code_seg()
