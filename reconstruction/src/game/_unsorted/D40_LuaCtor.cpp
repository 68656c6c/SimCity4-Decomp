// NM 008B5A40: orig 298 B, ours 251 B; registry unregister: hashtable lookup, Lua table clear; -16% (alignment nops + spills)
// NM 008B6A00: orig 553 B, ours 511 B; registry register: grow vector, free list, hashtable, Lua closure setup
// NM 008B6480: orig 161 B, ours 161 B; cSCLuaClass2BD13FB4 ctor: same size, store scheduling differs
#include <string.h>
#include <string>
#include <list>
typedef unsigned int uint32_t;

typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

struct lua_State { char pad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };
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
	virtual void PushNil() = 0; virtual void PushNumber(double n) = 0; virtual void s50() = 0;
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

class cIGZFramework : public Fill<5> { public: virtual bool GetSystemService(uint32_t srvid, uint32_t iid, void **out) = 0; };
cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

template <class T, uint32_t iid, uint32_t srv>
struct cSvcP
{
	T *p;
	cSvcP() : p(0)
	{
		cIGZFramework *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cSvcP();
	operator T *() const { return p; }
};
#include <new>
void *RZSTLAlloc(uint32_t);
#define VF(t, o) (*(volatile t *)((char *)this + (o)))
struct cIMemSvc : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc *gMemSvc8B2;  // 0x00B5C42C (name inferred)
typedef cSvcP<cIMemSvc, 0x3ae4beab, 0x3ae4bea3> cMemSvcP;

__forceinline void FreeNode2(void *p)
{
	if (!gMemSvc8B2)
	{
		cMemSvcP s;
		gMemSvc8B2 = s;
	}
	gMemSvc8B2->Free(p);
}

template <int N, class B> struct Pad : Pad<N - 1, B> { virtual void f(Idx<N>, B *) = 0; };
template <class B> struct Pad<0, B> : B {};
// Lua registry sub-object: full object + 8 of cSCLuaClass2BD13FB4

#pragma code_seg()

// ---- 0x8B6480 cSCLuaClass2BD13FB4 constructor (inferred layout)
struct cRZUnknownD3 { cRZUnknownD3(); char pad_0xad[8]; };         // 0x0090DA1E
struct cVecInitD3 { void Ctor(unsigned n); };                // 0x008B62A0 (this = +0x14)
struct cHtD3 { void InitBuckets(unsigned n); };               // 0x00829BC0
struct cSCLuaClass2BD13FB4 : cRZUnknownD3
{
	cSCLuaClass2BD13FB4();
};

#pragma code_seg(".text$008B6480")
cSCLuaClass2BD13FB4::cSCLuaClass2BD13FB4()
{
	VF(uint32_t, 8) = 0xac8b80;
	VF(uint32_t, 0xc) = 0xac8b9c;
	VF(uint32_t, 0) = 0xac8be0;
	VF(uint32_t, 8) = 0xac8bc4;
	{ volatile uint32_t *p = &VF(uint32_t, 0xc); *p = 0xac8bb0; }
	FLD(uint32_t, 0x10) = 0;
	((cVecInitD3 *)((char *)this + 0x14))->Ctor(0x1f4);
	FLD(uint32_t, 0x20) = 0;
	uint32_t *h = (uint32_t *)RZSTLAlloc(0xc);
	h[0] = (uint32_t)h;
	h[1] = (uint32_t)h;
	FLD(uint32_t, 0x20) = (uint32_t)h;
	char *ht = (char *)this + 0x24;
	((volatile uint32_t *)ht)[1] = 0;
	((volatile uint32_t *)ht)[2] = 0;
	((volatile uint32_t *)ht)[3] = 0;
	((uint32_t *)ht)[4] = 0;
	((cHtD3 *)ht)->InitBuckets(0x64);
	VF(uint32_t, 0x38) = 0;
	VF(uint32_t, 0x3c) = 0;
	VF(uint32_t, 0x40) = 0;
	VF(uint32_t, 0x48) = 0;
	VF(uint32_t, 0x4c) = 0;
	FLD(uint32_t, 0x50) = 0;
	char *buf = (char *)RZSTLAlloc(8);
	FLD(uint32_t, 0x48) = (uint32_t)buf;
	VF(uint32_t, 0x4c) = (uint32_t)buf;
	{ uint32_t *p = &FLD(uint32_t, 0x50); *p = (uint32_t)(buf + 8); }
	*buf = 0;
	FLD(uint32_t, 0x54) = 0;
	FLD(uint32_t, 0x44) = 0xa80810;
}
#pragma code_seg()

