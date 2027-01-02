struct G118_O_0068BA40 {
    virtual void a0();
    virtual void AddRef();
    virtual void Release();
    virtual void a3();
    virtual void a4();
    virtual void M14(unsigned v);
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
    virtual void M30(void *o);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void M84(void *o);
};
struct G118_L_0068BA40 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void M10(G118_O_0068BA40 *o, int x); };
struct G118_O_0068BA40;
struct G118_M_0068BA40 { G118_O_0068BA40 *Ctor_009134D6(); };
void *__cdecl G118_New_009133DA(unsigned n);
struct G118_B_0068BA40 {
    char unknown_0x00[0x34]; G118_L_0068BA40 *l; char pad_0x38[0x80-0x38]; int f80;
    void DoEndOfSimulationCycle();
};
#pragma code_seg(".text$0068BA40")
void G118_B_0068BA40::DoEndOfSimulationCycle()
{
    f80 = 0;
    {
        void *m = G118_New_009133DA(0x2c);
        G118_O_0068BA40 *o = m ? ((G118_M_0068BA40 *)m)->Ctor_009134D6() : 0;
        o->AddRef();
        o->M14(0x2a09b21a);
        o->M30(this);
        o->M84(this);
        l->M10(o, 0);
        o->Release();
    }
}
#pragma code_seg()
