#include <vector>

struct sNode_00713750
{
	sNode_00713750 *next;
	unsigned int key;
	int field_0x08;
	float value;   // +0x0c
};

class cHashTable_00713750;

struct sTableIterator_00713750
{
	sNode_00713750 *node;
	const cHashTable_00713750 *table;
};

class cHashTable_00713750
{
public:
	sTableIterator_00713750 begin();
	unsigned int BucketOf(const sNode_00713750 *node) const { return node->key % buckets.size(); }

	int functors;
	std::vector<sNode_00713750 *> buckets;   // +0x04
	int count;                        // +0x10
};

struct sCursor_00713750
{
	sNode_00713750 *node;
	const cHashTable_00713750 *table;

	void Advance()
	{
		sNode_00713750 *next = node->next;
		node = next ? next : NextBucket(node);
	}

	sNode_00713750 *NextBucket(sNode_00713750 *current) const
	{
		unsigned int bucket = table->BucketOf(current);
		unsigned int size = table->buckets.size();
		sNode_00713750 *result = 0;
		while (result == 0 && ++bucket < size)
			result = table->buckets[bucket];
		return result;
	}
};

class cSC4TrafficSimulator_00713750
{
public:
	bool ScaleValues(int unused);

private:
	char pad_0x00[0x70c];
	cHashTable_00713750 values;   // +0x70c
	char pad_0x720[0x25c];
	float scale;           // +0x97c
};

#pragma code_seg(".text$00713750")
bool cSC4TrafficSimulator_00713750::ScaleValues(int)
{
	sTableIterator_00713750 first = values.begin();
	sCursor_00713750 it;
	it.node = first.node;
	it.table = first.table;
	for (; it.node; it.Advance())
		it.node->value = scale * it.node->value;
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4TrafficSimulator/PRM_00713750_MU.cpp
// replaces-volatile: bucket vector and an iterator step
