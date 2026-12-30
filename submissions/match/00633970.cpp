#include <vector>

struct sKey_00633970
{
	int a, b;

	bool operator==(const sKey_00633970 &other) const { return a == other.a && b == other.b; }
};

struct sNode_00633970
{
	sNode_00633970 *next;
	sKey_00633970 key;
};

class cTable_00633970
{
public:
	sNode_00633970 *Find(const sKey_00633970 &key) const;

private:
	int functors;
	std::vector<sNode_00633970 *> buckets;   // +0x04
};

#pragma code_seg(".text$00633970")
sNode_00633970 *cTable_00633970::Find(const sKey_00633970 &key) const
{
	unsigned int index = (key.a * 2 + key.b) % buckets.size();
	sNode_00633970 *node;
	for (node = buckets[index]; node && !(node->key == key); node = node->next)
		;
	return node;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_00633970_MU.cpp
// replaces-volatile: bucket vector and an inline key compare
