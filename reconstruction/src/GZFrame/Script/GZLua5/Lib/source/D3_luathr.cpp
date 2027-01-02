#include <string.h>
#include "cIGZLua5Thread.h"
#include "cFPUGuard.h"

// scoped switch of the x87 precision control (name inferred)

typedef void (*LuaErrFn)(cIGZLua5Thread *self, int status, const char *msg);

int LuaThreadResume(lua_State *L);   // 0x008BD170
int Destroy(lua_State *L);           // 0x008BD4B0
namespace nsGZLua5ThreadLib { int Create(lua_State *L); }   // 0x008BD2C0
namespace nsGZLua5ThreadLib { int Wrap(lua_State *L); }   // 0x008BD460
namespace nsGZLua5ThreadLib { int Valid(lua_State *L); }   // 0x008BC740
int LuaThreadSelf(lua_State *L);     // 0x008BC490
int LuaThreadStatus(lua_State *L);   // 0x008BC850
int LuaThreadClass(lua_State *L);    // 0x008BC7D0
int LuaThreadParent(lua_State *L);   // 0x008BC8E0
struct cLuaHolderD3 { virtual void s0(); virtual void s1(); virtual void s2(); virtual cIGZLua5Thread *GetLua(); };

#pragma code_seg(".text$008BD6A0")
bool OpenLib(cLuaHolderD3 *h)
{
	cFPUGuard guard;
	cIGZLua5Thread *s = h->GetLua();
	int top = s->GetTop();
	bool ok = false;
	s->GetGlobal("coroutine");
	if (s->Type(-1) == 5)
	{
		s->PushString("resume");
		s->PushCClosure(LuaThreadResume, 0);
		s->RawSet(-3);
		s->PushString("create");
		s->PushCClosure(nsGZLua5ThreadLib::Create, 0);
		s->RawSet(-3);
		s->PushString("wrap");
		s->PushCClosure(nsGZLua5ThreadLib::Wrap, 0);
		s->RawSet(-3);
		s->PushString("destroy");
		s->PushCClosure(Destroy, 0);
		s->RawSet(-3);
		s->PushString("valid");
		s->PushCClosure(nsGZLua5ThreadLib::Valid, 0);
		s->RawSet(-3);
		s->PushString("id");
		s->PushCClosure(LuaThreadSelf, 0);
		s->RawSet(-3);
		s->PushString("status");
		s->PushCClosure(LuaThreadStatus, 0);
		s->RawSet(-3);
		s->PushString("class");
		s->PushCClosure(LuaThreadClass, 0);
		s->RawSet(-3);
		s->PushString("parent");
		s->PushCClosure(LuaThreadParent, 0);
		s->RawSet(-3);
		ok = true;
	}
	s->SetTop(top);
	return ok;
}
#pragma code_seg()
