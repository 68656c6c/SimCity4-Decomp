// 007D7AE0: FP1 header; base = vf23_007D7AE0(n) * amb (temp on the left gives fld amb; fmul [ret]); lcol * k + base
#define M(T,o) (*(T*)((char*)this+(o)))

struct V3_7AE0_007D7AE0 {
    float x, y, z;
    V3_7AE0_007D7AE0() {}
    V3_7AE0_007D7AE0(float a, float b, float c) : x(a), y(b), z(c) {}
    V3_7AE0_007D7AE0(const V3_7AE0_007D7AE0& o) : x(o.x), y(o.y), z(o.z) {}
    V3_7AE0_007D7AE0& operator=(const V3_7AE0_007D7AE0& o) { x = o.x; y = o.y; z = o.z; return *this; }
    V3_7AE0_007D7AE0 operator+(const V3_7AE0_007D7AE0& o) const { return V3_7AE0_007D7AE0(x + o.x, y + o.y, z + o.z); }
    V3_7AE0_007D7AE0 operator-(const V3_7AE0_007D7AE0& o) const { return V3_7AE0_007D7AE0(x - o.x, y - o.y, z - o.z); }
    V3_7AE0_007D7AE0 operator*(const V3_7AE0_007D7AE0& o) const { return V3_7AE0_007D7AE0(x * o.x, y * o.y, z * o.z); }
    V3_7AE0_007D7AE0 operator*(float f) const { return V3_7AE0_007D7AE0(x * f, y * f, z * f); }
    float Dot(const V3_7AE0_007D7AE0& o) const { return x * o.x + y * o.y + z * o.z; }
};
inline unsigned char F2B_7AE0_007D7AE0(float f)
{
    float t = f + 49152.0f;
    unsigned i = *(unsigned*)&t - 0x47400000;
    return (unsigned char)(i - (i >> 8));
}
struct cSC4LightingManager_7AE0_007D7AE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual V3_7AE0_007D7AE0 vf23_007D7AE0(const V3_7AE0_007D7AE0& n);
    char pad_0x4[0x70 - 4]; V3_7AE0_007D7AE0 amb; char pad_0x7c[0x14c - 0x7c]; V3_7AE0_007D7AE0 lpos; V3_7AE0_007D7AE0 ldir; float f164; V3_7AE0_007D7AE0 lcol;
    void GetTerrainColorFloor(const V3_7AE0_007D7AE0& pos, const V3_7AE0_007D7AE0& n, unsigned char* r, unsigned char* g, unsigned char* b);
};
#pragma code_seg(".text$007D7AE0")
void cSC4LightingManager_7AE0_007D7AE0::GetTerrainColorFloor(const V3_7AE0_007D7AE0& pos, const V3_7AE0_007D7AE0& n, unsigned char* r, unsigned char* g, unsigned char* b)
{
    V3_7AE0_007D7AE0 base = vf23_007D7AE0(n) * amb;
    V3_7AE0_007D7AE0 d = pos - lpos;
    float k = d.Dot(ldir);
    k = k * k;
    V3_7AE0_007D7AE0 col = lcol * k + base;
    *r = F2B_7AE0_007D7AE0(col.x);
    *g = F2B_7AE0_007D7AE0(col.y);
    *b = F2B_7AE0_007D7AE0(col.z);
}
#pragma code_seg()
