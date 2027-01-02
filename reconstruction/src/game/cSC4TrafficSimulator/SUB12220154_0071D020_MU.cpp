#include <list>
#include "cISC4Lot.h"
#include "cISC4NeighborConnection.h"
#include "cISC4TrafficSource.h"
#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"
class cSC4LimitTimer
{
public:
	__int64 deadline;
};
__int64 ReadTimeStamp_0071D020();
extern float gMillisecondsPerTick_0071D020;   // 0xB0A840
struct TimeSlice_0071D020
{
    unsigned step;
    int balance;
    TimeSlice_0071D020() { step = 0x400; balance = 0; }
};
struct Budget_0071D020
{
    __int64 deadline;
    unsigned count;
    unsigned step;
    bool expired;
    TimeSlice_0071D020 *slice;
    Budget_0071D020(const cSC4LimitTimer &arg, TimeSlice_0071D020 *s) : deadline(arg.deadline), count(0), step(s->step), expired(false), slice(s) {}
    ~Budget_0071D020()   // 0x68B960
    {
        int chunks = count >> 10;
        if (chunks != 0)
        {
            if (chunks > 0x14)
            {
                slice->balance++;
                if (slice->balance >= 0x10)
                {
                    slice->balance = 0;
                    if (slice->step > 1)
                        slice->step = slice->step / 2;
                }
            }
            else if (chunks < 5)
            {
                slice->balance--;
                if (slice->balance <= -4)
                {
                    slice->balance = 0;
                    if (slice->step < 0x400)
                        slice->step = slice->step * 2;
                }
            }
        }
    }
    // codegen-only: noinline copy of 0x68BF80 (not byte-verified: the original reads the time stamp counter in line), visible so cl knows the budget_0071D020 does not escape
    __declspec(noinline) bool OutOfTime_0071D020() { return deadline - ReadTimeStamp_0071D020() < 0; }
    // codegen-only: noinline copy of 0x70E2B0 (not byte-verified, same reason)
    __declspec(noinline) int MillisecondsLeft()
    {
        int left = (int)((deadline - ReadTimeStamp_0071D020()) * gMillisecondsPerTick_0071D020);
        return left > 1 ? left : 1;
    }
    bool Tick() { count += step; return (count & 0x3ff) == 0 && OutOfTime_0071D020(); }
};
typedef std::list<cSC4TripData> TripList_0071D020;
typedef cRZAutoRefCount<cISC4TrafficSource> TripSourcePtr;
// The assignment from another pointer as the original has it: with a test for the same smart pointer first.
inline void Assign(TripSourcePtr &to, const TripSourcePtr &from)
{
    if (&from != &to)
        to = from.p;
}
inline cISC4TrafficSource **ReleaseAndGetAddress(TripSourcePtr &source)
{
    source.AsPPVoid();
    return &source.p;
}
struct LotNode_0071D020 { LotNode_0071D020 *next, *previous; cISC4Lot *lot; };
struct ConnectionNode_0071D020 { ConnectionNode_0071D020 *next, *previous; cISC4NeighborConnection *connection; };
struct LotList_0071D020 { LotNode_0071D020 *head; };
struct LotCursor_0071D020 { LotNode_0071D020 *node; LotList_0071D020 *list; };
class cSC4TrafficSimulator::TrafficSourceIterator
{
public:
    LotCursor_0071D020 *lots;
    ConnectionNode_0071D020 *connectionsEnd;
    ConnectionNode_0071D020 *connection;
    int state;
    // codegen-only: noinline copy of 0x7107F0 (logic from its integrated source, not byte-verified here), visible so cl
    // knows that the address of the caller's smart pointer does not escape
    __declspec(noinline) bool GetNext(cISC4TrafficSource **source, int16_t &x, int16_t &z)
    {
        int32_t cellX, cellZ;
        if (state == 0)
        {
            LotCursor_0071D020 *cursor = lots;
            if (cursor->list && cursor->node != cursor->list->head)
            {
                LotNode_0071D020 *node = cursor->node;
                cursor->node = node->next;
                cISC4Lot *lot = node->lot;
                lot->GetLocation(cellX, cellZ);
                x = (int16_t)cellX;
                z = (int16_t)cellZ;
                *source = lot->AsTrafficSource();
                lot->AddRef();
                return true;
            }
            state = 1;
        }
        if (connection != connectionsEnd)
        {
            cISC4NeighborConnection *origin = connection->connection;
            origin->GetConnectionCell(cellX, cellZ);
            x = (int16_t)cellX;
            z = (int16_t)cellZ;
            *source = origin->AsTrafficSource();
            origin->AddRef();
            connection = connection->next;
            return true;
        }
        return false;
    }
};
#pragma code_seg(".text$0071D020")
bool cSC4TrafficSimulator::WorkOnReRouteTrips(const cSC4LimitTimer &timer)
{
    static TimeSlice_0071D020 slice;
    Budget_0071D020 budget_0071D020(timer, &slice);
    TripSourcePtr next;
    while (!budget_0071D020.Tick() && !budget_0071D020.expired)
    {
        if (needsNextSource)
        {
            int16_t x, z;
            if (!sourceIterator->GetNext(ReleaseAndGetAddress(next), x, z))
                return true;
            sourceX = tripParams.x = x;
            sourceZ = tripParams.z = z;
            Assign(tripParams.source, next);
            needsNextSource = false;
            tripParams.keepsNodes = false;
        }
        if (tripParams.resetsPathFinders)
        {
            pathFinder->Reset();
            returnPathFinder->Reset();
            tripParams.state = StandardTripParams::kFindRoute;
            tripParams.resetsPathFinders = false;
        }
        TripSourcePtr source(tripParams.source);
        TripList_0071D020::iterator it = source->GetTripDataList()->begin();
        TripList_0071D020::iterator end = source->GetTripDataList()->end();
        while (it != end)
        {
            if (budget_0071D020.Tick())
            {
                budget_0071D020.expired = true;
                break;
            }
            cSC4TripData &trip = *it;
            if (trip.state == 1)
            {
                if (tripParams.state == StandardTripParams::kFindRoute)
                {
                    if (!CapacityStillAvailable(trip))
                    {
                        trip.state = 0;
                        ++field_0x944;
                        ++tripsWithoutCapacity;
                    }
                    else
                        SetupTrip(tripParams, trip);
                }
                if (trip.state == 1)
                {
                    tripParams.maxWorkTime = budget_0071D020.MillisecondsLeft();
                    cISC4PathFinder::FindPathResult result = PerformPathSearch(tripParams, trip);
                    if (result == cISC4PathFinder::kPathOutOfTime)
                        return false;
                    ++tripsSearched;
                    if (result == cISC4PathFinder::kPathFound)
                    {
                        trip.state = 3;
                        trip.cost = pathFinder->GetTripLength();
                        ++tripsRerouted;
                    }
                    else
                        trip.state = 5;
                }
            }
            ++it;
        }
        if (it == end)
        {
            for (TripList_0071D020::iterator first = source->GetTripDataList()->begin(); first != end; ++first)
            {
                if ((*first).state == 0)
                {
                    TripList_0071D020::iterator other = first;
                    ++other;
                    while (other != end)
                    {
                        if ((*first).state != 3 && (*other).wealth == (*first).wealth && (*other).strategy == (*first).strategy)
                        {
                            (*first).travellers += (*other).travellers;
                            other = source->GetTripDataList()->erase(other);
                        }
                        else
                            ++other;
                    }
                }
            }
            needsNextSource = true;
        }
    }
    return false;
}
#pragma code_seg()
