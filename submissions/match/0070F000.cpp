#include <vector>

struct sNode_0070F000
{
	sNode_0070F000 *next;
	unsigned short key;
	int value;
};

class cOwner_0070F000
{
public:
	sNode_0070F000 *Find(const unsigned short &key) const;

private:
	sNode_0070F000 *Lookup(const unsigned short &key) const
	{
		sNode_0070F000 *node;
		for (node = buckets[key % buckets.size()]; node && node->key != key; node = node->next)
			;
		return node;
	}

	char pad_0x00[0x04];
	std::vector<sNode_0070F000 *> buckets;   // +0x04
};

#pragma code_seg(".text$0070F000")
sNode_0070F000 *cOwner_0070F000::Find(const unsigned short &key) const
{
	return Lookup(key);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4TrafficSimulator/PRM_0070F000_M.cpp
// replaces-volatile: bucket vector and an inline lookup
