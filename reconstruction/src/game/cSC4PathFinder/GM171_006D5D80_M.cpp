#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"

#pragma code_seg(".text$006D5D80")
bool cSC4PathFinder::CheckDestinationCapacity(cISCPropertyHolder *destination, uint8_t wealth)
{
	uint32_t capacity = trafficSimulator->GetMaxTripCapacity(destination, wealth);
	if (capacity > 0)
	{
		uint32_t used = trafficSimulator->GetTripCapacity(destination, wealth);
		if (used < capacity)
		{
			uint32_t room = capacity - used;
			if (room >= trafficDensity)
				trafficArrived = trafficDensity;
			else
				trafficArrived = room;
			destinationWealth = wealth;
			return true;
		}
	}
	return false;
}
#pragma code_seg()
