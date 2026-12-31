// cSC4LandfillZone_006BB3B0::AddZot: puts the zone's zot over the region cell nearest to the centre of its bounds
#include "cRZAutoRefCount.h"
#include "cISTETerrain.h"
#include "cISC4City.h"
#include "SC4CellRegion.h"

inline void GetCenter(const SC4Rect<int32_t> &cells, int &x, int &z)
{
	x = (cells.left + cells.right) / 2;
	z = (cells.top + cells.bottom) / 2;
}
class SpiralIterator_006BB3B0
{
public:
	SpiralIterator_006BB3B0() : range(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise_006BB3B0(true), steps(0)
	{
		Reset(0, 0);
	}
	void SetBounds(int left, int top, int right, int bottom)
	{
		range = SC4Rect<int32_t>(left, top, right, bottom);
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
	SC4Rect<int32_t> range;                  // +0x10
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
	SC4CellRegion<int32_t> *region;           // +0x0c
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
		const SC4CellRegion<int32_t> *cells = region;
		int x, z;
		GetCenter(cells->mBounds, x, z);
		SpiralIterator_006BB3B0 spiral;
		spiral.SetBounds(cells->mBounds.left, cells->mBounds.top, cells->mBounds.right, cells->mBounds.bottom);
		spiral.Reset(x, z);
		while (!cells->Contains(x, z))
		{
			if (!spiral.GetNext(x, z))
			{
				GetCenter(cells->mBounds, x, z);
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
