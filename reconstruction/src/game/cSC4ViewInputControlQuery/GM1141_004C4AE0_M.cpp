#include "cSC4CompressedRouteReader.h"
#include "cSC4TripData.h"
#include "SC4Rect.h"

struct Q_4C4 { char unknown_0x00[0x98]; int mode; bool DoesRouteCrossCell(cSC4TripData &trip, const SC4Rect<int32_t> &rect, bool alt); };
#pragma code_seg(".text$004C4AE0")
bool Q_4C4::DoesRouteCrossCell(cSC4TripData &trip, const SC4Rect<int32_t> &rect, bool alt)
{
    int x = trip.destinationX;
    int z = trip.destinationZ;
    if (rect.Contains(x, z)) return true;
    cSC4CompressedRouteReader reader;
    if (!(trip.flags & 1) && alt) reader.SetData(&trip.returnRoute);
    else reader.SetData(&trip.route);
    cSC4CompressedRouteReader::UncompressedData cell;
    if (mode == 1) {
        while (reader.GetNext(cell)) {
            if (cell.travelType != 6) { int cx = cell.x; int cz = cell.z; if (rect.Contains(cx, cz)) return true; }
        }
    } else if (mode == 2) {
        while (reader.GetNext(cell)) {
            if (cell.travelType == 6) { int cx = cell.x; int cz = cell.z; if (rect.Contains(cx, cz)) return true; }
        }
    } else {
        while (reader.GetNext(cell)) { int cx = cell.x; int cz = cell.z; if (rect.Contains(cx, cz)) return true; }
    }
    return false;
}
#pragma code_seg()
