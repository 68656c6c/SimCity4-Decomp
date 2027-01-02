#include "cSC4MySim.h"

class cISCStringDetokenizer;
void SC4LoadString(cIGZString &text, uint32_t group, uint32_t instance, cISCStringDetokenizer *detokenizer);   // 0x00603040

#pragma code_seg(".text$00424BD0")
// The title depends on the wealth of the Sim and on what the building is for.
void cSC4MySim::GetJobTitle(cISC4BuildingOccupant *job, cIGZString &title)
{
	if (job)
	{
		int32_t purpose = *(int32_t *)&job->GetBuildingProfile();
		uint32_t instance;
		switch (mWealth)
		{
		case 1:
			if (purpose >= 5 && purpose <= 8)
				instance = (purpose == 5) ? 0x8a538a5e + 1 : 0x8a538a5e;
			else
				instance = (purpose != 2) ? 0x8a538a60 + 1 : 0x8a538a60;
			break;
		case 2:
			if (purpose >= 5 && purpose <= 8)
				instance = 0x8a538a62;
			else
				instance = (purpose != 2) ? 0x8a538a63 + 1 : 0x8a538a63;
			break;
		case 3:
			if (purpose >= 5 && purpose <= 8)
				instance = 0x8a538a65;
			else
				instance = (purpose != 2) ? 0x8a538a66 + 1 : 0x8a538a66;
			break;
		default:
			return;
		}
		SC4LoadString(title, 0xea231e96, instance, 0);
	}
}
#pragma code_seg()
