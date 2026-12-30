#include <vector>

struct sPair_00713DF0
{
	unsigned short key;
	unsigned long value;

	sPair_00713DF0(unsigned short k, unsigned long v) : key(k), value(v) {}
};

struct sNode_00713DF0
{
	sNode_00713DF0 *next;
	sPair_00713DF0 pair;
};

class cHashMap_00713DF0
{
public:
	unsigned long &operator[](const unsigned short &key);

private:
	sPair_00713DF0 &Insert(const sPair_00713DF0 &pair);

	sNode_00713DF0 *Lookup(const unsigned short &key) const
	{
		sNode_00713DF0 *node;
		for (node = buckets[key % buckets.size()]; node && node->pair.key != key; node = node->next)
			;
		return node;
	}

	int functors;
	std::vector<sNode_00713DF0 *> buckets;   // +0x04
};

#pragma code_seg(".text$00713DF0")
unsigned long &cHashMap_00713DF0::operator[](const unsigned short &key)
{
	sNode_00713DF0 *node = Lookup(key);
	if (!node)
	{
		unsigned long value;   // the original inserts an uninitialised value too
		return Insert(sPair_00713DF0(key, value)).value;
	}
	return node->pair.value;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/gnu_cxx/GM254_00713DF0_M.cpp
// replaces-volatile: bucket vector and an inline lookup
