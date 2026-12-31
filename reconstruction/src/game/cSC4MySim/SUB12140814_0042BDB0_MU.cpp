#include <string>
#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
struct __declspec(novtable) ZIS859_0042BDB0 { virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); };
class ZRS859_0042BDB0 : public ZIS859_0042BDB0, public std::string {
public:
    ZRS859_0042BDB0(const std::string* src) : std::string(*src, 0, std::string::npos), refCount(0) {}
    virtual ~ZRS859_0042BDB0() {}
    unsigned refCount;
};
struct IUnk859_0042BDB0 { virtual void v0_0042BDB0(); virtual void AddRef(); virtual void Release(); virtual void v3(); virtual void vf4(unsigned, IUnk859_0042BDB0**); };
struct AR859_0042BDB0 {
  IUnk859_0042BDB0* p;
  __forceinline AR859_0042BDB0() { p = 0; }
  IUnk859_0042BDB0* operator->() const { return p; }
  __forceinline ~AR859_0042BDB0() { if (p) p->Release(); }
  __forceinline IUnk859_0042BDB0** AsPPObj() { if (p) { IUnk859_0042BDB0* t = p; p = 0; t->Release(); } return &p; }
};
struct Fac859_0042BDB0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vf4(ZRS859_0042BDB0*, IUnk859_0042BDB0**, int); };
struct Key859_0042BDB0 { unsigned t, g, i; __forceinline Key859_0042BDB0(unsigned a, unsigned b, unsigned c) { t = a; g = b; i = c; } };
struct RM859_0042BDB0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool vf3(const Key859_0042BDB0&, unsigned, IUnk859_0042BDB0**, int, int); };
struct Com42_859_0042BDB0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool vf3(unsigned, unsigned, Fac859_0042BDB0**); };
extern RM859_0042BDB0* g859_b43ca8_0042BDB0;
extern "C" Com42_859_0042BDB0* __cdecl GZCOM859_0042BDB0();
struct MySim859_0042BDB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual int vf22_0042BDB0(); virtual ZRS859_0042BDB0* vf23_0042BDB0(); bool GetBitmapBuffer(IUnk859_0042BDB0** out); };
#pragma code_seg(".text$0042BDB0")
bool MySim859_0042BDB0::GetBitmapBuffer(IUnk859_0042BDB0** out)
{
    AR859_0042BDB0 A;
    AR859_0042BDB0 B;
    if (vf22_0042BDB0())
    {
        RM859_0042BDB0* rm = g859_b43ca8_0042BDB0;
        IUnk859_0042BDB0** pp = A.AsPPObj();
        Key859_0042BDB0 key(0x856ddbac, 0x46a006b0, vf22_0042BDB0());
        if (!rm->vf3(key, 0x6f1568e, pp, 0, 0))

        {
            return false;
        }
        A->vf4(0x20732180, B.AsPPObj());
    }
    else
    {
        ZRS859_0042BDB0 name(vf23_0042BDB0());
        if (!name.empty())
        {
            Fac859_0042BDB0* r;
            GZCOM859_0042BDB0()->vf3(0xa2ffb5d3, 0x2ffbb60, &r);
            if (!r)
            {
                return false;
            }
            r->vf4(&name, B.AsPPObj(), 8);
            r->Release();
        }
    }
    if (B.p)
    {
        *out = B.p;
        B.p->AddRef();
        return true;
    }
    return false;
}
#pragma code_seg()
