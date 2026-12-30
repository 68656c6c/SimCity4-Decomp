#include <vector>

struct sNode_0060D170
{
	sNode_0060D170 *next;
	unsigned short key;
};

class cTable_0060D170;

struct sIterator_0060D170
{
	sNode_0060D170 *node;
	cTable_0060D170 *table;

	sIterator_0060D170(sNode_0060D170 *n, cTable_0060D170 *t) : node(n), table(t) {}
};

class cTable_0060D170
{
public:
	sIterator_0060D170 Find(const unsigned short &key);

private:
	int functors;
	std::vector<sNode_0060D170 *> buckets;   // +0x04
};

#pragma code_seg(".text$0060D170")
sIterator_0060D170 cTable_0060D170::Find(const unsigned short &key)
{
	unsigned int index = key % buckets.size();
	sNode_0060D170 *node;
	for (node = buckets[index]; node && node->key != key; node = node->next)
		;
	return sIterator_0060D170(node, this);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/gnu_cxx/GM90_0060D170_M.cpp
// replaces-volatile: bucket vector and an iterator returned by value
