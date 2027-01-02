#include "cISC4AdviceSubject.h"
#include "cRZString.h"
#include "cSC4AdvisorSystem.h"

// Sets game[name] to the number and game[name + "_subject"] to the subject, as user data with the subject tag. The interpreter keeps a
// reference; gc_tag_method releases it. Without a subject it is a null pointer with the tag 0.
#pragma code_seg(".text$00419520")
bool cSC4AdvisorSystem::SetLocalValue(const char *name, double value, cISC4AdviceSubject *subject)
{
	mScriptingContext->GetGlobal("game");
	mScriptingContext->PushString(name);
	mScriptingContext->PushNumber(value);
	mScriptingContext->SetTable(-3);
	cRZString subjectName;
	subjectName.Sprintf("%s_subject", name);
	mScriptingContext->PushString(subjectName.ToChar());
	if (subject) {
		subject->AddRef();
		mScriptingContext->PushUserData(subject, GetDataTag(0));
	} else {
		mScriptingContext->PushUserData(0, 0);
	}
	mScriptingContext->SetTable(-3);
	mScriptingContext->Pop(1);
	return true;
}
#pragma code_seg()
