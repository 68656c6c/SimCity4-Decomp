#include "cGZPersistResourceKey.h"
#include "cSC4BuildingDevelopmentSimulator.h"

struct KeyNode_00698120 { KeyNode_00698120 *next; uint32_t type; cGZPersistResourceKey key; };
struct KeyIterator_00698120
{
	KeyNode_00698120 *node;
	KeyIterator_00698120(KeyNode_00698120 *newNode, uint32_t type) : node(newNode)
	{
		for (;;) { if (!node) break; if (node->type == type) break; node = node->next; }
	}
	bool operator!=(const KeyIterator_00698120 &other) const { return node != other.node; }
};
extern uint32_t *DAT_00b485bc;   // first bucket of mFoundationKeyMap (name not certain), each a KeyNode_00698120 *
extern uint32_t *DAT_00b485c0;   // behind its last bucket

#pragma code_seg(".text$00698120")
bool cSC4BuildingDevelopmentSimulator::GetFoundationKeyFromType(uint32_t type, cGZPersistResourceKey &key)
{
	KeyIterator_00698120 it(reinterpret_cast<KeyNode_00698120 **>(DAT_00b485bc)[type % static_cast<uint32_t>(DAT_00b485c0 - DAT_00b485bc)], type);
	KeyIterator_00698120 end(0, 0);
	if (it != end) {
		KeyNode_00698120 *node = it.node;
		key = node->key;
		return true;
	}
	return false;
}
#pragma code_seg()
