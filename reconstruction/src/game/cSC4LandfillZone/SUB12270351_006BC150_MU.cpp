// Enlarges the landfill zone by a region: a new region covers both, the garbage heaps are created again for the new size
// and the old ones are copied back.
#include <vector>
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4PropManager.h"
#include "SC4CellRegion.h"

struct tCell_006BC150
{
	tCell_006BC150() {}
	tCell_006BC150(const tCell_006BC150 &src) : x(src.x), z(src.z) {}
	int x, z;
};
class cGarbageHeap_006BC150   // Read is 0x006BA2A0
{
public:
	cGarbageHeap_006BC150() : isValid_006BC150(true), field_0x0d_006BC150(false), field_0x10_006BC150(0), field_0x14_006BC150(0), field_0x18_006BC150(0) {}
	virtual ~cGarbageHeap_006BC150() {}   // vtable 0x00AB15DC

	tCell_006BC150 cell;
	bool isValid_006BC150, field_0x0d_006BC150;
	int field_0x10_006BC150, field_0x14_006BC150, field_0x18_006BC150;
	int field_0x1c;
};

class cSC4LandfillZone_006BC150
{
public:
	void AddRegionToZone(SC4CellRegion<int32_t> *region);
	void LevelRect_006BC150(const SC4Rect<int32_t> &cells, float height, bool immediate);   // 0x006BA6B0
	void InvalidateSurroundingHeaps_006BC150(int x, int z);                        // 0x006BA5C0

	char pad_0x00[0x0c];
	SC4CellRegion<int32_t> *mRegion;              // +0x0c
	int mHeapCount;                       // +0x10
	int mDepth, mWidth;                   // +0x14
	std::vector<cGarbageHeap_006BC150> mHeaps;     // +0x1c
	char pad_0x28[8];
	bool mChanged;                        // +0x30
	char pad_0x31[7];
	float mLevel;                         // +0x38
	char pad_0x3c[8];
	cRZAutoRefCount<cISC4Occupant> mZot;       // +0x44
	char pad_0x48[0x14];
	cISC4City *mCity;                     // +0x5c
};

#pragma code_seg(".text$006BC150")
void cSC4LandfillZone_006BC150::AddRegionToZone(SC4CellRegion<int32_t> *region)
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

	uint32_t oldHeapCount = mHeapCount;
	std::vector<cGarbageHeap_006BC150> oldHeaps_006BC150(mHeaps);
	SC4CellRegion<int32_t> *newRegion;
	{
		SC4Rect<int32_t> bounds;
		bounds.left = mRegion->mBounds.left < region->mBounds.left ? mRegion->mBounds.left : region->mBounds.left;
		bounds.top = mRegion->mBounds.top < region->mBounds.top ? mRegion->mBounds.top : region->mBounds.top;
		bounds.right = mRegion->mBounds.right > region->mBounds.right ? mRegion->mBounds.right : region->mBounds.right;
		bounds.bottom = mRegion->mBounds.bottom > region->mBounds.bottom ? mRegion->mBounds.bottom : region->mBounds.bottom;
		newRegion = new SC4CellRegion<int32_t>(bounds, false);
	}
	for (int x = mRegion->mBounds.left; x <= mRegion->mBounds.right; ++x)
	{
		for (int z = mRegion->mBounds.top; z <= mRegion->mBounds.bottom; ++z)
		{
			if (mRegion->Contains(x, z))
				newRegion->SetCell(x, z, true);
		}
	}
	for (int x = region->mBounds.left; x <= region->mBounds.right; ++x)
	{
		for (int z = region->mBounds.top; z <= region->mBounds.bottom; ++z)
		{
			if (region->Contains(x, z))
			{
				newRegion->SetCell(x, z, true);
				LevelRect_006BC150(SC4Rect<int32_t>(x, z, x + 1, z + 1), mLevel, false);
			}
		}
	}
	delete mRegion;
	mRegion = newRegion;

	mWidth = mRegion->mBounds.right - mRegion->mBounds.left;
	mDepth = mRegion->mBounds.bottom - mRegion->mBounds.top;
	mHeapCount = mWidth * mDepth;
	mHeaps.clear();
	{
		cGarbageHeap_006BC150 heap;
		for (int z = 0; z < mDepth; ++z)
		{
			for (int x = 0; x < mWidth; ++x)
			{
				heap.field_0x1c = z;
				heap.cell.x = x;
				heap.cell.z = z;
				mHeaps.push_back(heap);
			}
		}
	}
	for (uint32_t i = 0; i < oldHeapCount; ++i)
		mHeaps[oldHeaps_006BC150[i].cell.z * mWidth + oldHeaps_006BC150[i].cell.x] = oldHeaps_006BC150[i];

	for (int x = mRegion->mBounds.left; x <= mRegion->mBounds.right; ++x)
	{
		for (int z = mRegion->mBounds.top; z <= mRegion->mBounds.bottom; ++z)
		{
			if (!mRegion->Contains(x, z))
				InvalidateSurroundingHeaps_006BC150(x, z);
		}
	}
	mChanged = true;
}
#pragma code_seg()
// @place 006BA220 ??$__copy@PAVcGarbageHeap_006BC150@@PAV1@H@_STL@@YAPAVcGarbageHeap_006BC150@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
