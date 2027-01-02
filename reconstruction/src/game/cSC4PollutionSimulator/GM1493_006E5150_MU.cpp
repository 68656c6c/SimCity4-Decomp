#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E5150")
bool cSC4PollutionSimulator::StaticShutdown(void *)
{
	if (mbStaticInitialized)
	{
		mbStaticInitialized = false;
		if (mpPropRequestCurve)
		{
			delete mpPropRequestCurve;
			mpPropRequestCurve = 0;
		}
		if (mpWPEffectAlphaCurve)
		{
			delete mpWPEffectAlphaCurve;
			mpWPEffectAlphaCurve = 0;
		}
		if (mpAPEffectAlphaCurve)
		{
			delete mpAPEffectAlphaCurve;
			mpAPEffectAlphaCurve = 0;
		}
		if (mpRPEffectAlphaCurve)
		{
			delete mpRPEffectAlphaCurve;
			mpRPEffectAlphaCurve = 0;
		}
		if (mpGPEffectAlphaCurve)
		{
			delete mpGPEffectAlphaCurve;
			mpGPEffectAlphaCurve = 0;
		}
		if (mpGarbageTransportCapacity)
		{
			delete mpGarbageTransportCapacity;
			mpGarbageTransportCapacity = 0;
		}
	}
	return true;
}
#pragma code_seg()
