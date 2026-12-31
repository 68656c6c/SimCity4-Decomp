#include <vector>
#include <list>
#include "cISC4TrafficSource.h"

struct cISCPropertyHolder_006D4C10;
struct cISC4RegionalCity_006D4C10 {
	virtual void vfn_0x00_006D4C10(); virtual void vfn_0x04_006D4C10(); virtual void vfn_0x08_006D4C10();
	virtual cISCPropertyHolder_006D4C10 *AsPropertyHolder();     // +0x0c
};
struct cSC4NeighborConnection_006D4C10;
struct cISC4RegionalCityManager_006D4C10 {
	virtual void vfn_0x00_006D4C10(); virtual void vfn_0x04_006D4C10(); virtual void vfn_0x08_006D4C10(); virtual void vfn_0x0c_006D4C10(); virtual void vfn_0x10_006D4C10(); virtual void vfn_0x14_006D4C10();
	virtual void vfn_0x18_006D4C10(); virtual void vfn_0x1c_006D4C10(); virtual void vfn_0x20_006D4C10(); virtual void vfn_0x24_006D4C10(); virtual void vfn_0x28_006D4C10(); virtual void vfn_0x2c_006D4C10();
	virtual void vfn_0x30_006D4C10();
	virtual cISC4RegionalCity_006D4C10 *GetCityForConnection(cSC4NeighborConnection_006D4C10 *connection); // +0x34
};
extern cISC4RegionalCityManager_006D4C10 *gRegion_006D4C10;               // 0xB43D8C
bool GetUint32ArrayProperty_006D4C10(cISCPropertyHolder_006D4C10 *properties, uint32_t id, std::vector<unsigned long> &values);   // 0x5FF510

// codegen-only: visible body of 0x459E80 (the vector copy constructor), so that a local trip does not escape
__declspec(noinline) inline cRouteSteps::cRouteSteps(const cRouteSteps &other) : std::vector<uint8_t>(other) {}

typedef std::list<cSC4TripData> tTripList_006D4C10;
enum { kWealthCount = 3, kTravelTypeCount = 9, kNoRoute = 5 };

struct cSC4TrafficSource_006D4C10 : cISC4TrafficSource {
	virtual void UpdateTrafficVolume();
	char pad_0x04[0x20 - 0x04];
	tTripList_006D4C10 trips;                                    // +0x20
	bool needsUpdate;                                   // +0x24
};
#pragma code_seg(".text$006D4C10")
void cSC4TrafficSource_006D4C10::UpdateTrafficVolume()
{
	if (needsUpdate)
	{
		uint32_t totals[kWealthCount * kTravelTypeCount];
		needsUpdate = false;
		cISC4RegionalCity_006D4C10 *city = gRegion_006D4C10->GetCityForConnection(
			// TODO(layout): this is the traffic source subobject at +0x1c of the connection
			reinterpret_cast<cSC4NeighborConnection_006D4C10 *>(reinterpret_cast<char *>(this) - 0x1c));
		if (city)
		{
			for (int t = 0; t < kWealthCount * kTravelTypeCount; ++t)
				totals[t] = 0;
			tTripList_006D4C10::iterator last = trips.end();
			for (tTripList_006D4C10::iterator it = trips.begin(); it != last; ++it)
				if ((*it).wealth <= kWealthCount - 1)
					totals[(*it).wealth * kTravelTypeCount + (*it).strategy] = totals[(*it).wealth * kTravelTypeCount + (*it).strategy] + (*it).travellers;
			for (int wealth = 0; wealth < kWealthCount; ++wealth)
			{
				std::vector<unsigned long> wanted;
				GetUint32ArrayProperty_006D4C10(city->AsPropertyHolder(), wealth + 0xaa9ea81d, wanted);
				wanted.resize(kTravelTypeCount);
				for (int type = 0; type < kTravelTypeCount; ++type)
				{
					if (totals[wealth * kTravelTypeCount + type] < wanted[type])
					{
						uint16_t missing = (uint16_t)wanted[type] - (uint16_t)totals[wealth * kTravelTypeCount + type];
						for (tTripList_006D4C10::iterator it = trips.begin(); it != last && missing > 0; ++it)
						{
							if ((*it).wealth == wealth && (*it).strategy == type && (*it).state == kNoRoute)
							{
								(*it).travellers += missing;
								missing = 0;
							}
						}
						if (missing != 0)
						{
							cSC4TripData trip;
							trip.travellers = missing;
							trip.wealth = (uint8_t)wealth;
							trip.flags = 4;   // the strategy is a travel type
							trip.cost = 0;
							trip.state = 0;
							trip.strategy = (uint8_t)type;
							trips.push_back(trip);
						}
					}
					else if (totals[wealth * kTravelTypeCount + type] > wanted[type])
					{
						uint32_t excess = totals[wealth * kTravelTypeCount + type] - wanted[type];
						for (tTripList_006D4C10::iterator it = trips.begin(); it != last && excess > 0; )
						{
							if ((*it).wealth == wealth && (*it).strategy == type && (*it).state == kNoRoute)
							{
								uint32_t travellers = (*it).travellers;
								if (travellers > excess)
								{
									(*it).travellers = travellers - excess;
									excess = 0;
								}
								else
								{
									excess -= travellers;
									it = trips.erase(it);
									continue;
								}
							}
							++it;
						}
						for (tTripList_006D4C10::iterator it = trips.begin(); it != last && excess > 0; )
						{
							// a trip of another kind is not skipped: the loop then stays on it, as in the original
							if ((*it).wealth == wealth && (*it).strategy == type)
							{
								uint32_t travellers = (*it).travellers;
								if (travellers > excess)
								{
									(*it).travellers = travellers - excess;
									++it;
									excess = 0;
								}
								else
								{
									excess -= travellers;
									it = trips.erase(it);
								}
							}
						}
					}
				}
			}
		}
		else
			trips.clear();
	}
}
#pragma code_seg()
