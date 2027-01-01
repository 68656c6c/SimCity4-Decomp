#include <hash_map>
#include <vector>
#include "cISC4PathInfo.h"
#include "cISC4NetworkOccupant.h"

// the junction keys of a network occupant at one of its sides (0x004B1B60 reads the map)
struct tSidePath_004B44F0
{
	std::vector<uint32_t> keys;
	short count;                                          // +0x0c
};
struct tSidePaths_004B44F0 { tSidePath_004B44F0 sides[4]; };

struct cOccupantHash_004B44F0
{
	size_t operator()(cISC4NetworkOccupant *occupant) const { return reinterpret_cast<size_t>(occupant); }
};
typedef std::hash_map<cISC4NetworkOccupant *, tSidePaths_004B44F0, cOccupantHash_004B44F0> OccupantPathMap_004B44F0;

class cPathOwner_004B44F0_004B44F0
{
public:
	void AddOccupant(cISC4NetworkOccupant *occupant);
private:
	char pad_0x00[0x40];
	OccupantPathMap_004B44F0 mPaths;                               // +0x40
};

#pragma code_seg(".text$004B44F0")
// (re)reads the junction keys of the four sides of an occupant and keeps them when a side has some
void cPathOwner_004B44F0_004B44F0::AddOccupant(cISC4NetworkOccupant *occupant)
{
	if (!occupant)
		return;
	occupant->AddRef();
	cISC4PathInfo *pathInfo = occupant->GetPathInfo();
	if (!pathInfo)
	{
		occupant->Release();
		return;
	}

	{
		// block scope: the side counter and the insert result reuse this iterator's slot
		OccupantPathMap_004B44F0::iterator it = mPaths.find(occupant);
		if (it != mPaths.end())
		{
			mPaths.erase(occupant);
			occupant->Release();
		}
	}
	{
		tSidePaths_004B44F0 paths;
		bool empty = true;
		for (uint8_t side = 0; side < 4; ++side)
		{
			tSidePath_004B44F0 *path = &paths.sides[side];
			if (pathInfo->GetJunctionKeys(3, side, path->keys) || pathInfo->GetJunctionKeys(7, side, path->keys))
			{
				path->count = 0;
				empty = false;
			}
		}
		if (!empty)
		{
			if (mPaths.insert(OccupantPathMap_004B44F0::value_type(occupant, paths)).second)
				occupant->AddRef();
		}
	}
	occupant->Release();
}
#pragma code_seg()
