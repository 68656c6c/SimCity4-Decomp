#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Unk_0054C880 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct Sub4_0054C880 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char V5(); };
struct RZStr_0054C880 { void* vt; char* b; char* e; char* c; int rc; void* FUN_00408480(const char*); };
struct Eff_0054C880 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct Sys368_0054C880 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Init(void*); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void Shut();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual Eff_0054C880* Make(RZStr_0054C880*, RZStr_0054C880*); };
struct Ref_0054C880 { void* FUN_004201d0(void*); };
void RZSTLFree(void *block);
extern void* PTR_FUN_00a80810_0054C880;
__forceinline void RelInst_0054C880(void* p)
{
    char* c = (char*)p;
    Unk_0054C880* u = (Unk_0054C880*)(c + 4 + (*(int**)(c + 4))[1]);
    u->Release();
}
struct Tank_0054C880 {
    V64 V16 V16 V1 V1 V1 virtual void V99(int, void**);
    V64 V16 V4 V4 V1 V1 V1 V1 virtual void V_dummy_0054C880();
    char Init();
};
struct PV_0054C880 { void** vb; void** ve; void** vc; unsigned size() const { return ve - vb; } void*& operator[](unsigned n) { return vb[n]; } };
struct TankF_0054C880 {
    char pad_u1[0x3c]; char x3c; char pad_0x3d[0xd3]; PV_0054C880 v110;
    char pad_0x11c[0x224]; char x340; char pad_0x341[0xb]; float x34c; float x350; float x354;
    char x358; char x359; char pad_0x35a[2]; void* x35c; void* x360; Eff_0054C880* x364;
};
struct TankB_0054C880 { void Init_0055B9B0(); };
struct VBq_0054C880 { int x; };
struct VDq_0054C880 : virtual VBq_0054C880 { virtual void f(); };
#pragma code_seg(".text$0054C880")
struct TankV_0054C880 { V64 V16 V16 V1 V1 V1 virtual void V99(int, void**);  V64 V16 V4 V4 V4 virtual void V192(); V1 V1 virtual void V195(); };
char Tank_0054C880::Init()
{
    TankF_0054C880* t = (TankF_0054C880*)this;
    TankV_0054C880* tv = (TankV_0054C880*)this;
    if (!((Sub4_0054C880*)((char*)this + 4))->V5())
    {
        ((TankB_0054C880*)this)->Init_0055B9B0();
        char a, b;
        if (t->x3c && (a = t->x358) != -1 && (b = t->x359) != -1)
        {
            if (a != b && a > 0 && b > 0 && (unsigned)a < t->v110.size() && (unsigned)b < t->v110.size())
            {
                ((Ref_0054C880*)&t->x35c)->FUN_004201d0(t->v110[a]);
                ((Ref_0054C880*)&t->x360)->FUN_004201d0(t->v110[t->x359]);
            }
        }
        else
        {
            void* p = t->x35c;
            if (p)
            {
                t->x35c = 0;
                RelInst_0054C880(p);
            }
            tv->V99(1, &t->x35c);
            p = t->x360;
            if (p)
            {
                t->x360 = 0;
                RelInst_0054C880(p);
            }
            tv->V99(2, &t->x360);
        }
        VDq_0054C880* q = (VDq_0054C880*)t->x360;
        t->x350 = 0.2f;
        t->x34c = 0;
        t->x354 = 65.0f;
        t->x340 = 0;
        VBq_0054C880* qb = q;
        Sys368_0054C880* sys = (Sys368_0054C880*)((char*)this + 0x368);
        sys->Init(qb);
        RZStr_0054C880 s1;
        RZStr_0054C880 s2;
        s1.FUN_00408480("tankshot");
        s2.FUN_00408480("fx_00_tankshot");
        Eff_0054C880* r = sys->Make(&s2, &s1);
        Eff_0054C880* old = t->x364;
        if (r != old)
        {
            if (r)
                r->AddRef();
            t->x364 = r;
            if (old)
                old->Release();
        }
        s2.vt = &PTR_FUN_00a80810_0054C880;
        if (s2.b)
            RZSTLFree(s2.b);
        s1.vt = &PTR_FUN_00a80810_0054C880;
        if (s1.b)
            RZSTLFree(s1.b);
        sys->Shut();
        tv->V192();
        tv->V195();
    }
    return 1;
}
#pragma code_seg()
























