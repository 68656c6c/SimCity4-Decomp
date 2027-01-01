#include "SC4ViewUtilities.h"

extern SC4ViewUtilities *DAT_00b43dd8;
struct G43O { bool M(); };
#pragma code_seg(".text$004E2AD0")
bool G43O::M()
{
    int a, b;
    DAT_00b43dd8->GetZoomAndRotation(a, b);
    return a == 4;
}
#pragma code_seg()
