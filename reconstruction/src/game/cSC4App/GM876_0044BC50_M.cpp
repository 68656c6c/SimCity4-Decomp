struct RZS876 { void* vt; char* b; char* e; char* cap; int x; };
extern char vt_a80810[];
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Prefs876 { int d[0x5cd]; void Ctor449070(); };
struct Rd876 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual bool Read(void* buf, unsigned n); };
struct ALR876 {
    int a, b; Rd876* p; unsigned short ver; short pad;
    void Ctor5d9a20(void* seg, unsigned t, unsigned g, int i);
    void Close5d9430();
    void Dtor5d9490();
};
struct Seg876 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual bool Open(int, int); virtual void vfn_0x1c(); virtual void Close(); };
struct PF876 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual bool Init(); virtual void Shutdown();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void SetPath(RZS876*);
    Seg876 seg;
    PF876* Ctor97212d();
};
struct AppSub876 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void GetPrefPath(RZS876*); };
struct App876 {
    char p[0xc]; AppSub876 sub; char pad_0x10[0x3b0 - 0x10]; Prefs876* prefs; char pad_0x3b4[0x668 - 0x3b4]; bool dirty;
    void ReadPreferences();
};
#pragma code_seg(".text$0044BC50")
void App876::ReadPreferences()
{
    void* m = operator new(0x1c8);
    PF876* f = m ? ((PF876*)m)->Ctor97212d() : 0;
    f->AddRef();
    if (f->Init()) {
        RZS876 path;
        path.b = 0; path.e = 0; path.cap = 0;
        char* p = (char*)RZSTLAlloc(8);
        path.b = p; path.e = p; path.cap = p + 8; *p = 0;
        path.vt = vt_a80810;
        path.x = 0;
        sub.GetPrefPath(&path);
        f->SetPath(&path);
        Seg876* s = &f->seg;
        if (s->Open(1, 0)) {
            ALR876 rec;
            rec.Ctor5d9a20(s, 0xa9dd6e06, 0x49dd6e08, 1);
            if (rec.p) {
                if (rec.ver == 0x15) {
                    Prefs876 pr;
                    pr.Ctor449070();
                    if (rec.p->Read(&pr, 0x1734)) {
                        *prefs = pr;
                        dirty = 0;
                    }
                }
                rec.Close5d9430();
            }
            rec.Dtor5d9490();
            s->Close();
        }
        f->Shutdown();
        path.vt = vt_a80810;
        if (path.b) RZSTLFree(path.b);
    }
    f->Release();
}
#pragma code_seg()



