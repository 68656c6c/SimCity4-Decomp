#include <set>

class cSTEVolcanoLava_0075E550
{
public:
	void MarkSteamEnded(unsigned int id);

private:
	char pad_0x00[0x118];
	std::set<unsigned int> activeSteam;   // +0x118
};

#pragma code_seg(".text$0075E550")
void cSTEVolcanoLava_0075E550::MarkSteamEnded(unsigned int id)
{
	unsigned int key = id;
	std::set<unsigned int>::iterator it = activeSteam.find(key);
	if (it != activeSteam.end())
		activeSteam.erase(it);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSTEVolcanoLava/PRM_0075E550_M.cpp
// replaces-volatile: std::set find and erase
