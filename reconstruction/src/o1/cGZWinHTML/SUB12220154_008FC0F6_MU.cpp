// flags: o1
// NM 008FBC38 cHWTop_008FC0F6::cHWTop_008FC0F6: orig 361 B, ours 361 B, 4 diff lines; one vptr store scheduled before lea ecx (same size)
// NM 008FB3F5 cHWTop_008FC0F6::Draw_008FC0F6: orig 496 B, ours 500 B, 26 diff lines; register allocation
// NM 008FB168 cHWTop_008FC0F6::LoadURL_008FC0F6: orig 434 B, ours 412 B, 25 diff lines; branch layout, 5% short
// NM 008FBDE4 cHWTop_008FC0F6::CreateView_008FC0F6: orig 399 B, ours 395 B, 21 diff lines; register allocation
// NM 008FBFE5 cHWTop_008FC0F6::OnMsg_008FC0F6: orig 224 B, ours 215 B, 19 diff lines; branch layout, 4% short
// NM 008FFBFC cPVQ_008FC0F6::SaveTempFile: orig 305 B, ours 283 B, 31 diff lines; 7% short; temp/holder lifetimes
// NM 008FC0F6 cHWTop_008FC0F6::Init: orig 455 B, ours 464 B, 15 diff lines; early vptr load into esi and ctor-return use of the service ref
// NM 008FDB0D ParseCacheLine: orig 556 B, ours 466 B, 29 diff lines; 16% short: the original builds the cache path and key differently (semantics partly guessed)
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"

// string temporary whose destructor drops the vptr store (ctor 0x00408480)
struct sStrCD5_008FC0F6 { virtual void V0_008FC0F6(); std::string s; uint32_t rc; sStrCD5_008FC0F6(const char *p); };

// ---- cHtmlParserView_008FC0F6 model (names inferred) ----
#define FLD_008FC0F6(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx4_008FC0F6 {};
template <int N> struct Fill4_008FC0F6 : Fill4_008FC0F6<N - 1> { virtual void f(Idx4_008FC0F6<N>) = 0; };
template <> struct Fill4_008FC0F6<0> {};

// ---- vcall_008FC0F6 helpers (work/d7/prelude.txt) ----
template <int N> struct Idx_008FC0F6 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008FC0F6<N>) = 0; };
template <> struct Fill<0> {};
template <int O, class R_008FC0F6> struct VT0_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s() = 0; };
template <int O, class R_008FC0F6, class A> struct VT1_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A) = 0; };
template <int O, class R_008FC0F6, class A, class B> struct VT2_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A, B) = 0; };
template <int O, class R_008FC0F6, class A, class B, class C> struct VT3_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A, B, C) = 0; };
template <int O, class R_008FC0F6, class A, class B, class C, class D> struct VT4_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A, B, C, D) = 0; };
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E> struct VT5_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A, B, C, D, E) = 0; };
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6> struct VT6_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A, B, C, D, E, F_008FC0F6) = 0; };
template <int O, class R_008FC0F6> __forceinline R_008FC0F6 vcall_008FC0F6(void *o) { return ((VT0_008FC0F6<O, R_008FC0F6> *)o)->s(); }
template <int O, class R_008FC0F6, class A> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a) { return ((VT1_008FC0F6<O, R_008FC0F6, A> *)o)->s(a); }
template <int O, class R_008FC0F6, class A, class B> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a, B b) { return ((VT2_008FC0F6<O, R_008FC0F6, A, B> *)o)->s(a, b); }
template <int O, class R_008FC0F6, class A, class B, class C> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a, B b, C c) { return ((VT3_008FC0F6<O, R_008FC0F6, A, B, C> *)o)->s(a, b, c); }
template <int O, class R_008FC0F6, class A, class B, class C, class D> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a, B b, C c, D d) { return ((VT4_008FC0F6<O, R_008FC0F6, A, B, C, D> *)o)->s(a, b, c, d); }
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a, B b, C c, D d, E e) { return ((VT5_008FC0F6<O, R_008FC0F6, A, B, C, D, E> *)o)->s(a, b, c, d, e); }
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a, B b, C c, D d, E e, F_008FC0F6 f) { return ((VT6_008FC0F6<O, R_008FC0F6, A, B, C, D, E, F_008FC0F6> *)o)->s(a, b, c, d, e, f); }
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6, class G_008FC0F6> struct VT7_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A, B, C, D, E, F_008FC0F6, G_008FC0F6) = 0; };
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6, class G_008FC0F6, class H> struct VT8_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A, B, C, D, E, F_008FC0F6, G_008FC0F6, H) = 0; };
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6, class G_008FC0F6, class H, class I> struct VT9_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A, B, C, D, E, F_008FC0F6, G_008FC0F6, H, I) = 0; };
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6, class G_008FC0F6> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a, B b, C c, D d, E e, F_008FC0F6 f, G_008FC0F6 g) { return ((VT7_008FC0F6<O, R_008FC0F6, A, B, C, D, E, F_008FC0F6, G_008FC0F6> *)o)->s(a, b, c, d, e, f, g); }
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6, class G_008FC0F6, class H> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a, B b, C c, D d, E e, F_008FC0F6 f, G_008FC0F6 g, H h) { return ((VT8_008FC0F6<O, R_008FC0F6, A, B, C, D, E, F_008FC0F6, G_008FC0F6, H> *)o)->s(a, b, c, d, e, f, g, h); }
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6, class G_008FC0F6, class H, class I> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a, B b, C c, D d, E e, F_008FC0F6 f, G_008FC0F6 g, H h, I i) { return ((VT9_008FC0F6<O, R_008FC0F6, A, B, C, D, E, F_008FC0F6, G_008FC0F6, H, I> *)o)->s(a, b, c, d, e, f, g, h, i); }
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6, class G_008FC0F6, class H, class I, class J_008FC0F6> struct VT10_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A, B, C, D, E, F_008FC0F6, G_008FC0F6, H, I, J_008FC0F6) = 0; };
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6, class G_008FC0F6, class H, class I, class J_008FC0F6, class K_008FC0F6> struct VT11_008FC0F6 : Fill<O / 4> { virtual R_008FC0F6 s(A, B, C, D, E, F_008FC0F6, G_008FC0F6, H, I, J_008FC0F6, K_008FC0F6) = 0; };
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6, class G_008FC0F6, class H, class I, class J_008FC0F6> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a, B b, C c, D d, E e, F_008FC0F6 f, G_008FC0F6 g, H h, I i, J_008FC0F6 j) { return ((VT10_008FC0F6<O, R_008FC0F6, A, B, C, D, E, F_008FC0F6, G_008FC0F6, H, I, J_008FC0F6> *)o)->s(a, b, c, d, e, f, g, h, i, j); }
template <int O, class R_008FC0F6, class A, class B, class C, class D, class E, class F_008FC0F6, class G_008FC0F6, class H, class I, class J_008FC0F6, class K_008FC0F6> __forceinline R_008FC0F6 vcall_008FC0F6(void *o, A a, B b, C c, D d, E e, F_008FC0F6 f, G_008FC0F6 g, H h, I i, J_008FC0F6 j, K_008FC0F6 k) { return ((VT11_008FC0F6<O, R_008FC0F6, A, B, C, D, E, F_008FC0F6, G_008FC0F6, H, I, J_008FC0F6, K_008FC0F6> *)o)->s(a, b, c, d, e, f, g, h, i, j, k); }

#define AT(t, p, o) (*(t *)((char *)(p) + (o)))

struct sRectN_008FC0F6 { int l, t, r, b; void Offset(int dx, int dy) { l += dx; r += dx; t += dy; b += dy; } };
// OnMsg of the HTML window gets top + 0xdc as `this`

struct sStrR2_008FC0F6 { void *vt; std::string s; unsigned rc; sStrR2_008FC0F6(); };   // 0x578390 (dtor: free only)

struct cURL2n_008FC0F6 { cRZString *Get(); char pad[0xc0]; };   // 0x8216C0
struct cTEOuter_008FC0F6 { bool IsInit(); };   // 0x99BC31

struct cIGZCOMn_008FC0F6 { };
cIGZCOMn_008FC0F6 *GZCOM();   // 0x90DDF1
struct sSvcRef_008FC0F6 { sSvcRef_008FC0F6(); ~sSvcRef_008FC0F6(); void *p; };   // 0x8FA948, 0x8FA96D
extern int gStrACD340[], gStrACD334_008FC0F6[];

struct cHWTop4_008FC0F6
{
	bool Init();
	bool BaseInit_008FC0F6();    // 0x99C2C3 (cGZWin::Init)
	void F8FAC01_008FC0F6();
	char pad[0x470];
};

#pragma code_seg(".text$008FC0F6")
bool cHWTop4_008FC0F6::Init()
{
	if (((cTEOuter_008FC0F6 *)this)->IsInit()) return true;
	bool ok = BaseInit_008FC0F6();
	void *w = vcall_008FC0F6<0x80, void *>(vcall_008FC0F6<0x18, void *>(this));
	FLD_008FC0F6(void *, 0x164) = vcall_008FC0F6<0x24, void *>(w, 0x12);
	if (!FLD_008FC0F6(void *, 0x164)) FLD_008FC0F6(void *, 0x164) = vcall_008FC0F6<0x24, void *>(w, 0x11);
	if (!FLD_008FC0F6(void *, 0x164)) FLD_008FC0F6(void *, 0x164) = vcall_008FC0F6<0x24, void *>(w, 1);
	if (FLD_008FC0F6(void *, 0x164)) vcall_008FC0F6<4, void>(FLD_008FC0F6(void *, 0x164));
	FLD_008FC0F6(void *, 0x168) = vcall_008FC0F6<0x24, void *>(w, 1);
	if (FLD_008FC0F6(void *, 0x168)) vcall_008FC0F6<4, void>(FLD_008FC0F6(void *, 0x168));
	{
		sStrCD5_008FC0F6 t((const char *)gStrACD340);
		sStrR2_008FC0F6 *dst = (sStrR2_008FC0F6 *)&FLD_008FC0F6(char, 0x16c);
		*(cRZString *)dst = *(cRZString *)&t;
	}
	void **cf = &FLD_008FC0F6(void *, 0x1d8);
	if (!*cf) vcall_008FC0F6<0xc, void>(GZCOM(), 0xa2ffb5d3u, 0x2ffbb60u, cf);
	((VT1_008FC0F6<0x128, void, const cRZString &> *)this)->s(cRZString((const char *)gStrACD334_008FC0F6));
	void **svc = &FLD_008FC0F6(void *, 0x460);
	if (!*svc) {
		*svc = sSvcRef_008FC0F6().p;
		if (*svc) vcall_008FC0F6<4, void>(*svc);
		else vcall_008FC0F6<0xc, void>(GZCOM(), 0x849b190au, 0x449b1912u, svc);
	}
	FLD_008FC0F6(void *, 0xe0) = this;
	FLD_008FC0F6(int, 0xe8) = FLD_008FC0F6(int, 0x68);
	F8FAC01_008FC0F6();
	cURL2n_008FC0F6 *u = (cURL2n_008FC0F6 *)&FLD_008FC0F6(char, 0x2e0);
	if (u->Get()->size() != 0 && vcall_008FC0F6<0x44, bool>(&FLD_008FC0F6(char, 0xd8), u, 0)) {
		FLD_008FC0F6(sRectN_008FC0F6, 0xfc) = FLD_008FC0F6(sRectN_008FC0F6, 0xec);
		FLD_008FC0F6(sRectN_008FC0F6, 0xfc).Offset(-FLD_008FC0F6(sRectN_008FC0F6, 0xec).l, -FLD_008FC0F6(sRectN_008FC0F6, 0xec).t);
	}
	return ok;
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// improves: 008FC0F6

// submitted: noratheexplora; model Claude Opus 5.5
