#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cISC4Lot.h"
#include "SC4Percentage.h"

struct R_4C41_004C4160 { char p[8]; unsigned short id; };
struct D_4C41_004C4160 { virtual void v0_004C4160(); virtual void v1_004C4160(); virtual void Release(); virtual void v3(); virtual void v4(); virtual void v5_004C4160(); virtual void v6_004C4160(); virtual void v7_004C4160(); virtual void v8_004C4160(); virtual void v9_004C4160(); virtual void v10_004C4160();  virtual R_4C41_004C4160 *Get(); };
struct P_4C41_004C4160 { virtual bool QI(unsigned int, void **); virtual void v1_004C4160(); virtual void v2_004C4160(); virtual void v3(); virtual void v4(); virtual void v5_004C4160(); virtual void v6_004C4160(); virtual void v7_004C4160();  virtual void GetPos(cS3DVector3 *); };
// one float (4 bytes of frame), returned through a hidden pointer, so the class has a constructor
struct Occupancy_004C53A0 { float value; Occupancy_004C53A0(float v) : value(v) {} };
extern cISC4City *g1_00b43cec_004C4160;
extern cISC4LotManager *g2_00b43d08_004C4160;
#pragma code_seg(".text$004C4160")
int __cdecl G232F_004C4160_004C4160(P_4C41_004C4160 *p)
{
    int result = 0;
    cS3DVector3 pos;
    int cx, cz;
    p->GetPos(&pos);
    g1_00b43cec_004C4160->PositionToCell(pos.x, pos.z, cx, cz);
    cISC4Lot *o = g2_00b43d08_004C4160->GetLot(cx, cz, 0);
    if (o)
    {
        result = o->GetCapacity(o->GetOccupantWealth());
        if (result == 0)
        {
            D_4C41_004C4160 *d = 0;
            if (p->QI(0x87dda3a9, (void **)&d))
            {
                result = d->Get()->id;
                d->Release();
            }
        }
    }
    return result;
}
#pragma code_seg()
// slot names and types as in the integrated 006C3100
struct BuildingInfo_004C53A0 { unsigned int purpose; unsigned int wealth; unsigned short growthStage; };
struct cISC4BuildingDevelopmentSimulator_004C53A0 {
    virtual void v0_004C53A0(); virtual void v1_004C53A0(); virtual void v2_004C53A0(); virtual void v3_004C53A0(); virtual void v4_004C53A0(); virtual void v5_004C53A0(); virtual void v6_004C53A0(); virtual void v7_004C53A0(); virtual void v8_004C53A0(); virtual void v9_004C53A0(); virtual void v10_004C53A0(); virtual void v11_004C53A0(); virtual void v12_004C53A0(); virtual void v13_004C53A0(); virtual void v14_004C53A0(); virtual void v15_004C53A0(); virtual void v16_004C53A0(); virtual void v17_004C53A0(); virtual void v18_004C53A0(); virtual void v19_004C53A0(); virtual void v20_004C53A0(); virtual void v21_004C53A0(); virtual void v22_004C53A0(); virtual void v23_004C53A0(); virtual void v24_004C53A0(); virtual void v25_004C53A0(); virtual void v26_004C53A0(); virtual void v27_004C53A0(); virtual void v28_004C53A0(); virtual void v29_004C53A0();
    virtual unsigned int GetDeveloperType(unsigned int purpose, unsigned int wealth);   // +0x78
    virtual void v31_004C53A0(); virtual void v32_004C53A0(); virtual void v33_004C53A0(); virtual void v34_004C53A0(); virtual void v35_004C53A0(); virtual void v36_004C53A0(); virtual void v37_004C53A0(); virtual void v38_004C53A0();
    virtual BuildingInfo_004C53A0 *GetBuildingProfile(unsigned int buildingId);   // +0x9c
};
extern cISC4BuildingDevelopmentSimulator_004C53A0 *gBuildingDevelopment_004C53A0;   // 0xB43D68
#pragma code_seg(".text$004C53A0")
int __cdecl F_004C53A0(P_4C41_004C4160 *occupant)
{
    int result = 0;
    int cellX, cellZ;
    cS3DVector3 position;
    occupant->GetPos(&position);
    g1_00b43cec_004C4160->PositionToCell(position.x, position.z, cellX, cellZ);
    cISC4Lot *lot = g2_00b43d08_004C4160->GetLot(cellX, cellZ, 0);
    if (lot)
    {
        int wealth = lot->GetOccupantWealth();
        int buildingType = lot->GetBuildingType(1);
        if (buildingType)
        {
            cISC4BuildingDevelopmentSimulator_004C53A0 *development = gBuildingDevelopment_004C53A0;
            BuildingInfo_004C53A0 *info = development->GetBuildingProfile(buildingType);
            development->GetDeveloperType(info->purpose, wealth);
            float occupancy = lot->GetOccupancy().value;
            result = (int)(occupancy * (float)(unsigned int)G232F_004C4160_004C4160(occupant));
        }
    }
    return result;
}
#pragma code_seg()
struct Q_004C6BF0;   // the window query, only passed on here
bool __cdecl F_004C6BF0(Q_004C6BF0 *query, int controlId, unsigned int value);   // writes a number into a text control
// Shows how full the occupant's building is, in percent of its capacity.
// The result of 004C53A0 stays on the x87 stack over the call of 004C4160: cl does that when the body of 004C4160 is in the same file.
#pragma code_seg(".text$004C92A0")
bool __cdecl F_004C92A0(Q_004C6BF0 *query, int controlId, bool isSet, P_4C41_004C4160 *occupant)
{
    if (isSet && occupant)
    {
        float share = (float)(unsigned int)F_004C53A0(occupant) / (float)(unsigned int)G232F_004C4160_004C4160(occupant);
        F_004C6BF0(query, controlId, (int)(share * 100.0f));
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSC4ViewInputControlQuery/GM1516_004C4160_MU.cpp
// merge-vas: 004C92A0
