// NM 007E7130: Disp13_007E7130 ctor param int (not bool) fixes setcc/push merge in arm 1; remains arm2 picks ecx/edx swapped so cross-jump lands after push; AddRef/Release vptr reg eax vs edx; fdiff 32 -> 29
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Disp13_007E7130 {
    virtual void v0_007E7130(); virtual void AddRef(); virtual void Release();
    char unknown_0x04[0x8a];
    Disp13_007E7130(int t);
};
struct Sub13_007E7130 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void m11(); };
struct App13_007E7130 { V64 V4 V4 virtual Sub13_007E7130* m72(); };
extern App13_007E7130* DAT_00b43cec_007E7130;
struct Msg13_007E7130 { int a, b; unsigned id; };
struct Win13_007E7130 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual void m25_007E7130(Disp13_007E7130* d, int n);
    void InvokeTertiaryMenu_007E7130(unsigned a, unsigned b, int c, int d, int e);
    void DoDisasterCopingMenu(int a, Msg13_007E7130* m);
};
struct Ref13_007E7130 { Disp13_007E7130* p; Ref13_007E7130(Disp13_007E7130* q):p(q){ if(p) p->AddRef(); } ~Ref13_007E7130(){ if(p) p->Release(); } operator Disp13_007E7130*() const {return p;} };
#pragma code_seg(".text$007E7130")
void Win13_007E7130::DoDisasterCopingMenu(int a, Msg13_007E7130* m)
{
    switch (m->id)
    {
        case 0x992fd36:
        DAT_00b43cec_007E7130->m72()->m11();
        return;
        case 1:
        InvokeTertiaryMenu_007E7130(0x9de3002, 0x9de8798, a, 1, -25);
        return;
        case 0x4bfc8c2f:
        case 0x6bfc8c55:
        {
            Ref13_007E7130 d(new Disp13_007E7130((m->id == 0x4bfc8c2f) + 5));
            m25_007E7130(d, 2);
        }
        break;
        case 0x33:
        case 0x69a30679:
        {
            Ref13_007E7130 d(new Disp13_007E7130(m->id != 0x33));
            m25_007E7130(d, 2);
        }
        break;
    }
}
#pragma code_seg()
