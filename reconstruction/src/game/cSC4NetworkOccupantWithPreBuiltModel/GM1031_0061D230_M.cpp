#include "cS3DVector3.h"
#ifndef VP_
#define VP_(a,b) a##b
#endif
struct H8B {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3* v); };
struct H8 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual bool Has(int f);
    H8B b4;
    char pad_0x8[0xa0 - 8]; float fa0;
    char pad_0xa4[0xb8 - 0xa4]; float fb8;
    char pad_0xbc[0xd0 - 0xbc]; float fd0;
    char pad_0xd4[0xe8 - 0xd4]; float fe8;
    char pad_0xec[0x184 - 0xec]; float s0, s1, s2, s3, s4, s5;
    void Recompute();
};
#pragma code_seg(".text$0061D230")
void H8::Recompute()
{
    cS3DVector3 p;
    b4.GetPos(&p);
    float h;
    if (Has(0x1000000)) {
        h = (fb8 + fe8) * 0.5f - p.y;
        s0 = (fe8 - fa0) * 0.0625f;
        s1 = (fb8 - fa0) * 0.0625f;
        s2 = h;
        s3 = (fd0 - fb8) * 0.0625f;
    } else {
        h = (fa0 + fd0) * 0.5f - p.y;
        s0 = (fd0 - fb8) * 0.0625f;
        s1 = (fb8 - fa0) * 0.0625f;
        s2 = h;
        s3 = (fe8 - fa0) * 0.0625f;
    }
    s4 = (fd0 - fe8) * 0.0625f;
    s5 = h;
}
#pragma code_seg()




