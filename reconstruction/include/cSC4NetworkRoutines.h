#ifndef SC4_CSC4NETWORKROUTINES_H
#define SC4_CSC4NETWORKROUTINES_H
// cSC4NetworkRoutines: functions that the network tools share. Name and arguments: the Mac build (names/mac64_pairs.tsv, 0x0061F7C0).
#include <set>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "SC4CellRegion.h"
#include "SC4Point.h"

class cISC4Occupant;
class cISC4OccupantFilter;

class cSC4NetworkRoutines
{
public:
	// Collects in a new region what has to be demolished on the lots under the cells, and works out the cost and the occupants. True if
	// there is nothing to do or the demolition is possible.
	static bool ComputeDemolitionRegionForPlacementCells(const std::vector<SC4Point<int32_t> > &cells, SC4CellRegion<int32_t> *&region,
		int64_t &cost, std::set<cRZAutoRefCount<cISC4Occupant> > &occupants, cISC4OccupantFilter *filter);   // 0x0061F7C0
};

#endif
