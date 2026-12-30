#include <string>
#include "cRZString.h"
#include <vector>

void FreeNode_0063DA30(void *node);

struct tEntry_0063DA30
{
	cRZString name;
	std::vector<int> first;
	std::vector<int> second;
};

struct tNode_0063DA30
{
	tNode_0063DA30 *next;
	tEntry_0063DA30 entry;
};

class cHashTable_0063DA30
{
public:
	void Clear();

private:
	int unknown;
	std::vector<tNode_0063DA30 *> buckets;   // +0x04
	int count;                        // +0x10
};

#pragma code_seg(".text$0063DA30")
void cHashTable_0063DA30::Clear()
{
	for (unsigned i = 0; i < buckets.size(); ++i)
	{
		tNode_0063DA30 *current = buckets[i];
		while (current != 0)
		{
			tNode_0063DA30 *next = current->next;
			current->entry.~tEntry_0063DA30();
			FreeNode_0063DA30(current);
			current = next;
		}
		buckets[i] = 0;
	}
	count = 0;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/std/GM1263_0063DA30_M.cpp
// replaces-volatile: std::vector of buckets and a cRZString in the node
