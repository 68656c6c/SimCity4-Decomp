#include "cS3DVector3.h"
#include "cS3DVector2.h"
char FUN_005d74d0_00514E70(const cS3DVector2&, const cS3DVector2&, const cS3DVector2&, const cS3DVector2&, cS3DVector2*);
struct AC4E70_00514E70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void GetBBox_00514E70(cS3DVector3*, cS3DVector3*);
    char GetBoundingBoxIntersection(const cS3DVector2& p1, const cS3DVector2& p2, cS3DVector2* out); };
template <class T> inline T *W_addr_00514E70(T &r) { return &r; }
#pragma code_seg(".text$00514E70")
char AC4E70_00514E70::GetBoundingBoxIntersection(const cS3DVector2& p1, const cS3DVector2& p2, cS3DVector2* out)
{
    cS3DVector2 *c_2;
    cS3DVector3 mn, mx;
    GetBBox_00514E70(&mn, &mx);
    cS3DVector2 a, b;
    a.x = mn.x;
    a.y = mn.z;
    b.x = mx.x;
    b.y = mn.z;
    if (FUN_005d74d0_00514E70(p1, p2, a, b, out))
    {
        return true;
    }
    a.x = mx.x;
    a.y = mx.z;
    if (FUN_005d74d0_00514E70(p1, p2, b, a, out))
    {
        return true;
    }
    b.x = mn.x;
    b.y = mx.z;
    if (FUN_005d74d0_00514E70(p1, p2, a, b, out))
    {
        return true;
    }
    else
    {
        *W_addr_00514E70(a.x) = mn.x;
        a.y = mn.z;
        c_2 = out;
        return FUN_005d74d0_00514E70(p1, p2, b, a, c_2) != 0;
    }
}
#pragma code_seg()
