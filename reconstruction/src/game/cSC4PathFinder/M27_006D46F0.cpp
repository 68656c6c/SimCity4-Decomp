// cSC4PathFinder::FindPath: searches the cheapest way from the trip's start to a destination, one node per cell, entry side
// and travel type. Returns kPathFound, kPathNotFound or, when the time for one call is used up, kPathOutOfTime (the next call goes on).
#include "cRZString.h"
#include "cSC4ResponseCurve.h"
#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"

// How many nodes are handled between two looks at the clock, adapted to how long they take.
struct cWorkTuning
{
	cWorkTuning() : step(0x400), balance(0) {}
	uint32_t step;
	int balance;
};
__int64 ReadTimeStamp();
extern float DAT_00b0a83c;                                         // processor clocks per millisecond
class cTimeLimit
{
public:
	// Both bodies are visible in the original: FindPath keeps the counter behind mEnd in a register across the call of IsOver
	// and knows at its early returns that the counter is still 0. With declarations only it reloads it (0.279).
	// They are not uint8_t-verified: the original reads the clock with rdtsc in place, ReadTimeStamp() stands for it here.
	// codegen-only: noinline, the original calls both.
	__declspec(noinline) cTimeLimit(int milliseconds) { mEnd = ReadTimeStamp() + (__int64)(milliseconds * DAT_00b0a83c); }   // 0x0068BF50
	__declspec(noinline) bool IsOver() { return mEnd - ReadTimeStamp() < 0; }                                               // 0x0068BF80
private:
	__int64 mEnd;
};
class cWorkTimer
{
public:
	cWorkTimer(int milliseconds, cWorkTuning *tuning)
		: mLimit(milliseconds), mCount(0), mStep(tuning->step), mIsOver(false), mTuning(tuning) {}
	~cWorkTimer()                                              // 0x0068B960
	{
		int looks = mCount >> 10;
		if (looks != 0)
		{
			if (looks > 20)
			{
				mTuning->balance++;
				if (mTuning->balance >= 16)
				{
					mTuning->balance = 0;
					if (mTuning->step > 1)
						mTuning->step >>= 1;
				}
			}
			else if (looks < 5)
			{
				mTuning->balance--;
				if (mTuning->balance <= -4)
				{
					mTuning->balance = 0;
					if (mTuning->step < 0x400)
						mTuning->step *= 2;
				}
			}
		}
	}
	bool Tick()
	{
		mCount += mStep;
		return (mCount & 0x3ff) == 0 && mLimit.IsOver();
	}
private:
	cTimeLimit mLimit;
	uint32_t mCount;                                           // +0x08
	uint32_t mStep;
	bool mIsOver;                                              // +0x10
	cWorkTuning *mTuning;
};

extern cSC4ResponseCurve DAT_00b4b2f0;                             // factor of a cost by traffic: 1 / speed factor (0x007170C0)
extern bool DAT_00b4b100[];                                        // by travel type: traffic slows it down
extern float DAT_00b4b110[][13];                                   // cost of a cell by travel type and road type
extern int DAT_00ab20d8[4];                                        // step in x by side
extern int DAT_00ab20e8[4];                                        // step in z by side
extern int gNetworkOfTravelType_006DA060[];                        // 0x00AB20F8
extern bool DAT_00ab211c[];                                        // by travel type: may not leave through the entry sides
extern bool DAT_00ab2138[];                                        // by road type

// Side of the cell on which the neighbour lies, in the order of the two step tables.
inline uint8_t GetSide(int x, int z, int neighbourX, int neighbourZ)
{
	if (neighbourX < x)
		return 0;
	if (neighbourX > x)
		return 2;
	return neighbourZ >= z ? 3 : 1;
}
inline uint16_t MakeCellKey(uint8_t x, int z) { return (x << 8) | z; }

// The first node of a bucket, and the one after a node, in the order of the buckets.
inline cSC4PathFinder::TripNode *GetFirstNode(const cSC4PathFinder::TripNodeHashMap &nodes)
{
	for (cSC4PathFinder::TripNode *const *bucket = nodes.buckets; bucket < nodes.bucketsEnd; ++bucket)
	{
		if (*bucket)
			return *bucket;
	}
	return 0;
}
inline cSC4PathFinder::TripNode *GetNextNode(const cSC4PathFinder::TripNodeHashMap &nodes, const cSC4PathFinder::TripNode *node)
{
	if (node->nextInBucket)
		return node->nextInBucket;
	for (cSC4PathFinder::TripNode *const *bucket = &nodes.buckets[node->bucket + 1]; bucket < nodes.bucketsEnd; ++bucket)
	{
		if (*bucket)
			return *bucket;
	}
	return 0;
}
#define SC4_ASSERT(name, c) typedef char sc4_assert_##name[(c) ? 1 : -1]
SC4_ASSERT(timer, sizeof(cWorkTimer) == 0x18);

#pragma code_seg(".text$006D6040")
// Visible in the original: FindPath goes on using ecx after the call.
void cSC4PathFinder::SetupDistanceTables()
{
	int left = endRect.left;
	int right = endRect.right;
	int endX = cellCountX + 1;
	int x;
	for (x = -1; x < left; ++x)
		distanceX[x] = left - x;
	for (; x <= right; ++x)
		distanceX[x] = 0;
	for (; x < endX; ++x)
		distanceX[x] = x - right;

	int top = endRect.top;
	int bottom = endRect.bottom;
	int endZ = cellCountZ + 1;
	int z;
	for (z = -1; z < top; ++z)
		distanceZ[z] = top - z;
	for (; z <= bottom; ++z)
		distanceZ[z] = 0;
	for (; z < endZ; ++z)
		distanceZ[z] = z - bottom;
}
#pragma code_seg()

#pragma code_seg(".text$006D91B0")
cISC4PathFinder::FindPathResult cSC4PathFinder::FindPath()
{
	static cWorkTuning sTuning;                                // 0x00B49B34, guard 0x00B49B3C
	cWorkTimer timer(maxWorkTime, &sTuning);

	trafficArrived = 0;
	bool keepsNodes = (tripFlags & kTripKeepsNodes) != 0;
	bool usesParking = (tripFlags & kTripUsesParking) != 0;
	if (!usesParking)
	{
		parkingX = -2;
		parkingZ = -2;
	}

	const float *costs = startingCosts;
	if (!costs)
		costs = trafficSimulator->startingCosts[0];
	for (int type = 0; type < 9; ++type)
		costLimits[type] = costs[type] + tripLength;

	if (!resume)
	{
		if (!keepsNodes)
		{
			excludedRect.Set(-2, -2, -2, -2);
			ReleasePathNodes();
		}
		lastNode = 0;
		for (int type = 0; type < 9; ++type)
			rejectedNodes[type] = 0;
		rejectedTypes = 0;
	}

	const std::vector<std::vector<uint32_t> > &transitSwitches = trafficSimulator->transitSwitchGrid->GetGridData();
	trafficSimulator->field_0x700->GetGridData();
	uint16_t allowedTypes = travelTypes;
	bool isRestricted = trafficSimulator->strikeState == 1;
	if (isRestricted)
		allowedTypes &= 0x33;
	bool ignoresFerries = (tripFlags & kTripIgnoresFerries) != 0;

	if (!resume)
	{
		nearStartRect = startRect;
		nearStartRect.Inflate(4);
		switch (destinationFilter)
		{
		default:
			SetupDistanceTables();
			heuristicWeight = 1.0f;
			break;
		case kDestinationRect:
			SetupDistanceTables();
			heuristicWeight = trafficSimulator->heuristicWeight;
			break;
		case kDestinationStandard:
			heuristicWeight = trafficSimulator->heuristicWeight;
			if (!FindNearestStandardDest())
				return kPathNotFound;
			SetupDistanceTables();
			if (keepsNodes)
				RecalculateNodeScores();
			break;
		}
		if (startTravelTypes == 0)
			return kPathNotFound;
		if (!keepsNodes && !CreateStartNodes())
			return kPathNotFound;
	}

	std::vector<std::vector<float> > *trafficGrids[6];
	for (int network = 0; network < 6; ++network)
		trafficGrids[network] = &trafficSimulator->trafficGrids[network]->GetGridData();
	resume = false;

	while (!queue.IsEmpty())
	{
		TripNode *node = queue.Pop();
		uint8_t nodeType = node->travelType;
		int x = node->x;
		int z = node->z;
		bool isInCity = IsInCity(x, z);
		int type = nodeType;
		bool isBlocked = !trafficSimulator->canReachDestination[type];
		if (!isBlocked && isInCity)
		{
			const cSC4TrafficSimulator::NetworkInfo *road = trafficSimulator->GetNetworkInfo(gNetworkOfTravelType_006DA060[type], x, z);
			if (road)
				isBlocked = !DAT_00ab2138[road->networkType];
		}
		if (!isInCity || transitSwitches[x][z] == 0)
		{
			if (AtGoal(x, z, type, isBlocked))
			{
				lastNode = node;
				queue.Push(node);
				DoSuccessfulTrip();
				return kPathFound;
			}
		}
		if (isInCity)
		{
			const cSC4TrafficSimulator::CellConnections &cell = trafficSimulator->GetCellConnections(x, z);
			uint32_t exits = (cell.connections[type] >> (node->entryEdge * 4)) & 0xf;
			uint32_t transfers = cell.transfers[type];
			bool checksTurns = gNetworkOfTravelType_006DA060[type] == 1 && node->previous;
			if (DAT_00ab211c[type] && node->previous)
				exits &= ~((1 << node->previous->entryEdge) | (1 << node->entryEdge));

			for (int side = 0; side < 4; ++side)
			{
				if (exits & 1)
				{
					int nextX = DAT_00ab20d8[side] + x;
					int nextZ = DAT_00ab20e8[side] + z;
					uint8_t network = gNetworkOfTravelType_006DA060[type];
					if (IsInCity(nextX, nextZ))
					{
						uint8_t entryEdge = GetSide(nextX, nextZ, x, z);
						const cSC4TrafficSimulator::NetworkInfo *road = trafficSimulator->GetNetworkInfo(network, nextX, nextZ);
						if (road)
						{
							if (!checksTurns || (cell.turns[node->entryEdge] & (1 << (node->previous->entryEdge + side * 4))))
							{
								float cost = DAT_00b4b110[type][road->networkType];
								if (DAT_00b4b100[type])
								{
									float traffic = (*trafficGrids[network])[nextX][nextZ] * road->trafficScale;
									cost *= DAT_00b4b2f0.GetOutputValue(traffic);
								}
								AddTripNode(nextX, nextZ, entryEdge, nodeType, cost + road->extraCost, node, costLimits[type], false);
							}
						}
						else
						{
							uint32_t transitSwitch = transitSwitches[nextX][nextZ];
							if (transitSwitch)
							{
								float cost = trafficSimulator->TransitSwitchEntryCost(transitSwitch);
								AddTripNode(nextX, nextZ, entryEdge, nodeType, cost, node, costLimits[type], false);
							}
						}
					}
					else
					{
						uint8_t entryEdge = GetSide(x, z, nextX, nextZ);
						AddTripNode(x, z, entryEdge, nodeType, node->score - node->cost, node, costLimits[type], true);
					}
				}

				uint16_t otherType = transfers & 0xf;
				if (otherType != 0xf && (allowedTypes & (1 << otherType)))
				{
					int nextX = DAT_00ab20d8[side] + x;
					int nextZ = DAT_00ab20e8[side] + z;
					uint8_t network = gNetworkOfTravelType_006DA060[otherType];
					uint8_t entryEdge = GetSide(nextX, nextZ, x, z);
					uint32_t transitSwitch = transitSwitches[nextX][nextZ];
					if (transitSwitch)
					{
						float cost = trafficSimulator->TransitSwitchEntryCost(transitSwitch);
						AddTripNode(nextX, nextZ, entryEdge, otherType, cost, node, costLimits[otherType], false);
					}
					else
					{
						const cSC4TrafficSimulator::NetworkInfo *road = trafficSimulator->GetNetworkInfo(network, nextX, nextZ);
						if (road)
						{
							float cost = DAT_00b4b110[otherType][road->networkType];
							if (DAT_00b4b100[otherType])
							{
								float traffic = (*trafficGrids[network])[nextX][nextZ] * road->trafficScale;
								cost *= DAT_00b4b2f0.GetOutputValue(traffic);
							}
							AddTripNode(nextX, nextZ, entryEdge, otherType, cost + road->extraCost, node, costLimits[otherType], false);
						}
					}
				}
				exits >>= 1;
				transfers >>= 4;
			}

			uint8_t cellFlags = cell.flags;
			if (cellFlags)
			{
				if (cellFlags & cSC4TrafficSimulator::CellConnections::kHasTunnel)
				{
					std::hash_map<uint16_t, cSC4TrafficSimulator::TunnelInfo>::iterator tunnel = trafficSimulator->tunnels.find(MakeCellKey(x, z));
					if (tunnel != trafficSimulator->tunnels.end() && (tunnel->second.travelTypes & (1 << type)))
						AddTripNode(tunnel->second.x, tunnel->second.z, node->entryEdge, nodeType, tunnel->second.costs[type], node, costLimits[type], false);
				}
				if (!isRestricted)
				{
					if (cellFlags & cSC4TrafficSimulator::CellConnections::kHasSubwayChange)
					{
						uint16_t otherType = nodeType == 6 ? 0 : 6;
						for (int side = 0; side < 4; ++side)
						{
							if ((uint16_t)(cell.connections[type] >> (node->entryEdge * 4)))
								AddTripNode(x, z, side, otherType, 0.0f, node, costLimits[otherType], false);
						}
					}
					if (!ignoresFerries && (cellFlags & cSC4TrafficSimulator::CellConnections::kHasFerry))
					{
						std::hash_map<uint16_t, std::list<cSC4TrafficSimulator::FerryTerminal>::iterator>::iterator found = trafficSimulator->ferryTerminals.find(MakeCellKey(x, z));
						if (found != trafficSimulator->ferryTerminals.end())
						{
							cSC4TrafficSimulator::FerryTerminal &ferry = *found->second;
							if (ferry.travelTypes & (1 << type))
							{
								for (std::list<cSC4TrafficSimulator::FerryTerminalLink>::iterator link = ferry.terminalLinks.begin(), last = ferry.terminalLinks.end(); link != last; ++link)
									AddTripNode(link->x, link->z, 0, nodeType, link->cost, node, costLimits[type], false);
								for (std::list<cSC4TrafficSimulator::FerryNeighborConnectionLink>::iterator path = ferry.neighborLinks.begin(), last = ferry.neighborLinks.end(); path != last; ++path)
								{
									uint8_t entryEdge = GetSide(path->insideX, path->insideZ, path->outsideX, path->outsideZ);
									AddTripNode(path->insideX, path->insideZ, entryEdge, nodeType, path->cost, node, costLimits[type], true);
								}
							}
						}
					}
				}
			}

			if (usesParking && x == parkingX && z == parkingZ)
			{
				int16_t nextX = DAT_00ab20d8[parkingEdge] + x;
				int16_t nextZ = DAT_00ab20e8[parkingEdge] + z;
				bool isOutside = !IsInCity(nextX, nextZ);
				uint8_t entryEdge = GetSide(nextX, nextZ, x, z);
				AddTripNode(nextX, nextZ, entryEdge, 1, 0.0f, node, costLimits[type], isOutside);
			}
		}
		node->isClosed = true;
		node->isQueued = false;
		if (maxWorkTime && timer.Tick())
		{
			resume = true;
			return kPathOutOfTime;
		}
	}

	if ((tripFlags & kTripGoesNearest) && destinationFilter == kDestinationRect && route)
	{
		TripNode *node = GetFirstNode(nodes);
		if (node)
		{
			TripNode *best = node;
			float bestDistance = DistanceToRectangle(node->x, node->z, endRect);
			for (node = GetNextNode(nodes, node); node; node = GetNextNode(nodes, node))
			{
				float distance = DistanceToRectangle(node->x, node->z, endRect);
				if (distance < bestDistance)
				{
					bestDistance = distance;
					best = node;
				}
			}
			lastNode = best;
			DoSuccessfulTrip();
			return kPathFound;
		}
	}
	return kPathNotFound;
}
#pragma code_seg()

class cSC4NeighborConnection_006D46F0
{
public:
  void GetConnectionCell(uint32_t *x, uint32_t *z);
  void GetRegionCellOnOtherSideOfConnection(uint32_t *x, uint32_t *z);
  void SetVisitedThisCycle(bool isVisited);
  void SetIsActive(bool isActive);

  char unknown_0x00[0x28];
  uint32_t connectionCellX;
  uint32_t connectionCellZ;
  uint32_t otherSideCellX;
  uint32_t otherSideCellZ;
  unsigned char flags;
};

#pragma code_seg(".text$006D46F0")
void cSC4NeighborConnection_006D46F0::GetConnectionCell(uint32_t *x, uint32_t *z)
{
  *x = connectionCellX;
  *z = connectionCellZ;
}
#pragma code_seg(".text$006D4710")
void cSC4NeighborConnection_006D46F0::GetRegionCellOnOtherSideOfConnection(uint32_t *x, uint32_t *z)
{
  *x = otherSideCellX;
  *z = otherSideCellZ;
}
#pragma code_seg(".text$006D4740")
void cSC4NeighborConnection_006D46F0::SetVisitedThisCycle(bool isVisited)
{
  if (isVisited) {
    flags = flags | 1;
    return;
  }
  flags = flags & 0xfe;
}
#pragma code_seg(".text$006D4770")
void cSC4NeighborConnection_006D46F0::SetIsActive(bool isActive)
{
  if (!isActive) {
    flags = flags | 2;
    return;
  }
  flags = flags & 0xfd;
}

class cSC4Region_006D4790
{
public:
  cRZString *GetDirectoryName();

  char unknown_0x00[0x20];
  cRZString directoryName;
};

#pragma code_seg(".text$006D4790")
cRZString *cSC4Region_006D4790::GetDirectoryName()
{
  return &directoryName;
}
#pragma code_seg(".text$006D4820")
void __fastcall FUN_006d4820(int arg1, int _edx, uint32_t *arg2)
{
  *arg2 = *(uint32_t *)(arg1 + 0xc);
  arg2[1] = *(uint32_t *)(arg1 + 0x10);
  arg2[2] = *(uint32_t *)(arg1 + 0xc);
  arg2[3] = *(uint32_t *)(arg1 + 0x10);
  return;
}
#pragma code_seg(".text$006D5050")
uint32_t  FUN_006d5050()
{
  return 0xaa3fe6bc;
}
#pragma code_seg(".text$006D5CF0")
uint32_t __fastcall FUN_006d5cf0(int arg1, int _edx, uint32_t arg2, uint32_t arg3)
{
  if ((arg2 < *(uint32_t *)(arg1 + 0xb8)) && (arg3 < *(uint32_t *)(arg1 + 0xbc))) {
    return 1;
  }
  return 0;
}
#pragma code_seg(".text$006D6CF0")
void cSC4PathFinder::SetFlag(TripSettings flag)
{
  tripFlags = tripFlags | flag;
}
#pragma code_seg(".text$006D6D00")
void cSC4PathFinder::ClearFlag(TripSettings flag)
{
  tripFlags = tripFlags & ~flag;
}
#pragma code_seg(".text$006D6D40")
void cSC4PathFinder::SetDestinationFlag(DestinationFlag flag)
{
  destinationFlags = destinationFlags | flag;
}
#pragma code_seg(".text$006D6D60")
void cSC4PathFinder::ClearDestinationFlag(DestinationFlag flag)
{
  destinationFlags = destinationFlags & ~flag;
}
#pragma code_seg(".text$006D6DB0")
void cSC4PathFinder::ClearTravelTypeFlag(uint32_t flag)
{
  travelTypes = travelTypes & ~flag;
  startTravelTypes = startTravelTypes & ~flag;
}
#pragma code_seg(".text$006D6E90")
float cSC4PathFinder::GetTripLength()
{
  return tripLength;
}
#pragma code_seg(".text$006D6EA0")
void cSC4PathFinder::GetEndCell(int32_t &x, int32_t &z) const
{
  x = endCellX;
  z = endCellZ;
}
#pragma code_seg()
