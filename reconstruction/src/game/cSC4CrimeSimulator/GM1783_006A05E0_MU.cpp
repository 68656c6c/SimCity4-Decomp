#include <vector>
#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
typedef unsigned int uint32_t;

typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))
#include <new>
#define VF(t, o) (*(t *)((char *)this + (o)))

struct IS_006A05E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void R7(unsigned short&);
    virtual void R8(int&);
    virtual void R9(unsigned long&);
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void R12(float&);
    virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void R15(cRZString&);
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual bool R18();
};
struct IUnk_006A05E0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct AR_006A05E0 { IUnk_006A05E0 *p; AR_006A05E0() : p(0) {} void Reset() { if (p) { IUnk_006A05E0 *t = p; p = 0; t->Release(); } } };
bool __cdecl SC4ReadGZSerializable_006A05E0(IS_006A05E0*, unsigned long, void*, int);
void __cdecl ReadStr_006A05E0(IS_006A05E0*, void*);
struct V3p_006A05E0;
void __cdecl ReadVec_006A05E0(IS_006A05E0*, V3p_006A05E0 *);
struct V3p_006A05E0 { unsigned *a, *b, *c; V3p_006A05E0() : a(0), b(0), c(0) {} };
struct Entry_006A05E0 {
    AR_006A05E0 p; unsigned long f4; cRZString s; V3p_006A05E0 v; bool f28;
};
struct Crime_006A05E0 {
    char unknown_0x00[5]; bool f5; char unknown_0x06[6];
    char fc[0x44];
    int f50, f54; unsigned long f58, f5c; float f60; std::vector<unsigned> v64;
    unsigned long f70; int f74, f78, f7c; float f80;
    bool Read(IS_006A05E0* s);
};
#pragma code_seg(".text$006A05E0")
bool Crime_006A05E0::Read(IS_006A05E0* s)
{
    unsigned short ver;
    s->R7(ver);
    if (ver != 6)
        return false;
    SC4ReadGZSerializable_006A05E0(s, 0xc9bd939a, &f50, 0);
    SC4ReadGZSerializable_006A05E0(s, 0xc9bd939a, &f54, 0);
    ReadStr_006A05E0(s, fc);
    s->R9(f58);
    s->R9(f5c);
    s->R12(f60);
    s->R12(f80);
    s->R9(f70);
    s->R8(f74);
    s->R8(f78);
    s->R8(f7c);
    int n;
    s->R8(n);
    for (int i = 0; i < n; i++)
    {
        Entry_006A05E0 *e = new Entry_006A05E0;
        e->p.Reset();
        SC4ReadGZSerializable_006A05E0(s, 0xe818fced, &e->p, 0);
        s->R9(e->f4);
        s->R15(e->s);
        ReadVec_006A05E0(s, &e->v);
        e->f28 = false;
        v64.push_back((unsigned &)e);
    }
    f5 = true;
    return !s->R18();
}
#pragma code_seg()
