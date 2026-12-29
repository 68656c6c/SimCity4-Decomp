// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_004E1C20 { T v; W_prmw_004E1C20() {} W_prmw_004E1C20(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_004E1C20 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
//@@block 004E1C20
//@@block 004E1C20
#include <vector>
#include <list>
struct E4_4E1C20_004E1C20 { int v; };
struct RC2_4E1C20_004E1C20 { int d[4]; RC2_4E1C20_004E1C20(); };
struct IA_4E1C20_004E1C20 { virtual void a0_004E1C20() = 0; };
struct IB_4E1C20_004E1C20 { virtual void b0_004E1C20() = 0; };
struct IC_4E1C20_004E1C20 { virtual void c0_004E1C20() = 0; };
struct SvA_4E1C20_004E1C20 { virtual void s0_004E1C20() = 0; };
struct SvB_4E1C20_004E1C20 { virtual void t0_004E1C20() = 0; };
struct cRZSystemService_004E1C20 : SvA_4E1C20_004E1C20, SvB_4E1C20_004E1C20 {
    W_prmw_004E1C20<unsigned> serviceId; int servicePriority; int tickPriority; W_prmw_004E1C20<bool> running; int pad;
    cRZSystemService_004E1C20(unsigned id, int prio);
};
struct Audio_4E1C20_004E1C20 : IA_4E1C20_004E1C20, IB_4E1C20_004E1C20, IC_4E1C20_004E1C20, cRZSystemService_004E1C20 {
    std::vector<E4_4E1C20_004E1C20 *> v28; int f34, f38, f3c_004E1C20; char pad_0x40[0xd0];
    struct G__004E1C20 { float a, b; int c; __forceinline G__004E1C20() : a(1.0f), b(1.0f), c(0x25) {} } f110; RC2_4E1C20_004E1C20 curve;
    int f12c_004E1C20, f130_004E1C20, f134_004E1C20; std::list<int> f138; float f13c_004E1C20, f140; std::vector<int> f144;
    Audio_4E1C20_004E1C20();
    virtual void a0_004E1C20(); virtual void b0_004E1C20(); virtual void c0_004E1C20(); virtual void s0_004E1C20(); virtual void t0_004E1C20();
};
#pragma code_seg(".text$004E1C20")
Audio_4E1C20_004E1C20::Audio_4E1C20_004E1C20() : cRZSystemService_004E1C20(0xac1fae31, 0x80000000), f34(0), f38(0), f3c_004E1C20(0), f12c_004E1C20(0), f130_004E1C20(0), f134_004E1C20(0), f13c_004E1C20(1.0f), f140(1.0f)
{

    v28 = std::vector<E4_4E1C20_004E1C20 *>(21);
}
#pragma code_seg()


