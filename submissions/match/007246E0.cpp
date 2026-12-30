struct sNode_007246E0
{
	char pad_0x00[0x14];
	sNode_007246E0 *next;   // +0x14
};

class cList_007246E0
{
public:
	void Remove(sNode_007246E0 *node);

private:
	void Free(sNode_007246E0 *node);

	sNode_007246E0 *head;
};

#pragma code_seg(".text$007246E0")
void cList_007246E0::Remove(sNode_007246E0 *node)
{
	sNode_007246E0 *current = head;
	if (current == node)
	{
		head = node->next;
	}
	else
	{
		while (current->next && current->next != node)
			current = current->next;
		if (current->next)
			current->next = node->next;
	}
	Free(node);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_007246E0_MU.cpp
// replaces-volatile: plain list walk
