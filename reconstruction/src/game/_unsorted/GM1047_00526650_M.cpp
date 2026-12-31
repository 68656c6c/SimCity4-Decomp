#include "cS3DVector3.h"
struct Occ18 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3* p); };
extern float DAT_00b227e0;
float __cdecl FUN_005d6f90(cS3DVector3* a, cS3DVector3* b);
struct Filt18 { int pad[6]; float radius; cS3DVector3 center; bool Base(Occ18* o); bool F(Occ18* o); };
#pragma code_seg(".text$00526650")
bool Filt18::F(Occ18* o)
{
    bool r = Base(o);
    if (r && radius > 0.0f) {
        cS3DVector3 p;
        p.x = DAT_00b227e0; p.y = DAT_00b227e0; p.z = DAT_00b227e0;
        o->GetPos(&p);
        p.y = center.y;
        if (FUN_005d6f90(&p, &center) < radius) return false;
    }
    return r;
}
#pragma code_seg()




