#include "cSC4EffectsManager.h"
#include <algorithm>
#include <ctype.h>

#pragma code_seg(".text$005916C0")
bool cSC4EffectsManager::HasVisualEffect(const char *name)
{
	if (name != 0 && *name != 0)
	{
		keyName = name;
		std::transform(keyName.begin(), keyName.end(), keyName.begin(), tolower);
		return effectNames.find(keyName) != effectNames.end();
	}
	return false;
}
#pragma code_seg()
