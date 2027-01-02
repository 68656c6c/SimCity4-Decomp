#ifndef SC4_CLUAEXTENSIONSCOLLECTOR_H
#define SC4_CLUAEXTENSIONSCOLLECTOR_H
// cLUAExtensionsCollector, from src/game/std/LuaExtensions.cpp. One of the two objects whose constructors register the game's Lua functions.
#include <vector>
#include "gzcom.h"

struct lua_State;

// one function of the list that cSC4AdvisorSystem::register_api (0x00418940) registers with the script interpreter
struct sLuaReg
{
	const char *name;
	int (__cdecl *fn)(lua_State *);
	bool flag;   // a global function, not a member of the table "game"
	sLuaReg(const char *n, int (__cdecl *f)(lua_State *), bool b = false) : name(n), fn(f), flag(b) {}
};
extern std::vector<sLuaReg> gLuaRegs;   // 0x00B207CC

class cLUAExtensionsCollector
{
public:
	cLUAExtensionsCollector();   // 0x0040B8D0
};

#endif
