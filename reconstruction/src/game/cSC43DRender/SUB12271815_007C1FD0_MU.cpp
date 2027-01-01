#include "cSC43DRender.h"

// cSC43DRender (007C1FD0): the screen rectangle covered by the draw or the view frustum, clipped to the model grid and cached.

#pragma code_seg(".text$007C1FD0")
void cSC43DRender::GetVisibleContainerRect(SC4Rect<float> &rect, int frustum)
{
	// The original lays out the draw arm directly behind the test; with the comparison written in the if, cl puts the view arm first.
	const bool useDrawFrustum = frustum == 0 || frustum == 1;
	SC4Rect<float> *computed;
	if (useDrawFrustum)
	{
		if (drawRectValid)
		{
			rect = drawRect;
			return;
		}
		GetDrawFrustumContainerRect(drawRect);
		drawRectValid = true;
		computed = &drawRect;
	}
	else
	{
		if (viewRectValid)
		{
			rect = viewRect;
			return;
		}
		GetViewFrustumContainerRect(viewRect);
		viewRectValid = true;
		computed = &viewRect;
	}

	if (computed->left < 0.0f)
		computed->left = 0.0f;
	if (computed->top < 0.0f)
		computed->top = 0.0f;
	if (gridSize - 1.0f < computed->right)
		computed->right = gridSize - 1.0f;
	if (gridSize - 1.0f < computed->bottom)
		computed->bottom = gridSize - 1.0f;
	rect = *computed;
}
#pragma code_seg()
