#include <hash_map>
typedef unsigned int uint32_t;

struct tCellRect_004B04F0
{
	int left, top, right, bottom;
	void Inflate(int amount)
	{
		left -= amount;
		top -= amount;
		right += amount;
		bottom += amount;
	}
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
};
struct tWorldRect_004B04F0
{
	float left, top, right, bottom;
};
// arguments by const reference as in the matched 0x00500680
inline int Clamp_004B04F0(const int &value, const int &low, const int &high) { return value < low ? low : value > high ? high : value; }

class cISC4City_004B04F0
{
public:
	virtual void vfn_0x00_004B04F0(); virtual void vfn_0x04_004B04F0(); virtual void vfn_0x08_004B04F0(); virtual void vfn_0x0c_004B04F0();
	virtual void vfn_0x10_004B04F0(); virtual void vfn_0x14_004B04F0(); virtual void vfn_0x18_004B04F0(); virtual void vfn_0x1c_004B04F0();
	virtual void vfn_0x20_004B04F0(); virtual void vfn_0x24_004B04F0(); virtual void vfn_0x28_004B04F0(); virtual void vfn_0x2c_004B04F0();
	virtual void vfn_0x30_004B04F0(); virtual void vfn_0x34_004B04F0(); virtual void vfn_0x38_004B04F0(); virtual void vfn_0x3c_004B04F0();
	virtual void vfn_0x40_004B04F0(); virtual void vfn_0x44_004B04F0(); virtual void vfn_0x48_004B04F0(); virtual void vfn_0x4c_004B04F0();
	virtual void vfn_0x50_004B04F0(); virtual void vfn_0x54_004B04F0(); virtual void vfn_0x58_004B04F0(); virtual void vfn_0x5c_004B04F0();
	virtual void vfn_0x60_004B04F0(); virtual void vfn_0x64_004B04F0(); virtual void vfn_0x68_004B04F0(); virtual void vfn_0x6c_004B04F0();
	virtual void vfn_0x70_004B04F0(); virtual void vfn_0x74_004B04F0(); virtual void vfn_0x78_004B04F0(); virtual void vfn_0x7c_004B04F0();
	virtual void vfn_0x80_004B04F0(); virtual void vfn_0x84_004B04F0(); virtual void vfn_0x88_004B04F0(); virtual void vfn_0x8c_004B04F0();
	virtual void vfn_0x90_004B04F0(); virtual void vfn_0x94_004B04F0(); virtual void vfn_0x98_004B04F0(); virtual void vfn_0x9c_004B04F0();
	virtual void vfn_0xa0_004B04F0(); virtual void vfn_0xa4_004B04F0(); virtual void vfn_0xa8_004B04F0(); virtual void vfn_0xac_004B04F0();
	virtual void vfn_0xb0_004B04F0(); virtual void vfn_0xb4_004B04F0(); virtual void vfn_0xb8_004B04F0(); virtual void vfn_0xbc_004B04F0();
	virtual void vfn_0xc0_004B04F0(); virtual void vfn_0xc4_004B04F0(); virtual void vfn_0xc8_004B04F0(); virtual void vfn_0xcc_004B04F0();
	virtual void vfn_0xd0_004B04F0(); virtual void vfn_0xd4_004B04F0(); virtual void vfn_0xd8_004B04F0(); virtual void vfn_0xdc_004B04F0();
	virtual void vfn_0xe0_004B04F0(); virtual void vfn_0xe4_004B04F0(); virtual void vfn_0xe8_004B04F0(); virtual void vfn_0xec_004B04F0();
	virtual void vfn_0xf0_004B04F0(); virtual void vfn_0xf4_004B04F0(); virtual void vfn_0xf8_004B04F0(); virtual void vfn_0xfc_004B04F0();
	virtual void vfn_0x100_004B04F0(); virtual void vfn_0x104_004B04F0(); virtual void vfn_0x108_004B04F0(); virtual void vfn_0x10c_004B04F0();
	virtual void vfn_0x110_004B04F0(); virtual void vfn_0x114_004B04F0(); virtual void vfn_0x118_004B04F0(); virtual void vfn_0x11c_004B04F0();
	virtual void vfn_0x120_004B04F0(); virtual void vfn_0x124_004B04F0(); virtual void vfn_0x128_004B04F0(); virtual void vfn_0x12c_004B04F0();
	virtual void vfn_0x130_004B04F0(); virtual void vfn_0x134_004B04F0(); virtual void vfn_0x138_004B04F0(); virtual void vfn_0x13c_004B04F0();
	virtual void vfn_0x140_004B04F0(); virtual void vfn_0x144_004B04F0(); virtual void vfn_0x148_004B04F0(); virtual void vfn_0x14c_004B04F0();
	virtual void vfn_0x150_004B04F0(); virtual void vfn_0x154_004B04F0(); virtual void vfn_0x158_004B04F0(); virtual void vfn_0x15c_004B04F0();
	virtual void vfn_0x160_004B04F0(); virtual void vfn_0x164_004B04F0(); virtual void vfn_0x168_004B04F0(); virtual void vfn_0x16c_004B04F0();
	virtual void vfn_0x170_004B04F0(); virtual void vfn_0x174_004B04F0(); virtual void vfn_0x178_004B04F0();
	virtual void PositionToCell(float x, float z, int *cellX, int *cellZ);   // +0x17c
};
extern cISC4City_004B04F0 *DAT_00b43cec_004B04F0;
// inferred accessor: with a plain read of the global the reloads around both calls come out in another order
inline cISC4City_004B04F0 *GetCity_004B04F0() { return DAT_00b43cec_004B04F0; }
struct cSC4View_004B04F0
{
	char pad_0x00[0x3ec];
	tWorldRect_004B04F0 visibleArea;   // 0x3ec
	tWorldRect_004B04F0 GetVisibleArea() const { return visibleArea; }
};
struct cTileInfo_004B04F0
{
	uint32_t key;
	char pad_0x04[0x50];
	cTileInfo_004B04F0 *next;   // 0x54
};
struct tTrafficInfo_004B04F0 { int field_0x00; };
typedef std::hash_map<uint32_t, tTrafficInfo_004B04F0> tTrafficMap_004B04F0;

class cSC4TrafficNetworkMap_004B04F0
{
public:
	virtual void vfn_0x00_004B04F0(); virtual void vfn_0x04_004B04F0(); virtual void vfn_0x08_004B04F0(); virtual void vfn_0x0c_004B04F0();
	virtual void vfn_0x10_004B04F0(); virtual void vfn_0x14_004B04F0(); virtual void vfn_0x18_004B04F0(); virtual void vfn_0x1c_004B04F0();
	virtual void vfn_0x20_004B04F0(); virtual void vfn_0x24_004B04F0(); virtual void vfn_0x28_004B04F0(); virtual void vfn_0x2c_004B04F0();
	virtual void vfn_0x30_004B04F0();
	virtual cTileInfo_004B04F0 *GetTileInfoAtCell_004B04F0(int x, int z);   // +0x34
	bool HandleViewChanged();

private:
	void UpdateEntry_004B04F0(uint32_t key, tTrafficMap_004B04F0::iterator entry);   // 0x4AFC20

	char pad_0x04[0x18];
	int cellCountX, cellCountZ;   // 0x1c, 0x20
	char pad_0x24[4];
	tTrafficMap_004B04F0 entries;          // 0x28
	char pad_0x3c[0x60 - 0x3c];
	tCellRect_004B04F0 visibleCells;       // 0x60
	char pad_0x70[0xa44 - 0x70];
	cSC4View_004B04F0 *view;               // 0xa44
};
#pragma code_seg(".text$004B04F0")
// Updates the network entries of the cells that came into view since the last call.
bool cSC4TrafficNetworkMap_004B04F0::HandleViewChanged()
{
	tCellRect_004B04F0 previous = visibleCells;
	tWorldRect_004B04F0 area = view->GetVisibleArea();
	int x, z;
	GetCity_004B04F0()->PositionToCell(area.left, area.top, &x, &z);
	visibleCells.left = x;
	visibleCells.top = z;
	GetCity_004B04F0()->PositionToCell(area.right, area.bottom, &x, &z);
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
				for (cTileInfo_004B04F0 *entry = GetTileInfoAtCell_004B04F0(x, z); entry; entry = entry->next)
				{
					uint32_t key = entry->key;
					if (key)
					{
						tTrafficMap_004B04F0::iterator it;
						if ((it = entries.find(key)) != entries.end())
							UpdateEntry_004B04F0(key, it);
					}
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
