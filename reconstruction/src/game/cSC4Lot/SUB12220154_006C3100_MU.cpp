#include "cSC4Lot.h"
#include "cIGZDate.h"
#include "cIGZMessageServer2.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4Simulator.h"
#include "RZNodePool.h"
#include "cRZMessage2Standard.h"
#include "cSC4LotDeveloper.h"

extern cISC4Simulator *DAT_00b43d5c;
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;
extern cIGZMessageServer2 *DAT_00b43ccc;

extern cNodePool DAT_00b0d3ac;

// the same function as 0x006BF430, expanded here
inline void *cSC4Lot::operator new(size_t size)
{
	return TakePoolBlock(DAT_00b0d3ac);
}

// the same test as in HasCapacity() (0x006C2160)
inline bool HasCapacity_006C3100(uint8_t state)
{
	return state >= cSC4Lot::kStateConstruction && state < cSC4Lot::kStateAbandoned;
}

#pragma code_seg(".text$006C3100")
// Changes the state and sends the message 0xE8BDA2E7 with a copy of the lot, the old and the new state, the building type and the wealth.
void cSC4Lot::SetState(int32_t dwHabitationState, int32_t eWealthType, int32_t cVacateReason)
{
	if (mState == dwHabitationState)
		return;
	uint8_t oldState = mState;
	mState = (uint8_t)dwHabitationState;
	mStateChangeDay = DAT_00b43d5c->GetSimDate()->DayNumber();
	if (oldState == kStateConstruction && mBuildingType)
	{
		cISC4BuildingDevelopmentSimulator *simulator = DAT_00b43d68;
		const cISC4BuildingOccupant::BuildingProfile &profile = simulator->GetBuildingProfile(mBuildingType);
		if (profile.purpose)
		{
			simulator->ReleaseConstructionResources(profile.capacity);
			if (mState == kStateOccupied)
			{
				int32_t developerType = DAT_00b43d68->GetDeveloperType(profile.purpose, profile.wealth);
				SetPopulation(developerType, GetCapacity(developerType, true));
			}
		}
	}
	switch (mState)
	{
	case kStateConstruction:
	{
		uint32_t buildingType = GetBuildingType(true);
		if (buildingType)
		{
			cISC4BuildingDevelopmentSimulator *simulator = DAT_00b43d68;
			mPopulations.clear();
			const PopulationVector &capacities = simulator->GetBuildingProfile(buildingType).capacities;
			for (uint32_t i = 0; i < capacities.size(); ++i)
			{
				const PopulationMap &map = capacities[i];
				mPopulations.push_back(map);
				for (PopulationMap::const_iterator it = map.begin(); it != map.end(); ++it)
				{
					unsigned long developerType = it->first;
					mPopulations[i][developerType] = 0;
				}
			}
		}
		break;
	}
	case kStateAbandoned:
		mVacateReason = (uint8_t)cVacateReason;
		break;
	}
	if (!HasCapacity_006C3100(mState))
	{
		int count = mPopulations.size();
		for (int i = 0; i < count; ++i)
		{
			PopulationMap &map = mPopulations[i];
			for (PopulationMap::iterator it = map.begin(); it != map.end(); ++it)
			{
				unsigned long developerType = it->first;
				mPopulations[i][developerType] = 0;
			}
		}
	}
	uint8_t oldWealth = mOccupantWealth;
	UpdatePrimaryOccupantWealth();
	uint8_t newWealth = mOccupantWealth;
	if (HasCapacity_006C3100(oldState) != HasCapacity_006C3100(mState))
	{
		if (HasCapacity_006C3100(mState))
		{
			if (eWealthType)
			{
				mOccupantWealth = (uint8_t)eWealthType;
				newWealth = (uint8_t)eWealthType;
			}
		}
		else
			newWealth = oldWealth;
	}
	UpdateNeedsPower();
	cSC4Lot *snapshot = new cSC4Lot(*this);
	snapshot->AddRef();
	cRZMessage2Standard *message = new cRZMessage2Standard;
	message->AddRef();
	message->SetType(0xe8bda2e7);
	message->SetIGZUnknown(static_cast<cISC4Lot *>(snapshot));
	message->SetData1(oldState);
	message->SetData2(mState);
	message->SetData3(mBuildingType);
	message->SetData4(newWealth);
	DAT_00b43ccc->MessagePost(message, false);
	message->Release();
	snapshot->Release();
}
#pragma code_seg()
