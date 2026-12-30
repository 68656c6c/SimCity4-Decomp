#include <string>
#include "cRZString.h"

#include <set>

struct sTreeNode_00693D30
{
	int color;
	sTreeNode_00693D30 *parent, *left, *right;
	int key;                 // +0x10
	int field_0x14, field_0x18;
	cRZString name;          // +0x1c
	int fields[4];
	std::set<int> ids;       // +0x40
};

class cTree_00693D30
{
public:
	void Erase(sTreeNode_00693D30 *node);
};

#pragma code_seg(".text$00693D30")
// std::_Rb_tree::_M_erase for a map whose value holds a string and a set.
void cTree_00693D30::Erase(sTreeNode_00693D30 *node)
{
	while (node)
	{
		Erase(node->right);
		sTreeNode_00693D30 *left = node->left;
		delete node;
		node = left;
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM941_00693D30_M.cpp
// replaces-volatile: node destructor with cRZString and std::set members
