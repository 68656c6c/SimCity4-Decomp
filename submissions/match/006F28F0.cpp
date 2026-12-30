#include <vector>

class cNodeValue_006F28F0
{
public:
	~cNodeValue_006F28F0();
};

struct sNode_006F28F0
{
	sNode_006F28F0 *next;
	unsigned int key;
	cNodeValue_006F28F0 value;
};

struct sIterator_006F28F0
{
	sNode_006F28F0 *node;
};

class cHashTable_006F28F0
{
public:
	void Erase(const sIterator_006F28F0 &position);

private:
	int functors;
	std::vector<sNode_006F28F0 *> buckets;   // +0x04
	int count;                        // +0x10
};

#pragma code_seg(".text$006F28F0")
void cHashTable_006F28F0::Erase(const sIterator_006F28F0 &position)
{
	sNode_006F28F0 *node = position.node;
	if (node)
	{
		unsigned int index = node->key % buckets.size();
		sNode_006F28F0 *current = buckets[index];
		if (current == node)
		{
			buckets[index] = current->next;
			delete current;
			--count;
		}
		else
		{
			sNode_006F28F0 *next = current->next;
			while (next)
			{
				if (next == node)
				{
					current->next = next->next;
					delete next;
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
// replaces: src/game/cSC4PropDeveloper/PRM_006F28F0_M.cpp
// replaces-volatile: bucket vector with operator[]
