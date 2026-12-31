void *rz_alloc(int);
void rz_free(void*);
extern char g_a80810[];
struct Str {
    const void *vt; char *b; char *e; char *c; int len;
    __forceinline Str() {
        b = 0; e = 0; c = 0;
        char *p = (char*)rz_alloc(8);
        b = p; e = p; c = p + 8; *p = 0;
        vt = g_a80810; len = 0;
    }
    __forceinline ~Str() {
        vt = g_a80810;
        if (b) rz_free(b);
    }
};
struct Cursor { int x; Cursor(int); ~Cursor(); };
char MakeTempPathName(Str*, int);
char RemoveFile(Str*);
struct View { void GetZoomAndRotation(int*, int*); };
extern View *g_b43dd8;
struct City5c {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void Save(Str*); virtual void Load(Str*);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void Enable(int); };
struct Seg {
    virtual void s0(); virtual void AddRef(); virtual void Release(); virtual Seg *Init();
    virtual void Open0(); virtual void Close0(); virtual char Open(int,int); virtual void vfn_0x1c(); virtual void Finish();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void SetPath(Str*);
    Seg *ctor();
};
struct IC {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void f(Str*,int); };
struct Cfg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void SetZoom(int);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34();
    virtual void SetRot(int); };
extern Cfg *g_b43dc4;
void *op_new(int);
struct App {
    virtual void a0();
        virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
        virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
        virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
        virtual void Run();
    char SaveCityForObliteration(Str*);
    char PartialCloseCity();
    char DoCityObliteration();
    char unknown_0x04[0x58]; City5c *field_0x5c; char unknown_0x60[0x558]; Seg *field_0x5b8;
};
#pragma code_seg(".text$00454E50")
char App::DoCityObliteration() {
    char ok;
    Str a;
    int zoom = 0, rot = 0;
    Str b;
    Cursor cur(0xf);
    if (MakeTempPathName(&a, 0))
        ok = SaveCityForObliteration(&a);
    if (g_b43dd8)
        g_b43dd8->GetZoomAndRotation(&zoom, &rot);
    if (field_0x5c) {
        field_0x5c->Save(&b);
        field_0x5c->Enable(0);
    }
    PartialCloseCity();
    if (b.b != b.e)
        RemoveFile(&b);
    void *mem = op_new(0x1dc);
    Seg *p = mem ? ((Seg*)mem)->ctor() : 0;
    Seg *seg = p->Init();
    seg->AddRef();
    seg->Open0();
    seg->SetPath(&a);
    if (seg->Open(1, 0)) {
        field_0x5b8 = seg;
        Run();
        if (field_0x5c) {
            field_0x5c->Enable(0);
            field_0x5c->Load(&b);
        }
        field_0x5b8 = 0;
        seg->Finish();
        if (field_0x5c)
            ((IC*)((char*)this + 0xc))->f(&b, 0);
    }
    Cfg *cfg = g_b43dc4;
    if (cfg) {
        cfg->SetZoom(zoom);
        cfg->SetRot(rot);
    }
    seg->Close0();
    seg->Release();
    RemoveFile(&a);
    return ok;
}
#pragma code_seg()

