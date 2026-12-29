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

void __cdecl Show8AF6C0(uint32_t id, bool show);

struct cI12cB : Fill<8> { virtual void s8(int) = 0; };
struct cNew4c { cNew4c(); char pad_0xad[0x4c]; };
struct cNew168 { cNew168(); char pad_0xad[0x168]; };

struct Obj13
{
	int Get8B09E0();
	void Tail8B3550();
	void *Create8B10D0_dummy;
	void fn8B10F0();
	void fn8B3750();
	Obj13 *Body8B2BD0();
	Obj13 *fn8B37A0(uint32_t f);
	void *AsIGZCommandGenerator();
	bool BaseQI(uint32_t, void **);
	virtual bool qi(uint32_t, void **);
	virtual uint32_t AddRef();
	bool fn8B59C0(uint32_t iid, void **out);
};

#pragma code_seg(".text$008B10D0")
cNew4c *Create8B10D0() { return new cNew4c; }

#pragma code_seg(".text$008B10F0")
void Obj13::fn8B10F0()
{
	int r = Get8B09E0();
	if (r != -1)
		Show8AF6C0(r, true);
}

#pragma code_seg(".text$008B3750")
void Obj13::fn8B3750()
{
	int r = Get8B09E0();
	if (r != -1)
	{
		FLD(cI12cB *, 0x12c)->s8(r);
		Tail8B3550();
	}
}

#pragma code_seg(".text$008B3780")
cNew168 *Create8B3780() { return new cNew168; }

#pragma code_seg(".text$008B37A0")
Obj13 *Obj13::fn8B37A0(uint32_t f)
{
	Body8B2BD0();
	if (f & 1)
		delete this;
	return this;
}

#pragma code_seg(".text$008B59B0")
void *Obj13::AsIGZCommandGenerator()
{
	char *o = (char *)this - 0xc;
	return o ? (char *)this - 4 : 0;
}

#pragma code_seg()
