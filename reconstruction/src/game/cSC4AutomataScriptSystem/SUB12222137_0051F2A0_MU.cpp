//@@block 0051F2A0
#include <list>
#include <vector>
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
extern "C" unsigned long __cdecl FUN_009f038b_0051F2A0_0051F2A0(const char *text, char **end, int radix);   // strtoul
class cIGZLuaState_0051F2A0
{
public:
	virtual void vfn_0x00_0051F2A0(); virtual unsigned int AddRef(); virtual unsigned int Release();
	virtual void vfn_0x0c_0051F2A0(); virtual void vfn_0x10_0051F2A0(); virtual void vfn_0x14_0051F2A0(); virtual void vfn_0x18_0051F2A0(); virtual void vfn_0x1c_0051F2A0();
	virtual void vfn_0x20_0051F2A0(); virtual void vfn_0x24_0051F2A0(); virtual void vfn_0x28_0051F2A0();
	virtual void Pop(int count);                         // +0x2c
};
bool __cdecl PushTableField_0051F2A0(cIGZLuaState_0051F2A0 *lua, const char *name, int tableIndex);                   // 0x5FB6A0
bool __cdecl ReadTableAsArray_0051F2A0(cIGZLuaState_0051F2A0 *lua, std::vector<cRZString> &values, int tableIndex);   // 0x5FCE90
struct cEffectTriggers_0051F2A0
{
	char pad_0x00[0x44];
	std::list<unsigned int> startTriggers;               // +0x44
	std::list<unsigned int> stopTriggers;                // +0x48
};
class cSC4AutomataScriptSystem_0051F2A0
{
public:
	bool ImportEffectTriggerList(int tableIndex, cEffectTriggers_0051F2A0 *effect);
	// codegen-only: __forceinline, plain form tested (both calls stay out of line, 53 B)
	__forceinline void ImportTriggers_0051F2A0(const char *name, int tableIndex, std::list<unsigned int> &triggers)
	{
		triggers.clear();
		if (PushTableField_0051F2A0(mLua, name, tableIndex))
		{
			std::vector<cRZString> values;
			ReadTableAsArray_0051F2A0(mLua, values, -1);
			for (std::vector<cRZString>::iterator it = values.begin(); it != values.end(); ++it)
			{
				cRZString value(*it);
				triggers.push_back(FUN_009f038b_0051F2A0_0051F2A0(value.ToChar(), 0, 16));
			}
			mLua->Pop(1);
		}
	}
	char pad_0x00[0x18];
	cRZAutoRefCount<cIGZLuaState_0051F2A0> mLua;                  // +0x18
};
#pragma code_seg(".text$0051F2A0")
bool cSC4AutomataScriptSystem_0051F2A0::ImportEffectTriggerList(int tableIndex, cEffectTriggers_0051F2A0 *effect)
{
	ImportTriggers_0051F2A0("effect_trigger", tableIndex, effect->startTriggers);
	ImportTriggers_0051F2A0("deactivate_trigger", tableIndex, effect->stopTriggers);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
