struct O_007781A0 { virtual bool QI(unsigned id, O_007781A0 **out); virtual void AddRef(); virtual void Release();
    virtual void aaa(); virtual void aab(); virtual void aac(); virtual void aad();
    virtual void aba(); virtual void abb(); virtual void abc(); virtual void abd();
    virtual void aca(); virtual void acb(); virtual void acc(); virtual void acd();
    virtual void ada(); virtual void adb(); virtual void adc(); virtual void add();
    virtual void b(); virtual void c(); virtual void d();
    virtual void V22(); };
struct P_007781A0 {
    virtual void aaa(); virtual void aab(); virtual void aac(); virtual void aad();
    virtual void aba(); virtual void abb(); virtual void abc(); virtual void abd();
    virtual void aca(); virtual void acb(); virtual void acc(); virtual void acd();
    virtual void ada(); virtual void adb(); virtual void adc(); virtual void add();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void c(); virtual void d(); virtual void vfn_0x88();
    virtual O_007781A0 *Get(int k); };
struct S_007781A0 {
    char unknown_0x00[0xc];
    P_007781A0 *p;
    char pad_0x10[0x48 - 0x10];
    int a0, a1, a2, a3, a4, a5, a6, a7;
    void F();
};
#pragma code_seg(".text$007781A0")
void S_007781A0::F()
{
    if (p) {
        O_007781A0 *o = p->Get(0x1000);
        if (o) {
            O_007781A0 *loc = 0;
            o->QI(0x3ae8bad2, &loc);
            O_007781A0 *r = loc;
            if (r) {
                r->AddRef();
                if (loc) loc->Release();
                r->Release();
                r->V22();
                a0 = -1; a1 = -1; a2 = -1; a3 = -1;
                a4 = -1; a5 = -1; a6 = -1; a7 = -1;
            }
        }
    }
}
#pragma code_seg()

