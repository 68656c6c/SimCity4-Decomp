#include <string.h>
#include "cIGZLua5Thread.h"
#include <vector>
#include <algorithm>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cFPUGuard.h"
#include "cIGZLua5.h"

// scoped switch of the x87 precision control (name inferred)

typedef void (*LuaErrFn)(cIGZLua5Thread *self, int status, const char *msg);

// host object of the Lua state (name inferred): AddRef/Release and a error callback
struct sLuaThread
{
	lua_State *state;
	lua_State *parent;
	std::vector<lua_State *> children;
	unsigned flags;
	int cls;
	sLuaThread() {}
	sLuaThread(lua_State *s, lua_State *p, unsigned f) : state(s), parent(p), flags(f), cls(0) {}
	bool operator==(const sLuaThread &o) const { return state == o.state; }
};

class cLuaThreads   // (name inferred) the coroutine registry of the main Lua state
{
public:
	cLuaThreads();
	~cLuaThreads();
	int GetThreadStatus(int id);
	bool IsValid(int id);
	bool Init(cIGZLua5 *h, lua_State *L);
	bool Shutdown();
	int Create(lua_State *L, unsigned flags, int cls);
	bool Kill(lua_State *killer, int id);
	int ResumeThread(lua_State *L, int id, int nargs);
	int GetParentId(int id);
	int GetClass(int id);
	lua_State *GetThreadContext(int id);
	std::hash_map<int, sLuaThread> map;
	cRZAutoRefCount<cIGZLua5> host;
	int nextId;
};

__forceinline cIGZLua5Thread *&LuaHostOf(lua_State *L) { return ((cIGZLua5Thread **)L)[-1]; }

class cLuaIface   // (name inferred) the thread-management interface of the main Lua object, at +0x1C
{
public:
	int CreateThread(cIGZLua5Thread **out, unsigned flags, int cls);
	cIGZLua5Thread *GetThread(int id);
	bool DestroyThread(int id);
	void *vptr;
	cLuaThreads mgr;
};

__forceinline lua_State *IfaceState(cLuaIface *p) { return ((lua_State **)p)[-3]; }

#pragma code_seg(".text$008B8A00")
int cLuaIface::CreateThread(cIGZLua5Thread **out, unsigned flags, int cls)
{
	cFPUGuard guard;
	*out = 0;
	int id = mgr.Create(((lua_State **)this)[-3], flags, cls);
	if (id != -1)
	{
		cIGZLua5Thread *h = LuaHostOf(mgr.GetThreadContext(id));
		*out = h;
		h->AddRef();
	}
	return id;
}

#pragma code_seg(".text$008B8A80")
cIGZLua5Thread *cLuaIface::GetThread(int id)
{
	cFPUGuard guard;
	lua_State *s = mgr.GetThreadContext(id);
	if (s)
		return LuaHostOf(s);
	return 0;
}

#pragma code_seg(".text$008B8AE0")
bool cLuaIface::DestroyThread(int id)
{
	cFPUGuard guard;
	bool r = mgr.Kill(((lua_State **)this)[-3], id);
	return r;
}
#pragma code_seg()
