struct I40_0072A040 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int Find(int a, int b); virtual bool Has(int r); };
struct G197Z_0072A040 { char pad_u1[0x40]; I40_0072A040 *m; char q[0xa0-0x44]; int cur; bool A(int a, int b); };
#pragma code_seg(".text$0072A040")
bool G197Z_0072A040::A(int a, int b) { int r = m->Find(a, b); if (cur == 0) return m->Has(r); return r == cur; }
#pragma code_seg()
