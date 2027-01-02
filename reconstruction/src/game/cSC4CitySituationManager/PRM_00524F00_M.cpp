#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
typedef unsigned int uint;
struct Res { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Unk { virtual void QI(uint, void**); };
struct Lua {
    V4 V1 V1 virtual int s6(); virtual void s7(int);
    V16 V4 V1 V1 V1 virtual void s31(double);
    V4 V4 V1 V1 V1 virtual void s43(int); virtual void s44();
    V1 virtual void s46(int);
    V4 virtual void s51(int, int);
    V16 V1 V1 V1 virtual char s71(int);
    V4 virtual Unk* s76(int, int);
};
struct Script {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual int s30(); };
struct Srv {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void s5(uint, uint, void*); };
struct SKey { void* p; void FUN_00424e70(); };
struct UVec { uint* b; uint* e; };
Srv* __cdecl FUN_008793ec();
struct Sit {
    char unknown_0x00[0x24]; Lua* L; char pad_0x28[0x9f4 - 0x28]; Script* sc;
    Res* CallTargetScriptFunction(int a1, UVec* a2);
};
#pragma code_seg(".text$00524F00")
Res* Sit::CallTargetScriptFunction(int a1, UVec* a2)
{
    Res* res = 0;
    if (sc)
    {
        int top = L->s6();
        L->s43(a1);
        if (L->s71(-1))
        {
            Lua* c_311 = *(Lua* *)&L;
            c_311->s43(sc->s30());
            L->s44();
            int t2 = L->s6();
            for (uint* it = a2->b; it != a2->e; ++it)
            {
                double d = (double)*it;
                L->s31(d);
                L->s46(t2);
            }
            L->s51(2, 1);
            SKey k;
            k.p = 0;
            Srv* sv = FUN_008793ec();
            if (sv)
            {
                sv->s5(0xebe0e860, 0xe898ed03, &k);
            }
            Unk* q = L->s76((int)k.p, -1);
            if (q)
            {
                if (res)
                {
                    Res* r = res;
                    res = 0;
                    r->Release();
                }
                q->QI(0x26bb767e, (void**)&res);
            }
            k.FUN_00424e70();
        }
        L->s7(top);
    }
    Res* r = res;
    if (r)
    {
        r->Release();
    }
    return r;
}
#pragma code_seg()
