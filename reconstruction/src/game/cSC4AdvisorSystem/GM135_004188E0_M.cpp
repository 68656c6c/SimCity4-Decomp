#include "cSC4AdvisorSystem.h"

// Sets game[name] in the script interpreter.
#pragma code_seg(".text$004188E0")
bool cSC4AdvisorSystem::SetGlobalValue(const char *name, double value)
{
	mScriptingContext->GetGlobal("game");
	mScriptingContext->PushString(name);
	mScriptingContext->PushNumber(value);
	mScriptingContext->SetTable(-3);
	mScriptingContext->Pop(1);
	return true;
}
#pragma code_seg()
