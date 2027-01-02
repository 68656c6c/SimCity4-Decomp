#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00738230")
void cSTEOverlayManager::SDSAdd(uint32_t id, const cRZRect &cells)
{
	int shift = squareShift;
	int round = (1 << shift) - 1;
	int left = cells.left >> shift;
	int top = cells.top >> shift;
	int right = (cells.right + round) >> shift;
	int bottom = (cells.bottom + round) >> shift;
	for (int x = left; x < right; x++)
	{
		for (int z = top; z < bottom; z++)
			squares[squareCountX * z + x].push_front(id);
	}
}
#pragma code_seg()
