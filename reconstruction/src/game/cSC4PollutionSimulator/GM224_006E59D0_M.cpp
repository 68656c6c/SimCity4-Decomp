#include "cISC4App.h"
#include "cSC4PollutionSimulator.h"

extern cISC4App *gApp_00B43C94;

#pragma code_seg(".text$006E59D0")
bool cSC4PollutionSimulator::StaticInit(void *)
{
	if (!mbStaticInitialized)
	{
		mbStaticInitialized = true;
		gApp_00B43C94->RegisterShutdownCallbackFunction(StaticShutdown, 0);
		mUpdatePeriod = 30;
		if (!mpPropRequestCurve)
			mpPropRequestCurve = new cSC4ResponseCurve;
		if (!mpWPEffectAlphaCurve)
			mpWPEffectAlphaCurve = new cSC4ResponseCurve;
		if (!mpAPEffectAlphaCurve)
			mpAPEffectAlphaCurve = new cSC4ResponseCurve;
		if (!mpRPEffectAlphaCurve)
			mpRPEffectAlphaCurve = new cSC4ResponseCurve;
		if (!mpGPEffectAlphaCurve)
			mpGPEffectAlphaCurve = new cSC4ResponseCurve;
		if (!mpGarbageTransportCapacity)
			mpGarbageTransportCapacity = new cSC4ResponseCurve;
	}
	return true;
}
#pragma code_seg()
