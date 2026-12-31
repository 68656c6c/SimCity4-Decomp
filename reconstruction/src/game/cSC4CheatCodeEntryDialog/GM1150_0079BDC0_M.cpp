#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V1 V1 V1 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Rect745 { int l, t, r, b; };
extern char DAT_00a80810;
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str745 {
    void *vt; char *b; char *e; char *c; int ref;
    __forceinline Str745() {
        b = 0; e = 0; c = 0;
        char *p = (char *)RZSTLAlloc(8);
        b = p; e = p; c = p + 8;
        *p = 0;
        vt = &DAT_00a80810;
        ref = 0;
    }
    __forceinline ~Str745() {
        vt = &DAT_00a80810;
        if (b) RZSTLFree(b);
    }
};
struct WinSub745 { V64 V16 V16 V16 V4 V4 V1 V1 V1 virtual void f116(void *); };
struct Win745 {
    virtual char f0(unsigned, void *); virtual void f1(); virtual void f2(); V1 V1
    virtual WinSub745 *f5(); V1 V1 V1
    virtual void f9(void *); V1 V1
    virtual void f12(int, int);
    V64 V4 virtual void f77(int);
};
struct Wcm745 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void *f5(unsigned); };
Wcm745 *FUN_00913c72();
struct Mem745 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual Win745 *f13(Rect745 *, Str745 *); };
struct Own745 { V16 V16 V4 V1 V1 V1 virtual void f37(Win745 *); };
struct Dlg745 {
    V16 V16 V4 V4 V1 V1 V1 virtual int f41(); virtual int f42();
    V4 V4 virtual void f51(int); virtual void f52(int);
    V1 V1 virtual void f55(int, int, int, int);
    V1 V1 V1 V16 V16 V4 V4 V1 V1 V1 virtual void f100(int);
    V4 V1 virtual void f106(int); V1 virtual int f108(int, int, int);
    Own745 *f4; char unknown_0x08[0xd0]; Mem745 d8; char unknown_0xdc[0x30]; int f10c; Win745 *f110;
    char FUN_0099bc31();
    void FUN_009c21c5();
    void FUN_0099ba3e();
    char FUN_0099ba92(int);
    char Init();
};
#pragma code_seg(".text$0079BDC0")
char Dlg745::Init()
{
    Rect745 rc;
    if (!FUN_0099bc31())
    {
        if (f41() <= 0x10 || f42() <= 0x10)
        {
            f55(8, 8, 0xf8, 0x1c);
        }
        FUN_009c21c5();
        f100(1);
        FUN_0099ba3e();
        FUN_0099ba92(1);
        rc.l = 4;
        rc.t = 6;
        rc.r = 0x134;
        rc.b = 0x1a;
        Win745 *w;
        {
            Str745 s;
            w = d8.f13(&rc, &s);
        }
        w->f1();
        Win745 **pw = &f110;
        if (w->f0(0x231a1c57, pw))
        {
            w->f2();
        }
        if (f110)
        {
            f110->f77(0x17c1);
            void *q = FUN_00913c72()->f5(0x68963c4c);
            if (q)
            {
                (*pw)->f9(q);
            }
            (*pw)->f12(0, f108(0, 0, 0));
            (*pw)->f5()->f116(&f10c);
        }
        f4->f37(w);
        f51(rc.r - rc.l + 8);
        f52(rc.b - rc.t + 8);
        f106(f108(0xff, 0, 0xff));
    }
    return 1;
}
#pragma code_seg()




