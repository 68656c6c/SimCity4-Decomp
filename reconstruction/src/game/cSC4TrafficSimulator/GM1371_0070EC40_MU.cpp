#include "cISC4TrafficSource.h"

#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"
#include "cSC4TripData.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"

extern cISC4LotManager *DAT_00b43d08_0070EC40;

#pragma code_seg(".text$0070EC40")
void cSC4TrafficSimulator::SetupTrip(StandardTripParams &params, cSC4TripData &trip)
{
    params.pathFinder->SetTrafficDensity(trip.travellers);
    if (trip.state == 1)
    {
        params.pathFinder->SetTripDestinationFilter(cISC4PathFinder::kDestinationRect);
        int x = trip.destinationX, z = trip.destinationZ;
        SC4Rect<int32_t> rect;
        cISC4Lot *lot;
        if (!(x < cityRect.left || z < cityRect.top || x > cityRect.right || z > cityRect.bottom || (lot = DAT_00b43d08_0070EC40->GetLot(x, z, false)) == 0))
        {
            lot->GetBoundingRect(rect);
        }
        else
        {
            rect.left = trip.destinationX;
            rect.top = trip.destinationZ;
            rect.right = trip.destinationX;
            rect.bottom = trip.destinationZ;
        }
        params.pathFinder->SetEndRect(rect);
    }
    else
    {
        params.pathFinder->SetTripDestinationFilter(cISC4PathFinder::kDestinationStandard);
        params.pathFinder->ClearAllDestinationFlags();
        if ((trip.flags & 2) && !trip.wealth)
        {
            params.pathFinder->SetDestinationFlag(static_cast<cISC4PathFinder::DestinationFlag>(7));
        }
        else
        {
            params.pathFinder->SetDestinationFlag(static_cast<cISC4PathFinder::DestinationFlag>(1 << trip.wealth));
        }
    }
    params.pathFinder->SetMaxWorkTime(params.maxWorkTime);
    params.returnPathFinder->SetMaxWorkTime(params.maxWorkTime);
    params.pathFinder->SetStartRect(params.source->GetSourceCells());
    params.pathFinder->ClearAllFlags();
    params.pathFinder->ClearAllTravelTypeFlags();
    params.pathFinder->SetStartingCostArray(0);
    params.pathFinder->SetMaxTripLength(maxTripLength);
    uint8_t wealth = trip.wealth;
    if (wealth > 2)
    {
        if (wealth == 3)
        {
            params.tripKind = 1;
            params.pathFinder->SetFlag(cISC4PathFinder::kTripUnlimited);
            params.pathFinder->SetTravelTypeFlag(0x30, true);
            params.needsReturnRoute = false;
        }
    }
    else
    {
        params.tripKind = 0;
        params.needsReturnRoute = true;
        if (params.keepsNodes)
        {
            params.pathFinder->SetFlag(cISC4PathFinder::kTripKeepsNodes);
        }
        if (!(trip.flags & 4))
        {
            params.pathFinder->SetTravelTypeFlag(0x1cf, false);
            params.pathFinder->SetTravelTypeFlag(3, true);
            switch (trip.strategy)
            {
                case 0:
                params.pathFinder->SetStartingCostArray(startingCosts[1]);
                break;
                case 1:
                params.pathFinder->SetStartingCostArray(startingCosts[2]);
                break;
                case 2:
                params.pathFinder->SetStartingCostArray(startingCosts[0]);
                break;
            }
        }
        else
        {
            params.pathFinder->SetTravelTypeFlag(0x1cf, false);
            params.pathFinder->SetTravelTypeFlag(1 << trip.strategy, true);
        }
    }
}
#pragma code_seg()
