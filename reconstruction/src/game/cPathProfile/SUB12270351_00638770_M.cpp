// cSC4NetworkTool::IdentifyTunnelCells: looks along the steps of a planned network for a place where the
// ground rises too fast and marks the steps from there to the far end as a tunnel.
#include <vector>
#include "cISTETerrain.h"
#include "cSC4NetworkTool.h"
extern "C" double fabs(double);
extern "C" double tan(double);
#pragma intrinsic(fabs, tan)
inline bool CanTunnel_00638770(cSC4NetworkTool *tool, const int &stepCount)
{
	return tool->AllowTunnels() && stepCount >= 4;
}

inline bool IsFreeStep_00638770(const std::vector<cSC4NetworkTool::tDraggedStep> &steps, int step)
{
	if (steps[step].type == 0)
		return true;
	return false;
}

inline bool IsPastEnd_00638770(int step, int stepCount)
{
	if (step >= stepCount)
		return true;
	return false;
}

#pragma code_seg(".text$00638770")
// Finds the far end of a tunnel that starts at span.firstStep.
bool cSC4NetworkTool::FindTunnelEnd(tTunnel &span)
{
	float height = span.startAltitude;
	int side = (majorDirection - 4) & 7;
	span.lastStep = -1;
	float leastDrop = 3.4028235e+38f;
	for (int i = span.firstStep + 1; i < validStepCount - 1; i++)
	{
		if (steps[i].type != 0 || i >= straightStepCount)
			break;
		for (unsigned int j = steps[i].first; j <= steps[i].last; j++)
		{
			int x = draggedCells[j].x;
			int z = draggedCells[j].y;
			if (terrain->CellHasWater(x, z))
				goto searched;
		}
		const SC4Point<uint32_t> &first = draggedCells[steps[i].first];
		int firstVertex = first.y * vertexCountX + first.x;
		int firstLeft = firstVertex + nearVertexOffsets[side];
		int firstRight = firstVertex + farVertexOffsets[side];
		const SC4Point<uint32_t> &last = draggedCells[steps[i].last];
		int lastVertex = last.y * vertexCountX + last.x;
		int lastLeft = lastVertex + nearVertexOffsets[side];
		int lastRight = lastVertex + farVertexOffsets[side];
		float previousHeight = height;
		height = (terrain->GetAltitude(lastRight) + terrain->GetAltitude(firstLeft) + terrain->GetAltitude(firstRight) + terrain->GetAltitude(lastLeft)) * 0.25f;
		if (height < previousHeight)
		{
			float drop = (float)fabs(height - span.startAltitude);
			if (drop < leastDrop)
			{
				leastDrop = drop;
				span.lastStep = i;
				span.endAltitude = height;
			}
		}
		if (placementParams.tunnelHeights[0] + span.startAltitude >= height)
			break;
	}
searched:
	if (span.lastStep < 0)
		return false;
	if ((float)tan(placementParams.tunnelSlopeAngle) * cellSize * (span.lastStep - span.firstStep) < leastDrop)
		return false;
	return span.lastStep - span.firstStep > 2;
}
#pragma code_seg(".text$00639490")
void cSC4NetworkTool::IdentifyTunnelCells(int32_t &stepCount)
{
	if (!CanTunnel_00638770(this, stepCount))
		return;
	int dir = majorDirection;
	int i;
	for (i = 0; i < stepCount; i++)
	{
		if (IsFreeStep_00638770(steps, i))
			break;
	}
	if (IsPastEnd_00638770(i, stepCount))
		return;
	int firstNear, firstFar, secondNear, secondFar;
	const SC4Point<uint32_t> &firstCell = draggedCells[steps[i].first];
	int firstVertex = firstCell.y * vertexCountX + firstCell.x;
	firstNear = firstVertex + nearVertexOffsets[dir];
	firstFar = firstVertex + farVertexOffsets[dir];
	const SC4Point<uint32_t> &secondCell = draggedCells[steps[i].last];
	int secondVertex = secondCell.y * vertexCountX + secondCell.x;
	secondNear = secondVertex + nearVertexOffsets[dir];
	secondFar = secondVertex + farVertexOffsets[dir];
	float altitude = (terrain->GetAltitude(firstNear) + terrain->GetAltitude(firstFar) + terrain->GetAltitude(secondNear) + terrain->GetAltitude(secondFar)) * 0.25f;
	for (i++; i < stepCount; i++)
	{
		if (IsFreeStep_00638770(steps, i) && IsFreeStep_00638770(steps, i - 1) && (i < 2 || IsFreeStep_00638770(steps, i - 2)) && i < straightStepCount)
		{
			const SC4Point<uint32_t> &firstCell = draggedCells[steps[i].first];
			int firstVertex = firstCell.y * vertexCountX + firstCell.x;
			firstNear = firstVertex + nearVertexOffsets[dir];
			firstFar = firstVertex + farVertexOffsets[dir];
			const SC4Point<uint32_t> &secondCell = draggedCells[steps[i].last];
			int secondVertex = secondCell.y * vertexCountX + secondCell.x;
			secondNear = secondVertex + nearVertexOffsets[dir];
			secondFar = secondVertex + farVertexOffsets[dir];
			float previousAltitude = altitude;
			altitude = (terrain->GetAltitude(firstNear) + terrain->GetAltitude(firstFar) + terrain->GetAltitude(secondNear) + terrain->GetAltitude(secondFar)) * 0.25f;
			if (altitude - previousAltitude > maxStepHeight && i > 1)
			{
				tTunnel span;
				span.firstStep = i - 1;
				span.startAltitude = previousAltitude;
				if (FindTunnelEnd(span))
				{
					int last = span.lastStep;
					int first = span.firstStep;
					if (last - first >= 4)
					{
						tunnels.push_back(span);
						steps[first].type = 2;
						steps[last].type = 2;
						for (int j = first + 1; j < last; j++)
							steps[j].type = 3;
					}
				}
			}
		}
	}
}
#pragma code_seg()
