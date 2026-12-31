struct I60_00602540;
struct Srv60_00602540 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void e0_00602540(); virtual void e1_00602540(); virtual void e2_00602540(); virtual void e3_00602540(); virtual void e4_00602540(); virtual I60_00602540* Get(); };
struct B60_00602540 { virtual void b0_00602540(); char unknown_0x04[0x28]; };
struct I60_00602540 { virtual void i0_00602540(); };
struct D60_00602540 : B60_00602540, I60_00602540 { char pad_0x30[0x50 - 0x30]; int m50; };
extern "C" Srv60_00602540* __cdecl FUN_008793ec_00602540();
extern Srv60_00602540* DAT_00b628ac_00602540;
extern int DAT_00b43cbc_00602540;
extern int DAT_00b43cc0_00602540;
#pragma code_seg(".text$00602540")
inline Srv60_00602540 *Srv_00602540() { if (!DAT_00b628ac_00602540) DAT_00b628ac_00602540 = FUN_008793ec_00602540(); return DAT_00b628ac_00602540; }
bool __cdecl F_00602540_00602540()
{
    D60_00602540* d;
    I60_00602540* x = Srv_00602540()->Get();
    if (x != 0) d = static_cast<D60_00602540*>(x);
    int v = d->m50;
    DAT_00b43cbc_00602540 = v;
    DAT_00b43cc0_00602540 = v;
    return true;
}
#pragma code_seg()
