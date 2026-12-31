// flags: o1
#include "gzcom.h"

// (the tree the grid keeps as a set: its header node and the increment helper
// the original calls; each is a function of its own)
struct cH8RbNode_009A903E;
cH8RbNode_009A903E *Unknown40D4C0_009A903E(cH8RbNode_009A903E *node);   // 0x0040D4C0
struct cH8It_009A903E
{
	cH8RbNode_009A903E *node;
	cH8It_009A903E() {}
	cH8It_009A903E(cH8RbNode_009A903E *n) : node(n) {}
	cH8It_009A903E &operator++() { node = Unknown40D4C0_009A903E(node); return *this; }
	bool operator==(const cH8It_009A903E &o) const { return node == o.node; }
	bool operator!=(const cH8It_009A903E &o) const { return node != o.node; }
	cH8RbNode_009A903E *operator->() const { return node; }
};
struct cH8Map_009A903E
{
	int32_t compare;
	cH8RbNode_009A903E *header;   // +0x04
	int32_t count;       // +0x08
	bool empty() const { return count == 0; }
	cH8It_009A903E begin() const;
	cH8It_009A903E end() const { return cH8It_009A903E(header); }
};
struct cH8RbNode_009A903E
{
	int32_t color;
	cH8RbNode_009A903E *parent;
	cH8RbNode_009A903E *left;
	cH8RbNode_009A903E *right;
	int32_t key;      // +0x10
	cH8Map_009A903E sub;       // +0x14
};
inline cH8It_009A903E cH8Map_009A903E::begin() const { return cH8It_009A903E(header->left); }
struct cH8Set_009A903E
{
	cH8RbNode_009A903E *header;
	int32_t Count_009A903E(int32_t lo1, int32_t hi1, int32_t lo2, int32_t hi2);   // 0x009A9280
	cH8It_009A903E end() const { return cH8It_009A903E(header); }
};
struct cH8Iter_009A903E
{
	cH8Set_009A903E *tree;
	cH8It_009A903E outer;
	cH8It_009A903E inner;
	cH8Iter_009A903E *Advance();   // 0x009A903E
};
#pragma code_seg(".text$009A903E")
cH8Iter_009A903E *cH8Iter_009A903E::Advance()
{
	++inner;
	if (inner != outer->sub.end())
		return this;
	for (++outer; outer != tree->end(); ++outer)
	{
		cH8Map_009A903E &m = outer->sub;
		if (!m.empty())
		{
			inner = m.begin();
			break;
		}
	}
	return this;
}
#pragma code_seg()

// submitted: noratheexplora
