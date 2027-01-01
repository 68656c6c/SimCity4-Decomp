// flags: o1
// NM 00905CF0 cHTMLDocument::Step: orig 439 B, ours 431 B, 19 diff lines; S.size()/string refs reloaded vs cached; 8 B short
// NM 009056DA cHTMLDocument::ParseAttrs: orig 683 B, ours 660 B, 22 diff lines; name/value cRZString slot layout and null-checked string conversions
// NM 00907CCA cHTMLDocument::AddChild: orig 161 B, ours 161 B, 2 diff lines; only add esi,0x100 where the original has lea eax,[esi+0x100] (this must stay live after the call)
// NM 008FFAC2 cHTMLDocument::NextText: orig 314 B, ours 280 B, 28 diff lines; size cached in ebx where original reloads; 11% short
// NM 008FFF91 cHTMLDocument::ParseHttpHeader: orig 423 B, ours 384 B, 29 diff lines; loop/branch layout, 9% short
// NM 008FF8AB cHTMLDocument::CreateBullet: orig 454 B, ours 456 B, 16 diff lines; frame 0x40 vs 0x3c and ecx/edx swap in the tag-cache scan
// NM 00905AC5 cHTMLDocument::cHTMLDocument: orig 555 B, ours 557 B, 13 diff lines; member-init store order
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"
#include "cHtmlSink.h"

// ---- cHTMLDocument model (names inferred, except the methods known from the Mac builds) ----

class cHTMLElement
{
public:
	virtual ~cHTMLElement();
	char body[0x24];
};

template <int N> struct Idx4 {};
template <int N> struct Fill4 : Fill4<N - 1> { virtual void f(Idx4<N>) = 0; };
template <> struct Fill4<0> {};
struct cColorSvc : Fill4<0x88 / 4> { virtual unsigned MakeColor(long r, long g, long b) = 0; };
cColorSvc *GetColorSvc();   // 0x913C1A
class cHTMLDocument { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
	virtual void M40(cHTMLElement *q, cRZString *bg);
	bool ParseBODY();   // 0x907E42
	bool F906ACD();
	bool F905EA7(cHTMLElement *i);
	bool F906C26(cHTMLElement *i);
	bool F906BE1(cHTMLElement *i);
	bool F906B90(cHTMLElement *i);
	void EndTagX(const void *a, const void *b);   // 0x8FF7FD
	void GetToken(bool flag);
	bool SkipUntilToken(int c);
	bool ParseDIVActual(cHtmlSink *sink, int endTok, int val);
	bool ParseINLINE(cHTMLElement *item);
	bool ParseBLOCK(cHTMLElement *item);
	bool StateB(cHtmlSink *sink);
	bool StateC(cHtmlSink *sink);
	bool ParseTR(cHtmlSink *sink);
	bool ParseFONTSTYLE(cHTMLElement *item);   // 0x90727D
	bool F906985(cHTMLElement *item);
	bool ParseSPECIAL(cHTMLElement *item);
	bool ParseFORMCTRL(cHTMLElement *item);
	bool ParseLI(cHTMLElement *item, int n);
	bool ParseTH(cHTMLElement *item);
	bool F9061DC(cHTMLElement *item);
	bool F906D9B(cHTMLElement *item);
	bool F906C6B(cHTMLElement *item);
	bool ParseDIV(cHTMLElement *item);
	bool F9066A3(cHTMLElement *item);
	bool F906A5D(cHTMLElement *item);
	bool F90614F(cHTMLElement *item);
	bool ParseHR(cHTMLElement *item);
	bool F906754(cHTMLElement *item);
	bool F906F1D(cHTMLElement *item);
	bool F906D22(cHTMLElement *item);
	bool ParseTABLE(cHTMLElement *item);
	bool ParseCDATA();   // 0x008FFAC2
	bool ParseSGMLDocumentType();
	cHTMLElement *CreateBullet(int key);
	void ParseFLOW(cHTMLElement *item);
	void Reset();     // 0x902D28
	void Update();    // 0x900E5F
	void F9056DA();
	bool FindAttribute(const void *name, cRZString *out, int flag);   // 0x90072C
    char unknown_0x04[0x144]; int field_0x148; int field_0x14c;
};

// ---- vcall helpers (work/d7/prelude.txt) ----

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
#define HAS(i) ((unsigned)(AT(int *, i, 0x20) - AT(int *, i, 0x1c)) > 0)

struct sTag16 { int w; int key; int col; void *surf; };
struct sTagVec { sTag16 *b; sTag16 *e; sTag16 *eos; void PushBack(const sTag16 *r); };   // 0x9214A4
extern sTagVec gTags;   // 0xB62524
struct sStrB4 { void *vt; std::string s; unsigned rc; sStrB4(); };   // ctor 0x578390, dtor inline (vptr store 0xA80810)
struct cFmt { cFmt(int k); cFmt(const cFmt &o) { *(double *)b = *(const double *)o.b; } char b[8]; };   // 0x44A490
struct cHtmlImageItem : public cHTMLElement { cHtmlImageItem(); char unknown_0x28[0x14]; };   // 0x90850E, size 0x3c
void ColorBox8D6CF0(void *surf, int a, int b, int c, int d, int col, int e);   // cdecl 0x8D6CF0

#pragma code_seg(".text$008FF8AB")
cHTMLElement *cHTMLDocument::CreateBullet(int key)
{
	void *surf = 0;
	int col = field_0x14c;
	cHTMLDocument *self = this;
	int w = (unsigned)field_0x148 >> 1;
	if (w <= 0) w = 1;
	sTag16 *p, *e;
	for (p = gTags.b, e = gTags.e; p != e; p++) {
		int k = p->key;
		if (k == key && p->w == w && p->col == col) {
			surf = p->surf;
			break;
		}
	}
	if (!surf) {
		int sz = w + 4;
		sStrB4 tmp;
		void *ct = GetColorSvc();
		if (!vcall<0xc, bool>(ct, &surf)) return 0;
		((VT3<0xc, void, int, int, cFmt> *)surf)->s(sz, w + 2, cFmt(3));
		unsigned c;
		char *d = AT(char *, self, 0x14);
		char *rgb;
		if (d && (rgb = AT(char *, d, 0x2c)) != 0) {
			unsigned char c0 = rgb[0], c1 = rgb[1], c2 = rgb[2];
			c = vcall<0x78, unsigned>(surf, c2, c1, c0);
		} else {
			c = vcall<0x78, unsigned>(surf, 0xc0u, 0xc0u, 0xc0u);
		}
		if (vcall<0x18, bool>(surf, 0x8001)) {
			vcall<0x48, void>(surf, c, 0);
			vcall<0x1c, void>(surf, 0x8001);
		}
		if (key == 0) {
			if (vcall<0x18, bool>(surf, 0x8100)) {
				ColorBox8D6CF0(surf, 0, 0, w - 1, w - 1, col, 1);
				vcall<0x1c, void>(surf, 0x8100);
			}
		}
		sTag16 rec;
		rec.key = key; rec.w = w; rec.col = col; rec.surf = surf;
		gTags.PushBack(&rec);
	}
	cHtmlImageItem *item = new cHtmlImageItem;
	if (!item) return 0;
	AT(int, item, 0x38) = AT(int, self, 0x158);
	vcall<0, void>(&AT(char, item, 0x20), surf);
	return item;
}

#pragma code_seg()
