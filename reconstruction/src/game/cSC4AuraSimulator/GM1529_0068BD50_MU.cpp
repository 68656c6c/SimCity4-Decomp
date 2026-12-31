struct X68_0068BD50 { virtual void x0(); virtual void x1(); virtual void x2(); virtual void x3_0068BD50(); virtual void x4_0068BD50(); virtual void x5_0068BD50(); virtual void x6_0068BD50(); virtual void x7(); virtual void x8_0068BD50(); virtual void x9_0068BD50(); virtual void x10(); virtual void SetID(unsigned id); };
struct Y68_0068BD50 { virtual void y0_0068BD50(); virtual void y1(); virtual void y2(); virtual void y3_0068BD50(); virtual void y4_0068BD50(); virtual void y5_0068BD50(); virtual void y6_0068BD50(); virtual void y7_0068BD50(); virtual void y8_0068BD50(); virtual void y9_0068BD50(); virtual void y10_0068BD50(); virtual void y11_0068BD50(); virtual void y12_0068BD50(); virtual void y13_0068BD50(); virtual void y14_0068BD50(); virtual void y15_0068BD50(); virtual void y16_0068BD50(); virtual void y17_0068BD50(); virtual void y18_0068BD50(); virtual void y19_0068BD50(); virtual void y20_0068BD50(); virtual void y21_0068BD50(); virtual void y22_0068BD50(); virtual void y23_0068BD50(); virtual void y24_0068BD50(); virtual void GetID(unsigned* id); };
struct A68_0068BD50 { virtual void a0_0068BD50(); virtual void a1_0068BD50(); virtual void a2(); virtual void a3_0068BD50(); virtual void a4_0068BD50(); virtual Y68_0068BD50* Get(int); };
struct O68_0068BD50 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void a2(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual int Lookup(int);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void b8_0068BD50(); virtual X68_0068BD50* Find(int); };
#pragma code_seg(".text$0068BD50")
bool __cdecl F_0068BD50_0068BD50(int key, A68_0068BD50* a, int unused, O68_0068BD50* o)
{
    X68_0068BD50* x = o->Find(o->Lookup(key));
    if (x)
    {
        unsigned id;
        a->Get(0)->GetID(&id);
        x->SetID(id);
    }
    return true;
}
#pragma code_seg()


