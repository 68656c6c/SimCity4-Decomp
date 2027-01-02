// flags: o1
// NM 00905CF0 cHTMLDocument_00907CCA::Step_00907CCA: orig 439 B, ours 431 B, 19 diff lines; S.size()/string refs reloaded vs cached; 8 B short
// NM 009056DA cHTMLDocument_00907CCA::ParseAttrs: orig 683 B, ours 660 B, 22 diff lines; name/value cRZString slot layout and null-checked string conversions
// NM 00907CCA cHTMLDocument_00907CCA::AddChild: orig 161 B, ours 161 B, 2 diff lines; only add esi,0x100 where the original has lea eax,[esi+0x100] (this must stay live after the call)
// NM 008FFAC2 cHTMLDocument_00907CCA::NextText: orig 314 B, ours 280 B, 28 diff lines; size cached in ebx where original reloads; 11% short
// NM 008FFF91 cHTMLDocument_00907CCA::ParseHttpHeader: orig 423 B, ours 384 B, 29 diff lines; loop/branch layout, 9% short
// NM 008FF8AB cHTMLDocument_00907CCA::Lookup: orig 454 B, ours 456 B, 16 diff lines; frame 0x40 vs 0x3c and ecx/edx swap in the tag-cache scan
// NM 00905AC5 cHTMLDocument_00907CCA::cHTMLDocument_00907CCA: orig 555 B, ours 557 B, 13 diff lines; member-init store order
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"
#include "cHTMLElement.h"
#include "cHtmlSink.h"

// ---- cHTMLDocument_00907CCA model (names inferred) ----
struct sTagSetD4_00907CCA { char unknown_0x00[13]; };
extern sTagSetD4_00907CCA gTS_B624A4, gTS_B624B8, gTS_B624C4, gTS_B624D0, gTS_B624DC, gTS_B624E8, gTS_B624F4, gTS_B62500, gTS_B6250C, gTS_B62518_00907CCA;
bool IsInTagSet_00907CCA(int tag, const sTagSetD4_00907CCA &set);   // 0x008FEE4A (cdecl)

class cHTMLDocument_00907CCA { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
	virtual void M40_00907CCA(cHTMLElement *q, cRZString *bg);
	bool BodyTag_00907CCA();   // 0x907E42
	bool F906ACD_00907CCA();
	bool F905EA7_00907CCA(cHTMLElement *i);
	bool F906C26_00907CCA(cHTMLElement *i);
	bool F906BE1_00907CCA(cHTMLElement *i);
	bool F906B90_00907CCA(cHTMLElement *i);
	void EndTagX_00907CCA(const void *a, const void *b);   // 0x8FF7FD
	void GetToken_00907CCA(bool flag);
	bool SkipUntilToken_00907CCA(int c);
	bool ParseDIVActual_00907CCA(cHtmlSink *sink, int endTok, int val);
	bool ParseINLINE(cHTMLElement *item);
	bool ParseBLOCK_00907CCA(cHTMLElement *item);
	bool StateB_00907CCA(cHtmlSink *sink);
	bool StateC_00907CCA(cHtmlSink *sink);
	bool ParseTR(cHtmlSink *sink);
	bool FontLike_00907CCA(cHTMLElement *item);   // 0x90727D
	bool F906985_00907CCA(cHTMLElement *item);
	bool F907C3E_00907CCA(cHTMLElement *item);
	bool F906E59_00907CCA(cHTMLElement *item);
	bool F905FED_00907CCA(cHTMLElement *item, int n);
	bool F9063E6_00907CCA(cHTMLElement *item);
	unsigned F9061DC_00907CCA(cHTMLElement *item);
	bool F906D9B_00907CCA(cHTMLElement *item);
	bool F906C6B_00907CCA(cHTMLElement *item);
	bool F906D32_00907CCA(cHTMLElement *item);
	bool F9066A3_00907CCA(cHTMLElement *item);
	bool F906A5D_00907CCA(cHTMLElement *item);
	bool F90614F_00907CCA(cHTMLElement *item);
	bool F90097A_00907CCA(cHTMLElement *item);
	bool F906754_00907CCA(cHTMLElement *item);
	bool F906F1D_00907CCA(cHTMLElement *item);
	bool F906D22_00907CCA(cHTMLElement *item);
	bool F906F3C_00907CCA(cHTMLElement *item);
	bool F8FFAC2_00907CCA();   // M8FFAC2
	bool F8FFF91_00907CCA();
	cHTMLElement *Lookup(int key);
	void ParseFLOW_00907CCA(cHTMLElement *item);
	void Reset();     // 0x902D28
	void Update_00907CCA();    // 0x900E5F
	void F9056DA_00907CCA();
	bool FindAttribute_00907CCA(const void *name, cRZString *out, int flag);   // 0x90072C
    char unknown_0x04[0xe4]; int field_0xe8; char unknown_0xec[0x14]; int field_0x100;
};
void __stdcall HtmlAssign_00907CCA(void *dst, cHTMLElement *item);   // 0x8FE6E2

// ---- vcall_00907CCA helpers (work/d7/prelude.txt) ----
#define VF(t, o) (*(volatile t *)((char *)this + (o)))

template <int N> struct Idx_00907CCA {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_00907CCA<N>) = 0; };
template <> struct Fill<0> {};
template <int O, class R_00907CCA> struct VT0_00907CCA : Fill<O / 4> { virtual R_00907CCA s() = 0; };
template <int O, class R_00907CCA, class A> struct VT1_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A) = 0; };
template <int O, class R_00907CCA, class A, class B> struct VT2_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B) = 0; };
template <int O, class R_00907CCA, class A, class B, class C> struct VT3_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D> struct VT4_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E> struct VT5_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA> struct VT6_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA) = 0; };
template <int O, class R_00907CCA> __forceinline R_00907CCA vcall_00907CCA(void *o) { return ((VT0_00907CCA<O, R_00907CCA> *)o)->s(); }
template <int O, class R_00907CCA, class A> __forceinline R_00907CCA vcall_00907CCA(void *o, A a) { return ((VT1_00907CCA<O, R_00907CCA, A> *)o)->s(a); }
template <int O, class R_00907CCA, class A, class B> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b) { return ((VT2_00907CCA<O, R_00907CCA, A, B> *)o)->s(a, b); }
template <int O, class R_00907CCA, class A, class B, class C> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c) { return ((VT3_00907CCA<O, R_00907CCA, A, B, C> *)o)->s(a, b, c); }
template <int O, class R_00907CCA, class A, class B, class C, class D> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d) { return ((VT4_00907CCA<O, R_00907CCA, A, B, C, D> *)o)->s(a, b, c, d); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e) { return ((VT5_00907CCA<O, R_00907CCA, A, B, C, D, E> *)o)->s(a, b, c, d, e); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f) { return ((VT6_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA> *)o)->s(a, b, c, d, e, f); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA> struct VT7_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA, G_00907CCA) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H> struct VT8_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA, G_00907CCA, H) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I> struct VT9_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA, G_00907CCA, H, I) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f, G_00907CCA g) { return ((VT7_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA, G_00907CCA> *)o)->s(a, b, c, d, e, f, g); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f, G_00907CCA g, H h) { return ((VT8_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA, G_00907CCA, H> *)o)->s(a, b, c, d, e, f, g, h); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f, G_00907CCA g, H h, I i) { return ((VT9_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA, G_00907CCA, H, I> *)o)->s(a, b, c, d, e, f, g, h, i); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I, class J_00907CCA> struct VT10_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA, G_00907CCA, H, I, J_00907CCA) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I, class J_00907CCA, class K_00907CCA> struct VT11_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA, G_00907CCA, H, I, J_00907CCA, K_00907CCA) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I, class J_00907CCA> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f, G_00907CCA g, H h, I i, J_00907CCA j) { return ((VT10_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA, G_00907CCA, H, I, J_00907CCA> *)o)->s(a, b, c, d, e, f, g, h, i, j); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I, class J_00907CCA, class K_00907CCA> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f, G_00907CCA g, H h, I i, J_00907CCA j, K_00907CCA k) { return ((VT11_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA, G_00907CCA, H, I, J_00907CCA, K_00907CCA> *)o)->s(a, b, c, d, e, f, g, h, i, j, k); }

#define AT(t, p, o) (*(t *)((char *)(p) + (o)))
#define HAS(i) ((unsigned)(AT(int *, i, 0x20) - AT(int *, i, 0x1c)) > 0)

#pragma code_seg(".text$00907CCA")
bool cHTMLDocument_00907CCA::ParseINLINE(cHTMLElement *item)
{
    int t = field_0xe8;
    bool r;
    if (t == 3)
    {
        {
            void * a_56 = (&field_0x100);
            HtmlAssign_00907CCA(a_56, (*(cHTMLElement * volatile*)&item));
        }
        r = true;
    }
    else
    {
        if (IsInTagSet_00907CCA(t, gTS_B624B8))
        {
            r = FontLike_00907CCA(item);
        }
        else
        {
            if (IsInTagSet_00907CCA(t, gTS_B624C4))
            {
                r = F906985_00907CCA(item);
            }
            else
            {
                if (IsInTagSet_00907CCA(t, gTS_B624D0))
                {
                    r = F907C3E_00907CCA(item);
                }
                else
                {
                    if (IsInTagSet_00907CCA(t, gTS_B624DC))
                    {
                        r = F906E59_00907CCA(item);
                    }
                    else
                    {
                        r = false;
                    }
                }
            }
        }
    }
    return r;
}



#pragma code_seg()
