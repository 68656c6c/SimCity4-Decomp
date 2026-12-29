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
class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src);   // 0x00424380
	virtual ~cRZString() {}

	void MakeLower();
	void MakeUpper();   // 0x0090EB8E
	void Trim();   // 0x0090E8A6
	bool BeginsWith(const char *p, uint32_t n);   // 0x0090E443
	cRZString SplitToken(const char *delim);   // 0x0090E98C
	cRZString Right(uint32_t count) const;   // 0x0090F4B3
	cRZString Mid(uint32_t pos, uint32_t count) const;   // 0x0090EA57

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx4 {};
template <int N> struct Fill4 : Fill4<N - 1> { virtual void f(Idx4<N>) = 0; };
template <> struct Fill4<0> {};

// ---- vcall helpers (work/d7/prelude.txt) ----
#define VF(t, o) (*(volatile t *)((char *)this + (o)))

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
struct sFontSpec { int pad0; std::string names; int f14; int f18; int f1c; int f20; };

struct cHtmlItem58
{
	cHtmlItem58(void *view, cRZString *text, void *style, unsigned arg);
	void CtorBase(int k);   // 0x90847A (cHtmlItem::cHtmlItem(int))
	void *F908B04(void *owner, sFontSpec *spec);
	char pad_0xad[0x58];
};
#pragma code_seg()

#pragma code_seg()

#include <string.h>

#pragma code_seg()

struct sStrF172 { virtual void V0(); std::string s; unsigned rc; sStrF172(const cRZString &src, unsigned pos, unsigned cnt); };   // ctor 0x408BE0
#define ISWS(c) ((c) == 10 || (c) == 9 || (c) == 0x20)

#pragma code_seg()

#pragma code_seg()

struct sStrBr { char b[0x14]; void Ctor(); void Assign(const cRZString &o); };   // 0x578390, 0x424380
struct sTmpTE2 : cRZString { sTmpTE2(char c, unsigned n); };   // 0x4D7ED0 (dtor: free only)
struct sBufApp { void Append600450(const std::string *s, unsigned pos, unsigned n); };   // 0x600450
struct sStdOps { void *Append(const std::string *s); };   // 0x408C20
bool StrHasPrefix90A9AA(cRZString *s, char c);   // cdecl
bool StrCmpAt90A96C(cRZString *s, unsigned pos, const void *what);   // cdecl
void WideToRZ911358(const void *w, unsigned n, unsigned cp, cRZString *out);   // cdecl
void Fix9089B0(void *str, unsigned char flags);   // cdecl
extern "C" unsigned long __cdecl strtoul(const char *, char **, int);
extern char gStrACE330[], gStrACE32C[];


#pragma code_seg(".text$00908CA6")
class cHtmlEntities { public: cRZString Lookup(const cRZString &name); };
cHtmlItem58::cHtmlItem58(void *view, cRZString *text, void *style, unsigned arg)
{
	CtorBase(1);
	*(void *volatile *)((char *)this + 0x1c) = (void *)0xace15c;
	FLD(void *, 0) = (void *)0xace300;
	FLD(void *, 0x1c) = (void *)0xace2ec;
	((sStrBr *)&FLD(char, 0x20))->Ctor();
	FLD(int, 0x34) = 0;
	FLD(int, 0x38) = AT(int, style, 0x1c);
	FLD(char, 0x3c) = AT(char, style, 0x24);
	FLD(char, 0x3d) = AT(char, style, 0x25);
	FLD(unsigned, 0x40) = arg;
	FLD(int, 0x44) = 0; FLD(int, 0x48) = 0; FLD(int, 0x4c) = 0; FLD(int, 0x50) = 0; { int *p = &FLD(int, 0x54); *p = 0; }
	cRZString out;
	sStrF172 t(*text, 0, (unsigned)-1);
	for (;;) {
		unsigned pos = t.s.find('&', 0);
		if (pos >= t.s.size()) break;
		if (pos > 0) {
			((sBufApp *)((char *)&out + 4))->Append600450(&t.s, 0, pos);
			t.s.erase(0, pos);
		}
		pos = t.s.find(';', 0);
		if (pos >= t.s.size()) break;
		cRZString ent;
		sTmpTE2 repl('?', 1);
		ent.assign(t.s, 1, pos - 1);
		if (StrHasPrefix90A9AA(&ent, '#')) {
			char ch;
			if (StrCmpAt90A96C(&ent, 2, gStrACE330) || StrCmpAt90A96C(&ent, 2, gStrACE32C))
				ch = (char)strtoul(ent.c_str() + 2, 0, 16);
			else ch = (char)strtoul(ent.c_str() + 1, 0, 10);
			WideToRZ911358(&ch, 1, 0x6faf, &repl);
		} else {
			(cRZString &)repl = ((cHtmlEntities *)view)->Lookup(ent);
		}
		((sStdOps *)((char *)&out + 4))->Append(&repl);
		t.s.erase(0, pos + 1);
	}
	((sStdOps *)((char *)&out + 4))->Append(&t.s);
	((sStrBr *)&FLD(char, 0x20))->Assign(out);
	Fix9089B0(&FLD(char, 0x20), AT(unsigned char, style, 0x24));
	void *font = this->F908B04(view, (sFontSpec *)style);
	FLD(void *, 0x34) = font;
	vcall<0x20, void>(font, -1, 0);
	vcall<0x20, void>(FLD(void *, 0x34), AT(int, style, 0x20), 1);
}

#pragma code_seg()
