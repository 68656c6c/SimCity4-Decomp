typedef unsigned int uint;
struct RectC { int x0, y0, x1, y1; };
struct CellC {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual uint flags();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual int type(); };
struct GridC {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual CellC* get(int, int, int);
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual char r2(int, uint, RectC*); virtual char r1(int, uint, RectC*); };
struct HgtC {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual float h(int, int); };
extern HgtC* DAT_00b43cf4;
extern GridC* DAT_00b43d08;
#pragma code_seg(".text$005E2CE0")
char GetLotWallEdgeFlags(int a1, float a2, int a3, uint* a4, float* a5)
{
    *a5 = a2 + 0.1f;
    HgtC* hg = DAT_00b43cf4;
    GridC* g = DAT_00b43d08;
    char ret = 0;
    for (int i = 0; i < 4; i++, a4++) {
        uint mask = 1 << i;
        RectC r;
        *a4 = 0;
        uint flags = 0;
        *(uint*)&a2 = 0x80000000;
        if (g->r1(a3, mask, &r)) {
            int x, y;
            for (x = r.x0; x <= r.x1; x++) {
                for (y = r.y0; y <= r.y1; y++) {
                    CellC* c = g->get(x, y, 0);
                    if (c) {
                        if (!(c->flags() & 1)) *a4 = 1;
                        if (c->type() != 6) flags |= *(uint*)&a2;
                    } else {
                        *a4 = 1;
                    }
                    *(uint*)&a2 >>= 1;
                    if (*(uint*)&a2 == 0) *(uint*)&a2 = 0x80000000;
                }
            }
            if (*a4) {
                RectC q;
                *a4 = flags;
                g->r2(a3, mask, &q);
                for (x = q.x0; x <= q.x1; x++) {
                    for (y = q.y0; y <= q.y1; y++) {
                        ret = 1;
                        float h = hg->h(x, y);
                        if (*a5 < h) *a5 = h;
                        a2 = h + 12582912.0f;
                        *a4 += (*(int*)&a2 + 0xb4c00000) * y * x + 1;
                    }
                }
            }
        }
    }
    return ret;
}
#pragma code_seg()







