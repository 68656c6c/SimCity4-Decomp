#include <vector>

struct sItem_00509920
{
	int field_0x00;
	int value;
};

class cOwner_00509920
{
public:
	int GetLastValue();

private:
	char pad_0x00[0xb4];
	std::vector<sItem_00509920 *> items;   // +0xb4
};

#pragma code_seg(".text$00509920")
int cOwner_00509920::GetLastValue()
{
	int value = 0;
	if (!items.empty())
		value = items.back()->value;
	return value;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4Automaton/PRM_00509920_M.cpp
// replaces-volatile: std::vector empty() and back() read the end pointer again by themselves
