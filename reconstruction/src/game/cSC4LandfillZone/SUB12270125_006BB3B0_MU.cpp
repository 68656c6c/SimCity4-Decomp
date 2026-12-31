// cSC4LandfillZone_006BB3B0::AddZot: puts the zone's zot over the region cell nearest to the centre of its bounds
#include "cRZAutoRefCount.h"
#include "cISTETerrain.h"
#include "cISC4City.h"

struct cRZRect
{
	cRZRect(int newLeft, int newTop, int newRight, int newBottom) : left(newLeft), top(newTop), right(newRight), bottom(newBottom) {}
	void GetCenter(int &x, int &z) const
	{
		x = (left + right) / 2;
		z = (top + bottom) / 2;
	}
	int left, top, right, bottom;
};
class cRZCellMap_006BB3B0
{
public:
	virtual void vfn_0x00_006BB3B0();
	uint32_t width;    // +0x14
	uint32_t height;   // +0x18
	int pad_0x0c;
	uint32_t **columns;   // +0x20
	bool GetValue(uint32_t x, uint32_t z) const
	{
		if (x < width && z < height)
			return (columns[x][z >> 5] & (1 << (z & 0x1f))) != 0;
		return false;
	}
};
class SC4CellRegion_006BB3B0
{
public:
	cRZRect bounds;
	cRZCellMap_006BB3B0 map;
	bool Contains(int x, int z) const
	{
		x -= bounds.left;
		z -= bounds.top;
		return map.GetValue(x, z);
	}
};
class SpiralIterator_006BB3B0
{
public:
	SpiralIterator_006BB3B0() : range(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise_006BB3B0(true), steps(0)
	{
		Reset(0, 0);
	}
	void SetBounds(int left, int top, int right, int bottom)
	{
		range = cRZRect(left, top, right, bottom);
		if (range.right < range.left)
			range.right = range.left;
		if (range.bottom < range.top)
			range.bottom = range.top;
		if (state != 1)
			boundsChanged = true;
	}
	void Reset(int x, int z);   // 0x0043FE10
	void NextRing_006BB3B0();            // 0x00440420
	// 0x00440850, visible body (as in the integrated source; not byte-verified here)
	bool GetNext(int &cellX, int &cellZ)
	{
		if (state == 2)
			return false;
		if (state == 0)
			state = 1;
		else
		{
			if (alongX != 0)
			{
				if (direction > 0)
				{
					if (++x > range.right)
						x = ringX;
				}
				else if (--x < range.left)
					x = ringX;
				if (x != ringX)
					goto done;
			}
			else
			{
				if (direction > 0)
				{
					if (++z > range.bottom)
						z = ringZ;
				}
				else if (--z < range.top)
					z = ringZ;
				if (z != ringZ)
					goto done;
			}
			NextRing_006BB3B0();
		}
	done:
		if (finished == 0xf)
		{
			state = 2;
			return false;
		}
		cellX = x;
		cellZ = z;
		return true;
	}
private:
	int x, z;
	int ringX, ringZ;
	cRZRect range;                  // +0x10
	bool clockwise_006BB3B0;                 // +0x20
	bool boundsChanged;             // +0x21
	int direction;                  // +0x24
	char state, alongX, finished;   // +0x28
	int steps;                      // +0x2c
};
class cISC4Zot_006BB3B0
{
public:
	virtual void vfn_0x00_006BB3B0();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_006BB3B0(); virtual void vfn_0x10_006BB3B0(); virtual void vfn_0x14_006BB3B0(); virtual void vfn_0x18_006BB3B0();
	virtual void vfn_0x1c_006BB3B0(); virtual void vfn_0x20_006BB3B0(); virtual void vfn_0x24_006BB3B0(); virtual void vfn_0x28_006BB3B0();
	virtual void vfn_0x2c_006BB3B0();
	virtual void SetState(int state);   // +0x30
};
class cISC4PropManager_006BB3B0
{
public:
	virtual void vfn_0x00_006BB3B0(); virtual void vfn_0x04_006BB3B0(); virtual void vfn_0x08_006BB3B0(); virtual void vfn_0x0c_006BB3B0();
	virtual void vfn_0x10_006BB3B0(); virtual void vfn_0x14_006BB3B0(); virtual void vfn_0x18_006BB3B0(); virtual void vfn_0x1c_006BB3B0();
	virtual void vfn_0x20_006BB3B0(); virtual void vfn_0x24_006BB3B0(); virtual void vfn_0x28_006BB3B0(); virtual void vfn_0x2c_006BB3B0();
	virtual void vfn_0x30_006BB3B0(); virtual void vfn_0x34_006BB3B0(); virtual void vfn_0x38_006BB3B0(); virtual void vfn_0x3c_006BB3B0();
	virtual void vfn_0x40_006BB3B0(); virtual void vfn_0x44_006BB3B0(); virtual void vfn_0x48_006BB3B0(); virtual void vfn_0x4c_006BB3B0();
	virtual void vfn_0x50_006BB3B0(); virtual void vfn_0x54_006BB3B0(); virtual void vfn_0x58_006BB3B0(); virtual void vfn_0x5c_006BB3B0();
	virtual void vfn_0x60_006BB3B0(); virtual void vfn_0x64_006BB3B0();
	virtual cISC4Zot_006BB3B0 *AddLotProp(uint32_t type, const float *position, int zoom);   // +0x68
};
struct cZotSettings_006BB3B0
{
	char pad_0x00[0x10];
	int zoom;   // +0x10
};
extern cISTETerrain *gTerrain_006BB3B0;        // 0x00B43CF4
extern cISC4PropManager_006BB3B0 *gPropManager_006BB3B0;  // 0x00B43D10
extern cZotSettings_006BB3B0 *gZotSettings_006BB3B0;    // 0x00B43DD8

class cSC4LandfillZone_006BB3B0
{
public:
void AddZot();
	char pad_0x00[0x0c];
	SC4CellRegion_006BB3B0 *region;           // +0x0c
	char pad_0x10[0x44 - 0x10];
	cRZAutoRefCount<cISC4Zot_006BB3B0> zot;   // +0x44
	char pad_0x48[0x5c - 0x48];
	cISC4City *city;                 // +0x5c
};

#pragma code_seg(".text$006BB3B0")
void cSC4LandfillZone_006BB3B0::AddZot()
{
	if (!zot)
	{
		const SC4CellRegion_006BB3B0 *cells = region;
		int x, z;
		cells->bounds.GetCenter(x, z);
		SpiralIterator_006BB3B0 spiral;
		spiral.SetBounds(cells->bounds.left, cells->bounds.top, cells->bounds.right, cells->bounds.bottom);
		spiral.Reset(x, z);
		while (!cells->Contains(x, z))
		{
			if (!spiral.GetNext(x, z))
			{
				cells->bounds.GetCenter(x, z);
				break;
			}
		}
		float position[3];
		city->CellCenterToPosition(x, z, position[0], position[2]);
		position[1] = gTerrain_006BB3B0->GetAltitudeAtNearestGrid(position[0], position[2]) + 3.0f;
		zot = gPropManager_006BB3B0->AddLotProp(0x107a0000, position, gZotSettings_006BB3B0->zoom);
		zot->SetState(3);
	}
}
#pragma code_seg()
