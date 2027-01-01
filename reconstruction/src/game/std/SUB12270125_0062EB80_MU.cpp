#include "cSC4NetworkTool.h"

extern const uint32_t kCrossableNetworks_0062EB80[];        // 0xaa88b8, one mask per network type (name inferred)

#pragma code_seg(".text$0062EB80")
// True when every network already lying in the step can be crossed at a right angle.
bool cSC4NetworkTool::CheckBridgeStepEdgeTypes(int32_t step, int32_t networkType)
{
	const tDraggedStep &draggedStep = steps[step];
	for (uint32_t cell = draggedStep.first; cell <= draggedStep.last; ++cell)
	{
		int z = draggedCells[cell].y;
		int x = draggedCells[cell].x;
		cSC4NetworkCellInfo *info = GetCellInfo((z << 16) + x);
		if (info)
		{
			if (info->networkFlags & ~kCrossableNetworks_0062EB80[networkType] & 0x1fff)
				return false;
			uint32_t allowedEdges;
			if (majorDirection & 2)
			{
				allowedEdges = 0x02000200;
				if (draggedStep.last != draggedStep.first)
				{
					if (cell == draggedStep.first)
						allowedEdges = 0x02040200;
					else
						allowedEdges = cell == draggedStep.last ? 0x02000204 : 0x02040204;
				}
			}
			else
			{
				allowedEdges = 0x00020002;
				if (draggedStep.last != draggedStep.first)
				{
					if (cell == draggedStep.first)
						allowedEdges = 0x04020002;
					else
						allowedEdges = cell == draggedStep.last ? 0x00020402 : 0x04020402;
				}
			}
			if (info->edges[networkType].edges & ~allowedEdges)
				return false;
		}
	}
	return true;
}
#pragma code_seg()
