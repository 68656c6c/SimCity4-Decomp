// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_006620A0 { T v; W_prmw_006620A0() {} W_prmw_006620A0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_006620A0 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
//@@block 006620A0
struct cSC4ViewInputControl_6620A0_006620A0 { cSC4ViewInputControl_6620A0_006620A0(); virtual void c0_006620A0(); char pad_0xad[0x24]; };
struct I28_6620A0_006620A0 { virtual void i0_006620A0(); };
struct cSC4LocalGridHelper_6620A0_006620A0 { cSC4LocalGridHelper_6620A0_006620A0() { Init(); } void Init(); int x; };
struct G1_6620A0_006620A0 {
    int f2c_006620A0;
    int f30;
    float f34;
    float f38;
    float f3c_006620A0;
    W_prmw_006620A0<int> f40;
    G1_6620A0_006620A0() : f2c_006620A0(0), f34(-1.0f), f38(-1.0f), f3c_006620A0(-1.0f), f40(0) {}
};
struct G2_6620A0_006620A0 {
    int f48_006620A0;
    int f4c_006620A0;
    G2_6620A0_006620A0() : f48_006620A0(0), f4c_006620A0(0) {}
};
class cSC4ViewInputControlNetworkTool_006620A0 : public cSC4ViewInputControl_6620A0_006620A0, public I28_6620A0_006620A0 {
public:
    cSC4ViewInputControlNetworkTool_006620A0(int a);
    virtual void c0_006620A0();
    virtual void i0_006620A0();
    G1_6620A0_006620A0 g1;
    cSC4LocalGridHelper_6620A0_006620A0 grid;
    G2_6620A0_006620A0 g2;
    int f50;
    bool f54;
};
#pragma code_seg(".text$006620A0")
cSC4ViewInputControlNetworkTool_006620A0::cSC4ViewInputControlNetworkTool_006620A0(int a)
    : f50(a), f54(false)
{
}
#pragma code_seg()
