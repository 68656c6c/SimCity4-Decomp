#include <string.h>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx_008B62A0 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008B62A0<N>) = 0; };
template <> struct Fill<0> {};

class cIGZFramework : public Fill<5> { public: virtual bool GetSystemService(uint32_t srvid, uint32_t iid, void **out) = 0; };
cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

template <class T, uint32_t iid, uint32_t srv>
struct cSvcP_008B62A0
{
	T *p;
	cSvcP_008B62A0() : p(0)
	{
		cIGZFramework *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cSvcP_008B62A0();
	operator T *() const { return p; }
};
#include <new>
void *RZSTLAlloc_008B62A0(uint32_t);
struct cIMemSvc_008B62A0 : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc_008B62A0 *gMemSvc8B2_008B62A0;  // 0x00B5C42C (name inferred)
typedef cSvcP_008B62A0<cIMemSvc_008B62A0, 0x3ae4beab, 0x3ae4bea3> cMemSvcP_008B62A0;

__forceinline void FreeNode2_008B62A0(void *p)
{
	if (!gMemSvc8B2_008B62A0)
	{
		cMemSvcP_008B62A0 s;
		gMemSvc8B2_008B62A0 = s;
	}
	gMemSvc8B2_008B62A0->Free(p);
}

struct Obj2c_008B62A0
{
	int f0;
	cRZString s4, s18;
	Obj2c_008B62A0();
	__declspec(noinline) Obj2c_008B62A0(const Obj2c_008B62A0 &o);
};
struct AllocProxy2c_008B62A0
{
	Obj2c_008B62A0 *d;
	AllocProxy2c_008B62A0(int) : d(0) {}
	Obj2c_008B62A0 *allocate(uint32_t n) { return n ? (Obj2c_008B62A0 *)RZSTLAlloc_008B62A0(n * sizeof(Obj2c_008B62A0)) : 0; }
};
struct sVec2cN_008B62A0
{
	Obj2c_008B62A0 *b, *e;
	AllocProxy2c_008B62A0 cap_008B62A0;
	sVec2cN_008B62A0(uint32_t n);
};
__forceinline Obj2c_008B62A0 *FillN2c_008B62A0(Obj2c_008B62A0 *first, uint32_t n, const Obj2c_008B62A0 &x)
{
	for (; n > 0; --n, ++first) {
		if (first)
			new (first) Obj2c_008B62A0(x);
	}
	return first;
}
#pragma code_seg(".text$008B62A0")
sVec2cN_008B62A0::sVec2cN_008B62A0(uint32_t n) : b(0), e(0), cap_008B62A0(0)
{
	b = cap_008B62A0.allocate(n);
	e = b;
	cap_008B62A0.d = b + n;
	e = FillN2c_008B62A0(b, n, Obj2c_008B62A0());
}
#pragma code_seg()
// submitted: f1-c; model claude-fable-5-2
// improves: 008B62A0
// submitted: ploppable-llama; model claude-opus-5-5
