// Debugger-service object shutdown (names inferred).
template <int N> struct Idx {};
void RZSTLFree(void *);
#include "cRZAutoRefCount.h"
#include "gzcom.h"

template <int N, class B> struct Pad : Pad<N - 1, B> { virtual void f(Idx<N>, B *) = 0; };
template <class B> struct Pad<0, B> : B {};
struct cIObj16 : Pad<13, cIGZUnknown> { virtual bool v16(void *a) = 0; };

struct Obj2cR { char unknown_0x00[0x2c]; };
Obj2cR *__cdecl Copy8B63D0(Obj2cR *first, Obj2cR *last, Obj2cR *dest, char *, int);       // 0x008B63D0
void __cdecl Destroy8B5ED0(Obj2cR *first, Obj2cR *last, char *);                           // 0x008B5ED0
struct sVec2cR
{
	Obj2cR *b, *e, *cap;
	__forceinline void Clear()
	{
		char tt;
		Obj2cR *B = b;
		Obj2cR *E = e;
		Obj2cR *ne = Copy8B63D0(E, E, B, &tt, 0);
		Destroy8B5ED0(ne, e, &tt);
		e = ne;
	}
};
struct MapR { int a; void *hd; void Clear8EBA60(); };
struct sRing { sRing *next, *prev; };

struct cDbgHost;
struct cDbgBase8
{
	char unknown_0x00[8];
	cRZAutoRefCount<cIGZUnknown> a8;
	sVec2cR vec;
	sRing *ring;
	MapR map;
	char pad_0x24[0x30 - 0x24];
	cRZAutoRefCount<cIGZUnknown> a30;
	cRZAutoRefCount<cIGZUnknown> a34;
	cRZAutoRefCount<cIObj16> a38;
	bool fn8B68D0();
};
struct cHostA { char unknown_0x00[8]; };
struct cDbgHost : cHostA, cDbgBase8 {};

#pragma code_seg(".text$008B68D0")
bool cDbgBase8::fn8B68D0()
{
	bool r = true;
	if (a38.p)
	{
		cDbgHost *h = static_cast<cDbgHost *>(this);
		cDbgBase8 *p = h ? this : 0;
		r = a38->v16(p) != 0;
		a38 = 0;
	}
	a8 = 0;
	a30 = 0;
	a34 = 0;
	vec.Clear();
	sRing *n = ring->next;
	while (n != ring)
	{
		sRing *c = n;
		n = n->next;
		RZSTLFree(c);
	}
	ring->next = ring;
	ring->prev = ring;
	map.Clear8EBA60();
	return r;
}
#pragma code_seg()
