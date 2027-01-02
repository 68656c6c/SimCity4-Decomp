#include "cSC4ModelMaker.h"

#pragma code_seg(".text$0048ED20")
void cSC4ModelMaker::ComputeCityExclusionRects(const SC4Rect<int32_t> &cells, SC4Rect<int32_t> *outside)
{
	outside[0].top = 0;
	outside[0].bottom = cells.top - 1;
	outside[0].left = 0;
	outside[0].right = cityWidth - 1;
	outside[1].top = cells.bottom + 1;
	outside[1].bottom = cityDepth - 1;
	outside[1].left = 0;
	outside[1].right = cityWidth - 1;
	outside[2].top = cells.top;
	outside[2].bottom = cells.bottom;
	outside[2].left = 0;
	outside[2].right = cells.left - 1;
	outside[3].top = cells.top;
	outside[3].bottom = cells.bottom;
	outside[3].left = cells.right + 1;
	outside[3].right = cityWidth - 1;
}
#pragma code_seg()
