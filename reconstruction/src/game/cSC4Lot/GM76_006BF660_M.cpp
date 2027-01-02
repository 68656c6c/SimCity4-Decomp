#include "cSC4Lot.h"

#pragma code_seg(".text$006BF660")
void cSC4Lot::SetTravelDesignate(cISC4Lot *pDesignate)
{
	if (mTravelDesignate != pDesignate)
		mTravelDesignate = pDesignate;
}
#pragma code_seg()
