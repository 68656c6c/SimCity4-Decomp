#include "cSC4Lot.h"
#include <algorithm>
#include "cISC4ResidentialSimulator.h"
#include "cISC4TrafficSimulator.h"

// cSC4TripData with the constructor that the original expands here. A class of its own, because the copy constructor of the shared cRouteSteps is
// only declared: cl then no longer sees that the vectors of the temporary objects stay empty and adds code that frees them.
// The vectors are of char: with uint8_t, the type in cRouteSteps, the copy constructor of this class gets other code.
struct Trip_006C27E0
{
	std::vector<char> route;
	std::vector<char> returnRoute;
	uint32_t travellers;
	uint8_t wealth;
	uint8_t strategy;
	uint8_t flags;
	uint8_t state;
	int16_t destinationX;
	int16_t destinationZ;
	float cost;
	uint32_t travelTypes;

	Trip_006C27E0(uint32_t newTravellers, uint8_t newWealth, uint8_t newStrategy, uint8_t newFlags, uint8_t newState)
	{
		travellers = newTravellers;
		wealth = newWealth;
		flags = newFlags;
		cost = 0.0f;
		state = newState;
		strategy = newStrategy;
	}
};
typedef std::list<Trip_006C27E0> TripList_006C27E0;

inline TripList_006C27E0 &AsTripList_006C27E0(std::list<cSC4TripData> &trips)
{
	return reinterpret_cast<TripList_006C27E0 &>(trips);
}

extern cISC4ResidentialSimulator *DAT_00b43da4;
extern cISC4TrafficSimulator *DAT_00b43da8;

// codegen-only: __forceinline on the three rounding helpers, the original has no calls for them and plain inline leaves some
__forceinline int RoundToInt_006C27E0(float value)
{
	float shifted = value + 12582912.0f;
	return *reinterpret_cast<int *>(&shifted) - 0x4b400000;
}
__forceinline int FloorToInt_006C27E0(float value)
{
	int result = RoundToInt_006C27E0(value - 0.5f);
	if (value == (float)(result + 1))
		++result;
	return result;
}
__forceinline int CeilToInt_006C27E0(float value)
{
	float raised = 0.5f + value;
	int result = RoundToInt_006C27E0(raised);
	if (value == (float)(result - 1))
		--result;
	return result;
}

#pragma code_seg(".text$006C27E0")
// Adjusts the trips that start at this lot to the number of travellers: residents by wealth and travel strategy, freight
// (wealth 3) from the industrial zones.
void cSC4Lot::UpdateTrafficVolume()
{
	int32_t x, z;
	GetLocation(x, z);
	unsigned short counts[3] = {0, 0, 0};
	unsigned short total = 0;
	unsigned char wealth;
	switch (GetZoneType())
	{
	case 1:
	case 2:
	case 3:
		if (IsInLivableState())
		{
			float rate = DAT_00b43da4->GetCellWorkforcePercent(x, z).value;
			wealth = 0;
			int wealthType = 1;
			unsigned short residents = GetTravelPopulation(0x1010);
			if (residents == 0)
			{
				residents = GetTravelPopulation(0x1020);
				if (residents > 0)
				{
					wealth = 1;
					wealthType = 2;
				}
				if (residents == 0)
				{
					residents = GetTravelPopulation(0x1030);
					if (residents > 0)
					{
						wealth = 2;
						wealthType = 3;
					}
				}
			}
			if (residents != 0)
			{
				total = std::max<unsigned>(FloorToInt_006C27E0(residents * rate), 1);
				std::vector<SC4Percentage> shares(3, SC4Percentage(0.0f));
				DAT_00b43da8->GetTravelStrategyPercentages(wealthType, shares);
				if (total < 50)
				{
					unsigned char sum = 1;
					for (int i = 0; i < 3; ++i)
					{
						sum += RoundToInt_006C27E0(shares[i].value * 100.0f);
						if (mTripStrategyRoll < sum)
						{
							counts[i] = total;
							break;
						}
					}
				}
				else
				{
					for (int i = 0; i < 3; ++i)
						counts[i] = RoundToInt_006C27E0(shares[i].value * total);
				}
			}
		}
		else
			wealth = 0;
		break;
	case 7:
	case 8:
	case 9:
		if (!HasRoadAccess() || GetTravelDesignate() != 0)
			return;
		wealth = 3;
		if (IsInLivableState())
		{
			cISC4TrafficSimulator *simulator = DAT_00b43da8;
			float jobs = (float)(int)(GetTravelPopulation(0x4400) + GetTravelPopulation(0x4300) + GetTravelPopulation(0x4200) + GetTravelPopulation(0x4100));
			total = counts[2] = CeilToInt_006C27E0(simulator->GetFreightScalingFactor() * jobs);
		}
		break;
	default:
		return;
	}
	TripList_006C27E0::iterator end = AsTripList_006C27E0(mTrips).end();
	if (total == 0)
	{
		if (!AsTripList_006C27E0(mTrips).empty() && ((*AsTripList_006C27E0(mTrips).begin()).flags & 2))
			return;
		AsTripList_006C27E0(mTrips).clear();
		AsTripList_006C27E0(mTrips).push_back(Trip_006C27E0(1, wealth, 0, 2, 0));
		return;
	}
	TripList_006C27E0::iterator it = AsTripList_006C27E0(mTrips).begin();
	while (it != end)
	{
		if ((*it).flags & 2)
			it = AsTripList_006C27E0(mTrips).erase(it);
		else
			++it;
	}
	for (int strategy = 0; strategy < 3; ++strategy)
	{
		unsigned wanted = counts[strategy];
		unsigned present = 0;
		it = AsTripList_006C27E0(mTrips).begin();
		while (it != end)
		{
			if ((*it).wealth != wealth)
				it = AsTripList_006C27E0(mTrips).erase(it);
			else
			{
				if ((*it).strategy == strategy)
					present += (*it).travellers;
				++it;
			}
		}
		if (present < wanted)
		{
			unsigned short missing = wanted - present;
			bool found = false;
			for (it = AsTripList_006C27E0(mTrips).begin(); it != end && missing > 0; ++it)
			{
				if ((*it).strategy == strategy)
				{
					found = true;
					if ((*it).state == 4 || (*it).state == 5)
					{
						(*it).travellers += missing;
						missing = 0;
					}
				}
			}
			if (missing != 0)
				AsTripList_006C27E0(mTrips).push_back(Trip_006C27E0(missing, wealth, strategy, 0, found ? 4 : 0));
		}
		else if (present > wanted)
		{
			unsigned short excess = present - wanted;
			it = AsTripList_006C27E0(mTrips).begin();
			while (it != end && excess > 0)
			{
				if ((*it).strategy == strategy && (*it).state == 4)
				{
					Trip_006C27E0 &trip = *it;
					if (trip.travellers > excess)
					{
						trip.travellers -= excess;
						excess = 0;
						++it;
					}
					else
					{
						excess -= trip.travellers;
						it = AsTripList_006C27E0(mTrips).erase(it);
					}
				}
				else
					++it;
			}
			it = AsTripList_006C27E0(mTrips).begin();
			while (it != end && excess > 0)
			{
				if ((*it).strategy == strategy)
				{
					Trip_006C27E0 &trip = *it;
					if (trip.travellers > excess)
					{
						trip.travellers -= excess;
						excess = 0;
						++it;
					}
					else
					{
						excess -= trip.travellers;
						it = AsTripList_006C27E0(mTrips).erase(it);
					}
				}
				else
					++it;
			}
		}
	}
}
#pragma code_seg()
// @place 006C0FF0 ?clear@?$_List_base@UTrip_006C27E0@@V?$allocator@UTrip_006C27E0@@@_STL@@@_STL@@QAEXXZ
