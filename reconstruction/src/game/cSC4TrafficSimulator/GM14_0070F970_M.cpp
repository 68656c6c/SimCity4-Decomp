#include "cSC4TrafficSimulator.h"

#pragma code_seg(".text$0070F970")
cSC4TrafficSimulator::TrafficNeighborConnection *cSC4TrafficSimulator::GetTrafficNeighborConnection(int32_t x, int32_t z)
{
	if (x < 0)
		return &neighborConnections[0][z];
	if (x > cityRect.right)
		return &neighborConnections[2][z];
	if (z < 0)
		return &neighborConnections[1][x];
	return &neighborConnections[3][x];
}
#pragma code_seg()
