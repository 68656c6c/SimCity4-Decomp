extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
struct STE30_00737F00 { char unknown_0x00[0x2c]; int id; };
struct STE24_00737F00 { int a; int ids[8]; };
struct STEB4_00737F00 { char unknown_0x00[0x9c]; float alpha; char pad_0xa0[0xb4 - 0xa0]; };
struct cSTEOverlayManager_00737F00 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void SetAlpha(int id, float a);
    char pad_0x4[0x15 - 4]; bool f15; char pad_0x16[0x98 - 0x16]; STEB4_00737F00 *ov; char pad_0x9c[0xac - 0x9c]; STE30_00737F00 *grp; char pad_0xb0[0xc0 - 0xb0]; STE24_00737F00 *sets;
    void RedisplayStaticOverlay_00737F00(int id);
    void SetOverlayAlpha(int id, float alpha);
};
#pragma code_seg(".text$00737F00")
void cSTEOverlayManager_00737F00::SetOverlayAlpha(int id, float alpha)
{
    if (id == -1)
        return;
    if ((id & 0x80000000))
    {
        id = grp[id & 0x7fffffff].id;
        if ((id & 0x80000000))
        {
            STE24_00737F00 *s = &sets[id & 0x7fffffff];
            for (int i = 0; i < 8; i++) SetAlpha(s->ids[i], alpha);
            return;
        }
    }
    if (!f15)
    {
        float *f = &ov[id].alpha;
        float old = *f;
        if (old != alpha && (alpha == 0.0f || alpha == 1.0f || fabs(alpha - old) > 0.05))
        {
            *f = alpha;
            RedisplayStaticOverlay_00737F00(id);
        }
    }
    else
        ov[id].alpha = alpha;
}
#pragma code_seg()
