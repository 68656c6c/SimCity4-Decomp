#include "cSC4CompressedRouteReader.h"
#include "cSC4TripData.h"

class cSC4ViewInputControlQuery_004C3860
{
public:
    unsigned int GetRouteTravelTypes(cSC4TripData &trip, bool reverse);
};

#pragma code_seg(".text$004C3860")
unsigned int cSC4ViewInputControlQuery_004C3860::GetRouteTravelTypes(cSC4TripData &trip, bool reverse)
{
    unsigned int mask = 0;
    cSC4CompressedRouteReader reader;
    if (!(trip.flags & 1) && reverse)
        reader.SetData(&trip.returnRoute);
    else
        reader.SetData(&trip.route);

    cSC4CompressedRouteReader::UncompressedData cell;
    while (reader.GetNext(cell))
        mask |= 1u << cell.travelType;
    return mask;
}
#pragma code_seg()
