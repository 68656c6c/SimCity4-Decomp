#include "SC4DrawContext.h"
#include "SC4ViewUtilities.h"
#include "cSTETerrainView3D.h"

#pragma code_seg(".text$00756750")
void cSTETerrainView3D::ComputeDrawFrustumOptimizationInfo(SC4DrawContext *context)
{
    SC4ViewUtilities *viewUtilities = context->viewUtilities;
    ComputeDrawRectsForDrawFrustum(context);
    viewUtilities->GetVisibleEdges(visibleEdges[0], visibleEdges[1]);
    visibleEdges[0] = (6 - visibleEdges[0]) % 4;
    visibleEdges[1] = (6 - visibleEdges[1]) % 4;
    ComputeHeightBasedCullingInfoForDrawFrustum(context);
}
#pragma code_seg()
