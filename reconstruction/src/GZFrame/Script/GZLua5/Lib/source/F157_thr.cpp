#include <string.h>
#include "cIGZLua5Thread.h"
#include <vector>
#include <algorithm>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cIGZLua5.h"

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
	bool IsValidThread(int id);
	bool Init(cIGZLua5 *h, lua_State *L);
	bool Shutdown();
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

#pragma code_seg(".text$008BC5D0")
bool cLuaThreads::IsValidThread(int id)
{
	std::hash_map<int, sLuaThread>::iterator it = map.find(id);
	if (it != map.end())
	{
		cIGZLua5Thread *host = LuaHostOf(it->second.state);
		return host && host->GetID() == id;
	}
	return false;
}

#pragma code_seg()
