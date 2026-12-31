#include "cRZTimer.h"
struct cSC4AnimationTickManager {
	char unknown_0x00[0x8d]; bool autoStep; char unknown_0x8e[2]; int stepInterval; char unknown_0x94[4]; cRZTimer timer;
	void EnableAutoStep(bool en, int interval);
};

#pragma code_seg(".text$00447F90")
void cSC4AnimationTickManager::EnableAutoStep(bool en, int interval)
{
	stepInterval = interval;
	if (autoStep != en) {
		autoStep = en;
		if (en)
			timer.Restart();
		else
			timer.Reset();
	}
}
#pragma code_seg()
