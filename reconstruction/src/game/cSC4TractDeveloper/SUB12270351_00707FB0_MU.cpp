// flags: game
#include <vector>
#include <set>
#include <new>
#include <stdlib.h>
#include "cISC4LotManager.h"
#include "SC4Rect.h"
#include "RandomIterator.h"


// Visits the cells of a rectangle in random order (as in 0x0075E820 and 0x00729900).

class cSimGrid_00707FB0
{
public:
	virtual void vfn_0x0_00707FB0(); virtual void vfn_0x4_00707FB0(); virtual void vfn_0x8_00707FB0(); virtual void vfn_0xc_00707FB0(); virtual void vfn_0x10_00707FB0(); virtual void vfn_0x14_00707FB0(); virtual void vfn_0x18_00707FB0(); virtual void vfn_0x1c_00707FB0(); virtual void vfn_0x20_00707FB0(); virtual void vfn_0x24_00707FB0(); virtual void vfn_0x28_00707FB0();
	virtual int GetCellShift();   // +0x2c
};
class cGridOwner_00707FB0
{
public:
	virtual void vfn_0x0_00707FB0(); virtual void vfn_0x4_00707FB0(); virtual void vfn_0x8_00707FB0(); virtual void vfn_0xc_00707FB0(); virtual void vfn_0x10_00707FB0(); virtual void vfn_0x14_00707FB0(); virtual void vfn_0x18_00707FB0(); virtual void vfn_0x1c_00707FB0(); virtual void vfn_0x20_00707FB0(); virtual void vfn_0x24_00707FB0(); virtual void vfn_0x28_00707FB0(); virtual void vfn_0x2c_00707FB0(); virtual void vfn_0x30_00707FB0();
	virtual cSimGrid_00707FB0 *GetGrid();   // +0x34
};
class cISC4Lot;

class cLotCollector_00707FB0
{
public:
	void CollectLots();

private:
	char pad_0x00[0x2c];
	cISC4LotManager *lotManager;    // +0x2c
	char pad_0x30[0x80 - 0x30];
	cGridOwner_00707FB0 *gridOwner;          // +0x80
	int cellX, cellZ;               // +0x84
	char pad_0x8c[0xcc - 0x8c];
	std::set<cISC4Lot *> lots;      // +0xcc
};

// The original has a function-local `static RandomIterator iterator;`. It is spelled out here (guard,
// constructor, atexit) because the build binds the compiler's name _$E2 for the exit function elsewhere.
extern unsigned int DAT_00b4b0c8_00707FB0;             // guard, bit 0
extern RandomIterator DAT_00b4b098_00707FB0;
void __cdecl Dtor_00A7D290_00707FB0();                 // frees the cell list

// Collects the lots on the tiles of one simulation grid cell.
#pragma code_seg(".text$00707FB0")
void cLotCollector_00707FB0::CollectLots()
{
	if (!(DAT_00b4b0c8_00707FB0 & 1))
	{
		DAT_00b4b0c8_00707FB0 |= 1;
		new (&DAT_00b4b098_00707FB0) RandomIterator;
		atexit(Dtor_00A7D290_00707FB0);
	}
	RandomIterator &iterator = DAT_00b4b098_00707FB0;
	int shift = gridOwner->GetGrid()->GetCellShift();
	iterator.SetArea(SC4Rect<int32_t>(cellX << shift, cellZ << shift, ((cellX + 1) << shift) - 1, ((cellZ + 1) << shift) - 1));
	iterator.Reset(true);
	int x, z;
	while (iterator.GetNext(&x, &z))
	{
		cISC4Lot *lot = lotManager->GetLot(x, z, false);
		if (lot)
			lots.insert(lot);
	}
}
#pragma code_seg()
