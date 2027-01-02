#include "cSTEOverlayManager.h"
#include "cSTETerrainView3D.h"

#pragma code_seg(".text$007356D0")
// Draws land and water on the cells. The view gets the rectangle with one column and one row more.
void cSTEOverlayManager::DrawMixedWaterAndLandRect(SC4DrawContext *context, const cRZRect &rect)
{
	cRZRect cells = rect;
	cells.right++;
	cells.bottom++;
	if (isDynamic)
		view->DrawMixedMeshSubsetInViewFrustum(cells, context);
	else
		view->DrawMixedMeshSubsetInDrawFrustum(cells, context);
}
#pragma code_seg()
