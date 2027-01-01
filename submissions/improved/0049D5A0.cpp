// flags: o2
// cSC4ObliterateCity: removes the lone occupants, a growing number of cells per call, and starts the smoke at the end.
#include <math.h>
typedef unsigned int uint32_t;
typedef unsigned int size_t;

struct cS3DVector2
{
	cS3DVector2() : x(0), y(0) {}
	float x, y;
};

struct tCellRect
{
	int left, top, right, bottom;
	tCellRect() {}
	tCellRect(int left_, int top_, int right_, int bottom_) : left(left_), top(top_), right(right_), bottom(bottom_) {}
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};
void operator delete[](void *memory);   // 0x005E5620

// One bit per cell, a column of 32-bit words for each x.
class cRZCellMapBool
{
public:
	cRZCellMapBool(uint32_t width, uint32_t height, const bool &fill);   // 0x004422A0
	virtual ~cRZCellMapBool() { DestroyData(); }
	void DestroyData()
	{
		if (mColumns)
		{
			for (uint32_t x = 0; x < mWidth; x++)
				delete[] mColumns[x];
			delete[] mColumns;
		}
	}
private:
	uint32_t mWidth, mHeight, mWordsPerColumn;
	uint32_t **mColumns;
};
class cSC4CellRegion
{
public:
	cSC4CellRegion(const tCellRect &bounds, bool fill) : mBounds(bounds), mCells(bounds.Width(), bounds.Height(), fill) {}
private:
	tCellRect mBounds;
	cRZCellMapBool mCells;
};

class cISC4DemolitionService
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void DemolishRegion(bool execute, const cSC4CellRegion &region, int, int flags, int, int cursor, int, int, int, int, int);   // +0x18
};
class RandomIterator
{
public:
	bool GetNext(int *x, int *z);   // 0x0049CB10
private:
	char pad_0x00[0x30];
};
class cResponseCurve
{
public:
	float GetOutputValue(float input);   // 0x005F4250
};
extern cResponseCurve gRemovalCurve;      // 0x00B21740
extern float gRemovalTime;                // 0x00B21734
extern int gRemovalCellSize;              // 0x00B09530
void CreateDemolitionEffect(const char *name, const cS3DVector2 &position, int, int, uint32_t *effect);   // 0x0049CC60

// HasOccupants and its types follow the integrated 0x0049D0E0 (GM229_0049D0E0_M.cpp)
class cIGZCOM
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual int GetClassObject(uint32_t classID, uint32_t interfaceID, void *object);   // +0x14
};
class cIGZAllocator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual void *Allocate(int size);                                                   // +0x0c
	virtual void Free(void *memory);
};
struct cAllocatorHolder { cIGZAllocator *object; void Release(); };                     // 0x00411870
cIGZCOM *RZGetFramework();                                                              // 0x008793EC
extern cIGZAllocator *gListAllocator;                                                   // 0x00B207E4
struct tOccupantNode { tOccupantNode *next, *previous; };
struct tOccupantList { tOccupantNode *head; void Destroy(); };                          // 0x00413FE0
struct tCell { int x, z; };
#define SLOT(n) virtual void vfn_0x##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
class cISC4OccupantManager
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4) SLOT4(5) SLOT4(6) SLOT4(7) SLOT4(8) SLOT4(9)
	virtual void GetOccupants(tOccupantList *list, tCell *first, tCell *last, int filter, int);   // +0xa0
	SLOT(a4) SLOT(a8) SLOT(ac) SLOT4(b)
	virtual void vfn_0xc0(tOccupantList *list);
};
class cSC4ObliterateCity
{
public:
	void DoIsolatedRemoval();
private:
	bool HasOccupants(const tCellRect &cells);   // 0x0049D0E0
	void StartSmoke();                           // 0x0049CD90

	char pad_0x00[0x2c];
	int mOccupantFilter;                         // +0x2c, name inferred
	cISC4OccupantManager *mOccupantManager;      // +0x30
	char pad_0x34[4];
	cISC4DemolitionService *mService;            // +0x38
	int mLastCellX, mLastCellZ;                  // +0x3c
	char pad_0x44[4];
	RandomIterator mIterator;                    // +0x48
	uint32_t mElapsedTime;                       // +0x78
	char pad_0x7c[0x90 - 0x7c];
	int mRemovedCount;                           // +0x90
	char pad_0x94[8];
	int mCellCount;                              // +0x9c
	int mSkippedEffects;                         // +0xa0
};

#pragma code_seg(".text$0049D0E0")
// The visible body lets cl keep the rectangle in registers over the call in DoIsolatedRemoval, as the original does.
bool cSC4ObliterateCity::HasOccupants(const tCellRect &cells)
{
	tOccupantList occupants;
	occupants.head = 0;
	if (gListAllocator == 0)
	{
		cAllocatorHolder allocator;
		allocator.object = gListAllocator;
		cIGZCOM *framework = RZGetFramework();
		if (framework != 0)
			framework->GetClassObject(0x3ae4bea3, 0x3ae4beab, &allocator);
		gListAllocator = allocator.object;
		allocator.Release();
	}
	tOccupantNode *head = (tOccupantNode *)gListAllocator->Allocate(12);
	head->next = head;
	head->previous = head;
	occupants.head = head;
	tCell first, last;
	first.x = cells.left;
	first.z = cells.top;
	last.x = cells.right;
	last.z = cells.bottom;
	mOccupantManager->GetOccupants(&occupants, &first, &last, mOccupantFilter, 1);
	bool empty = occupants.head->next == occupants.head;
	mOccupantManager->vfn_0xc0(&occupants);
	occupants.Destroy();
	if (empty)
		return false;
	return true;
}
#pragma code_seg()


#pragma code_seg(".text$0049D5A0")
void cSC4ObliterateCity::DoIsolatedRemoval()
{
	bool done = false;
	cS3DVector2 position;
	float time = mElapsedTime * 1e-06f;
	if (!(time >= gRemovalTime))
	{
		float value = gRemovalCurve.GetOutputValue(time);
		int target = (int)floor(value + 0.5);   // the original rounds in place (fld, fistp), halves to the even number
		target = target - mRemovedCount;
		if (target > 0)
			mRemovedCount += target;
		for (int i = 0; i < target & !done; i++)
		{
			int x, z;
			uint32_t effect;
			if (mIterator.GetNext(&x, &z))
			{
				tCellRect cells;
				cells.left = gRemovalCellSize * x;
				cells.top = gRemovalCellSize * z;
				cells.right = gRemovalCellSize + cells.left - 1;
				cells.bottom = gRemovalCellSize + cells.top - 1;
				if (cells.right > mLastCellX)
					cells.right = mLastCellX;
				if (cells.bottom > mLastCellZ)
					cells.bottom = mLastCellZ;
				bool showEffect = mCellCount == 0 || mSkippedEffects >= 6 || HasOccupants(cells);
				if (showEffect)
				{
					mSkippedEffects = 0;
					position.x = (cells.right + cells.left) * 16 / 2;
					position.y = (cells.bottom + cells.top) * 16 / 2;
					CreateDemolitionEffect("sparkles_on_demolish", position, 0, 0, &effect);
				}
				else
					mSkippedEffects++;
				mService->DemolishRegion(true, cSC4CellRegion(cells, true), 0, 0x2000, 0, mOccupantFilter, 0, 0, 0, 0, 0);
				mCellCount++;
			}
			else
				done = true;
		}
		if (!done)
			return;
	}
	StartSmoke();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// needs-merge-with: src/game/_unsorted/GM229_0049D0E0_M.cpp
// submitted: 68656c6c; model claude-opus-5-6
// improves: 0049D5A0
// needs-merge-with: src/game/_unsorted/GM229_0049D0E0_M.cpp
