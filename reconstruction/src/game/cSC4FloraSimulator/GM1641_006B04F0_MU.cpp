#include "cS3DVector3.h"
struct Obj9_006B04F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void GetBBox(cS3DVector3* mn, cS3DVector3* mx); };
struct Chk9_006B04F0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Check(Obj9_006B04F0* p); };
struct Self9_006B04F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void Query_006B04F0(cS3DVector3* mn, cS3DVector3* mx, int f);
    char unknown_0x04[0x24]; Chk9_006B04F0* chk;
    void F(Obj9_006B04F0* p, unsigned msg);
};
#pragma code_seg(".text$006B04F0")
void Self9_006B04F0::F(Obj9_006B04F0* p, unsigned msg)
{
    float d;
    if (msg == 0x278128a0)
    {
        d = 2.0f;
    }
    else
    {
        if (msg != 0xc772bf98 || !chk->Check(p))
        {
            return;
        }
        d = 0.0f;
    }
    struct { cS3DVector3 mn; cS3DVector3 mx; } bx;
    bx.mn.x = 1.0f;
    bx.mn.y = 1.0f;
    bx.mn.z = 1.0f;
    bx.mx.x = 0.0f;
    bx.mx.y = 0.0f;
    bx.mx.z = 0.0f;
    p->GetBBox(&bx.mn, &bx.mx);
    bx.mn.x = bx.mn.x - d;
    bx.mn.y = -d;
    bx.mn.z = bx.mn.z - d;
    bx.mx.x = bx.mx.x + d;
    bx.mx.y = d + 1.7014117e+38f;
    bx.mx.z = bx.mx.z + d;
    Query_006B04F0(&bx.mn, &bx.mx, 0);
}
#pragma code_seg()



