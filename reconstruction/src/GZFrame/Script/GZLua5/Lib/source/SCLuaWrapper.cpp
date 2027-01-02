#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cFPUGuard.h"
#include "cSCLua.h"

extern "C" {
int lua_gettop(lua_State *L);
void lua_settop(lua_State *L, int idx);
void lua_pushvalue(lua_State *L, int idx);
void lua_remove(lua_State *L, int idx);
void lua_insert(lua_State *L, int idx);
void lua_replace(lua_State *L, int idx);
int lua_checkstack(lua_State *L, int sz);
void lua_xmove(lua_State *from, lua_State *to, int n);
int lua_type(lua_State *L, int idx);
const char *lua_typename(lua_State *L, int tp);
int lua_isnumber(lua_State *L, int idx);
int lua_isstring(lua_State *L, int idx);
int lua_iscfunction(lua_State *L, int idx);
int lua_isuserdata(lua_State *L, int idx);
int lua_equal(lua_State *L, int a, int b);
int lua_rawequal(lua_State *L, int a, int b);
int lua_lessthan(lua_State *L, int a, int b);
double lua_tonumber(lua_State *L, int idx);
int lua_toboolean(lua_State *L, int idx);
const char *lua_tostring(lua_State *L, int idx);
size_t lua_strlen(lua_State *L, int idx);
lua_CFunction lua_tocfunction(lua_State *L, int idx);
void *lua_touserdata(lua_State *L, int idx);
lua_State *lua_tothread(lua_State *L, int idx);
void lua_pushnil(lua_State *L);
void lua_pushnumber(lua_State *L, double n);
void lua_pushlstring(lua_State *L, const char *s, size_t l);
void lua_pushstring(lua_State *L, const char *s);
void lua_pushcclosure(lua_State *L, lua_CFunction fn, int n);
void lua_pushboolean(lua_State *L, int b);
void lua_pushlightuserdata(lua_State *L, void *p);
void lua_gettable(lua_State *L, int idx);
void lua_rawget(lua_State *L, int idx);
void lua_rawgeti(lua_State *L, int idx, int n);
void lua_newtable(lua_State *L);
int lua_getmetatable(lua_State *L, int objindex);
void lua_getfenv(lua_State *L, int idx);
void lua_settable(lua_State *L, int idx);
void lua_rawset(lua_State *L, int idx);
void lua_rawseti(lua_State *L, int idx, int n);
int lua_setmetatable(lua_State *L, int objindex);
int lua_setfenv(lua_State *L, int idx);
void lua_call(lua_State *L, int nargs, int nresults);
int lua_dofile(lua_State *L, const char *filename);
int lua_dostring(lua_State *L, const char *str);
int lua_dobuffer(lua_State *L, const char *buff, size_t sz, const char *name);
int lua_load(lua_State *L, void *reader, void *data, const char *chunkname);
int lua_error(lua_State *L);
int lua_next(lua_State *L, int idx);
void lua_concat(lua_State *L, int n);
void *lua_newuserdata(lua_State *L, size_t sz);
int lua_yield(lua_State *L, int nresults);
int luaL_ref(lua_State *L, int t);
void luaL_unref(lua_State *L, int t, int ref);
}

// scoped switch of the x87 precision control (name inferred)


extern "C" {
int luaL_loadfile(lua_State *L, const char *filename);
int luaL_loadbuffer(lua_State *L, const char *buff, size_t sz, const char *name);
}
int AlertFn8B8D70(lua_State *L);   // 0x008B8D70


#pragma code_seg(".text$008B6DE0")
void cSCLua::SetAux(int v)
{
	aux = v;
}

#pragma code_seg(".text$008B8E20")
bool cSCLua::OnCreate(cLuaHost *host, lua_State *state, int t)
{
	cFPUGuard g;
	tag = t;
	L = state;
	obj = host;
	PushString("_ALERT");
	PushCClosure(AlertFn8B8D70, 0);
	RawSet(-10001);
	return true;
}

#pragma code_seg(".text$008B8ED0")
bool cSCLua::OnDestroy()
{
	cFPUGuard g;
	L = 0;
	obj = 0;
	tag = -1;
	return true;
}

#pragma code_seg(".text$008B6C30")
void cSCLua::Pause(int n)
{
	cFPUGuard g;
	lua_yield(L, n);
}

#pragma code_seg(".text$008B6DF0")
int cSCLua::GetTop()
{
	cFPUGuard g;
	return lua_gettop(L);
}

#pragma code_seg(".text$008B6E30")
void cSCLua::SetTop(int idx)
{
	cFPUGuard g;
	lua_settop(L, idx);
}

#pragma code_seg(".text$008B6E80")
void cSCLua::PushValue(int idx)
{
	cFPUGuard g;
	lua_pushvalue(L, idx);
}

#pragma code_seg(".text$008B6ED0")
void cSCLua::Remove(int idx)
{
	cFPUGuard g;
	lua_remove(L, idx);
}

#pragma code_seg(".text$008B6F20")
void cSCLua::Insert(int idx)
{
	cFPUGuard g;
	lua_insert(L, idx);
}

#pragma code_seg(".text$008B6F70")
void cSCLua::Pop(int n)
{
	cFPUGuard g;
	lua_settop(L, -n - 1);
}

#pragma code_seg(".text$008B6FC0")
void cSCLua::Replace(int idx)
{
	cFPUGuard g;
	lua_replace(L, idx);
}

#pragma code_seg(".text$008B7010")
void cSCLua::Move(lua_State *to, int n)
{
	cFPUGuard g;
	lua_xmove(L, to, n);
}

#pragma code_seg(".text$008B7060")
bool cSCLua::GrowStack(int n)
{
	cFPUGuard g;
	return lua_checkstack(L, n) != 0;
}

#pragma code_seg(".text$008B70B0")
int cSCLua::Type(int idx)
{
	cFPUGuard g;
	return lua_type(L, idx);
}

#pragma code_seg(".text$008B7100")
const char * cSCLua::TypeName(int tp)
{
	cFPUGuard g;
	return lua_typename(L, tp);
}

#pragma code_seg(".text$008B7150")
bool cSCLua::IsNumber(int idx)
{
	cFPUGuard g;
	return lua_isnumber(L, idx) != 0;
}

#pragma code_seg(".text$008B71A0")
bool cSCLua::IsString(int idx)
{
	cFPUGuard g;
	return lua_isstring(L, idx) != 0;
}

#pragma code_seg(".text$008B71F0")
bool cSCLua::IsCFunction(int idx)
{
	cFPUGuard g;
	return lua_iscfunction(L, idx) != 0;
}

#pragma code_seg(".text$008B7240")
bool cSCLua::IsFunction(int idx)
{
	cFPUGuard g;
	return lua_type(L, idx) == 6;
}

#pragma code_seg(".text$008B72A0")
bool cSCLua::IsTable(int idx)
{
	cFPUGuard g;
	return lua_type(L, idx) == 5;
}

#pragma code_seg(".text$008B7300")
bool cSCLua::IsUserData(int idx)
{
	cFPUGuard g;
	return lua_isuserdata(L, idx) != 0;
}

#pragma code_seg(".text$008B7350")
bool cSCLua::IsLightUserData(int idx)
{
	cFPUGuard g;
	return lua_type(L, idx) == 2;
}

#pragma code_seg(".text$008B73B0")
bool cSCLua::IsBoolean(int idx)
{
	cFPUGuard g;
	return lua_type(L, idx) == 1;
}

#pragma code_seg(".text$008B7410")
bool cSCLua::IsNil(int idx)
{
	cFPUGuard g;
	return lua_type(L, idx) == 0;
}

#pragma code_seg(".text$008B7470")
bool cSCLua::IsNone(int idx)
{
	cFPUGuard g;
	return lua_type(L, idx) == -1;
}

#pragma code_seg(".text$008B74D0")
bool cSCLua::IsNoneOrNil(int idx)
{
	cFPUGuard g;
	return lua_type(L, idx) <= 0;
}

#pragma code_seg(".text$008B7520")
bool cSCLua::Equal(int a, int b)
{
	cFPUGuard g;
	return lua_equal(L, a, b) != 0;
}

#pragma code_seg(".text$008B7580")
bool cSCLua::RawEqual(int a, int b)
{
	cFPUGuard g;
	return lua_rawequal(L, a, b) != 0;
}

#pragma code_seg(".text$008B75E0")
bool cSCLua::LessThan(int a, int b)
{
	cFPUGuard g;
	return lua_lessthan(L, a, b) != 0;
}

#pragma code_seg(".text$008B7640")
uint32_t cSCLua::ToUint32(int idx)
{
	cFPUGuard g;
	return (int)lua_tonumber(L, idx);
}

#pragma code_seg(".text$008B7690")
double cSCLua::ToNumber(int idx)
{
	cFPUGuard g;
	return lua_tonumber(L, idx);
}

#pragma code_seg(".text$008B76F0")
bool cSCLua::ToBoolean(int idx)
{
	cFPUGuard g;
	return lua_toboolean(L, idx) != 0;
}

#pragma code_seg(".text$008B7740")
const char * cSCLua::ToString(int idx)
{
	cFPUGuard g;
	return lua_tostring(L, idx);
}

#pragma code_seg(".text$008B7790")
size_t cSCLua::Strlen(int idx)
{
	cFPUGuard g;
	return lua_strlen(L, idx);
}

#pragma code_seg(".text$008B77E0")
lua_CFunction cSCLua::ToCFunction(int idx)
{
	cFPUGuard g;
	return lua_tocfunction(L, idx);
}

#pragma code_seg(".text$008B7830")
void * cSCLua::ToUserData(int idx)
{
	cFPUGuard g;
	return lua_touserdata(L, idx);
}

#pragma code_seg(".text$008B7880")
lua_State * cSCLua::ToThread(int idx)
{
	cFPUGuard g;
	return lua_tothread(L, idx);
}

#pragma code_seg(".text$008B78D0")
void cSCLua::PushNil()
{
	cFPUGuard g;
	lua_pushnil(L);
}

#pragma code_seg(".text$008B7910")
void cSCLua::PushNumber(double n)
{
	cFPUGuard g;
	lua_pushnumber(L, n);
}

#pragma code_seg(".text$008B7960")
void cSCLua::PushLString(const char *s, size_t len)
{
	cFPUGuard g;
	lua_pushlstring(L, s, len);
}

#pragma code_seg(".text$008B79B0")
void cSCLua::PushString(const char *s)
{
	cFPUGuard g;
	lua_pushstring(L, s);
}

#pragma code_seg(".text$008B7A00")
void cSCLua::PushCClosure(lua_CFunction fn, int n)
{
	cFPUGuard g;
	lua_pushcclosure(L, fn, n);
}

#pragma code_seg(".text$008B7A50")
void cSCLua::PushBoolean(bool b)
{
	cFPUGuard g;
	lua_pushboolean(L, b != 0);
}

#pragma code_seg(".text$008B7AA0")
void cSCLua::PushLightUserData(void *p)
{
	cFPUGuard g;
	lua_pushlightuserdata(L, p);
}

#pragma code_seg(".text$008B7AF0")
void * cSCLua::PushNewUserData(size_t sz)
{
	cFPUGuard g;
	return lua_newuserdata(L, sz);
}

#pragma code_seg(".text$008B7C30")
void cSCLua::PushNewTable()
{
	cFPUGuard g;
	lua_newtable(L);
}

#pragma code_seg(".text$008B7B40")
void cSCLua::GetTable(int idx)
{
	cFPUGuard g;
	lua_gettable(L, idx);
}

#pragma code_seg(".text$008B7B90")
void cSCLua::RawGet(int idx)
{
	cFPUGuard g;
	lua_rawget(L, idx);
}

#pragma code_seg(".text$008B7BE0")
void cSCLua::RawGetI(int idx, int n)
{
	cFPUGuard g;
	lua_rawgeti(L, idx, n);
}

#pragma code_seg(".text$008B7C70")
void cSCLua::GetFunctionEnvironment(int idx)
{
	cFPUGuard g;
	lua_getfenv(L, idx);
}

#pragma code_seg(".text$008B7CC0")
int cSCLua::GetMetaTable(int idx)
{
	cFPUGuard g;
	return lua_getmetatable(L, idx);
}

#pragma code_seg(".text$008B7D10")
void cSCLua::GetRegistryTable()
{
	cFPUGuard g;
	lua_pushvalue(L, -10000);
}

#pragma code_seg(".text$008B7D60")
void cSCLua::GetGlobalTable()
{
	cFPUGuard g;
	lua_pushvalue(L, -10001);
}

#pragma code_seg(".text$008B7DB0")
void cSCLua::SetTable(int idx)
{
	cFPUGuard g;
	lua_settable(L, idx);
}

#pragma code_seg(".text$008B7E00")
void cSCLua::RawSet(int idx)
{
	cFPUGuard g;
	lua_rawset(L, idx);
}

#pragma code_seg(".text$008B7E50")
void cSCLua::RawSetI(int idx, int n)
{
	cFPUGuard g;
	lua_rawseti(L, idx, n);
}

#pragma code_seg(".text$008B7EA0")
void cSCLua::SetFunctionEnvironment(int idx)
{
	cFPUGuard g;
	lua_setfenv(L, idx);
}

#pragma code_seg(".text$008B7EF0")
void cSCLua::SetMetaTable(int idx)
{
	cFPUGuard g;
	lua_setmetatable(L, idx);
}

#pragma code_seg(".text$008B7F40")
void cSCLua::Call(int nargs, int nresults)
{
	cFPUGuard g;
	lua_call(L, nargs, nresults);
}

#pragma code_seg(".text$008B7F90")
int cSCLua::DoFile(const char *name)
{
	cFPUGuard g;
	return lua_dofile(L, name);
}

#pragma code_seg(".text$008B7FE0")
int cSCLua::DoString(const char *str)
{
	cFPUGuard g;
	return lua_dostring(L, str);
}

#pragma code_seg(".text$008B8030")
int cSCLua::DoBuffer(const char *buf, size_t sz, const char *name)
{
	cFPUGuard g;
	return lua_dobuffer(L, buf, sz, name);
}

#pragma code_seg(".text$008B8090")
int cSCLua::Load(void *reader, void *data, const char *name)
{
	cFPUGuard g;
	return lua_load(L, reader, data, name);
}

#pragma code_seg(".text$008B9050")
int cSCLua::LoadFile(const char *name)
{
	cFPUGuard g;
	int status = luaL_loadfile(L, name);
	if (status && Type(-1) == 4)
	{
		const char *msg = ToString(-1);
		cLuaHost *h = GetLua();
		if (h)
		{
			LuaErrFn fn = h->GetErrorHandler();
			if (fn)
				fn(this, status, msg);
		}
	}
	return status;
}

#pragma code_seg(".text$008B90F0")
int cSCLua::LoadString(const char *str)
{
	cFPUGuard g;
	int status = luaL_loadbuffer(L, str, strlen(str), str);
	if (status && Type(-1) == 4)
	{
		const char *msg = ToString(-1);
		cLuaHost *h = GetLua();
		if (h)
		{
			LuaErrFn fn = h->GetErrorHandler();
			if (fn)
				fn(this, status, msg);
		}
	}
	return status;
}

#pragma code_seg(".text$008B91A0")
int cSCLua::LoadBuffer(const char *buf, size_t sz, const char *name)
{
	cFPUGuard g;
	int status = luaL_loadbuffer(L, buf, sz, name);
	if (status && Type(-1) == 4)
	{
		const char *msg = ToString(-1);
		cLuaHost *h = GetLua();
		if (h)
		{
			LuaErrFn fn = h->GetErrorHandler();
			if (fn)
				fn(this, status, msg);
		}
	}
	return status;
}

#pragma code_seg(".text$008B80F0")
void cSCLua::Error(const char *msg)
{
	cFPUGuard g;
	lua_error(L);
}

#pragma code_seg(".text$008B8130")
int cSCLua::Next(int idx)
{
	cFPUGuard g;
	return lua_next(L, idx);
}

#pragma code_seg(".text$008B8180")
void cSCLua::Concat(int n)
{
	cFPUGuard g;
	lua_concat(L, n);
}

#pragma code_seg(".text$008B81D0")
void cSCLua::Register(lua_CFunction fn, const char *name)
{
	cFPUGuard g;
	lua_pushstring(L, name);
	lua_pushcclosure(L, fn, 0);
	lua_settable(L, -10001);
}

#pragma code_seg(".text$008B8240")
int cSCLua::GetUpValueIndex(int n)
{
	cFPUGuard g;
	return -10001 - n;
}

#pragma code_seg(".text$008B8340")
int cSCLua::Ref()
{
	cFPUGuard g;
	return luaL_ref(L, -10000);
}

#pragma code_seg(".text$008B8390")
void cSCLua::GetRef(int ref)
{
	cFPUGuard g;
	lua_rawgeti(L, -10000, ref);
}

#pragma code_seg(".text$008B83E0")
void cSCLua::Unref(int ref)
{
	luaL_unref(L, -10000, ref);
}

#pragma code_seg(".text$008B82E0")
void cSCLua::SetGlobal(const char *name)
{
	cFPUGuard g;
	lua_pushstring(L, name);
	lua_insert(L, -2);
	lua_settable(L, -10001);
}

#pragma code_seg(".text$008B8280")
void cSCLua::GetGlobal(const char *name)
{
	cFPUGuard g;
	lua_pushstring(L, name);
	lua_gettable(L, -10001);
}

#pragma code_seg()