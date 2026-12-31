// cSC4TrafficAutomaton::ChooseLookaheadTileByRoute: the network piece and path for the next step of the route. The name is a candidate
// of the 64-bit Mac edition (85 %, ./sc4 names evidence show 005527E0).
#include <deque>
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4TrafficNetworkMap.h"

extern cISC4City *gpSC4City;   // 0x00B43CEC

// The network occupant of a node, with reference count; operator= is the function 0x005447B0.
struct tNetworkOccupantRef
{
	cISC4NetworkOccupant *occupant;
	void operator=(cISC4NetworkOccupant *newOccupant);
	operator cISC4NetworkOccupant *() const { return occupant; }
	cISC4NetworkOccupant *operator->() const { return occupant; }
};

class cSC4TrafficAutomaton
{
public:
	struct tLookaheadNode
	{
		tNetworkOccupantRef occupant;
		uint32_t pathKey;       // path type in bits 24 to 27, then a byte each for the lane, the entry edge and the exit edge
		bool lastStep;
	};
	struct tRouteStep { uint8_t x, z, flags; };

	bool ChooseLookaheadTileByRoute(const tLookaheadNode &current, tLookaheadNode &next);

	char pad_0x00[0x22c];
	std::deque<tRouteStep> route;   // +0x22c
};

inline uint32_t MakePathKey(uint32_t pathType, uint8_t entryEdge, uint8_t exitEdge)
{
	return (((pathType << 16) | entryEdge) << 8) | exitEdge;
}

#pragma code_seg(".text$005527E0")
bool cSC4TrafficAutomaton::ChooseLookaheadTileByRoute(const tLookaheadNode &current, tLookaheadNode &next)
{
	cISC4TrafficNetworkMap *network = gpSC4City->GetTrafficNetwork();
	uint32_t pathKey = current.pathKey;
	uint32_t pathType = (pathKey >> 24) & 0xf;
	uint8_t entryEdge = (static_cast<uint8_t>(pathKey) + 2) % 4;
	if (route.empty())
		return false;

	int32_t x = route.front().x;
	int32_t z = route.front().z;
	cISC4TrafficNetworkMap::TileInfo *tile = network->SafeGetTileInfoAtCell(x, z);
	route.pop_front();
	if (!route.empty())
	{
		const tRouteStep &step = route.front();
		int32_t dz = step.z - z;
		uint8_t exitEdge;
		if (dz < 0)
			exitEdge = 1;
		else if (dz > 0)
			exitEdge = 3;
		else
			exitEdge = step.x - x < 0 ? 0 : 2;
		for (; tile; tile = tile->next)
		{
			cISC4NetworkOccupant *occupant = tile->occupant;
			if (occupant && occupant->PathConnectionExists(pathType, entryEdge, exitEdge))
			{
				next.occupant = occupant;
				next.pathKey = MakePathKey(pathType, entryEdge, exitEdge);
				next.lastStep = false;
				return true;
			}
		}
		return false;
	}

	next.lastStep = true;
	tile = network->GetTileInfoAtNeighborEdge(current.occupant, pathKey, true, pathType);
	if (!tile)
		return false;
	next.occupant = tile->occupant;
	uint8_t exitEdge = (entryEdge + 2) % 4;
	for (uint8_t i = 0; i < 4; i++)
	{
		if (next.occupant->PathConnectionExists(pathType, entryEdge, exitEdge))
		{
			next.pathKey = MakePathKey(pathType, entryEdge, exitEdge);
			return true;
		}
		exitEdge = (exitEdge + 1) % 4;
	}
	return false;
}
#pragma code_seg()
