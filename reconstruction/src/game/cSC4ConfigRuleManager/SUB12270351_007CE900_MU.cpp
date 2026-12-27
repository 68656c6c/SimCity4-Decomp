// flags: game
#include <vector>
#include <bitset>
#include "cRZString.h"
bool __cdecl RZWildcardMatchStrings_007CE900(const cRZString &text, const cRZString &pattern, bool caseSensitive);   // 0x00918EE2

// one condition on a string (wildcard pattern) or a number of the configuration
struct tStringCondition_007CE900
{
	uint32_t index;
	cRZString pattern;
};
struct tNumberCondition_007CE900
{
	int index;
	int value;
};

struct tConfigConditions_007CE900
{
	char pad_0x00[0x14];
	std::bitset<7> flagValues;                        // +0x14
	std::bitset<7> flagMask;                          // +0x18
	std::vector<tStringCondition_007CE900> stringsEqual;       // +0x1c
	std::vector<tStringCondition_007CE900> stringsNotEqual;    // +0x28
	std::vector<tNumberCondition_007CE900> numbersAtLeast;     // +0x34
	std::vector<tNumberCondition_007CE900> numbersAtMost;      // +0x40
};

class cSC4ConfigRuleManager_007CE900
{
public:
	bool MeetsConditions(const tConfigConditions_007CE900 *conditions);

	char pad_0x00[0x24];
	std::bitset<7> flags;                             // +0x24
	std::vector<cRZString> strings;                   // +0x28
	std::vector<float> numbers;                       // +0x34
};

#pragma code_seg(".text$007CE900")
bool cSC4ConfigRuleManager_007CE900::MeetsConditions(const tConfigConditions_007CE900 *conditions)
{
	uint32_t i;
	if ((conditions->flagMask & flags) != conditions->flagValues)
		return false;
	for (i = 0; i < conditions->numbersAtLeast.size(); i++)
	{
		if ((float)conditions->numbersAtLeast[i].value > numbers[conditions->numbersAtLeast[i].index])
			return false;
	}
	for (i = 0; i < conditions->numbersAtMost.size(); i++)
	{
		if ((float)conditions->numbersAtMost[i].value < numbers[conditions->numbersAtMost[i].index])
			return false;
	}
	for (i = 0; i < conditions->stringsEqual.size(); i++)
	{
		if (!RZWildcardMatchStrings_007CE900(strings[conditions->stringsEqual[i].index], conditions->stringsEqual[i].pattern, false))
			return false;
	}
	for (i = 0; i < conditions->stringsNotEqual.size(); i++)
	{
		if (RZWildcardMatchStrings_007CE900(strings[conditions->stringsNotEqual[i].index], conditions->stringsNotEqual[i].pattern, false))
			return false;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
