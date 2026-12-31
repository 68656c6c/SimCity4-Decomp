extern "C" double __cdecl asin(double);
#pragma intrinsic(asin)
extern const float DAT_00a81054;
extern const float DAT_00a81228;
extern float DAT_00b21cfc;
extern float DAT_00b21cf8;
struct cSC4Train_00557830 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual bool S31(int f);
    char unknown_0x04[0x58];
    float m5c;
    char unknown_0x60[0x18c];
    int m1ec;
    float GetSpeedModifier_00505AB0();
    float GetSpeedModifier();
};
__forceinline float Clamp55(float v)
{
    if (v < DAT_00a81054) return DAT_00a81054;
    if (v > DAT_00b21cfc) return DAT_00b21cfc;
    return v;
}
#pragma code_seg(".text$00557830")
float cSC4Train_00557830::GetSpeedModifier()
{
    float base = GetSpeedModifier_00505AB0();
    if (m1ec != 0 && !S31(0x40)) {
        double a = asin(m5c);
        if (m5c > DAT_00a81054)
            return (DAT_00a81228 - Clamp55((float)(a * DAT_00b21cfc / DAT_00b21cf8))) * base;
        if (m5c < DAT_00a81054)
            return (Clamp55((float)(a * DAT_00b21cfc / DAT_00b21cf8)) + DAT_00a81228) * base;
    }
    return base;
}
#pragma code_seg()


