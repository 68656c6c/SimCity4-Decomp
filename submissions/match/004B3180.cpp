#include <vector>

struct sNode_004B3180
{
	sNode_004B3180 *next;
	unsigned int key;
};

struct sIterator_004B3180
{
	sNode_004B3180 *node;
};

class cHashTable_004B3180
{
public:
	void Erase(const sIterator_004B3180 &position);

private:
	bool Free(sNode_004B3180 *node);

	int functors;
	std::vector<sNode_004B3180 *> buckets;   // +0x04
	int count;                        // +0x10
};

#pragma code_seg(".text$004B3180")
void cHashTable_004B3180::Erase(const sIterator_004B3180 &position)
{
	sNode_004B3180 *node = position.node;
	if (node)
	{
		unsigned int index = node->key % buckets.size();
		sNode_004B3180 *current = buckets[index];
		if (current == node)
		{
			buckets[index] = current->next;
			Free(current);
			--count;
		}
		else
		{
			sNode_004B3180 *next = current->next;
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
// replaces: src/game/_unsorted/PRM_004B3180_M.cpp
// replaces-volatile: bucket vector with operator[]
