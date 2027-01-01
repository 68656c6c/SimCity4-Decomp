// cSTETerrain: erodes the ground around one point of a water erosion stroke.
#include "sc4_asm.h"
#include "cSTETerrain.h"

extern int *gErosionPasses_007479B0;                             // 0x00B4BD4C, one per level
extern const float gInverseCellSize_007479B0;                    // 0x00B0D688, 1/16

#pragma code_seg(".text$007479B0")
void cSTETerrain::ApplyWaterErosionBrush(tBrushContext &context, int32_t size, SC4Rect<int32_t> &cells)
{
	int x = (int)(gInverseCellSize_007479B0 * context.x);
	int z = (int)(gInverseCellSize_007479B0 * context.z);
	cells.bottom = z;
	cells.top = z;
	cells.right = x;
	cells.left = x;
	PadRectangle(cells, size / 2);
	int count = RoundToInt(context.strength);
	for (int i = 0; i < count; i++)
		DoWaterErosion(cells, gErosionPasses_007479B0[context.level]);
}
#pragma code_seg()
