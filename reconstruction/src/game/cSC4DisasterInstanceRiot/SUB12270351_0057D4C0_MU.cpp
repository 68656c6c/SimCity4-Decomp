#include "cRZRect.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4TrafficNetworkMap.h"

extern cISC4City *gCity_0057D4C0;
// called twice in one argument list, as in the matched 0x00610120: the binary reads the global once for both size calls
inline cISC4City *City_0057D4C0() { return gCity_0057D4C0; }
// Walks the cells around a start cell in square rings; class as in the matched 0x006BB3B0.
class SpiralIterator_0057D4C0
{
public:
	SpiralIterator_0057D4C0() : area(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise_0057D4C0(true), ring(0)
	{
		Reset(0, 0);
	}
	void SetBounds(int left, int top, int right, int bottom)
	{
		area = cRZRect(left, top, right, bottom);
		if (area.right < area.left)
			area.right = area.left;
		if (area.bottom < area.top)
			area.bottom = area.top;
		if (state != 1)
			boundsChanged = true;
	}
	void Reset(int startX, int startZ);     // 0x0043FE10
	bool GetNext(int &cellX, int &cellZ);   // 0x00440850
	void NextSide_0057D4C0();                        // 0x00440420

	int x, z;
	int sideX, sideZ;                   // +0x08
	cRZRect area;                       // +0x10
	bool clockwise_0057D4C0;                     // +0x20
	bool boundsChanged;                 // +0x21
	int step;                           // +0x24
	char state;                         // +0x28, 2: finished
	char alongX;                        // +0x29
	char sides;                         // +0x2a
	int ring;                           // +0x2c
};

// Visible callee (integrated at 0x00440850; copy not byte-verified here): cl sees that the pointers are not kept,
// so x and z stay in registers over every other call.
inline bool SpiralIterator_0057D4C0::GetNext(int &cellX, int &cellZ)
{
	if (state == 2)
		return false;
	if (state == 0)
	{
		state = 1;
	}
	else
	{
		if (alongX != 0)
		{
			if (step > 0)
			{
				if (++x > area.right) x = sideX;
				if (x != sideX) goto done;
			}
			else
			{
				if (--x < area.left) x = sideX;
				if (x != sideX) goto done;
			}
		}
		else if (step > 0)
		{
			if (++z > area.bottom) z = sideZ;
			if (z != sideZ) goto done;
		}
		else
		{
			if (--z < area.top) z = sideZ;
			if (z != sideZ) goto done;
		}
		NextSide_0057D4C0();
	}
done:
	if (sides == 0xf)
	{
		state = 2;
		return false;
	}
	cellX = x;
	cellZ = z;
	return true;
}

class cSC4DisasterInstanceRiot_0057D4C0 {
public:
    cISC4NetworkOccupant *FindNearestRoadTile(int *px, int *pz);
};
#pragma code_seg(".text$0057D4C0")
cISC4NetworkOccupant *cSC4DisasterInstanceRiot_0057D4C0::FindNearestRoadTile(int *px, int *pz)
{
	cISC4NetworkOccupant *found = 0;
	int x = *px;
	int z = *pz;
	cISC4TrafficNetworkMap *grid = City_0057D4C0()->GetTrafficNetwork();
	SpiralIterator_0057D4C0 it;
	it.SetBounds(0, 0, City_0057D4C0()->CellCountX() - 1, City_0057D4C0()->CellCountZ() - 1);
	it.Reset(x, z);
	while (it.ring < 8)
	{
		cISC4TrafficNetworkMap::TileInfo *tile = grid->SafeGetTileInfoAtCell(x, z);
		if (tile)
		{
			cISC4NetworkOccupant *occupant = tile->occupant;
			if (occupant->IsOfType(0) || occupant->IsOfType(3) || occupant->IsOfType(6))
			{
				*px = x;
				*pz = z;
				found = occupant;
				break;
			}
		}
		it.GetNext(x, z);
	}
	return found;
}
#pragma code_seg()
