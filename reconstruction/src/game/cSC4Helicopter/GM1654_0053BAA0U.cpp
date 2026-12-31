#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#pragma intrinsic(sqrt)
struct Occ7_0053BAA0 { char unknown_0x00[0x26c]; float a; float b; };
struct Mgr7_0053BAA0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void f(float x, float z, float* a, float* b); };
extern Mgr7_0053BAA0* DAT_00b43d0c_0053BAA0;
struct Heli7_0053BAA0 {
    V16 V16 V16 V4 V4
    virtual Occ7_0053BAA0* GetX_0053BAA0();
    V16 V16 V4 V4 V1 V1 V1
    virtual void m100_0053BAA0(int a, int b);
    V1 V1 V1
    virtual void m104_0053BAA0();
    V1 V1
    virtual void m107_0053BAA0();
    V4 V4 V4 V1
    virtual void m121_0053BAA0(Occ7_0053BAA0* o, float dt);
    char unknown_0x04[0x3c];
    cS3DVector3 pos;
    char pad_0x4c[0x94 - 0x4c];
    float speed;
    void UpdatePhysics_0053BAA0(float t);
    void UpdateSpotlight_0053BAA0();
    bool DoPlayerDriveTick(float dt);
};
#pragma code_seg(".text$0053BAA0")
bool Heli7_0053BAA0::DoPlayerDriveTick(float dt)
{
    float t = dt * 0.001f;
    if (t > 0.2f)
    {
        t = 0.2f;
    }
    cS3DVector3 old;
    old.x = pos.x;
    old.y = pos.y;
    old.z = pos.z;
    Occ7_0053BAA0* o = GetX_0053BAA0();
    m121_0053BAA0(o, dt);
    UpdatePhysics_0053BAA0(t);
    m107_0053BAA0();
    m104_0053BAA0();
    UpdateSpotlight_0053BAA0();
    m100_0053BAA0(1, 1);
    float dx = pos.x - old.x;
    float dy = pos.y - old.y;
    float dz = pos.z - old.z;
    speed = (float)((float)sqrt(dz * dz + dy * dy + dx * dx) / dt);
    if (o)
    {
        DAT_00b43d0c_0053BAA0->f(pos.x, pos.z, &o->a, &o->b);
    }
    return true;
}
#pragma code_seg()


