#include <algorithm>
#include <vector>
#include <list>
#include "cISC4Lot.h"
#include "cSC4BusinessUnit.h"
#include "cSC4LotDeveloper.h"

typedef std::list<cRZAutoRefCount<cISC4Lot> > cLotList;

// The iterator of the entry, or the end if there is none.
// codegen-only: the empty test in front of std::find (which tests the same again) gives the search loop its registers
inline cLotList::iterator FindLot(cLotList &lots, const cRZAutoRefCount<cISC4Lot> &lot)
{
	cLotList::iterator first = lots.begin();
	cLotList::iterator end = lots.end();
	if (first != end)
		first = std::find(first, end, lot);
	return first;
}

// Sends the lots of a unit that have no usable travel designate to the first lot with road access and a building.
// Without such a lot the unit is dissolved: its lots leave it one by one until one of them finds another unit. All of
// them join that unit, and unit becomes that unit, or 0 if none was found.

#pragma code_seg(".text$006CB4D0")
void cSC4LotDeveloper::UpdateTravelDesignates(cISC4BusinessUnit *&unit)
{
	std::vector<cRZAutoRefCount<cISC4Lot> > designates;
	cLotList *lots = unit->GetMembers();
	cLotList::iterator it;
	// codegen-only: both steps are the same (and the address of the list is always above 1); cl merges them and removes the test.
	// Inferred: the binary shows no such test; the registers of this loop point to one more use of lots in it.
	for (it = lots->begin(); it != lots->end(); (reinterpret_cast<unsigned int>(lots) > 1) ? ++it : ++it)
	{
		cISC4Lot *lot = *it;
		if (lot->HasRoadAccess() && lot->GetBuilding())
		{
			designates.push_back(cRZAutoRefCount<cISC4Lot>(lot));
			break;
		}
	}

	int count = designates.size();
	if (count > 0)
	{
		for (it = lots->begin(); it != lots->end(); ++it)
		{
			cISC4Lot *lot = *it;
			cISC4Lot *designate = lot->GetTravelDesignate();
			bool isForeign = designate && FindLot(*lots, cRZAutoRefCount<cISC4Lot>(designate)) == lots->end();
			if (isForeign)
				lot->SetTravelDesignate(0);
			else if (designate)
			{
				if (designate->HasRoadAccess())
					continue;
				lot->SetTravelDesignate(0);
			}
			cISC4Lot *newDesignate = designates[0];
			if (lot != newDesignate)
				lot->SetTravelDesignate(newDesignate);
		}
	}
	else
	{
		cISC4BusinessUnit *newUnit = 0;
		cLotList oldLots(*unit->GetMembers());
		for (it = oldLots.begin(); it != oldLots.end(); ++it)
		{
			cISC4Lot *lot = *it;
			unit->Remove(lot);
			PickUnitToJoin(lot);
			newUnit = lot->GetUnit();
			if (newUnit)
				break;
		}
		if (newUnit)
		{
			for (it = oldLots.begin(); it != oldLots.end(); ++it)
			{
				cISC4Lot *lot = *it;
				cISC4BusinessUnit *oldUnit = lot->GetUnit();
				if (oldUnit)
					oldUnit->Remove(lot);
				newUnit->Add(lot);
			}
		}
		unit = newUnit;
	}
}
#pragma code_seg()
