//@@block 005E2CE0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned int uint;
struct RectC { int x0, y0, x1, y1; };
struct CellC { V4 V4 V4 virtual uint flags(); V16 V4 virtual int type(); };
struct GridC { V4 V1 V1 virtual CellC* get(int, int, int); V4 virtual char r2(int, uint, RectC*); virtual char r1(int, uint, RectC*); };
struct HgtC { V4 V4 V4 V1 V1 virtual float h(int, int); };
extern HgtC* DAT_00b43cf4;
extern GridC* DAT_00b43d08;
#pragma code_seg(".text$005E2CE0")
char FUN_005e2ce0(int a1, float a2, int a3, uint* a4, float* a5)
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







