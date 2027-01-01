#include <list>
#include <new>
#include <stddef.h>
#include "cISC4FireProtectionSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4OccupantManager.h"
#include "cISC4PoliceSimulator.h"
#include "cISTETerrain.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cSC4Aircraft.h"

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_004FC440;
__forceinline OccupantList_004FC440::iterator FindOccupant_004FC440(OccupantList_004FC440::iterator f, OccupantList_004FC440::iterator l, cISC4Occupant *occupant)
{
    for (; f != l; ++f)
        if (*f == occupant)
            break;
    return f;
}
struct tDispatchLocation_004FC440 { int kind; cISC4Occupant *occupant; };   // kind 0: an occupant
extern cISC4PoliceSimulator *DAT_00b43d98_004FC440;
extern cISC4FireProtectionSimulator *DAT_00b43d78_004FC440;
extern cISC4LotManager *DAT_00b43d08_004FC440;
extern cISC4OccupantManager *DAT_00b43d0c_004FC440;
extern cISTETerrain *DAT_00b43cf4_004FC440;
extern float DAT_00b21af8_004FC440;
extern SC4Percentage DAT_00b098dc_004FC440;   // efficiency without a station
struct TN2_830_004FC440 { int c; TN2_830_004FC440 *p, *l, *r; cISC4Occupant *key; cSC4Aircraft *val; };
struct MapIt830_004FC440 { TN2_830_004FC440 *n; int FUN_005d17c0(); };
struct cSC4AircraftManager_004FC440 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual bool s19_004FC440(int, cS3DVector3 *);
    char pad[0xa88 - 4];
    TN2_830_004FC440 *fa88;
    cSC4Aircraft *CreateAircraft(int, tDispatchLocation_004FC440 *k, int a3, int, int, int, int);
};
#pragma code_seg(".text$004FC440")
cSC4Aircraft *cSC4AircraftManager_004FC440::CreateAircraft(int, tDispatchLocation_004FC440 *k, int a3, int, int, int, int)
{
    SC4Percentage efficiency = DAT_00b098dc_004FC440;
    cSC4Aircraft *found = 0;
    bool isPolice = false;
    if (k->kind == 0)
    {
        cISC4Occupant *station = k->occupant;
        if (station != 0)
        {
            cISC4PoliceSimulator *police = DAT_00b43d98_004FC440;
            if (police->IsPoliceStation(station))
            {
                isPolice = true;
                efficiency = police->GetStationEfficiency(station);
            }
            else
            {
                cISC4FireProtectionSimulator *fire = DAT_00b43d78_004FC440;
                if (fire->IsFireStation(station))
                    efficiency = fire->GetStationEfficiency(station);
            }
            cISC4Lot *lot = DAT_00b43d08_004FC440->GetOccupantLot(station);
            if (lot != 0)
            {
                {
                    OccupantList_004FC440 occupants;
                    lot->GetLotOccupants(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
                    TN2_830_004FC440 *hdr = fa88;
                    {
                    MapIt830_004FC440 it;
                    it.n = hdr->l;
                    if (it.n != hdr)
                    {
                        OccupantList_004FC440::iterator le = occupants.end();
                        OccupantList_004FC440::iterator lb = occupants.begin();
                        do
                        {
                            cISC4Occupant *key = it.n->key;
                            cSC4Aircraft *v = it.n->val;
                            if (FindOccupant_004FC440(lb, le, key) != le)
                            {
                                found = v;
                                break;
                            }
                            it.FUN_005d17c0();
                        }
                        while (it.n != hdr);
                    }
                    }
                    DAT_00b43d0c_004FC440->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
                }
                if (found != 0)
                {
                    {
                    cS3DVector3 p(DAT_00b21af8_004FC440, DAT_00b21af8_004FC440, DAT_00b21af8_004FC440);
                    if (!s19_004FC440(a3, &p))
                        return 0;
                    cISTETerrain *terrain = DAT_00b43cf4_004FC440;
                    float ht;
                    if (terrain->LocationIsInBounds(p.x, p.z))
                        ht = terrain->GetAltitude(p.x, p.z);
                    else
                        ht = terrain->GetSeaLevel();
                    p.y = ht + 200.0f;
                    found->SetDestination(p);
                    }
                    found->stationEfficiency = efficiency;
                    if (isPolice)
                    {
                        found->PushState(0x35, 0, 10000.0f, false, 0, 0, 0);
                        found->PushState(0x33, 0, -1.0f, false, 0, 0, 0);
                        return found;
                    }
                    found->PushState(0x39, 0, -1.0f, false, 0, 0, 0);
                }
            }
        }
    }
    return found;
}
#pragma code_seg()
