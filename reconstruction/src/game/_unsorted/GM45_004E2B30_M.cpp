#include "SC4ViewUtilities.h"

extern SC4ViewUtilities *DAT_00b43dd8;
#pragma code_seg(".text$004E2B30")
bool __cdecl G45_004E2B30() { int a, b; DAT_00b43dd8->GetZoomAndRotation(a, b); return a == 2; }
#pragma code_seg()
