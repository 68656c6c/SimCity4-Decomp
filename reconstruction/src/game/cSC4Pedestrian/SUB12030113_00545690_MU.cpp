#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#pragma intrinsic(sqrt)
extern void *PTR_FUN_00a80810_00545690;
void RZSTLFree(void *block);
struct Str56_00545690 { void *vt; char *p; int n; Str56_00545690(const char *); __forceinline ~Str56_00545690() { vt = &PTR_FUN_00a80810_00545690; if (p) RZSTLFree(p); } int _pad_prm[2]; };
extern const char *DAT_00b0a008_00545690;
extern float DAT_00b228dc_00545690;
struct Ped56_00545690;
struct Q56_00545690 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void GetPos(cS3DVector3 *);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void Update(Ped56_00545690 *, int, float); };
struct Crowd56_00545690 { int f0; int f04; Q56_00545690 *f08; };
struct Ped56_00545690 {
    V4 V4 V4 V1 V1 virtual void SetDir_00545690(cS3DVector3 *);
    V4 V1 V1 virtual void SetAnim_00545690(Str56_00545690 *);
    V4 V4 V1 virtual char HasFlag_00545690(int);
    V16 V4 V1 virtual void Idle_00545690();
    V1 V1 virtual Crowd56_00545690 *GetCrowd_00545690();
    V16 V16 V16 virtual void Tick_00545690();
    char pad_u1[0x3c]; float f40, f44, f48;
    char DoStraightLineTick_00545690(float);
    char DoQueueTick(float dt);
};
#pragma code_seg(".text$00545690")
char Ped56_00545690::DoQueueTick(float dt)
{
    Crowd56_00545690 *c = GetCrowd_00545690();
    if (!c || !c->f08)
    {
        Idle_00545690();
        return 1;
    }
    c->f08->Update(this, c->f04, dt);
    DoStraightLineTick_00545690(dt);
    if (HasFlag_00545690(0x20))
    {
        cS3DVector3 v(DAT_00b228dc_00545690, DAT_00b228dc_00545690, DAT_00b228dc_00545690);
        c->f08->GetPos(&v);
        cS3DVector3 d;
        d.x = v.x - f40;
        d.y = v.y - f44;
        d.z = v.z - f48;
        dt = 1.0f / (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        cS3DVector3 n = d * dt;
        v.x = n.x;
        v.y = 0.0f;
        v.z = n.z;
        SetDir_00545690(&v);
        Str56_00545690 s(DAT_00b0a008_00545690);
        SetAnim_00545690(&s);
    }
    Tick_00545690();
    return 1;
}
