#include "cSC4TripData.h"
#include "SC4Rect.h"

struct Cell_4C4 { short x, y; char type; char unknown_0x05[7]; };
struct Reader_4C4 { char d[0x18]; void SetData(const cRouteSteps *route); bool GetNext(Cell_4C4*); };
struct Q_4C4 { char unknown_0x00[0x98]; int mode; bool DoesRouteCrossCell(cSC4TripData &trip, const SC4Rect<int32_t> &rect, bool alt); };
#pragma code_seg(".text$004C4AE0")
bool Q_4C4::DoesRouteCrossCell(cSC4TripData &trip, const SC4Rect<int32_t> &rect, bool alt)
{
    int x = trip.destinationX;
    int y = trip.destinationZ;
    if (rect.Contains(x, y)) return true;
    Reader_4C4 rd;
    if (!(trip.flags & 1) && alt) rd.SetData(&trip.returnRoute);
    else rd.SetData(&trip.route);
    Cell_4C4 c;
    if (mode == 1) {
        while (rd.GetNext(&c)) {
            if (c.type != 6) { int cx = c.x; int cy = c.y; if (rect.Contains(cx, cy)) return true; }
        }
    } else if (mode == 2) {
        while (rd.GetNext(&c)) {
            if (c.type == 6) { int cx = c.x; int cy = c.y; if (rect.Contains(cx, cy)) return true; }
        }
    } else {
        while (rd.GetNext(&c)) { int cx = c.x; int cy = c.y; if (rect.Contains(cx, cy)) return true; }
    }
    return false;
}
#pragma code_seg()
