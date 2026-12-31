#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
struct M_Item { char d[0x34]; };
struct M_Cfg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual unsigned Count(); virtual M_Item** Objects(); };
struct M_Occ {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3*); };
struct M_Lot;
struct M_Mgr { V16 V16 V4 V1 V1 V1 virtual void GetObjPos(M_Lot*, M_Cfg*, M_Item*, cS3DVector3*, int*); };
extern M_Mgr* DAT_00b43d20;
struct M_Lot { char unknown_0x00[0x34]; M_Cfg* cfg; M_Item* GetLotConfigurationObject(M_Occ* o); };
#pragma code_seg(".text$006BFEA0")
M_Item* M_Lot::GetLotConfigurationObject(M_Occ* o)
{
    M_Cfg* c = cfg;
    if (c) {
        unsigned n = c->Count();
        M_Item** arr = cfg->Objects();
        if (arr) {
            cS3DVector3 pos;
            o->GetPos(&pos);
            for (unsigned i = 0; i < n; i++) {
                M_Item* it = &(*arr)[i];
                cS3DVector3 v;
                int r;
                DAT_00b43d20->GetObjPos(this, cfg, it, &v, &r);
                if ((float)fabs(v.x - pos.x) < 0.1f && (float)fabs(v.z - pos.z) < 0.1f)
                    return it;
            }
        }
    }
    return 0;
}
#pragma code_seg()







