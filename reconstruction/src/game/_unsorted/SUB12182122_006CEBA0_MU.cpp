struct City_EBA0_006CEBA0 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0();
    virtual void GetLocation(int *x, int *z); virtual void b1(); virtual void GetSize(int *x, int *z); };
struct Cell_EBA0_006CEBA0 { City_EBA0_006CEBA0 *city; };
struct Grid_EBA0_006CEBA0 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void c0(); virtual void c1(); virtual void c2();
    virtual Cell_EBA0_006CEBA0 *GetCell(int x, int z); };
struct Region_EBA0_006CEBA0 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void bA0(); virtual void bA1(); virtual void bA2(); virtual void bA3();
    virtual void bB0(); virtual void bB1(); virtual void bB2(); virtual void bB3();
    virtual void bC0(); virtual void bC1(); virtual void bC2(); virtual void bC3();
    virtual void bD0(); virtual void bD1(); virtual void bD2(); virtual void bD3();
    virtual void c0(); virtual void c1(); virtual void c2();
    virtual Grid_EBA0_006CEBA0 *GetGrid(); virtual City_EBA0_006CEBA0 *GetCity(); };
extern Region_EBA0_006CEBA0 *g_b43c94_006CEBA0;
#pragma code_seg(".text$006CEBA0")
bool FUN_006ceba0_006CEBA0(City_EBA0_006CEBA0 *city, int x, int z, int *ox, int *oz)
{
    City_EBA0_006CEBA0 *cur = g_b43c94_006CEBA0->GetCity();
    *oz = 0;
    *ox = 0;
    int sx, sz;
    city->GetSize(&sx, &sz);
    int d = -1;
    if (x < 0) d = 3;
    else if (z < 0) d = 0;
    else if (x >= sx * 64) d = 1;
    else if (z >= sz * 64) d = 2;
    int lx, lz;
    city->GetLocation(&lx, &lz);
    int cx = x / 64, cz = z / 64;
    int fx = x % 64;
    int fz = z % 64;
    switch (d)
    {
    case 3: lx -= 1; lz += cz; break;
    case 0: lx += cx; lz -= 1; break;
    case 1: lx += sx; lz += cz; break;
    case 2: lx += cx; lz += sz; break;
    }
    Grid_EBA0_006CEBA0 *grid = g_b43c94_006CEBA0->GetGrid();
    if (!grid) return false;
    Cell_EBA0_006CEBA0 *cell = grid->GetCell(lx, lz);
    if (!cell || cell->city != cur) return false;
    {
    int rx, rz;
    cur->GetLocation(&rx, &rz);
    int h, w;
    cur->GetSize(&w, &h);
    int dx = lx - rx, dz = lz - rz;
    switch (d)
    {
    case 1: *ox = -1; *oz = dz * 64 + fz; break;
    case 2: *ox = dx * 64 + fx; *oz = -1; break;
    case 3: *ox = w * 64; *oz = dz * 64 + fz; break;
    case 0: *ox = dx * 64 + fx; *oz = h * 64; break;
    }
    }
    return true;
}
#pragma code_seg()
