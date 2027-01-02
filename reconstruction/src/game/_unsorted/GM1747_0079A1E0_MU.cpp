template<int N> struct Idx_G1747_0079A1E0 {};
template<int N> struct Fill_G1747_0079A1E0 : Fill_G1747_0079A1E0<N-1> { virtual void f(Idx_G1747_0079A1E0<N>); };
template<> struct Fill_G1747_0079A1E0<0> { virtual void f(Idx_G1747_0079A1E0<0>); };
struct Sub_G1747_0079A1E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void m1c(); };
struct W_G1747_0079A1E0 : Fill_G1747_0079A1E0<0x170/4 - 1> {
    virtual void m170_0079A1E0();
    void Base_0099BE1E_0079A1E0(); // 0x0099BE1E
    bool GZOnMouseUpL(int, int, int);
    char pad_0x4[0x114 - 4];
    unsigned m114;
    char pad_0x118[0x120 - 0x118];
    int m120;
    Sub_G1747_0079A1E0 m124;
};
#pragma code_seg(".text$0079A1E0")
bool W_G1747_0079A1E0::GZOnMouseUpL(int, int, int)
{
    Base_0099BE1E_0079A1E0();
    if (m120)
    {
        m120 = 0;
        m114 |= 1;
        m170_0079A1E0();
    }
    m124.m1c();
    return true;
}
#pragma code_seg()
