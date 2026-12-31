#include <vector>
#include "cSC4TripData.h"

typedef std::vector<unsigned char> cSC4CompressedRoute_004C3860;

struct cSC4RouteStep_004C3860
{
    int position;
    unsigned char direction;
    unsigned char unknown_0x05[7];
};

class cSC4CompressedRouteReader_004C3860
{
public:
    void Init(const cSC4CompressedRoute_004C3860* route);
    bool Next(cSC4RouteStep_004C3860* step);

protected:
    const cSC4CompressedRoute_004C3860* mpRoute;
    const unsigned char* mpCursor;
    unsigned char mState[4];
    unsigned short mCount;
    unsigned short mLength;
    unsigned char mBits[4];
    int mReserved;
};

class cSC4ViewInputControlQuery_004C3860
{
public:
    unsigned int GetRouteTravelTypes(cSC4TripData &trip, bool reverse);
};

#pragma code_seg(".text$004C3860")
unsigned int cSC4ViewInputControlQuery_004C3860::GetRouteTravelTypes(cSC4TripData &trip, bool reverse)
{
    unsigned int mask = 0;
    cSC4CompressedRouteReader_004C3860 reader;
    if (!(trip.flags & 1) && reverse)
        reader.Init(&trip.returnRoute);
    else
        reader.Init(&trip.route);

    cSC4RouteStep_004C3860 step;
    while (reader.Next(&step))
        mask |= 1u << step.direction;
    return mask;
}
#pragma code_seg()
