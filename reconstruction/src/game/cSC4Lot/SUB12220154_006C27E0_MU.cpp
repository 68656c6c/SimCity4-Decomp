#include <vector>
#include <list>
#include <algorithm>
// cSC4Lot_006C27E0 traffic source: rebuilds the trips that start at this lot (006C27E0)
// cSC4TripData.h; private because the list of this type is placed by its name
struct Trip_006C27E0
{
    std::vector<char> route;
    std::vector<char> returnRoute;
    unsigned travellers;                        // +0x18
    unsigned char wealth;                       // +0x1c, 3: freight
    unsigned char strategy;                     // +0x1d
    unsigned char flags;
    unsigned char state;
    short destinationX, destinationZ;
    float cost;                            // +0x24
    int travelTypes;
    Trip_006C27E0(int count, unsigned char tripWealth, unsigned char tripStrategy, unsigned char tripFlags, unsigned char tripState)
    {
        travellers = count;
        wealth = tripWealth;
        flags = tripFlags;
        cost = 0.0f;
        state = tripState;
        strategy = tripStrategy;
    }
};
typedef std::list<Trip_006C27E0> TripList_006C27E0;
struct cISC4Lot_006C27E0
{
    virtual void vfn_0x00_006C27E0(); virtual void vfn_0x04_006C27E0(); virtual void vfn_0x08_006C27E0(); virtual void vfn_0x0c_006C27E0(); virtual void vfn_0x10_006C27E0();
    virtual void vfn_0x14_006C27E0(); virtual void vfn_0x18_006C27E0(); virtual void vfn_0x1c_006C27E0(); virtual void vfn_0x20_006C27E0(); virtual void vfn_0x24_006C27E0();
    virtual void vfn_0x28_006C27E0(); virtual void vfn_0x2c_006C27E0(); virtual void vfn_0x30_006C27E0(); virtual void vfn_0x34_006C27E0(); virtual void vfn_0x38_006C27E0();
    virtual void vfn_0x3c_006C27E0(); virtual void vfn_0x40_006C27E0(); virtual void vfn_0x44_006C27E0(); virtual void vfn_0x48_006C27E0(); virtual void vfn_0x4c_006C27E0();
    virtual void vfn_0x50_006C27E0();
    virtual void GetLocation_006C27E0(int &x, int &z);              // +0x54
    virtual void vfn_0x58_006C27E0(); virtual void vfn_0x5c_006C27E0(); virtual void vfn_0x60_006C27E0(); virtual void vfn_0x64_006C27E0(); virtual void vfn_0x68_006C27E0();
    virtual void vfn_0x6c_006C27E0();
    virtual bool vfn_0x70_006C27E0();
    virtual void vfn_0x74_006C27E0(); virtual void vfn_0x78_006C27E0();
    virtual int GetZoneType_006C27E0();                             // +0x7C
    virtual void vfn_0x80_006C27E0(); virtual void vfn_0x84_006C27E0(); virtual void vfn_0x88_006C27E0(); virtual void vfn_0x8c_006C27E0(); virtual void vfn_0x90_006C27E0();
    virtual bool vfn_0x94_006C27E0();
    virtual void vfn_0x98_006C27E0(); virtual void vfn_0x9c_006C27E0(); virtual void vfn_0xa0_006C27E0(); virtual void vfn_0xa4_006C27E0(); virtual void vfn_0xa8_006C27E0();
    virtual void vfn_0xac_006C27E0(); virtual void vfn_0xb0_006C27E0(); virtual void vfn_0xb4_006C27E0(); virtual void vfn_0xb8_006C27E0(); virtual void vfn_0xbc_006C27E0();
    virtual void vfn_0xc0_006C27E0(); virtual void vfn_0xc4_006C27E0(); virtual void vfn_0xc8_006C27E0(); virtual void vfn_0xcc_006C27E0(); virtual void vfn_0xd0_006C27E0();
    virtual void vfn_0xd4_006C27E0(); virtual void vfn_0xd8_006C27E0(); virtual void vfn_0xdc_006C27E0();
    virtual unsigned short GetTravelPopulation_006C27E0(unsigned developerType); // +0xE0
    virtual void vfn_0xe4_006C27E0(); virtual void vfn_0xe8_006C27E0();
    virtual int vfn_0xec_006C27E0();
};
struct Fraction_006C27E0 { float value; Fraction_006C27E0(float number) : value(number) {} };
struct cTrafficRates_006C27E0                       // 0xB43DA4
{
    virtual void vfn_0x00_006C27E0(); virtual void vfn_0x04_006C27E0(); virtual void vfn_0x08_006C27E0(); virtual void vfn_0x0c_006C27E0(); virtual void vfn_0x10_006C27E0();
    virtual void vfn_0x14_006C27E0(); virtual void vfn_0x18_006C27E0(); virtual void vfn_0x1c_006C27E0(); virtual void vfn_0x20_006C27E0(); virtual void vfn_0x24_006C27E0();
    virtual void vfn_0x28_006C27E0(); virtual void vfn_0x2c_006C27E0(); virtual void vfn_0x30_006C27E0(); virtual void vfn_0x34_006C27E0(); virtual void vfn_0x38_006C27E0();
    virtual void vfn_0x3c_006C27E0(); virtual void vfn_0x40_006C27E0(); virtual void vfn_0x44_006C27E0(); virtual void vfn_0x48_006C27E0(); virtual void vfn_0x4c_006C27E0();
    virtual void vfn_0x50_006C27E0(); virtual void vfn_0x54_006C27E0(); virtual void vfn_0x58_006C27E0(); virtual void vfn_0x5c_006C27E0(); virtual void vfn_0x60_006C27E0();
    virtual void vfn_0x64_006C27E0(); virtual void vfn_0x68_006C27E0(); virtual void vfn_0x6c_006C27E0(); virtual void vfn_0x70_006C27E0(); virtual void vfn_0x74_006C27E0();
    virtual Fraction_006C27E0 GetTripRate(int x, int z);             // +0x78
};
struct cTrafficShares_006C27E0                      // 0xB43DA8
{
    virtual void vfn_0x00_006C27E0(); virtual void vfn_0x04_006C27E0(); virtual void vfn_0x08_006C27E0(); virtual void vfn_0x0c_006C27E0(); virtual void vfn_0x10_006C27E0();
    virtual void vfn_0x14_006C27E0(); virtual void vfn_0x18_006C27E0(); virtual void vfn_0x1c_006C27E0(); virtual void vfn_0x20_006C27E0(); virtual void vfn_0x24_006C27E0();
    virtual void vfn_0x28_006C27E0(); virtual void vfn_0x2c_006C27E0(); virtual void vfn_0x30_006C27E0(); virtual void vfn_0x34_006C27E0(); virtual void vfn_0x38_006C27E0();
    virtual void vfn_0x3c_006C27E0(); virtual void vfn_0x40_006C27E0(); virtual void vfn_0x44_006C27E0(); virtual void vfn_0x48_006C27E0(); virtual void vfn_0x4c_006C27E0();
    virtual void vfn_0x50_006C27E0(); virtual void vfn_0x54_006C27E0(); virtual void vfn_0x58_006C27E0(); virtual void vfn_0x5c_006C27E0(); virtual void vfn_0x60_006C27E0();
    virtual void vfn_0x64_006C27E0();
    virtual void GetTravelStrategyPercentages(int wealthType, std::vector<Fraction_006C27E0> &shares_006C27E0); // +0x68
    virtual float GetTripsPerJob();                         // +0x6C
};
extern cTrafficRates_006C27E0 *gTrafficRates_006C27E0;
extern cTrafficShares_006C27E0 *gTrafficShares_006C27E0;
struct cISC4TrafficSource_006C27E0
{
    virtual void vfn_0x00_006C27E0(); virtual void vfn_0x04_006C27E0(); virtual void vfn_0x08_006C27E0(); virtual void vfn_0x0c_006C27E0();
    virtual void UpdateTrafficVolume();                            // +0x10
};
// codegen-only: __forceinline on the three rounding helpers, the original has no calls for them and plain inline leaves some
__forceinline int RoundToInt_006C27E0(float value)
{
    float shifted = value + 12582912.0f;
    return *reinterpret_cast<int *>(&shifted) - 0x4b400000;
}
__forceinline int FloorToInt_006C27E0(float value)
{
    int result = RoundToInt_006C27E0(value - 0.5f);
    if (value == (float)(result + 1))
        ++result;
    return result;
}
__forceinline int CeilToInt_006C27E0(float value)
{
    float raised = 0.5f + value;
    int result = RoundToInt_006C27E0(raised);
    if (value == (float)(result - 1))
        --result;
    return result;
}
// TODO(layout): members between the two interface pointers are not named yet
struct cSC4LotBase_006C27E0 : cISC4Lot_006C27E0 { char pad_0x04[0x18]; };
class cSC4Lot_006C27E0 : public cSC4LotBase_006C27E0, public cISC4TrafficSource_006C27E0
{
public:
    virtual void UpdateTrafficVolume();

    char pad_0x20[0x84 - 0x20];
    TripList_006C27E0 trips;                        // +0x84
    unsigned char strategyRoll;              // +0x88
};
#pragma code_seg(".text$006C27E0")
void cSC4Lot_006C27E0::UpdateTrafficVolume()
{
    int x, z;
    GetLocation_006C27E0(x, z);
    unsigned short counts[3] = {0, 0, 0};
    unsigned short total = 0;
    unsigned char wealth;
    switch (GetZoneType_006C27E0())
    {
    case 1:
    case 2:
    case 3:
        if (vfn_0x94_006C27E0())
        {
            float rate = gTrafficRates_006C27E0->GetTripRate(x, z).value;
            wealth = 0;
            int wealthType = 1;
            unsigned short residents = GetTravelPopulation_006C27E0(0x1010);
            if (residents == 0)
            {
                residents = GetTravelPopulation_006C27E0(0x1020);
                if (residents > 0)
                {
                    wealth = 1;
                    wealthType = 2;
                }
                if (residents == 0)
                {
                    residents = GetTravelPopulation_006C27E0(0x1030);
                    if (residents > 0)
                    {
                        wealth = 2;
                        wealthType = 3;
                    }
                }
            }
            if (residents != 0)
            {
                total = std::max<unsigned>(FloorToInt_006C27E0(residents * rate), 1);
                std::vector<Fraction_006C27E0> shares_006C27E0(3, Fraction_006C27E0(0.0f));
                gTrafficShares_006C27E0->GetTravelStrategyPercentages(wealthType, shares_006C27E0);
                if (total < 50)
                {
                    unsigned char sum = 1;
                    for (int i = 0; i < 3; ++i)
                    {
                        sum += RoundToInt_006C27E0(shares_006C27E0[i].value * 100.0f);
                        if (strategyRoll < sum)
                        {
                            counts[i] = total;
                            break;
                        }
                    }
                }
                else
                {
                    for (int i = 0; i < 3; ++i)
                        counts[i] = RoundToInt_006C27E0(shares_006C27E0[i].value * total);
                }
            }
        }
        else
            wealth = 0;
        break;
    case 7:
    case 8:
    case 9:
        if (!vfn_0x70_006C27E0() || vfn_0xec_006C27E0() != 0)
            return;
        wealth = 3;
        if (vfn_0x94_006C27E0())
        {
            cTrafficShares_006C27E0 *source = gTrafficShares_006C27E0;
            float jobs = (float)(int)(GetTravelPopulation_006C27E0(0x4400) + GetTravelPopulation_006C27E0(0x4300) + GetTravelPopulation_006C27E0(0x4200) + GetTravelPopulation_006C27E0(0x4100));
            total = counts[2] = CeilToInt_006C27E0(source->GetTripsPerJob() * jobs);
        }
        break;
    default:
        return;
    }
    TripList_006C27E0::iterator end = trips.end();
    if (total == 0)
    {
        if (!trips.empty() && ((*trips.begin()).flags & 2))
            return;
        trips.clear();
        trips.push_back(Trip_006C27E0(1, wealth, 0, 2, 0));
        return;
    }
    TripList_006C27E0::iterator it = trips.begin();
    while (it != end)
    {
        if ((*it).flags & 2)
            it = trips.erase(it);
        else
            ++it;
    }
    for (int strategy = 0; strategy < 3; ++strategy)
    {
        unsigned wanted = counts[strategy];
        unsigned present = 0;
        it = trips.begin();
        while (it != end)
        {
            if ((*it).wealth != wealth)
                it = trips.erase(it);
            else
            {
                if ((*it).strategy == strategy)
                    present += (*it).travellers;
                ++it;
            }
        }
        if (present < wanted)
        {
            unsigned short missing = wanted - present;
            bool found = false;
            for (it = trips.begin(); it != end && missing > 0; ++it)
            {
                if ((*it).strategy == strategy)
                {
                    found = true;
                    if ((*it).state == 4 || (*it).state == 5)
                    {
                        (*it).travellers += missing;
                        missing = 0;
                    }
                }
            }
            if (missing != 0)
                trips.push_back(Trip_006C27E0(missing, wealth, strategy, 0, found ? 4 : 0));
        }
        else if (present > wanted)
        {
            unsigned short excess = present - wanted;
            it = trips.begin();
            while (it != end && excess > 0)
            {
                if ((*it).strategy == strategy && (*it).state == 4)
                {
                    Trip_006C27E0 &trip = *it;
                    if (trip.travellers > excess)
                    {
                        trip.travellers -= excess;
                        excess = 0;
                        ++it;
                    }
                    else
                    {
                        excess -= trip.travellers;
                        it = trips.erase(it);
                    }
                }
                else
                    ++it;
            }
            it = trips.begin();
            while (it != end && excess > 0)
            {
                if ((*it).strategy == strategy)
                {
                    Trip_006C27E0 &trip = *it;
                    if (trip.travellers > excess)
                    {
                        trip.travellers -= excess;
                        excess = 0;
                        ++it;
                    }
                    else
                    {
                        excess -= trip.travellers;
                        it = trips.erase(it);
                    }
                }
                else
                    ++it;
            }
        }
    }
}
#pragma code_seg()
// @place 006C0FF0 ?clear@?$_List_base@UTrip_006C27E0@@V?$allocator@UTrip_006C27E0@@@_STL@@@_STL@@QAEXXZ
