#include "cISC4GrowthDeveloper.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4SimGrid.h"
#include "cRZAutoRefCount.h"
#include "cRZRandom.h"
#include "cSC4TractDeveloper.h"

typedef std::list<cRZAutoRefCount<cISC4Lot> > tLotList;

#pragma code_seg(".text$00706BC0")
// Fills the lots that are in use according to the desirability of the tract.
void cSC4TractDeveloper::UpdatePopulation(const cISC4BuildingDevelopmentSimulator::GrowthProfile &profile)
{
	cISC4SimGrid<int16_t> *desirabilityMap = profile.developer->GetDesirabilityMap();
	int32_t shift = desirabilityMap->GetTractShift();
	tLotList lots;
	mLotManager->GetLotsInCellRect(reinterpret_cast<std::list<cISC4Lot *> &>(lots), profile.tractX << shift, profile.tractZ << shift,
		((profile.tractX + 1) << shift) - 1, ((profile.tractZ + 1) << shift) - 1, true);
	if (lots.empty())
		return;
	float desirability = desirabilityMap->GetTractValue(profile.tractX, profile.tractZ) * 0.01f;
	int32_t developerType = profile.developer->GetSubType();
	int32_t wealth = profile.developer->GetWealth();
	cRZRandom random(((profile.tractX << 16) + profile.tractZ) << 4);
	for (tLotList::iterator it = lots.begin(); it != lots.end(); ++it)
	{
		cISC4Lot *lot = *it;
		if (lot->HasCapacity() && lot->GetOccupantWealth() == wealth)
		{
			uint16_t capacity = lot->GetAvailableCapacity(developerType, false);
			if (capacity > 0)
			{
				float occupancy = (float)((random.RandomDoubleRangeUniform(-mPopulationVariation, mPopulationVariation) + 1.0) * desirability);
				if (occupancy < 0.0f)
					occupancy = 0.0f;
				else if (occupancy >= 1.0f)
					occupancy = (float)(1.0 - random.RandomDoubleRangeUniform(mMinVacancy, mMaxVacancy));
				// 1.5 * 2^23: the sum has the rounded number in its low bits
				float population = (float)capacity * occupancy + 12582912.0f;
				lot->SetPopulation(developerType, *reinterpret_cast<int32_t *>(&population));
			}
		}
	}
}
#pragma code_seg()
