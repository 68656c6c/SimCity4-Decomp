// flags: o1
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"
#include "cHtmlSink.h"

// ---- cHTMLDocument model (names inferred, except the methods known from the Mac builds) ----
#define FLD(t, o) (*(t *)((char *)this + (o)))
struct sTagSetD4 { char unknown_0x00[12]; };
extern sTagSetD4 gTS_B624A4, gTS_B624B8, gTS_B624C4, gTS_B624D0, gTS_B624DC, gTS_B624E8, gTS_B624F4, gTS_B62500, gTS_B6250C, gTS_B62518;
bool IsInTagSet(int tag, const sTagSetD4 &set);   // 0x008FEE4A (cdecl)

class cHTMLElement
{
public:
	virtual ~cHTMLElement();
	char body[0x24];
};
struct cHtmlItemBlk : public cHTMLElement { cHtmlItemBlk(int kind, int idx); char unknown_0x28[4]; };   // 0x908704, size 0x2c
struct cHtmlItemY : public cHTMLElement { cHtmlItemY(); };   // 0x8FED34, size 0x28
struct cHtmlItemZ : public cHTMLElement { cHtmlItemZ(); void SetStr(cRZString *s); char unknown_0x28[0x14]; };   // SetStr 0x8FE68F   // 0x8FEE14, size 0x3c

template <int N> struct Idx4 {};
template <int N> struct Fill4 : Fill4<N - 1> { virtual void f(Idx4<N>) = 0; };
template <> struct Fill4<0> {};
struct cColorSvc : Fill4<0x88 / 4> { virtual unsigned MakeColor(long r, long g, long b) = 0; };
cColorSvc *GetColorSvc();   // 0x913C1A
struct cHtmlItemTd : public cHTMLElement { cHtmlItemTd(); void F9083C5(cRZString *s); void F8FE64E(cRZString *s); char unknown_0x28[0x6c]; };   // ctor 0x908723, size 0x94
struct cURL2
{
	cURL2();   // 0x8216E0
	~cURL2();   // 0x8128A0
	void Resolve(cRZString *rel, void *base);   // 0x823A90
	cRZString *Get();   // 0x8216C0
	char unknown_0x00[0xc0];
};
struct cDocBg { char unknown_0x00[0x40]; char flag; void F8FE5D1(unsigned *c); void F9081D2(cRZString *s); void F90820F(cRZString *s); void F90824C(cRZString *s); };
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
};
struct sIntVec { int *b; int *e; void PushBack(const int *p); };   // 0x8FF7B6
struct sItemVec { void PushBack(cHTMLElement *const *p); };   // 0x8FF785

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
#define HAS(i) ((unsigned)(AT(int *, i, 0x20) - AT(int *, i, 0x1c)) > 0)
extern int gStrACE038[], gStrACDF70[], gStrACE080[], gStrACE094[], gStrACE08C[], gStrACD9DC[];

#pragma code_seg(".text$009064B0")
bool cHTMLDocument::ParseTR(cHtmlSink *sink)
{
	bool r = true;
	cHtmlItemZ *item = new cHtmlItemZ;
	if (AT(char, sink, 0x48)) {
		AT(int, item, 0x34) = AT(int, sink, 0x44);
		AT(char, item, 0x38) = 1;
	}
	cRZString tmp;
	if (FindAttribute(gStrACE038, &tmp, 1))
		item->SetStr(&tmp);
	GetToken(1);
	for (;;) {
		int s = FLD(int, 0xe8);
		if (s == 0x91) r = ParseTH(item);
		else if (s == 0x8f) r = F9061DC(item);
		else break;
		GetToken(1);
	}
	if (FLD(int, 0xe8) != 0x94) FLD(bool, 0x28) = true;
	if (r && HAS(item)) {
		sink->Add(item);
		{ cHTMLElement *ip = item; ((sItemVec *)((char *)sink + 0x4c))->PushBack(&ip); }
		return true;
	}
	if (item) delete item;
	return false;
}

#pragma code_seg(".text$009065FD")
bool cHTMLDocument::ParseDIVActual(cHtmlSink *sink, int endTok, int val)
{
	cHtmlItemY *p = new cHtmlItemY;
	sink->Add(p);
	int *cur = &FLD(int, 0x158);
	sIntVec *v = (sIntVec *)((char *)this + 0x168);
	v->PushBack(cur);
	*cur = val;
	goto first;
	for (;;) {
		ParseFLOW(p);
first:
		GetToken(0);
		if (!IsInTagSet(FLD(int, 0xe8), gTS_B62518)) break;
	}
	if (FLD(int, 0xe8) != endTok) SkipUntilToken(endTok);
	if (v->b != v->e) {
		*cur = ((int *)FLD(int, 0x16c))[-1];
		v->e--;
	}
	return true;
}





extern int gStrACE078[], gStrACD9D4[], gStrACE06C[], gStrACE060[], gStrACE054[], gStrACDD3C[];
extern int gStrACE14C[], gStrABFC6C[], gStrACE144[], gStrACE13C[], gStrACE134[], gStrACE124[], gStrACE118[], gStrACDFE8[];
extern int gStrACE14C[];
void Str90A915(cRZString *s, void *dst);   // cdecl
void Str90A9EE(cRZString *s, void *dst);   // cdecl
bool Str90A9AA(cRZString *s, char c);      // cdecl
int Atoi90FE93(const char *s);             // cdecl
void ParseColor90AA54(cRZString *s, unsigned *col);   // cdecl




#pragma code_seg()

#pragma code_seg(".text$0090689F")
bool cHTMLDocument::StateB(cHtmlSink *sink)
{
	bool r = true;
	cHtmlItemBlk *item = new cHtmlItemBlk(7, FLD(int, 0x128)++);
	int n = 1;
	for (;;) {
		GetToken(0);
		int t = FLD(int, 0xe8);
		if (t == 0x95) {
			r = ParseLI(item, n);
			n++;
		} else if (IsInTagSet(t, gTS_B6250C)) {
			r = ParseBLOCK(item);
		} else if (IsInTagSet(t, gTS_B624E8)) {
			r = ParseINLINE(item);
		} else break;
	}
	if (FLD(int, 0xe8) != 0x6c) SkipUntilToken(0x6c);
	if (r && HAS(item)) {
		sink->Add(item);
		return true;
	}
	if (item) delete item;
	return false;
}

#pragma code_seg(".text$00907135")
bool cHTMLDocument::ParseBLOCK(cHTMLElement *item)
{
	int t = FLD(int, 0xe8);
	switch (t) {
	case 0x77: return ParseHR(item);
	case 0x65: return F90614F(item);
	case 0x67: return F906A5D(item);
	case 0x6d: return F9066A3(item);
	case 0x6f: return ParseDIV(item);
	case 0x71: return SkipUntilToken(0x72);
	case 0x73: return F906C6B(item);
	case 0x75: return F906D9B(item);
	case 0x78: return ParseTABLE(item);
	case 0x7a: return SkipUntilToken(0x7b);
	case 0x7c: return SkipUntilToken(0x7d);
	case 0x7e: return F906D22(item);
	case 0x80: return SkipUntilToken(0x81);
	case 0x82: return SkipUntilToken(0x83);
	}
	if (IsInTagSet(t, gTS_B624F4)) return F906754(item);
	if (IsInTagSet(t, gTS_B62500)) return F906F1D(item);
	return false;
}

#pragma code_seg(".text$00907D6B")
bool cHTMLDocument::StateC(cHtmlSink *sink)
{
	bool r = true;
	cHtmlItemBlk *item = new cHtmlItemBlk(6, FLD(int, 0x12c)++);
	for (;;) {
		GetToken(0);
		int t = FLD(int, 0xe8);
		if (t == 0x95) r = ParseLI(item, -1);
		else if (IsInTagSet(t, gTS_B6250C)) r = ParseBLOCK(item);
		else if (IsInTagSet(t, gTS_B624E8)) r = ParseINLINE(item);
		else break;
	}
	if (FLD(int, 0xe8) != 0x6a) SkipUntilToken(0x6a);
	if (r && HAS(item)) {
		sink->Add(item);
		return true;
	}
	if (item) delete item;
	return false;
}

#pragma code_seg(".text$0090727D")
bool cHTMLDocument::ParseFONTSTYLE(cHTMLElement *item)
{
	bool r = true;
	Reset();
	int t = FLD(int, 0xe8);
	int next = t + 1;
	switch (t) {
	case 0x12:
		FLD(std::string, 0x134).erase(0, (size_t)-1);
		FLD(int, 0x144) = 10;
		break;
	case 0x14: FLD(unsigned, 0x150) |= 2; break;
	case 0x16: FLD(unsigned, 0x150) |= 1; break;
	case 0x18: FLD(unsigned, 0x150) |= 8; break;
	case 0x1a: FLD(int, 0x148) = FLD(int, 0x1b8); break;
	case 0x1c: FLD(int, 0x148) = FLD(int, 0x1b0); break;
	case 0x1e: FLD(unsigned, 0x150) |= 4; break;
	case 0x20:
	{
		cRZString tmp;
		if (FindAttribute(gStrACD9DC, &tmp, 1)) {
			int v;
			if (Str90A9AA(&tmp, '+')) {
				v = Atoi90FE93(tmp.c_str() + 1) + 3;
				if (v > 6) v = 6;
			} else if (Str90A9AA(&tmp, '-')) {
				v = 3 - Atoi90FE93(tmp.c_str() + 1);
				if (v < 0) v = 0;
			} else {
				v = Atoi90FE93(tmp.c_str());
				if (v > 6) v = 6;
			}
			FLD(int, 0x148) = FLD(int, v * 4 + 0x1a8);
		}
		if (FindAttribute(gStrACE094, &tmp, 1)) {
			unsigned col = 0xff000000;
			ParseColor90AA54(&tmp, &col);
			cColorSvc *svc = GetColorSvc();
			FLD(unsigned, 0x14c) = svc->MakeColor(*(long *)((char *)&col + 2), *(long *)((char *)&col + 1), *(long *)((char *)&col + 0));
			FLD(char, 0x155) = 0;
		}
		if (FindAttribute(gStrACE08C, &tmp, 1)) {
			FLD(cRZString, 0x130) = tmp;
			FLD(int, 0x144) = 0;
		}
		EndTagX(gStrACE080, gStrACDF70);
	}
		break;
	default:
		return false;
	}
	GetToken(0);
	for (;;) {
		int s = FLD(int, 0xe8);
		if (IsInTagSet(s, gTS_B624E8)) ParseINLINE(item);
		else if (IsInTagSet(s, gTS_B6250C)) ParseBLOCK(item);
		else break;
		GetToken(0);
	}
	if (FLD(int, 0xe8) != next) r = SkipUntilToken(next);
	Update();
	return r;
}

#pragma code_seg(".text$00906F3C")
bool cHTMLDocument::ParseTABLE(cHTMLElement *sinkItem)
{
	bool r = true;
	cHtmlItemTd *item = new cHtmlItemTd;
	cRZString tmp;
	if (FindAttribute(gStrACE078, &tmp, 1)) Str90A915(&tmp, (char *)item + 0x28);
	if (FindAttribute(gStrACD9D4, &tmp, 1)) item->F9083C5(&tmp);
	if (FindAttribute(gStrACE038, &tmp, 1)) item->F8FE64E(&tmp);
	if (FindAttribute(gStrACE06C, &tmp, 1)) Str90A9EE(&tmp, (char *)item + 0x34);
	if (FindAttribute(gStrACE060, &tmp, 1)) Str90A9EE(&tmp, (char *)item + 0x3c);
	EndTagX(gStrACE054, gStrACDD3C);
	GetToken(1);
	if (FLD(int, 0xe8) == 0x84) {
		SkipUntilToken(0x85);
		GetToken(1);
	}
	for (;;) {
		int t = FLD(int, 0xe8);
		if (t == 0x86) {
			r = true;
			GetToken(1);
			continue;
		}
		if (t == 0x87) {
			r = F905EA7(item);
			GetToken(1);
			if (r) continue;
		}
		break;
	}
	if (FLD(int, 0xe8) == 0x89) {
		r = F906C26(item);
		GetToken(1);
	}
	if (FLD(int, 0xe8) == 0x8d) {
		r = F906BE1(item);
		GetToken(1);
	}
	for (;;) {
		int t = FLD(int, 0xe8);
		if (t != 0x8b && t != 0x93) break;
		r = F906B90(item);
		GetToken(1);
	}
	if (FLD(int, 0xe8) != 0x79) r = SkipUntilToken(0x79);
	if (r) ((cHtmlSink *)sinkItem)->Add(item);
	else if (item) delete item;
	return r;
}

#pragma code_seg(".text$00907E42")
bool cHTMLDocument::ParseBODY()
{
	bool r = true;
	cRZString bg;
	cRZString tmp;
	if (FindAttribute(gStrACE14C, &tmp, 1) && FLD(void *, 0xb8)) {
		cURL2 u;
		u.Resolve(&tmp, FLD(void *, 0xb8));
		bg = *u.Get();
	}
	cDocBg *doc = FLD(cDocBg *, 0x14);
	if (FindAttribute(gStrACE038, &tmp, 1)) {
		unsigned col = 0xff000000;
		ParseColor90AA54(&tmp, &col);
		FLD(cDocBg *, 0x14)->F8FE5D1(&col);
	}
	if (FindAttribute(gStrABFC6C, &tmp, 1)) FLD(cDocBg *, 0x14)->F9081D2(&tmp);
	if (FindAttribute(gStrACE144, &tmp, 1)) FLD(cDocBg *, 0x14)->F90820F(&tmp);
	if (FindAttribute(gStrACE13C, &tmp, 1)) FLD(cDocBg *, 0x14)->F90824C(&tmp);
	if (FindAttribute(gStrACE134, &tmp, 1)) {
		unsigned col = 0xff000000;
		ParseColor90AA54(&tmp, &col);
		cColorSvc *svc = GetColorSvc();
		FLD(unsigned, 0x14c) = svc->MakeColor(*(long *)((char *)&col + 2), *(long *)((char *)&col + 1), *(long *)((char *)&col + 0));
		FLD(char, 0x155) = 0;
	}
	if (FindAttribute(gStrACE124, &tmp, 1)) FLD(cDocBg *, 0x14)->flag = 1;
	EndTagX(gStrACE118, gStrACDFE8);
	if (bg.size() != 0) {
		cDocBg *p = FLD(cDocBg *, 0x14);
		cHTMLElement *q;
		if (p) q = (cHTMLElement *)((char *)p + 0x28);
		else q = 0;
		M40(q, &bg);
	}
	if (FLD(int, 0xe8) == 8) GetToken(0);
	for (;;) {
		int t = FLD(int, 0xe8);
		if (IsInTagSet(t, gTS_B6250C)) r = ParseBLOCK((cHTMLElement *)FLD(void *, 0x14));
		else if (t == 0x3c) r = F906ACD();
		else if (IsInTagSet(t, gTS_B624E8)) r = ParseINLINE((cHTMLElement *)FLD(void *, 0x14));
		else if (t == 1) break;
		GetToken(0);
		if (!r) break;
	}
	if (FLD(int, 0xe8) != 9) FLD(bool, 0x28) = true;
	return r;
}
#pragma code_seg()
