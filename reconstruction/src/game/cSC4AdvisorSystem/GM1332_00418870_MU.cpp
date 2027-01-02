#include "cIGZString.h"
#include "cSC4AdvisorSystem.h"

// Sets game[name] to the string, as user data with the string tag. The interpreter keeps a reference; gc_tag_method releases it.
#pragma code_seg(".text$00418870")
bool cSC4AdvisorSystem::SetGlobalValue(const char *name, cIGZString *value)
{
	mScriptingContext->GetGlobal("game");
	mScriptingContext->PushString(name);
	if (value != 0)
		value->AddRef();
	mScriptingContext->PushUserData(value, GetDataTag(1));
	mScriptingContext->SetTable(-3);
	mScriptingContext->Pop(1);
	return true;
}
#pragma code_seg()
