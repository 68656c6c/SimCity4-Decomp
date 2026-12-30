#include <string>
#include "cRZString.h"

#include <vector>

struct sNode_0051FC80
{
	sNode_0051FC80 *next;
	int key;
	cRZString first, second, third;   // +0x08, +0x1c, +0x30
};

class cTable_0051FC80
{
public:
	void Clear();

private:
	int functors;
	std::vector<sNode_0051FC80 *> buckets;   // +0x04
	unsigned int count;               // +0x10
};

#pragma code_seg(".text$0051FC80")
void cTable_0051FC80::Clear()
{
	for (unsigned int i = 0; i < buckets.size(); ++i)
	{
		sNode_0051FC80 *node = buckets[i];
		while (node)
		{
			sNode_0051FC80 *next = node->next;
			delete node;
			node = next;
		}
		buckets[i] = 0;
	}
	count = 0;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1238_0051FC80_M.cpp
// replaces-volatile: bucket vector and three cRZString members
