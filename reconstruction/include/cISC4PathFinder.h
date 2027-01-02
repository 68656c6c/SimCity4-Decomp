#ifndef SC4_CISC4PATHFINDER_H
#define SC4_CISC4PATHFINDER_H
// cISC4PathFinder (interface id 0xAA0DB766): 33 slots. Names, order and arguments: work/gx/classtables. The program has one class with this
// interface, cSC4PathFinder (table 0x00AB2150, whose slot 33 is the destructor). The names of the enumerators and arguments are ours. The flag of
// slots 13 and 14 is a cISC4TrafficSimulator::TravelTypeFlag in the Mac build.
#include <deque>
#include <vector>
#include "gzcom.h"
#include "SC4Rect.h"

class cISC4PathFinder : public cIGZUnknown
{
public:
	// One cell of a route, and the travel type with which the trip enters it. The name is from the Mac build, the names of the fields are ours.
	struct RouteData
	{
		RouteData() {}
		RouteData(uint8_t cellX, uint8_t cellZ, uint8_t type) : x(cellX), z(cellZ), travelType(type) {}

		uint8_t x;
		uint8_t z;
		uint8_t travelType;       // cSC4MySimDispatch ends its route with 0xfe here (0x004365C0), which is no travel type
	};
	// Bits. What they do is read from FindPath (0x006D91B0) and AddTripNode (0x006D8FA0).
	enum TripSettings
	{
		kTripUnlimited = 1,       // the length limit does not apply
		// For kDestinationRect with a route: without a way there, FindPath gives the route to the cell nearest to it and returns kPathFound.
		kTripGoesNearest = 2,
		kTripKeepsNodes = 4,      // the nodes of the last search are used again
		kTripUsesParking = 8,     // the trip may go on by car from the cell where an earlier one left its car
		kTripIgnoresFerries = 16
	};
	// Where a trip may end, AtGoal (0x006D7960).
	enum TripDestinationFilter
	{
		kDestinationStandard = 0,   // a lot or a neighbor connection that has room for travellers of the destination flags
		kDestinationOccupant = 2,   // an occupant that a filter accepts is at most one cell away
		kDestinationRect = 3        // a cell of the end rectangle, or a cell beside one of them
	};
	// One bit for each wealth group, bit 3 is freight (0x00711610).
	enum DestinationFlag { kDestinationWealth1 = 1, kDestinationWealth2 = 2, kDestinationWealth3 = 4, kDestinationFreight = 8 };
	enum TrafficApplicationStyle { kTrafficOneWay = 0, kTrafficReturn = 1, kTrafficBothWays = 2 };
	enum FindPathResult { kPathNotFound = 0, kPathFound = 1, kPathOutOfTime = 2 };

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void SetFlag(TripSettings flag) = 0;   // slot 5
	virtual void ClearFlag(TripSettings flag) = 0;
	virtual void ClearAllFlags() = 0;
	virtual void SetRouteInfo(std::deque<RouteData> *newRoute) = 0;   // FindPath writes the route there
	virtual void SetTripDestinationFilter(TripDestinationFilter filter) = 0;
	virtual void SetDestinationFlag(DestinationFlag flag) = 0;   // slot 10
	virtual void ClearDestinationFlag(DestinationFlag flag) = 0;
	virtual void ClearAllDestinationFlags() = 0;
	virtual void SetTravelTypeFlag(uint32_t flag, bool canStart) = 0;   // one bit for each travel type; canStart: also for the first step
	virtual void ClearTravelTypeFlag(uint32_t flag) = 0;
	virtual void ClearAllTravelTypeFlags() = 0;   // slot 15
	virtual void SetStartingCostArray(float *costs) = 0;   // by travel type; 0: those of the traffic simulator
	virtual void SetMaxTripLength(float length) = 0;
	virtual void SetTrafficDensity(uint32_t density) = 0;   // number of travellers
	virtual void SetStartRect(SC4Rect<int32_t> rect) = 0;
	virtual void SetEndRect(SC4Rect<int32_t> rect) = 0;   // slot 20
	virtual void SetMaxWorkTime(uint32_t milliseconds) = 0;   // for one call of FindPath; 0: no limit
	virtual void Reset() = 0;
	virtual FindPathResult FindPath() = 0;
	virtual uint32_t GetTrafficArrived() = 0;   // how many travellers the destination takes
	virtual float GetTripLength() = 0;   // slot 25
	virtual float GetTripLengthScaledForDisplay() = 0;
	virtual void GetEndCell(int32_t &x, int32_t &z) const = 0;
	virtual uint8_t GetLastTravelType() const = 0;
	virtual void ApplyTraffic(TrafficApplicationStyle style) = 0;
	virtual bool WasTripReversible() = 0;   // slot 30
	virtual void ReleasePathNodes() = 0;
	virtual void GetCompressedRoute(std::vector<uint8_t> &compressedRoute, uint32_t &travelTypes) = 0;   // for cSC4CompressedRouteReader
};

#endif
