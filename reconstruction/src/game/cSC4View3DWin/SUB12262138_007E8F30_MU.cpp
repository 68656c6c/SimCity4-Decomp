#include "cIGZBuffer.h"
#include "cIGZWinBMP.h"
#include "cSC4View3DWin.h"

enum { kCostIndicatorHidden = 0, kCostIndicatorFading = 2 };

// Moves the cost indicator with the cursor, or upwards while it fades out.
#pragma code_seg(".text$007E8F30")
void cSC4View3DWin::UpdateCostIndicator(float seconds)
{
	if (costIndicatorWindow)
	{
		SC4Point<int32_t> corner = costIndicatorPosition;
		if (costIndicatorState == kCostIndicatorFading)
		{
			float time = costIndicatorFadeTime - seconds * 1000.0;
			costIndicatorFadeTime = time;
			if (time <= 0.0)
			{
				costIndicatorState = kCostIndicatorHidden;
				costIndicatorWindow->AsIGZWin()->HideWindow();
				return;
			}
			corner = costIndicatorFadeStart;
			corner.y = (int)(corner.y - (1500.0f - time) * 0.13333334f);
			SetCostIndicatorAlpha((uint8_t)(time * 0.17f));
		}
		cIGZBuffer *image = costIndicatorImage;
		SC4Point<int32_t> size(image->Width(), image->Height());	// one expression: the height is read first (0x7E8FF6)
		cRZRect area;
		area.right = corner.x - 15;
		area.left = area.right - size.x;
		area.top = corner.y - 15;
		area.bottom = area.top + size.y;
		costIndicatorWindow->AsIGZWin()->SetArea(area);
		int offsetX = -area.left;
		int offsetY = -area.top;
		area.left += offsetX;
		area.right += offsetX;
		area.top += offsetY;
		area.bottom += offsetY;
		costIndicatorWindow->SetImageArea(area);
	}
}
#pragma code_seg()
