struct I004C75F0_004C75F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void add();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual int S28(unsigned d);
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void f1(); virtual void f2(); virtual void f3_004C75F0();
    virtual float *S36(float *o);
};
extern I004C75F0_004C75F0 *DAT_00b43d98_004C75F0;
bool __cdecl H004C6BF0_004C75F0(int a, int b, int c);
#pragma code_seg(".text$004C75F0")
bool F004C75F0_004C75F0(int a, int b, char c, unsigned d)
{
if (c) { float f; { float t; f = *DAT_00b43d98_004C75F0->S36(&t); } return H004C6BF0_004C75F0(a, b, (int)((float)(unsigned)DAT_00b43d98_004C75F0->S28(d) * f)); } return true;
}
#pragma code_seg()
