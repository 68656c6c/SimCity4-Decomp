#include <list>
#include <vector>
#include "cISC4TrafficSource.h"

struct TS__0071D920
{
	char pad_u1[0x914];
	int f914;
	char pad_0x918[0x26];
	int f940, f944, f948, p94c, f950, f954, f958, f95c, f960, f964, f968;

	bool CapacityStillAvailable(cSC4TripData *trip);
	bool ConfirmRoute(std::vector<uint8_t> *route);
	void ApplyRoute(std::vector<uint8_t> *route, uint32_t travellers, SC4Rect<int32_t> cells, int16_t destinationX, int16_t destinationZ, uint8_t kind, uint8_t wealth);
	void ConfirmTrips(cISC4TrafficSource *source);
};

#pragma code_seg(".text$0071D920")
void TS__0071D920::ConfirmTrips(cISC4TrafficSource *source)
{
	std::list<cSC4TripData> *trips = source->GetTripDataList();
	std::list<cSC4TripData>::iterator end = trips->end();
	std::list<cSC4TripData>::iterator it;
	int count = ++f954;
	for (it = trips->begin(); it != end; ++it)
	{
		if (it->state == 0)
			f964++;
	}
	bool merge = (count & 3) == f950;
	if (merge)
	{
		// groups of the same wealth and strategy become one
		for (it = trips->begin(); it != end; ++it)
		{
			if (it->state == 3)
			{
				std::list<cSC4TripData>::iterator other = it;
				++other;
				while (other != end)
				{
					if (other->wealth == it->wealth && other->strategy == it->strategy)
					{
						it->travellers += other->travellers;
						it->state = 0;
						other = source->GetTripDataList()->erase(other);
					}
					else
						++other;
				}
				if (it->state == 0)
					f95c++;
			}
		}
	}
	for (it = trips->begin(); it != end; ++it)
	{
		cSC4TripData &trip = *it;
		f914++;
		if (trip.state == 3)
		{
			if (CapacityStillAvailable(&trip))
			{
				trip.state = trip.wealth != 3;
				if (!merge && ConfirmRoute(&trip.route))
				{
					bool isDry = (trip.flags >> 1) & 1;
					if (trip.wealth != 3)
					{
						if (trip.flags & 1)
						{
							if (!isDry)
								ApplyRoute(&trip.route, trip.travellers, source->GetSourceCells(), trip.destinationX, trip.destinationZ, 2, trip.wealth);
							trip.state = 3;
							f948++;
						}
						else if (ConfirmRoute(&trip.returnRoute))
						{
							if (!isDry)
							{
								ApplyRoute(&trip.route, trip.travellers, source->GetSourceCells(), trip.destinationX, trip.destinationZ, 0, trip.wealth);
								ApplyRoute(&trip.returnRoute, trip.travellers, source->GetSourceCells(), trip.destinationX, trip.destinationZ, 1, trip.wealth);
							}
							trip.state = 3;
							f948++;
						}
						else
							f960++;
					}
					else
					{
						if (!isDry)
							ApplyRoute(&trip.route, trip.travellers, source->GetSourceCells(), trip.destinationX, trip.destinationZ, 0, 3);
						trip.state = 3;
						f948++;
					}
				}
			}
			else
			{
				trip.state = 0;
				f958++;
			}
		}
		else if (trip.state == 5)
		{
			trip.state = 0;
			f968++;
		}
		if (trip.state == 1)
			f940++;
		else if (trip.state == 0)
			f944++;
	}
}
#pragma code_seg()
