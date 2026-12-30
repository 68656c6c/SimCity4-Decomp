#include <list>

struct sSound_004F5860
{
	int id;
};

struct sGroup_004F5860
{
	char pad_0x00[0x24];
	std::list<sSound_004F5860 *> sounds;   // +0x24
};

struct sScape_004F5860
{
	char pad_0x00[0x1c];
	std::list<sGroup_004F5860 *> groups;   // +0x1c
};

#pragma code_seg(".text$004F5860")
bool __stdcall IsUnused_004F5860(sScape_004F5860 *scape, int id)
{
	std::list<sGroup_004F5860 *>::iterator lastGroup = scape->groups.end();
	for (std::list<sGroup_004F5860 *>::iterator it = scape->groups.begin(); it != lastGroup; ++it)
	{
		sGroup_004F5860 *group = *it;
		std::list<sSound_004F5860 *>::iterator last = group->sounds.end();
		for (std::list<sSound_004F5860 *>::iterator sound = group->sounds.begin(); sound != last; ++sound)
		{
			if ((*sound)->id == id)
				return false;
		}
	}
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4AudioScapeManager/PRM_004F5860_M.cpp
// replaces-volatile: std::list iterators
