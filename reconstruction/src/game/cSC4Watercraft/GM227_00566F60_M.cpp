#include "cSC4Watercraft.h"

// Straight on first, then one, two and three steps to either side, then back.
#pragma code_seg(".text$00566F60")
void cSC4Watercraft::Assist_PickNewDir(int32_t attempt, int32_t current, int32_t &picked)
{
	switch (attempt) {
	case 0: picked = current; break;
	case 1: picked = current + 1; break;
	case 2: picked = current - 1; break;
	case 3: picked = current + 2; break;
	case 4: picked = current - 2; break;
	case 5: picked = current + 3; break;
	case 6: picked = current - 3; break;
	case 7: picked = current + 4; break;
	}
	picked = picked % 8;
}
#pragma code_seg()
