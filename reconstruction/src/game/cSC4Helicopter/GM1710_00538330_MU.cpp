#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Xf_00538330 { char f0; unsigned char f1; short pad; float m[9]; cS3DVector3 t; float w; };
struct Fx_00538330 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void s3(int); virtual void s4(int); virtual char s5(); virtual void vfn_0x18(); virtual void s7(Xf_00538330*); virtual void s8(Xf_00538330*);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void s15(Xf_00538330*);
};
struct Obj_00538330 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void s5(); };
struct A1_00538330 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual int s22(); };
struct A2_00538330 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual char s11(float, float); };
struct Bx_00538330 { int p0; int f4; };
extern A1_00538330* g_b43dc4_00538330;
extern A2_00538330* g_b43cf4_00538330;
extern const float g_a9412c_00538330;
struct Heli_00538330 {
    V16 V16 V16 V4 V4 V1 virtual int s57_00538330(int);
    char pad_u1[0x3c]; cS3DVector3 pos; char pad_0x4c[0x1d8]; Fx_00538330* fx1; Fx_00538330* fx2; Obj_00538330 o22c; char pad_0x230[0x10]; Obj_00538330 o240; char pad_0x244[0x10]; Bx_00538330* x254;
    float Alt_00538330(cS3DVector3*);
    void Base();
    void UpdateEffects();
};
#pragma code_seg(".text$00538330")
void Heli_00538330::UpdateEffects()
{
    bool on = g_b43dc4_00538330->s22() == 1;
    cS3DVector3* p = &pos;
    float alt = Alt_00538330(p);
    Xf_00538330 t;
    if (fx1)
    {
        float h = pos.y - alt;
        char ok = g_b43cf4_00538330->s11(p->x, pos.z);
        if (on && x254->f4 && ok && h < 6.0e+01f)
        {
            if (!fx1->s5())
            {
                fx1->s3(0);
            }
            t.m[0] = 1.0f;
            t.m[3] = 0;
            t.m[6] = 0;
            t.m[1] = 0;
            t.m[4] = 1.0f;
            t.m[7] = 0;
            t.m[2] = 0;
            t.m[5] = 0;
            t.m[8] = 1.0f;
            t.w = 1.0f;
            t.t = cS3DVector3(0.0f, 0.0f, 0.0f);
            t.f1 = 0;
            t.f0 = 0;
            fx1->s15(&t);
            t.t = *p;
            t.f1 |= 1;
            t.f0++;
            fx1->s8(&t);
        }
        else
        {
            if (fx1->s5())
            {
                fx1->s4(0);
            }
        }
    }
    if (fx2 != 0)
    {
        if (on && s57_00538330(0x10))
        {
            t.t = cS3DVector3(p->x, alt, pos.z);
            t.m[0] = 1.0f;
            t.m[3] = 0;
            t.m[6] = 0;
            t.m[1] = 0;
            t.m[4] = 1.0f;
            t.m[7] = 0;
            t.m[2] = 0;
            t.m[5] = 0;
            t.m[8] = 1.0f;
            t.w = 1.0f;
            t.f1 = 1;
            t.f0 = 1;
            fx2->s7(&t);
            if (fx2->s5() == 0)
            {
                fx2->s3(0);
            }
        }
        else
        {
            if (fx2->s5())
            {
                fx2->s4(0);
            }
        }
    }
    o22c.s5();
    o240.s5();
    Base();
}
#pragma code_seg()
