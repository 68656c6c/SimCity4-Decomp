#include "cSC4Automaton.h"

#pragma code_seg(".text$005101D0")
bool cSC4Automaton::Init()
{
	if (!IsInitialized()) {
		bool loaded = LoadModels();
		if (loaded) InitEffectsList();
		cSC4Occupant::Init();
		return loaded;
	}
	return true;
}
#pragma code_seg()
