#include "cSC4AdvisorSystem.h"

// The script interpreter calls it when it drops an advice subject or a string: releases the reference that the stack entry kept.
#pragma code_seg(".text$00418B50")
int32_t cSC4AdvisorSystem::gc_tag_method(lua_State *state)
{
	cRZAutoRefCount<cISCLua> lua;
	// the game keeps its script object in front of the Lua state
	cIGZUnknown *host = reinterpret_cast<cIGZUnknown **>(state)[-1];
	if (host)
		host->QueryInterface(0xEA10C4A2, lua.AsPPVoid());

	cISC4AdvisorSystem *advisors = gAdvisorSystem;
	if (advisors) {
		if (advisors->GetScriptingContext() == lua && lua->Type(-1) == 7) {
			if (lua->Tag(-1) == advisors->GetDataTag(0)) {
				cIGZUnknown *object = reinterpret_cast<cIGZUnknown *>(lua->ToUserTag(-1));
				if (object)
					object->Release();
			} else if (lua->Tag(-1) == advisors->GetDataTag(1)) {
				cIGZUnknown *object = reinterpret_cast<cIGZUnknown *>(lua->ToUserTag(-1));
				if (object)
					object->Release();
			}
		}
	}
	return 0;
}
#pragma code_seg()
