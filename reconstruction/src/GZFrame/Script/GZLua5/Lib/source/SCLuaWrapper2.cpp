#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include <vector>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cFPUGuard.h"
#include "cSCLua.h"

struct sLuaGlobal;
struct lua_State { char unknown_0x00[0x10]; sLuaGlobal *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };
struct sLuaGlobal { char unknown_0x00[0x50]; lua_State *mainthread; };
extern "C" {
void lua_settop(lua_State *L, int idx);
void lua_pushvalue(lua_State *L, int idx);
void lua_replace(lua_State *L, int idx);
double lua_tonumber(lua_State *L, int idx);
void lua_pushnil(lua_State *L);
void lua_pushnumber(lua_State *L, double n);
void lua_pushstring(lua_State *L, const char *s);
}

// scoped switch of the x87 precision control (name inferred)




// the Lua 4 tag compatibility functions (see f21_luatag.cpp)
namespace nsGZLua5CompatWithLua4 { int Tag(lua_State *L); }   // 0x008BE990
namespace nsGZLua5CompatWithLua4 { int GetTagMethod(lua_State *L); }   // 0x008BEC80
namespace nsGZLua5CompatWithLua4 { int SetTagMethod(lua_State *L); }   // 0x008BEF00
int TagNewTag(lua_State *L);            // 0x008BE930
namespace nsGZLua5CompatWithLua4 { int CopyTagMethods(lua_State *L); }   // 0x008BEFE0
namespace nsGZLua5CompatWithLua4 { void lua_SetTag(lua_State *L, int tag); }   // 0x008BEE90
void lua_PushUserTag(lua_State *L, int value, int tag);   // 0x008BF100

#pragma code_seg(".text$008B8400")
int cSCLua::Tag(int a)
{
	cFPUGuard guard;
	lua_pushvalue(L, a);
	lua_pushvalue(L, -1);
	PushCClosure(nsGZLua5CompatWithLua4::Tag, 0);
	lua_replace(L, -3);
	int id = 0;
	if (!CallProtected(1, 1, 0, true))
	{
		id = (int)lua_tonumber(L, -1);
		lua_settop(L, -2);
	}
	if (!id)
		id = -1;
	return id;
}

#pragma code_seg(".text$008B84B0")
void cSCLua::GetTagMethod(int a, const char *b)
{
	cFPUGuard guard;
	PushCClosure(nsGZLua5CompatWithLua4::GetTagMethod, 0);
	lua_pushnumber(L, (double)a);
	lua_pushstring(L, b);
	if (CallProtected(2, 1, 0, true))
		lua_pushnil(L);
}

#pragma code_seg(".text$008B8540")
void cSCLua::SetTagMethod(int a, const char *b)
{
	cFPUGuard guard;
	PushCClosure(nsGZLua5CompatWithLua4::SetTagMethod, 0);
	lua_pushnumber(L, (double)a);
	lua_pushstring(L, b);
	lua_pushvalue(L, -4);
	CallProtected(3, 0, 0, true);
	lua_settop(L, -2);
}

#pragma code_seg(".text$008B85E0")
int cSCLua::NewTag()
{
	cFPUGuard guard;
	int id = -1;
	PushCClosure(TagNewTag, 0);
	if (!CallProtected(0, 1, 0, true))
	{
		id = (int)lua_tonumber(L, 1);
		lua_settop(L, -2);
		if (id <= 0)
			id = -1;
	}
	return id;
}

#pragma code_seg(".text$008B8670")
void cSCLua::SetTag(int a)
{
	cFPUGuard guard;
	nsGZLua5CompatWithLua4::lua_SetTag(L, a);
}

#pragma code_seg(".text$008B86C0")
int cSCLua::CopyTagMethods(int a, int b)
{
	cFPUGuard guard;
	PushCClosure(nsGZLua5CompatWithLua4::CopyTagMethods, 0);
	lua_pushnumber(L, (double)a);
	lua_pushnumber(L, (double)b);
	CallProtected(2, 0, 0, true);
	return a;
}

#pragma code_seg(".text$008B87A0")
void cSCLua::PushUserTag(void *p, int tag)
{
	cFPUGuard guard;
	lua_PushUserTag(L, reinterpret_cast<int>(p), tag);
}

#pragma code_seg(".text$008B87F0")
int cSCLua::ToUserTag(int a)
{
	cFPUGuard guard;
	return *(int *)ToUserData(a);
}
#pragma code_seg()
