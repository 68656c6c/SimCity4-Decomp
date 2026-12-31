#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Key818_0051D3C0 { float a, b, c; Key818_0051D3C0(float x, float y, float z) : a(x), b(y), c(z) {} };
struct Str818_0051D3C0 { void* vt; char* s; char* f; char* e; int x; };
struct Var818_0051D3C0 { int d[5]; Var818_0051D3C0(int); ~Var818_0051D3C0(); };
struct Arg818_0051D3C0 { V16 V16 V4 V1 virtual void GetU(float*); V16 V1 virtual void GetS(Str818_0051D3C0*); };
struct Lua818_0051D3C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Arg818_0051D3C0* At(int); virtual void vfn_0x18(); virtual void Set(int, const Var818_0051D3C0&); virtual int X(int);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44();
    virtual int Y(int); };
struct Ctl818_0051D3C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(int, Str818_0051D3C0*, Key818_0051D3C0*); };
struct Mgr818_0051D3C0 { V16 V16 V4 V4 V4 V1 V1 V1 virtual Ctl818_0051D3C0* Get(); };
extern Mgr818_0051D3C0* DAT_00b43cec_0051D3C0;
extern float DAT_00b227d0_0051D3C0;
extern int PTR_FUN_00a80810_0051D3C0;
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
#pragma code_seg(".text$0051D3C0")
char sCreateController818_0051D3C0(int a1, Lua818_0051D3C0* a2, Lua818_0051D3C0* a3, Lua818_0051D3C0* a4)
{
    int ctx = a4->Y(a4->X(a1));
    Ctl818_0051D3C0* c = DAT_00b43cec_0051D3C0->Get();
    int r = 0;
    if (ctx != 0 && c != 0)
    {
        Str818_0051D3C0 name;
        name.s = 0;
        name.f = 0;
        name.e = 0;
        char* p = (char*)RZSTLAlloc(8);
        name.e = p + 8;
        name.s = p;
        name.f = p;
        *p = 0;
        void* vt = &PTR_FUN_00a80810_0051D3C0;
        name.vt = vt;
        name.x = 0;
        Key818_0051D3C0 k(DAT_00b227d0_0051D3C0, DAT_00b227d0_0051D3C0, DAT_00b227d0_0051D3C0);
        a2->At(0)->GetS(&name);
        a2->At(1)->GetU(&k.a);
        a2->At(2)->GetU(&k.b);
        a2->At(3)->GetU(&k.c);
        r = c->Create(0, &name, &k);
        name.vt = vt;
        if (name.s)
            RZSTLFree(name.s);
    }
    a3->Set(1, Var818_0051D3C0(r));
    return 1;
}
#pragma code_seg()




