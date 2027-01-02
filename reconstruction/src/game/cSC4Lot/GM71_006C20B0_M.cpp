#include "cSC4Lot.h"
#include "cSC4BusinessUnit.h"

#pragma code_seg(".text$006C20B0")
void cSC4Lot::SetUnit(cISC4BusinessUnit *pUnit)
{
	if (pUnit != mUnit)
	{
		if (mUnit)
			mUnit->Release();
		mUnit = pUnit;
		if (pUnit)
			pUnit->AddRef();
	}
}
#pragma code_seg()
