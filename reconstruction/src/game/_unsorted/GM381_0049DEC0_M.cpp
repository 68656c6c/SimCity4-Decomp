#include <stddef.h>
#include <list>
#include <vector>
#include <deque>
#include <new>
#include "cRZCriticalSection.h"
#include "cIGZAllocatorService.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantFilter.h"
#include "cGZAllocatorServiceSTLAllocator.h"

struct cAllocatorHolder { cIGZAllocatorService *p; ~cAllocatorHolder(); };   // 0x411870


struct cTilePoint { int x, z; };
// scoped lock on a critical section
class cRZCriticalSectionLock
{
public:
	cRZCriticalSectionLock(cRZCriticalSection *section_) : locked(true), section(section_) { section->Lock(); }
	~cRZCriticalSectionLock() { if (locked) section->Unlock(); }
private:
	bool locked;                                          // the binary reserves 4 bytes in front of the pointer
	cRZCriticalSection *section;
};

// a cell lists its occupants; bit 0 is set when the occupant can only be met in this cell
typedef std::list<uint32_t> OccupantCell;
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList;

// occupants already met during a walk over several cells
class cVisitedOccupants
{
public:
	struct Entry { Entry *next; uint32_t key; };

	bool Insert(cISC4Occupant *occupant);                 // 0x004A03B0
	void Clear()
	{
		bucketCount = 0;
		size = 0;
		keys.clear();
		freeEntry = entries.end();
	}
private:
	uint32_t bucketCount;                                 // +0x00
	uint32_t size;                                        // +0x04
	std::vector<uint32_t> keys;                           // +0x08
	std::vector<Entry *> buckets;                         // +0x14
	std::deque<Entry> entries;                            // +0x20
	std::deque<Entry>::iterator freeEntry;                // +0x48
};

class cSC4OccupantManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void PositionToWorldCell(float x, float z, int *cellX, int *cellZ);   // +0x3c
	void ClampCell(int *x, int *z);                      // 0x0049DEC0
	bool GetOccupantsInTiles(OccupantList &occupants, const cTilePoint *minimum, const cTilePoint *maximum,
		cISC4OccupantFilter *filter, uint32_t maxCount);
private:
	char pad_0x04[8];
	bool mInitialized;                                    // +0x0c
	char pad_0x0d[7];
	cRZCriticalSection mLock;                             // +0x14
	float mCityWidth, mCityDepth;                         // +0x1c
	int mTileCountX, mTileCountZ;                         // +0x24
	char pad_0x2c[0xc];
	std::vector<std::vector<OccupantCell *> > mCells;     // +0x38
	cVisitedOccupants mVisited;                           // +0x44
};

// clamps a cell position to the 192 x 192 grid (integrated in GM381_0049DEC0_M.cpp; its body has to be visible here: the
// caller keeps x0 in edx without storing it at 0x004A0AE4 although its address is passed to this function)
#pragma code_seg(".text$0049DEC0")
void cSC4OccupantManager::ClampCell(int *x, int *z)
{
	if (*x < 0) *x = 0;
	if (*z < 0) *z = 0;
	if (*x >= 0xc0) *x = 0xbf;
	if (*z >= 0xc0) *z = 0xbf;
}
#pragma code_seg()

#pragma code_seg(".text$004A0A70")
bool cSC4OccupantManager::GetOccupantsInTiles(OccupantList &occupants, const cTilePoint *minimum, const cTilePoint *maximum,
	cISC4OccupantFilter *filter, uint32_t maxCount)
{
	bool result = false;
	cRZCriticalSectionLock lock(&mLock);
	if (mInitialized)
	{
		uint32_t count = 0;
		if (maxCount == 0)
			return false;

		int x0, z0, x1, z1;
		if (minimum)
		{
			x0 = minimum->x;
			z0 = minimum->z;
			ClampCell(&x0, &z0);
		}
		else
			x0 = z0 = 0x40;
		if (maximum)
		{
			x1 = maximum->x;
			z1 = maximum->z;
			ClampCell(&x1, &z1);
		}
		else
		{
			x1 = mTileCountX + 0x3f;
			z1 = mTileCountZ + 0x3f;
		}

		if (x0 == x1 && z0 == z1)
		{
			OccupantCell *cell = mCells[x0][z0];
			if (cell)
			{
				for (OccupantCell::iterator it = cell->begin(), last = cell->end(); it != last; ++it)
				{
					cISC4Occupant *occupant = reinterpret_cast<cISC4Occupant *>(*it & ~1u);
					if (filter && !filter->IsOccupantIncluded(occupant))
						continue;
					occupant->AddRef();
					occupants.push_back(occupant);
					if (++count >= maxCount)
						break;
				}
			}
			result = true;
		}
		else
		{
			for (int x = x0; x <= x1; ++x)
			{
				for (int z = z0; z <= z1; ++z)
				{
					OccupantCell *cell = mCells[x][z];
					if (cell && !cell->empty())
					{
						for (OccupantCell::iterator it = cell->begin(), last = cell->end(); it != last; ++it)
						{
							uint32_t entry = *it;
							bool isNew = entry & 1;
							cISC4Occupant *occupant = reinterpret_cast<cISC4Occupant *>(entry & ~1u);
							if (!isNew)
								isNew = mVisited.Insert(occupant);
							if (!isNew)
								continue;
							if (filter && !filter->IsOccupantIncluded(occupant))
								continue;
							occupant->AddRef();
							occupants.push_back(occupant);
							if (++count >= maxCount)
								goto done;
						}
					}
				}
			}
done:
			result = true;                                // set before the clear (0x004A0D10), and once more in the other arm (0x004A0BA7)
			mVisited.Clear();
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/_unsorted/GM381_0049DEC0_M.cpp
// merge-vas: 004A0A70
