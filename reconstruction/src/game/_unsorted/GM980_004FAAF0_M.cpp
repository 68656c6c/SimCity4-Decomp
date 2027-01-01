#include "cISC4FireProtectionSimulator.h"
#include "cISC4PoliceSimulator.h"
#include "cISTETerrain.h"
#include "cSC4Aircraft.h"

extern float g_b21af8_4FA;   // coordinate of a point that was not set yet
extern cISC4PoliceSimulator *g_b43d98_4FA;
extern cISC4FireProtectionSimulator *g_b43d78_4FA;
extern SC4Percentage g_b098dc_4FA;   // efficiency without a station
extern cISTETerrain *g_b43cf4_4FA;
struct Lot_4FA { uint32_t kind; cISC4Occupant *occupant; };   // kind 0: an occupant
struct X_4FA {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual bool Find(uint32_t, cS3DVector3 *); cSC4Aircraft *Dispatch(cSC4Aircraft *aircraft, Lot_4FA *source, uint32_t destination, uint32_t a4, uint32_t a5); };
#pragma code_seg(".text$004FAAF0")
cSC4Aircraft *X_4FA::Dispatch(cSC4Aircraft *aircraft, Lot_4FA *source, uint32_t destination, uint32_t a4, uint32_t a5)
{
    if (aircraft) {
        cS3DVector3 position;
        position.x = g_b21af8_4FA; position.y = g_b21af8_4FA; position.z = g_b21af8_4FA;
        if (!Find(destination, &position)) return 0;
        cISTETerrain *terrain = g_b43cf4_4FA;
        position.y = (terrain->LocationIsInBounds(position.x, position.z) ? terrain->GetAltitude(position.x, position.z) : terrain->GetSeaLevel()) + 200.0f;
        aircraft->SetDestination(position);
        bool isPolice = aircraft->AsOccupant()->IsOccupantGroup(0x4301);
        SC4Percentage efficiency = g_b098dc_4FA;
        if (source->kind == 0) {
            cISC4Occupant *station = source->occupant;
            if (station) {
                if (isPolice) { cISC4PoliceSimulator *police = g_b43d98_4FA; if (police->IsPoliceStation(station)) efficiency = police->GetStationEfficiency(station); }
                else { cISC4FireProtectionSimulator *fire = g_b43d78_4FA; if (fire->IsFireStation(station)) efficiency = fire->GetStationEfficiency(station); }
            }
        }
        aircraft->stationEfficiency = efficiency;
        if (isPolice) {
            aircraft->PushState(0x35, 0, 10000.0f, false, 0, 0, 0);
            aircraft->PushState(0x33, 0, -1.0f, false, 0, 0, 0);
        } else {
            aircraft->PushState(0x39, 0, -1.0f, false, 0, 0, 0);
        }
    }
    return aircraft;
}
#pragma code_seg()
