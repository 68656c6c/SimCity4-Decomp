#include "cS3DVector3.h"
extern const float DAT_00abb4fc_007D7840;
inline char ToByte4_007D7840(float f)
{
    float t = f + 49152.0f;
    int i = *(int*)&t - 0x47400000;
    return (char)i - (char)((unsigned)i >> 8);
}
struct C4_007D7840 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual cS3DVector3 GetCol_007D7840(const cS3DVector3&);
    char pad_0x4[0x1d4 - 4]; char enabled;
    float ShadowDepth_007D7840(int);
    cS3DVector3 Bend_007D7840(const cS3DVector3& n, float d);
    void GetColor(int a, const cS3DVector3& n, char* r, char* g, char* b);
};
#pragma code_seg(".text$007D7840")
void C4_007D7840::GetColor(int a, const cS3DVector3& n, char* r, char* g, char* b)
{
    cS3DVector3 c;
    if (enabled)
    {
        float d = ShadowDepth_007D7840(a);
        if (d > 0.0f)
            c = GetCol_007D7840(Bend_007D7840(n, d));
        else
            c = GetCol_007D7840(n);
    }
    else
        c = GetCol_007D7840(n);
    *r = ToByte4_007D7840(c.x);
    *g = ToByte4_007D7840(c.y);
    *b = ToByte4_007D7840(c.z);
}
#pragma code_seg()
