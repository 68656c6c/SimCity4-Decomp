#include "cSC4TrafficSimulator.h"

extern int DAT_00ab31a8_007114E0_007114E0[];        // network by travel type
extern unsigned DAT_00ab322c_007114E0_007114E0[];   // network flag by network
#pragma code_seg(".text$007114E0")
// The holder for the trips that end at the neighbor connection of the cell x, z outside the city; 0 when the connection does not serve the travel
// type (-1: any); the network flag 0x200 serves all. A connection whose city has no holder gets the default one, and its cityIndex becomes 0.
cISCPropertyHolder *cSC4TrafficSimulator::GetNeighborPoolPropertyHolder(int32_t travelType, int32_t x, int32_t z)
{
	int mask;
	if (travelType != -1)
	{
		mask = DAT_00ab322c_007114E0_007114E0[DAT_00ab31a8_007114E0_007114E0[travelType]];
	}
	else
	{
		mask = 0xffffffff;
	}
	TrafficNeighborConnection *connection;
	if (x < 0)
	{
		connection = &neighborConnections[0][z];
	}
	else
	{
		if (x > cityRect.right)
		{
			connection = &neighborConnections[2][z];
		}
		else
		{
			if (z < 0)
			{
				connection = &neighborConnections[1][x];
			}
			else
			{
				connection = &neighborConnections[3][x];
			}
		}
	}
	if (!(mask & connection->networkFlags) && !(connection->networkFlags & 0x200))
	{
		return 0;
	}
	if (connection->cityIndex == 0)
	{
		return defaultNeighborPool;
	}
	std::map<uint16_t, cISCPropertyHolder *>::iterator pool = neighborPools.find(connection->cityIndex);
	if (pool != neighborPools.end())
	{
		return pool->second;
	}
	connection->cityIndex = 0;
	return defaultNeighborPool;
}
#pragma code_seg()
