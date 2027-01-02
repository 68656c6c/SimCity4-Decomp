#ifndef SC4_CSC4PATHFINDER_H
#define SC4_CSC4PATHFINDER_H
// cSC4PathFinder (0x3160 bytes): searches the cheapest way of a trip through the traffic network of the city, and over the connections to the
// neighbor cities. SC4000/SC4Sim/source/SC4PathFinder.cpp in the Mac builds, which give the names of the class, of its functions, of TripNode,
// TripNodeHashMap and TripNodePriorityQueue and of their functions, if nothing else is said. Order of the virtual functions: class table 0x00AB2150.
// The names of the fields are ours. They are shown by the constructor (0x006D89C0) and the functions named beside them.
#include <stddef.h>
#include <vector>
#include "SC4Rect.h"
#include "cISC4PathFinder.h"

class cISC4OccupantFilter;
class cISCPropertyHolder;
class cSC4TrafficSimulator;

class cSC4PathFinder : public cISC4PathFinder
{
public:
	// A cell as the search reaches it: through one edge, with one travel type. 0x24 bytes.
	struct TripNode
	{
		uint32_t key;             // +0x00, see ParseTripLocation()
		TripNode *previous;
		float cost;               // +0x08, from the start to here
		float score;              // +0x0c, cost and the estimate for the rest; the queue is ordered by it
		bool isQueued;            // +0x10
		bool isClosed;
		uint8_t entryEdge;        // +0x12, 0 west, 1 north, 2 east, 3 south
		uint8_t travelType;       // +0x13
		int16_t x;                // +0x14
		int16_t z;
		TripNode *nextInBucket;   // +0x18
		uint32_t bucket;          // +0x1c
		uint32_t queueIndex;      // +0x20
	};

	// Binary heap, the lowest score is at index 1. 0x14 bytes.
	class TripNodePriorityQueue
	{
	public:
		TripNodePriorityQueue() : count(0)
		{
			nodes.assign(100, 0);
			lastIndex = nodes.size() - 1;
			nodes[0] = 0;
		}
		TripNode *Pop();                   // 0x006D6380
		void Push(TripNode *node);         // 0x006D88B0
		void UpdateNode(TripNode *node);   // 0x006D6460, moves a node whose score became lower
		bool IsEmpty() const { return count == 0; }   // our name

		std::vector<TripNode *> nodes;
		uint32_t count;                    // +0x0c
		uint32_t lastIndex;                // +0x10, the highest one that nodes has room for
	};

	// All nodes of a search by their key. They stand in blocks, which are kept for the next search. 0x3038 bytes.
	class TripNodeHashMap
	{
	public:
		enum { kBucketCount = 0xc07, kNodesPerBlock = 0x1000 };   // our names

		// A place in the blocks. Its name, Next() and GetBegin() are ours: RecalculateNodeScores() walks over all nodes in this way.
		struct Iterator
		{
			Iterator() {}
			Iterator(TripNode *first, TripNode *last, int32_t index)
			{
				block = index;
				node = first;
				blockEnd = last;
			}
			TripNode *Next(const TripNodeHashMap &map)
			{
				if (node == map.end.node)
					return 0;
				if (node != blockEnd)
					return node++;
				node = map.blocks[++block];
				blockEnd = node + kNodesPerBlock;
				if (node != map.end.node)
					return node++;
				return 0;
			}

			TripNode *node;
			TripNode *blockEnd;
			int32_t block;
		};

		TripNodeHashMap();                 // 0x006D7690
		~TripNodeHashMap();                // 0x006D6BD0
		TripNode *GetNode(uint32_t key);   // 0x006D7730, makes the node if there is none
		void Clear();                      // expanded in ReleasePathNodes() (0x006D6730)
		Iterator GetBegin() const
		{
			TripNode *first = blocks[0];
			return Iterator(first, first + kNodesPerBlock, 0);
		}

		TripNode **bucketsEnd;
		TripNode *buckets[kBucketCount];   // +0x0004
		std::vector<TripNode *> blocks;    // +0x3020
		Iterator end;                      // +0x302c, where the next node goes
	};

	cSC4PathFinder();   // 0x006D89C0
	virtual ~cSC4PathFinder();   // 0x006D6CA0; slot 33 is 0x006D7050, which calls it

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006D5D20
	virtual uint32_t AddRef();   // 0x004BDF00
	virtual uint32_t Release();   // 0x006D61B0
	virtual bool Init();   // 0x006D78B0
	virtual bool Shutdown();   // 0x006D5D50
	virtual void SetFlag(TripSettings flag);   // 0x006D6CF0
	virtual void ClearFlag(TripSettings flag);   // 0x006D6D00
	virtual void ClearAllFlags();   // 0x006D6D20
	virtual void SetRouteInfo(std::deque<RouteData> *newRoute);   // 0x00407AD0
	virtual void SetTripDestinationFilter(TripDestinationFilter filter);   // 0x006D6D30
	virtual void SetDestinationFlag(DestinationFlag flag);   // 0x006D6D40
	virtual void ClearDestinationFlag(DestinationFlag flag);   // 0x006D6D60
	virtual void ClearAllDestinationFlags();   // 0x006D6D80
	virtual void SetTravelTypeFlag(uint32_t flag, bool canStart);   // 0x006D6D90
	virtual void ClearTravelTypeFlag(uint32_t flag);   // 0x006D6DB0
	virtual void ClearAllTravelTypeFlags();   // 0x006D6DD0
	virtual void SetStartingCostArray(float *costs);   // 0x006D6DE0
	virtual void SetMaxTripLength(float length);   // 0x006D6DF0
	virtual void SetTrafficDensity(uint32_t density);   // 0x006D6E00
	virtual void SetStartRect(SC4Rect<int32_t> rect);   // 0x006D6E10
	virtual void SetEndRect(SC4Rect<int32_t> rect);   // 0x006D6E40
	virtual void SetMaxWorkTime(uint32_t milliseconds);   // 0x006D6E70
	virtual void Reset();   // 0x006D6E80
	virtual FindPathResult FindPath();   // 0x006D91B0
	virtual uint32_t GetTrafficArrived();   // 0x00698CE0
	virtual float GetTripLength();   // 0x006D6E90
	virtual float GetTripLengthScaledForDisplay();   // 0x006D6030
	virtual void GetEndCell(int32_t &x, int32_t &z) const;   // 0x006D6EA0
	virtual uint8_t GetLastTravelType() const;   // 0x006D6EC0
	virtual void ApplyTraffic(TrafficApplicationStyle style);   // 0x006DA060
	virtual bool WasTripReversible();   // 0x006D61E0
	virtual void ReleasePathNodes();   // 0x006D6730
	virtual void GetCompressedRoute(std::vector<uint8_t> &compressedRoute, uint32_t &travelTypes);   // 0x006D7070

	// The key of a node, from the lowest bits: z and x (8 each), travel type (8), entry edge (2), entry edge of the node before (2); bit 28 is
	// set for a start node, bit 31 for a cell outside the city. Then x and z are the last cell inside, and the entry edge is the edge of that cell
	// which the trip crosses; ParseTripLocation() steps over it. FindPath() passes the cell outside itself in one case, a trip that goes on by car from
	// its parking cell (0x006D9C7C).
	static void ParseTripLocation(uint32_t key, uint8_t &travelType, int16_t &x, int16_t &z);   // 0x006D5DF0
	// The edge of the cell x, z on the side of the cell toX, toZ: 0 west, 1 north, 2 east, 3 south.
	static uint8_t EdgeTo(int32_t x, int32_t z, int32_t toX, int32_t toZ);   // 0x006D6000

	bool AtGoal(int32_t x, int32_t z, int32_t travelType, bool isBlocked);   // 0x006D7960
	bool CheckDestinationCapacity(cISCPropertyHolder *destination, uint8_t wealth);   // 0x006D5D80
	bool FindNearestStandardDest();   // 0x006D7E50, sets endRect; the address is assigned by us
	bool CreateStartNodes();   // 0x006D8A90
	void SetupDistanceTables();   // 0x006D6040, the address is assigned by us
	void RecalculateNodeScores();   // 0x006D6780, the address is assigned by us
	void DoSuccessfulTrip();   // 0x006D8710
	void AddTripNode(int32_t x, int32_t z, uint8_t entryEdge, uint8_t travelType, float cost, TripNode *previous, float limit, bool isOutside);   // 0x006D8FA0
	float DistanceToRectangle(int32_t x, int32_t z, SC4Rect<int32_t> rect);   // 0x006D5E50
	float EstimateCost(int32_t x, int32_t z);   // 0x006D6160, our name: distance to endRect, 0 near the start
	bool IsInCity(int32_t x, int32_t z) const { return (uint32_t)x < cellCountX && (uint32_t)z < cellCountZ; }   // 0x006D5CF0, our name

	bool isInitialized;                           // +0x04, Init()
	uint32_t refCount;                            // +0x08
	cSC4TrafficSimulator *trafficSimulator;       // +0x0c, set by its CreatePathFinder() (0x0070D860)
	TripNode *lastNode;                           // +0x10, the end of the way that was found; its previous nodes lead back to the start
	float heuristicWeight;                        // +0x14, of the estimate in the score of a node
	SC4Rect<int32_t> startRect;                   // +0x18, SetStartRect()
	SC4Rect<int32_t> endRect;                     // +0x28, SetEndRect(), or FindNearestStandardDest()
	SC4Rect<int32_t> nearStartRect;               // +0x38, startRect and four cells around it, FindPath()
	SC4Rect<int32_t> excludedRect;                // +0x48, for a start outside the city: the cells outside on that side, no destination there, FindNearestStandardDest()
	int32_t endCellX, endCellZ;                   // +0x58, GetEndCell()
	float tripLength;                             // +0x60, the longest one allowed before the search, that of the way after it
	uint16_t travelTypes;                         // +0x64, one bit for each travel type, SetTravelTypeFlag()
	uint16_t startTravelTypes;                    // +0x66, those with which the trip may start
	uint32_t trafficDensity;                      // +0x68, SetTrafficDensity()
	uint32_t trafficArrived;                      // +0x6c, GetTrafficArrived()
	uint32_t tripFlags;                           // +0x70, TripSettings
	std::deque<RouteData> *route;                 // +0x74, SetRouteInfo()
	uint32_t field_0x78;                          // set to 0 by the constructor
	uint32_t pad_0x7c;
	TripDestinationFilter destinationFilter;      // +0x80
	uint8_t destinationFlags;                     // +0x84, DestinationFlag
	cISC4OccupantFilter *occupantFilter;          // +0x88, for kDestinationOccupant, AtGoal()
	uint32_t destinationWealth;                   // +0x8c, number of the destination flag that the destination has, CheckDestinationCapacity()
	float *startingCosts;                         // +0x90, SetStartingCostArray()
	float costLimits[9];                          // +0x94, by travel type, FindPath()
	uint32_t cellCountX, cellCountZ;              // +0xb8, size of the city, Init()
	uint32_t maxWorkTime;                         // +0xc0, SetMaxWorkTime()
	bool resume;                                  // +0xc4, the last call of FindPath() ran out of time, the next one goes on
	uint32_t rejectedNodes[9];                    // +0xc8, by travel type: nodes beyond the length limit, AddTripNode()
	uint8_t rejectedTypes;                        // +0xec, travel types with more than 0x40 of them
	int16_t parkingX, parkingZ;                   // +0xee, where the trip changes from the car to another travel type, DoSuccessfulTrip(); -2: nowhere
	uint8_t parkingEdge;                          // +0xf2, the one on the side of the cell before
	std::vector<int32_t> distancesX, distancesZ;  // +0xf4, one more column and row on each side of the city, Init()
	int32_t *distanceX, *distanceZ;               // +0x10c, distance of a column or row to endRect, from -1, SetupDistanceTables()
	TripNodePriorityQueue queue;                  // +0x114
	TripNodeHashMap nodes;                        // +0x128
};

// Checks of some offsets and sizes.
struct cSC4PathFinder_layout
{
	typedef char Node[sizeof(cSC4PathFinder::TripNode) == 0x24 && offsetof(cSC4PathFinder::TripNode, queueIndex) == 0x20 ? 1 : -1];
	typedef char Queue[sizeof(cSC4PathFinder::TripNodePriorityQueue) == 0x14 ? 1 : -1];
	typedef char Map[sizeof(cSC4PathFinder::TripNodeHashMap) == 0x3038 ? 1 : -1];
	typedef char EndCell[offsetof(cSC4PathFinder, endCellX) == 0x58 ? 1 : -1];
	typedef char Wealth[offsetof(cSC4PathFinder, destinationWealth) == 0x8c ? 1 : -1];
	typedef char City[offsetof(cSC4PathFinder, cellCountX) == 0xb8 ? 1 : -1];
	typedef char Parking[offsetof(cSC4PathFinder, parkingX) == 0xee ? 1 : -1];
	typedef char Distances[offsetof(cSC4PathFinder, distanceX) == 0x10c ? 1 : -1];
	typedef char Nodes[offsetof(cSC4PathFinder, nodes) == 0x128 ? 1 : -1];
	typedef char Size[sizeof(cSC4PathFinder) == 0x3160 ? 1 : -1];
};

#endif
