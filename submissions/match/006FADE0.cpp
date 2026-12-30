#include <vector>

class cSC4ResidentialSimulator_006FADE0
{
public:
	void GetSchoolBuildings(int a, int b);

private:
	void AddFromList(void *list, int a, int b);   // 0x006FACE0

	char pad_0x00[0x19c];
	char ownList[0xc];             // +0x19c
	std::vector<unsigned> lists;   // +0x1a8
};

#pragma code_seg(".text$006FADE0")
void cSC4ResidentialSimulator_006FADE0::GetSchoolBuildings(int a, int b)
{
	for (unsigned i = 0; i < lists.size(); ++i)
		AddFromList(&lists[i], a, b);
	AddFromList(ownList, a, b);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4ResidentialSimulator/PRM_006FADE0_M.cpp
// replaces-volatile: std::vector size() and operator[] in the loop
