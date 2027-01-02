#undef VP_
#undef VP
#undef V1
#undef V4
#undef V16
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct U5F { virtual bool QI(unsigned, void **); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void F14(); };
struct Fil5F { virtual bool QI(unsigned, void **); virtual void AddRef(); virtual void Release(); virtual void Set(U5F *); };
struct Com5F { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool GetClass(unsigned, unsigned, void **); };
struct RM5F { V16 V16 V4 V1 virtual bool F94(const void *, void **, unsigned); };
extern RM5F *DAT_00b43ca8;
Com5F *__cdecl FUN_0090ddf1();
#pragma code_seg(".text$005F9670")
char __cdecl SC4GetResourceAsFile(const void *key, void **out, unsigned iid)
{
    U5F *res = 0;
    if (DAT_00b43ca8->F94(key, (void **)&res, iid)) {
        U5F *p2 = 0;
        if (res->QI(0xc56b8f08, (void **)&p2)) {
            Fil5F *p3 = 0;
            Com5F *com = FUN_0090ddf1();
            if (p3) { Fil5F *t = p3; p3 = 0; t->Release(); }
            if (com->GetClass(0xa32c0da, 0x8a32c0ac, (void **)&p3) && p3->QI(0xe0203645, out)) {
                p3->Set(p2);
                if (p3) p3->Release();
                if (p2) p2->Release();
                if (res) res->Release();
                return 1;
            }
            if (p3) p3->Release();
        }
        res->F14();
        if (p2) p2->Release();
    }
    *out = 0;
    if (res) res->Release();
    return 0;
}
#pragma code_seg()





