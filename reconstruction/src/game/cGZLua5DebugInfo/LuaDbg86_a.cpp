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
struct lua_Debug { int event; const char *name; const char *namewhat; const char *what; const char *source; int currentline; char rest[0x60 - 0x18]; };
extern "C" {
int lua_getstack(lua_State *L, int level, lua_Debug *ar);
int lua_getinfo(lua_State *L, const char *what, lua_Debug *ar);
}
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
#define VF(t, o) (*(volatile t *)((char *)this + (o)))
struct cIMemSvc : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc *gMemSvc8B2;  // 0x00B5C42C (name inferred)
typedef cSvcP<cIMemSvc, 0x3ae4beab, 0x3ae4bea3> cMemSvcP;
struct cIUnk2 { virtual bool qi(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); };

__forceinline void FreeNode2(void *p)
{
	if (!gMemSvc8B2)
	{
		cMemSvcP s;
		gMemSvc8B2 = s;
	}
	gMemSvc8B2->Free(p);
}

struct Obj20 { int f0; cRZString s4; int f18; char f1c; cRZString s20; Obj20(); Obj20(const Obj20 &o); };

struct N20 { N20 *next, *prev; Obj20 d; };
struct It20 { N20 *node; It20(N20 *n) : node(n) {} It20(const It20 &o) : node(o.node) {} };
struct sAlloc { sAlloc() {} };
struct L20 { N20 *head; L20(const sAlloc &a); It20 erase(It20 p); __declspec(noinline) void clear(); __declspec(noinline) ~L20(); __declspec(noinline) N20 *NewNode(const Obj20 &o); };
struct DbgObj50 { cRZAutoRefCount<cIUnk2> lua; cRZString s4, s18, s2c; char pad_0xad[0x10]; L20 list; };
struct cDbgMgr { bool GetPos(cSCLua *lua, int level, cRZString *file, int *line); };
extern cDbgMgr gDbgMgr8B1;  // 0x00B5C428 (inferred)

#pragma code_seg(".text$008B1B80")
bool __stdcall F8B1B80(DbgObj50 *o, const cIGZString &name, int id, bool *found)
{
	*found = false;
	if (o) {
		L20 *l = &o->list;
		for (N20 *n = l->head->next; n != l->head; n = n->next) {
			if (n->d.s4.IsEqual(name, false) && n->d.f18 == id) {
				l->erase(It20(n));
				*found = true;
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg(".text$008B1D60")
bool cDbgMgr::GetPos(cSCLua *lua, int level, cRZString *file, int *line)
{
	bool ok = false;
	lua_State *L = lua->GetContext();
	lua_Debug ar;
	if (lua_getstack(L, level, &ar)) {
		lua_getinfo(L, "Sl", &ar);
		const char *src = ar.source;
		if (*src == 0x40) {
			src++;
			file->assign(src, src + strlen(src));
		} else
			file->assign(src, src + strlen(src));
		*line = ar.currentline;
		ok = true;
	}
	return ok;
}

#pragma code_seg()

#pragma code_seg()
//@@block 008B1E00
class cGZLuaScriptServer_008B1E00
{
public:
	bool ShouldBreak(DbgObj50 *info);
};
#pragma code_seg(".text$008B1E00")
bool cGZLuaScriptServer_008B1E00::ShouldBreak(DbgObj50 *info)
{
	bool found = false;
	if (info->list.head->next != info->list.head)
	{
		cRZString file;
		int line;
		gDbgMgr8B1.GetPos((cSCLua *)(cIUnk2 *)info->lua, 0, &file, &line);
		N20 *head = info->list.head;
		for (N20 *node = head->next; node != head; node = node->next)
		{
			if (node->d.s4.IsEqual(file, false) && node->d.f18 == line)
			{
				found = true;
				break;
			}
		}
	}
	return found;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cGZLua5DebugInfo/LuaDbg86_a.cpp
// merge-vas: 008B1E00
