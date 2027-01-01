#include "cSC4NetworkTool.h"

extern cSC4NetworkTypeInfo gNetworkTypes_0063AF40[13];  // 0x00B452C8

#pragma code_seg(".text$0063AF40")
bool cSC4NetworkTool::DrawNetworkLine(SC4Point<uint32_t> &start, SC4Point<uint32_t> &end, bool snap, int32_t networkType)
{
	const cSC4NetworkTypeInfo &info = gNetworkTypes_0063AF40[networkType];
	steps.clear();
	totalStepCount = 0;
	draggedCells.clear();

	// The binary keeps sideZ in the stack slot of the dead parameter snap: the two direction values belong to a
	// block of their own. Declared at function level both get slots in the frame.
	{
		int sideX, sideZ;
		BreakIntoStraightAndDiagSegments(start, end, totalStepCount, straightStepCount, majorDirection, minorDirection, sideX, sideZ, snap, info.width, info.length);
		rowsAlongX = sideZ != 0;
		if (placementParams.straightOnly && totalStepCount != straightStepCount)
			return false;

		ComputeDraggedCells(start, end, sideX, sideZ, networkType);
	}
	if (info.width >= 2 || info.length >= 2)
	{
		for (int row = 0; row < totalStepCount; ++row)
		{
			for (uint32_t cell = steps[row].first; cell <= steps[row].last; ++cell)
			{
				if (draggedCells[cell].x >= cellCountX || draggedCells[cell].y >= cellCountZ)
				{
					totalStepCount = 0;
					steps.clear();
					draggedCells.clear();
					return false;
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
