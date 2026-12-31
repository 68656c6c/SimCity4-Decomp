#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define VS1 virtual void VP(vslot,__COUNTER__)();
#define VS4 VS1 VS1 VS1 VS1
#define VS16 VS4 VS4 VS4 VS4
struct Prefs { char pad_u1[0x4a8]; int f4a8; char f4ac[0x40]; char pad_u2[3]; char f4ef; };
struct W51 { VS16 VS16 VS16 VS1 VS1 VS1 virtual void Write(Prefs*, int); };
struct PF2 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual bool Open(int, int); };
struct PF { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual bool Init(); virtual void Shutdown();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void SetPath(void*); PF2 seg; };
struct PFC { PF* FUN_0097212d(); };
struct Rec { int a, b; W51* w; int d; Rec* FUN_005d9b20(PF2*, unsigned, unsigned, int, int); void FUN_005d9430(); void FUN_005d9580(); };
struct RZS { void* vt; char* b; char* e; char* c; int x; };
extern void* PTR_FUN_00a80810;
void __cdecl FUN_0090ffb1(void*, int, unsigned);
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
char __cdecl FUN_0091a1a6(RZS*);
struct App {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void GetPath(RZS*); char pad_u3[0x3a0]; Prefs* m3a4; void SavePreferences(); };
#pragma code_seg(".text$0044BDB0")
void App::SavePreferences()
{
    PF* pf;
    void* m = operator new(0x1c8);
    if (m) pf = ((PFC*)m)->FUN_0097212d(); else pf = 0;
    pf->AddRef();
    if (pf->Init()) {
        m3a4->f4a8 = 1;
        FUN_0090ffb1(m3a4->f4ac, 0, 0x40);
        m3a4->f4ef = 1;
        RZS s;
        s.b = 0; s.e = 0; s.c = 0;
        s.b = (char*)RZSTLAlloc(8);
        s.e = s.b; s.c = s.b + 8; *s.b = 0;
        s.vt = &PTR_FUN_00a80810; s.x = 0;
        GetPath(&s);
        FUN_0091a1a6(&s);
        pf->SetPath(&s);
        PF2* seg = &pf->seg;
        if (seg->Open(1, 1)) {
            Rec r;
            r.FUN_005d9b20(seg, 0xa9dd6e06, 0x49dd6e08, 1, 0x15);
            if (r.w) { r.w->Write(m3a4, 0x1734); r.FUN_005d9430(); }
            pf->Shutdown();
            r.FUN_005d9580();
        }
        s.vt = &PTR_FUN_00a80810;
        if (s.b) RZSTLFree(s.b);
    }
    pf->Release();
}
#pragma code_seg()


