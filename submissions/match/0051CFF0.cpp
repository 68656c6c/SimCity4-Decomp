#include <vector>

struct sNode_0051CFF0
{
	sNode_0051CFF0 *next;
	unsigned int key;
	int value;
};

class cOwner_0051CFF0
{
public:
	int GetValue(unsigned int key);

private:
	sNode_0051CFF0 *Lookup(const unsigned int &key) const
	{
		sNode_0051CFF0 *node;
		for (node = buckets[key % buckets.size()]; node && node->key != key; node = node->next)
			;
		return node;
	}

	char pad_0x00[0x78];
	std::vector<sNode_0051CFF0 *> buckets;   // +0x78
};

#pragma code_seg(".text$0051CFF0")
int cOwner_0051CFF0::GetValue(unsigned int key)
{
	int value = 0;
	sNode_0051CFF0 *node = Lookup(key);
	if (node)
		value = node->value;
	return value;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_0051CFF0_M.cpp
// replaces-volatile: bucket vector and an inline lookup
