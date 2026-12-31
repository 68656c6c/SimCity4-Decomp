#include <vector>
struct BVSrc_00705DA0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void GetBits(std::vector<bool> &out); };
struct BVObj_00705DA0 {
    char unknown_0x00[0x10];
    long f10;
    char pad_0x14[0x70 - 0x14];
    int *a70;
    char pad_0x74[0x7c - 0x74];
    int *a7c;
    char pad_0x80[0x88 - 0x80];
    int *a88;
};
#pragma code_seg(".text$00705DA0")
bool __stdcall FUN_00705da0_00705DA0(BVSrc_00705DA0 *s, BVObj_00705DA0 *o)
{
    std::vector<bool> bv;
    s->GetBits(bv);
    for (int i = 0; i <= 3; i++) {
        if (bv[i]) {
            long j = o->f10 + i + 1;
            while (j < 0)
                j += 4;
            while (j > 3)
                j -= 4;
            if (o->a88[j] == 0 && o->a7c[j] == 0 && o->a70[j] == 0)
                return false;
        }
    }
    return true;
}
#pragma code_seg()


