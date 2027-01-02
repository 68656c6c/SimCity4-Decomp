#include <algorithm>
#include <set>
#include "cISC4NetworkOccupant.h"
#include "cISC4TrafficSimulator.h"
#include "cSC4TrafficNetworkMap.h"

typedef std::set<cISC4NetworkOccupant *> tNetworkOccupantSet_004B1110;

extern cISC4TrafficSimulator *gpTrafficSimulator_004B1110;   // 0x00B43DA8

extern float gSignalPhaseTime_004B1110;         // 0x00B21C78
extern float gRoadSignalPhaseTime_004B1110;     // 0x00B21C7C
extern float gAvenueSignalPhaseTime_004B1110;   // 0x00B21C80
static const float kMaxRatio = 2.0f;   // 0x00A8FDD8
static float sMinRatio = 0.5f;         // 0x00B09584

#pragma code_seg(".text$004B1110")
// Gives all signals that are connected to this intersection the same phase, with green times by traffic density.
// The second argument, the entry of this intersection, is not used.
void cSC4TrafficNetworkMap::UpdateIntersectionTiming(cISC4NetworkOccupant *occupant, IntersectionArray &)
{
	tNetworkOccupantSet_004B1110 pending;
	tNetworkOccupantSet_004B1110 connected;
	tNetworkOccupantSet_004B1110 rejected;

	pending.insert(occupant);
	tNetworkOccupantSet_004B1110::iterator next = pending.begin();
	while (next != pending.end())
	{
		cISC4NetworkOccupant *current = *next;
		bool hasSignal = false;
		IntersectionMap::iterator found = intersections.find(current);
		if (found != intersections.end())
		{
			if (found->second.sides[0].type == 2)
				hasSignal = true;
			if (found->second.sides[1].type == 2)
				hasSignal = true;
			if (found->second.sides[2].type == 2)
				hasSignal = true;
			if (found->second.sides[3].type == 2)
				hasSignal = true;
		}
		if (!hasSignal)
			rejected.insert(current);
		else
		{
			connected.insert(current);
			for (int edge = 0; edge < 4; edge++)
			{
				TileInfo *tile = GetTileInfoAtNeighborEdge(current, edge, true, 1);
				if (tile)
				{
					cISC4NetworkOccupant *neighbor = tile->occupant;
					if (intersections.count(neighbor) && connected.find(neighbor) == connected.end() && rejected.find(neighbor) == rejected.end())
						pending.insert(neighbor);
				}
			}
		}
		pending.erase(next);
		next = pending.begin();
	}
	if (connected.empty())
		return;

	int alongTraffic = 0;
	int acrossTraffic = 0;
	tNetworkOccupantSet_004B1110::iterator last = connected.end();   // codegen-only: read once for both loops; known only from the bytes
	for (tNetworkOccupantSet_004B1110::iterator it = connected.begin(); it != last; ++it)
	{
		cISC4TrafficSimulator *simulator = gpTrafficSimulator_004B1110;   // codegen-only: read before the cell; known only from the bytes
		int x, z;
		(*it)->GetOccupiedCell(reinterpret_cast<uint32_t &>(x), reinterpret_cast<uint32_t &>(z));
		const unsigned short *traffic = reinterpret_cast<const unsigned short *>(simulator->GetTrafficEdgeDensity(x, z, 1, false));
		alongTraffic += traffic[0] + traffic[1] + traffic[2] + traffic[3] + traffic[8] + traffic[9] + traffic[10] + traffic[11];
		acrossTraffic += traffic[4] + traffic[5] + traffic[6] + traffic[7] + traffic[12] + traffic[13] + traffic[14] + traffic[15];
	}
	float ratio;
	if (alongTraffic > 0)
	{
		if (acrossTraffic > 0)
		{
			ratio = static_cast<float>(acrossTraffic) / alongTraffic;
			ratio = std::max(std::min(ratio, kMaxRatio), sMinRatio);
		}
		else
			ratio = sMinRatio;
	}
	else if (acrossTraffic > 0)
		ratio = kMaxRatio;
	else
		ratio = 1.0f;

	float phaseTime = gSignalPhaseTime_004B1110;
	if (occupant->IsOfType(0))
		phaseTime = gRoadSignalPhaseTime_004B1110;
	else if (occupant->IsOfType(6))
		phaseTime = gAvenueSignalPhaseTime_004B1110;
	float cycleTime = phaseTime * 2.0f;
	float alongTime = cycleTime / (ratio + 1.0f);
	float acrossTime = cycleTime - alongTime;

	bool synchronized = false;
	bool acrossIsGreen;   // state of edges 1 and 3; edges 0 and 2 have the opposite one
	float timeLeft;
	for (tNetworkOccupantSet_004B1110::iterator it = connected.begin(); it != last; ++it)
	{
		cISC4NetworkOccupant *current = *it;
		IntersectionMap::iterator found = intersections.find(current);
		if (found != intersections.end())
		{
			IntersectionArray &info = found->second;
			if (!synchronized)
			{
				for (int edge = 0; edge < 4 && !synchronized; edge++)
				{
					if (info.sides[edge].type == 2)
					{
						timeLeft = info.sides[edge].timeLeft;
						acrossIsGreen = info.sides[edge].isOpen;
						if (edge == 0 || edge == 2)
							acrossIsGreen = !acrossIsGreen;
						synchronized = true;
					}
				}
				if (!synchronized)
					return;
			}
			bool changed = false;
			for (int edge = 0; edge < 4; edge++)
			{
				if (info.sides[edge].type == 2)
				{
					if (edge & 1)
					{
						info.sides[edge].openTime = acrossTime;
						info.sides[edge].closedTime = alongTime;
						info.sides[edge].timeLeft = timeLeft;
						if (info.sides[edge].isOpen != acrossIsGreen)
						{
							info.sides[edge].isOpen = acrossIsGreen;
							changed = true;
						}
					}
					else
					{
						info.sides[edge].openTime = alongTime;
						info.sides[edge].closedTime = acrossTime;
						info.sides[edge].timeLeft = timeLeft;
						if (info.sides[edge].isOpen == acrossIsGreen)
						{
							changed = true;   // codegen-only: set before the state here; known only from the bytes
							info.sides[edge].isOpen = !acrossIsGreen;
						}
					}
				}
			}
			if (changed)
				UpdateIntersectionProps(current, info, false);
		}
	}
}
#pragma code_seg()
