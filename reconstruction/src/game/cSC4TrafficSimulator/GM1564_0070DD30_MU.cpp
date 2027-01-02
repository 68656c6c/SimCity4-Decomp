// cSC4TrafficSimulator: runs the path search of one trip and applies the route it finds. When the search
// asks for a way back as well, the second path finder is set up from the first one and run after it.
// Returns the result of the path finder: 0 no path, 2 not finished yet.
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cSC4TripData.h"
#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"

extern cISC4LotManager *gLotManager;                // 0xB43D08

const int kHighwayFlags = 0x1108;

class cISC4RegionalCity
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual bool vfn_0x64();                        // +0x64
};
class cIGZFrameWork
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
	virtual void vfn_0x90(); virtual void vfn_0x94();
	virtual cISC4RegionalCity *vfn_0x98(int unknown);   // +0x98
};
cIGZFrameWork *GetFrameWork();                      // 0x913D7A
// integrated (0x70DD30); its body has to be visible to the path search below
#pragma code_seg(".text$0070DD30")
void cSC4TrafficSimulator::FindHighwayReturnTile(int32_t &cellX, int32_t &cellZ, bool flip)
{
	bool rightHand = true;
	cISC4RegionalCity *city = GetFrameWork()->vfn_0x98(0);
	if (city)
		rightHand = city->vfn_0x64() == 1;
	if (flip)
		rightHand = !rightHand;
	int32_t x = cellX;
	if (rightHand)
	{
		if (x < 0)
			++cellZ;
		else if (x > lastCellX)
			--cellZ;
		else if (cellZ < 0)
			cellX = x - 1;
		else if (cellZ > lastCellZ)
			cellX = x + 1;
	}
	else
	{
		if (x < 0)
			--cellZ;
		else if (x > lastCellX)
			++cellZ;
		else if (cellZ < 0)
			cellX = x + 1;
		else if (cellZ > lastCellZ)
			cellX = x - 1;
	}
}
#pragma code_seg()
#pragma code_seg(".text$0071C6C0")
cISC4PathFinder::FindPathResult cSC4TrafficSimulator::PerformPathSearch(StandardTripParams &params, cSC4TripData &trip)
{
	bool notApplied = (trip.flags >> 1) & 1;
	cSC4PathFinder *finder = pathFinder;
	cSC4PathFinder *returnFinder = returnPathFinder;
	cISC4PathFinder::FindPathResult result;
	if (params.state != StandardTripParams::kFindReturnRoute)
	{
		result = finder->FindPath();
		if (result == cISC4PathFinder::kPathOutOfTime)
		{
			params.state = StandardTripParams::kFindRouteAgain;
			return cISC4PathFinder::kPathOutOfTime;
		}
		if (result == cISC4PathFinder::kPathNotFound)
		{
			params.state = StandardTripParams::kFindRoute;
			return cISC4PathFinder::kPathNotFound;
		}
		int32_t destinationX, destinationZ;
		finder->GetEndCell(destinationX, destinationZ);
		trip.destinationX = destinationX;
		trip.destinationZ = destinationZ;
		if (!params.needsReturnRoute)
		{
			finder->GetCompressedRoute(trip.route, trip.travelTypes);
			if (!notApplied)
				ApplyRoute(trip.route, finder->GetTrafficArrived(), finder->startRect, trip.destinationX, trip.destinationZ, cISC4PathFinder::kTrafficOneWay, trip.wealth);
			params.state = StandardTripParams::kFindRoute;
			return result;
		}
		if (finder->WasTripReversible())
		{
			trip.flags |= 1;
			finder->GetCompressedRoute(trip.route, trip.travelTypes);
			if (!notApplied)
				ApplyRoute(trip.route, finder->GetTrafficArrived(), finder->startRect, trip.destinationX, trip.destinationZ, cISC4PathFinder::kTrafficBothWays, trip.wealth);
			params.state = StandardTripParams::kFindRoute;
			return result;
		}
		trip.flags &= ~1;
		if (cityRect.Contains(finder->endCellX, finder->endCellZ))
		{
			cISC4LotManager *lotManager = gLotManager;
			cISC4Lot *lot = lotManager->GetLot(finder->endCellX, finder->endCellZ, false);
			if (lot)
				lot->GetBoundingRect(returnFinder->startRect);
		}
		else
		{
			int32_t x = finder->endCellX;
			int32_t z = finder->endCellZ;
			int travelType = finder->lastNode->travelType;
			if ((travelType == 1 || travelType == 2) && (GetTrafficNeighborConnection(x, z)->networkFlags & kHighwayFlags))
				FindHighwayReturnTile(x, z, false);
			returnFinder->startRect.left = x;
			returnFinder->startRect.top = z;
			returnFinder->startRect.right = x;
			returnFinder->startRect.bottom = z;
		}
		if (cityRect.Contains(finder->startRect.left, finder->startRect.top))
			returnFinder->endRect = finder->startRect;
		else
		{
			int32_t x = finder->startRect.left;
			int32_t z = finder->startRect.top;
			TrafficNeighborConnection *connection = GetTrafficNeighborConnection(x, z);
			if (connection && (connection->networkFlags & kHighwayFlags))
			{
				FindHighwayReturnTile(x, z, true);
				returnFinder->endRect.left = x;
				returnFinder->endRect.top = z;
				returnFinder->endRect.right = x;
				returnFinder->endRect.bottom = z;
			}
			else
				returnFinder->endRect = finder->startRect;
		}
		returnFinder->ClearAllFlags();
		returnFinder->SetFlag(cISC4PathFinder::kTripUnlimited);
		returnFinder->trafficDensity = finder->trafficArrived;
		returnFinder->destinationFilter = cISC4PathFinder::kDestinationRect;
		returnFinder->travelTypes = finder->travelTypes;
		returnFinder->startTravelTypes = 1 << finder->lastNode->travelType;
		returnFinder->startingCosts = finder->startingCosts;
		if (finder->parkingX != -2)
		{
			returnFinder->parkingX = finder->parkingX;
			returnFinder->parkingZ = finder->parkingZ;
			returnFinder->parkingEdge = finder->parkingEdge;
			returnFinder->SetFlag(cISC4PathFinder::kTripUsesParking);
		}
		params.state = StandardTripParams::kFindReturnRoute;
	}
	result = returnFinder->FindPath();
	if (result == cISC4PathFinder::kPathOutOfTime)
		return cISC4PathFinder::kPathOutOfTime;
	params.state = StandardTripParams::kFindRoute;
	if (result == cISC4PathFinder::kPathNotFound)
		return cISC4PathFinder::kPathNotFound;
	finder->GetCompressedRoute(trip.route, trip.travelTypes);
	uint32_t returnTravelTypes;
	returnFinder->GetCompressedRoute(trip.returnRoute, returnTravelTypes);
	trip.travelTypes |= returnTravelTypes;
	if (!notApplied)
	{
		ApplyRoute(trip.route, finder->GetTrafficArrived(), finder->startRect, trip.destinationX, trip.destinationZ, cISC4PathFinder::kTrafficOneWay, trip.wealth);
		ApplyRoute(trip.returnRoute, finder->GetTrafficArrived(), finder->startRect, trip.destinationX, trip.destinationZ, cISC4PathFinder::kTrafficReturn, trip.wealth);
	}
	return result;
}
#pragma code_seg()
