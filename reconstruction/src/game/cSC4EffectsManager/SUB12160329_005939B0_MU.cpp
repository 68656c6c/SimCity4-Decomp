#include "cSC4EffectsManager.h"
#include <algorithm>
#include <ctype.h>

// the key type gets its own traits name so the temporary key ctor binds to the game-code copy (0x408000) rather than the library one
struct EffTraits_005939B0 : std::char_traits<char> {};
typedef std::basic_string<char, EffTraits_005939B0> EString_005939B0;
struct EHash_005939B0 { size_t operator()(const EString_005939B0 &) const; };
typedef std::hash_multimap<EString_005939B0, int, EHash_005939B0> NameMap_005939B0;

#pragma code_seg(".text$005939B0")
bool cSC4EffectsManager::CreateVisualEffect(const char *effectName, cISC4VisualEffect **result)
{
	if (!effectName || !*effectName || !result)
		return false;
	keyName = effectName;
	std::transform(keyName.begin(), keyName.end(), keyName.begin(), tolower);
	int description = FindEffectDesc(keyName);
	NameMap_005939B0 &names = reinterpret_cast<NameMap_005939B0 &>(effectNames);
	if (description < 0 && names.find(keyName.c_str()) == names.end())
		return false;
	cSC4VisualEffect *effect = NewVisualEffect();
	effect->name = keyName;
	effect->description = description;
	if (description >= 0)
	{
		effect->SetDescription(effects[description]);
		ActivateNewVisualEffects();
	}
	*result = effect;
	effect->AddRef();
	return true;
}
#pragma code_seg()
// @place 00408000 ??0?$basic_string@DUEffTraits_005939B0@@V?$allocator@D@_STL@@@_STL@@QAE@PBDABV?$allocator@D@1@@Z
