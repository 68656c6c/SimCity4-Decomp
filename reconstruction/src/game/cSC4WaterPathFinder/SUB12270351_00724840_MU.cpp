#include <vector>
#include <algorithm>
struct tCellRect_00724840
{
	int left, top, right, bottom;
	tCellRect_00724840() {}
	tCellRect_00724840(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
};
// walks the cells of a rectangle, as in 0x72E520
struct cCellIterator_00724840
{
	char state; // 0 before the first cell, 1 running, 2 finished
	int x, z;
	int step;
	tCellRect_00724840 bounds;
	cCellIterator_00724840() : step(1) {}
	void SetBounds(int left, int top, int right, int bottom)
	{
		bounds = tCellRect_00724840(left, top, right, bottom);
		if (bounds.right < bounds.left)
			bounds.right = bounds.left;
		if (bounds.bottom < bounds.top)
			bounds.bottom = bounds.top;
	}
	void SetPosition(int newX, int newZ)
	{
		x = newX;
		z = newZ;
		state = 0;
		if (!bounds.Contains(x, z))
			state = 2;
	}
	bool GetNext()
	{
		if (state == 2)
			return false;
		if (state == 0)
		{
			state = 1;
			return true;
		}
		if (++x > bounds.right)
		{
			x = bounds.left;
			if (++z > bounds.bottom)
			{
				state = 2;
				return false;
			}
		}
		return true;
	}
};
typedef std::vector<std::vector<unsigned char> > tDepthMap_00724840;
class cIWaterMeshOwner_00724840   // the class names of these three interfaces are not known
{
public:
	virtual void vfn_0x00_00724840();
	virtual void vfn_0x04_00724840();
	virtual void vfn_0x08_00724840();
	virtual void vfn_0x0c_00724840();
	virtual void vfn_0x10_00724840();
	virtual void vfn_0x14_00724840();
	virtual void vfn_0x18_00724840();
	virtual void vfn_0x1c_00724840();
	virtual void vfn_0x20_00724840();
	virtual void vfn_0x24_00724840();
	virtual void vfn_0x28_00724840();
	virtual void vfn_0x2c_00724840();
	virtual void vfn_0x30_00724840();
	virtual void vfn_0x34_00724840();
	virtual void vfn_0x38_00724840();
	virtual void vfn_0x3c_00724840();
	virtual void vfn_0x40_00724840();
	virtual void vfn_0x44_00724840();
	virtual void vfn_0x48_00724840();
	virtual void vfn_0x4c_00724840();
	virtual void vfn_0x50_00724840();
	virtual void vfn_0x54_00724840();
	virtual void vfn_0x58_00724840();
	virtual void vfn_0x5c_00724840();
	virtual tDepthMap_00724840 *GetDepthMap();   // +0x60
};
class cIWaterDepth_00724840
{
public:
	virtual void vfn_0x00_00724840();
	virtual void vfn_0x04_00724840();
	virtual void vfn_0x08_00724840();
	virtual void vfn_0x0c_00724840();
	virtual void vfn_0x10_00724840();
	virtual void vfn_0x14_00724840();
	virtual float GetDepth(int x, int z);   // +0x18
	virtual void vfn_0x1c_00724840();
	virtual bool IsWater(int x, int z, int, int);   // +0x20
};
class cISC4City_00724840
{
public:
	virtual void vfn_0x00_00724840();
	virtual void vfn_0x04_00724840();
	virtual void vfn_0x08_00724840();
	virtual void vfn_0x0c_00724840();
	virtual void vfn_0x10_00724840();
	virtual void vfn_0x14_00724840();
	virtual void vfn_0x18_00724840();
	virtual void vfn_0x1c_00724840();
	virtual void vfn_0x20_00724840();
	virtual void vfn_0x24_00724840();
	virtual void vfn_0x28_00724840();
	virtual void vfn_0x2c_00724840();
	virtual void vfn_0x30_00724840();
	virtual void vfn_0x34_00724840();
	virtual void vfn_0x38_00724840();
	virtual void vfn_0x3c_00724840();
	virtual void vfn_0x40_00724840();
	virtual void vfn_0x44_00724840();
	virtual void vfn_0x48_00724840();
	virtual void vfn_0x4c_00724840();
	virtual void vfn_0x50_00724840();
	virtual void vfn_0x54_00724840();
	virtual void vfn_0x58_00724840();
	virtual void vfn_0x5c_00724840();
	virtual void vfn_0x60_00724840();
	virtual void vfn_0x64_00724840();
	virtual void vfn_0x68_00724840();
	virtual void vfn_0x6c_00724840();
	virtual void vfn_0x70_00724840();
	virtual void vfn_0x74_00724840();
	virtual void vfn_0x78_00724840();
	virtual void vfn_0x7c_00724840();
	virtual void vfn_0x80_00724840();
	virtual void vfn_0x84_00724840();
	virtual void vfn_0x88_00724840();
	virtual void vfn_0x8c_00724840();
	virtual void vfn_0x90_00724840();
	virtual void vfn_0x94_00724840();
	virtual void vfn_0x98_00724840();
	virtual void vfn_0x9c_00724840();
	virtual void vfn_0xa0_00724840();
	virtual void vfn_0xa4_00724840();
	virtual void vfn_0xa8_00724840();
	virtual void vfn_0xac_00724840();
	virtual void vfn_0xb0_00724840();
	virtual void vfn_0xb4_00724840();
	virtual void vfn_0xb8_00724840();
	virtual void vfn_0xbc_00724840();
	virtual void vfn_0xc0_00724840();
	virtual void vfn_0xc4_00724840();
	virtual void vfn_0xc8_00724840();
	virtual void vfn_0xcc_00724840();
	virtual void vfn_0xd0_00724840();
	virtual void vfn_0xd4_00724840();
	virtual void vfn_0xd8_00724840();
	virtual void vfn_0xdc_00724840();
	virtual void vfn_0xe0_00724840();
	virtual void vfn_0xe4_00724840();
	virtual void vfn_0xe8_00724840();
	virtual void vfn_0xec_00724840();
	virtual void vfn_0xf0_00724840();
	virtual void vfn_0xf4_00724840();
	virtual void vfn_0xf8_00724840();
	virtual void vfn_0xfc_00724840();
	virtual void vfn_0x100_00724840();
	virtual void vfn_0x104_00724840();
	virtual void vfn_0x108_00724840();
	virtual void vfn_0x10c_00724840();
	virtual void vfn_0x110_00724840();
	virtual void vfn_0x114_00724840();
	virtual void vfn_0x118_00724840();
	virtual void vfn_0x11c_00724840();
	virtual void vfn_0x120_00724840();
	virtual void vfn_0x124_00724840();
	virtual void vfn_0x128_00724840();
	virtual void vfn_0x12c_00724840();
	virtual void vfn_0x130_00724840();
	virtual void vfn_0x134_00724840();
	virtual void vfn_0x138_00724840();
	virtual void vfn_0x13c_00724840();
	virtual void vfn_0x140_00724840();
	virtual void vfn_0x144_00724840();
	virtual void vfn_0x148_00724840();
	virtual void vfn_0x14c_00724840();
	virtual void vfn_0x150_00724840();
	virtual void vfn_0x154_00724840();
	virtual void vfn_0x158_00724840();
	virtual void vfn_0x15c_00724840();
	virtual void vfn_0x160_00724840();
	virtual void vfn_0x164_00724840();
	virtual void vfn_0x168_00724840();
	virtual void vfn_0x16c_00724840();
	virtual void vfn_0x170_00724840();
	virtual int CellCountX();   // +0x174
};
extern cISC4City_00724840 *DAT_00b43cec_00724840;
extern cIWaterDepth_00724840 *DAT_00b43cf0_00724840;
extern const float DAT_00ab34f0_00724840;
inline int RoundUp_00724840(float value)
{
	float shifted = (0.5f + value) + 12582912.0f;
	int rounded = reinterpret_cast<int &>(shifted) - 0x4b400000;
	if (value == static_cast<float>(rounded - 1))
		rounded--;
	return rounded;
}
// codegen-only: __forceinline, plain inline stays a call
__forceinline int DepthToByte_00724840(float depth)
{
	if (depth > 0.0f)
		return static_cast<unsigned char>(RoundUp_00724840(std::min(depth, DAT_00ab34f0_00724840) * 5.0f));
	return 0;
}
class cSC4WaterPathFinder_00724840   // as in the integrated 0x007249D0
{
public:
	void RebuildDirtyCells();

	char pad_0x0000[0x3044];
	cIWaterMeshOwner_00724840 *field_0x3044;
	tCellRect_00724840 dirtyCells;   // +0x3048
	bool dirty;
};
#pragma code_seg(".text$00724840")
// Stores the water depth of every cell in the dirty area as a byte.
void cSC4WaterPathFinder_00724840::RebuildDirtyCells()
{
	cIWaterDepth_00724840 *water = DAT_00b43cf0_00724840;
	tDepthMap_00724840 *depthMap = field_0x3044->GetDepthMap();
	DAT_00b43cec_00724840->CellCountX();
	cCellIterator_00724840 cell;
	cell.SetBounds(dirtyCells.left, dirtyCells.top, dirtyCells.right, dirtyCells.bottom);
	cell.SetPosition(dirtyCells.left, dirtyCells.top);
	while (cell.GetNext())
	{
		if (water->IsWater(cell.x, cell.z, 0, 0))
			(*depthMap)[cell.x][cell.z] = DepthToByte_00724840(water->GetDepth(cell.x, cell.z));
		else
			(*depthMap)[cell.x][cell.z] = 0;
	}
	dirty = false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
