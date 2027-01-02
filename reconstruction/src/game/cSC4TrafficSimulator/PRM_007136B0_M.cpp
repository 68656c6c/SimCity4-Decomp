#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cSC4TrafficSimulator.h"
#include "cSC4TripData.h"

extern cISC4LotManager *DAT_00b43d08;
#pragma code_seg(".text$007136B0")
// Can the lot or the neighbor connection at the end of the trip take all its travellers?
bool cSC4TrafficSimulator::CapacityStillAvailable(cSC4TripData &trip)
{
	int x = trip.destinationX;
	int z = trip.destinationZ;
	cISCPropertyHolder *destination = 0;
	if (x < cityRect.left || z < cityRect.top || x > cityRect.right || z > cityRect.bottom)
	{
		destination = GetNeighborPoolPropertyHolder(-1, x, z);
	}
	else
	{
		cISC4Lot *lot = DAT_00b43d08->GetLot(x, z, false);
		if (lot)
		{
			destination = lot->AsPropertyHolder();
		}
	}
	uint32_t available = 0;
	if (destination)
	{
		available = GetMaxTripCapacity(destination, trip.wealth) - GetTripCapacity(destination, trip.wealth);
	}
	return trip.travellers <= available;
}
#pragma code_seg()
