#include "cSC4TripData.h"

template<class B, int N> struct G166P_Idx_007136B0 {};
template<class B, int N> struct G166P_Fill_007136B0 : G166P_Fill_007136B0<B, N-1> { virtual void f(G166P_Idx_007136B0<B, N>) = 0; };
template<class B> struct G166P_Fill_007136B0<B, 0> : B {};
struct G166P_Z_007136B0 {};
struct G166P_Cell_007136B0 { virtual void a0(); virtual void a1(); virtual void a2(); virtual int Val(); };
struct G166P_Grid_007136B0 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5();
    virtual G166P_Cell_007136B0 *At(int x, int y, int z);
};
extern G166P_Grid_007136B0 *DAT_00b43d08;
struct G166P_L0_007136B0 : G166P_Fill_007136B0<G166P_Z_007136B0, 0x50/4> {};
struct G166P_Obj_007136B0 : G166P_L0_007136B0 {
    virtual int V50(int cell, unsigned c);
    char pad_0x4[0x18c - 4];
    int minx, miny, maxx, maxy;
    int Lookup_007114E0(int a, int x, int y);
    unsigned Cap_0070DFF0(int cell, unsigned c);
    bool CapacityStillAvailable(cSC4TripData &trip);
};
#pragma code_seg(".text$007136B0")
bool G166P_Obj_007136B0::CapacityStillAvailable(cSC4TripData &trip)
{
    int x = trip.destinationX;
    int y = trip.destinationZ;
    int cell = 0;
    if (x < minx || y < miny || x > maxx || y > maxy)
    {
        cell = Lookup_007114E0(-1, x, y);
    }
    else
    {
        G166P_Cell_007136B0 *c = DAT_00b43d08->At(x, y, 0);
        if (c)
        {
            cell = c->Val();
        }
    }
    unsigned avail = 0;
    if (cell)
    {
        avail = (V50(cell, trip.wealth)) - Cap_0070DFF0(cell, trip.wealth);
    }
    return trip.travellers <= avail;
}
#pragma code_seg()
