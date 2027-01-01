#include "cISC4NetworkOccupant.h"
#include "cISTESurfaceWater.h"
#include "cISTETerrain.h"
#include "cSC4NetworkTool.h"

extern cISTESurfaceWater *gSurfaceWater_00633250;            // 0x00B43CF0
extern const uint32_t kNetworkFlags_00633250[];    // 0x00AA8980

// Expanded by the caller below (integrated as 0x00633220).
inline cSC4NetworkCellInfo *cSC4NetworkTool::GetCellInfo(unsigned long cellKey)
{
	cSC4NetworkCellInfo *info = worldCache.GetCell(cellKey);
	if (info)
		return info;
	return ComputeAndStoreCellInfo(cellKey);
}

#pragma code_seg(".text$00633250")
void cSC4NetworkTool::CreateCellInfosForCurrentPlacementTiles(int32_t networkType)
{
	for (int s = 0; s < validStepCount; ++s)
	{
		for (uint32_t i = steps[s].first; i <= steps[s].last; ++i)
		{
			int x = draggedCells[i].x;
			int z = draggedCells[i].y;
			uint32_t cell = (z << 16) + x;
			cSC4NetworkCellInfo *info = GetCellInfo(cell);
			if (info)
			{
				info->networkFlags |= kNetworkFlags_00633250[networkType];
				info->isNew = true;
				info->step = s;
				if (steps[s].type)
					info->isImmovable = true;
				for (int c = 0; c < 4; ++c)
				{
					info->allowedHeights[c].low = info->heights[c] - placementParams.existingTolerance;
					info->allowedHeights[c].high = info->heights[c] + placementParams.existingTolerance;
					info->preferredHeights[c].low = info->preferredHeights[c].high = info->heights[c];
				}
			}
			else
			{
				cSC4NetworkCellInfo created;
				created.networkFlags = kNetworkFlags_00633250[networkType];
				created.step = s;
				created.x = x;
				created.z = z;
				created.isNew = true;
				created.isExisting = false;
				created.isIntersection = false;
				created.isImmovable = steps[s].type != 0;
				created.isInserted = false;
				created.isTunnel = steps[s].type == 3;
				created.isRaised = false;
				created.flag_0x57 = false;
				int corner = vertexCountX * z + x;
				created.vertices[0] = corner;
				created.solvedIndex = -1;
				created.vertices[1] = vertexCountX + corner;
				created.vertices[2] = vertexCountX + corner + 1;
				created.vertices[3] = corner + 1;
				for (int c = 0; c < 4; ++c)
				{
					created.heights[c] = terrain->GetAltitude(created.vertices[c]);
					created.allowedHeights[c].low = created.heights[c] - placementParams.newTolerance;
					created.allowedHeights[c].high = created.heights[c] + placementParams.newTolerance;
					created.preferredHeights[c].low = -4.2535293e+37f;
					created.preferredHeights[c].high = 4.2535293e+37f;
				}
				info = &worldCache.CreateCell(cell);
				*info = created;
			}
			if (steps[s].type == 1)
				info->networkFlags |= 0x40000;
			else if (steps[s].type == 2)
				info->networkFlags |= 0x80000;
			cISTESurfaceWater *surfaceWater = gSurfaceWater_00633250;
			for (int c = 0; c < 4; ++c)
			{
				int32_t cornerX, cornerZ;
				terrain->GetVertex(info->vertices[c], cornerX, cornerZ);
				float ground = surfaceWater->AltitudeAtWhichFloodingWillOccur(cornerX, cornerZ);
				if (ground > info->allowedHeights[c].low)
					info->allowedHeights[c].low = ground;
				if (ground > info->preferredHeights[c].low)
					info->preferredHeights[c].low = ground;
			}
		}
	}
}
#pragma code_seg()
