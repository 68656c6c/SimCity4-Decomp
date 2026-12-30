#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
typedef unsigned int uint32_t;

#include <new>

struct lua_State_008B3C00;
// activation record of the script language; field order from the reads at 0x8B3C7B..0x8B3D71 (name +4,
// source +0x10, current line +0x14, line of definition +0x1c)
struct lua_Debug_008B3C00
{
	int event;
	const char *name;
	const char *namewhat;
	const char *what;
	const char *source;
	int currentline;
	int nups;
	int linedefined;
	char pad_0x20[0x40];
};
extern "C"
{
int lua_getstack_008B3C00(lua_State_008B3C00 *L, int level, lua_Debug_008B3C00 *ar);
int lua_getinfo_008B3C00(lua_State_008B3C00 *L, const char *what, lua_Debug_008B3C00 *ar);
}

// One line of the debugger's call stack (0x30 bytes). Both constructors are defined in the class: the original
// moves a load of the frame's string across the store that links the list node, so it knew that the frame's
// address does not escape.
struct Obj21_008B3C00
{
	cRZString source;      // +0x00
	int currentLine;       // +0x14
	cRZString name;        // +0x18
	int definitionLine;    // +0x2c
	Obj21_008B3C00() : currentLine(-1), definitionLine(-1) {}   // 0x8B0590
	// implicit copy constructor: 0x8B18F0
};

struct cIGZLuaThread_008B3C00
{
	virtual void vfn_0x00_008B3C00() = 0;
	virtual void vfn_0x04_008B3C00() = 0;
	virtual void vfn_0x08_008B3C00() = 0;
	virtual void vfn_0x0c_008B3C00() = 0;
	virtual lua_State_008B3C00 *GetState() = 0;   // +0x10
};

class cGZWinLuaScriptView_008B3C00
{
public:
	bool GetCallStack(cIGZLuaThread_008B3C00 *thread, std::list<Obj21_008B3C00> &frames);
};

#pragma code_seg(".text$008B3C00")
bool cGZWinLuaScriptView_008B3C00::GetCallStack(cIGZLuaThread_008B3C00 *thread, std::list<Obj21_008B3C00> &frames)
{
	bool found = false;
	lua_State_008B3C00 *L = thread->GetState();
	frames.clear();
	int level = 0;
	int valid;
	do
	{
		lua_Debug_008B3C00 record;
		valid = lua_getstack_008B3C00(L, level, &record);
		if (valid)
		{
			lua_getinfo_008B3C00(L, "nSl", &record);
			Obj21_008B3C00 frame;
			frame.source = record.source;
			frame.currentLine = record.currentline;
			frame.name = record.name;
			frame.definitionLine = record.linedefined;
			frames.push_back(frame);
			found = true;
		}
		++level;
	} while (valid);
	return found;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
