#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00739FC0")
// Takes the first free slot, or adds one at the end.
template <> uint32_t cSC4SlotArray<cSTEOverlayManager::cRingDecal>::AddSlot(const cSTEOverlayManager::cRingDecal &slot)
{
	int32_t index = firstFree;
	if (index == -1)
	{
		slots.push_back(slot);
		slots.back().next = -1;
		return slots.size() - 1;
	}
	if (index == lastFree)
	{
		firstFree = -1;
		lastFree = -1;
	}
	else
	{
		firstFree = slots[index].next;
	}
	slots[index] = slot;
	slots[index].next = -1;
	return index;
}
#pragma code_seg()
