// flags: o1
// Sound buffer service FDED7F34 (derived from FDED7F31; names inferred): the
// constructors, destructor and QI. See dec/f42_m2.cpp / dec/f19_snd1.cpp for
// the notation (views of the object; slot macros).
#include <stddef.h>
#include "gzcom.h"
#include <string.h>

template <int N> struct SlotIdx_00878D11 {};
template <int N> struct Fill_00878D11 : Fill_00878D11<N - 1> { virtual void f(SlotIdx_00878D11<N>) = 0; };
template <> struct Fill_00878D11<0> {};
#define IFACE(name_00878D11, slot, ret, args) struct name_00878D11 : Fill_00878D11<slot> { virtual ret m args = 0; }

IFACE(S1v, 1, void, ());
struct cIGZUnknownLike91_00878D11
{
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};
IFACE(S14v, 14, void, ());
IFACE(S12f, 12, void, (float));
IFACE(S14f, 14, void, (float));
IFACE(S11p, 11, void, (float *));
IFACE(S45b, 45, bool, ());
IFACE(S38b, 38, bool, ());

IFACE(S2v, 2, void, ());

struct cSvcPtr0b91_00878D11
{
	void *p;
	cSvcPtr0b91_00878D11();      // 0x00878B28
	~cSvcPtr0b91_00878D11();     // 0x00878B4D (EH)
};
struct cSndSvcPtr91_00878D11
{
	cIGZUnknownLike91_00878D11 *p;
	cSndSvcPtr91_00878D11();     // 0x007CE170
	~cSndSvcPtr91_00878D11();    // 0x007CE1A0
};
extern const uint8_t kGuidAED050[16];   // 0x00AED050
IFACE(S5r, 5, cIGZUnknownLike91_00878D11 *, ());
struct IComBase91_00878D11
{
	virtual long __stdcall QI(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};

struct SvcD91_00878D11
{ char pad_0x0[0xc]; float f_0xc; void * f_0x10; 
	bool M8142(const char *p, int len, int mode);   // 0x00878142
	void M845D(uint32_t n);                          // 0x0087845D
	bool M8D11();                                    // 0x00878D11
};

// NEAR MISS 0x00878D11: same instructions, but cl moves the "return true" cleanup
// path behind the success path (original: failure paths fall through to ~sp2/~sp,
// success block last; tried nested ifs, early returns).
#pragma code_seg(".text$00878D11")
bool SvcD91_00878D11::M8D11()
{
    cSndSvcPtr91_00878D11 sp;
    if (!sp.p)
    {
        return true;
    }
    cSvcPtr0b91_00878D11 sp2;
    if (!sp2.p)
    {
        return true;
    }
    if (!((S5r *)sp.p)->m())
    {
        return true;
    }
    cIGZUnknownLike91_00878D11 *r = ((S5r *)sp.p)->m();
    long hr = ((IComBase91_00878D11 *)r)->QI(kGuidAED050, &f_0x10);
    if (hr)
    {
        f_0x10 = 0;
    }
    ((S12f *)((char *)this + 4))->m(f_0xc);
    return hr == 0;
}
#pragma code_seg()
