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

struct sInfo;
struct sBp { char pad_0xad[0x1c]; char f1c; };
struct cMapNode { char pad_0xad[0x14]; sInfo *value; };
struct cMapIt { cMapNode *node; cMapIt() {} cMapIt(const cMapIt &o) : node(o.node) {} };
struct cDbgMap
{
	cDbgMap *header;
	cMapIt find(const int &k);
};
#include <vector>
struct cOutIf { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(const char *p, uint32_t n); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void v9(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void v13(); virtual void vfn_0x38(); virtual void vfn_0x3c(int x); };
struct sBpB { char pad_0xad[0x1c]; char f1c; char pad_0xad1[3]; char pad_0xad2[4]; std::vector<char> v; };

struct Obj15
{
	sBp *Fn8B42C0(sInfo *info, uint32_t a, uint32_t b, bool create, char *p);
	void Fn8B1B80(sInfo *info, uint32_t a, uint32_t b, char *p);
	void Post8AEC60(uint32_t key);
	bool GetBreakpointExists(int key, uint32_t a, uint32_t b);
	bool fn8B4EC0(int key, uint32_t a, uint32_t b, bool v);
	bool ToggleBreakpointExists(int key, uint32_t a, uint32_t b);
	bool GetBreakpointEnabled(int key, uint32_t a, uint32_t b);
	bool fn8B5070(int key, uint32_t a, uint32_t b, bool v);
	bool GetBreakpointCondition(int key, uint32_t a, uint32_t b, cOutIf *out);
	bool fn8B51A0(int key, uint32_t a, uint32_t b, uint32_t x);
};

#pragma code_seg(".text$008B4E60")
bool Obj15::GetBreakpointExists(int key, uint32_t a, uint32_t b)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		if (info)
			return Fn8B42C0(info, a, b, false, (char *)&k) != 0;
	}
	return false;
}

#pragma code_seg(".text$008B4F60")
bool Obj15::ToggleBreakpointExists(int key, uint32_t a, uint32_t b)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		if (info)
		{
			char changed = 0;
			Fn8B1B80(info, a, b, &changed);
			if (!changed)
				Fn8B42C0(info, a, b, true, &changed);
			if (changed)
				Post8AEC60(key);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$008B5000")
bool Obj15::GetBreakpointEnabled(int key, uint32_t a, uint32_t b)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		if (info)
		{
			sBp *bp = Fn8B42C0(info, a, b, false, (char *)&k);
			return bp && bp->f1c;
		}
	}
	return false;
}

#pragma code_seg(".text$008B5110")
bool Obj15::GetBreakpointCondition(int key, uint32_t a, uint32_t b, cOutIf *out)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	sInfo *info;
	if (it.node != (cMapNode *)m->header)
		info = it.node->value;
	else
		info = 0;
	out->vfn_0x3c(0);
	if (info)
	{
		sBpB *bp = (sBpB *)Fn8B42C0(info, a, b, false, (char *)&k);
		if (bp)
		{
			out->vfn_0xc(&bp->v[0], bp->v.size());
			return true;
		}
	}
	return false;
}

#pragma code_seg()
