struct G119_Q_004C8710 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void z0();
  virtual int M84(int a, int *b, int *c); };
extern G119_Q_004C8710 *DAT_00b43da0;
bool __cdecl G119_004C6BF0(int a, int b, int c);
#pragma code_seg(".text$004C8710")
bool __cdecl F004C8710(int a, int b, char flag, int d)
{
    if (flag) {
        int loc;
        *(int *)&flag = 0;
        loc = 0;
        DAT_00b43da0->M84(d, (int *)&flag, &loc);
        return G119_004C6BF0(a, b, *(int *)&flag);
    }
    return true;
}
#pragma code_seg()
