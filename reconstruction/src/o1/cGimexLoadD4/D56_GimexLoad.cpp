// flags: o1
// NM 0090A24D cLineLayout::Flush: orig 258 B, ours 258 B, 16 diff lines; register allocation (same size)
// NM 0090C443 cGimexLoad::LoadWith: orig 300 B, ours 293 B, 29 diff lines; register allocation / cdq-idiv shape
// NM 0091479D SetCmdLineModulePath: orig 659 B, ours 664 B, 25 diff lines; string temp lifetimes and tail merging
// NM 00908B04 FindFont: orig 418 B, ours 465 B, 28 diff lines; original tail-merges the three fallback paths, ours duplicates them (11% big)
// NM 00910BD3 SpecSplit: orig 581 B, ours 548 B, 23 diff lines; loop shape differs (6% short)
// NM 00914C70 Tokenize: orig 420 B, ours 430 B, 29 diff lines; register allocation
// NM 00908CA6 cHtmlItem58::cHtmlItem58: orig 599 B, ours 575 B, 19 diff lines; entity loop temp lifetimes (4% short)
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx4 {};
template <int N> struct Fill4 : Fill4<N - 1> { virtual void f(Idx4<N>) = 0; };
template <> struct Fill4<0> {};

// ---- vcall helpers (work/d7/prelude.txt) ----
#define VF(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};
template <int O, class R> struct VT0 : Fill<O / 4> { virtual R s() = 0; };
template <int O, class R, class A> struct VT1 : Fill<O / 4> { virtual R s(A) = 0; };
template <int O, class R, class A, class B> struct VT2 : Fill<O / 4> { virtual R s(A, B) = 0; };
template <int O, class R, class A, class B, class C> struct VT3 : Fill<O / 4> { virtual R s(A, B, C) = 0; };
template <int O, class R, class A, class B, class C, class D> struct VT4 : Fill<O / 4> { virtual R s(A, B, C, D) = 0; };
template <int O, class R, class A, class B, class C, class D, class E> struct VT5 : Fill<O / 4> { virtual R s(A, B, C, D, E) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F> struct VT6 : Fill<O / 4> { virtual R s(A, B, C, D, E, F) = 0; };
template <int O, class R> __forceinline R vcall(void *o) { return ((VT0<O, R> *)o)->s(); }
template <int O, class R, class A> __forceinline R vcall(void *o, A a) { return ((VT1<O, R, A> *)o)->s(a); }
template <int O, class R, class A, class B> __forceinline R vcall(void *o, A a, B b) { return ((VT2<O, R, A, B> *)o)->s(a, b); }
template <int O, class R, class A, class B, class C> __forceinline R vcall(void *o, A a, B b, C c) { return ((VT3<O, R, A, B, C> *)o)->s(a, b, c); }
template <int O, class R, class A, class B, class C, class D> __forceinline R vcall(void *o, A a, B b, C c, D d) { return ((VT4<O, R, A, B, C, D> *)o)->s(a, b, c, d); }
template <int O, class R, class A, class B, class C, class D, class E> __forceinline R vcall(void *o, A a, B b, C c, D d, E e) { return ((VT5<O, R, A, B, C, D, E> *)o)->s(a, b, c, d, e); }
template <int O, class R, class A, class B, class C, class D, class E, class F> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f) { return ((VT6<O, R, A, B, C, D, E, F> *)o)->s(a, b, c, d, e, f); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G> struct VT7 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H> struct VT8 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I> struct VT9 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H, I) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g) { return ((VT7<O, R, A, B, C, D, E, F, G> *)o)->s(a, b, c, d, e, f, g); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h) { return ((VT8<O, R, A, B, C, D, E, F, G, H> *)o)->s(a, b, c, d, e, f, g, h); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h, I i) { return ((VT9<O, R, A, B, C, D, E, F, G, H, I> *)o)->s(a, b, c, d, e, f, g, h, i); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J> struct VT10 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H, I, J) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J, class K> struct VT11 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H, I, J, K) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h, I i, J j) { return ((VT10<O, R, A, B, C, D, E, F, G, H, I, J> *)o)->s(a, b, c, d, e, f, g, h, i, j); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J, class K> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h, I i, J j, K k) { return ((VT11<O, R, A, B, C, D, E, F, G, H, I, J, K> *)o)->s(a, b, c, d, e, f, g, h, i, j, k); }


#define AT(t, p, o) (*(t *)((char *)(p) + (o)))

#pragma code_seg()

struct cFmt { cFmt(int k); cFmt(const cFmt &o) : a(o.a), c(o.c) {} int a, c; };   // 0x44A490

struct sWBuf { void *p; void Resize(unsigned n); };   // 0x478AA0
struct ILdD4 { virtual void l0(); virtual void l4(); virtual void Release(); virtual void lc(); virtual void l10(); virtual void l14(); virtual bool Count(int i, unsigned *n); virtual void *Get(int k); virtual bool Read(void *img, void *dst, int pitch); virtual void Free(void *img); virtual void Done(); };
struct ISurfD4 { virtual void s0(); virtual void s4(); virtual void s8(); virtual bool Create(int w, int h, cFmt f); };
bool F90C1D4(void *self, void *img, void *data, void *surf);

struct cGimexLoadD4
{
	bool LoadWith(void *ld, int idx, void *surf, unsigned fmt);
	char pad_0xad[0x20];
	sWBuf buf;
	void *data;
	bool F90C1D4(void *img, void *dat, void *surf);
};

#pragma code_seg(".text$0090C443")
bool cGimexLoadD4::LoadWith(void *ld, int idx, void *surf, unsigned fmt)
{
	bool r;
	unsigned cnt;
	void *img = 0;
	if (!ld || !surf) return false;
	r = ((ILdD4 *)ld)->Count(idx, &cnt);
	if (r && cnt > 0) {
		img = ((ILdD4 *)ld)->Get(0);
		if (img) {
			int bpp = AT(int, img, 0x18) / 8;
			buf.Resize(bpp * AT(int, img, 0x14) * AT(int, img, 0x10));
			r = ((ILdD4 *)ld)->Read(img, buf.p, (AT(int, img, 0x18) / 8) * AT(int, img, 0x10));
			if (r) {
				if (vcall<0x9c, bool>(surf)) vcall<0x10, void>(surf);
				r = ((ISurfD4 *)surf)->Create(AT(int, img, 0x10), AT(int, img, 0x14), cFmt(fmt));
				if (r && vcall<0x18, bool>(surf, 0x8080)) {
					void *d = buf.p;
					r = F90C1D4(img, d, surf);
					vcall<0x1c, void>(surf, 0x8080);
				}
			}
			((ILdD4 *)ld)->Free(img);
		}
		((ILdD4 *)ld)->Done();
	}
	((ILdD4 *)ld)->Release();
	return r;
}
#pragma code_seg()

#include <string.h>

#pragma code_seg()

#define ISWS(c) ((c) == 10 || (c) == 9 || (c) == 0x20)

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/o1/cGimexLoadD4/D56_GimexLoad.cpp
