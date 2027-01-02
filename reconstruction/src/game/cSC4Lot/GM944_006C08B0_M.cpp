#include "cSC4BusinessUnit.h"

template <> void std::list<cRZAutoRefCount<cISC4Lot> >::remove(const cRZAutoRefCount<cISC4Lot> &member);   // 0x006C0900, called and not expanded

#pragma code_seg(".text$006C08B0")
void cSC4BusinessUnit::Remove(cISC4Lot *pLot)
{
	mMembers.remove(cRZAutoRefCount<cISC4Lot>(pLot));
	pLot->SetUnit(0);
	pLot->SetTravelDesignate(0);
}
