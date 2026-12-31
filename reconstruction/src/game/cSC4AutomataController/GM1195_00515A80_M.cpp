#include "cS3DVector3.h"
#include "cS3DVector2.h"
#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
struct G995e_Terrain {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual float GetAltitude(float x, float z); };
extern G995e_Terrain* g995e_terrain;
float __cdecl G995e_LengthOfLine2D(const cS3DVector2& a, const cS3DVector2& b);
struct G995e_Ctl {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual float GetRadius();
    virtual void vfn_0x28();
    virtual void GetPosB(cS3DVector3&);
    virtual bool TestFlag(unsigned long);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void GetBBox(cS3DVector3&, cS3DVector3&);
    virtual void vfn_0x54();
    virtual void GetPosA(cS3DVector3&);
    bool GetBoundingBoxIntersection(const cS3DVector2& a, const cS3DVector2& b, cS3DVector2& out);
    bool IsPointWithinRadius(const cS3DVector3& p, float* dist);
};
#pragma code_seg(".text$00515A80")
bool G995e_Ctl::IsPointWithinRadius(const cS3DVector3& p, float* dist)
{
    bool r = false;
    cS3DVector3 mn, mx;
    GetBBox(mn, mx);
    float rad = GetRadius();
    if (mn.x - rad <= p.x && mn.z - rad <= p.z && mx.x + rad >= p.x && mx.z + rad >= p.z) {
        if (TestFlag(0x1000)) {
            float alt = g995e_terrain->GetAltitude(p.x, p.z);
            if (p.y > alt + 5.0f)
                return false;
        }
        r = true;
        if (dist) {
            cS3DVector3 pos;
            if (TestFlag(0x10)) GetPosA(pos); else GetPosB(pos);
            cS3DVector2 a, b, hit;
            a.x = pos.x; a.y = pos.z;
            b.x = p.x; b.y = p.z;
            if (GetBoundingBoxIntersection(a, b, hit)) *dist = G995e_LengthOfLine2D(hit, b);
            else *dist = G995e_LengthOfLine2D(a, b);
        }
    }
    return r;
}
#pragma code_seg()










