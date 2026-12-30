#include <vector>

struct sValue_004A3470
{
	int a, b, c;

	sValue_004A3470() : a(0), b(0), c(0) {}
};

struct sPair_004A3470
{
	unsigned long key;
	sValue_004A3470 value;

	sPair_004A3470(unsigned long k) : key(k) {}
};

struct sNode_004A3470
{
	sNode_004A3470 *next;
	sPair_004A3470 pair;
};

class cHashMap_004A3470
{
public:
	sValue_004A3470 &operator[](const unsigned long &key);

private:
	sPair_004A3470 &Insert(const sPair_004A3470 &pair);

	sNode_004A3470 *Lookup(const unsigned long &key) const
	{
		sNode_004A3470 *node;
		for (node = buckets[key % buckets.size()]; node && node->pair.key != key; node = node->next)
			;
		return node;
	}

	int functors;
	std::vector<sNode_004A3470 *> buckets;   // +0x04
};

#pragma code_seg(".text$004A3470")
sValue_004A3470 &cHashMap_004A3470::operator[](const unsigned long &key)
{
	sNode_004A3470 *node = Lookup(key);
	if (!node)
		return Insert(sPair_004A3470(key)).value;
	return node->pair.value;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/gnu_cxx/PRM_004A3470_M.cpp
// replaces-volatile: bucket vector and an inline lookup
