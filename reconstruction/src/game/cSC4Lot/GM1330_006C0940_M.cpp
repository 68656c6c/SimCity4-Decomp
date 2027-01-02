#include "cSC4BusinessUnit.h"
#include <algorithm>

#pragma code_seg(".text$006C0940")
void cSC4BusinessUnit::Add(cISC4Lot *pLot)
{
	if (std::find(mMembers.begin(), mMembers.end(), cRZAutoRefCount<cISC4Lot>(pLot)) == mMembers.end())
		mMembers.push_back(cRZAutoRefCount<cISC4Lot>(pLot));
	pLot->SetUnit(this);
}
#pragma code_seg()
