#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct K2 { unsigned t, g, i; };
struct Pos2 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3*); };
struct Occ2 { V1 virtual void AddRef(); V16 V16 V4 V4 V4 V1 V1 virtual Pos2* s48(); };
struct Veh2 { virtual void vfn_0x00(); virtual void AddRef();
    virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void s30(int, int); };
struct Fac2 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual Veh2* Create(unsigned, cS3DVector3*, unsigned, K2*, int, int, int); };
struct Mgr2 { V16 V16 V4 V4 V1 V1 V1 virtual Fac2* s43(); };
extern Mgr2* g2_b43cec;
struct Info2 { char pad_u1[4]; unsigned inst; Veh2* veh; char pad_u2[0xd]; bool b19; char pad_u3[2]; Occ2* occ; };
struct Crew2 { void F(Occ2* occ, Info2* info); };
#pragma code_seg(".text$00605740")
void Crew2::F(Occ2* occ, Info2* info)
{
    cS3DVector3 pos;
    pos.x = 0; pos.y = 0; pos.z = 0;
    if (occ) occ->s48()->GetPos(&pos);
    K2 k;
    k.t = 0x5ad0e817; k.g = 0xbadb57f1; k.i = info->inst;
    Fac2* f = g2_b43cec->s43();
    if (f)
    {
        Veh2* v = f->Create(0x4002, &pos, 0x3b000, &k, 0, 0x32, 0);
        if (v)
        {
            v->s30(2, 0);
            info->veh = v;
            v->AddRef();
            info->b19 = 1;
            info->occ = occ;
            if (occ) occ->AddRef();
        }
    }
}
#pragma code_seg()





