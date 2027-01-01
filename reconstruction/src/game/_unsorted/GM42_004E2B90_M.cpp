#include "SC4ViewUtilities.h"

extern SC4ViewUtilities *DAT_00b43dd8;
#pragma code_seg(".text$004E2B90")
bool G42F_004E2B90()
{
    int a, b;
    DAT_00b43dd8->GetZoomAndRotation(a, b);
    return a == 0;
}
#pragma code_seg()
