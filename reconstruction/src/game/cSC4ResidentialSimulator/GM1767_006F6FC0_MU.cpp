struct WObj_006F6FC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual unsigned short Get(int a, int b); };
struct FObj_006F6FC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual float Get(int a, int b); };
#pragma code_seg(".text$006F6FC0")
float __stdcall FUN_006f6fc0_006F6FC0(FObj_006F6FC0 **a, WObj_006F6FC0 **b, int x, int y)
{
    WObj_006F6FC0 *b0, *b1, *b2;
    b2 = b[2];
    b1 = b[1];
    b0 = b[0];
    unsigned short s = b0->Get(x, y) + b1->Get(x, y) + b2->Get(x, y);
    if (s)
    {
        WObj_006F6FC0 *c2 = b[2];
        FObj_006F6FC0 *a2 = a[2];
        WObj_006F6FC0 *c1 = b[1];
        WObj_006F6FC0 *c0 = b[0];
        FObj_006F6FC0 *a1 = a[1];
        FObj_006F6FC0 *a0 = a[0];
        float r_ip39 = (float)c1->Get(x, y) * a1->Get(x, y) + ((float)c2->Get(x, y) * a2->Get(x, y));
        r_ip39 = (float)c0->Get(x, y) * a0->Get(x, y) + r_ip39;
        return r_ip39 / (int)s;
    }
    return 0.0f;
}
#pragma code_seg()


