// cSC4CitySituationManager::InitScriptRefs: looks up the script functions of the city situations in the table of
// `situation`, or releases them when there is no script object.
#include "cSC4CitySituationManager.h"


bool GetGlobal_00525800(cISCLua *lua, const char *name);                      // 0x005FB6F0
bool GetTableField_00525800(cISCLua *lua, const char *name, int tableIndex);  // 0x005FB6A0
extern const char *DAT_00b09ad0_00525800;
extern const char *DAT_00b09ad4_00525800;
extern const char *DAT_00b09ac4_00525800;
extern const char *DAT_00b09ac8_00525800;
extern const char *DAT_00b09acc_00525800;
extern const char *DAT_00b09ad8_00525800;
extern const char *DAT_00b09adc_00525800;

enum { kNoReference_00525800 = -2 };

inline void ReleaseReference_00525800(cISCLua *lua, int32_t &reference)
{
	if (lua && reference != kNoReference_00525800)
		lua->Unref(reference);
	reference = kNoReference_00525800;
}

#pragma code_seg(".text$00525800")
void cSC4CitySituationManager::InitScriptRefs(cISC4CitySituationAdvice *situation)
{
	if (situation)
	{
		if (lua)
		{
			int top = lua->GetTop();
			int reference = situation->GetScriptTableRef();    // called before the binary reads lua again
			lua->GetRef(reference);
			int table = lua->GetTop();
			if (lua->IsTable(table))
			{
				InitScriptFuncRef(DAT_00b09ad0_00525800, table, scriptFunctions[0]);
				InitScriptFuncRef(DAT_00b09ad4_00525800, table, scriptFunctions[1]);
				InitScriptFuncRef(DAT_00b09ac4_00525800, table, scriptFunctions[2]);
				InitScriptFuncRef(DAT_00b09ac8_00525800, table, scriptFunctions[3]);
				InitScriptFuncRef(DAT_00b09acc_00525800, table, scriptFunctions[4]);
				InitScriptFuncRef(DAT_00b09ad8_00525800, table, scriptFunctions[5]);
				InitScriptFuncRef(DAT_00b09adc_00525800, table, scriptFunctions[6]);
				if (scriptFunctions[6] == kNoReference_00525800 && GetGlobal_00525800(lua, "base_citysituation_advice"))
				{
					int globalTable = lua->GetTop();             // the binary reads lua again after this call too
					if (GetTableField_00525800(lua, DAT_00b09adc_00525800, globalTable))
					{
						if (lua->IsFunction(-1))
							scriptFunctions[6] = lua->Ref(1);
						else
							lua->Pop(1);
					}
					lua->Pop(1);
				}
			}
			lua->SetTop(top);
		}
	}
	else
	{
		ReleaseReference_00525800(lua, scriptFunctions[0]);
		ReleaseReference_00525800(lua, scriptFunctions[1]);
		ReleaseReference_00525800(lua, scriptFunctions[2]);
		ReleaseReference_00525800(lua, scriptFunctions[3]);
		ReleaseReference_00525800(lua, scriptFunctions[4]);
		ReleaseReference_00525800(lua, scriptFunctions[5]);
		ReleaseReference_00525800(lua, scriptFunctions[6]);
	}
}
#pragma code_seg()
