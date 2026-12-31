#ifndef SC4_CDBGMGR_H
#define SC4_CDBGMGR_H
// cDbgMgr, from src/game/cGZLua5DebugInfo/LuaDbg86_a.cpp.
// The name is ours. The original is cGZLua5DebugInfo, GetPos is GetCurrentScriptNameAndLine (0x008B1D60, names/mac64_pairs.tsv).
#include "gzcom.h"
#include "cIGZLua5Thread.h"
#include "cRZString.h"

struct cDbgMgr { bool GetPos(cIGZLua5Thread *lua, int level, cRZString *file, int *line); };

#endif
