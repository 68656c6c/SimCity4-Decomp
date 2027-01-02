#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct G994_Xf_00605940 { bool a, b; float m[9]; cS3DVector3 t; float s; };
struct G994_Eff_00605940 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Start(int);
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void SetXf(G994_Xf_00605940*); };
struct G994_EffMgr_00605940 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Create(const char*, G994_Eff_00605940**); };
struct G994_Occ2_00605940 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3*); virtual void vfn_0x24(); virtual void GetBounds(cS3DVector3*, cS3DVector3*); };
struct G994_Obj_00605940 { V16 V16 V16 virtual G994_Occ2_00605940* Occ(); };
extern G994_EffMgr_00605940* g994_b43d1c_00605940;
struct G994_NCC_00605940 { G994_Eff_00605940* CreateConstructionParticles(G994_Obj_00605940* o); };
#pragma code_seg(".text$00605940")
G994_Eff_00605940* G994_NCC_00605940::CreateConstructionParticles(G994_Obj_00605940* o)
{
    G994_Eff_00605940* e = 0;
    g994_b43d1c_00605940->Create("road_construction_dust", &e);
    if (!e)
    {
        return 0;
    }
    cS3DVector3 pos;
    o->Occ()->GetPos(&pos);
    cS3DVector3 mn, mx;
    o->Occ()->GetBounds(&mn, &mx);
    G994_Xf_00605940 x;
    pos.y = mx.y;
    x.t = pos;
    x.m[0] = 1.0f;
    x.m[3] = 0;
    x.m[6] = 0;
    x.m[1] = 0;
    x.m[4] = 1.0f;
    x.m[7] = 0;
    x.m[2] = 0;
    x.m[5] = 0;
    x.m[8] = 1.0f;
    x.s = 1.0f;
    x.b = true;
    x.a = true;
    e->SetXf(&x);
    e->Start(0);
    return e;
}
#pragma code_seg()




