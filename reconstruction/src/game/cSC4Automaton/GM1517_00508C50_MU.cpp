typedef unsigned long long ulonglong_00508C50;
typedef signed char sbyte_00508C50;
typedef int code(...);
 typedef unsigned short wchar_t;
extern unsigned char DAT_00b43d0c_00508C50;


struct Data_8C50_00508C50 { char unknown_0x00[0x7c]; float t[13]; char pad_0xb0[0x26c - 0xb0]; int a; int b; };
struct Net_8C50_00508C50 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0;
    virtual void Notify(int, int, int *, int *) = 0; };
struct Auto_8C50_00508C50 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
    virtual void vfn_0x70() = 0; virtual void vfn_0x74() = 0; virtual void vfn_0x78() = 0;
    virtual bool IsDone_00508C50(int) = 0;
    virtual void g32_00508C50(); virtual void g33_00508C50(); virtual void g34_00508C50(); virtual void g35_00508C50(); virtual void g36_00508C50(); virtual void g37_00508C50(); virtual void g38_00508C50(); virtual void g39_00508C50();
    virtual void g40_00508C50(); virtual void g41_00508C50(); virtual void g42_00508C50(); virtual void g43_00508C50(); virtual void g44_00508C50(); virtual void g45_00508C50(); virtual void g46_00508C50(); virtual void g47_00508C50();
    virtual void g48_00508C50(); virtual void g49_00508C50(); virtual void g50_00508C50(); virtual void g51_00508C50(); virtual void g52_00508C50(); virtual void g53_00508C50(); virtual void g54_00508C50(); virtual void g55_00508C50();
    virtual Data_8C50_00508C50 *GetData_00508C50() = 0;
    virtual void h57_00508C50(); virtual void h58_00508C50(); virtual void h59_00508C50(); virtual void h60_00508C50(); virtual void h61_00508C50(); virtual void h62_00508C50(); virtual void h63_00508C50();
    virtual void h64_00508C50(); virtual void h65_00508C50(); virtual void h66_00508C50(); virtual void h67_00508C50(); virtual void h68_00508C50(); virtual void h69_00508C50(); virtual void h70_00508C50(); virtual void h71_00508C50();
    virtual void h72_00508C50(); virtual void h73_00508C50(); virtual void h74_00508C50(); virtual void h75_00508C50(); virtual void h76_00508C50(); virtual void h77_00508C50(); virtual void h78_00508C50(); virtual void h79_00508C50();
    virtual void h80_00508C50(); virtual void h81_00508C50(); virtual void h82_00508C50(); virtual void h83_00508C50(); virtual void h84_00508C50(); virtual void h85_00508C50(); virtual void h86_00508C50(); virtual void h87_00508C50();
    virtual void h88_00508C50(); virtual void h89_00508C50(); virtual void h90_00508C50(); virtual void h91_00508C50(); virtual void h92_00508C50(); virtual void h93_00508C50(); virtual void h94_00508C50(); virtual void h95_00508C50();
    virtual void h96_00508C50(); virtual void h97_00508C50(); virtual void h98_00508C50(); virtual void h99_00508C50(); virtual void h100_00508C50(); virtual void h101_00508C50(); virtual void h102_00508C50(); virtual void h103_00508C50();
    virtual void h104_00508C50(); virtual void h105_00508C50(); virtual void h106_00508C50(); virtual void h107_00508C50(); virtual void h108_00508C50(); virtual void h109_00508C50(); virtual void h110_00508C50(); virtual void h111_00508C50();
    virtual void h112_00508C50(); virtual void h113_00508C50(); virtual void h114_00508C50(); virtual void h115_00508C50(); virtual void h116_00508C50(); virtual void h117_00508C50(); virtual void h118_00508C50(); virtual void h119_00508C50();
    virtual void h120_00508C50();
    virtual void Drive_00508C50(Data_8C50_00508C50 *, float) = 0;
    char unknown_0x04[0x3c]; int m40; int pad44; int m48;
    bool DoPlayerDriveTick(float dt);
};
#pragma code_seg(".text$00508C50")
bool Auto_8C50_00508C50::DoPlayerDriveTick(float dt)
{
    if (IsDone_00508C50(1))
        return false;
    Data_8C50_00508C50 *d = GetData_00508C50();
    float *p = d->t;
    int n = 13;
    do
    {
        if (*p >= 0.0f)
            *p = (3.4028235e+38f - dt > *p) ? (*p += dt) : 3.4028235e+38f;
        p++;
    }
    while (--n);
    Drive_00508C50(d, dt);
    (*(Net_8C50_00508C50 **)&DAT_00b43d0c_00508C50)->Notify(m40, m48, &d->a, &d->b);
    return true;
}
#pragma code_seg()


