struct S80CB00 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual int get(); };
extern S80CB00 *DAT_00b43da4;
struct T80CB00 { char unknown_0x00[0x80]; __int64 q; float f; int F(); };
#pragma code_seg(".text$0080CB00")
int T80CB00::F()
{
    return (int)((double)(DAT_00b43da4->get()) * f + (double)q);
}
#pragma code_seg()
