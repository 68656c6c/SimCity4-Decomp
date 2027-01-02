#include <vector>
#include "gzcom.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"


struct cCell_006D7E50
{
	cCell_006D7E50(int16_t cellX, int16_t cellZ) : x(cellX), z(cellZ) {}
	cCell_006D7E50(const cCell_006D7E50 &other) : x(other.x), z(other.z) {}
	int16_t x, z;
};

extern cISC4LotManager *gLotManager_006D7E50;   // 0x00B43D08

// How far the cell is from the rectangle, counted along the two axes.
inline int32_t DistanceTo_006D7E50(const SC4Rect<int32_t> &rect, int32_t x, int32_t z)
{
	int32_t distanceX = x < rect.left ? rect.left - x : x > rect.right ? x - rect.right : 0;
	int32_t distanceZ = z < rect.top ? rect.top - z : z > rect.bottom ? z - rect.bottom : 0;
	return distanceZ + distanceX;
}

// Whether a cell has a destination that the trip looks for.
inline bool IsUsable(const cSC4PathFinder *finder, int32_t x, int32_t z)
{
	return (finder->destinationFlags & finder->trafficSimulator->destinationFlags[x + 1][z + 1]) != 0;
}

#pragma code_seg(".text$006D7E50")
bool cSC4PathFinder::FindNearestStandardDest()
{
	bool hasDestination = false;
	for (int32_t wealth = 0; wealth < 4; wealth++)
	{
		if ((destinationFlags & (1 << wealth)) && trafficSimulator->destinationCounts[wealth] > 0)
		{
			hasDestination = true;
			break;
		}
	}
	if (!hasDestination)
		return false;

	// A source that lies outside the city on one side may only be left through that side.
	SC4Rect<int32_t> limit(-1, -1, cellCountX, cellCountZ);
	if (startRect.left < 0)
	{
		limit.left = 0;
		excludedRect.Set(-1, -1, -1, cellCountZ);
	}
	else if (startRect.right == cellCountX)
	{
		limit.right = cellCountX - 1;
		excludedRect.Set(cellCountX, -1, cellCountX, cellCountZ);
	}
	else if (startRect.top < 0)
	{
		limit.top = 0;
		excludedRect.Set(-1, -1, cellCountX, -1);
	}
	else if (startRect.bottom == cellCountZ)
	{
		limit.bottom = cellCountZ - 1;
		excludedRect.Set(-1, cellCountZ, cellCountX, cellCountZ);
	}

	// Grow the source one ring at a time until a ring has usable cells.
	std::vector<cCell_006D7E50> cells;
	SC4Rect<int32_t> ring(startRect.left, startRect.top, startRect.right, startRect.bottom);   // copied by members, as the original does
	int32_t x, z;
	bool growing[4] = { true, true, true, true };   // left, top, right, bottom
	while (cells.empty())
	{
		if (ring.left > limit.left)
			ring.left--;
		else
			growing[0] = false;
		if (ring.right < limit.right)
			ring.right++;
		else
			growing[2] = false;
		if (ring.top > limit.top)
			ring.top--;
		else
			growing[1] = false;
		if (ring.bottom < limit.bottom)
			ring.bottom++;
		else
			growing[3] = false;
		if (!growing[0] && !growing[1] && !growing[2] && !growing[3])
			return false;

		if (growing[0])
		{
			for (z = ring.top; z <= ring.bottom; z++)
				if (IsUsable(this, ring.left, z) && !excludedRect.Contains(ring.left, z))
					cells.push_back(cCell_006D7E50(ring.left, z));
		}
		if (growing[2])
		{
			for (z = ring.top; z <= ring.bottom; z++)
				if (IsUsable(this, ring.right, z) && !excludedRect.Contains(ring.right, z))
					cells.push_back(cCell_006D7E50(ring.right, z));
		}
		if (growing[1])
		{
			for (x = ring.left; x <= ring.right; x++)
				if (IsUsable(this, x, ring.top) && !excludedRect.Contains(x, ring.top))
					cells.push_back(cCell_006D7E50(x, ring.top));
		}
		if (growing[3])
		{
			for (x = ring.left; x <= ring.right; x++)
				if (IsUsable(this, x, ring.bottom) && !excludedRect.Contains(x, ring.bottom))
					cells.push_back(cCell_006D7E50(x, ring.bottom));
		}
	}

	// Prefer cells inside the city.
	// begin() is read before candidates is set up: 0x006D8464 stores it ahead of the first zero pointer
	std::vector<cCell_006D7E50>::iterator it = cells.begin();
	std::vector<cCell_006D7E50> candidates;
	for (; it != cells.end(); ++it)
	{
		cCell_006D7E50 cell = *it;
		if (IsInCity(cell.x, cell.z))
			candidates.push_back(cell);
	}
	if (candidates.empty())
		candidates.swap(cells);

	cCell_006D7E50 best = candidates.front();
	int32_t bestDistance = DistanceTo_006D7E50(startRect, best.x, best.z);
	for (it = candidates.begin() + 1; it != candidates.end(); ++it)
	{
		cCell_006D7E50 cell = *it;
		int32_t distance = DistanceTo_006D7E50(startRect, cell.x, cell.z);
		if (distance < bestDistance)
		{
			best = cell;
			bestDistance = distance;
		}
	}

	if (IsInCity(best.x, best.z))
	{
		cISC4Lot *lot = gLotManager_006D7E50->GetLot(best.x, best.z, 0);
		if (lot)
			lot->GetBoundingRect(endRect);
		else
			return false;
	}
	else
		endRect.Set(best.x, best.z, best.x, best.z);
	return true;
}
#pragma code_seg()
