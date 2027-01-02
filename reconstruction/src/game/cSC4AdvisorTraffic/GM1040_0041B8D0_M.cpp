#include "cISC4AdvisorSystem.h"

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned short ushort;
struct TrafficStats { char unknown_0x00[0x118]; ushort road, rail, highway, street; char pad_u1[4]; ushort avenue, subway, elrail, monorail; char pad_u2[2]; ushort dirtroad, groundhwy; char pad_u3[2]; ushort pothole; char pad_u4[2]; ushort bus; char pad_u5[0x12]; ushort train; char pad_u6[0x12]; ushort subwaySt; char pad_u7[0x12]; ushort elevated; char pad_u8[0x12]; ushort monorailSt; char pad_u9[0x12]; ushort freight; char pad_u10[0x12]; ushort rapid; };
struct cNetMgr { V16 V16 V1 V1 virtual TrafficStats *GetStats(); };
struct cCounter {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual int Count(int type, int stage); };
struct cPortMgr {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual cCounter *GetCounter(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual unsigned GetVolume(); };
struct cISC4App { V64 V4 V4 V4 virtual cPortMgr *GetSeaports(); virtual cPortMgr *GetAirports(); };
extern cNetMgr *DAT_00b43da8;
extern cISC4App *DAT_00b43cec;
extern cISC4AdvisorSystem *gAdvisorSystem;   // 0x00B207C0
#pragma code_seg(".text$0041B8D0")
void update_occupant_variables()
{
    cISC4App *app = DAT_00b43cec;
    cISC4AdvisorSystem *advisors = gAdvisorSystem;
    TrafficStats *s = DAT_00b43da8->GetStats();
    advisors->SetGlobalValue("g_monorail_station_count", s->monorailSt);
    advisors->SetGlobalValue("g_elevated_station_count", s->elevated);
    advisors->SetGlobalValue("g_bus_station_count", s->bus);
    advisors->SetGlobalValue("g_train_station_count", s->train);
    advisors->SetGlobalValue("g_subway_station_count", s->subwaySt);
    advisors->SetGlobalValue("g_elevated_station_count", s->elevated);
    advisors->SetGlobalValue("g_train_freight_depot_count", s->freight);
    advisors->SetGlobalValue("g_num_rapidtransit_transitions", s->rapid);
    advisors->SetGlobalValue("g_pothole_count", s->pothole);
    advisors->SetGlobalValue("g_road_tile_count", s->road);
    advisors->SetGlobalValue("g_rail_tile_count", s->rail);
    advisors->SetGlobalValue("g_subway_tile_count", s->subway);
    advisors->SetGlobalValue("g_highway_tile_count", s->highway);
    advisors->SetGlobalValue("g_street_tile_count", s->street);
    advisors->SetGlobalValue("g_avenue_tile_count", s->avenue);
    advisors->SetGlobalValue("g_elevated_rail_tile_count", s->elrail);
    advisors->SetGlobalValue("g_monorail_tile_count", s->monorail);
    advisors->SetGlobalValue("g_dirtroad_tile_count", s->dirtroad);
    advisors->SetGlobalValue("g_groundhighway_tile_count", s->groundhwy);
    cCounter *a = app->GetAirports()->GetCounter();
    advisors->SetGlobalValue("g_airport_count", a->Count(0xe, 0x1f));
    advisors->SetGlobalValue("g_medium_airport_count", a->Count(4, 0x1f));
    advisors->SetGlobalValue("g_small_airport_count", a->Count(2, 0x1f));
    advisors->SetGlobalValue("g_large_airport_count", a->Count(8, 0x1f));
    advisors->SetGlobalValue("g_medium_airport_s1_count", a->Count(4, 1));
    advisors->SetGlobalValue("g_small_airport_s1_count", a->Count(2, 1));
    advisors->SetGlobalValue("g_large_airport_s1_count", a->Count(8, 1));
    advisors->SetGlobalValue("g_medium_airport_s2_count", a->Count(4, 2));
    advisors->SetGlobalValue("g_small_airport_s2_count", a->Count(2, 2));
    advisors->SetGlobalValue("g_large_airport_s2_count", a->Count(8, 2));
    advisors->SetGlobalValue("g_medium_airport_s3_count", a->Count(4, 4));
    advisors->SetGlobalValue("g_small_airport_s3_count", a->Count(2, 4));
    advisors->SetGlobalValue("g_large_airport_s3_count", a->Count(8, 4));
    cCounter *p = app->GetSeaports()->GetCounter();
    advisors->SetGlobalValue("g_seaport_count", p->Count(0xe, 0x1f));
    advisors->SetGlobalValue("g_seaport_s1_count", p->Count(0xe, 1));
    advisors->SetGlobalValue("g_seaport_s2_count", p->Count(0xe, 2));
    advisors->SetGlobalValue("g_seaport_s3_count", p->Count(0xe, 4));
    advisors->SetGlobalValue("g_seaport_volume", app->GetSeaports()->GetVolume());
}
#pragma code_seg()




