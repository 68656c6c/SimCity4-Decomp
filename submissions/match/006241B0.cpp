#include <vector>

struct sEntry_006241B0
{
	char value;
	char pad_0x01[0xf];
};

class cOwner_006241B0
{
public:
	char GetLastValue();

private:
	char pad_0x00[0xd8];
	std::vector<sEntry_006241B0> entries;   // +0xd8
};

#pragma code_seg(".text$006241B0")
char cOwner_006241B0::GetLastValue()
{
	if (entries.empty())
		return 0;
	return entries.back().value;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM265_006241B0_M.cpp
// replaces-volatile: std::vector empty() and back()
