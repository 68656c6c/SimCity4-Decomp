#include "cSC4App.h"

#pragma code_seg(".text$00454370")
bool cSC4App::RequestNewCity(cRZAutoRefCount<cISC4RegionalCity> *regionalCity)
{
	if (mCity)
		RequestCloseCity(true);
	if (!mCity)
	{
		mRegionalCity = regionalCity;
		return NewCity();
	}
	return false;
}
#pragma code_seg()
