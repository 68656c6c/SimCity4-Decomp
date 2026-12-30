#include <vector>

struct sNode_005845D0
{
	sNode_005845D0 *next;
	unsigned int key;
	std::vector<int> values;   // +0x08
};

struct sIterator_005845D0
{
	sNode_005845D0 *node;
};

class cHashTable_005845D0
{
public:
	void Erase(const sIterator_005845D0 &position);

private:
	void Free(sNode_005845D0 *node) { delete node; }

	int functors;
	std::vector<sNode_005845D0 *> buckets;   // +0x04
	int count;                        // +0x10
};

#pragma code_seg(".text$005845D0")
void cHashTable_005845D0::Erase(const sIterator_005845D0 &position)
{
	sNode_005845D0 *node = position.node;
	if (node)
	{
		unsigned int index = node->key % buckets.size();
		sNode_005845D0 *current = buckets[index];
		if (current == node)
		{
			buckets[index] = current->next;
			Free(current);
			--count;
		}
		else
		{
			sNode_005845D0 *next = current->next;
			while (next)
			{
				if (next == node)
				{
					current->next = next->next;
					Free(next);
					--count;
					break;
				}
				current = next;
				next = current->next;
			}
		}
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1183_005845D0_M.cpp
// replaces-volatile: bucket vector with operator[] and a node destructor
