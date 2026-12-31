#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Al10_00778290 { };
template <class T> struct AP10_00778290 { T *c; AP10_00778290(T *x) : c(x) {} };
struct SB10_00778290 { char *b, *e; AP10_00778290<char> c; SB10_00778290() : b(0), e(0), c(0) {} ~SB10_00778290() { if (b) RZSTLFree(b); } };
struct SS10_00778290 : SB10_00778290 {
    SS10_00778290() { b = (char *)RZSTLAlloc(8); e = b; c.c = b + 8; *e = 0; }
    SS10_00778290(const char *f, const char *l, const Al10_00778290 &a) { Range(f, l, a); }
    void Range(const char *f, const char *l, const Al10_00778290 &a);
};
struct Str10_00778290 { void *vt; SS10_00778290 s; int x;
    Str10_00778290() { vt = (void *)0xa80810; x = 0; }
    Str10_00778290(const char *f, const char *l, const Al10_00778290 &a) : s(f, l, a) { vt = (void *)0xa80810; x = 0; }
    ~Str10_00778290() { vt = (void *)0xa80810; } };
struct Buf10_00778290 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual char* Data(); virtual int Size(); };
struct Obj10_00778290 { V64 V4 V4 V1 virtual Buf10_00778290* GetBuf(); virtual void Set(Str10_00778290* s); };
struct Src10_00778290 { V16 V16 V1 V1 V1 virtual Obj10_00778290* Get(int id); };
struct Mgr10b_00778290 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void Do(Str10_00778290* a, Str10_00778290* b); };
struct Mgr10_00778290 { V16 V16 V4 V4 V1 V1 virtual Mgr10b_00778290* Get(); };
extern Mgr10_00778290* DAT_00b43c94_00778290;
struct Self10_00778290 { int p0, p4, p8; Src10_00778290* src; void F(int id); };
#pragma code_seg(".text$00778290")
void Self10_00778290::F(int id)
{
    Obj10_00778290* o = src->Get(id);
    if (id) {
        Buf10_00778290* b = o->GetBuf();
        int n = b->Size();
        char* d = b->Data();
        Al10_00778290 al;
        Str10_00778290 A(d, d + n, al);
        Str10_00778290 B;
        DAT_00b43c94_00778290->Get()->Do(&A, &B);
        o->Set(&B);
    }
}
#pragma code_seg()
