struct R_0080D4E0 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual int V18(); };
struct O_0080D4E0 {
virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
virtual void s4(); virtual void s5(); virtual void vfn_0x18(); virtual void vfn_0x1c();
virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
virtual void vfn_0x50();
    virtual R_0080D4E0 *V54(int a);
    int GetOrdinanceIDByName(int a);
};
#pragma code_seg(".text$0080D4E0")
int O_0080D4E0::GetOrdinanceIDByName(int a)
{
    R_0080D4E0 *r = V54(a);
    if (r) return r->V18();
    return 0;
}
#pragma code_seg()
