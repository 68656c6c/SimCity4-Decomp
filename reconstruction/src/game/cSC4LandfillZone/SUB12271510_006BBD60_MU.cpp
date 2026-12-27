// Constructor of the landfill zone: a copy of the region and one garbage heap for each of its cells.
// Classes as in the matched 006BC150 (AddRegionToZone).
#include <vector>
#include "cRZAutoRefCount.h"
typedef unsigned int uint32_t;
struct cRZRect
{
	int left, top, right, bottom;
};
void *GameNew_006BBD60(uint32_t size);   // 0x005E55E0
void GameDelete_006BBD60(void *p);       // 0x005E5620
// one bit for each cell
class cRZCellMapBool_006BBD60
{
public:
	virtual ~cRZCellMapBool_006BBD60();                       // vtable 0x00A86364

	uint32_t mWidth_006BBD60, mHeight, mWordsPerColumn;
	uint32_t **mColumns;
};
class cSC4CellRegion_006BBD60
{
public:
	cSC4CellRegion_006BBD60(const cSC4CellRegion_006BBD60 &other);   // 0x006BB570
	void *operator new(size_t size) { return GameNew_006BBD60(size); }
	void operator delete(void *p) { GameDelete_006BBD60(p); }

	cRZRect mBounds;
	cRZCellMapBool_006BBD60 mCells;   // +0x10
};
struct tCell_006BBD60
{
	tCell_006BBD60() {}
	tCell_006BBD60(int x_, int z_) : x(x_), z(z_) {}
	tCell_006BBD60(const tCell_006BBD60 &src) : x(src.x), z(src.z) {}
	int x, z;
};
class cGarbageHeap_006BBD60   // Read is 0x006BA2A0
{
public:
	cGarbageHeap_006BBD60() : isValid_006BBD60(true), field_0x0d_006BBD60(false), field_0x10_006BBD60(0), field_0x14_006BBD60(0), field_0x18_006BBD60(0) {}
	virtual ~cGarbageHeap_006BBD60() {}   // vtable 0x00AB15DC

	tCell_006BBD60 cell;
	bool isValid_006BBD60, field_0x0d_006BBD60;
	int field_0x10_006BBD60, field_0x14_006BBD60, field_0x18_006BBD60;
	int field_0x1c;
};
class cIGZUnknown;
class cISC4Zot_006BBD60
{
public:
	virtual void vfn_0x00_006BBD60();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cISC4City_006BBD60;

class cSC4LandfillZone_006BBD60
{
public:
	cSC4LandfillZone_006BBD60(const cSC4CellRegion_006BBD60 &region);
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool vfn_0x0c_006BBD60(int);
	virtual ~cSC4LandfillZone_006BBD60();

	int mRefCount_006BBD60;                        // +0x04
	bool field_0x08_006BBD60;
	cSC4CellRegion_006BBD60 *mRegion_006BBD60;              // +0x0c
	int mHeapCount_006BBD60;                       // +0x10
	int mDepth_006BBD60, mWidth_006BBD60;                   // +0x14
	std::vector<cGarbageHeap_006BBD60> mHeaps;     // +0x1c
	bool field_0x28_006BBD60, field_0x29_006BBD60;
	int field_0x2c_006BBD60;
	bool mChanged_006BBD60;                        // +0x30
	int field_0x34_006BBD60;
	float mLevel_006BBD60;                         // +0x38
	tCell_006BBD60 mFirstCell_006BBD60;                     // +0x3c, filled by 0x006BAC50 (see 006BB1D0)
	cRZAutoRefCount<cISC4Zot_006BBD60> mZot;       // +0x44
	cIGZUnknown *field_0x48_006BBD60, *field_0x4c_006BBD60, *field_0x50_006BBD60, *field_0x54_006BBD60, *field_0x58_006BBD60;
	cISC4City_006BBD60 *mCity_006BBD60;                     // +0x5c
	cIGZUnknown *field_0x60_006BBD60, *field_0x64_006BBD60, *field_0x68_006BBD60, *field_0x6c_006BBD60;   // released by 0x006BB750
};

#pragma code_seg(".text$006BBD60")
cSC4LandfillZone_006BBD60::cSC4LandfillZone_006BBD60(const cSC4CellRegion_006BBD60 &region)
	: mRefCount_006BBD60(0), field_0x08_006BBD60(false), mRegion_006BBD60(0), mHeapCount_006BBD60(0), mDepth_006BBD60(0), mWidth_006BBD60(0),
	  field_0x28_006BBD60(false), field_0x29_006BBD60(false), field_0x2c_006BBD60(0), mChanged_006BBD60(true), field_0x34_006BBD60(0), mLevel_006BBD60(0.0f), mFirstCell_006BBD60(0, 0),
	  field_0x48_006BBD60(0), field_0x4c_006BBD60(0), field_0x50_006BBD60(0), field_0x54_006BBD60(0), field_0x58_006BBD60(0), mCity_006BBD60(0),
	  field_0x60_006BBD60(0), field_0x64_006BBD60(0), field_0x68_006BBD60(0), field_0x6c_006BBD60(0)
{
	mRegion_006BBD60 = new cSC4CellRegion_006BBD60(region);
	mWidth_006BBD60 = mRegion_006BBD60->mBounds.right - mRegion_006BBD60->mBounds.left;
	mDepth_006BBD60 = mRegion_006BBD60->mBounds.bottom - mRegion_006BBD60->mBounds.top;
	mHeapCount_006BBD60 = mWidth_006BBD60 * mDepth_006BBD60;
	mHeaps.clear();
	if (mHeapCount_006BBD60 > 0)
	{
		cGarbageHeap_006BBD60 heap;
		for (int z = 0; z < mDepth_006BBD60; ++z)
		{
			for (int x = 0; x < mWidth_006BBD60; ++x)
			{
				heap.field_0x1c = z;
				heap.cell.x = x;
				heap.cell.z = z;
				mHeaps.push_back(heap);
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
