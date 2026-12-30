#include <memory>
#include <string>
#include "cRZString.h"


struct sNode_0047EA10
{
	int field_0x00, field_0x04;
	cRZString name;   // +0x08
};

class cOwner_0047EA10
{
public:
	void DeleteNode(sNode_0047EA10 *node);
};

#pragma code_seg(".text$0047EA10")
void cOwner_0047EA10::DeleteNode(sNode_0047EA10 *node)
{
	node->~sNode_0047EA10();
	std::allocator<sNode_0047EA10>().deallocate(node, 1);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1246_0047EA10_M.cpp
// replaces-volatile: node destructor with a cRZString member and the STLport allocator
