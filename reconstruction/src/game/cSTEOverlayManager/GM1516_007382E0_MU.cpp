#include "cSTEOverlayManager.h"

#pragma code_seg(".text$007382E0")
void cSTEOverlayManager::SDSRemove(uint32_t id, const cRZRect &cells)
{
	int round = (1 << squareShift) - 1;
	int left = cells.left >> squareShift;
	int top = cells.top >> squareShift;
	int right = (cells.right + round) >> squareShift;
	int bottom = (cells.bottom + round) >> squareShift;
	for (int z = top; z < bottom; z++)
	{
		for (int x = left; x < right; x++)
			squares[squareCountX * z + x].remove(id);
	}
}
#pragma code_seg()
