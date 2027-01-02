#include "cLUAExtensionsCollector.h"
#include "cSC4AdvisorSystem.h"

extern uint32_t DAT_00b207cc, DAT_00b207d0;   // start and end of gLuaRegs

// Registers the functions of the table "game" (flag == false) or the global ones with the script interpreter.
#pragma code_seg(".text$00418940")
bool cSC4AdvisorSystem::register_api(bool global)
{
	int32_t top = mScriptingContext->GetTop();
	for (sLuaReg *it = reinterpret_cast<sLuaReg *>(DAT_00b207cc); it != reinterpret_cast<sLuaReg *>(DAT_00b207d0); ++it) {
		if (!it->flag && !global)
			mScriptingContext->GetGlobal("game");
		else if (it->flag && global)
			mScriptingContext->GetGlobals();
		if (mScriptingContext->GetTop() != top) {
			mScriptingContext->Register(it->fn, "_tf_");
			mScriptingContext->PushString(it->name);
			mScriptingContext->GetGlobal("_tf_");
			mScriptingContext->SetTable(-3);
			mScriptingContext->Pop(1);
		}
	}
	mScriptingContext->SetTop(top);
	return true;
}
#pragma code_seg()
