#include <vector>

struct sNode_005BB420
{
	sNode_005BB420 *next;
	unsigned int key;
};

struct sIterator_005BB420
{
	sNode_005BB420 *node;
};

class cHashTable_005BB420
{
public:
	void Erase(const sIterator_005BB420 &position);

private:
	bool Free(sNode_005BB420 *node);

	int functors;
	std::vector<sNode_005BB420 *> buckets;   // +0x04
	int count;                        // +0x10
};

#pragma code_seg(".text$005BB420")
void cHashTable_005BB420::Erase(const sIterator_005BB420 &position)
{
	sNode_005BB420 *node = position.node;
	if (node)
	{
		unsigned int index = node->key % buckets.size();
		sNode_005BB420 *current = buckets[index];
		if (current == node)
		{
			buckets[index] = current->next;
			Free(current);
			--count;
		}
		else
		{
			sNode_005BB420 *next = current->next;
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
// replaces: src/game/cSC4RigidBodySimulator2D/PRM_005BB420_M.cpp
// replaces-volatile: bucket vector with operator[]
