#include "cSC4Airplane.h"

template <class T> inline void Reset(cRZAutoRefCount<T> &reference)
{
	T *old = reference.p;
	if (old)
	{
		reference.p = 0;
		old->Release();
	}
}

#pragma code_seg(".text$004FD2C0")
bool cSC4Airplane::Shutdown()
{
	Reset(fireFilter);
	if (propEffect)
	{
		propEffect->Stop(1);
		Reset(propEffect);
	}
	if (propStillEffect)
	{
		propStillEffect->Stop(1);
		Reset(propStillEffect);
	}
	if (dropEffect)
	{
		dropEffect->Stop(1);
		Reset(dropEffect);
	}
	if (indicatorEffect)
	{
		indicatorEffect->Stop(1);
		Reset(indicatorEffect);
	}
	return cSC4Aircraft::Shutdown();
}
#pragma code_seg()
