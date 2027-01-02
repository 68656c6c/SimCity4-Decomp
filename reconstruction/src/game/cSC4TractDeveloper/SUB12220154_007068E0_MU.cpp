#include "cISC4Demolition.h"
#include "cISC4GrowthDeveloper.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4LotManager.h"
#include "cISTETerrain.h"
#include "cRZAutoRefCount.h"
#include "cSC4TractDeveloper.h"

typedef std::list<cRZAutoRefCount<cISC4Lot> > tLotList;
extern cISC4Demolition *gMessageSender_007068E0;   // 0x00B43D00, old name
extern cISTETerrain *gView_007068E0;               // 0x00B43CF4, old name

#pragma code_seg(".text$007068E0")
// Replaces the lots of the candidate with one new lot.
bool cSC4TractDeveloper::PerformAggregation(CandidateLot *candidate, cISC4Lot *&newLot)
{
	for (std::set<cISC4Lot *>::iterator it = candidate->lots.begin(); it != candidate->lots.end(); ++it)
	{
		cISC4Lot *lot = *it;
		lot->AddRef();
		std::map<cISC4Lot *, Outcome>::iterator found = mState.lotOutcomes.find(lot);
		if (found != mState.lotOutcomes.end())
			mState.lotOutcomes.erase(found);
		tLotList removed;
		removed.push_back(cRZAutoRefCount<cISC4Lot>(lot));
		// removed holds references, the interface takes a list of plain pointers
		gMessageSender_007068E0->DemolishLots(true, reinterpret_cast<std::list<cISC4Lot *> &>(removed), 0, 0x800, false, 0, 0, 0);
		mLotManager->DeleteLot(lot);
		lot->Release();
	}
	mState.builtCapacity -= candidate->existingCapacity;
	newLot = 0;
	int32_t facing = candidate->facing;
	int32_t purpose = mState.developer->GetPurpose();
	if (purpose >= 5 && purpose <= 8)
	{
		uint32_t width, depth;
		mState.chosenLotConfiguration->GetSize(width, depth);
		if (width == depth)
			facing = -1;
	}
	mLotManager->CreateLotIfPossible(candidate->bounds.left, candidate->bounds.top, candidate->bounds.Width(), candidate->bounds.Height(), facing, &newLot, false, false, 0);
	if (cISTETerrain *terrain = gView_007068E0)
	{
		SC4Rect<int32_t> dirty;
		dirty.left = candidate->bounds.left;
		dirty.right = candidate->bounds.right;
		dirty.top = candidate->bounds.top;
		dirty.bottom = candidate->bounds.bottom;
		terrain->RedisplayTerrain(false, false, dirty, 0);
	}
	return newLot != 0;
}
#pragma code_seg()
