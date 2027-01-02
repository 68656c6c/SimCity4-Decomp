#include <vector>
#include "cSC4Watercraft.h"

// Forgets the cells after this one and remembers that its direction was tried.
#pragma code_seg(".text$0056D5F0")
bool cSC4Watercraft::InvalidateLookaheadCell(int32_t index)
{
	if (index >= 0 && static_cast<uint32_t>(index) < travelPoints.size()) {
		std::vector<TravelPoint>::iterator point = travelPoints.begin();
		for (int32_t i = 0; i < index; i++)
			++point;
		uint8_t tried = static_cast<uint8_t>(Assist_DirLookup(index));
		point->triedDirections |= (uint8_t)(1 << tried);
		++point;
		travelPoints.erase(point, travelPoints.end());
		return true;
	}
	return false;
}
#pragma code_seg()
