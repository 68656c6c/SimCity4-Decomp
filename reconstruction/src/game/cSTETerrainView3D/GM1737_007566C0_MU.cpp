#include "SC4DrawContext.h"
#include "cSTETerrainView3D.h"

extern int DAT_00b4c708;                                // rotation of the view
extern int DAT_00b4c744;                                // cells along x
extern int DAT_00b4c748_007566C0;                       // cells along z

#pragma code_seg(".text$007566C0")
void cSTETerrainView3D::ChangeRotation(SC4DrawContext *context)
{
    DAT_00b4c708 = context->rotation;
    SetLightingUpdateRect(0);
    SC4Rect<int32_t> city;
    city.left = 0;
    city.top = 0;
    city.right = DAT_00b4c744;
    city.bottom = DAT_00b4c748_007566C0;
    if (isWaterColorUpdateRectEmpty) {
        waterColorUpdateRect = city;
        isWaterColorUpdateRectEmpty = false;
    } else {
        waterColorUpdateRect.UnionRect(waterColorUpdateRect, city);
    }
    AssignTerrainAndWaterTextureCoordinates(context);
}
#pragma code_seg()
