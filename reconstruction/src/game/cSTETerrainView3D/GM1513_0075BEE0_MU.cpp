#include "cSTETerrain.h"
#include "SC4DrawContext.h"
#include "cSTETerrainView3D.h"

extern int g_b0d6fc_0075BEE0;                       // type of the terrain that the textures belong to
extern int g_b4c70c_0075BEE0;                       // zoom
extern int g_b4c708_0075BEE0;                       // rotation
extern bool g_b0d719_0075BEE0;                      // draws the surface
extern bool g_b4c741_0075BEE0;                      // draws the grid
extern cSC4PackedRenderState g_b4c800_0075BEE0;

#pragma code_seg(".text$0075BEE0")
void cSTETerrainView3D::DrawTerrainLayers(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer)
{
    ComputeDrawFrustumOptimizationInfo(context);
    if (isViewFrustumDirty) {
        isViewFrustumDirty = false;
        ComputeDrawRectsForViewFrustum(context);
        ComputeHeightBasedCullingInfoForViewFrustum(context);
    }
    int terrainType = terrain->TerrainType();
    if (g_b0d6fc_0075BEE0 != terrainType) {
        ReleaseLoadedTerrainTextures();
        g_b0d6fc_0075BEE0 = terrainType;
        SetUpTexturesForCurrentTerrainTypeAndZoom(g_b4c70c_0075BEE0);
    }
    if (g_b4c70c_0075BEE0 != context->zoom)
        ChangeZoomLevel(context);
    if (g_b4c708_0075BEE0 != context->rotation)
        ChangeRotation(context);
    if (!isLightingUpdateRectEmpty) {
        terrain->DoLighting(lightingUpdateRect);
        LightBorderCliffs();
        isLightingUpdateRectEmpty = true;
    }
    if (g_b0d719_0075BEE0)
        DrawTerrainSurface(context, vertexBuffer);
    DrawSideCliffs(context);
    if (g_b4c741_0075BEE0) {
        DrawGrid(context, vertexBuffer);
        context->SetRenderState(g_b4c800_0075BEE0);
    }
}
#pragma code_seg()

