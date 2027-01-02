#include "cISC4Lot.h"
#include "cSC4BusinessUnit.h"
#include "cSC4LotDeveloper.h"

#pragma code_seg(".text$006C7320")
void cSC4LotDeveloper::RemoveLotFromItsBusinessUnit(cISC4Lot *pLot)
{
	pLot->GetUnit()->Remove(pLot);
	mFlag_0x5E = true;
}
#pragma code_seg()
