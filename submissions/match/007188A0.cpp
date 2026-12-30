#include <vector>

struct sNode_007188A0
{
	sNode_007188A0 *next;
	unsigned int key;
	int fields[7];
	std::vector<int> values;   // +0x24
};

struct sIterator_007188A0
{
	sNode_007188A0 *node;
};

class cHashTable_007188A0
{
public:
	void Erase(const sIterator_007188A0 &position);

private:
	void Free(sNode_007188A0 *node) { delete node; }

	int functors;
	std::vector<sNode_007188A0 *> buckets;   // +0x04
	int count;                        // +0x10
};

#pragma code_seg(".text$007188A0")
void cHashTable_007188A0::Erase(const sIterator_007188A0 &position)
{
	sNode_007188A0 *node = position.node;
	if (node)
	{
		unsigned int index = node->key % buckets.size();
		sNode_007188A0 *current = buckets[index];
		if (current == node)
		{
			buckets[index] = current->next;
			Free(current);
			--count;
		}
		else
		{
			sNode_007188A0 *next = current->next;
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
// replaces: src/game/cSC4TrafficSimulator/GM1258_007188A0_M.cpp
// replaces-volatile: bucket vector with operator[] and a node destructor
