// d38: superset of ep1/src/LuaDbgVec80.cpp (adds 0x8B5FF0, 0x8B6550, 0x8B66E0); FillInsert needs the helper definitions in the same TU (cl mod/ref of &n), so this file REPLACES LuaDbgVec80.cpp
#include <string.h>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

struct lua_State { char pad_0xad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };
typedef int (*lua_CFunction)(lua_State *L);

struct sDbgCtx { char pad_0xad[0x49]; char flag; char pad_0xad2[2]; int line; };

// cSCLua slots (see LuaThreads.cpp)
class cSCLua : public Fill<4>
{
public:
	virtual lua_State *GetContext() = 0;      // 4
	virtual sDbgCtx *GetUserContext() = 0;          // 5
	virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0;
	virtual int V10() = 0;
	virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0;
	virtual int GetTop() = 0;               // 14
	virtual void SetTop(int idx) = 0;       // 15
	virtual void PushValue(int idx) = 0;    // 16
	virtual void Remove(int idx) = 0;       // 17
	virtual void Insert(int idx) = 0;       // 18
	virtual void Pop(int n) = 0;            // 19
	virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0;
	virtual int Type(int idx) = 0;          // 23
	virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0; virtual void s27() = 0;
	virtual void s28() = 0; virtual void s29() = 0; virtual void s30() = 0; virtual void s31() = 0;
	virtual void s32() = 0; virtual void s33() = 0; virtual void s34() = 0; virtual void s35() = 0;
	virtual void s36() = 0; virtual void s37() = 0; virtual void s38() = 0; virtual void s39() = 0;
	virtual void s40() = 0; virtual void s41() = 0; virtual void s42() = 0; virtual void s43() = 0;
	virtual void s44() = 0; virtual void s45() = 0; virtual void s46() = 0; virtual void s47() = 0;
	virtual void PushNil() = 0; virtual void s49() = 0; virtual void s50() = 0;
	virtual void PushString(const char *s) = 0;                    // 51
	virtual void PushCClosure(lua_CFunction fn, int n) = 0;        // 52
	virtual void s53() = 0;
	virtual void PushLightUserData(void *p) = 0;                   // 54
	virtual void *NewUserData(unsigned sz) = 0;                    // 55
	virtual void PushNewTable() = 0;                                   // 56
	virtual void s57() = 0;
	virtual void RawGet(int idx) = 0;                              // 58
	virtual void s59() = 0; virtual void s60() = 0; virtual void s61() = 0; virtual void s62() = 0;
	virtual void s63() = 0; virtual void s64() = 0;
	virtual void RawSet(int idx) = 0;                              // 65
	virtual void s66() = 0; virtual void s67() = 0;
	virtual void SetMetaTable(int idx) = 0;                        // 68
};

inline cSCLua *LuaHostOf(lua_State *L) { return ((cSCLua **)L)[-1]; }

#include "cRZAutoRefCount.h"

#include <new>
void RZSTLFree(void *);
void *RZSTLAlloc(uint32_t);

struct Obj2c
{
	int f0;
	cRZString s4, s18;
	Obj2c();
	__declspec(noinline) Obj2c(const Obj2c &o);
};

Obj2c *__cdecl Copy8B63D0(Obj2c *first, Obj2c *last, Obj2c *dest, char *, int);
void __cdecl Destroy8B5ED0(Obj2c *first, Obj2c *last, char *);
template <class T> inline const T &mx(const T &a, const T &b) { return a < b ? b : a; }
struct sVec2c
{
	Obj2c *b, *e, *cap;
	__declspec(noinline) void InsOverflow(Obj2c *pos, const Obj2c &x, char *tt, uint32_t n, bool atEnd);
	__declspec(noinline) void FillInsert(Obj2c *pos, uint32_t n, const Obj2c &x);
	void Clear();
	uint32_t size() const { return e - b; }
	void erase(Obj2c *f, Obj2c *l, char *t) { Obj2c *ne = Copy8B63D0(l, e, f, t, 0); Destroy8B5ED0(ne, e, t); e = ne; }
	void Resize(uint32_t n, const Obj2c &x);
};
#pragma code_seg(".text$008B5E70")
Obj2c::Obj2c() {}
#pragma code_seg(".text$008B5F20")
Obj2c::Obj2c(const Obj2c &o) : f0(o.f0), s4(o.s4), s18(o.s18) {}
#pragma code_seg(".text$008B5ED0")
__declspec(noinline) void __cdecl Destroy8B5ED0(Obj2c *first, Obj2c *last, char *)
{
	for (; first != last; ++first)
		first->~Obj2c();
}
#pragma code_seg(".text$008B5F90")
__declspec(noinline) Obj2c *__cdecl UCopy8B5F90(Obj2c *first, Obj2c *last, Obj2c *dest, char *)
{
	Obj2c *d = dest;
	for (; first != last; ++first, ++d)
		if (d)
			new (d) Obj2c(*first);
	return d;
}
#pragma code_seg(".text$008B5FC0")
__declspec(noinline) Obj2c *__cdecl UFill8B5FC0(Obj2c *dest, uint32_t n, const Obj2c &v)
{
	Obj2c *d = dest;
	for (; n > 0; --n, ++d)
		if (d)
			new (d) Obj2c(v);
	return d;
}
#pragma code_seg(".text$008B6110")
__declspec(noinline) Obj2c *__cdecl CopyBack8B6110(Obj2c *first, Obj2c *last, Obj2c *dlast, char *, int)
{
	for (int n = last - first; n > 0; --n)
	{
		--last;
		--dlast;
		*dlast = *last;
	}
	return dlast;
}
#pragma code_seg(".text$008B6340")
__declspec(noinline) void __cdecl Fill8B6340(Obj2c *first, Obj2c *last, const Obj2c &v)
{
	for (; first != last; ++first)
		*first = v;
}
#pragma code_seg(".text$008B63D0")
__declspec(noinline) Obj2c *__cdecl Copy8B63D0(Obj2c *first, Obj2c *last, Obj2c *dest, char *, int)
{
	for (int n = last - first; n > 0; --n)
	{
		*dest = *first;
		++first;
		++dest;
	}
	return dest;
}
#pragma code_seg(".text$008B5FF0")
void sVec2c::InsOverflow(Obj2c *pos, const Obj2c &x, char *tt, uint32_t n, bool atEnd)
{
	uint32_t old = e - b;
	uint32_t len = old + mx(old, n);
	Obj2c *nb;
	if (len)
		nb = (Obj2c *)RZSTLAlloc(len * 0x2c);
	else
		nb = 0;
	Obj2c *nf = nb;
	for (Obj2c *p = b; p != pos; ++p, ++nf)
		if (nf)
			new (nf) Obj2c(*p);
	if (n == 1)
	{
		if (nf)
			new (nf) Obj2c(x);
		++nf;
	}
	else
	{
		for (uint32_t c = n; c > 0; --c, ++nf)
			if (nf)
				new (nf) Obj2c(x);
	}
	if (!atEnd)
		nf = UCopy8B5F90(pos, e, nf, (char *)&atEnd);
	Destroy8B5ED0(b, e, (char *)&atEnd);
	if (b)
		RZSTLFree(b);
	e = nf;
	cap = nb + len;
	b = nb;
}
#pragma code_seg(".text$008B6550")
void sVec2c::FillInsert(Obj2c *pos, uint32_t n, const Obj2c &x)
{
	if (n != 0)
	{
		if ((uint32_t)(cap - e) >= n)
		{
			Obj2c xc(x);
			uint32_t after = e - pos;
			Obj2c *oldE = e;
			if (after > n)
			{
				Obj2c *mid = oldE - n;
				UCopy8B5F90(mid, oldE, oldE, (char *)&n);
				e += n;
				CopyBack8B6110(pos, mid, oldE, (char *)&n, 0);
				Fill8B6340(pos, pos + n, xc);
			}
			else
			{
				UFill8B5FC0(oldE, n - after, xc);
				e += n - after;
				UCopy8B5F90(pos, oldE, e, (char *)&after);
				e += after;
				Fill8B6340(pos, oldE, xc);
			}
		}
		else
			InsOverflow(pos, x, (char *)&n, n, false);
	}
}
#pragma code_seg(".text$008B66A0")
void sVec2c::Clear()
{
	char a1, a2;
	Obj2c *B = b;
	Obj2c *E = e;
	Obj2c *ne = Copy8B63D0(E, E, B, &a1, 0);
	Destroy8B5ED0(ne, e, &a2);
	e = ne;
}
#pragma code_seg(".text$008B66E0")
void sVec2c::Resize(uint32_t n, const Obj2c &x)
{
	if (n < size())
		erase(b + n, e, (char *)&n);
	else
		FillInsert(e, n - size(), x);
}
#pragma code_seg()
