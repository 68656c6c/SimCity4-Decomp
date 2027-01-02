#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4Occupant.h"
#include "cISCResExemplar.h"
#include "cSCPropertyHelp.h"
#include "cSCPropertyHolder.h"
#include "cSC4BuildingDevelopmentSimulator.h"

struct FoundationNode_006982B0 { FoundationNode_006982B0 *next; uint32_t type; cGZPersistResourceKey key; };
struct FoundationBuckets_006982B0 { FoundationNode_006982B0 **first; FoundationNode_006982B0 **last; };
extern FoundationBuckets_006982B0 DAT_00b485bc_006982B0;   // the buckets of mFoundationKeyMap (name not certain)
struct FoundationIterator_006982B0 {
	FoundationNode_006982B0 *node; FoundationBuckets_006982B0 *table;
	FoundationIterator_006982B0(FoundationNode_006982B0 *newNode, FoundationBuckets_006982B0 *newTable) : node(newNode), table(newTable) {}
	bool operator!=(const FoundationIterator_006982B0 &other) const { return node != other.node; }
};
__forceinline FoundationIterator_006982B0 Find_006982B0(uint32_t type)
{
	FoundationNode_006982B0 *node;
	for (node = DAT_00b485bc_006982B0.first[type % static_cast<uint32_t>(DAT_00b485bc_006982B0.last - DAT_00b485bc_006982B0.first)]; node && node->type != type; node = node->next) {}
	return FoundationIterator_006982B0(node, &DAT_00b485bc_006982B0);
}
class cISC4FoundationOccupant : public cIGZUnknown   // the slots used here
{
public:
	virtual cISC4Occupant *AsOccupant() = 0;          // +0x0c
	virtual uint32_t GetFoundationType() = 0;         // +0x10
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c(float value) = 0;
};

#pragma code_seg(".text$006982B0")
bool cSC4BuildingDevelopmentSimulator::LoadFoundationProperties(cISC4FoundationOccupant *foundation, uint32_t type)
{
	bool loaded = false;
	cISC4Occupant *occupant = foundation->AsOccupant();
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	cISCExemplarPropertyHolder *holder = 0;
	occupant->QueryInterface(0x0ac2b5f7, reinterpret_cast<void **>(&holder));
	if (!type) type = foundation->GetFoundationType();
	FoundationIterator_006982B0 it = Find_006982B0(type);
	if (it != FoundationIterator_006982B0(0, &DAT_00b485bc_006982B0)) {
		FoundationNode_006982B0 *node = it.node;
		cISCResExemplar *exemplar;
		if (resourceManager->GetResource(node->key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0)) {
			holder->SetResExemplar(exemplar);
			float value = 0;
			if (cSCPropertyHelp::GetPropertyValue(properties, 0x88fcc3e3, value)) foundation->vfn_0x1c(value);
			exemplar->Release();
			loaded = true;
		}
	}
	if (holder) holder->Release();
	return loaded;
}
#pragma code_seg()
