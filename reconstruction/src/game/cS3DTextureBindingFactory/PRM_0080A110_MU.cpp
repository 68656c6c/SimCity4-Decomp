#include "cIGZGDriver.h"
void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);
struct B80_0080A110 { char d[0x10]; B80_0080A110(unsigned n, unsigned *ids, void *f); unsigned AddRef(); };
struct E80_0080A110 {
    B80_0080A110 *bind; unsigned *ids; char m8; int mc; int m10; unsigned count; int levels; unsigned w; unsigned h; unsigned size;
    char r, g, b, a; char bpp; int fmt;
    E80_0080A110() { ids = 0; mc = 0; m10 = 0; m8 = 0; }
};
struct P80_0080A110 { unsigned count; unsigned m4, m8, mc, m10; unsigned m14; unsigned m18; };
struct HM80_0080A110 { E80_0080A110 *&Lookup(B80_0080A110 *const &k); };
extern int DAT_00abd774_0080A110[];
char __cdecl FindBitCounts80_0080A110(unsigned a, unsigned b, unsigned *r, unsigned *g, unsigned *bl, unsigned *al);
struct F80_0080A110 {
    char pad_u1[0x28]; HM80_0080A110 map; char pad_0x2c[0x58 - 0x2c]; unsigned mem; unsigned num; char pad_0x60[0x78 - 0x60]; cIGZGDriver *driver;
    void Find(unsigned a, unsigned b, unsigned c, int *levels, unsigned *w, unsigned *h);
    int FindBindingParams_0080A110(int a, unsigned b);
    E80_0080A110 *Create(P80_0080A110 *p);
};
#pragma code_seg(".text$0080A110")
E80_0080A110 *F80_0080A110::Create(P80_0080A110 *p)
{
    unsigned n = p->count;
    unsigned a14 = p->m14;
    unsigned a18 = p->m18;
    E80_0080A110 *e = new E80_0080A110;
    Find(p->m4, p->m8, p->mc, &e->levels, &e->w, &e->h);
    e->count = n;
    unsigned r, g, b, a;
    FindBitCounts80_0080A110(a14, a18, &r, &g, &b, &a);
    e->r = (char)r;
    e->g = (char)g;
    e->b = (char)b;
    e->a = (char)a;
    int fmt = FindBindingParams_0080A110(a14, a);
    int bpp = DAT_00abd774_0080A110[fmt];
    *(&e->bpp) = (char)bpp;
    int levels = e->levels;
    unsigned w = e->w;
    unsigned h = e->h;
    driver->GetError();
    e->ids = (unsigned *)operator new(n * 4);
    for (unsigned i = 0; i < n; i++)
    {
        e->ids[i] = driver->CreateTexture(fmt, w, h, levels, 2);
        if (driver->GetError() != 0)
        {
            driver->DeleteTextures(i, e->ids);
            operator delete(e);
            return 0;
        }
    }
    unsigned total = 0;
    for (int k = levels; k != 0; k--)
    {
        total += h * w;
        h >>= 1;
        w >>= 1;
    }
    e->size = total * bpp * n >> 3;
    e->fmt = fmt;
    {
        B80_0080A110 *bd = new B80_0080A110(n, e->ids, this);
        B80_0080A110 * c_41 = bd;
        bd->AddRef();
        e->bind = bd;
        HM80_0080A110 c_235 = map;
        map.Lookup(c_41) = e;
    }
    mem += e->size;
    num++;
    return e;
}
#pragma code_seg()
