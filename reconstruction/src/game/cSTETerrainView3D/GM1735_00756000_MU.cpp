#include "cSTETerrainView3D.h"

extern int DAT_00b4c744_00756000;                       // cells along x
extern int DAT_00b4c748_00756000;                       // cells along z

#pragma code_seg(".text$00756000")
void cSTETerrainView3D::SetWaterColorUpdateRect(const SC4Rect<int32_t> *area)
{
    SC4Rect<int32_t> newArea;
    if (!area) {
        newArea.left = 0;
        newArea.top = 0;
        newArea.right = DAT_00b4c744_00756000;
        newArea.bottom = DAT_00b4c748_00756000;
    }
    else newArea = *area;
    if (isWaterColorUpdateRectEmpty) {
        isWaterColorUpdateRectEmpty = false;
        waterColorUpdateRect = newArea;
    } else {
        waterColorUpdateRect.UnionRect(waterColorUpdateRect, newArea);
    }
}
#pragma code_seg()
