// d39: lua tag-method helpers 0x8BEFE0 TagCopyTagMethods, 0x8BF100 TagNewUserTag (names inferred)
#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

struct lua_State;
extern "C" {
void *lua_touserdata(lua_State *L, int idx);
void *lua_newuserdata(lua_State *L, size_t sz);
}

int FPUGetPrecision();       // 0x00892A0A
void FPUSetPrecision(int p); // 0x008929E0

// scoped switch of the x87 precision control (name inferred)
struct cFPUGuard
{
	cFPUGuard() : prev(FPUGetPrecision()), changed(prev == 0)
	{
		if (changed)
			FPUSetPrecision(1);
	}
	~cFPUGuard()
	{
		if (changed)
			FPUSetPrecision(prev);
	}
	int prev;
	bool changed;
};

// ---- SC4's Lua 4 style "tag" compatibility functions (names from the
// registered Lua names). Each C function runs under the FPU precision guard.
void TagCallSetTag(lua_State *L, int tag);   // 0x008BEE90

#pragma code_seg(".text$008BF100")
void TagNewUserTag(lua_State *L, int value, int tag)
{
	cFPUGuard guard;
	if (tag == 0)
		tag = 0;
	lua_newuserdata(L, 4);
	*(int *)lua_touserdata(L, -1) = value;
	TagCallSetTag(L, tag);
}

#pragma code_seg()
