#include <vector>
typedef unsigned int uint;
struct Stream_007A2150 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void U8(char* v); virtual void vfn_0x18(); virtual void U16(short* v); virtual void U32(uint* v); virtual void I32(int* v); };
struct RObj_007A2150 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct Net_007A2150 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual RObj_007A2150* A(); virtual RObj_007A2150* B(); };
Net_007A2150* FUN_00602680_007A2150();
struct IW_007A2150 { int v; IW_007A2150() {} IW_007A2150(int x) : v(x) {} };
struct IVec8_007A2150 : std::vector<int> { void resize(size_type n, const int& x); };
template <class T> __forceinline void Assign(T*& dst, T* src)
{
    if (dst != src) { if (src) src->AddRef(); T* old = dst; dst = src; if (old) old->Release(); }
}
struct Filter_007A2150 {
    char unknown_0x00[8];
    IVec8_007A2150 m8;
    std::vector<IW_007A2150> m14;
    RObj_007A2150* m20;
    RObj_007A2150* m24;
    bool m28, m29, m2a;
    bool FUN_005e97e0_007A2150(Stream_007A2150* s);
    bool Read(Stream_007A2150* s);
};
#pragma code_seg(".text$007A2150")
bool Filter_007A2150::Read(Stream_007A2150* s)
{
    short ver;
    s->U16(&ver);
    if (ver != 2)
        return false;
    uint n;
    s->U32(&n);
    m8.resize(n, 0);
    for (n = 0; n < m8.size(); ++n)
        s->I32(&m8[n]);
    s->U32(&n);
    m14.resize(n, 0);
    for (n = 0; n < m14.size(); ++n)
    {
        IW_007A2150 v;
        s->I32(&v.v);
        m14[n] = v;
    }
    char f;
    s->U8(&f);
    m28 = f != 0;
    s->U8(&f);
    m29 = f != 0;
    s->U8(&f);
    if (!f)
    {
        RObj_007A2150* o = m20;
        if (o) { m20 = 0; o->Release(); }
    }
    else
    {
        RObj_007A2150* q = FUN_00602680_007A2150()->A();
        RObj_007A2150* o = m20;
        if (q != o)
        {
            if (q) q->AddRef();
            m20 = q;
            if (o) o->Release();
        }
    }
    s->U8(&f);
    if (!f)
    {
        RObj_007A2150* o = m24;
        if (o) { m24 = 0; o->Release(); }
    }
    else
    {
        RObj_007A2150* q = FUN_00602680_007A2150()->B();
        RObj_007A2150* o = m24;
        if (q != o)
        {
            if (q) q->AddRef();
            m24 = q;
            if (o) o->Release();
        }
    }
    s->U8(&f);
    m2a = f != 0;
    return FUN_005e97e0_007A2150(s);
}
#pragma code_seg()
