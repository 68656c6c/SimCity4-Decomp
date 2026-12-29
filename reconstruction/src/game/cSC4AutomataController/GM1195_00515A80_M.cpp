//@@block 00515A80
#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#endif
struct G995e_V3 { float x, y, z; };
struct G995e_V2 { float x, y; };
struct G995e_Terrain { V4 V4 V4 V1 virtual float GetAltitude(float x, float z); };
extern G995e_Terrain* g995e_terrain;
float __cdecl G995e_LengthOfLine2D(const G995e_V2& a, const G995e_V2& b);
struct G995e_Ctl {
    V4 V4 V1
    virtual float GetRadius();
    V1
    virtual void GetPosB(G995e_V3&);
    virtual bool TestFlag(unsigned long);
    V4 V1 V1 V1
    virtual void GetBBox(G995e_V3&, G995e_V3&);
    V1
    virtual void GetPosA(G995e_V3&);
    bool GetBoundingBoxIntersection(const G995e_V2& a, const G995e_V2& b, G995e_V2& out);
    bool IsPointWithinRadius(const G995e_V3& p, float* dist);
};
#pragma code_seg(".text$00515A80")
bool G995e_Ctl::IsPointWithinRadius(const G995e_V3& p, float* dist)
{
    bool r = false;
    G995e_V3 mn, mx;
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
            G995e_V3 pos;
            if (TestFlag(0x10)) GetPosA(pos); else GetPosB(pos);
            G995e_V2 a, b, hit;
            a.x = pos.x; a.y = pos.z;
            b.x = p.x; b.y = p.z;
            if (GetBoundingBoxIntersection(a, b, hit)) *dist = G995e_LengthOfLine2D(hit, b);
            else *dist = G995e_LengthOfLine2D(a, b);
        }
    }
    return r;
}
#pragma code_seg()










