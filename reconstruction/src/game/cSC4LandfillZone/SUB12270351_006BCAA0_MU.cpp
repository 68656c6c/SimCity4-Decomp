#include <vector>
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4PropManager.h"
#include "cISC4Occupant.h"
#include "SC4CellRegion.h"

struct tCell_006BCAA0
{
	tCell_006BCAA0() {}
	tCell_006BCAA0(const tCell_006BCAA0 &src) : x(src.x), z(src.z) {}
	int x, z;
};
class cGarbageHeap_006BCAA0   // Read is 0x006BA2A0
{
public:
	cGarbageHeap_006BCAA0() : isValid_006BCAA0(true), field_0x0d_006BCAA0(false), field_0x10_006BCAA0(0), field_0x14_006BCAA0(0), field_0x18_006BCAA0(0) {}
	virtual ~cGarbageHeap_006BCAA0() {}   // vtable 0x00AB15DC

	tCell_006BCAA0 cell;
	bool isValid_006BCAA0, field_0x0d_006BCAA0;
	int field_0x10_006BCAA0, field_0x14_006BCAA0, field_0x18_006BCAA0;
	int field_0x1c;
};
class cISC4ZoneManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20_006BCAA0(); virtual void vfn_0x24_006BCAA0(); virtual void vfn_0x28_006BCAA0();
	virtual bool PlaceZone(const SC4CellRegion<int32_t> &region, int a, int b, int c, int d, int e, int f, int g, int h, int i);   // +0x2c
};

class cSC4LandfillZone_006BCAA0
{
public:
	void RemoveCell(int x, int z, bool demolish, bool removeOccupants);
	void FUN_006ba120_006BCAA0(int x, int z);
	void FUN_006bc930_006BCAA0(int x, int z);
	void LevelRect_006BCAA0(const SC4Rect<int32_t> &cells, float height, bool immediate);   // 0x006BA6B0
	void InvalidateSurroundingHeaps_006BCAA0(int x, int z);                        // 0x006BA5C0

	char pad_0x00[0x0c];
	SC4CellRegion<int32_t> *mRegion;              // +0x0c
	int mHeapCount;                       // +0x10
	int mDepth, mWidth;                   // +0x14
	std::vector<cGarbageHeap_006BCAA0> mHeaps;     // +0x1c
	char pad_0x28[8];
	bool mChanged;                        // +0x30
	char pad_0x31[7];
	float mLevel;                         // +0x38
	char pad_0x3c[8];
	cRZAutoRefCount<cISC4Occupant> mZot;       // +0x44
	char pad_0x48[0x14];
	cISC4City *mCity;                     // +0x5c
};

#pragma code_seg(".text$006BCAA0")
void cSC4LandfillZone_006BCAA0::RemoveCell(int x, int z, bool demolish, bool removeOccupants)
{
	if (mZot)
	{
		if (mCity)
		{
			cISC4PropManager *manager = mCity->GetPropManager();
			if (manager)
				manager->RemovePropA(mZot);
		}
		mZot = 0;
	}
	if (removeOccupants)
	{
		FUN_006ba120_006BCAA0(x, z);
		FUN_006bc930_006BCAA0(x, z);
	}
	mRegion->SetCell(x, z, false);
	InvalidateSurroundingHeaps_006BCAA0(x, z);
	if (demolish)
	{
		mCity->GetZoneManager()->PlaceZone(SC4CellRegion<int32_t>(SC4Rect<int32_t>(x, z, x, z), true), 0, 1, 1, 0, 1, 0, 0, 0, 0);
	}
	mChanged = true;
}
#pragma code_seg()
