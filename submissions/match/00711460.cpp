#include <vector>

extern int kEmptyValue_00711460;   // 0x00AB31D0

struct sNode_00711460
{
	sNode_00711460 *next;
	unsigned int key;
	int value;
};

class cOwner_00711460
{
public:
	int *GetValue(unsigned char a, unsigned char b, unsigned char c, char d);

private:
	__forceinline sNode_00711460 *Lookup(const unsigned int &key) const
	{
		sNode_00711460 *node;
		for (node = buckets[key % buckets.size()]; node && node->key != key; node = node->next)
			;
		return node;
	}

	char pad_0x00[0x17c];
	std::vector<sNode_00711460 *> buckets;   // +0x17c
};

#pragma code_seg(".text$00711460")
int *cOwner_00711460::GetValue(unsigned char a, unsigned char b, unsigned char c, char d)
{
	bool flag = d != 0;
	unsigned int key = (((((unsigned int)flag << 8) | c) << 8) | a) << 8 | b;
	sNode_00711460 *node = Lookup(key);
	if (!node)
		return &kEmptyValue_00711460;
	return &node->value;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1347_00711460_MU.cpp
// replaces-volatile: bucket vector and an inline lookup
