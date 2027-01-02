#include "cGZPersistResourceKey.h"
#include "cSC4BuildingDevelopmentSimulator.h"

struct KeyNode_00698250 { KeyNode_00698250 *next; uint32_t type; cGZPersistResourceKey key; };
struct KeyIterator_00698250
{
	KeyNode_00698250 *node;
	KeyIterator_00698250(KeyNode_00698250 *newNode, uint32_t type) : node(newNode)
	{
		for (;;) { if (!node) break; if (node->type == type) break; node = node->next; }
	}
	bool operator!=(const KeyIterator_00698250 &other) const { return node != other.node; }
};
extern uint32_t *DAT_00b485d0;   // first bucket of mLotRetainingWallKeyMap (name not certain), each a KeyNode_00698250 *
extern uint32_t *DAT_00b485d4;   // behind its last bucket

#pragma code_seg(".text$00698250")
bool cSC4BuildingDevelopmentSimulator::GetLotRetainingWallKeyFromType(uint32_t type, cGZPersistResourceKey &key)
{
	KeyIterator_00698250 it(reinterpret_cast<KeyNode_00698250 **>(DAT_00b485d0)[type % static_cast<uint32_t>(DAT_00b485d4 - DAT_00b485d0)], type);
	KeyIterator_00698250 end(0, 0);
	if (it != end) {
		KeyNode_00698250 *node = it.node;
		key = node->key;
		return true;
	}
	return false;
}
#pragma code_seg()
