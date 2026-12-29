//@@block 004C4AE0
struct Cell_4C4 { short x, y; char type; char pad_0xad[7]; };
struct Reader_4C4 { char d[0x18]; void SetData(void* r); bool GetNext(Cell_4C4*); };
struct Rect_4C4 { int x0, y0, x1, y1; };
struct Route_4C4 { char pad_0xad[0x1e]; unsigned char flags; char p2; short x; short y; };
struct Q_4C4 { char pad_0xad[0x98]; int mode; bool Does(Route_4C4* r, Rect_4C4* rc, bool alt); };
#define IN_4C4(X,Y) ((X) >= rc->x0 && (Y) >= rc->y0 && (X) <= rc->x1 && (Y) <= rc->y1)
#pragma code_seg(".text$004C4AE0")
bool Q_4C4::Does(Route_4C4* r, Rect_4C4* rc, bool alt)
{
    int x = r->x; int y = r->y;
    if (IN_4C4(x, y)) return true;
    Reader_4C4 rd;
    if (!(r->flags & 1) && alt) rd.SetData((char*)r + 0xc);
    else rd.SetData(r);
    Cell_4C4 c;
    if (mode == 1) {
        while (rd.GetNext(&c)) {
            if (c.type != 6) { int cx = c.x; int cy = c.y; if (IN_4C4(cx, cy)) return true; }
        }
    } else if (mode == 2) {
        while (rd.GetNext(&c)) {
            if (c.type == 6) { int cx = c.x; int cy = c.y; if (IN_4C4(cx, cy)) return true; }
        }
    } else {
        while (rd.GetNext(&c)) { int cx = c.x; int cy = c.y; if (IN_4C4(cx, cy)) return true; }
    }
    return false;
}
#pragma code_seg()







