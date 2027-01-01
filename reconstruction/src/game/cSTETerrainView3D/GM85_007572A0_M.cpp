#include "cSTETerrain.h"
#include "cSTETerrainView3D.h"

extern bool DAT_00b4bc5c;
extern bool DAT_00b0d718;

#pragma code_seg(".text$007572A0")
void cSTETerrainView3D::DrawWaterLayers(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer)
{
    if (!DAT_00b4bc5c && terrain->GetWaterSurfaceDisplayState() && DAT_00b0d718) {
        if (!isWaterColorUpdateRectEmpty) SetColorOfWaterSurface();
        DrawWaterBox(context);
        DrawWaterSurface(context, vertexBuffer);
    }
}
#pragma code_seg()
