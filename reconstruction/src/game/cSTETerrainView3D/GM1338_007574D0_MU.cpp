#include "SC4DrawContext.h"
#include "cSTETerrainView3D.h"

extern int DAT_00b4c70c_007574D0;                       // zoom
extern int DAT_00b4c744_007574D0;                       // cells along x
extern int DAT_00b4c748_007574D0;                       // cells along z

#pragma code_seg(".text$007574D0")
void cSTETerrainView3D::ChangeZoomLevel(SC4DrawContext *context)
{
    int zoom = context->zoom;
    if (zoom != DAT_00b4c70c_007574D0)
    {
        DAT_00b4c70c_007574D0 = zoom;
        SetUpTexturesForCurrentTerrainTypeAndZoom(zoom);
        SC4Rect<int32_t> city;
        city.top = 0;
        city.left = 0;
        city.right = DAT_00b4c744_007574D0;
        city.bottom = DAT_00b4c748_007574D0;
        SetLightingUpdateRect(&city);
        SetWaterColorUpdateRect(&city);
        AssignTerrainAndWaterTextureCoordinates(context);
    }
}
#pragma code_seg()
