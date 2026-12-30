#include <vector>

class cSC4TractDeveloper_0070C8D0
{
public:
	int GetCurrentStyle();

private:
	char pad_0x00[0x118];
	std::vector<int> styles;   // +0x118
	int currentIndex;          // +0x124
};

#pragma code_seg(".text$0070C8D0")
int cSC4TractDeveloper_0070C8D0::GetCurrentStyle()
{
	if (styles.empty())
		return 0;
	return styles[currentIndex];
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4TractDeveloper/GM45_0070C8D0_M.cpp
// replaces-volatile: std::vector empty() and operator[]
