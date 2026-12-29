//@@block 007AEA00
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
void *op_new(int);
void rz_free(void*);
extern char g_a80810[];
struct Std {
    char *b; char *e; char *c;
    void grow(unsigned);
    void init(const Std*, int, int, void*);
};
struct RZ {
    const void *vt; Std s; int len;
    __forceinline RZ(int) {}
    RZ(const char*);
    RZ *ctor2(const char*);
    void Append(const char*);
    __forceinline ~RZ() {
        vt = g_a80810;
        if (s.b) rz_free(s.b);
    }
};
void SC4LoadString(RZ*, int, int, int);
struct City {
    V1 virtual void AddRef(); virtual void Release(); virtual void Init(); V1 V1
    virtual void SetPos(int,int,int); V1 virtual void SetSize(int,int);
    V16 V4 V4 V1 virtual void SetName(RZ*);
    City *ctor();
};
struct CRel_AE { City *p; __forceinline ~CRel_AE() { p->Release(); } };
struct Region { V4 V1 virtual const char *Name(); V4 V1 virtual int Get(int,int); virtual void Add(City*); };
struct AppI { V4 V1 virtual const char *Dir(); V1 V1 virtual Region *GetRegion(); };
struct Svc { V16 V16 V1 V1 virtual AppI *GetApp(); };
extern Svc *g_b43c94;
extern char g_ab91bc[];
struct Info { int p0; int p4; int x; int y; int p10; int p14; unsigned char shift; };
struct Scr { int GetOrCreateRegionalCity(Info *a, char create); };
#pragma code_seg(".text$007AEA00")
int Scr::GetOrCreateRegionalCity(Info *a, char create) {
    AppI *app = g_b43c94->GetApp();
    Region *rg = app->GetRegion();
    int r = rg->Get(a->x, a->y);
    if (r == 0 && create) {
        RZ s(app->Dir());
        s.Append(rg->Name());
        char *e = s.s.e;
        if (e + 1 == s.s.c) {
            char *bb = s.s.b;
            unsigned sz = e - bb;
            unsigned one = 1;
            unsigned *m = sz < 1 ? &one : &sz;
            s.s.grow(*m - (unsigned)bb + (unsigned)e);
        }
        s.s.e[1] = 0;
        *s.s.e = 0x5c;
        ++s.s.e;
        City *c;
        {
            void *mem = op_new(0x1a0);
            c = mem ? ((City*)mem)->ctor() : 0;
            if (c) c->AddRef();
        }
        CRel_AE hold = { c };
        c->AddRef();
        c->Init();
        int n = 1 << a->shift;
        c->SetSize(n, n);
        c->SetPos(a->x, a->y, 0);
        RZ name(0);
        {
            RZ t1(0);
            RZ *t = t1.ctor2(g_ab91bc);
            Std *st = t ? &t->s : 0;
            char al;
            name.s.init(st, 0, -1, &al);
            name.vt = g_a80810;
            name.len = 0;
        }
        SC4LoadString(&name, 0x6a231eaa, 0xaa738c4e, 0);
        c->SetName(&name);
        rg->Add(c);
        c->Release();
        return rg->Get(a->x, a->y);
    }
    return r;
}
#pragma code_seg()





