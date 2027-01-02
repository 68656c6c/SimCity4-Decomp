#include "cS3DVector3.h"
struct K8Xf_00575B70 {
    unsigned char f0, f1; float m[9]; float p[3]; float s;
    K8Xf_00575B70() { f1 = 0; f0 = 0; m[0] = 1.0f; m[3] = 0; m[6] = 0; m[1] = 0; m[4] = 1.0f; m[7] = 0; m[2] = 0; m[5] = 0; m[8] = 1.0f; s = 1.0f; p[0] = 0; p[1] = 0; p[2] = 0; } };
struct K8Terr_00575B70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual float Height(float x, float z); };
struct K8Eff_00575B70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void Apply(K8Xf_00575B70 *t); };
struct K8Pt_00575B70 { float x, z; };
struct K8Dis_00575B70 { char unknown_0x00[0x1c]; K8Terr_00575B70 *terr; void PlaceParticleEffect(K8Eff_00575B70 *e, K8Pt_00575B70 *pt); };
#pragma code_seg(".text$00575B70")
void K8Dis_00575B70::PlaceParticleEffect(K8Eff_00575B70 *e, K8Pt_00575B70 *pt)
{
    K8Xf_00575B70 t;
    cS3DVector3 v;
    v.x = pt->x;
    v.z = pt->z;
    v.y = terr->Height(v.x, v.z);
    t.p[0] = v.x;
    t.p[1] = v.y;
    t.p[2] = v.z;
    t.f1 |= 1; // KEEP-WORSE: the flags are set before Apply in the original
    t.f0++;
    e->Apply(&t);
}
#pragma code_seg()




