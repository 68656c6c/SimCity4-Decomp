// flags: game
#include <new>
#include <stdlib.h>
#include "cISC4GrowthDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4SimGrid.h"
#include "cSC4TractDeveloper.h"
#include "RandomIterator.h"

// The original has a function-local `static RandomIterator iterator;`. It is spelled out here (guard,
// constructor, atexit) because the build binds the compiler's name _$E2 for the exit function elsewhere.
extern unsigned int DAT_00b4b0c8_00707FB0;             // guard, bit 0
extern RandomIterator DAT_00b4b098_00707FB0;
void __cdecl Dtor_00A7D290_00707FB0();                 // frees the cell list

#pragma code_seg(".text$00707FB0")
// Collects the lots on the tiles of one simulation grid cell.
void cSC4TractDeveloper::ListExistingLots()
{
	if (!(DAT_00b4b0c8_00707FB0 & 1))
	{
		DAT_00b4b0c8_00707FB0 |= 1;
		new (&DAT_00b4b098_00707FB0) RandomIterator;
		atexit(Dtor_00A7D290_00707FB0);
	}
	RandomIterator &iterator = DAT_00b4b098_00707FB0;
	int32_t shift = mState.developer->GetDesirabilityMap()->GetTractShift();
	iterator.SetArea(SC4Rect<int32_t>(mState.tractX << shift, mState.tractZ << shift, ((mState.tractX + 1) << shift) - 1, ((mState.tractZ + 1) << shift) - 1));
	iterator.Reset(true);
	int32_t x, z;
	while (iterator.GetNext(&x, &z))
	{
		cISC4Lot *lot = mLotManager->GetLot(x, z, false);
		if (lot)
			mState.lots.insert(lot);
	}
}
#pragma code_seg()
