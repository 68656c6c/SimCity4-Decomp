// cSC4TrafficSimulator: searches the ways of all waiting trips, one trip source after the other, in time slices. When a way
// has room for only a part of the travellers, the rest becomes a new trip behind this one. Names are inferred.
#include <list>
#include <vector>
__int64 ReadTimeStamp_0071D440();                                // rdtsc, expanded in the binary
extern float gMillisecondsPerTick_0071D440;   // 0xB0A840
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
// steps along a route, as in the matched 0x00721990; the copy constructor is the shared one at 0x00459E80
struct cRouteSteps_0071D440 : std::vector<uint8_t>
{
    cRouteSteps_0071D440(const cRouteSteps_0071D440 &other);   // codegen-only: no body, the original calls it
};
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
struct tTrip_0071D440
{
    cRouteSteps_0071D440 path;
    cRouteSteps_0071D440 transfers;
    uint32_t travellers;
    uint8_t purpose;
    uint8_t wealth;
    uint8_t flags;
    uint8_t state;
    short destinationX, destinationZ;
    float cost;
    int travelTypes;             // one bit per travel type
};
typedef std::list<tTrip_0071D440> tTripList_0071D440;
struct cTripSource_0071D440
{
    virtual bool QueryInterface(unsigned long, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual tTripList_0071D440 &GetTrips();
};
struct TripSourcePtr_0071D440
{
    cTripSource_0071D440 *object;
    TripSourcePtr_0071D440() : object(0) {}
    TripSourcePtr_0071D440(const TripSourcePtr_0071D440 &other) : object(other.object) { if (object) object->AddRef(); }
    ~TripSourcePtr_0071D440() { if (object) object->Release(); }
    TripSourcePtr_0071D440 &operator=(const TripSourcePtr_0071D440 &other)
    {
        if (&other != this)
        {
            cTripSource_0071D440 *old = object;
            cTripSource_0071D440 *source = other.object;
            if (source != old)
            {
                if (source)
                    source->AddRef();
                object = source;
                if (old)
                    old->Release();
            }
        }
        return *this;
    }
    cTripSource_0071D440 **AsPPObj()
    {
        if (object)
        {
            cTripSource_0071D440 *old = object;
            object = 0;
            old->Release();
        }
        return &object;
    }
    cTripSource_0071D440 *operator->() const { return object; }
};
struct TripBuilding_0071D440
{
    virtual bool QueryInterface(unsigned long, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void vfn_0x0c();
    virtual cTripSource_0071D440 *GetTripSource();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void GetCell(int *x, int *z);
};
struct TripConnection_0071D440
{
    virtual bool QueryInterface(unsigned long, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void vfn_0x0c();
    virtual cTripSource_0071D440 *GetTripSource();
    virtual void vfn_0x14();
    virtual void GetCell(int *x, int *z);
};
struct BuildingNode_0071D440 { BuildingNode_0071D440 *next, *previous; TripBuilding_0071D440 *building; };
struct ConnectionNode_0071D440 { ConnectionNode_0071D440 *next, *previous; TripConnection_0071D440 *connection; };
struct BuildingList_0071D440 { BuildingNode_0071D440 *head; };
struct BuildingCursor_0071D440 { BuildingNode_0071D440 *node; BuildingList_0071D440 *list; };
struct TripSourceIterator_0071D440
{
    BuildingCursor_0071D440 *buildings;
    ConnectionNode_0071D440 *connectionsEnd;
    ConnectionNode_0071D440 *connection;
    int state;
    // 0x7107F0, same bytes; visible because the binary knows that the address of the caller's smart pointer does not escape
    bool GetNext(cTripSource_0071D440 **source, short *x, short *z)
    {
        if (state == 0)
        {
            BuildingCursor_0071D440 *cursor = buildings;
            if (cursor->list && cursor->node != cursor->list->head)
            {
                BuildingNode_0071D440 *node = cursor->node;
                cursor->node = node->next;
                TripBuilding_0071D440 *building = node->building;
                int cellX, cellZ;
                building->GetCell(&cellX, &cellZ);
                *x = (short)cellX;
                *z = (short)cellZ;
                *source = building->GetTripSource();
                building->AddRef();
                return true;
            }
            state = 1;
        }
        if (connection != connectionsEnd)
        {
            TripConnection_0071D440 *origin = connection->connection;
            int cellX, cellZ;
            origin->GetCell(&cellX, &cellZ);
            *x = (short)cellX;
            *z = (short)cellZ;
            *source = origin->GetTripSource();
            origin->AddRef();
            connection = connection->next;
            return true;
        }
        return false;
    }
};
struct cSC4PathFinder_0071D440
{
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void SetMaxWorkTime(int milliseconds);
    virtual void Reset();
    virtual int PerformPathSearch();
    virtual uint32_t GetTrafficArrived();
    virtual float GetTripLength();
};
// TODO(layout): the trip search state inside the simulator, +0x83C.
struct TripSearch_0071D440
{
    int x, z;
    char pad_0x08[8];
    TripSourcePtr_0071D440 source;    // +0x10
    char pad_0x14[0x31];
    bool field_0x45;
    char pad_0x46[2];
    int state;               // +0x48
};
class cSC4TrafficSimulator_0071D440
{
public:
    bool WorkOnFullTrips(const __int64 &deadline);
    void CompleteTripSourceCalculations(cTripSource_0071D440 *source);             // 0x70F0A0
    void SetupTrip(TripSearch_0071D440 *search, tTrip_0071D440 *trip);    // 0x70EC40
    int PerformPathSearch(TripSearch_0071D440 *search, tTrip_0071D440 *trip);      // 0x71C6C0

    char pad_0x000[0x424];
    // TODO(layout): two three-word vectors that are swapped when the sources run out
    std::vector<int> vector_0x424;
    std::vector<int> vector_0x430;
    char pad_0x43c[0x830 - 0x43c];
    cSC4PathFinder_0071D440 *finder;             // +0x830
    cSC4PathFinder_0071D440 *otherFinder;        // +0x834
    bool needNextSource;            // +0x838
    TripSearch_0071D440 search;              // +0x83C
    bool resetFinders;              // +0x888
    int searchBudget;               // +0x88C
    char pad_0x890[0x908 - 0x890];
    TripSourceIterator_0071D440 *sources;    // +0x908
    short sourceX, sourceZ;         // +0x90C
    char pad_0x910[4];
    int tripsSearched;              // +0x914
    char pad_0x918[4];
    int field_0x91c;
    char pad_0x920[0x944 - 0x920];
    int field_0x944;
    char pad_0x948[0x96c - 0x948];
    int field_0x96c;
};
#pragma code_seg(".text$0071D440")
bool cSC4TrafficSimulator_0071D440::WorkOnFullTrips(const __int64 &deadline)
{
    static cSliceHistory_0071D440 history;
    cTimeSlice_0071D440 budget(deadline, history);
    TripSourcePtr_0071D440 next;
    while (budget.Step() && !budget.expired)
    {
        if (needNextSource)
        {
            short x, z;
            if (!sources->GetNext(next.AsPPObj(), &x, &z))
            {
                vector_0x424.swap(vector_0x430);
                return true;
            }
            sourceX = search.x = x;
            sourceZ = search.z = z;
            search.source = next;
            needNextSource = false;
            search.field_0x45 = false;
        }
        if (resetFinders)
        {
            finder->Reset();
            otherFinder->Reset();
            search.state = 0;
            resetFinders = false;
        }
        TripSourcePtr_0071D440 source(search.source);
        tTripList_0071D440::iterator it = source->GetTrips().begin();
        tTripList_0071D440::iterator end = source->GetTrips().end();
        while (it != end)
        {
            if (!budget.Step())
                break;
            tTrip_0071D440 &trip = *it;
            if (trip.state == 0)
            {
                if (search.state == 0)
                    SetupTrip(&search, &trip);
                searchBudget = budget.MillisecondsLeft();
                finder->SetMaxWorkTime(searchBudget);
                otherFinder->SetMaxWorkTime(searchBudget);
                int result = PerformPathSearch(&search, &trip);
                if (result == 2)
                    return false;
                ++tripsSearched;
                if (result == 1)
                {
                    trip.state = 3;
                    trip.cost = finder->GetTripLength();
                    uint32_t arrived = finder->GetTrafficArrived();
                    if (arrived < trip.travellers)
                    {
                        tTripList_0071D440::iterator position = it;
                        ++position;
                        source->GetTrips().insert(position, trip);
                        tTrip_0071D440 &rest = *--position;
                        rest.travellers = trip.travellers - arrived;
                        rest.state = 0;
                        trip.travellers -= rest.travellers;
                        ++field_0x944;
                        ++field_0x91c;
                        ++field_0x96c;
                        search.field_0x45 = true;
                    }
                    else
                        search.field_0x45 = false;
                }
                else
                {
                    trip.state = 5;
                    search.field_0x45 = false;
                }
            }
            ++it;
        }
        if (it == end)
        {
            needNextSource = true;
            CompleteTripSourceCalculations(search.source.object);
        }
    }
    return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
