#include <vector>
#include "cSC4BuildingDevelopmentSimulator.h"

typedef std::vector<uint32_t> TypeList_00697EF0;
struct FamilyNode_00697EF0 { FamilyNode_00697EF0 *next; uint32_t key; TypeList_00697EF0 types; };
extern FamilyNode_00697EF0 **g_b4859c_00697EF0;   // the buckets of mBuildingFamilyMap (name not certain)
extern FamilyNode_00697EF0 **g_b485a0_00697EF0;   // their end
extern FamilyNode_00697EF0 **g_b4854c_00697EF0;   // the buckets of mBuildingExemplarKeyMap; only the keys of its nodes are used here
extern FamilyNode_00697EF0 **g_b48550_00697EF0;   // their end
__forceinline FamilyNode_00697EF0 *Find_00697EF0(FamilyNode_00697EF0 **first, FamilyNode_00697EF0 **last, uint32_t key)
{
	FamilyNode_00697EF0 *node;
	node = first[key % static_cast<uint32_t>(last - first)];
	while (node && node->key != key) node = node->next;
	return node;
}
struct Iterator_00697EF0 { FamilyNode_00697EF0 *node; void *table; Iterator_00697EF0(FamilyNode_00697EF0 *newNode, void *newTable) : node(newNode), table(newTable) {} };

#pragma code_seg(".text$00697EF0")
// A family or, if there is none with this number, the single building type of that number, which is not counted in the result.
size_t cSC4BuildingDevelopmentSimulator::GetBuildingTypesByFamily(std::vector<uint32_t> &types, uint32_t family)
{
	size_t count = 0;
	FamilyNode_00697EF0 *node = Find_00697EF0(g_b4859c_00697EF0, g_b485a0_00697EF0, family);
	if (node)
	{
		count = node->types.size();
		types = node->types;
	}
	else
	{
		Iterator_00697EF0 it(Find_00697EF0(g_b4854c_00697EF0, g_b48550_00697EF0, family), &g_b4854c_00697EF0);
		if (0 != it.node)
		{
			types.clear();
			types.push_back(family);
		}
	}
	return count;
}
#pragma code_seg()
