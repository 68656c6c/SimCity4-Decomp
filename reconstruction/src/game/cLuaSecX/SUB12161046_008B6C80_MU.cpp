#include "cFPUGuard.h"
#include "cSCLua.h"

// scoped switch of the x87 precision control (name inferred)

class cLuaMainBase_008B6C80
{
public:
	virtual void M0_008B6C80();
	int x;
};

class cGZLua5Thread_008B6C80 : public cLuaMainBase_008B6C80, public cSCLua
{
public:
	bool IsValid();
};

__forceinline cSCLua *LuaHostOf_008B6C80(lua_State *L) { return ((cSCLua **)L)[-1]; }

#pragma code_seg(".text$008B6C80")
bool cGZLua5Thread_008B6C80::IsValid()
{
    cFPUGuard guard;
    bool r;
    if (L && LuaHostOf_008B6C80(L) == this && tag != -1)
        r = true;
    else
        r = false;
    return r;
}
#pragma code_seg()
