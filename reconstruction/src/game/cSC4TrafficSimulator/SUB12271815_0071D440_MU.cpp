// cSC4TrafficSimulator: searches the ways of all waiting trips, one trip source after the other, in time slices. When a way
// has room for only a part of the travellers, the rest becomes a new trip behind this one. Names are inferred.
#include <list>
#include <vector>
#include "cISC4Lot.h"
#include "cISC4NeighborConnection.h"
#include "cISC4TrafficSource.h"
#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"
__int64 ReadTimeStamp_0071D440();                                // rdtsc, expanded in the binary
extern float gMillisecondsPerTick_0071D440;   // 0xB0A840
struct cSliceHistory_0071D440
{
	unsigned int step;
	int balance;                                        // slices that did too much minus slices that did too little
	cSliceHistory_0071D440() : step(0x400), balance(0) {}
};
class cTimeSlice_0071D440
{
public:
	cTimeSlice_0071D440(const __int64 &deadline_, cSliceHistory_0071D440 &history_) : deadline(deadline_), work(0), step(history_.step), expired(false), history(&history_) {}
	// Class text of the matched neighbours 0x0070F460 and 0x0070F6E0. Both bodies are visible because the binary uses the
	// static history directly after calls that get the address of the slice (0x71D89F).
	// codegen-only: noinline copy of 0x68BF80. Not byte-verified: the original reads the time stamp counter in line.
	__declspec(noinline) bool IsPastDeadline() { return deadline - ReadTimeStamp_0071D440() < 0; }
	// 0x68B960, expanded here at one of the three returns: adapts the step so that a slice makes 5 to 20 clock checks
	~cTimeSlice_0071D440()
	{
		int checks = work >> 10;
		if (checks != 0)
		{
			if (checks > 20)
			{
				history->balance++;
				if (history->balance >= 16)
				{
					history->balance = 0;
					if (history->step > 1)
						history->step = history->step / 2;
				}
			}
			else if (checks < 5)
			{
				history->balance--;
				if (history->balance <= -4)
				{
					history->balance = 0;
					if (history->step < 0x400)
						history->step = history->step * 2;
				}
			}
		}
	}
	// codegen-only: noinline copy of 0x70E2B0, not byte-verified for the same reason
	__declspec(noinline) int MillisecondsLeft()
	{
		int left = (int)((deadline - ReadTimeStamp_0071D440()) * gMillisecondsPerTick_0071D440);
		return left > 1 ? left : 1;
	}
	bool Step()
	{
		work += step;
		if ((work & 0x3ff) == 0 && IsPastDeadline())
		{
			expired = true;
			return false;
		}
		return true;
	}
	__int64 deadline;
	unsigned int work, step;
	bool expired;
	cSliceHistory_0071D440 *history;
};
class cSC4LimitTimer
{
public:
	__int64 deadline;
};
typedef std::list<cSC4TripData> tTripList_0071D440;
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
struct LotNode_0071D440 { LotNode_0071D440 *next, *previous; cISC4Lot *lot; };
struct ConnectionNode_0071D440 { ConnectionNode_0071D440 *next, *previous; cISC4NeighborConnection *connection; };
struct LotList_0071D440 { LotNode_0071D440 *head; };
struct LotCursor_0071D440 { LotNode_0071D440 *node; LotList_0071D440 *list; };
class cSC4TrafficSimulator::TrafficSourceIterator
{
public:
    LotCursor_0071D440 *lots;
    ConnectionNode_0071D440 *connectionsEnd;
    ConnectionNode_0071D440 *connection;
    int state;
    // 0x7107F0, same bytes; visible because the binary knows that the address of the caller's smart pointer does not escape
    bool GetNext(cISC4TrafficSource **source, int16_t &x, int16_t &z)
    {
        if (state == 0)
        {
            LotCursor_0071D440 *cursor = lots;
            if (cursor->list && cursor->node != cursor->list->head)
            {
                LotNode_0071D440 *node = cursor->node;
                cursor->node = node->next;
                cISC4Lot *lot = node->lot;
                int32_t cellX, cellZ;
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
            int32_t cellX, cellZ;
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
#pragma code_seg(".text$0071D440")
bool cSC4TrafficSimulator::WorkOnFullTrips(const cSC4LimitTimer &timer)
{
    static cSliceHistory_0071D440 history;
    cTimeSlice_0071D440 budget(timer.deadline, history);
    TripSourcePtr next;
    while (budget.Step() && !budget.expired)
    {
        if (needsNextSource)
        {
            int16_t x, z;
            if (!sourceIterator->GetNext(ReleaseAndGetAddress(next), x, z))
            {
                field_0x424.swap(field_0x430);
                return true;
            }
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
        tTripList_0071D440::iterator it = source->GetTripDataList()->begin();
        tTripList_0071D440::iterator end = source->GetTripDataList()->end();
        while (it != end)
        {
            if (!budget.Step())
                break;
            cSC4TripData &trip = *it;
            if (trip.state == 0)
            {
                if (tripParams.state == StandardTripParams::kFindRoute)
                    SetupTrip(tripParams, trip);
                tripParams.maxWorkTime = budget.MillisecondsLeft();
                pathFinder->SetMaxWorkTime(tripParams.maxWorkTime);
                returnPathFinder->SetMaxWorkTime(tripParams.maxWorkTime);
                cISC4PathFinder::FindPathResult result = PerformPathSearch(tripParams, trip);
                if (result == cISC4PathFinder::kPathOutOfTime)
                    return false;
                ++tripsSearched;
                if (result == cISC4PathFinder::kPathFound)
                {
                    trip.state = 3;
                    trip.cost = pathFinder->GetTripLength();
                    uint32_t arrived = pathFinder->GetTrafficArrived();
                    if (arrived < trip.travellers)
                    {
                        tTripList_0071D440::iterator position = it;
                        ++position;
                        source->GetTripDataList()->insert(position, trip);
                        cSC4TripData &rest = *--position;
                        rest.travellers = trip.travellers - arrived;
                        rest.state = 0;
                        trip.travellers -= rest.travellers;
                        ++field_0x944;
                        ++field_0x91c;
                        ++field_0x96c;
                        tripParams.keepsNodes = true;
                    }
                    else
                        tripParams.keepsNodes = false;
                }
                else
                {
                    trip.state = 5;
                    tripParams.keepsNodes = false;
                }
            }
            ++it;
        }
        if (it == end)
        {
            needsNextSource = true;
            CompleteTripSourceCalculations(tripParams.source.p);
        }
    }
    return false;
}
#pragma code_seg()
