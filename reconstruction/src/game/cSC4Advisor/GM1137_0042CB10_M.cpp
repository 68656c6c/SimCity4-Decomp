#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
typedef unsigned int uint;
extern void* PTR_FUN_00a80810;
void* __cdecl NewK(uint);
void* __cdecl StrNewK(uint);
void __cdecl RzDeleteK(void*);
struct StrK { char* b; char* e; char* c; void Append(char*, char*, char*); };
struct RzK { void* vp; StrK s; int rc; };
struct RangeK { char* b; char* e; };
struct RK { float a, b, c; };
struct SubK {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void Get(RK*); };
struct RefK { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct WinK { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual SubK* Sub(); virtual void Init();
    virtual void vfn_0x14(); virtual void S6(int); virtual void vfn_0x1c(); virtual void Text(int, RzK*); virtual void S9(int); virtual void vfn_0x28(); virtual void S11(int);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void S19(RefK*);
    WinK* Ctor(int); };
struct LocK { V16 V16 V16 V4 V4 V4 V1 virtual void GetName(RzK*); };
extern LocK* DAT_00b43c94;
struct GfxK {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual RefK* Get(); };
extern GfxK* DAT_00b43dc4;
extern RefK* DAT_00b20e0c;
struct AdvK {
    virtual void Icon(int, RefK**);
    char pad_0x4[0x12c - 4]; int id; char s130[4]; RangeK name; char pad_0x13c[0x244 - 0x13c];
    char f244; char f245; char pad_0x246[2]; WinK* win;
    WinK* Run();
};
#pragma code_seg(".text$0042CB10")
WinK* AdvK::Run()
{
    if (!win) {
        WinK* w;
        void* mem = NewK(0x1cc);
        if (mem) w = ((WinK*)mem)->Ctor(1);
        else w = 0;
        WinK* old = win;
        if (w != old) {
            if (w) w->AddRef();
            win = w;
            if (old) old->Release();
        }
        win->Init();
        win->S11(0);
        win->S9(4);
        win->S6(1);
        RK r;
        r.a = 0; r.b = 0; r.c = 0;
        win->Sub()->Get(&r);
        RzK t;
        t.s.b = 0; t.s.e = 0; t.s.c = 0;
        char* m = (char*)StrNewK(8);
        t.s.c = m + 8;
        t.s.b = m;
        t.s.e = m;
        *m = 0;
        t.vp = &PTR_FUN_00a80810;
        t.rc = 0;
        DAT_00b43c94->GetName(&t);
        char dummy;
        char* q = s130;
        RangeK* nm = q ? &name : 0;
        t.s.Append(nm->b, nm->e, &dummy);
        win->Text(id, &t);
        RefK* out = 0;
        Icon(1, &out);
        win->S19(out);
        f245 = 0;
        if (out) out->Release();
        t.vp = &PTR_FUN_00a80810;
        if (t.s.b) RzDeleteK(t.s.b);
    }
    f244 = 1;
    RefK* g = DAT_00b43dc4->Get();
    RefK* o = DAT_00b20e0c;
    if (g != o) {
        if (g) g->AddRef();
        DAT_00b20e0c = g;
        if (o) o->Release();
    }
    return win;
}
#pragma code_seg()







