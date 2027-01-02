#include "SC4ViewUtilities.h"
#include "cISC4City.h"
#include "cSC4TrafficNetworkMap.h"

// arguments by const reference as in the matched 0x00500680
inline int Clamp_004B04F0(const int &value, const int &low, const int &high) { return value < low ? low : value > high ? high : value; }

extern cISC4City *DAT_00b43cec_004B04F0;
// inferred accessor: with a plain read of the global the reloads around both calls come out in another order
inline cISC4City *GetCity_004B04F0() { return DAT_00b43cec_004B04F0; }

struct tWorldRect_004B04F0
{
	float left, top, right, bottom;
};
inline tWorldRect_004B04F0 GetVisibleArea_004B04F0(const SC4ViewUtilities *view) { return reinterpret_cast<const tWorldRect_004B04F0 &>(view->terrainMinX); }

#pragma code_seg(".text$004B04F0")
// Updates the intersections of the cells that came into view since the last call.
bool cSC4TrafficNetworkMap::HandleViewChanged()
{
	SC4Rect<int32_t> previous = visibleCells;
	tWorldRect_004B04F0 area = GetVisibleArea_004B04F0(view);
	int x, z;
	GetCity_004B04F0()->PositionToCell(area.left, area.top, x, z);
	visibleCells.left = x;
	visibleCells.top = z;
	GetCity_004B04F0()->PositionToCell(area.right, area.bottom, x, z);
	visibleCells.right = x;
	visibleCells.bottom = z;
	visibleCells.Inflate(5);

	visibleCells.left = Clamp_004B04F0(visibleCells.left, 0, cellCountX - 1);
	visibleCells.right = Clamp_004B04F0(visibleCells.right, 0, cellCountX - 1);
	visibleCells.top = Clamp_004B04F0(visibleCells.top, 0, cellCountZ - 1);
	visibleCells.bottom = Clamp_004B04F0(visibleCells.bottom, 0, cellCountZ - 1);

	for (z = visibleCells.top; z <= visibleCells.bottom; z++)
	{
		for (x = visibleCells.left; x <= visibleCells.right; x++)
		{
			if (!previous.Contains(x, z))
			{
				for (TileInfo *tile = GetTileInfoAtCell(x, z); tile; tile = tile->next)
				{
					cISC4NetworkOccupant *occupant = tile->occupant;
					if (occupant)
					{
						IntersectionMap::iterator it;
						if ((it = intersections.find(occupant)) != intersections.end())
							InitializeIntersection(occupant, it);
					}
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
