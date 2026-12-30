#include <vector>

struct sNode_00485230
{
	sNode_00485230 *next;
	unsigned int value;
};

class cHashSet_00485230
{
public:
	unsigned int *Insert(const unsigned int &value);

private:
	void Resize(unsigned int newCount);
	sNode_00485230 *NewNode(const unsigned int &value);

	int functors;
	std::vector<sNode_00485230 *> buckets;   // +0x04
	unsigned int count;               // +0x10
};

#pragma code_seg(".text$00485230")
unsigned int *cHashSet_00485230::Insert(const unsigned int &value)
{
	Resize(count + 1);
	unsigned int index = value % buckets.size();
	sNode_00485230 *first = buckets[index];
	sNode_00485230 *node = NewNode(value);
	node->next = first;
	buckets[index] = node;
	++count;
	return &node->value;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4WinLotConfigurationEditor/GM90_00485230_M.cpp
// replaces-volatile: bucket vector with operator[]
