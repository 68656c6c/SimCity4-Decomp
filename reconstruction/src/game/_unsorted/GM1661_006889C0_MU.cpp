// 006896A0
#define V1_006896A0_006889C0_006889C0(p) virtual void p();
#define V4_006896A0_006889C0_006889C0(p) V1_006896A0_006889C0_006889C0(p##0) V1_006896A0_006889C0_006889C0(p##1) V1_006896A0_006889C0_006889C0(p##2) V1_006896A0_006889C0_006889C0(p##3)
#define V16_006896A0_006889C0_006889C0(p) V4_006896A0_006889C0_006889C0(p##a) V4_006896A0_006889C0_006889C0(p##b) V4_006896A0_006889C0_006889C0(p##c) V4_006896A0_006889C0_006889C0(p##d)
#define V64_006896A0_006889C0_006889C0(p) V16_006896A0_006889C0_006889C0(p##a) V16_006896A0_006889C0_006889C0(p##b) V16_006896A0_006889C0_006889C0(p##c) V16_006896A0_006889C0_006889C0(p##d)
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
extern long __cdecl FUN_009ef7c2_006896A0_006889C0_006889C0(const char *);
extern unsigned long __cdecl FUN_0090fe93_006896A0_006889C0_006889C0(const char *);
struct StdStr_006896A0_006889C0_006889C0 { char *b; char *e; char *c; StdStr_006896A0_006889C0_006889C0() { b = 0; e = 0; c = 0; b = (char *)RZSTLAlloc(8); c = b + 8; e = b; *b = 0; } ~StdStr_006896A0_006889C0_006889C0() { if (b) RZSTLFree(b); } };
struct IStr_006896A0_006889C0_006889C0 { virtual void sv_006896A0_006889C0_006889C0(); ~IStr_006896A0_006889C0_006889C0() {} };
struct Str_006896A0_006889C0_006889C0 : StdStr_006896A0_006889C0_006889C0, IStr_006896A0_006889C0_006889C0 { int x; Str_006896A0_006889C0_006889C0() { x = 0; } };
struct Sub_006896A0_006889C0_006889C0 { V1_006896A0_006889C0_006889C0(a) V1_006896A0_006889C0_006889C0(b) V1_006896A0_006889C0_006889C0(c) virtual int Kind(); virtual unsigned Count(); V16_006896A0_006889C0_006889C0(d) V4_006896A0_006889C0_006889C0(e) V4_006896A0_006889C0_006889C0(f) virtual void Set(long); V64_006896A0_006889C0_006889C0(g) V4_006896A0_006889C0_006889C0(h) V4_006896A0_006889C0_006889C0(l) V1_006896A0_006889C0_006889C0(i) V1_006896A0_006889C0_006889C0(j) virtual void SetArr(unsigned long *, unsigned); };
struct Ctx_006896A0_006889C0_006889C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void b(); virtual void c();
    virtual void Done(Sub_006896A0_006889C0_006889C0 *); };
struct O { V1_006896A0_006889C0_006889C0(a) V1_006896A0_006889C0_006889C0(b) virtual void Release(); V16_006896A0_006889C0_006889C0(c) V16_006896A0_006889C0_006889C0(d) V4_006896A0_006889C0_006889C0(e) V4_006896A0_006889C0_006889C0(f) V1_006896A0_006889C0_006889C0(g) V1_006896A0_006889C0_006889C0(h) virtual void GetStr(Str_006896A0_006889C0_006889C0 *); };
struct Base { virtual char Query(unsigned, O **); };
struct Lookup {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void c(); virtual void d();
    virtual Base *Find(unsigned); };
struct T { void GetValue_006889C0(Ctx_006896A0_006889C0_006889C0 *c); };
#pragma code_seg(".text$006889C0")
void T::GetValue_006889C0(Ctx_006896A0_006889C0_006889C0 *c)
{
    Str_006896A0_006889C0_006889C0 str;
    Sub_006896A0_006889C0_006889C0 *s = (Sub_006896A0_006889C0_006889C0 *)((char *)this + 4);
    O *o;
    if (s->Kind() == 0x7) {
        Base *b = ((Lookup *)((char *)this - 0xd8))->Find(0x5a293904);
        if (b && b->Query(0x231a1c57, &o)) {
            o->GetStr(&str);
            o->Release();
            s->Set(FUN_009ef7c2_006896A0_006889C0_006889C0(str.b));
        }
    } else {
        unsigned long *arr = (unsigned long *)operator new(s->Count() << 2);
        for (unsigned i = 0; i < s->Count(); i++) {
            Base *b = ((Lookup *)((char *)this - 0xd8))->Find(0x5a293904 + i);
            if (b && b->Query(0x231a1c57, &o)) {
                o->GetStr(&str);
                o->Release();
                arr[i] = FUN_0090fe93_006896A0_006889C0_006889C0(str.b);
            }
        }
        s->SetArr(arr, s->Count());
        operator delete(arr);
    }
    c->Done(s);
}


