#include <vector>

struct sNode_0069B550
{
	sNode_0069B550 *next;
	int field_0x04;
	unsigned int key;
};

struct sIterator_0069B550
{
	sNode_0069B550 *node;
};

class cHashTable_0069B550
{
public:
	void Erase(const sIterator_0069B550 &position);

private:
	bool Free(sNode_0069B550 *node);

	int functors;
	std::vector<sNode_0069B550 *> buckets;   // +0x04
	int count;                        // +0x10
};

#pragma code_seg(".text$0069B550")
void cHashTable_0069B550::Erase(const sIterator_0069B550 &position)
{
	sNode_0069B550 *node = position.node;
	if (node)
	{
		unsigned int index = node->key % buckets.size();
		sNode_0069B550 *current = buckets[index];
		if (current == node)
		{
			buckets[index] = current->next;
			Free(current);
			--count;
		}
		else
		{
			sNode_0069B550 *next = current->next;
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
// replaces: src/game/cSC4BuildingDevelopmentSimulator/PRM_0069B550_M.cpp
// replaces-volatile: bucket vector with operator[]
