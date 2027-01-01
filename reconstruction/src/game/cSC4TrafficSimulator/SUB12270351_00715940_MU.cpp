// For the paths of cell (x, z) from `entryEdge` to `exitEdge`: stores in the cell's nibble mask the entry edges of the neighbouring piece's paths that lead into them.
#include <list>
#include <vector>
#include <stddef.h>
#include <new>
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cS3DVector3.h"
#include "cISC4PathInfo.h"
#include "cISC4NetworkOccupant.h"
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_00715940;
extern cISC4OccupantManager *gOccupantManager_00715940;  // 0xB43D0C
extern int gEdgeStepX_00715940[];                        // 0xAB325C
extern int gEdgeStepZ_00715940[];                        // 0xAB326C

struct tCellLinks_00715940                               // 0x2e bytes, see 0x0071E7E0
{
	uint16_t paths[9];
	uint16_t transfers[9];
	uint16_t stationLanes[4];                   // +0x24, for each entry edge four bits per exit edge: the entry edges of the neighbouring piece's paths that lead into that path
	uint8_t flags;
	uint8_t pad_0x2d;
};
class cSC4TrafficSimulator_00715940
{
public:
	void MarkStationLanes(int x, int z, cISC4PathInfo *source, int entryEdge, int exitEdge);

	char pad_0x00[0x58];
	tCellLinks_00715940 *mCellLinks;                     // +0x58
};

// the edge where a path starts: second byte of its key, see cISC4PathInfo.h; name ours
inline uint8_t GetEntryEdge_00715940(const uint32_t &pathKey) { return reinterpret_cast<const uint8_t *>(&pathKey)[1]; }

#pragma code_seg(".text$00715940")
void cSC4TrafficSimulator_00715940::MarkStationLanes(int x, int z, cISC4PathInfo *source, int entryEdge, int exitEdge)
{
	std::vector<uint32_t> ids;
	uint32_t idCount = source->GetPathsFromEntryEdge(1, entryEdge, ids);
	std::vector<cS3DVector3> points;
	points.reserve(idCount);
	for (uint32_t i = 0; i < idCount; i++)
	{
		if ((uint8_t)ids[i] == exitEdge)
		{
			const cISC4PathInfo::tPathPoints *path = source->GetPath(ids[i], 0);
			if (path)
				points.push_back(path->front());
		}
	}
	if (!points.empty())
	{
		int pointCount = points.size();
		int cell[2];
		cell[0] = gEdgeStepX_00715940[entryEdge] + x;
		cell[1] = gEdgeStepZ_00715940[entryEdge] + z;
		OccupantList_00715940 occupants;
		gOccupantManager_00715940->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), reinterpret_cast<const SC4Point<int32_t> *>(cell), reinterpret_cast<SC4Point<int32_t> *>(cell), 0xc772bf98, -1);
		OccupantList_00715940::iterator it = occupants.begin();
		OccupantList_00715940::iterator end = occupants.end();
		for (; it != end; ++it)
		{
			cISC4Occupant *occupant = *it;
			cISC4NetworkOccupant *networkOccupant;
			if (occupant->QueryInterface(0xa821ef94, (void **)&networkOccupant))
			{
				if (networkOccupant->HasAnyNetworkFlag(0x1f4f))
				{
					cISC4PathInfo *info = networkOccupant->GetPathInfo();
					if (info)
					{
						int oppositeEdge = (entryEdge + 2) % 4;   // computed once, before the loop test (0x715B20)
						uint16_t mask = 0;
						for (int i = 0; i < pointCount; i++)
						{
							std::vector<uint32_t> paths = info->GetPathsNearEndPoint(1, points[i], 0xff, oppositeEdge, 4.0f);
							for (std::vector<uint32_t>::iterator path = paths.begin(); path != paths.end(); ++path)
								mask |= 1 << GetEntryEdge_00715940(*path);
						}
						tCellLinks_00715940 &links = mCellLinks[(x << 8) | z];
						mask <<= exitEdge * 4;
						links.stationLanes[entryEdge] = (links.stationLanes[entryEdge] & ~(0xf << (exitEdge * 4))) | mask;
					}
				}
				networkOccupant->Release();
			}
			occupant->Release();
		}
	}
}
#pragma code_seg()
