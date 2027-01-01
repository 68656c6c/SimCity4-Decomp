#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$00484700")
void cSC4WinLotConfigurationEditor::ToggleFence(int32_t x, int32_t y, uint32_t flags)
{
	int i;
	for (i = 0; i <= lotConfiguration->width; ++i)
	{
		int line = (int)((float)(i * 16) * (1.0f / unitsPerPixel));
		if (x >= line - 3 && x <= line + 3)
		{
			SC4Rect<int8_t> fence;
			fence.left = (int8_t)i;
			fence.right = (int8_t)i;
			fence.top = (int8_t)(int)((float)y * unitsPerPixel * 0.0625f);
			fence.bottom = fence.top + 1;
			ToggleFence(fence);
			dataHasChanged = true;
			SetTitle();
			return;
		}
	}
	for (i = 0; i <= lotConfiguration->depth; ++i)
	{
		int line = (int)((float)(i * 16) * (1.0f / unitsPerPixel));
		if (y >= line - 3 && y <= line + 3)
		{
			SC4Rect<int8_t> fence;
			fence.left = (int8_t)(int)((float)x * unitsPerPixel * 0.0625f);
			fence.right = fence.left + 1;
			fence.top = (int8_t)i;
			fence.bottom = (int8_t)i;
			ToggleFence(fence);
			dataHasChanged = true;
			SetTitle();
			return;
		}
	}
}
#pragma code_seg()
