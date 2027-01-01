#include "cSTETerrainView3D.h"
extern int DAT_00b4c744_00756080;                                                  // terrain vertex counts
extern int DAT_00b4c748_00756080;
// 0x00756000: no rectangle means the whole terrain
inline void cSTETerrainView3D::SetWaterColorUpdateRect(const SC4Rect<int32_t> *area)
{
    SC4Rect<int32_t> rect;
    if (!area) {
        rect.left = 0;
        rect.top = 0;
        rect.right = DAT_00b4c744_00756080;
        rect.bottom = DAT_00b4c748_00756080;
    } else
        rect = *area;
    if (isWaterColorUpdateRectEmpty) {
        isWaterColorUpdateRectEmpty = false;
        waterColorUpdateRect = rect;
    } else
        waterColorUpdateRect.UnionRect(waterColorUpdateRect, rect);
}
#pragma code_seg(".text$00756080")
void cSTETerrainView3D::SetWaterGlareStatus(bool enabled)
{
    if (enabled != isWaterGlareEnabled) {
        isWaterGlareEnabled = enabled;
        SetWaterColorUpdateRect(0);
    }
}
#pragma code_seg()
