#include <vector>
#include "cSCPropertyHelp.h"
#include "cSC4BuildingDevelopmentSimulator.h"

class cISC4BuildingOccupant::BuildingProfile   // the member used here
{
public:
	char pad_0x00[0x1c];
	uint32_t categoryFlags;
};
extern const uint32_t DAT_00ab0a40_00696B80[];   // the 31 occupant groups that have a flag

#pragma code_seg(".text$00696B80")
void cSC4BuildingDevelopmentSimulator::SetBuildingCategoryFlags(cISC4BuildingOccupant::BuildingProfile &profile, cISCPropertyHolder *holder)
{
	profile.categoryFlags = 0;
	std::vector<uint32_t> groups;
	if (!cSCPropertyHelp::GetPropertyValue(holder, 0xaa1dd396, groups))
		return;
	for (std::vector<uint32_t>::iterator it = groups.begin(); it != groups.end(); ++it) {
		uint32_t group = *it;
		for (int i = 0; i < 31; ++i)
			if (DAT_00ab0a40_00696B80[i] == group)
				profile.categoryFlags |= 1 << i;
	}
}
#pragma code_seg()
