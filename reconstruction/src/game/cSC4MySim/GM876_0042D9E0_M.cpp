#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct R876 { int a, b, c, d; };
struct Occ876 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void GetRect(R876*); };
struct Hold876 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Occ876* GetOcc(); };
struct PF876 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void f14(int); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void f24(int);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void f48(int); virtual void SetStart(R876); virtual void SetDest(R876);
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual int Run(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual float Cost();
};
struct PFF876 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Create(PF876**); };
struct Sim876 { V64 V4 V1 virtual PFF876* GetPFF(); };
extern Sim876* g_b43cec;
struct MySim876 {
    char pad_u1[0xc4]; Hold876* c4; char pad_0xc8[0xe0 - 0xc8]; Hold876* e0; void* e4;
    char pad_0xe8[0xf0 - 0xe8]; int f0; int f4; char pad_0xf8[0x154 - 0xf8]; int f154;
    void FailCommute();
    bool CheckCommute();
};
#pragma code_seg(".text$0042D9E0")
bool MySim876::CheckCommute()
{
    PFF876* f = g_b43cec->GetPFF();
    bool ok = false;
    PF876* pf = 0;
    if ((e0 == 0 && e4 == 0) || c4 == 0) return false;
    f->Create(&pf);
    if (pf == 0) return false;
    R876 s, d;
    c4->GetOcc()->GetRect(&s);
    if (e0) e0->GetOcc()->GetRect(&d);
    else { d.a = f0; d.b = f4; d.c = f0; d.d = f4; }
    pf->f14(1);
    pf->f24(3);
    pf->f48(1);
    pf->SetStart(s);
    pf->SetDest(d);
    if (pf->Run() == 1) {
        ok = true;
        f154 = (int)pf->Cost();
    } else {
        FailCommute();
    }
    if (pf) pf->Release();
    return ok;
}
#pragma code_seg()



