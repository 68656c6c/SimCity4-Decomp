#include <string.h>
#include "cIGZLua5Thread.h"
#include "cIGZLua5.h"

typedef void (*LuaErrFn)(cIGZLua5Thread *self, int status, const char *msg);

__forceinline cIGZLua5Thread *&LuaHostOf(lua_State *L) { return ((cIGZLua5Thread **)L)[-1]; }

#pragma code_seg(".text$008B8D70")
int AlertFn8B8D70(lua_State *L)
{
	cIGZLua5Thread *s = LuaHostOf(L);
	if (s)
	{
		cIGZLua5 *h = s->GetLua();
		if (h)
		{
			LuaErrFn fn = h->GetErrorReporter();
			if (fn && s->Type(-1) == 4)
				fn(s, 1, s->ToString(-1));
		}
	}
	return 0;
}
#pragma code_seg()
