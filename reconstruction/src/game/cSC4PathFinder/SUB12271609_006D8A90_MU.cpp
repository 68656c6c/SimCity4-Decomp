// cSC4PathFinder_006D8A90::CreateStartNodes: queues the first nodes of a search. They are the network cells straight across from the start
// area, ring by ring up to the walking limit, or, for a start outside the city, the ends of the ferry routes that serve it.
// Returns false when there is no way to start.
#include <algorithm>
#include <list>
#include "cRZString.h"   // trial form (#102) without evidence: decides a tie in cl for 006D8A90
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef short int16_t;

// Private: with the shared SC4Rect, two loads at +44E change places. The copy constructor is written out here, that of SC4Rect is not.
struct cRect_006D8A90
{
	cRect_006D8A90() {}
	cRect_006D8A90(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	cRect_006D8A90(const cRect_006D8A90 &other) : left(other.left), top(other.top), right(other.right), bottom(other.bottom) {}
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
	int Width() const { return right - left; }
	void Grow(int cells) { left -= cells; top -= cells; right += cells; bottom += cells; }
	int left, top, right, bottom;
};

// Walks the border cells of an area, same class as in 0x0072E2B0.
class cBorderCellIterator_006D8A90
{
public:
	cBorderCellIterator_006D8A90() : hold(false), step(1) {}
	void SetArea(const cRect_006D8A90 &cells)
	{
		area = cells;
		if (area.right < area.left)
			area.right = area.left;
		if (area.bottom < area.top)
			area.bottom = area.top;
		z = area.top;
		x = area.left;
		state = 0;
	}
	bool GetNext(int *cellX, int *cellZ);
private:
	char state;                                                // 0 before the first cell, 1 running, 2 finished
	bool hold;                                                 // +0x01, set: GetNext stays on the same cell
	int x, z;                                                  // +0x04
	int step;                                                  // +0x0c
	cRect_006D8A90 area;                                                // +0x10
};
// 0x0060CEE0; compiled alone, this body gives the bytes of the game's copy.
inline bool cBorderCellIterator_006D8A90::GetNext(int *cellX, int *cellZ)
{
	if (state == 2)
		return false;
	if (state == 0)
	{
		state = 1;
	}
	else if (!hold)
	{
		x += step;
		if (x > area.right)
		{
			if (z < area.bottom)
			{
				x = area.left;
				++z;
				if (z < area.bottom)
					step = std::max(area.Width(), 1);
				else
					step = 1;
			}
			else
			{
				state = 2;
				return false;
			}
		}
	}
	*cellX = x;
	*cellZ = z;
	return true;
}

struct cTripNode_006D8A90
{
	uint32_t key;
	cTripNode_006D8A90 *previous;
	float cost;                                                // +0x08
	float score;                                               // cost and the estimate for the rest
	bool isQueued;                                             // +0x10
	bool isClosed;
	uint8_t entrySide;                                         // +0x12
	uint8_t travelType;
	int16_t x;                                                 // +0x14
	int16_t z;
	cTripNode_006D8A90 *nextInBucket;                                   // +0x18
	int bucket;
};
class cTripNodeQueue_006D8A90
{
public:
	void Push(cTripNode_006D8A90 *node);                                // 0x006D88B0
private:
	char pad_0x00[0x14];
};
class cTripNodeHashMap_006D8A90
{
public:
	cTripNode_006D8A90 *GetNode(uint32_t key);                          // 0x006D7730
};
// Start nodes have bit 4 set where other nodes have the side of the node before them.
inline uint32_t MakeStartNodeKey_006D8A90(uint8_t x, uint8_t z, uint8_t entrySide, uint8_t travelType)
{
	return (((entrySide | 0x10) << 8 | travelType) << 8 | x) << 8 | z;
}

struct cRoadSegment_006D8A90                                                // what 0x0070FB30 finds for a network and a cell
{
	float trafficScale;
	char pad_0x04;
	uint8_t roadType;                                          // +0x05
	char pad_0x06[2];
	float extraCost;                                           // +0x08
};
struct cTrafficCell_006D8A90
{
	uint16_t connections[9];                                   // by travel type, four bits per entry side
	uint16_t transfers[9];                                     // +0x12, by travel type, four bits per side
	uint16_t turns[4];                                         // +0x24, by entry side
	uint8_t flags;                                             // +0x2c
	char pad_0x2d;
};
struct cCell_006D8A90
{
	int16_t x, z;
};
struct cFerryPath_006D8A90
{
	cCell_006D8A90 from;
	cCell_006D8A90 to;
	float cost;                                                // +0x08
};
struct cFerryRoute_006D8A90                                                 // same class as in 0x0071E2F0 and 0x006D91B0
{
	char pad_0x00[2];
	uint8_t x, z;                                              // +0x02, the cell of its terminal, name from the use here
	char pad_0x04[8];
	uint16_t travelTypes;                                      // +0x0c
	char pad_0x0e[6];
	std::list<cFerryPath_006D8A90> paths;                               // +0x14
};
typedef std::list<cFerryRoute_006D8A90> FerryRouteList_006D8A90;

class cSC4TrafficSimulator_006D8A90
{
public:
	cRoadSegment_006D8A90 *GetNetworkInfo(int network, int x, int z);   // 0x0070FB30
	const cTrafficCell_006D8A90 &GetCell(int x, int z) const { return cells[(x << 8) | z]; }

	char pad_0x00[0x58];
	cTrafficCell_006D8A90 *cells;                                       // +0x58
	char pad_0x5c[0x104 - 0x5c];
	FerryRouteList_006D8A90 ferryRouteList;                             // +0x104
	char pad_0x108[0xc50 - 0x108];
	uint32_t maxStartDistance;                                 // +0xc50
	char pad_0xc54[0xc78 - 0xc54];
	float startingCosts[9];                                    // +0xc78, by travel type
};

class cISC4Lot_006D8A90;
class cISC4LotManager_006D8A90
{
public:
	virtual void vfn_0x00_006D8A90(); virtual void vfn_0x04_006D8A90(); virtual void vfn_0x08_006D8A90(); virtual void vfn_0x0c_006D8A90();
	virtual void vfn_0x10_006D8A90(); virtual void vfn_0x14_006D8A90();
	virtual cISC4Lot_006D8A90 *GetLot(int x, int z, bool unknown);      // +0x18
};
extern cISC4LotManager_006D8A90 *DAT_00b43d08_006D8A90;
extern int gNetworkOfTravelType_006DA060_006D8A90[];                        // 0x00AB20F8
extern const bool DAT_00ab2128_006D8A90[];                                  // by road type: a lot can start there
// Entry sides open to a start node: 0 west, 1 north, 2 east, 3 south.
extern const bool DAT_00ab21d8_006D8A90[4];                                 // all
extern const bool DAT_00ab21dc_006D8A90[4];                                 // west
extern const bool DAT_00ab21e0_006D8A90[4];                                 // north
extern const bool DAT_00ab21e4_006D8A90[4];                                 // east
extern const bool DAT_00ab21e8_006D8A90[4];                                 // south

class cSC4PathFinder_006D8A90
{
private:
	bool CreateStartNodes();                                      // 0x006D8A90
	float Heuristic(int x, int z);
	bool IsInCity_006D8A90(int x, int z) const { return (uint32_t)x < sizeX && (uint32_t)z < sizeZ; }

	char pad_0x00[0x0c];
	cSC4TrafficSimulator_006D8A90 *trafficSimulator;                    // +0x0c
	cTripNode_006D8A90 *lastNode;                                       // +0x10
	float heuristicWeight;
	cRect_006D8A90 startArea;                                           // +0x18
	cRect_006D8A90 goalArea;                                            // +0x28
	cRect_006D8A90 searchArea;                                          // +0x38
	cRect_006D8A90 excludedArea;                                        // +0x48
	char pad_0x58[8];
	float tripLength;                                          // +0x60
	uint16_t travelTypes;
	uint16_t startTravelTypes;                                 // +0x66
	char pad_0x68[0x90 - 0x68];
	float *startingCosts;                                      // +0x90
	float costLimits[9];                                       // +0x94, by travel type
	uint32_t sizeX;                                                 // +0xb8
	uint32_t sizeZ;
	char pad_0xc0[0x10c - 0xc0];
	int *xDistanceBase;                                        // +0x10c, distance of a column to the goal, from -1
	int *zDistanceBase;
	cTripNodeQueue_006D8A90 queue;                                      // +0x114
	cTripNodeHashMap_006D8A90 nodes;                                    // +0x128
};

// 0x006D6160; compiled alone, this body gives the bytes of the game's copy. Name from its use in matched 0x006D8FA0.
inline float cSC4PathFinder_006D8A90::Heuristic(int x, int z)
{
	if (searchArea.Contains(x, z))
		return 0.0f;
	return (float)(xDistanceBase[x] + zDistanceBase[z]);
}
#pragma code_seg(".text$006D8A90")
bool cSC4PathFinder_006D8A90::CreateStartNodes()
{
	const float *costs = startingCosts;
	if (!costs)
		costs = trafficSimulator->startingCosts;
	uint32_t distance = 1;
	bool hasStart = false;
	bool isLot = false;
	const bool *openSides;
	if (!IsInCity_006D8A90(startArea.left, startArea.top))
	{
		if (startArea.left < 0)
			openSides = DAT_00ab21dc_006D8A90;
		else if (startArea.left >= (int)sizeX)
			openSides = DAT_00ab21e4_006D8A90;
		else if (startArea.top < 0)
			openSides = DAT_00ab21e0_006D8A90;
		else
			openSides = DAT_00ab21e8_006D8A90;
	}
	else
	{
		openSides = DAT_00ab21d8_006D8A90;
		if (DAT_00b43d08_006D8A90->GetLot(startArea.left, startArea.top, false))
			isLot = true;
	}

	cRect_006D8A90 ring = startArea;
	for (; distance <= trafficSimulator->maxStartDistance; ++distance)
	{
		cBorderCellIterator_006D8A90 cells;
		ring.Grow(1);
		if (ring.left < 0)
			ring.left = 0;
		if (ring.top < 0)
			ring.top = 0;
		if (ring.right >= (int)sizeX)
			ring.right = sizeX - 1;
		if (ring.bottom >= (int)sizeZ)
			ring.bottom = sizeZ - 1;
		cells.SetArea(ring);
		int x, z;
		while (cells.GetNext(&x, &z))
		{
			// only cells straight across from the start area
			if ((x >= startArea.left && x <= startArea.right) || (z >= startArea.top && z <= startArea.bottom))
			{
				for (int network = 0; network < 6; ++network)
				{
					const cRoadSegment_006D8A90 *road = trafficSimulator->GetNetworkInfo(network, x, z);
					if (road && (!isLot || DAT_00ab2128_006D8A90[road->roadType]))
					{
						const cTrafficCell_006D8A90 &cell = trafficSimulator->GetCell(x, z);
						for (int type = 0; type < 9; ++type)
						{
							if ((startTravelTypes & (1 << type)) && gNetworkOfTravelType_006DA060_006D8A90[type] == network)
							{
								for (int side = 0; side < 4; ++side)
								{
									if (openSides[side] && (cell.connections[type] & (0xf << (side * 4))))
									{
										cTripNode_006D8A90 *node = nodes.GetNode(MakeStartNodeKey_006D8A90(x, z, side, type));
										node->cost = costs[type];
										node->score = Heuristic(x, z) * heuristicWeight + node->cost;
										node->isClosed = false;
										node->isQueued = true;
										node->previous = 0;
										node->entrySide = side;
										queue.Push(node);
										hasStart = true;
									}
								}
							}
						}
					}
				}
			}
		}
	}

	if (!hasStart && !IsInCity_006D8A90(startArea.left, startArea.top))
	{
		for (FerryRouteList_006D8A90::iterator ferry = trafficSimulator->ferryRouteList.begin(), lastFerry = trafficSimulator->ferryRouteList.end(); ferry != lastFerry; ++ferry)
		{
			for (std::list<cFerryPath_006D8A90>::iterator path = ferry->paths.begin(), lastPath = ferry->paths.end(); path != lastPath; ++path)
			{
				if (path->from.x == startArea.left && path->from.z == startArea.top)
				{
					for (int type = 0; type < 9; ++type)
					{
						if ((startTravelTypes & (1 << type)) && (ferry->travelTypes & (1 << type)))
						{
							cTripNode_006D8A90 *node = nodes.GetNode(MakeStartNodeKey_006D8A90(ferry->x, ferry->z, 0, type));
							node->cost = costs[type] + path->cost;
							node->score = Heuristic(ferry->x, ferry->z) * heuristicWeight + node->cost;
							node->isClosed = false;
							node->isQueued = true;
							node->previous = 0;
							node->entrySide = 0;
							queue.Push(node);
							hasStart = true;
						}
					}
				}
			}
		}
	}
	return hasStart;
}
#pragma code_seg()
