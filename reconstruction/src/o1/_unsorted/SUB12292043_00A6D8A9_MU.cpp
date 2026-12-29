// flags: o1
// Hash table of the word index (STLport hashtable::clear): frees the nodes of every bucket.
#include <vector>

struct WordNode
{
	WordNode *next;
	char value[0x14];
};

struct BucketTable
{
	unsigned hashAndEquals;
	std::vector<WordNode *> buckets;   // +0x04
	unsigned elementCount;             // +0x10

	void FreeWordNode(WordNode *node);   // 0x00A6D88C
	void Clear();
};

#pragma code_seg(".text$00A6D8A9")
void BucketTable::Clear()
{
	for (unsigned i = 0; i < buckets.size(); ++i)
	{
		WordNode *node = buckets[i];
		while (node != 0)
		{
			WordNode *next = node->next;
			FreeWordNode(node);
			node = next;
		}
		buckets[i] = 0;
	}
	elementCount = 0;
}
