// d38: superset of ep1/src/LuaDbgVec80.cpp (adds 0x8B5FF0, 0x8B6550, 0x8B66E0); FillInsert needs the helper definitions in the same TU (cl mod/ref of &n), so this file REPLACES LuaDbgVec80.cpp
#include <string.h>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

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
