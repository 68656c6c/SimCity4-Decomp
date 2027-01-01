#include "SC4ViewUtilities.h"

extern SC4ViewUtilities* DAT_00b43dd8;
#pragma code_seg(".text$004E2B00")
bool __cdecl G44Is3() { int x, y; DAT_00b43dd8->GetZoomAndRotation(x, y); return x == 3; }
#pragma code_seg()
