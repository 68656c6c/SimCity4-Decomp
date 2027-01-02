#include "cGZPersistResourceKey.h"
#include "cSC4BuildingDevelopmentSimulator.h"

struct KeyNode_00697DD0 { KeyNode_00697DD0 *next; uint32_t type; cGZPersistResourceKey key; };
struct KeyIterator_00697DD0
{
	KeyNode_00697DD0 *node;
	KeyIterator_00697DD0(KeyNode_00697DD0 *newNode, uint32_t type) : node(newNode)
	{
		for (;;) { if (!node) break; if (node->type == type) break; node = node->next; }
	}
	bool operator!=(const KeyIterator_00697DD0 &other) const { return node != other.node; }
};
extern uint32_t *DAT_00b4854c;   // first bucket of mBuildingExemplarKeyMap, each a KeyNode_00697DD0 *
extern uint32_t *DAT_00b48550;   // behind its last bucket

#pragma code_seg(".text$00697DD0")
bool cSC4BuildingDevelopmentSimulator::GetBuildingKeyFromType(uint32_t buildingType, cGZPersistResourceKey &key)
{
	KeyIterator_00697DD0 it(reinterpret_cast<KeyNode_00697DD0 **>(DAT_00b4854c)[buildingType % static_cast<uint32_t>(DAT_00b48550 - DAT_00b4854c)], buildingType);
	KeyIterator_00697DD0 end(0, 0);
	if (it != end) {
		KeyNode_00697DD0 *node = it.node;
		key = node->key;
		return true;
	}
	return false;
}
#pragma code_seg()
