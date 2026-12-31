#ifndef VP_
#define VP_(a,b) a##b
#endif
__forceinline int KA_Floor_00585B00(float v) { float t = v - 0.5f + 12582912.0f; int i = *(int*)&t - 0x4b400000; int j = i + 1; if ((float)j == v) i = j; return i; }
inline float Lerp_00585B00(float a, float b, float t) { return a + (b - a) * t; }
inline float Lerp2_00585B00(float a, float b, float t) { return (b - a) * t + a; }
struct KAMap_00585B00 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual float Get(int a, int x, int z);
    char pad_0x4[0x34 - 4]; float scale;
    float Sample(int a, float x, float z);
};
#pragma code_seg(".text$00585B00")
float KAMap_00585B00::Sample(int a, float x, float z)
{
    float fx = x * scale;
    z *= scale;
    unsigned int ix = KA_Floor_00585B00(fx);
    unsigned int iz = KA_Floor_00585B00(z);
    float frx = fx - (float)ix;
    float v0 = Get(a, ix, iz);
    float A = Lerp_00585B00(v0, Get(a, ix, iz + 1), frx);
    ++ix;
    float v1 = Get(a, ix, iz);
    float B = Lerp_00585B00(v1, Get(a, ix, iz + 1), frx);
    return Lerp_00585B00(A, B, z - (float)iz);
}
#pragma code_seg()
