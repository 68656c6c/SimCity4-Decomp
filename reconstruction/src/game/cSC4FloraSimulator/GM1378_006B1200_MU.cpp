#include "cS3DVector3.h"
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
struct Info8_006B1200 { int pad[3]; char flag; };
struct MN8_006B1200 { int pad[5]; Info8_006B1200* val; };
struct Map8_006B1200 { MN8_006B1200* header; MN8_006B1200** find(MN8_006B1200** out, unsigned* key); };
extern Map8_006B1200 DAT_00b49050_006B1200;
struct Ter8_006B1200 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual float GetSea(); };
struct Hgt8_006B1200 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual float Height(float x, float z, int f); };
struct Ntf8_006B1200 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void Notify(void* o, int f); };
struct Typ8_006B1200 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned GetType(); };
struct Occ8_006B1200 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3* p); virtual void SetPos(cS3DVector3* p); };
struct Self8_006B1200 { char pad[0x14]; Ntf8_006B1200* ntf; int p18, p1c; Ter8_006B1200* ter; Hgt8_006B1200* hgt; void AdjustFloraPositionFromTerrainChange(Occ8_006B1200* o, Typ8_006B1200* t); };
#pragma code_seg(".text$006B1200")
void Self8_006B1200::AdjustFloraPositionFromTerrainChange(Occ8_006B1200* o, Typ8_006B1200* t)
{
    float sea = ter->GetSea();
    MN8_006B1200* it;
    {
        unsigned type = t->GetType();
        DAT_00b49050_006B1200.find(&it, &type);
    }
    Info8_006B1200* info;
    if (it != DAT_00b49050_006B1200.header)
    {
        info = it->val;
    }
    else
    {
        info = 0;
    }
    cS3DVector3 pos;
    o->GetPos(&pos);
    float h = hgt->Height(pos.x, pos.z, 0);
    if (!info->flag && h < sea)
    {
        h = sea;
    }
    if ((float)fabs(h - pos.y) >= 0.001f)
    {
        pos.y = h;
        o->SetPos(&pos);
        ntf->Notify(o, 1);
    }
}
#pragma code_seg()





