#ifndef VP_
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#endif
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
struct Cv_8DB { V64 V16 V16 V1 virtual void CellToWorld(int x, int z, float* wx, float* wz); };
struct Ter_8DB {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual float Alt(float x, float z);
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual float Sea(); };
struct Dev_8DB { char pad_u1[0x1c]; Cv_8DB* cv; char pad_u2[4]; Ter_8DB* ter; float Var(const int* r, float* avg, float* mx, float* mn); };
#pragma code_seg(".text$006B8DB0")
float Dev_8DB::Var(const int* r, float* avg, float* mx, float* mn)
{
    float wx, wz;
    float sum = 0.0f;
    float cnt = 0.0f;
    cv->CellToWorld((r[0] + r[2]) / 2, (r[1] + r[3]) / 2, &wx, &wz);
    *mx = *mn = ter->Alt(wx, wz);
    float sea = ter->Sea();
    for (int x = r[0]; x <= r[2]; x++) {
        for (int z = r[1]; z <= r[3]; z++) {
            cv->CellToWorld(x, z, &wx, &wz);
            float h = ter->Alt(wx, wz);
            if (h <= sea) h = sea + 1.0f;
            if (h < *mn) *mn = h;
            else if (h > *mx) *mx = h;
            sum += h;
            cnt += 1.0f;
        }
    }
    if (cnt > 0.0f) *avg = sum / cnt;
    else *avg = 0.0f;
    return (float)fabs(*mx - *mn);
}
#pragma code_seg()







