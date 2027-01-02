#include "cSTEOverlayManager.h"
#include "cSTETerrainView3D.h"

#pragma code_seg(".text$00735720")
void cSTEOverlayManager::DrawRect(SC4DrawContext *context, const cRZRect &rect)
{
	cRZRect cells = rect;
	cells.right++;
	cells.bottom++;
	if (isOnWater)
	{
		if (isDynamic)
			view->DrawWaterSurfaceSubsetInViewFrustum(cells, context);
		else
			view->DrawWaterSurfaceSubsetInDrawFrustum(cells, context);
		return;
	}
	if (vertexBuffer)
	{
		if (isDynamic)
			view->DrawTerrainMeshSubsetWithVertBufExtensionInViewFrustum(context, vertexBuffer, cells);
		else
			view->DrawTerrainMeshSubsetWithVertBufExtensionInDrawFrustum(context, vertexBuffer, cells);
		return;
	}
	if (isDynamic)
		view->DrawTerrainMeshSubsetInViewFrustum(cells, context);
	else
		view->DrawTerrainMeshSubsetInDrawFrustum(cells, context);
}
#pragma code_seg()
