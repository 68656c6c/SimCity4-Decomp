#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct T3_684 { unsigned a, b, c; };
struct A_684 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void Add(T3_684* t);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void Begin(); };
struct B_684 { V4 virtual unsigned Count(); V64 V16 V16 V1 V1 virtual unsigned* Data(); };
struct D_684 { V64 V4 virtual void Set(int a, int b); };
struct C_684 { V16 V16 V1 V1 virtual D_684* Get(unsigned id); };
struct S_684 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void Notify(int a);
    int pad4;
    void* cvt;
    char unknown_0x0c[0xf8];
    A_684* a;
    void* bvt;
    char unknown_0x10c[0x11];
    char flag;
    void F();
};
#pragma code_seg(".text$006840E0")
void S_684::F()
{
    a->Begin();
    T3_684 t;
    unsigned i = 0;
    t.a = 0;
    t.b = 0;
    t.c = 0;
    B_684* pb = (B_684*)&bvt;
    for (; i < pb->Count(); i += 3) {
        t.b = pb->Data()[i];
        t.a = pb->Data()[i + 1];
        t.c = pb->Data()[i + 2];
        a->Add(&t);
    }
    D_684* d = ((C_684*)&cvt)->Get(0xda0adbaa);
    flag = 0;
    if (d)
        d->Set(2, 0);
    Notify(1);
}
#pragma code_seg()








