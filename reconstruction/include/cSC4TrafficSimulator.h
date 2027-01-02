#ifndef SC4_CSC4TRAFFICSIMULATOR_H
#define SC4_CSC4TRAFFICSIMULATOR_H

// cSC4TrafficSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// and fields that a source here uses are declared. SC4000/SC4Sim/source/SC4TrafficSimulator.cpp in the Mac builds, which give the names of the nested
// types and of the functions, if nothing else is said. The names of the fields are ours. The constructor is 0x0071F830.
#include <hash_map>
#include <list>
#include <map>
#include <stddef.h>
#include <vector>
#include "SC4Rect.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4PathFinder.h"
#include "cISC4SimGrid.h"
#include "cISC4TrafficSimulator.h"
#include "cRZAutoRefCount.h"

class cISC4Occupant;
class cISC4TrafficSource;
class cSC4LimitTimer;
class cSC4PathFinder;
class cSC4TripData;

// The traffic of one cell, one travel type and one of the two commutes. 0x42 bytes.
class cISC4TrafficSimulator::TrafficEdgeDensity
{
public:
	uint16_t field_0x00[4][4];
	uint16_t total;           // +0x20, GetTravelTimeRatio() (0x007103B0)
	uint16_t flow[4][4];      // +0x22, by the edge towards the start of the trip and the edge towards its end, cSC4PathFinder::ApplyTraffic()
};

class cSC4TrafficSimulator : public cISC4TrafficSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	// What one network has in one cell, GetNetworkInfo().
	struct NetworkInfo
	{
		float trafficScale;       // +0x00, turns traffic into the input of the speed curve, FindPath()
		uint8_t pad_0x04;
		uint8_t networkType;      // +0x05, number in the tables of costs by travel type, FindPath()
		uint8_t network;          // +0x06
		uint8_t flags;            // +0x07, 1: the network has the flag 0x40000, 0x0071A860
		float extraCost;          // +0x08
		uint32_t pad_0x0c[2];
		NetworkInfo *next;        // +0x14, another network in the same cell
	};

	// Where a traveller can go in one cell. 0x2e bytes, the name is ours.
	struct CellConnections
	{
		// Names from the use in FindPath(). kHasSubwayChange: a trip can change here at no cost, from travel type 6 to 0, from any
		// other one to 6 (0x006D99B0).
		enum { kHasSubwayChange = 1, kHasTunnel = 2, kHasFerry = 4 };

		uint16_t connections[9];  // +0x00, by travel type: four bits of exits for each entry edge
		uint16_t transfers[9];    // +0x12, by travel type: for each edge the travel type to change to, 0xf for none
		uint16_t turns[4];        // +0x24, by entry edge: four bits for each exit, one for each entry edge of the node before with which it is allowed
		uint8_t flags;            // +0x2c
		uint8_t pad_0x2d;
	};

	// The other end of a tunnel. 0x2c bytes.
	struct TunnelInfo
	{
		uint8_t x, z;
		uint16_t travelTypes;     // +0x02, one bit for each
		float costs[9];           // +0x04, by travel type
		uint16_t field_0x28;
	};

	// The way from one ferry terminal to another. 0x20 bytes.
	struct FerryTerminalLink
	{
		uint16_t terminal;        // +0x00, key of the other one
		int16_t x, z;             // +0x02, its cell
		uint16_t pad_0x06;
		float cost;               // +0x08
		std::vector<uint8_t> path;
		uint16_t field_0x18[4];
	};

	// The way from a ferry terminal to a cell outside the city. 0x2c bytes.
	struct FerryNeighborConnectionLink
	{
		int16_t outsideX, outsideZ;
		int16_t insideX, insideZ; // +0x04, the last cell in the city
		float cost;               // +0x08
		std::vector<uint8_t> path;
		std::vector<uint8_t> returnPath;
		uint16_t field_0x24[4];
	};

	// 0x20 bytes.
	struct FerryTerminal
	{
		uint8_t firstX, firstZ;   // +0x00, ferryTerminals has it by this cell
		uint8_t secondX, secondZ; // +0x02, a trip from outside the city starts there, CreateStartNodes()
		uint8_t field_0x04[4];
		uint32_t type;            // +0x08
		uint16_t travelTypes;     // +0x0c, one bit for each
		uint16_t pad_0x0e;
		std::list<FerryTerminalLink> terminalLinks;            // +0x10
		std::list<FerryNeighborConnectionLink> neighborLinks;  // +0x14
		uint32_t field_0x18[2];
	};

	// One way through a transit switch. 10 bytes, fields as in 0x00721990.
	struct TransitSwitchRule
	{
		uint8_t kind;
		uint8_t edges[4];
		uint8_t pad_0x05;
		uint16_t from, to;        // +0x06
	};

	// A building where travellers change their travel type. 0x34 bytes, copied by 0x006D6C30.
	struct TransitSwitch
	{
		TransitSwitch() : field_0x18(0.0f) {}

		cISC4Occupant *occupant;
		float traffic;            // +0x04, ApplyTraffic()
		float entryCost;          // +0x08, TransitSwitchEntryCost()
		float capacity;           // +0x0c, TransitSwitchEntryCost()
		uint8_t field_0x10;
		bool field_0x11;
		uint8_t field_0x12, field_0x13;
		float field_0x14;
		float field_0x18;
		std::vector<TransitSwitchRule> rules;   // +0x1c
		uint16_t field_0x28;
		float field_0x2c;
		bool field_0x30;
	};

	struct TrafficNeighborConnection
	{
		uint16_t networkFlags;
		uint16_t cityIndex;
		float commuteCost;        // +0x04, added to the length of a trip that ends there, DoSuccessfulTrip()
	};

	// The trip that is searched, and with what. 0x58 bytes.
	struct StandardTripParams
	{
		enum SearchState { kFindRoute = 0, kFindRouteAgain = 1, kFindReturnRoute = 2 };   // names from PerformPathSearch()

		int32_t x, z;
		cISC4PathFinder *pathFinder;         // +0x08
		cISC4PathFinder *returnPathFinder;
		cRZAutoRefCount<cISC4TrafficSource> source;   // +0x10
		uint8_t pad_0x14[0x45 - 0x14];
		bool keepsNodes;                     // +0x45, the search goes on with the nodes of the one before, SetupTrip()
		uint8_t pad_0x46[2];
		SearchState state;                   // +0x48
		bool resetsPathFinders;              // +0x4c, WorkOnFullTrips()
		bool needsReturnRoute;               // +0x4d
		uint8_t pad_0x4e[2];
		uint32_t maxWorkTime;                // +0x50, in milliseconds
		uint32_t tripKind;                   // +0x54, 0 commute, 1 freight, SetupTrip()
	};

	class TrafficSourceIterator;

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0070D7E0
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	NetworkInfo *GetNetworkInfo(int32_t network, int32_t x, int32_t z) const;   // 0x0070FB30
	TrafficNeighborConnection *GetTrafficNeighborConnection(int32_t x, int32_t z);   // 0x0070F970
	int32_t GetNeighborConnectionInnerCell(int32_t x, int32_t z, int32_t &cellX, int32_t &cellZ);   // 0x0070DDD0, gives the city edge, 0 to 3, or -1; the address is assigned by us
	cISCPropertyHolder *GetNeighborPoolPropertyHolder(int32_t travelType, int32_t x, int32_t z);   // 0x007114E0
	uint32_t GetTripCapacity(cISCPropertyHolder *destination, uint32_t wealth);   // 0x0070DFF0, a free function in the Mac build
	float TransitSwitchEntryCost(unsigned long transitSwitch);   // 0x0071CB20, unsigned long as the key of transitSwitches: the argument itself is passed by reference
	void FindHighwayReturnTile(int32_t &x, int32_t &z, bool flip);   // 0x0070DD30
	void SetupTrip(StandardTripParams &params, cSC4TripData &trip);   // 0x0070EC40
	cISC4PathFinder::FindPathResult PerformPathSearch(StandardTripParams &params, cSC4TripData &trip);   // 0x0071C6C0
	void ApplyRoute(std::vector<uint8_t> &route, uint32_t travellers, SC4Rect<int32_t> startRect, int16_t toX, int16_t toZ,
		cISC4PathFinder::TrafficApplicationStyle style, uint8_t wealth);   // 0x00719910
	bool CapacityStillAvailable(cSC4TripData &trip);   // 0x007136B0
	void CompleteTripSourceCalculations(cISC4TrafficSource *source);   // 0x0070F0A0
	bool WorkOnFullTrips(const cSC4LimitTimer &timer);   // 0x0071D440
	bool WorkOnReRouteTrips(const cSC4LimitTimer &timer);   // 0x0071D020
	const CellConnections &GetCellConnections(int32_t x, int32_t z) const { return cellConnections[(x << 8) | z]; }   // our name

	uint8_t pad_0x0c[0x28 - 0xc];
	int32_t lastCellX, lastCellZ;                          // +0x28
	uint8_t pad_0x30[0x4c - 0x30];
	std::vector<std::vector<uint8_t> > destinationFlags;   // +0x4c, cISC4PathFinder::DestinationFlag by cell, with a border of one cell
	CellConnections *cellConnections;                      // +0x58, GetCellConnections()
	uint8_t pad_0x5c[0x88 - 0x5c];
	std::vector<TrafficNeighborConnection> neighborConnections[4];   // +0x88, by city edge: 0 west, 1 north, 2 east, 3 south
	std::map<uint16_t, cISCPropertyHolder *> neighborPools;   // +0xb8, by cityIndex of a connection, GetNeighborPoolPropertyHolder()
	cISCPropertyHolder *defaultNeighborPool;               // +0xc4, for a connection without a city
	std::hash_map<uint16_t, TunnelInfo> tunnels;           // +0xc8, by cell: x in the high byte, z in the low one
	std::hash_map<uint16_t, std::list<FerryTerminal>::iterator> ferryTerminals;   // +0xdc, by cell
	uint8_t pad_0xf0[0x104 - 0xf0];
	std::list<FerryTerminal> ferryTerminalList;            // +0x104
	uint8_t pad_0x108[0x164 - 0x108];
	std::vector<cISC4SimGrid<float> *> trafficGrids;       // +0x164, by network
	uint8_t pad_0x170[0x178 - 0x170];
	std::hash_map<unsigned long, TrafficEdgeDensity> edgeDensities;   // +0x178, by commute, travel type, x and z, from the highest byte
	SC4Rect<int32_t> cityRect;                             // +0x18c
	uint8_t pad_0x19c[0x1b0 - 0x19c];
	uint32_t destinationCounts[4];                         // +0x1b0, by wealth; 3 is freight
	uint8_t pad_0x1c0[0x424 - 0x1c0];
	std::vector<uint32_t> field_0x424;
	std::vector<uint32_t> field_0x430;                     // WorkOnFullTrips() swaps the two at its end
	uint8_t pad_0x43c[0x700 - 0x43c];
	cISC4SimGrid<uint32_t> *field_0x700;                   // the type of its cells is not shown: FindPath() gets the data and does not use it
	cISC4SimGrid<uint32_t> *transitSwitchGrid;             // +0x704, number of the transit switch of a cell, 0 for none
	uint32_t pad_0x708;
	std::hash_map<unsigned long, TransitSwitch> transitSwitches;   // +0x70c, by that number
	float transitSwitchCostScale;                          // +0x720, TransitSwitchEntryCost()
	uint8_t pad_0x724[0x790 - 0x724];
	double totalTripCost;                                  // +0x790, ApplyTraffic()
	uint8_t pad_0x798[0x7a4 - 0x798];
	int32_t strikeState;                                   // +0x7a4, 1: FindPath() allows no mass transit
	uint8_t pad_0x7a8[0x830 - 0x7a8];
	cSC4PathFinder *pathFinder;                            // +0x830
	cSC4PathFinder *returnPathFinder;                      // +0x834
	bool needsNextSource;                                  // +0x838
	StandardTripParams tripParams;                         // +0x83c
	uint8_t pad_0x894[0x908 - 0x894];
	TrafficSourceIterator *sourceIterator;                 // +0x908
	int16_t sourceX, sourceZ;                              // +0x90c
	uint32_t pad_0x910;
	int32_t tripsSearched;                                 // +0x914
	uint32_t pad_0x918;
	int32_t field_0x91c;                                   // trips that were split, as +0x96c, WorkOnFullTrips()
	uint8_t pad_0x920[0x944 - 0x920];
	int32_t field_0x944;                                   // trips that have to be searched in full, WorkOnReRouteTrips()
	uint32_t pad_0x948;
	uint32_t tripsRerouted;                                // +0x94c, WorkOnReRouteTrips()
	uint8_t pad_0x950[0x958 - 0x950];
	uint32_t tripsWithoutCapacity;                         // +0x958, WorkOnReRouteTrips()
	uint8_t pad_0x95c[0x96c - 0x95c];
	uint32_t field_0x96c;
	uint8_t pad_0x970[0xba4 - 0x970];
	float costPerTravelType[9];                            // +0xba4, for each traveller and cell, ApplyTraffic()
	uint8_t pad_0xbc8[0xc34 - 0xbc8];
	bool countsTravelType[9];                              // +0xc34, its traffic is added to trafficGrids, ApplyTraffic()
	bool canReachDestination[9];                           // +0xc3d, by travel type: a trip may end with it, FindPath()
	uint8_t pad_0xc46[0xc50 - 0xc46];
	uint32_t maxStartDistance;                             // +0xc50, in cells, CreateStartNodes()
	float maxTripLength;                                   // +0xc54, SetupTrip()
	uint8_t pad_0xc58[0xc78 - 0xc58];
	float startingCosts[3][9];                             // +0xc78, by travel type; the three for the travel strategies 2, 0 and 1, SetupTrip()
	uint8_t pad_0xce4[0xcf8 - 0xce4];
	float heuristicWeight;                                 // +0xcf8, cSC4PathFinder::heuristicWeight for trips to a lot or a rectangle
};

// Checks of some offsets and sizes.
struct cSC4TrafficSimulator_layout
{
	typedef char Density[sizeof(cISC4TrafficSimulator::TrafficEdgeDensity) == 0x42 ? 1 : -1];
	typedef char Info[offsetof(cSC4TrafficSimulator::NetworkInfo, next) == 0x14 ? 1 : -1];
	typedef char Cell[sizeof(cSC4TrafficSimulator::CellConnections) == 0x2e ? 1 : -1];
	typedef char Tunnel[sizeof(cSC4TrafficSimulator::TunnelInfo) == 0x2c ? 1 : -1];
	typedef char Terminal[sizeof(cSC4TrafficSimulator::FerryTerminal) == 0x20 ? 1 : -1];
	typedef char Link[sizeof(cSC4TrafficSimulator::FerryTerminalLink) == 0x20 ? 1 : -1];
	typedef char NeighborLink[sizeof(cSC4TrafficSimulator::FerryNeighborConnectionLink) == 0x2c ? 1 : -1];
	typedef char Switch[sizeof(cSC4TrafficSimulator::TransitSwitch) == 0x34 ? 1 : -1];
	typedef char Params[sizeof(cSC4TrafficSimulator::StandardTripParams) == 0x58 ? 1 : -1];
	typedef char AtFlags[offsetof(cSC4TrafficSimulator, destinationFlags) == 0x4c ? 1 : -1];
	typedef char AtPool[offsetof(cSC4TrafficSimulator, defaultNeighborPool) == 0xc4 ? 1 : -1];
	typedef char AtTunnels[offsetof(cSC4TrafficSimulator, tunnels) == 0xc8 ? 1 : -1];
	typedef char AtTerminals[offsetof(cSC4TrafficSimulator, ferryTerminalList) == 0x104 ? 1 : -1];
	typedef char AtGrids[offsetof(cSC4TrafficSimulator, trafficGrids) == 0x164 ? 1 : -1];
	typedef char AtRect[offsetof(cSC4TrafficSimulator, cityRect) == 0x18c ? 1 : -1];
	typedef char AtSwitches[offsetof(cSC4TrafficSimulator, transitSwitches) == 0x70c ? 1 : -1];
	typedef char AtCost[offsetof(cSC4TrafficSimulator, totalTripCost) == 0x790 ? 1 : -1];
	typedef char AtFinder[offsetof(cSC4TrafficSimulator, pathFinder) == 0x830 ? 1 : -1];
	typedef char AtParams[offsetof(cSC4TrafficSimulator, tripParams) == 0x83c ? 1 : -1];
	typedef char AtIterator[offsetof(cSC4TrafficSimulator, sourceIterator) == 0x908 ? 1 : -1];
	typedef char AtCosts[offsetof(cSC4TrafficSimulator, startingCosts) == 0xc78 ? 1 : -1];
	typedef char AtWeight[offsetof(cSC4TrafficSimulator, heuristicWeight) == 0xcf8 ? 1 : -1];
};

#endif
