#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#endif
struct Y_6CF7_006CF780 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void F5(int*, int*); };
struct G_6CF7_006CF780 { V16 V16 V4 virtual Y_6CF7_006CF780* F36(); };
extern G_6CF7_006CF780* DAT_00b43c94_006CF780;
struct D_6CF7_006CF780 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void F3(int, int); virtual void vfn_0x10(); virtual void F5(int, int);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void F9(int); virtual void vfn_0x28(); virtual void F11(int);
    char unknown_0x04[0x7c];
    D_6CF7_006CF780();
};
struct X_6CF7_006CF780 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void F8(int*, int*); };
struct T_6CF7_006CF780 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual X_6CF7_006CF780* F23_006CF780(int, int); char ProposeDeal(int a, int b, D_6CF7_006CF780** out); };
#pragma code_seg(".text$006CF780")
char T_6CF7_006CF780::ProposeDeal(int a, int b, D_6CF7_006CF780** out)
{
    D_6CF7_006CF780* d = new D_6CF7_006CF780;
    if (d) d->AddRef();
    X_6CF7_006CF780* x = F23_006CF780(a, b);
    if (x) {
        int u, v;
        x->F8(&u, &v);
        d->F5(u, v);
        DAT_00b43c94_006CF780->F36()->F5(&u, &v);
        d->F3(u, v);
        d->F9(a);
        d->F11(0);
        *out = d;
        d->AddRef();
        d->Release();
        return 1;
    }
    if (d) d->Release();
    return 0;
}
#pragma code_seg()










