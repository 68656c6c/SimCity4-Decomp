#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
extern void *const vtbl_00a80810[];
struct Str {
    void *const *vt; char *b, *e, *c; int n;
    __forceinline Str() {
        b = 0; e = 0; c = 0;
        char *p = (char *)RZSTLAlloc(8);
        c = p + 8; b = p; e = p; *p = 0;
        vt = vtbl_00a80810;
        n = 0;
    }
    __forceinline ~Str() {
        vt = vtbl_00a80810;
        if (b) RZSTLFree(b);
    }
};
struct O { V1 V1 virtual void Release(); V16 V16 V4 V4 V1 V1 virtual void GetStr(Str *); };
struct Base { virtual bool Query(unsigned, O **); };
struct Lookup { V16 V16 V1 V1 virtual Base *Find(unsigned); char ToBool(Str *); };
struct Sub {
    V1 V1 V1 virtual int Kind(); virtual unsigned Count();
    V4 V1 V1 virtual void Set(char);
    V64 V16 virtual void SetArr(char *, unsigned);
};
struct Ctx {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Done(Sub *); };
struct T { void GetValue_00688CE0(Ctx *c); };
#pragma code_seg(".text$00688CE0")
void T::GetValue_00688CE0(Ctx *c)
{
    Str str;
    Sub *s = (Sub *)((char *)this + 4);
    O *o;
    if (s->Kind() == 1) {
        Lookup *lk = (Lookup *)((char *)this - 0xd8);
        Base *b = lk->Find(0x67c35a67);
        if (b && b->Query(0x231a1c57, &o)) {
            o->GetStr(&str);
            o->Release();
            s->Set(lk->ToBool(&str));
        }
    } else {
        char *arr = (char *)operator new(s->Count());
        for (unsigned i = 0; i < s->Count(); i++) {
            Lookup *lk = (Lookup *)((char *)this - 0xd8);
            Base *b = lk->Find(i + 0x67c35a67);
            if (b && b->Query(0x231a1c57, &o)) {
                o->GetStr(&str);
                o->Release();
                arr[i] = lk->ToBool(&str);
            }
        }
        s->SetArr(arr, s->Count());
        operator delete(arr);
    }
    c->Done(s);
}
#pragma code_seg()





